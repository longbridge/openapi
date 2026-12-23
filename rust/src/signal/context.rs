use std::sync::Arc;

use longbridge_httpcli::{
    HttpClient, HttpClientError, Json, Method, account::is_hong_kong_account,
};
use serde::Deserialize;
use tracing::{Subscriber, dispatcher, instrument::WithSubscriber};

use crate::{Config, Result, signal::types::*};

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

    /// Refuses the signal APIs for a Longbridge Hong Kong account before
    /// anything is sent, whatever the request path turns out to be (the HTTP
    /// client also refuses any path under `/v1/signals`). A token that cannot
    /// be obtained fails with its own error.
    async fn ensure_signals_available(&self) -> Result<()> {
        let token = self.0.http_cli.access_token().await?;
        if is_hong_kong_account(&token) {
            return Err(HttpClientError::signals_not_available().into());
        }
        Ok(())
    }

    /// Query signals, filtered by symbol, strategy, catalyst and time range.
    ///
    /// Path: `GET /v1/signals`
    ///
    /// Not available for Longbridge Hong Kong accounts: when the access
    /// token's account channel is `lb` or `lb_hk` (ignoring case), or the
    /// token names no channel or cannot be decoded, or it is a paper-trading
    /// token (a channel containing `papertrading`, e.g. `lb_papertrading`)
    /// issued to the Hong Kong app (app id `longbridge`), this fails without
    /// sending a request, with an OpenAPI error whose code is
    /// [`SIGNALS_NOT_AVAILABLE_CODE`](longbridge_httpcli::SIGNALS_NOT_AVAILABLE_CODE)
    /// and message
    /// [`SIGNALS_NOT_AVAILABLE_MESSAGE`](longbridge_httpcli::SIGNALS_NOT_AVAILABLE_MESSAGE).
    /// There is no alternative API; do not retry.
    pub async fn signals(&self, opts: SignalsOptions) -> Result<SignalsResponse> {
        self.ensure_signals_available()
            .with_subscriber(self.0.log_subscriber.clone())
            .await?;
        Ok(self
            .0
            .http_cli
            .request(Method::GET, "/v1/signals")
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
    /// [`Self::signals`]: fails with the same error without sending a
    /// request.
    pub async fn signal(&self, signal_id: impl Into<String>) -> Result<Signal> {
        #[derive(Debug, Deserialize)]
        struct Response {
            signal: Signal,
        }

        self.ensure_signals_available()
            .with_subscriber(self.0.log_subscriber.clone())
            .await?;
        let signal_id = signal_id.into();
        Ok(self
            .0
            .http_cli
            .request(Method::GET, format!("/v1/signals/{signal_id}"))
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
    use std::sync::{Arc, Mutex};

    use longbridge_httpcli::{
        HttpClientError, SIGNALS_NOT_AVAILABLE_CODE, SIGNALS_NOT_AVAILABLE_MESSAGE,
        account::samples::{hong_kong_tokens, other_tokens, token},
    };
    use tokio::io::{AsyncReadExt, AsyncWriteExt};

    use super::*;
    use crate::{Error, SimpleErrorKind};

    /// A local server that answers every request with `body` and records
    /// each request line.
    async fn mock_server(body: &'static str) -> (String, Arc<Mutex<Vec<String>>>) {
        let listener = tokio::net::TcpListener::bind("127.0.0.1:0")
            .await
            .expect("bind a local port");
        let addr = listener.local_addr().expect("local address");
        let requests = Arc::new(Mutex::new(Vec::new()));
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

    fn assert_refused(err: Error, context: &str) {
        assert!(
            matches!(
                &err,
                Error::HttpClient(HttpClientError::OpenApi {
                    code: SIGNALS_NOT_AVAILABLE_CODE,
                    ..
                })
            ),
            "{context}: {err:?}"
        );
        assert_eq!(
            err.openapi_error_code(),
            Some(SIGNALS_NOT_AVAILABLE_CODE as i64),
            "{context}"
        );
        let simple = err.into_simple_error();
        assert_eq!(
            simple.kind(),
            SimpleErrorKind::OpenApi,
            "{context}: binding kind"
        );
        assert_eq!(
            simple.code(),
            Some(SIGNALS_NOT_AVAILABLE_CODE as i64),
            "{context}: binding code"
        );
        assert_eq!(
            simple.message(),
            SIGNALS_NOT_AVAILABLE_MESSAGE,
            "{context}: binding message"
        );
        assert!(
            simple.message().contains("do not retry"),
            "{context}: binding message"
        );
    }

    /// Hong Kong accounts are refused before anything is sent.
    #[tokio::test(flavor = "multi_thread")]
    async fn hong_kong_accounts_are_refused() {
        let (url, requests) = mock_server(r#"{"code":0,"message":"","data":{}}"#).await;
        for (label, access_token) in hong_kong_tokens() {
            let ctx = context(&url, &access_token);
            let err = ctx
                .signals(SignalsOptions::default())
                .await
                .expect_err("signals refused");
            assert_refused(err, &format!("{label}: signals"));
            for id in ["123", "x/../..", "x%2F..%2F.."] {
                let err = ctx.signal(id).await.expect_err("signal detail refused");
                assert_refused(err, &format!("{label}: signal({id:?})"));
            }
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
        let tokens = other_tokens();
        for (label, access_token) in &tokens {
            let ctx = context(&url, access_token);
            ctx.signals(SignalsOptions::default())
                .await
                .unwrap_or_else(|err| panic!("{label}: signals sent: {err}"));
            ctx.signal("123")
                .await
                .unwrap_or_else(|err| panic!("{label}: signal sent: {err}"));
        }
        let requests = requests.lock().expect("request log lock").clone();
        assert_eq!(
            requests.len(),
            tokens.len() * 2,
            "two requests per token: {requests:?}"
        );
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
