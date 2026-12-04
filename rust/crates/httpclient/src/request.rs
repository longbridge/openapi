use std::{
    convert::Infallible,
    error::Error,
    fmt::Debug,
    marker::PhantomData,
    pin::Pin,
    time::{Duration, Instant},
};

use eventsource_stream::{Event as SseEvent, Eventsource};
use futures_util::{Stream, StreamExt};
use longbridge_geo::{DC_REGION_HEADER, DcRegion, is_cn};
use reqwest::{
    Method, StatusCode, Url,
    header::{ACCEPT, HeaderMap, HeaderName, HeaderValue},
};
use serde::{Deserialize, Serialize, de::DeserializeOwned};

use crate::{
    AuthConfig, HttpClient, HttpClientError, HttpClientResult,
    account::{is_hong_kong_account, is_signals_request},
    signature::{SignatureParams, signature},
    timestamp::Timestamp,
};

const HTTP_URL: &str = "https://openapi.longbridge.com";
const HTTP_URL_CN: &str = "https://openapi.longbridge.cn";

const USER_AGENT: &str = "openapi-sdk";
const REQUEST_TIMEOUT: Duration = Duration::from_secs(30);
const RETRY_COUNT: usize = 5;
const RETRY_INITIAL_DELAY: Duration = Duration::from_millis(100);
const RETRY_FACTOR: f32 = 2.0;

/// A JSON payload
#[derive(Debug)]
pub struct Json<T>(pub T);

/// Represents a type that can parse from payload
pub trait FromPayload: Sized + Send + Sync + 'static {
    /// A error type
    type Err: Error;

    /// Parse the payload to this object
    fn parse_from_bytes(data: &[u8]) -> Result<Self, Self::Err>;
}

/// Represents a type that can convert to payload
pub trait ToPayload: Debug + Sized + Send + Sync + 'static {
    /// A error type
    type Err: Error;

    /// Convert this object to the payload
    fn to_bytes(&self) -> Result<Vec<u8>, Self::Err>;
}

impl<T> FromPayload for Json<T>
where
    T: DeserializeOwned + Send + Sync + 'static,
{
    type Err = serde_json::Error;

    #[inline]
    fn parse_from_bytes(data: &[u8]) -> Result<Self, Self::Err> {
        Ok(Json(serde_json::from_slice(data)?))
    }
}

impl<T> ToPayload for Json<T>
where
    T: Debug + Serialize + Send + Sync + 'static,
{
    type Err = serde_json::Error;

    #[inline]
    fn to_bytes(&self) -> Result<Vec<u8>, Self::Err> {
        serde_json::to_vec(&self.0)
    }
}

impl FromPayload for String {
    type Err = std::string::FromUtf8Error;

    #[inline]
    fn parse_from_bytes(data: &[u8]) -> Result<Self, Self::Err> {
        String::from_utf8(data.to_vec())
    }
}

impl ToPayload for String {
    type Err = std::string::FromUtf8Error;

    #[inline]
    fn to_bytes(&self) -> Result<Vec<u8>, Self::Err> {
        Ok(self.clone().into_bytes())
    }
}

impl FromPayload for () {
    type Err = Infallible;

    #[inline]
    fn parse_from_bytes(_data: &[u8]) -> Result<Self, Self::Err> {
        Ok(())
    }
}

impl ToPayload for () {
    type Err = Infallible;

    #[inline]
    fn to_bytes(&self) -> Result<Vec<u8>, Self::Err> {
        Ok(vec![])
    }
}

#[derive(Deserialize)]
struct OpenApiResponse {
    code: i32,
    message: String,
    data: Option<Box<serde_json::value::RawValue>>,
}

/// A request builder
pub struct RequestBuilder<'a, T, Q, R> {
    client: &'a HttpClient,
    method: Method,
    path: String,
    headers: HeaderMap,
    body: Option<T>,
    query_params: Option<Q>,
    dc_restrict: Option<DcRegion>,
    timeout: Option<Duration>,
    mark_resp: PhantomData<R>,
}

