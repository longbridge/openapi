use std::sync::Arc;

use crate::{
    Config, Result,
    blocking::runtime::BlockingRuntime,
    trade::{
        AccountBalance, AllExecutionsResponse, CancelOrderOptions, CashFlow,
        EstimateMaxPurchaseQuantityOptions, EstimateMaxPurchaseQuantityResponse,
        EstimateMultiLegAvailableQuantityOptions, EstimateMultiLegAvailableQuantityResponse,
        Execution, FundPositionsResponse, GetAllExecutionsOptions, GetCashFlowOptions,
        GetFundPositionsOptions, GetHistoryExecutionsOptions, GetHistoryOrdersOptions,
        GetOrderDetailOptions, GetStockPositionsOptions, GetTodayExecutionsOptions,
        GetTodayOrdersOptions, GetUSAvailableHoldingOptions, GetUSHistoryOrders,
        GetUSRealizedPLOptions, GetUSTransactionHistoryOptions, MarginRatio, Order, OrderDetail,
        PushEvent, QueryUSOrdersResponse, ReplaceOrderOptions, RiskAssessment,
        StockPositionsResponse, SubmitMultiLegOrderOptions, SubmitOrderOptions,
        SubmitOrderResponse, TopicType, TradeContext, USAssetOverview, USAvailableHolding,
        USCashAndBuyPower, USExchangeRates, USOrderDetailResponse, USRealizedPL,
        USTransactionHistory,
    },
};

/// Trade context
pub struct TradeContextSync {
    rt: BlockingRuntime<TradeContext>,
}

impl TradeContextSync {
    /// Create a `TradeContextSync` object
    pub fn new<F>(config: Arc<Config>, push_callback: F) -> Self
    where
        F: FnMut(PushEvent) + Send + 'static,
    {
        let rt = BlockingRuntime::try_new(move || Ok(TradeContext::new(config)), push_callback)
            .expect("create trade context");
        Self { rt }
    }

    /// Subscribe topics
    pub fn subscribe<I>(&self, topics: I) -> Result<()>
    where
        I: IntoIterator<Item = TopicType> + Send + 'static,
    {
        self.rt
            .call(move |ctx| async move { ctx.subscribe(topics).await })
    }

    /// Unsubscribe topics
    pub fn unsubscribe<I>(&self, topics: I) -> Result<()>
    where
        I: IntoIterator<Item = TopicType> + Send + 'static,
    {
        self.rt
            .call(move |ctx| async move { ctx.unsubscribe(topics).await })
    }

