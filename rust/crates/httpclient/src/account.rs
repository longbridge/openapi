//! The signed-in account, as read from the access token.
//!
//! The account (ATM / reward-center) routes take the account channel of the
//! signed-in account (`account_channel`, e.g. `lb`) as a query parameter, as
//! the Longbridge app and MCP server send it, and some APIs are not offered to
//! Longbridge Hong Kong accounts (see [`is_hong_kong_account`] and
//! [`is_signals_path`]). The channel is read from the access token, which is
//! a JWT for both API-key and OAuth sessions (an API-key token carries a
//! prefix such as `hk_m_` on its header segment). The payload is only
//! decoded, never verified: the gateway remains the authority on the token.

use percent_encoding::percent_decode_str;
use serde_json::Value;

/// The account channel used when the token decodes but names none, as the
/// Longbridge MCP server does.
const DEFAULT_ACCOUNT_CHANNEL: &str = "lb";

/// Account channels of Longbridge Hong Kong accounts, compared
/// case-insensitively.
const HONG_KONG_ACCOUNT_CHANNELS: &[&str] = &["lb", "lb_hk"];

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
    let token = token.strip_prefix("Bearer ").unwrap_or(token);
    let payload = token.split('.').nth(1)?;
    let claims: Value = serde_json::from_slice(&base64_decode(payload)?).ok()?;
    if !claims.is_object() {
        return None;
    }
    let non_empty = |v: &Value| {
        v.as_str()
            .map(str::trim)
            .filter(|s| !s.is_empty())
            .map(str::to_owned)
    };
    let from_sub = || {
        let sub: Value = serde_json::from_str(claims.get("sub")?.as_str()?).ok()?;
        non_empty(sub.get("account_channel")?)
    };
    Some(
        claims
            .get("ac")
            .and_then(non_empty)
            .or_else(from_sub)
            .or_else(|| claims.get("account_channel").and_then(non_empty))
            .unwrap_or_else(|| DEFAULT_ACCOUNT_CHANNEL.to_string()),
    )
}

/// Whether an access token belongs to a Longbridge Hong Kong account.
///
/// True when its [`account_channel`] is `lb` or `lb_hk`, ignoring case and
/// surrounding whitespace, and also when the token names no channel or
/// cannot be decoded. Any other channel (`lb_sg`, `lbus`, `lb_papertrading`,
/// ...) is not a Hong Kong account.
pub fn is_hong_kong_account(token: &str) -> bool {
    account_channel(token).is_none_or(|channel| {
        HONG_KONG_ACCOUNT_CHANNELS
            .iter()
            .any(|hk| channel.eq_ignore_ascii_case(hk))
    })
}

/// How many times [`is_signals_path`] percent-decodes a path at most.
const MAX_PATH_DECODES: usize = 5;

/// Whether a request path addresses the signal APIs: `/v1/signals` or
/// anything under `/v1/signals/`.
///
/// The path is refused when its raw form or any percent-decoded form matches:
/// it is decoded repeatedly until it no longer changes (at most five times),
/// and each form is checked, so an encoded slash cannot hide the prefix in
/// either direction (`/v1%2Fsignals` decodes to a match; `/v1/signals/x%2F..`
/// matches as sent). Each form is normalized the way the URL parser treats
/// a request path: tabs, line feeds and carriage returns are removed, `\`
/// counts as `/`, the query string and fragment are dropped, repeated and
/// trailing slashes are ignored, `.` segments are dropped and `..` segments
/// remove the previous one (`%2e` counts as a dot), a `;` parameter is
/// ignored and segments are compared ignoring ASCII case.
pub fn is_signals_path(path: &str) -> bool {
    let mut form = path.to_string();
    if normalized_is_signals(&form) {
        return true;
    }
    for _ in 0..MAX_PATH_DECODES {
        let decoded = percent_decode_str(&form).decode_utf8_lossy().into_owned();
        if decoded == form {
            break;
        }
        if normalized_is_signals(&decoded) {
            return true;
        }
        form = decoded;
    }
    false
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
        ]
    }

    /// Request paths that address the signal APIs, however they are spelled.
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
        "v1/signals",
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

    #[test]
    fn signals_paths() {
        for path in SIGNALS_PATHS {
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