impl<'a> RequestBuilder<'a, (), (), ()> {
    pub(crate) fn new(client: &'a HttpClient, method: Method, path: impl Into<String>) -> Self {
        Self {
            client,
            method,
            path: path.into(),
            headers: Default::default(),
            body: None,
            query_params: None,
            dc_restrict: None,
            timeout: None,
            mark_resp: PhantomData,
        }
    }
}

impl<'a, T, Q, R> RequestBuilder<'a, T, Q, R> {
    /// Set the request body
    #[must_use]
    pub fn body<T2>(self, body: T2) -> RequestBuilder<'a, T2, Q, R>
    where
        T2: ToPayload,
    {
        RequestBuilder {
            client: self.client,
            method: self.method,
            path: self.path,
            headers: self.headers,
            body: Some(body),
            query_params: self.query_params,
            dc_restrict: self.dc_restrict,
            timeout: self.timeout,
            mark_resp: self.mark_resp,
        }
    }

    /// Set the header
    #[must_use]
    pub fn header<K, V>(mut self, key: K, value: V) -> Self
    where
        K: TryInto<HeaderName>,
        V: TryInto<HeaderValue>,
    {
        let key = key.try_into();
        let value = value.try_into();
        if let (Ok(key), Ok(value)) = (key, value) {
            self.headers.insert(key, value);
        }
        self
    }

    /// Restrict this request to a single data center.
    ///
    /// When set, [`do_send`](Self::do_send) short-circuits with
    /// [`HttpClientError::DcRegionRestricted`] if the session's region differs,
    /// instead of forwarding a request the target data center cannot serve.
    /// Call sites for region-limited endpoints declare their region here —
    /// `Ap` for AP-only APIs, `Us` for US-only ones.
    #[must_use]
    pub fn dc_restrict(mut self, region: DcRegion) -> Self {
        self.dc_restrict = Some(region);
        self
    }

    /// Override the default request timeout ([`REQUEST_TIMEOUT`], 30s) for
    /// this call. Most endpoints respond quickly and should stick with the
    /// default; this exists for the rare domain where a slower backend (e.g.
    /// an LLM-backed one) makes the shared default too tight, without
    /// changing that default for every other endpoint.
    #[must_use]
    pub fn timeout(mut self, timeout: Duration) -> Self {
        self.timeout = Some(timeout);
        self
    }

    /// Set the query string
    #[must_use]
    pub fn query_params<Q2>(self, params: Q2) -> RequestBuilder<'a, T, Q2, R>
    where
        Q2: Serialize + Send + Sync,
    {
        RequestBuilder {
            client: self.client,
            method: self.method,
            path: self.path,
            headers: self.headers,
            body: self.body,
            query_params: Some(params),
            dc_restrict: self.dc_restrict,
            timeout: self.timeout,
            mark_resp: self.mark_resp,
        }
    }

    /// Set the response body type
    #[must_use]
    pub fn response<R2>(self) -> RequestBuilder<'a, T, Q, R2>
    where
        R2: FromPayload,
    {
        RequestBuilder {
            client: self.client,
            method: self.method,
            path: self.path,
            headers: self.headers,
            body: self.body,
            query_params: self.query_params,
            dc_restrict: self.dc_restrict,
            timeout: self.timeout,
            mark_resp: PhantomData,
        }
    }
}