    /// Get history executions
    ///
    /// `side` may be `Unknown` on Longbridge US accounts.
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{oauth::OAuthBuilder, blocking::TradeContextSync, trade::GetHistoryExecutionsOptions, Config};
    /// use time::macros::datetime;
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth = OAuthBuilder::new("your-client-id")
    ///     .build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let opts = GetHistoryExecutionsOptions::new().symbol("700.HK")
    ///     .start_at(datetime!(2022-05-09 0:00 UTC))
    ///     .end_at(datetime!(2022-05-12 0:00 UTC));
    /// let resp = ctx.history_executions(opts)?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn history_executions(
        &self,
        options: impl Into<Option<GetHistoryExecutionsOptions>> + Send + 'static,
    ) -> Result<Vec<Execution>> {
        self.rt
            .call(move |ctx| async move { ctx.history_executions(options).await })
    }

    /// Get today executions
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{
    ///     Config, blocking::TradeContextSync, oauth::OAuthBuilder, trade::GetTodayExecutionsOptions,
    /// };
    /// use time::macros::datetime;
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let opts = GetTodayExecutionsOptions::new().symbol("700.HK");
    /// let resp = ctx.today_executions(opts)?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn today_executions(
        &self,
        options: impl Into<Option<GetTodayExecutionsOptions>> + Send + 'static,
    ) -> Result<Vec<Execution>> {
        self.rt
            .call(move |ctx| async move { ctx.today_executions(options).await })
    }

    /// Get all executions
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `history_executions` instead.
    pub fn all_executions(
        &self,
        options: impl Into<Option<GetAllExecutionsOptions>> + Send + 'static,
    ) -> Result<AllExecutionsResponse> {
        self.rt
            .call(move |ctx| async move { ctx.all_executions(options).await })
    }

    /// Get history orders
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{
    ///     oauth::OAuthBuilder,
    ///     blocking::TradeContextSync,
    ///     trade::{GetHistoryOrdersOptions, OrderSide, OrderStatus},
    ///     Config, Market,
    /// };
    /// use time::macros::datetime;
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth = OAuthBuilder::new("your-client-id")
    ///     .build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let opts = GetHistoryOrdersOptions::new()
    ///     .symbol("700.HK")
    ///     .status([OrderStatus::Filled, OrderStatus::New])
    ///     .side(OrderSide::Buy)
    ///     .market(Market::HK)
    ///     .start_at(datetime!(2022-05-09 0:00 UTC))
    ///     .end_at(datetime!(2022-05-12 0:00 UTC));
    /// let resp = ctx.history_orders(opts)?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn history_orders(
        &self,
        options: impl Into<Option<GetHistoryOrdersOptions>> + Send + 'static,
    ) -> Result<Vec<Order>> {
        self.rt
            .call(move |ctx| async move { ctx.history_orders(options).await })
    }

    /// Get today orders
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{
    ///     Config, Market,
    ///     blocking::TradeContextSync,
    ///     oauth::OAuthBuilder,
    ///     trade::{GetTodayOrdersOptions, OrderSide, OrderStatus},
    /// };
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let opts = GetTodayOrdersOptions::new()
    ///     .symbol("700.HK")
    ///     .status([OrderStatus::Filled, OrderStatus::New])
    ///     .side(OrderSide::Buy)
    ///     .market(Market::HK);
    /// let resp = ctx.today_orders(opts)?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn today_orders(
        &self,
        options: impl Into<Option<GetTodayOrdersOptions>> + Send + 'static,
    ) -> Result<Vec<Order>> {
        self.rt
            .call(move |ctx| async move { ctx.today_orders(options).await })
    }

    /// Replace order
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{
    ///     Config, blocking::TradeContextSync, decimal, oauth::OAuthBuilder,
    ///     trade::ReplaceOrderOptions,
    /// };
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let opts =
    ///     ReplaceOrderOptions::new("709043056541253632", decimal!(100)).price(decimal!(300i32));
    /// let resp = ctx.replace_order(opts)?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn replace_order(&self, options: ReplaceOrderOptions) -> Result<()> {
        self.rt
            .call(move |ctx| async move { ctx.replace_order(options).await })
    }

    /// Submit order
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{
    ///     Config,
    ///     blocking::TradeContextSync,
    ///     decimal,
    ///     oauth::OAuthBuilder,
    ///     trade::{OrderSide, OrderType, SubmitOrderOptions, TimeInForceType},
    /// };
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let opts = SubmitOrderOptions::new(
    ///     "700.HK",
    ///     OrderType::LO,
    ///     OrderSide::Buy,
    ///     decimal!(200),
    ///     TimeInForceType::Day,
    /// )
    /// .submitted_price(decimal!(50i32));
    /// let resp = ctx.submit_order(opts)?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn submit_order(&self, options: SubmitOrderOptions) -> Result<SubmitOrderResponse> {
        self.rt
            .call(move |ctx| async move { ctx.submit_order(options).await })
    }

    /// Submit a multi-leg option combination order (such as vertical spreads,
    /// straddles, strangles, collars, etc.). All legs are submitted together
    /// as a single strategy order.
    pub fn submit_multileg(
        &self,
        options: SubmitMultiLegOrderOptions,
    ) -> Result<SubmitOrderResponse> {
        self.rt
            .call(move |ctx| async move { ctx.submit_multileg(options).await })
    }

    /// Cancel order
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{Config, blocking::TradeContextSync, oauth::OAuthBuilder};
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// ctx.cancel_order("709043056541253632")?;
    /// # Ok(())
    /// # }
    /// ```
    pub fn cancel_order(
        &self,
        options: impl Into<CancelOrderOptions> + Send + 'static,
    ) -> Result<()> {
        self.rt
            .call(move |ctx| async move { ctx.cancel_order(options).await })
    }

    /// Get account balance
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_cash_and_buy_power` (or `us_asset_overview`) instead.
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{Config, blocking::TradeContextSync, oauth::OAuthBuilder};
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let resp = ctx.account_balance(None)?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn account_balance(&self, currency: Option<&str>) -> Result<Vec<AccountBalance>> {
        let currency = currency.map(ToString::to_string);
        self.rt
            .call(move |ctx| async move { ctx.account_balance(currency.as_deref()).await })
    }

    /// Get cash flow
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_transaction_history` instead.
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{oauth::OAuthBuilder, blocking::TradeContextSync, trade::GetCashFlowOptions, Config};
    /// use time::macros::datetime;
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth = OAuthBuilder::new("your-client-id")
    ///     .build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let opts = GetCashFlowOptions::new(datetime!(2022-05-09 0:00 UTC), datetime!(2022-05-12 0:00 UTC));
    /// let resp = ctx.cash_flow(opts)?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn cash_flow(&self, options: GetCashFlowOptions) -> Result<Vec<CashFlow>> {
        self.rt
            .call(move |ctx| async move { ctx.cash_flow(options).await })
    }

    /// Get fund positions
    ///
    /// AP accounts only: US data-center accounts have no fund holdings and
    /// get a region error. No US equivalent.
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{Config, blocking::TradeContextSync, oauth::OAuthBuilder};
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let resp = ctx.fund_positions(None)?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn fund_positions(
        &self,
        opts: impl Into<Option<GetFundPositionsOptions>> + Send + 'static,
    ) -> Result<FundPositionsResponse> {
        self.rt
            .call(move |ctx| async move { ctx.fund_positions(opts).await })
    }

    /// Get stock positions
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_asset_overview` (`stock_list`) instead.
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{Config, blocking::TradeContextSync, oauth::OAuthBuilder};
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let resp = ctx.stock_positions(None)?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn stock_positions(
        &self,
        opts: impl Into<Option<GetStockPositionsOptions>> + Send + 'static,
    ) -> Result<StockPositionsResponse> {
        self.rt
            .call(move |ctx| async move { ctx.stock_positions(opts).await })
    }

    /// Get margin ratio
    ///
    /// AP accounts only: US data-center accounts get a region error. No US
    /// equivalent; for US margin info see `us_cash_and_buy_power`
    /// (`margin_status`).
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{Config, blocking::TradeContextSync, oauth::OAuthBuilder};
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let resp = ctx.margin_ratio("700.HK")?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn margin_ratio(&self, symbol: impl Into<String> + Send + 'static) -> Result<MarginRatio> {
        self.rt
            .call(move |ctx| async move { ctx.margin_ratio(symbol).await })
    }

    /// Get the risk assessment (suitability questionnaire) result of the
    /// current member
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{Config, blocking::TradeContextSync, oauth::OAuthBuilder};
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let resp = ctx.risk_assessment()?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn risk_assessment(&self) -> Result<RiskAssessment> {
        self.rt
            .call(move |ctx| async move { ctx.risk_assessment().await })
    }

    /// Get order detail
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_order_detail` instead.
    ///
    /// Reference: <https://open.longbridge.com/en/docs/trade/order/order_detail>
    ///
    /// # Examples
    ///
    /// ```no_run
    /// use std::sync::Arc;
    ///
    /// use longbridge::{Config, blocking::TradeContextSync, oauth::OAuthBuilder};
    ///
    /// # fn main() -> Result<(), Box<dyn std::error::Error>> {
    /// let oauth =
    ///     OAuthBuilder::new("your-client-id").build_blocking(|url| println!("Visit: {url}"))?;
    /// let config = Arc::new(Config::from_oauth(oauth));
    /// let ctx = TradeContextSync::new(config, |_| ());
    ///
    /// let resp = ctx.order_detail("701276261045858304")?;
    /// println!("{:?}", resp);
    /// # Ok(())
    /// # }
    /// ```
    pub fn order_detail(
        &self,
        options: impl Into<GetOrderDetailOptions> + Send + 'static,
    ) -> Result<OrderDetail> {
        self.rt
            .call(move |ctx| async move { ctx.order_detail(options).await })
    }

    /// Estimating the maximum purchase quantity for Hong Kong and US stocks,
    /// warrants, and options
    pub fn estimate_max_purchase_quantity(
        &self,
        opts: EstimateMaxPurchaseQuantityOptions,
    ) -> Result<EstimateMaxPurchaseQuantityResponse> {
        self.rt
            .call(move |ctx| async move { ctx.estimate_max_purchase_quantity(opts).await })
    }

    /// Estimate a multi-leg option combination's maximum tradable quantity and
    /// margin impact (blocking).
    pub fn estimate_multileg_available_quantity(
        &self,
        opts: EstimateMultiLegAvailableQuantityOptions,
    ) -> Result<EstimateMultiLegAvailableQuantityResponse> {
        self.rt
            .call(move |ctx| async move { ctx.estimate_multileg_available_quantity(opts).await })
    }

    // ── US-market blocking wrappers
    // ───────────────────────────────────────────

    /// Query the paginated US order list (blocking)
    ///
    /// US token required.
    pub fn us_query_orders(&self, opts: GetUSHistoryOrders) -> Result<QueryUSOrdersResponse> {
        self.rt
            .call(move |ctx| async move { ctx.us_query_orders(opts).await })
    }

    /// Get US order detail (blocking)
    ///
    /// US token required.
    pub fn us_order_detail(
        &self,
        order_id: impl Into<String> + Send + 'static,
    ) -> Result<USOrderDetailResponse> {
        self.rt
            .call(move |ctx| async move { ctx.us_order_detail(order_id).await })
    }

    /// Get the full US account asset overview (blocking)
    ///
    /// US token required.
    pub fn us_asset_overview(&self) -> Result<USAssetOverview> {
        self.rt
            .call(move |ctx| async move { ctx.us_asset_overview().await })
    }

    /// Get realized P&L for the US account (blocking)
    ///
    /// US token required.
    pub fn us_realized_pl(&self, opts: GetUSRealizedPLOptions) -> Result<USRealizedPL> {
        self.rt
            .call(move |ctx| async move { ctx.us_realized_pl(opts).await })
    }

    /// Get cash, buying power and margin status for the US account (blocking)
    ///
    /// US token required.
    pub fn us_cash_and_buy_power(&self, currency: Option<&str>) -> Result<USCashAndBuyPower> {
        let currency = currency.map(ToString::to_string);
        self.rt
            .call(move |ctx| async move { ctx.us_cash_and_buy_power(currency.as_deref()).await })
    }

    /// Get the quantity of a US holding that is available to trade (blocking)
    ///
    /// US token required.
    pub fn us_available_holding(
        &self,
        opts: GetUSAvailableHoldingOptions,
    ) -> Result<USAvailableHolding> {
        self.rt
            .call(move |ctx| async move { ctx.us_available_holding(opts).await })
    }

    /// Get the US account transaction history (blocking)
    ///
    /// US token required.
    pub fn us_transaction_history(
        &self,
        opts: GetUSTransactionHistoryOptions,
    ) -> Result<USTransactionHistory> {
        self.rt
            .call(move |ctx| async move { ctx.us_transaction_history(opts).await })
    }

    /// Get the exchange rates used by the US account (blocking)
    ///
    /// US token required.
    pub fn us_exchange_rates(&self) -> Result<USExchangeRates> {
        self.rt
            .call(move |ctx| async move { ctx.us_exchange_rates().await })
    }
}
