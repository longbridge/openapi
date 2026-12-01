use std::sync::Arc;

use longbridge_httpcli::{HttpClient, Json, Method};
use serde::Deserialize;
use tracing::{Subscriber, dispatcher, instrument::WithSubscriber};

use crate::{Config, Error, Result, signal::types::*, token};

struct InnerSignalContext {
    http_cli: HttpClient,
    log_subscriber: Arc<dyn Subscriber + Send + Sync>,
}

impl Drop for InnerSignalContext {
    fn drop(&mut self) {
        dispatcher::with_default(&self.log_subscriber.clone().into(), || {
            tracing::info!("signal context dropped");
        });
    }
}

/// Signal context — strategy signals and the catalyst facts behind them.
#[derive(Clone)]
pub struct SignalContext(Arc<InnerSignalContext>);

impl SignalContext {
    /// Create a [`SignalContext`]
    pub fn new(config: Arc<Config>) -> Self {
        let log_subscriber = config.create_log_subscriber("signal");
        dispatcher::with_default(&log_subscriber.clone().into(), || {
            tracing::info!(language = ?config.language, "creating signal context");
        });
        let ctx = Self(Arc::new(InnerSignalContext {
            http_cli: config.create_http_client(),
            log_subscriber,
        }));
        dispatcher::with_default(&ctx.0.log_subscriber.clone().into(), || {
            tracing::info!("signal context created");
        });
        ctx
    }

    /// Returns the log subscriber
    #[inline]
    pub fn log_subscriber(&self) -> Arc<dyn Subscriber + Send + Sync> {
        self.0.log_subscriber.clone()
    }

    /// Fails with [`Error::NotAvailableForAccount`] when the access token
    /// belongs to a Longbridge Hong Kong account (see
    /// [`token::is_hong_kong_account`]), before any request is sent. A token
    /// that cannot be obtained fails with its own error.
    async fn ensure_not_hong_kong(&self, api: &'static str, path: &str) -> Result<()> {
        let token = self.0.http_cli.access_token().await?;
        if token::is_hong_kong_account(&token) {
            return Err(Error::NotAvailableForAccount {
                api,
                path: path.to_string(),
                account: "Longbridge Hong Kong",
            });
        }
        Ok(())
    }

    /// Query signals, filtered by symbol, strategy, catalyst and time range.
    ///
    /// Path: `GET /v1/signals`
    ///
    /// Not available for Longbridge Hong Kong accounts: when the access
    /// token's account channel is `lb` or `lb_hk` (ignoring case), or the
    /// token names no channel or cannot be decoded, this fails with
    /// [`Error::NotAvailableForAccount`] without sending a request.
    pub async fn signals(&self, opts: SignalsOptions) -> Result<SignalsResponse> {
        const PATH: &str = "/v1/signals";
        self.ensure_not_hong_kong("signals", PATH)
            .with_subscriber(self.0.log_subscriber.clone())
            .await?;
        Ok(self
            .0
            .http_cli
            .request(Method::GET, PATH)
            .query_params(opts)
            .response::<Json<SignalsResponse>>()
            .send()
            .with_subscriber(self.0.log_subscriber.clone())
            .await?
            .0)
    }

    /// Get one signal by ID, including the full analysis in
    /// [`Signal::json_data`].
    ///
    /// Path: `GET /v1/signals/{signal_id}`
    ///
    /// Not available for Longbridge Hong Kong accounts, like
    /// [`Self::signals`]: fails with [`Error::NotAvailableForAccount`]
    /// without sending a request.
    pub async fn signal(&self, signal_id: impl Into<String>) -> Result<Signal> {
        #[derive(Debug, Deserialize)]
        struct Response {
            signal: Signal,
        }

        let path = format!("/v1/signals/{}", signal_id.into());
        self.ensure_not_hong_kong("signal details", &path)
            .with_subscriber(self.0.log_subscriber.clone())
            .await?;
        Ok(self
            .0
            .http_cli
            .request(Method::GET, path)
            .response::<Json<Response>>()
            .send()
            .with_subscriber(self.0.log_subscriber.clone())
            .await?
            .0
            .signal)
    }

    /// List the fact (catalyst) events for one security — anomaly detections,
    /// factor readings, data sources and natural-language summaries.
    ///
    /// Facts are what strategies react to: a signal names the fact that
    /// triggered it in [`Signal::key_fact_id`].
    ///
    /// Path: `GET /v1/facts/security_facts`
    ///
    /// Available for every account, including Longbridge Hong Kong accounts.
    pub async fn security_facts(&self, opts: SecurityFactsOptions) -> Result<Vec<SecurityFact>> {
        #[derive(Debug, Deserialize)]
        struct Response {
            #[serde(default)]
            facts: Vec<SecurityFact>,
        }

        Ok(self
            .0
            .http_cli
            .request(Method::GET, "/v1/facts/security_facts")
            .query_params(opts)
            .response::<Json<Response>>()
            .send()
            .with_subscriber(self.0.log_subscriber.clone())
            .await?
            .0
            .facts)
    }
}

#[cfg(test)]
mod tests {
    use std::sync::Arc;

    use tokio::io::{AsyncReadExt, AsyncWriteExt};

    use super::*;