/// The URL a request is sent to: the base URL joined with the path, as
/// parsed by the URL parser.
///
/// Refused with [`HttpClientError::InvalidRequestPath`] when the path does
/// not start with `/`, when either URL does not parse, or when the joined URL
/// addresses another scheme, host, port, user or password than the base URL,
/// so a path cannot move the request to another endpoint or hide its real
/// path from the checks made on it.
fn request_url(base_url: &str, path: &str) -> HttpClientResult<Url> {
    let invalid = || HttpClientError::InvalidRequestPath {
        path: path.to_string(),
        base_url: base_url.to_string(),
    };
    if !path.starts_with('/') {
        return Err(invalid());
    }
    let base = Url::parse(base_url).map_err(|_| invalid())?;
    let url = Url::parse(&format!("{base_url}{path}")).map_err(|_| invalid())?;
    if !same_endpoint(&base, &url) {
        return Err(invalid());
    }
    Ok(url)
}

/// Whether two URLs address the same endpoint: scheme, host, port (the
/// scheme's default when none is given), user and password.
fn same_endpoint(a: &Url, b: &Url) -> bool {
    a.scheme() == b.scheme()
        && a.host() == b.host()
        && a.port_or_known_default() == b.port_or_known_default()
        && a.username() == b.username()
        && a.password() == b.password()
}

/// Parse the `{code, message, data}` OpenAPI response envelope, given the HTTP
/// status and trace id already extracted from the response. Shared by the
/// blocking (`do_send`) and streaming (`send_events`) request paths, since both
/// can receive this envelope as an error body (streaming responses only use SSE
/// framing once the server has committed to a 200 status).
fn parse_response_envelope(
    status: StatusCode,
    trace_id: &str,
    text: &str,
) -> HttpClientResult<Box<serde_json::value::RawValue>> {
    match serde_json::from_str::<OpenApiResponse>(text) {
        Ok(resp) if resp.code == 0 => resp.data.ok_or(HttpClientError::UnexpectedResponse),
        Ok(resp) => Err(HttpClientError::OpenApi {
            code: resp.code,
            message: resp.message,
            trace_id: trace_id.to_string(),
        }),
        Err(err) if status == StatusCode::OK => {
            Err(HttpClientError::DeserializeResponseBody(err.to_string()))
        }
        Err(_) => Err(HttpClientError::BadStatus(status)),
    }
}

