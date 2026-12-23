//! The signed-in account, as read from the access token.
//!
//! The account (ATM / reward-center) routes take the account channel of the
//! signed-in account (`account_channel`, e.g. `lb`) as a query parameter, as
//! the Longbridge app and MCP server send it, and some APIs are not offered to
//! Longbridge Hong Kong accounts (see [`is_hong_kong_account`] and
//! [`is_signals_request`]). The channel, and for OAuth sessions the app id,
//! are read from the access token, which is a JWT for both API-key and OAuth
//! sessions (an API-key token carries a prefix such as `hk_m_` on its header
//! segment). The payload is only decoded, never verified: the gateway remains
//! the authority on the token.

use percent_encoding::percent_decode_str;
use reqwest::Url;
use serde_json::Value;

/// The account channel used when the token decodes but names none, as the
/// Longbridge MCP server does.
const DEFAULT_ACCOUNT_CHANNEL: &str = "lb";

/// Account channels of Longbridge Hong Kong accounts, compared
/// case-insensitively.
const HONG_KONG_ACCOUNT_CHANNELS: &[&str] = &["lb", "lb_hk"];

/// The part of an account channel (compared case-insensitively) that marks a
/// paper-trading account, e.g. `lb_papertrading`. Such a channel does not say
/// which region the account belongs to; the app the token was issued to does.
const PAPER_TRADING_CHANNEL_MARKER: &str = "papertrading";

/// The app id of the Longbridge Hong Kong app, compared case-insensitively.
/// A paper-trading token issued to it belongs to a Hong Kong member.
const HONG_KONG_APP_ID: &str = "longbridge";

/// The claims of an access token: the JSON object in its payload, or `None`
/// when the token is not a decodable JWT. A `Bearer ` prefix is ignored.
fn claims(token: &str) -> Option<Value> {
    let token = token.strip_prefix("Bearer ").unwrap_or(token);
    let payload = token.split('.').nth(1)?;
    let claims: Value = serde_json::from_slice(&base64_decode(payload)?).ok()?;
    claims.is_object().then_some(claims)
}

/// A string claim value with surrounding whitespace trimmed, or `None` when
/// it is not a string or is empty.
fn non_empty(value: &Value) -> Option<String> {
    value
        .as_str()
        .map(str::trim)
        .filter(|s| !s.is_empty())
        .map(str::to_owned)
}

/// The non-empty claim `name` inside the `sub` claim, which OAuth tokens
/// carry as a JSON string.
fn sub_claim(claims: &Value, name: &str) -> Option<String> {
    let sub: Value = serde_json::from_str(claims.get("sub")?.as_str()?).ok()?;
    non_empty(sub.get(name)?)
}

/// The account channel of an access token, or `None` when the token is not a
/// decodable JWT.
///
/// Read from the top-level `ac` claim, else `account_channel` inside the
/// `sub` claim (a JSON string), else a top-level `account_channel` claim,
/// with surrounding whitespace trimmed and empty values skipped; a decodable
/// token naming none yields `lb`. A `Bearer ` prefix is ignored, and the
/// payload may use the base64url or the standard base64 alphabet, with or
/// without padding.
pub fn account_channel(token: &str) -> Option<String> {
    let claims = claims(token)?;
    Some(
        claims
            .get("ac")
            .and_then(non_empty)
            .or_else(|| sub_claim(&claims, "account_channel"))
            .or_else(|| claims.get("account_channel").and_then(non_empty))
            .unwrap_or_else(|| DEFAULT_ACCOUNT_CHANNEL.to_string()),
    )
}

/// The id of the app an access token was issued to (e.g. `longbridge`), or
/// `None` when the token is not a decodable JWT or names no app.
///
/// Read from `app_id` inside the `sub` claim (a JSON string, as OAuth tokens
/// carry it), else a top-level `app_id` claim, with surrounding whitespace
/// trimmed and empty values skipped. API-key tokens name no app. A `Bearer `
/// prefix is ignored, and the payload is decoded as for [`account_channel`].
pub fn app_id(token: &str) -> Option<String> {
    let claims = claims(token)?;
    sub_claim(&claims, "app_id").or_else(|| claims.get("app_id").and_then(non_empty))
}

