use std::sync::Arc;

use longbridge_httpcli::{
    DcRegion, HttpClient, HttpClientError, Json, Method, account::account_channel,
};
use serde::{Serialize, de::DeserializeOwned};
use tracing::{Subscriber, dispatcher, instrument::WithSubscriber};

use crate::{
    Config, Error, Result,
    asset::{
        BankCard, BankCardsResponse, CouponOrder, CouponOrderType, CouponOrdersResponse,
        CouponsResponse, DepositDetail, DepositsResponse, EddaApplication,
        EddaApplicationsResponse, GetCouponsOptions, GetDepositsOptions, GetRewardRecordsOptions,
        GetStatementListOptions, GetStatementListResponse, GetStatementOptions,
        GetStatementResponse, GetStockTransfersInOptions, GetStockTransfersOutOptions,
        GetWithdrawalsOptions, RewardRecordsResponse, StockTransferInResponse, StockTransferOut,
        StockTransferOutResponse, WithdrawalDetail, WithdrawalsResponse, core,
        requests::{GetCouponOrdersQuery, GetEddaApplicationsQuery},
    },
};

struct InnerAssetContext {
    http_cli: HttpClient,
    log_subscriber: Arc<dyn Subscriber + Send + Sync>,
}

impl Drop for InnerAssetContext {
    fn drop(&mut self) {
        dispatcher::with_default(&self.log_subscriber.clone().into(), || {
            tracing::info!("asset context dropped");
        });
    }
}

/// Asset context
#[derive(Clone)]
pub struct AssetContext(Arc<InnerAssetContext>);

/// A record ID for a detail route, trimmed; an empty one is refused before
/// any request.
fn record_id(id: &str) -> Result<&str> {
    let id = id.trim();
    if id.is_empty() {
        return Err(HttpClientError::empty_argument("id").into());
    }
    Ok(id)
}

/// Whether a detail's `id` means "no record": empty, or the `0` a server
/// emitting unset fields sends for an unset int64.
fn is_unset_id(id: &str) -> bool {
    matches!(id.trim(), "" | "0")
}

/// The query of a route that takes no parameters of its own (only the
/// `account_channel` that [`AssetContext::get_account`] adds).
#[derive(Serialize)]
struct NoQuery {}

impl AssetContext {
    /// Create a `AssetContext`
    pub fn new(config: Arc<Config>) -> Self {
        let log_subscriber = config.create_log_subscriber("asset");

        dispatcher::with_default(&log_subscriber.clone().into(), || {
            tracing::info!(language = ?config.language, "creating asset context");
        });

        let ctx = Self(Arc::new(InnerAssetContext {
            http_cli: config.create_http_client(),
            log_subscriber,
        }));

        dispatcher::with_default(&ctx.0.log_subscriber.clone().into(), || {
            tracing::info!("asset context created");
        });

        ctx
    }

    /// Returns the log subscriber
    #[inline]
    pub fn log_subscriber(&self) -> Arc<dyn Subscriber + Send + Sync> {
        self.0.log_subscriber.clone()
    }