impl<T, Q, R> RequestBuilder<'_, T, Q, R>
where
    T: ToPayload,
    Q: Serialize + Send,
{
    async fn http_url(&self) -> &str {
        if let Some(url) = self.client.config.http_url.as_deref() {
            return url;
        }

        if is_cn().await { HTTP_URL_CN } else { HTTP_URL }
    }

    /// Resolve auth/dc-region, build and sign the underlying
    /// [`reqwest::Request`]. Shared by both the blocking (`do_send`) and
    /// streaming (`send_events`) request paths.
    async fn build_request(&self) -> HttpClientResult<reqwest::Request> {
        let HttpClient {
            http_cli,
            config,
            default_headers,
        } = &self.client;
        let timestamp = self
            .headers
            .get("X-Timestamp")
            .and_then(|value| value.to_str().ok())
            .and_then(|value| value.parse().ok())
            .unwrap_or_else(Timestamp::now);

        // The URL actually requested. Checks below look at it, not only at
        // the path given, since the two can differ once joined and parsed.
        let url = request_url(self.http_url().await, &self.path)?;

        // Resolve app_key, access_token, optional app_secret, and the
        // data-center region from the auth config.
        let (app_key, access_token, app_secret, dc_region) = match &config.auth {
            AuthConfig::ApiKey {
                app_key,
                app_secret,
                access_token,
            } => (
                app_key.clone(),
                access_token.clone(),
                Some(app_secret.clone()),
                DcRegion::from_credentials(&[app_key, access_token, app_secret]),
            ),
            AuthConfig::OAuth(oauth) => {
                let token = oauth.access_token().await.map_err(HttpClientError::OAuth)?;
                // Derive DC region from the token prefix (us_→US, others→AP).
                // The token is sent as-is (including any prefix); the gateway
                // accepts the full token and routes via the x-dc-region header.
                let region = DcRegion::from_credential(&token);
                (
                    oauth.client_id().to_string(),
                    format!("Bearer {token}"),
                    None,
                    region,
                )
            }
        };

        // The signal APIs are not offered to Longbridge Hong Kong accounts:
        // refuse them here, before anything is sent, so every caller (the SDK
        // contexts and the raw `HttpClient.request` of each binding) gets the
        // same error. Both the URL requested and the path given are checked.
        if is_signals_request(&self.path, &url) {
            let token = access_token
                .strip_prefix("Bearer ")
                .unwrap_or(&access_token);
            if is_hong_kong_account(token) {
                return Err(HttpClientError::signals_not_available());
            }
        }

        // Short-circuit region-limited endpoints with a single unified error,
        // instead of forwarding a request the target data center cannot serve.
        if let Some(required) = self.dc_restrict
            && !dc_region.allows(required)
        {
            return Err(HttpClientError::DcRegionRestricted {
                path: self.path.clone(),
                required,
                current: dc_region,
            });
        }

        // An OAuth client built from a bare access token has no client ID.
        // Leave the header out rather than sending it empty: the gateway reads
        // any `X-Api-Key` as API-key auth and rejects tokens that are not
        // allowed on that entry (partner tokens get `403308`).
        let app_key_value = if app_key.is_empty() {
            None
        } else {
            Some(HeaderValue::from_str(&app_key).map_err(|_| HttpClientError::InvalidApiKey)?)
        };
        let access_token_value = HeaderValue::from_str(&access_token)
            .map_err(|_| HttpClientError::InvalidAccessToken)?;

        let mut request_builder = http_cli
            .request(self.method.clone(), url)
            .headers(default_headers.clone())
            .headers(self.headers.clone())
            .header("User-Agent", USER_AGENT)
            .header("Authorization", access_token_value)
            .header("X-Timestamp", timestamp.to_string())
            .header("Content-Type", "application/json; charset=utf-8");

        if let Some(app_key_value) = app_key_value {
            request_builder = request_builder.header("X-Api-Key", app_key_value);
        }

        // Route to the data center matching the credential's region (us/ap),
        // unless the caller already set the header explicitly (e.g. via custom
        // headers).
        let region_already_set = default_headers.contains_key(DC_REGION_HEADER)
            || self.headers.contains_key(DC_REGION_HEADER);
        if !region_already_set {
            request_builder = request_builder.header(DC_REGION_HEADER, dc_region.as_str());
        }

        // set the request body
        if let Some(body) = &self.body {
            let body = body
                .to_bytes()
                .map_err(|err| HttpClientError::SerializeRequestBody(err.to_string()))?;
            request_builder = request_builder.body(body);
        }

        let mut request = request_builder.build().expect("invalid request");

        // set the query string
        if let Some(query_params) = &self.query_params {
            let query_string = crate::qs::to_string(&query_params)?;
            request.url_mut().set_query(Some(&query_string));
        }

        // Generate HMAC-SHA256 signature only for ApiKey mode
        if let Some(secret) = app_secret {
            let sign = signature(SignatureParams {
                request: &request,
                app_key: &app_key,
                access_token: Some(&access_token),
                app_secret: &secret,
                timestamp,
            });
            if let Some(signature_value) = sign {
                request.headers_mut().insert(
                    "X-Api-Signature",
                    HeaderValue::from_maybe_shared(signature_value).expect("valid signature"),
                );
            }
        }

        if let Some(body) = &self.body {
            tracing::info!(method = %request.method(), url = %request.url(), body = ?body, "http request");
        } else {
            tracing::info!(method = %request.method(), url = %request.url(), "http request");
        }

        Ok(request)
    }
}