/// Whether an access token belongs to a Longbridge Hong Kong account.
///
/// True when its [`account_channel`] is `lb` or `lb_hk`, ignoring case and
/// surrounding whitespace, and also when the token names no channel or
/// cannot be decoded. A paper-trading channel (one containing
/// `papertrading`, ignoring case, e.g. `lb_papertrading`) does not name a
/// region, so it is a Hong Kong account when the token's [`app_id`] is
/// `longbridge` (the Hong Kong app, ignoring case and surrounding
/// whitespace), and not otherwise (e.g. `longbridge_sg`, or no app id as in
/// API-key tokens). Any other channel (`lb_sg`, `lbus`, ...) is not a Hong
/// Kong account, whatever the app.
pub fn is_hong_kong_account(token: &str) -> bool {
    let Some(channel) = account_channel(token) else {
        return true;
    };
    if HONG_KONG_ACCOUNT_CHANNELS
        .iter()
        .any(|hk| channel.eq_ignore_ascii_case(hk))
    {
        return true;
    }
    channel
        .to_ascii_lowercase()
        .contains(PAPER_TRADING_CHANNEL_MARKER)
        && app_id(token).is_some_and(|app| app.eq_ignore_ascii_case(HONG_KONG_APP_ID))
}

/// How many times a path is percent-decoded at most when looking for the
/// signal APIs.
const MAX_PATH_DECODES: usize = 5;

/// The path itself followed by each successive percent-decoded form, decoded
/// until it no longer changes (at most [`MAX_PATH_DECODES`] times).
fn decoded_forms(path: &str) -> Vec<String> {
    let mut forms = vec![path.to_string()];
    for _ in 0..MAX_PATH_DECODES {
        let last = forms.last().map(String::as_str).unwrap_or_default();
        let decoded = percent_decode_str(last).decode_utf8_lossy().into_owned();
        if decoded == last {
            break;
        }
        forms.push(decoded);
    }
    forms
}

/// Whether a request is for the signal APIs: `/v1/signals` or anything under
/// `/v1/signals/`.
///
/// `path` is the path given by the caller and `url` the URL actually
/// requested (the base URL joined with `path`, as parsed by the URL parser).
/// Two checks are made and either one refuses, so a spelling that only one of
/// them understands is still refused:
///
/// - [`is_signals_url_path`] on the path of `url`, the one sent on the wire;
/// - [`is_signals_path`] on `path`, normalized the way a server might.
pub fn is_signals_request(path: &str, url: &Url) -> bool {
    is_signals_url_path(url.path()) || is_signals_path(path)
}

/// Whether the path of a parsed URL (`Url::path`, as sent on the wire)
/// addresses the signal APIs.
///
/// True when the path, or any percent-decoded form of it (decoded until it
/// no longer changes, at most five times), is `/v1/signals` or starts with
/// `/v1/signals/`, ignoring ASCII case, or when [`is_signals_path`] matches
/// it. The prefix comparison takes the path as the URL parser left it, so a
/// segment the parser does not resolve (`..;`, `%20..`) cannot take the
/// request out of `/v1/signals/`.
pub fn is_signals_url_path(path: &str) -> bool {
    decoded_forms(path).iter().any(|form| {
        let form = form.to_ascii_lowercase();
        form == "/v1/signals" || form.starts_with("/v1/signals/")
    }) || is_signals_path(path)
}

/// Whether a request path addresses the signal APIs: `/v1/signals` or
/// anything under `/v1/signals/`.
///
/// The path is refused when its raw form or any percent-decoded form matches:
/// it is decoded repeatedly until it no longer changes (at most five times),
/// and each form is checked, so an encoded slash cannot hide the prefix in
/// either direction (`/v1%2Fsignals` decodes to a match; `/v1/signals/x%2F..`
/// matches as sent). Each form is normalized the way a server might treat a
/// request path: tabs, line feeds and carriage returns are removed, `\`
/// counts as `/`, the query string and fragment are dropped, repeated and
/// trailing slashes are ignored, `.` segments are dropped and `..` segments
/// remove the previous one (`%2e` counts as a dot), a `;` parameter is
/// ignored and segments are compared ignoring ASCII case.
///
/// This only looks at the path given; [`is_signals_request`] also checks the
/// URL actually requested.
pub fn is_signals_path(path: &str) -> bool {
    decoded_forms(path)
        .iter()
        .any(|form| normalized_is_signals(form))
}