    /// An unsigned API-key style JWT (`hk_m_` on the header segment) whose
    /// payload is `claims`.
    fn token(claims: &str) -> String {
        const ALPHABET: &[u8] = b"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
        let encode = |bytes: &[u8]| {
            let mut out = String::new();
            for chunk in bytes.chunks(3) {
                let mut acc = 0u32;
                for (i, b) in chunk.iter().enumerate() {
                    acc |= u32::from(*b) << (16 - 8 * i);
                }
                for i in 0..=chunk.len() {
                    out.push(ALPHABET[((acc >> (18 - 6 * i)) & 63) as usize] as char);
                }
            }
            out
        };
        format!(
            "hk_m_{}.{}.sig",
            encode(br#"{"alg":"none"}"#),
            encode(claims.as_bytes())
        )
    }

    /// A local server that answers every request with `body` and counts the
    /// requests it received.
    async fn mock_server(body: &'static str) -> (String, Arc<std::sync::Mutex<Vec<String>>>) {
        let listener = tokio::net::TcpListener::bind("127.0.0.1:0")
            .await
            .expect("bind a local port");
        let addr = listener.local_addr().expect("local address");
        let requests = Arc::new(std::sync::Mutex::new(Vec::new()));
        let seen = requests.clone();
        tokio::spawn(async move {
            loop {
                let Ok((mut socket, _)) = listener.accept().await else {
                    return;
                };
                let mut buf = vec![0u8; 8192];
                let n = socket.read(&mut buf).await.unwrap_or(0);
                let request = String::from_utf8_lossy(&buf[..n]).to_string();
                seen.lock()
                    .expect("request log lock")
                    .push(request.lines().next().unwrap_or_default().to_string());
                let reply = format!(
                    "HTTP/1.1 200 OK\r\ncontent-type: application/json\r\ncontent-length: {}\r\nconnection: close\r\n\r\n{body}",
                    body.len()
                );
                let _ = socket.write_all(reply.as_bytes()).await;
            }
        });
        (format!("http://{addr}"), requests)
    }

    fn context(url: &str, access_token: &str) -> SignalContext {
        SignalContext::new(Arc::new(
            Config::from_apikey("app_key", "app_secret", access_token).http_url(url),
        ))
    }

    /// Hong Kong accounts are refused before anything is sent.
    #[tokio::test(flavor = "multi_thread")]
    async fn hong_kong_accounts_are_refused() {
        let (url, requests) = mock_server(r#"{"code":0,"message":"","data":{}}"#).await;
        for access_token in [
            token(r#"{"ac":"lb"}"#),
            token(r#"{"ac":"lb_hk"}"#),
            token(r#"{"ac":"LB"}"#),
            token(r#"{"sub":"{\"account_channel\":\"lb_hk\"}"}"#),
            token(r#"{"sub":"x"}"#),
            "opaque-token".to_string(),
        ] {
            let ctx = context(&url, &access_token);
            let err = ctx
                .signals(SignalsOptions::default())
                .await
                .expect_err("signals refused");
            assert!(
                matches!(
                    &err,
                    Error::NotAvailableForAccount {
                        api: "signals",
                        account: "Longbridge Hong Kong",
                        ..
                    }
                ),
                "{access_token}: {err:?}"
            );
            assert_eq!(
                err.to_string(),
                "signals (/v1/signals) are not available for Longbridge Hong Kong accounts",
                "{access_token}"
            );
            let err = ctx.signal("123").await.expect_err("signal detail refused");
            assert_eq!(
                err.to_string(),
                "signal details (/v1/signals/123) are not available for Longbridge Hong Kong accounts",
                "{access_token}"
            );
            let simple = err.into_simple_error();
            assert_eq!(simple.kind(), crate::SimpleErrorKind::Other, "binding kind");
            assert!(
                simple.message().contains("Longbridge Hong Kong"),
                "binding message: {}",
                simple.message()
            );
        }
        assert!(
            requests.lock().expect("request log lock").is_empty(),
            "no request sent: {:?}",
            requests.lock().expect("request log lock")
        );
    }

    /// Other account channels reach the server.
    #[tokio::test(flavor = "multi_thread")]
    async fn other_accounts_are_sent() {
        let (url, requests) = mock_server(
            r#"{"code":0,"message":"","data":{"signals":[],"signal":{"id":"123","created_at":"1700000000000","updated_at":"1700000000000"}}}"#,
        )
        .await;
        for channel in ["lb_sg", "lbus", "lb_papertrading"] {
            let ctx = context(&url, &token(&format!(r#"{{"ac":"{channel}"}}"#)));
            ctx.signals(SignalsOptions::default())
                .await
                .unwrap_or_else(|err| panic!("{channel}: signals sent: {err}"));
            ctx.signal("123")
                .await
                .unwrap_or_else(|err| panic!("{channel}: signal sent: {err}"));
        }
        let requests = requests.lock().expect("request log lock").clone();
        assert_eq!(requests.len(), 6, "two requests per channel: {requests:?}");
        for pair in requests.chunks(2) {
            assert!(pair[0].starts_with("GET /v1/signals"), "{}", pair[0]);
            assert!(pair[1].starts_with("GET /v1/signals/123 "), "{}", pair[1]);
        }
    }

    /// `security_facts` is not restricted.
    #[tokio::test(flavor = "multi_thread")]
    async fn security_facts_stay_available() {
        let (url, requests) = mock_server(r#"{"code":0,"message":"","data":{"facts":[]}}"#).await;
        let ctx = context(&url, &token(r#"{"ac":"lb"}"#));
        let facts = ctx
            .security_facts(SecurityFactsOptions::new("700.HK"))
            .await
            .expect("security facts sent");
        assert!(facts.is_empty(), "empty list");
        assert_eq!(
            requests.lock().expect("request log lock").len(),
            1,
            "one request"
        );
    }
}