impl<T, Q, R> RequestBuilder<'_, T, Q, R>
where
    T: ToPayload,
    Q: Serialize + Send,
    R: FromPayload,
{
    async fn do_send(&self) -> HttpClientResult<R> {
        let http_cli = &self.client.http_cli;
        let request = self.build_request().await?;

        let s = Instant::now();
        let timeout = self.timeout.unwrap_or(REQUEST_TIMEOUT);

        // send request
        let (status, trace_id, headers, text) = tokio::time::timeout(timeout, async move {
            let resp = http_cli
                .execute(request)
                .await
                .map_err(|err| HttpClientError::Http(err.into()))?;
            let status = resp.status();
            let headers = resp.headers().clone();
            let trace_id = resp
                .headers()
                .get("x-trace-id")
                .and_then(|value| value.to_str().ok())
                .unwrap_or_default()
                .to_string();
            let text = resp
                .text()
                .await
                .map_err(|err| HttpClientError::Http(err.into()))?;
            Ok::<_, HttpClientError>((status, trace_id, headers, text))
        })
        .await
        .map_err(|_| HttpClientError::RequestTimeout)??;

        tracing::info!(duration = ?s.elapsed(), body = %text.as_str(), "http response");

        let data = match serde_json::from_str::<OpenApiResponse>(&text) {
            Ok(resp) if resp.code == 0 => resp.data.ok_or(HttpClientError::UnexpectedResponse),
            Ok(resp) => Err(HttpClientError::OpenApi {
                code: resp.code,
                message: resp.message,
                trace_id,
            }),
            Err(err) if status == StatusCode::OK => {
                Err(HttpClientError::DeserializeResponseBody(err.to_string()))
            }
            Err(_) => Err(HttpClientError::UnexpectedHttpResponse {
                status,
                trace_id,
                headers: Box::new(headers),
                body: text,
            }),
        }?;

        R::parse_from_bytes(data.get().as_bytes())
            .map_err(|err| HttpClientError::DeserializeResponseBody(err.to_string()))
    }

    /// Send the request without automatically retrying an HTTP 429 response.
    pub async fn send_once(self) -> HttpClientResult<R> {
        self.do_send().await
    }

    /// Send request and get the response
    pub async fn send(self) -> HttpClientResult<R> {
        match self.do_send().await {
            Ok(resp) => Ok(resp),
            Err(err) if is_too_many_requests(&err) => {
                let mut last_error = err;
                let mut retry_delay = RETRY_INITIAL_DELAY;

                for _ in 0..RETRY_COUNT {
                    tokio::time::sleep(retry_delay).await;

                    match self.do_send().await {
                        Ok(resp) => return Ok(resp),
                        Err(err) if is_too_many_requests(&err) => {
                            last_error = err;
                            retry_delay =
                                Duration::from_secs_f32(retry_delay.as_secs_f32() * RETRY_FACTOR);
                            continue;
                        }
                        Err(err) => return Err(err),
                    }
                }

                Err(last_error)
            }
            Err(err) => Err(err),
        }
    }
}

fn is_too_many_requests(err: &HttpClientError) -> bool {
    matches!(
        err,
        HttpClientError::BadStatus(StatusCode::TOO_MANY_REQUESTS)
            | HttpClientError::UnexpectedHttpResponse {
                status: StatusCode::TOO_MANY_REQUESTS,
                ..
            }
    )
}