/// [`is_signals_path`] for one form of the path, without decoding it.
fn normalized_is_signals(path: &str) -> bool {
    let path: String = path
        .chars()
        .filter(|c| !matches!(c, '\t' | '\n' | '\r'))
        .map(|c| if c == '\\' { '/' } else { c })
        .collect();
    let path = path.split(['?', '#']).next().unwrap_or_default();
    let mut segments: Vec<&str> = Vec::new();
    for segment in path.split('/') {
        let name = segment.split(';').next().unwrap_or_default();
        match name.to_ascii_lowercase().as_str() {
            "" | "." | "%2e" => {}
            ".." | ".%2e" | "%2e." | "%2e%2e" => {
                segments.pop();
            }
            _ => segments.push(name),
        }
    }
    matches!(
        segments.as_slice(),
        [v1, signals, ..] if v1.eq_ignore_ascii_case("v1") && signals.eq_ignore_ascii_case("signals")
    )
}

/// Decodes base64 in either the url-safe or the standard alphabet, padded or
/// unpadded; `None` on an invalid character or length.
fn base64_decode(input: &str) -> Option<Vec<u8>> {
    fn sextet(c: u8) -> Option<u32> {
        Some(match c {
            b'A'..=b'Z' => c - b'A',
            b'a'..=b'z' => c - b'a' + 26,
            b'0'..=b'9' => c - b'0' + 52,
            b'-' | b'+' => 62,
            b'_' | b'/' => 63,
            _ => return None,
        } as u32)
    }
    let bytes = input.trim_end_matches('=').as_bytes();
    let mut out = Vec::with_capacity(bytes.len() * 3 / 4);
    for chunk in bytes.chunks(4) {
        if chunk.len() == 1 {
            return None;
        }
        let mut acc = 0u32;
        for (i, c) in chunk.iter().enumerate() {
            acc |= sextet(*c)? << (18 - 6 * i);
        }
        let [_, b0, b1, b2] = acc.to_be_bytes();
        out.push(b0);
        if chunk.len() > 2 {
            out.push(b1);
        }
        if chunk.len() > 3 {
            out.push(b2);
        }
    }
    Some(out)
}

/// Token samples shared by the account tests of this crate and the SDK
/// (enabled by the `test-util` feature).
#[cfg(any(test, feature = "test-util"))]
pub mod samples {
    /// Encodes bytes as base64 in the given alphabet, padded or not.
    fn encode(bytes: &[u8], standard: bool, pad: bool) -> String {
        let alphabet: &[u8] = if standard {
            b"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"
        } else {
            b"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_"
        };
        let mut out = String::new();
        for chunk in bytes.chunks(3) {
            let mut acc = 0u32;
            for (i, b) in chunk.iter().enumerate() {
                acc |= u32::from(*b) << (16 - 8 * i);
            }
            for i in 0..=chunk.len() {
                out.push(alphabet[((acc >> (18 - 6 * i)) & 63) as usize] as char);
            }
            if pad {
                for _ in chunk.len()..3 {
                    out.push('=');
                }
            }
        }
        out
    }

    /// An unsigned API-key style JWT (`hk_m_` on the header segment) whose
    /// payload is `claims`, in unpadded base64url.
    pub fn token(claims: &str) -> String {
        token_with(claims, false, false)
    }