    async fn get<R, Q>(&self, path: &'static str, query: Q) -> Result<R>
    where
        R: DeserializeOwned + Send + Sync + 'static,
        Q: Serialize + Send + Sync,
    {
        Ok(self
            .0
            .http_cli
            .request(Method::GET, path)
            .query_params(query)
            .response::<Json<R>>()
            .send()
            .with_subscriber(self.0.log_subscriber.clone())
            .await?
            .0)
    }

    /// `GET` an account (ATM / reward-center) route. These routes are served
    /// by the AP data center only, so a US-account session fails fast with a
    /// region error instead of reaching a server that rejects it. The
    /// account channel read from the access token is sent as
    /// `account_channel`, as the app does (left out when the token does not
    /// decode).
    async fn get_account<R, Q>(&self, path: &str, query: Q) -> Result<R>
    where
        R: DeserializeOwned + Send + Sync + 'static,
        Q: Serialize + Send + Sync,
    {
        self.get_account_route(path, query, true).await
    }

    /// [`Self::get_account`] with `account_channel` sent only when
    /// `send_channel` is set.
    async fn get_account_route<R, Q>(&self, path: &str, query: Q, send_channel: bool) -> Result<R>
    where
        R: DeserializeOwned + Send + Sync + 'static,
        Q: Serialize + Send + Sync,
    {
        #[derive(Serialize)]
        struct AccountQuery<Q> {
            #[serde(flatten)]
            query: Q,
            #[serde(skip_serializing_if = "Option::is_none")]
            account_channel: Option<String>,
        }

        let account_channel = if send_channel {
            self.0
                .http_cli
                .access_token()
                .await
                .ok()
                .and_then(|token| account_channel(&token))
        } else {
            None
        };
        Ok(self
            .0
            .http_cli
            .request(Method::GET, path)
            .dc_restrict(DcRegion::Ap)
            .query_params(AccountQuery {
                query,
                account_channel,
            })
            .response::<Json<R>>()
            .send()
            .with_subscriber(self.0.log_subscriber.clone())
            .await?
            .0)
    }

    /// Get statement data list
    ///
    /// Path: GET /v1/statement/list
    pub async fn statements(
        &self,
        options: GetStatementListOptions,
    ) -> Result<GetStatementListResponse> {
        self.get(core::GET_STATEMENT_DATA_LIST_PATH, options).await
    }

    /// Get statement data download url
    ///
    /// Path: GET /v1/statement/download
    pub async fn statement_download_url(
        &self,
        options: GetStatementOptions,
    ) -> Result<GetStatementResponse> {
        self.get(core::GET_STATEMENT_DATA_DOWNLOAD_URL_PATH, options)
            .await
    }

    /// Get the linked bank cards, with their verification, binding and
    /// authorization (eDDA, bank securities account, FPS) status
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v2/account/bank-cards`
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{Config, asset::AssetContext, oauth::OAuthBuilder};
    ///
    /// # tokio::runtime::Runtime::new().unwrap().block_on(async {
    /// let oauth = OAuthBuilder::new("your-client-id")
    ///     .build(|url| println!("Visit: {url}"))
    ///     .await?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = AssetContext::new(config);
    ///
    /// for card in ctx.bank_cards().await? {
    ///     println!("{} {:?}", card.bank, card.status);
    /// }
    /// # Ok::<_, Box<dyn std::error::Error>>(())
    /// # });
    /// ```
    pub async fn bank_cards(&self) -> Result<Vec<BankCard>> {
        #[derive(Serialize)]
        struct Query {
            from_app_page: &'static str,
        }
        Ok(self
            .get_account::<BankCardsResponse, _>(
                core::BANK_CARDS_PATH,
                Query {
                    from_app_page: "cards",
                },
            )
            .await?
            .list)
    }

    /// Get the eDDA authorization applications of a bank card in one
    /// currency
    ///
    /// `card_id` is [`BankCard::id`]; `currency` is e.g. `HKD` or `USD`.
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v1/account/edda-status`
    pub async fn edda_applications(
        &self,
        card_id: impl Into<String>,
        currency: impl Into<String>,
    ) -> Result<Vec<EddaApplication>> {
        let card_id = card_id.into().trim().to_string();
        if card_id.is_empty() || !card_id.bytes().all(|b| b.is_ascii_digit()) {
            return Err(Error::ParseField {
                name: "card_id",
                error: format!(
                    "edda_applications requires the numeric bank card id (BankCard::id), got {card_id:?}"
                ),
            });
        }
        let query = GetEddaApplicationsQuery {
            card_id,
            currency: currency.into().trim().to_uppercase(),
        };
        Ok(self
            .get_account::<EddaApplicationsResponse, _>(core::EDDA_STATUS_PATH, query)
            .await?
            .0)
    }

    /// Get stock transfer-in applications (another broker → this account)
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v1/account/stock-transfers/in`
    pub async fn stock_transfers_in(
        &self,
        options: impl Into<Option<GetStockTransfersInOptions>>,
    ) -> Result<StockTransferInResponse> {
        self.get_account(
            core::STOCK_TRANSFERS_IN_PATH,
            options.into().unwrap_or_default(),
        )
        .await
    }

    /// Get stock transfer-out applications (this account → another broker)
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v1/account/stock-transfers/out`
    pub async fn stock_transfers_out(
        &self,
        options: impl Into<Option<GetStockTransfersOutOptions>>,
    ) -> Result<Vec<StockTransferOut>> {
        Ok(self
            .get_account::<StockTransferOutResponse, _>(
                core::STOCK_TRANSFERS_OUT_PATH,
                options.into().unwrap_or_default(),
            )
            .await?
            .records)
    }

    /// Get reward records from the reward center (cash, gifts, coupons, task
    /// rewards)
    ///
    /// The route has no date filter: to find rewards in a time range, page
    /// through the records and filter on their times.
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v1/account/rewards`
    pub async fn reward_records(
        &self,
        options: impl Into<Option<GetRewardRecordsOptions>>,
    ) -> Result<RewardRecordsResponse> {
        self.get_account(core::REWARDS_PATH, options.into().unwrap_or_default())
            .await
    }

    /// Get coupons (reward cards)
    ///
    /// By default lists the coupons that have not expired; see
    /// [`GetCouponsOptions::expired`]. The pinned `top_list` / `bottom_list`
    /// are repeated on every page.
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v1/account/cards`
    pub async fn coupons(
        &self,
        options: impl Into<Option<GetCouponsOptions>>,
    ) -> Result<CouponsResponse> {
        self.get_account(core::COUPONS_PATH, options.into().unwrap_or_default())
            .await
    }

    /// Get the orders a coupon was applied to
    ///
    /// `card_id` is [`crate::asset::Coupon::card_id`] (32 hex characters, not a
    /// bank card ID). The gateway rate-limits this route tightly per member, so
    /// avoid calling it concurrently.
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v1/account/card-orders`
    pub async fn coupon_orders(
        &self,
        card_id: impl Into<String>,
        order_type: CouponOrderType,
    ) -> Result<Vec<CouponOrder>> {
        let card_id = card_id.into().trim().to_string();
        if card_id.len() != 32 || !card_id.bytes().all(|b| b.is_ascii_hexdigit()) {
            let hint = if !card_id.is_empty() && card_id.bytes().all(|b| b.is_ascii_digit()) {
                " (this looks like a bank card id, BankCard::id)"
            } else {
                ""
            };
            return Err(Error::ParseField {
                name: "card_id",
                error: format!(
                    "coupon_orders requires the 32-character coupon id (Coupon::card_id), got {card_id:?}{hint}"
                ),
            });
        }
        let query = GetCouponOrdersQuery {
            card_id,
            order_type: order_type.as_str(),
        };
        Ok(self
            // Like the app and the MCP server, the coupon-orders route is
            // called without an account channel.
            .get_account_route::<CouponOrdersResponse, _>(core::COUPON_ORDERS_PATH, query, false)
            .await?
            .orders)
    }

    /// Get deposit records
    ///
    /// The server's `total` follows the page size rather than the record
    /// count, so it is not returned; [`DepositsResponse::has_more`] reports
    /// a full page instead. The page size is at most 20 and defaults to 20
    /// (see [`GetDepositsOptions::size`]); it is always sent.
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v1/account/deposits`
    pub async fn deposits(
        &self,
        options: impl Into<Option<GetDepositsOptions>>,
    ) -> Result<DepositsResponse> {
        let options = options.into().unwrap_or_default();
        let page_size = options.page_size();
        let mut resp: DepositsResponse = self
            .get_account(core::DEPOSITS_PATH, options.size(page_size))
            .await?;
        resp.has_more = usize::try_from(page_size).is_ok_and(|size| resp.items.len() >= size);
        Ok(resp)
    }

    /// Get withdrawal records
    ///
    /// [`WithdrawalsResponse::has_more`] reports a full page. The page size
    /// is at most 50 and defaults to 20 (see [`GetWithdrawalsOptions::size`]);
    /// it is always sent.
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v1/account/withdrawals`
    pub async fn withdrawals(
        &self,
        options: impl Into<Option<GetWithdrawalsOptions>>,
    ) -> Result<WithdrawalsResponse> {
        let options = options.into().unwrap_or_default();
        let page_size = options.page_size();
        let mut resp: WithdrawalsResponse = self
            .get_account(core::WITHDRAWALS_PATH, options.size(page_size))
            .await?;
        resp.has_more = usize::try_from(page_size).is_ok_and(|size| resp.list.len() >= size);
        Ok(resp)
    }

    /// Get the details of one deposit record
    ///
    /// `id` is a deposit record's [`Deposit::id`] (from
    /// [`Self::deposits`]). Unlike the list, the details carry the reviewer's
    /// note as the app shows it to the customer ([`DepositDetail::remark`];
    /// notes meant for staff are dropped), the receiving and paying banks and
    /// the fee.
    ///
    /// An empty `id` fails before any request with code
    /// [`INVALID_ARGUMENT_CODE`](longbridge_httpcli::INVALID_ARGUMENT_CODE);
    /// an `id` the account has no record of usually fails with the server's
    /// own error code (203501, whose message reads like a server error),
    /// which a real server error can also return, so do not treat it as
    /// proof that the record does not exist. An empty record from the server
    /// fails with
    /// [`RECORD_NOT_FOUND_CODE`](longbridge_httpcli::RECORD_NOT_FOUND_CODE).
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v1/account/deposits/{id}`
    pub async fn deposit_detail(&self, id: impl AsRef<str>) -> Result<DepositDetail> {
        let id = record_id(id.as_ref())?;
        let detail: DepositDetail = self
            .get_account(&core::deposit_detail_path(id), NoQuery {})
            .await?;
        if is_unset_id(&detail.id) {
            return Err(HttpClientError::record_not_found("deposit", id).into());
        }
        Ok(detail)
    }

    /// Get the details of one withdrawal record
    ///
    /// `id` is a withdrawal record's [`Withdrawal::id`] (from
    /// [`Self::withdrawals`]). Unlike the list, the details carry the notes
    /// shown to the customer ([`WithdrawalDetail::admin_remark`],
    /// [`WithdrawalDetail::statement_remark`]), the receiving bank and the
    /// progress steps.
    ///
    /// An empty `id` fails before any request with code
    /// [`INVALID_ARGUMENT_CODE`](longbridge_httpcli::INVALID_ARGUMENT_CODE);
    /// an `id` the account has no record of usually fails with the server's
    /// own error code (2031000, whose message reads "system busy"), which a
    /// real server error can also return, so do not treat it as proof that
    /// the record does not exist. An empty record from the server fails with
    /// [`RECORD_NOT_FOUND_CODE`](longbridge_httpcli::RECORD_NOT_FOUND_CODE).
    ///
    /// AP accounts only: US data-center accounts get a region error.
    ///
    /// Path: `GET /v1/account/withdrawals/{id}`
    pub async fn withdrawal_detail(&self, id: impl AsRef<str>) -> Result<WithdrawalDetail> {
        let id = record_id(id.as_ref())?;
        let detail: WithdrawalDetail = self
            .get_account(&core::withdrawal_detail_path(id), NoQuery {})
            .await?;
        if is_unset_id(&detail.id) {
            return Err(HttpClientError::record_not_found("withdrawal", id).into());
        }
        Ok(detail)
    }
}

#[cfg(test)]
mod tests {
    use longbridge_httpcli::HttpClientError;
    use time::macros::datetime;

    use super::*;
    use crate::{
        Error,
        asset::{DepositState, RewardType, StockTransferInState, StockTransferOutState},
    };

    fn query(value: &impl Serialize) -> serde_json::Value {
        serde_json::to_value(value).expect("options serialize")
    }

    fn json(text: &str) -> serde_json::Value {
        serde_json::from_str(text).expect("valid JSON literal")
    }

    #[test]
    fn account_options_serialize_upstream_names() {
        let q = query(
            &GetStockTransfersInOptions::new()
                .market(" hk ")
                .state(StockTransferInState::Completed)
                .start(datetime!(2026-01-01 0:00 +8))
                .page(2)
                .size(50),
        );
        assert_eq!(
            q,
            json(r#"{"market":"HK","state":3,"start":1767196800,"page":2,"size":50}"#),
            "transfer options"
        );

        let q = query(
            &GetDepositsOptions::new()
                .states([
                    DepositState::Processing,
                    DepositState::Unknown,
                    DepositState::Failed,
                ])
                .currencies(["usd", "HKD"])
                .start(datetime!(2026-01-01 0:00 +8))
                .end(datetime!(2026-01-01 23:59:59 +8)),
        );
        assert_eq!(
            q,
            json(
                r#"{"states":"0,2","currencies":"USD,HKD","from_date":1767196800,"to_date":1767283199}"#
            ),
            "deposit options"
        );
        assert_eq!(
            query(&GetDepositsOptions::new().size(50)),
            json(r#"{"size":20}"#),
            "deposit page size clamped to 20"
        );
        assert_eq!(
            query(&GetDepositsOptions::new().size(15)),
            json(r#"{"size":15}"#),
            "smaller deposit page size kept"
        );
        assert_eq!(
            query(&GetDepositsOptions::new().size(0)),
            json(r#"{"size":20}"#),
            "zero page size is the default"
        );
        assert_eq!(
            query(&GetDepositsOptions::new().size(-3)),
            json(r#"{"size":20}"#),
            "negative page size is the default"
        );
        assert_eq!(
            GetDepositsOptions::new().page_size(),
            20,
            "default page size"
        );

        let q = query(&GetWithdrawalsOptions::new().start(datetime!(2026-01-01 0:00 +8)));
        assert_eq!(q, json(r#"{"begin":1767196800}"#), "withdrawal options");

        let q = query(
            &GetRewardRecordsOptions::new()
                .page(1)
                .page_size(20)
                .reward_type(RewardType::Coupon),
        );
        assert_eq!(
            q,
            json(r#"{"current":1,"page_size":20,"reward_type":2}"#),
            "reward options"
        );

        let q = query(
            &GetStockTransfersOutOptions::new()
                .state(StockTransferOutState::Failed)
                .end(datetime!(2026-01-01 23:59:59 +8)),
        );
        assert_eq!(
            q,
            json(r#"{"state":6,"end":1767283199}"#),
            "transfer-out state sent as its server code"
        );
        assert_eq!(
            query(&GetStockTransfersInOptions::new().state(StockTransferInState::Failed)),
            json(r#"{"state":8}"#),
            "transfer-in failed is code 8"
        );
        assert_eq!(
            query(&GetStockTransfersInOptions::new().state(StockTransferInState::Unknown)),
            json(r#"{"state":-1}"#),
            "unknown state is not sent"
        );
        assert_eq!(
            query(&GetStockTransfersOutOptions::new()),
            json(r#"{"state":-1}"#),
            "no state filter lists every state instead of leaving the server to read 0 (submitted)"
        );
        assert_eq!(
            query(&GetRewardRecordsOptions::new().reward_type(RewardType::Unknown)),
            json("{}"),
            "unknown reward type is not sent"
        );

        assert_eq!(
            query(&GetCouponsOptions::new()),
            json(r#"{"card_status":-1}"#),
            "valid coupons by default"
        );
        assert_eq!(
            query(
                &GetCouponsOptions::new()
                    .expired(true)
                    .card_type("commission")
            ),
            json(r#"{"card_status":2,"card_type":"commission"}"#),
            "expired coupons"
        );
    }

    /// The account routes send the token's account channel, except the
    /// coupon-orders route (as in the app and the MCP server).
    #[tokio::test(flavor = "multi_thread")]
    async fn account_routes_send_the_account_channel() {
        use tokio::io::{AsyncReadExt, AsyncWriteExt};

        let listener = tokio::net::TcpListener::bind("127.0.0.1:0")
            .await
            .expect("bind a local port");
        let addr = listener.local_addr().expect("local address");
        let server = tokio::spawn(async move {
            let mut lines = Vec::new();
            for _ in 0..2 {
                let (mut socket, _) = listener.accept().await.expect("accept");
                let mut buf = vec![0u8; 8192];
                let n = socket.read(&mut buf).await.expect("read request");
                let body = r#"{"code":0,"message":"","data":{}}"#;
                let reply = format!(
                    "HTTP/1.1 200 OK\r\ncontent-type: application/json\r\ncontent-length: {}\r\nconnection: close\r\n\r\n{body}",
                    body.len()
                );
                socket.write_all(reply.as_bytes()).await.expect("reply");
                let request = String::from_utf8_lossy(&buf[..n]).to_string();
                lines.push(request.lines().next().unwrap_or_default().to_string());
            }
            lines
        });
        // A synthetic unsigned JWT: {"alg":"none"} . {"ac":"lb_test"} . sig
        let token = "eyJhbGciOiJub25lIn0.eyJhYyI6ImxiX3Rlc3QifQ.sig";
        let config = Arc::new(
            Config::from_apikey("app_key", "app_secret", token).http_url(format!("http://{addr}")),
        );
        let ctx = AssetContext::new(config);
        let coupons = ctx.coupons(None).await.expect("coupons");
        assert!(coupons.list.is_empty(), "empty list");
        let orders = ctx
            .coupon_orders("0123456789abcdef0123456789ABCDEF", CouponOrderType::Locked)
            .await
            .expect("coupon orders");
        assert!(orders.is_empty(), "empty list");
        let lines = server.await.expect("server task");
        assert!(
            lines[0].starts_with("GET /v1/account/cards?"),
            "{}",
            lines[0]
        );
        assert!(
            lines[0].contains("card_status=-1"),
            "own query kept: {}",
            lines[0]
        );
        assert!(
            lines[0].contains("account_channel=lb_test"),
            "channel sent: {}",
            lines[0]
        );
        assert!(
            lines[1].starts_with("GET /v1/account/card-orders?"),
            "{}",
            lines[1]
        );
        assert!(
            lines[1].contains("card_id=0123456789abcdef0123456789ABCDEF"),
            "own query kept: {}",
            lines[1]
        );
        assert!(
            !lines[1].contains("account_channel"),
            "no channel on card-orders: {}",
            lines[1]
        );
    }

    /// `has_more` follows the page size actually sent.
    #[tokio::test(flavor = "multi_thread")]
    async fn deposits_report_a_full_page() {
        use tokio::io::{AsyncReadExt, AsyncWriteExt};

        let listener = tokio::net::TcpListener::bind("127.0.0.1:0")
            .await
            .expect("bind a local port");
        let addr = listener.local_addr().expect("local address");
        let server = tokio::spawn(async move {
            let mut lines = Vec::new();
            for count in [20, 15] {
                let (mut socket, _) = listener.accept().await.expect("accept");
                let mut buf = vec![0u8; 8192];
                let n = socket.read(&mut buf).await.expect("read request");
                let items = vec![r#"{"id":"1"}"#; count].join(",");
                let body = format!(r#"{{"code":0,"message":"","data":{{"items":[{items}]}}}}"#);
                let reply = format!(
                    "HTTP/1.1 200 OK\r\ncontent-type: application/json\r\ncontent-length: {}\r\nconnection: close\r\n\r\n{body}",
                    body.len()
                );
                socket.write_all(reply.as_bytes()).await.expect("reply");
                let request = String::from_utf8_lossy(&buf[..n]).to_string();
                lines.push(request.lines().next().unwrap_or_default().to_string());
            }
            lines
        });
        let config = Arc::new(
            Config::from_apikey("app_key", "app_secret", "opaque")
                .http_url(format!("http://{addr}")),
        );
        let ctx = AssetContext::new(config);
        let full = ctx
            .deposits(GetDepositsOptions::new().size(50))
            .await
            .expect("deposits");
        assert_eq!(full.items.len(), 20, "a full capped page");
        assert!(
            full.has_more,
            "size 50 is sent as 20, so 20 records is a full page"
        );
        let short = ctx.deposits(None).await.expect("deposits");
        assert!(!short.has_more, "15 of the default 20 is the last page");
        let lines = server.await.expect("server task");
        assert!(
            lines[0].contains("size=20"),
            "capped size sent: {}",
            lines[0]
        );
        assert!(
            lines[1].contains("size=20"),
            "default size sent: {}",
            lines[1]
        );
        assert!(
            !lines[1].contains("account_channel"),
            "an opaque token sends no channel: {}",
            lines[1]
        );
    }

    /// Card ids are checked before anything is sent.
    #[tokio::test(flavor = "multi_thread")]
    async fn card_ids_are_checked_locally() {
        // Port 9 (discard) is never reached: validation fails first.
        let config = Arc::new(
            Config::from_apikey("app_key", "app_secret", "opaque").http_url("http://127.0.0.1:9"),
        );
        let ctx = AssetContext::new(config);
        let err = ctx
            .edda_applications("ab12", "HKD")
            .await
            .expect_err("non-numeric bank card id");
        assert!(
            matches!(
                &err,
                Error::ParseField {
                    name: "card_id",
                    ..
                }
            ),
            "{err}"
        );
        assert!(err.to_string().contains("numeric bank card id"), "{err}");
        let err = ctx
            .coupon_orders("493082", CouponOrderType::Settled)
            .await
            .expect_err("bank card id passed as a coupon id");
        assert!(
            err.to_string().contains("32-character coupon id")
                && err.to_string().contains("looks like a bank card id"),
            "{err}"
        );
        let err = ctx
            .coupon_orders("zz", CouponOrderType::Settled)
            .await
            .expect_err("not hex");
        assert!(!err.to_string().contains("bank card"), "no hint: {err}");
    }

    /// Withdrawals report a full page of the size actually sent.
    #[tokio::test(flavor = "multi_thread")]
    async fn withdrawals_report_a_full_page() {
        use tokio::io::{AsyncReadExt, AsyncWriteExt};

        let listener = tokio::net::TcpListener::bind("127.0.0.1:0")
            .await
            .expect("bind a local port");
        let addr = listener.local_addr().expect("local address");
        let server = tokio::spawn(async move {
            let mut lines = Vec::new();
            for count in [50, 3] {
                let (mut socket, _) = listener.accept().await.expect("accept");
                let mut buf = vec![0u8; 8192];
                let n = socket.read(&mut buf).await.expect("read request");
                let items = vec![r#"{"id":"w"}"#; count].join(",");
                let body =
                    format!(r#"{{"code":0,"message":"","data":{{"list":[{items}],"total":99}}}}"#);
                let reply = format!(
                    "HTTP/1.1 200 OK\r\ncontent-type: application/json\r\ncontent-length: {}\r\nconnection: close\r\n\r\n{body}",
                    body.len()
                );
                socket.write_all(reply.as_bytes()).await.expect("reply");
                let request = String::from_utf8_lossy(&buf[..n]).to_string();
                lines.push(request.lines().next().unwrap_or_default().to_string());
            }
            lines
        });
        let config = Arc::new(
            Config::from_apikey("app_key", "app_secret", "opaque")
                .http_url(format!("http://{addr}")),
        );
        let ctx = AssetContext::new(config);
        let full = ctx
            .withdrawals(GetWithdrawalsOptions::new().size(80))
            .await
            .expect("withdrawals");
        assert!(full.has_more, "size 80 is sent as 50, and 50 came back");
        assert_eq!(full.total, 99, "total kept");
        let short = ctx.withdrawals(None).await.expect("withdrawals");
        assert!(!short.has_more, "3 of the default 20");
        let lines = server.await.expect("server task");
        assert!(
            lines[0].contains("size=50"),
            "capped size sent: {}",
            lines[0]
        );
        assert!(
            lines[1].contains("size=20"),
            "default size sent: {}",
            lines[1]
        );
    }

    /// The detail routes put the record ID in the path as one segment, keep
    /// the account channel and the AP-only restriction of the list routes.
    #[tokio::test(flavor = "multi_thread")]
    async fn detail_routes_put_the_id_in_one_path_segment() {
        use tokio::io::{AsyncReadExt, AsyncWriteExt};

        let listener = tokio::net::TcpListener::bind("127.0.0.1:0")
            .await
            .expect("bind a local port");
        let addr = listener.local_addr().expect("local address");
        let server = tokio::spawn(async move {
            let mut lines = Vec::new();
            for body in [
                r#"{"code":0,"message":"","data":{"id":"2275166","state_code":5,"remark":"r","client_to_see_remark":true}}"#,
                r#"{"code":0,"message":"","data":{"id":"88","admin_remark":"a"}}"#,
                r#"{"code":0,"message":"","data":{}}"#,
            ] {
                let (mut socket, _) = listener.accept().await.expect("accept");
                let mut buf = vec![0u8; 8192];
                let n = socket.read(&mut buf).await.expect("read request");
                let reply = format!(
                    "HTTP/1.1 200 OK\r\ncontent-type: application/json\r\ncontent-length: {}\r\nconnection: close\r\n\r\n{body}",
                    body.len()
                );
                socket.write_all(reply.as_bytes()).await.expect("reply");
                let request = String::from_utf8_lossy(&buf[..n]).to_string();
                lines.push(request.lines().next().unwrap_or_default().to_string());
            }
            lines
        });
        let config = Arc::new(
            Config::from_apikey("app_key", "app_secret", "opaque")
                .http_url(format!("http://{addr}")),
        );
        let ctx = AssetContext::new(config);
        let deposit = ctx.deposit_detail("2275166").await.expect("deposit detail");
        assert_eq!(deposit.remark.as_deref(), Some("r"), "remark");
        let withdrawal = ctx
            .withdrawal_detail("88")
            .await
            .expect("withdrawal detail");
        assert_eq!(withdrawal.admin_remark, "a", "admin remark");
        let empty = ctx.deposit_detail("../withdrawals").await;
        assert!(
            matches!(
                empty,
                Err(Error::HttpClient(HttpClientError::OpenApi { code, .. }))
                    if code == longbridge_httpcli::RECORD_NOT_FOUND_CODE
            ),
            "an empty record is not found, not a blank detail: {empty:?}"
        );
        for blank in ["", "  "] {
            let err = ctx.withdrawal_detail(blank).await;
            assert!(
                matches!(
                    err,
                    Err(Error::HttpClient(HttpClientError::OpenApi { code, .. }))
                        if code == longbridge_httpcli::INVALID_ARGUMENT_CODE
                ),
                "a blank id is refused before any request: {err:?}"
            );
        }
        let lines = server.await.expect("server task");
        assert!(
            lines[0].starts_with("GET /v1/account/deposits/2275166"),
            "{}",
            lines[0]
        );
        assert!(
            lines[1].starts_with("GET /v1/account/withdrawals/88"),
            "{}",
            lines[1]
        );
        assert!(
            lines[2].starts_with("GET /v1/account/deposits/%2E%2E%2Fwithdrawals"),
            "id percent-encoded: {}",
            lines[2]
        );
    }

    #[test]
    fn an_unset_detail_id_is_no_record() {
        for unset in ["", " ", "0"] {
            assert!(is_unset_id(unset), "{unset:?}");
        }
        for set in ["1", "2275166", "00"] {
            assert!(!is_unset_id(set), "{set:?}");
        }
    }

    /// The detail routes are AP only, as the lists are.
    #[tokio::test(flavor = "multi_thread")]
    async fn detail_routes_reject_us_token() {
        let config = Arc::new(Config::from_apikey("us_app_key", "app_secret", "us_token"));
        let ctx = AssetContext::new(config);
        for result in [
            ctx.deposit_detail("1").await.map(|_| ()),
            ctx.withdrawal_detail("1").await.map(|_| ()),
        ] {
            assert!(
                matches!(
                    result,
                    Err(Error::HttpClient(
                        HttpClientError::DcRegionRestricted { .. }
                    ))
                ),
                "expected DcRegionRestricted, got {result:?}"
            );
        }
    }

    /// The account routes are served by the AP data center only.
    #[tokio::test(flavor = "multi_thread")]
    async fn account_endpoints_reject_us_token() {
        let config = Arc::new(Config::from_apikey("us_app_key", "app_secret", "us_token"));
        let ctx = AssetContext::new(config);
        match ctx.bank_cards().await {
            Err(Error::HttpClient(HttpClientError::DcRegionRestricted {
                path, required, ..
            })) => {
                assert_eq!(path, core::BANK_CARDS_PATH, "restricted path mismatch");
                assert_eq!(required, DcRegion::Ap, "expected AP-only restriction");
            }
            other => panic!("expected DcRegionRestricted, got {other:?}"),
        }
        match ctx.deposits(None).await {
            Err(Error::HttpClient(HttpClientError::DcRegionRestricted { path, .. })) => {
                assert_eq!(path, core::DEPOSITS_PATH, "restricted path mismatch");
            }
            other => panic!("expected DcRegionRestricted, got {other:?}"),
        }
    }
}