impl<T, Q> RequestBuilder<'_, T, Q, ()>
where
    T: ToPayload,
    Q: Serialize + Send,
{
    /// Send the request with `Accept: text/event-stream` and return a stream of
    /// parsed SSE events, instead of buffering the full response body like
    /// [`send`](RequestBuilder::send) does. There's no automatic 429 retry here
    /// — once a stream starts delivering events it can't be replayed as a
    /// whole; a failure is handed back to the caller to decide whether to
    /// start a new call.
    pub async fn send_events(
        self,
    ) -> HttpClientResult<Pin<Box<dyn Stream<Item = HttpClientResult<SseEvent>> + Send>>> {
        let http_cli = self.client.http_cli.clone();
        let timeout = self.timeout.unwrap_or(REQUEST_TIMEOUT);
        let mut request = self.build_request().await?;
        request
            .headers_mut()
            .insert(ACCEPT, HeaderValue::from_static("text/event-stream"));

        // Only bounds establishing the connection (getting a status/headers
        // back), not the subsequent event-by-event reads below — those can
        // legitimately take as long as the agent takes to answer.
        let resp = tokio::time::timeout(timeout, http_cli.execute(request))
            .await
            .map_err(|_| HttpClientError::RequestTimeout)?
            .map_err(|err| HttpClientError::Http(err.into()))?;
        let status = resp.status();

        if status != StatusCode::OK {
            // Error responses are still a one-shot JSON body ({code, message}),
            // not SSE.
            let trace_id = resp
                .headers()
                .get("x-trace-id")
                .and_then(|value| value.to_str().ok())
                .unwrap_or_default()
                .to_string();
            let text = resp
                .text()
                .await
                .map_err(|err| HttpClientError::Http(err.into()))?;
            return Err(match parse_response_envelope(status, &trace_id, &text) {
                Ok(_) => HttpClientError::UnexpectedResponse,
                Err(err) => err,
            });
        }

        let stream = resp.bytes_stream().eventsource().map(|item| {
            item.map_err(|err| match err {
                eventsource_stream::EventStreamError::Transport(err) => {
                    HttpClientError::Http(err.into())
                }
                err => HttpClientError::Sse(err.to_string()),
            })
        });
        Ok(Box::pin(stream))
    }
}

#[cfg(test)]
mod tests {
    use reqwest::{StatusCode, header::HeaderMap};

    use super::{is_too_many_requests, request_url};
    use crate::HttpClientError;

    #[test]
    fn request_url_stays_on_the_base_endpoint() {
        let base = "https://openapi.longbridge.com";
        let url = request_url(base, "/v1/quote?x=1").expect("a plain path");
        assert_eq!(url.as_str(), "https://openapi.longbridge.com/v1/quote?x=1");
        for path in [
            "",
            "v1/signals",
            ":443/v1/signals",
            ":8443/v1/signals",
            "@openapi.longbridge.com/v1/signals",
            ".evil.com/v1/signals",
        ] {
            assert!(
                matches!(
                    request_url(base, path),
                    Err(HttpClientError::InvalidRequestPath { .. })
                ),
                "{path:?}"
            );
        }
        assert!(
            matches!(
                request_url("not a url", "/v1/quote"),
                Err(HttpClientError::InvalidRequestPath { .. })
            ),
            "base URL that does not parse"
        );
    }

    #[test]
    fn same_endpoint_compares_the_authority() {
        use reqwest::Url;

        use super::same_endpoint;

        let parse = |s: &str| Url::parse(s).expect("a valid URL");
        let base = parse("https://openapi.longbridge.com");
        assert!(same_endpoint(
            &base,
            &parse("https://openapi.longbridge.com:443/v1")
        ));
        for other in [
            "http://openapi.longbridge.com/v1",
            "https://openapi.longbridge.com:8443/v1",
            "https://evil.com/v1",
            "https://user@openapi.longbridge.com/v1",
            "https://:pw@openapi.longbridge.com/v1",
        ] {
            assert!(!same_endpoint(&base, &parse(other)), "{other}");
        }
    }

    #[test]
    fn unexpected_http_response_preserves_original_context() {
        let mut headers = HeaderMap::new();
        headers.insert("server", "awselb/2.0".parse().unwrap());
        let body = "<html><body>Too many IPs in X-Forwarded-For header.</body></html>";
        let err = HttpClientError::UnexpectedHttpResponse {
            status: StatusCode::from_u16(463).unwrap(),
            trace_id: "trace-463".to_string(),
            headers: Box::new(headers),
            body: body.to_string(),
        };

        let HttpClientError::UnexpectedHttpResponse {
            status,
            trace_id,
            headers,
            body: preserved_body,
        } = &err
        else {
            panic!("unexpected error variant");
        };
        assert_eq!(status.as_u16(), 463);
        assert_eq!(trace_id, "trace-463");
        assert_eq!(headers["server"], "awselb/2.0");
        assert_eq!(preserved_body, body);
        assert_eq!(
            err.to_string(),
            format!(
                "unexpected HTTP response: status=463 <unknown status code>, trace_id=trace-463, body={body}"
            )
        );
    }