    /// Like [`token`], choosing the payload alphabet and padding.
    pub fn token_with(claims: &str, standard: bool, pad: bool) -> String {
        format!(
            "hk_m_{}.{}.sig",
            encode(br#"{"alg":"none"}"#, false, false),
            encode(claims.as_bytes(), standard, pad)
        )
    }

    /// Tokens of Longbridge Hong Kong accounts (including tokens that name no
    /// channel or do not decode), with a label for assertion messages.
    pub fn hong_kong_tokens() -> Vec<(&'static str, String)> {
        vec![
            ("ac=lb", token(r#"{"ac":"lb"}"#)),
            ("ac=lb_hk", token(r#"{"ac":"lb_hk"}"#)),
            ("ac=LB", token(r#"{"ac":"LB"}"#)),
            ("ac=\" Lb_HK \"", token(r#"{"ac":" Lb_HK "}"#)),
            (
                "sub.account_channel=lb_hk",
                token(r#"{"sub":"{\"account_channel\":\"lb_hk\"}"}"#),
            ),
            ("account_channel=lb", token(r#"{"account_channel":"lb"}"#)),
            ("no channel", token(r#"{"sub":"x"}"#)),
            ("not a JWT", "opaque-token".to_string()),
            // `{"ac":"lb"}` is 11 bytes, so its padded encoding ends in `=`.
            (
                "padded payload ac=lb",
                token_with(r#"{"ac":"lb"}"#, false, true),
            ),
            (
                "sub lb_papertrading on app longbridge",
                token(
                    r#"{"sub":"{\"account_channel\":\"lb_papertrading\",\"app_id\":\"longbridge\"}"}"#,
                ),
            ),
            (
                "sub LB_PaperTrading on app \" Longbridge \"",
                token(
                    r#"{"sub":"{\"account_channel\":\"LB_PaperTrading\",\"app_id\":\" Longbridge \"}"}"#,
                ),
            ),
            (
                "ac=lb_papertrading, top-level app_id=longbridge",
                token(r#"{"ac":"lb_papertrading","app_id":"longbridge"}"#),
            ),
            (
                "sub lb_papertrading, no sub app_id, top-level app_id=longbridge",
                token(
                    r#"{"sub":"{\"account_channel\":\"lb_papertrading\"}","app_id":"longbridge"}"#,
                ),
            ),
            (
                "sub lb_papertrading, empty sub app_id, top-level app_id=longbridge",
                token(
                    r#"{"sub":"{\"account_channel\":\"lb_papertrading\",\"app_id\":\" \"}","app_id":"longbridge"}"#,
                ),
            ),
            (
                "sub app_id=longbridge wins over top-level longbridge_sg",
                token(
                    r#"{"sub":"{\"account_channel\":\"lb_papertrading\",\"app_id\":\"longbridge\"}","app_id":"longbridge_sg"}"#,
                ),
            ),
        ]
    }

    /// Request paths that address the signal APIs, however they are spelled
    /// (each starts with `/`, so it stays on the configured endpoint).
    pub const SIGNALS_PATHS: &[&str] = &[
        "/v1/signals",
        "/v1/./signals",
        "//v1/signals",
        "/v1//signals",
        "/v1/signals/",
        "/v1/%73ignals",
        "/v1/signals?x=1",
        "/v1/signals#f",
        "/v1/signals/abc",
        "/v1/signals/x%2F..%2F..",
        "/v1%2Fsignals",
        "/v1/signals%2F",
        "/v1%5Csignals",
        "/v1\\signals",
        "/v1/sig\tnals",
        "/v1/sig\r\nnals",
        "/V1/SIGNALS",
        "/v1/signals;x=1",
        "/v1/x/../signals/abc",
        "/v1/x/%2e%2e/signals",
        "/v1/%252Fsignals/../signals",
        "/v1/%2573ignals",
        "/v1/signals/..;/x",
        "/v1/signals/%20../x",
    ];

    /// Request paths that are refused for every account because they do not
    /// start with `/`, so joined to the base URL they could leave the path
    /// (`:443/...` names a port, `@host/...` a user and another host).
    pub const INVALID_PATHS: &[&str] = &[
        "v1/signals",
        ":443/v1/signals",
        "@openapi.longbridge.com/v1/signals",
    ];

    /// Request paths that do not address the signal APIs.
    pub const OTHER_PATHS: &[&str] = &[
        "/v1/signalsx",
        "/v2/signals",
        "/v1/quote/signals",
        "/v1/security_facts?q=signals",
        "/v1/security_facts",
        "/v1/facts/security_facts",
    ];

    /// Tokens of other accounts, with a label for assertion messages.
    pub fn other_tokens() -> Vec<(&'static str, String)> {
        vec![
            ("ac=lb_sg", token(r#"{"ac":"lb_sg"}"#)),
            ("ac=lbsg", token(r#"{"ac":"lbsg"}"#)),
            ("ac=lbus", token(r#"{"ac":"lbus"}"#)),
            ("ac=lb_us", token(r#"{"ac":"lb_us"}"#)),
            ("ac=us_lb_apex", token(r#"{"ac":"us_lb_apex"}"#)),
            ("ac=lb_papertrading", token(r#"{"ac":"lb_papertrading"}"#)),
            (
                "sub lb_papertrading, no app id",
                token(r#"{"sub":"{\"account_channel\":\"lb_papertrading\"}"}"#),
            ),
            (
                "sub lb_papertrading on app longbridge_sg",
                token(
                    r#"{"sub":"{\"account_channel\":\"lb_papertrading\",\"app_id\":\"longbridge_sg\"}"}"#,
                ),
            ),
            (
                "sub app_id=longbridge_sg wins over top-level longbridge",
                token(
                    r#"{"sub":"{\"account_channel\":\"lb_papertrading\",\"app_id\":\"longbridge_sg\"}","app_id":"longbridge"}"#,
                ),
            ),
            (
                "sub lb_sg on app longbridge",
                token(r#"{"sub":"{\"account_channel\":\"lb_sg\",\"app_id\":\"longbridge\"}"}"#),
            ),
            (
                "ac=lb_sg, top-level app_id=longbridge",
                token(r#"{"ac":"lb_sg","app_id":"longbridge"}"#),
            ),
            (
                "padded standard-alphabet payload ac=lb_sg",
                token_with(r#"{"ac":"lb_sg","x":"???~~~~"}"#, true, true),
            ),
        ]
    }
}

#[cfg(test)]
mod tests {
    use super::{samples::*, *};

    #[test]
    fn reads_the_channel_claims() {
        assert_eq!(
            account_channel(&token(r#"{"ac":"lb_papertrading"}"#)).as_deref(),
            Some("lb_papertrading"),
            "top-level ac claim"
        );
        assert_eq!(
            account_channel(&token(r#"{"sub":"{\"account_channel\":\"us\"}"}"#)).as_deref(),
            Some("us"),
            "account_channel inside sub"
        );
        assert_eq!(
            account_channel(&format!("Bearer {}", token(r#"{"ac":"","sub":"x"}"#))).as_deref(),
            Some("lb"),
            "a JWT naming no channel gets the default"
        );
        assert_eq!(
            account_channel(&token(r#"{"account_channel":" lb_paper "}"#)).as_deref(),
            Some("lb_paper"),
            "top-level account_channel claim, trimmed"
        );
        assert_eq!(
            account_channel(&token(
                r#"{"account_channel":"top","sub":"{\"account_channel\":\"sub\"}"}"#
            ))
            .as_deref(),
            Some("sub"),
            "sub wins over a top-level account_channel"
        );
        assert_eq!(
            account_channel(&token(
                r#"{"ac":" ac ","account_channel":"top","sub":"{\"account_channel\":\"sub\"}"}"#
            ))
            .as_deref(),
            Some("ac"),
            "ac wins over both"
        );
        assert_eq!(
            account_channel(&token(
                r#"{"ac":" ","account_channel":"top","sub":"{\"account_channel\":\"\"}"}"#
            ))
            .as_deref(),
            Some("top"),
            "empty values are skipped"
        );
        assert_eq!(account_channel("opaque-token"), None, "not a JWT");
        assert_eq!(account_channel("a.!!!.c"), None, "invalid base64");
        assert_eq!(
            account_channel(&token("[1]")),
            None,
            "payload not an object"
        );
    }

    #[test]
    fn reads_the_app_id_claims() {
        let cases: &[(&str, &str, Option<&str>)] = &[
            (
                "app_id inside sub",
                r#"{"sub":"{\"account_channel\":\"lb_papertrading\",\"app_id\":\"longbridge\"}"}"#,
                Some("longbridge"),
            ),
            (
                "trimmed, case kept",
                r#"{"sub":"{\"app_id\":\" Longbridge \"}"}"#,
                Some("Longbridge"),
            ),
            (
                "top-level app_id fallback",
                r#"{"sub":"{\"account_channel\":\"lb_papertrading\"}","app_id":"longbridge"}"#,
                Some("longbridge"),
            ),
            (
                "sub wins over a top-level app_id",
                r#"{"sub":"{\"app_id\":\"longbridge_sg\"}","app_id":"longbridge"}"#,
                Some("longbridge_sg"),
            ),
            (
                "empty sub app_id is skipped",
                r#"{"sub":"{\"app_id\":\"\"}","app_id":" longbridge "}"#,
                Some("longbridge"),
            ),
            (
                "sub not JSON",
                r#"{"sub":"x","app_id":"longbridge"}"#,
                Some("longbridge"),
            ),
            (
                "API-key token",
                r#"{"ac":"lb_papertrading","aaid":"1"}"#,
                None,
            ),
            (
                "empty values",
                r#"{"sub":"{\"app_id\":\" \"}","app_id":""}"#,
                None,
            ),
            ("not a string", r#"{"app_id":1}"#, None),
        ];
        for (label, claims, expected) in cases {
            assert_eq!(app_id(&token(claims)).as_deref(), *expected, "{label}");
        }
        assert_eq!(
            app_id(&format!("Bearer {}", token(r#"{"app_id":"longbridge"}"#))).as_deref(),
            Some("longbridge"),
            "Bearer prefix"
        );
        assert_eq!(app_id("opaque-token"), None, "not a JWT");
    }

    #[test]
    fn decodes_both_alphabets_with_or_without_padding() {
        // `???~~~~` puts both `+` and `/` (`-` and `_` in base64url) in the
        // encoding and needs padding, so alphabet and padding both matter.
        let claims = r#"{"ac":"lb_sg","x":"???~~~~"}"#;
        for standard in [false, true] {
            for pad in [false, true] {
                let token = token_with(claims, standard, pad);
                assert_eq!(
                    account_channel(&token).as_deref(),
                    Some("lb_sg"),
                    "standard={standard} pad={pad}: {token}"
                );
            }
        }
        let standard = token_with(claims, true, true);
        assert!(
            standard.contains('+') && standard.contains('/') && standard.ends_with("==.sig"),
            "the sample exercises the standard alphabet and padding: {standard}"
        );
        assert!(
            token_with(r#"{"ac":"lb"}"#, false, true).ends_with("=.sig"),
            "the padded sample is padded"
        );
    }

    #[test]
    fn hong_kong_accounts() {
        for (label, token) in hong_kong_tokens() {
            assert!(is_hong_kong_account(&token), "{label}: {token}");
        }
        for (label, token) in other_tokens() {
            assert!(!is_hong_kong_account(&token), "{label}: {token}");
        }
        assert!(is_hong_kong_account("a.!!!.c"), "invalid base64");
        assert!(is_hong_kong_account(""), "empty token");
    }

    fn url(path: &str) -> Url {
        Url::parse(&format!("https://openapi.longbridge.com{path}"))
            .unwrap_or_else(|err| panic!("{path:?} forms a URL: {err}"))
    }

    #[test]
    fn signals_requests() {
        for path in SIGNALS_PATHS {
            assert!(is_signals_request(path, &url(path)), "{path:?}");
        }
        for path in OTHER_PATHS.iter().chain(&[
            "/v1/signals/../security_facts",
            "/v1/signals/%2e%2e/security_facts",
            "/",
        ]) {
            assert!(!is_signals_request(path, &url(path)), "{path:?}");
        }
    }

    #[test]
    fn url_path_check_covers_what_the_parser_keeps() {
        // The URL parser keeps `..;` and `%20..` as plain segments, so the
        // request stays under `/v1/signals/` although the path normalization
        // reads `..;` as `..`.
        assert!(!is_signals_path("/v1/signals/..;/x"), "normalization only");
        assert_eq!(url("/v1/signals/..;/x").path(), "/v1/signals/..;/x");
        assert!(is_signals_url_path("/v1/signals/..;/x"), "..;");
        assert!(is_signals_url_path("/v1/signals/%20../x"), "%20..");
        assert!(is_signals_url_path("/V1/%53ignals"), "decoded, any case");
        assert!(is_signals_url_path("//v1/signals"), "normalized too");
        assert!(!is_signals_url_path("/v1/signalsx"), "another API");
    }

    #[test]
    fn signals_paths() {
        for path in SIGNALS_PATHS
            .iter()
            .filter(|path| !path.contains("..;"))
            .chain(&["v1/signals"])
        {
            assert!(is_signals_path(path), "{path:?}");
        }
        for path in OTHER_PATHS.iter().chain(&[
            "/v1/signals/../security_facts",
            "/v1/signals/%2e%2e/security_facts",
            "/",
            "",
        ]) {
            assert!(!is_signals_path(path), "{path:?}");
        }
    }
}