    async fn built_headers(config: crate::HttpClientConfig) -> HeaderMap {
        let client = crate::HttpClient::new(config.http_url("http://127.0.0.1:1"));
        client
            .request(reqwest::Method::GET, "/v1/test")
            .build_request()
            .await
            .expect("request builds")
            .headers()
            .clone()
    }

    #[tokio::test]
    async fn oauth_token_without_client_id_sends_no_api_key() {
        let config =
            crate::HttpClientConfig::from_oauth(longbridge_oauth::OAuth::from_token("hk_token"));
        let headers = built_headers(config).await;
        assert!(
            !headers.contains_key("x-api-key"),
            "an empty X-Api-Key makes the gateway treat the call as API-key auth"
        );
        assert_eq!(headers["authorization"], "Bearer hk_token");
    }

    #[tokio::test]
    async fn api_key_mode_still_sends_the_api_key() {
        let config = crate::HttpClientConfig::from_apikey("app-key", "secret", "token");
        let headers = built_headers(config).await;
        assert_eq!(headers["x-api-key"], "app-key");
        assert!(headers.contains_key("x-api-signature"), "signed");
    }

    #[test]
    fn rich_rate_limit_response_remains_retryable() {
        let err = HttpClientError::UnexpectedHttpResponse {
            status: StatusCode::TOO_MANY_REQUESTS,
            trace_id: String::new(),
            headers: Box::new(HeaderMap::new()),
            body: "rate limited".to_string(),
        };

        assert!(is_too_many_requests(&err));
    }

    /// The signal APIs are refused for Longbridge Hong Kong accounts before
    /// anything is sent, whatever the spelling of the path.
    mod signals {
        use std::sync::{Arc, Mutex};

        use longbridge_oauth::OAuth;
        use reqwest::Method;
        use serde_json::Value;
        use tokio::io::{AsyncReadExt, AsyncWriteExt};

        use crate::{
            HttpClient, HttpClientConfig, HttpClientError, Json, SIGNALS_NOT_AVAILABLE_CODE,
            SIGNALS_NOT_AVAILABLE_MESSAGE,
            account::samples::{
                INVALID_PATHS, OTHER_PATHS, SIGNALS_PATHS, hong_kong_tokens, other_tokens,
            },
        };

        /// A local server answering every request with an empty success and
        /// recording each request line.
        async fn mock_server() -> (String, Arc<Mutex<Vec<String>>>) {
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
                    let body = r#"{"code":0,"message":"","data":{}}"#;
                    let reply = format!(
                        "HTTP/1.1 200 OK\r\ncontent-type: application/json\r\ncontent-length: {}\r\nconnection: close\r\n\r\n{body}",
                        body.len()
                    );
                    let _ = socket.write_all(reply.as_bytes()).await;
                }
            });
            (format!("http://{addr}"), requests)
        }

        async fn get(client: &HttpClient, path: &str) -> Result<Value, HttpClientError> {
            client
                .request(Method::GET, path)
                .response::<Json<Value>>()
                .send()
                .await
                .map(|resp| resp.0)
        }

        fn assert_refused(result: Result<Value, HttpClientError>, context: &str) {
            match result {
                Err(HttpClientError::OpenApi {
                    code,
                    message,
                    trace_id,
                }) => {
                    assert_eq!(code, SIGNALS_NOT_AVAILABLE_CODE, "{context}");
                    assert_eq!(message, SIGNALS_NOT_AVAILABLE_MESSAGE, "{context}");
                    assert!(message.contains("do not retry"), "{context}");
                    assert!(trace_id.is_empty(), "{context}");
                }
                other => panic!("{context}: expected the signals error, got {other:?}"),
            }
        }

        fn assert_invalid_path(result: Result<Value, HttpClientError>, context: &str) {
            assert!(
                matches!(result, Err(HttpClientError::InvalidRequestPath { .. })),
                "{context}: expected an invalid path error, got {result:?}"
            );
        }

        fn apikey_client(url: &str, token: &str) -> HttpClient {
            HttpClient::new(
                HttpClientConfig::from_apikey("app_key", "app_secret", token).http_url(url),
            )
        }

        fn oauth_client(url: &str, token: &str) -> HttpClient {
            HttpClient::new(
                HttpClientConfig::from_oauth(OAuth::from_token(token.to_string())).http_url(url),
            )
        }

        /// An API-key and an OAuth client for the same token.
        fn clients(url: &str, token: &str) -> [(&'static str, HttpClient); 2] {
            [
                ("api key", apikey_client(url, token)),
                ("oauth", oauth_client(url, token)),
            ]
        }

        #[tokio::test]
        async fn hong_kong_accounts_are_refused() {
            let (url, requests) = mock_server().await;
            for (label, token) in hong_kong_tokens() {
                for (auth, client) in &clients(&url, &token) {
                    for path in SIGNALS_PATHS {
                        assert_refused(
                            get(client, path).await,
                            &format!("{auth} {label} {path:?}"),
                        );
                    }
                    // `send_events` goes through the same check.
                    let events = client
                        .request(Method::GET, "/v1/signals")
                        .send_events()
                        .await;
                    assert!(
                        matches!(
                            events,
                            Err(HttpClientError::OpenApi {
                                code: SIGNALS_NOT_AVAILABLE_CODE,
                                ..
                            })
                        ),
                        "{auth} {label}: send_events refused"
                    );
                }
                // A base URL ending in `/` makes the path sent `//v1/signals`.
                for (auth, client) in &clients(&format!("{url}/"), &token) {
                    assert_refused(
                        get(client, "/v1/signals").await,
                        &format!("{auth} {label}: base URL ending in /"),
                    );
                }
            }
            assert!(
                requests.lock().expect("request log lock").is_empty(),
                "no request sent: {:?}",
                requests.lock().expect("request log lock")
            );
        }

        /// A path that does not start with `/` is refused for every account,
        /// before anything is sent.
        #[tokio::test]
        async fn invalid_paths_are_refused() {
            let (url, requests) = mock_server().await;
            for (label, token) in hong_kong_tokens().into_iter().chain(other_tokens()) {
                for (auth, client) in &clients(&url, &token) {
                    for path in INVALID_PATHS {
                        assert_invalid_path(
                            get(client, path).await,
                            &format!("{auth} {label} {path:?}"),
                        );
                    }
                }
            }
            assert!(
                requests.lock().expect("request log lock").is_empty(),
                "no request sent: {:?}",
                requests.lock().expect("request log lock")
            );
        }

        #[tokio::test]
        async fn other_requests_are_sent() {
            let (url, requests) = mock_server().await;
            let mut expected = 0;
            for (label, token) in hong_kong_tokens() {
                for (auth, client) in &clients(&url, &token) {
                    for path in OTHER_PATHS {
                        get(client, path)
                            .await
                            .unwrap_or_else(|err| panic!("{auth} {label} {path}: {err}"));
                        expected += 1;
                    }
                }
            }
            for (label, token) in other_tokens() {
                for (auth, client) in &clients(&url, &token) {
                    for path in ["/v1/signals", "/v1/signals/abc"] {
                        get(client, path)
                            .await
                            .unwrap_or_else(|err| panic!("{auth} {label} {path}: {err}"));
                        expected += 1;
                    }
                }
            }
            assert_eq!(
                requests.lock().expect("request log lock").len(),
                expected,
                "every allowed request reached the server"
            );
        }
    }
}
