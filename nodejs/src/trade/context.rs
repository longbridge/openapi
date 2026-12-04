use std::sync::Arc;

use longbridge::trade::{GetFundPositionsOptions, GetStockPositionsOptions, PushEvent};
use napi::{Result, bindgen_prelude::*, threadsafe_function::ThreadsafeFunctionCallMode};
use parking_lot::Mutex;

use crate::{
    config::Config,
    error::ErrorNewType,
    trade::{
        requests::{
            EstimateMaxPurchaseQuantityOptions, EstimateMultiLegAvailableQuantityOptions,
            GetAllExecutionsOptions, GetCashFlowOptions, GetHistoryExecutionsOptions,
            GetHistoryOrdersOptions, GetTodayExecutionsOptions, GetTodayOrdersOptions,
            GetUSTransactionHistoryOptions, ReplaceOrderOptions, SubmitMultiLegOrderOptions,
            SubmitOrderOptions,
        },
        types::{
            AccountBalance, AllExecutionsResponse, CashFlow, EstimateMaxPurchaseQuantityResponse,
            EstimateMultiLegAvailableQuantityResponse, Execution, FundPositionsResponse,
            MarginRatio, Order, OrderDetail, PushGridOrderChanged, PushOrderChanged,
            RiskAssessment, StockPositionsResponse, SubmitOrderResponse, TopicType,
        },
    },
    utils::JsCallback,
};

#[derive(Default)]
struct Callbacks {
    order_changed: Option<JsCallback<PushOrderChanged>>,
    grid_order_changed: Option<JsCallback<PushGridOrderChanged>>,
}

/// Trade context
#[napi_derive::napi]
#[derive(Clone)]
pub struct TradeContext {
    ctx: longbridge::trade::TradeContext,
    callbacks: Arc<Mutex<Callbacks>>,
}

#[napi_derive::napi]
impl TradeContext {
    #[napi]
    pub fn new(config: &Config) -> TradeContext {
        let callbacks = Arc::new(Mutex::new(Callbacks::default()));
        let (ctx, mut receiver) = longbridge::trade::TradeContext::new(Arc::new(config.0.clone()));

        longbridge::runtime_handle().spawn({
            let callbacks = callbacks.clone();
            async move {
                while let Some(msg) = receiver.recv().await {
                    let callbacks = callbacks.lock();
                    match msg {
                        PushEvent::OrderChanged(order_changed) => match order_changed.try_into() {
                            Ok(order_changed) => {
                                if let Some(callback) = &callbacks.order_changed {
                                    callback.call(
                                        Ok(order_changed),
                                        ThreadsafeFunctionCallMode::Blocking,
                                    );
                                }
                            }
                            Err(e) => {
                                tracing::warn!(
                                    error = %e,
                                    "order changed push event conversion failed"
                                );
                            }
                        },
                        PushEvent::GridOrderChanged(grid_order_changed) => {
                            match grid_order_changed.try_into() {
                                Ok(grid_order_changed) => {
                                    if let Some(callback) = &callbacks.grid_order_changed {
                                        callback.call(
                                            Ok(grid_order_changed),
                                            ThreadsafeFunctionCallMode::Blocking,
                                        );
                                    }
                                }
                                Err(e) => {
                                    tracing::warn!(
                                        error = %e,
                                        "grid order changed push event conversion failed"
                                    );
                                }
                            }
                        }
                    }
                }
            }
        });

        TradeContext { ctx, callbacks }
    }

    /// Set order changed callback, after receiving the order changed event, it
    /// will call back to this function.
    #[napi(ts_args_type = "callback: (err: null | Error, event: PushOrderChanged) => void")]
    pub fn set_on_order_changed(&self, callback: Function<PushOrderChanged, ()>) -> Result<()> {
        self.callbacks.lock().order_changed = Some(
            callback
                .build_threadsafe_function()
                .callee_handled::<true>()
                .build()?,
        );
        Ok(())
    }

    /// Set grid order changed callback, after receiving the grid order changed
    /// event, it will call back to this function.
    #[napi(ts_args_type = "callback: (err: null | Error, event: PushGridOrderChanged) => void")]
    pub fn set_on_grid_order_changed(
        &self,
        callback: Function<PushGridOrderChanged, ()>,
    ) -> Result<()> {
        self.callbacks.lock().grid_order_changed = Some(
            callback
                .build_threadsafe_function()
                .callee_handled::<true>()
                .build()?,
        );
        Ok(())
    }

    /// Subscribe
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const {
    ///   OAuth, Config,
    ///   TradeContext,
    ///   Decimal,
    ///   OrderSide,
    ///   TimeInForceType,
    ///   OrderType,
    ///   TopicType,
    /// } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// ctx.setOnOrderChanged((_, event) => console.log(event.toString()));
    /// await ctx.subscribe([TopicType.Private]);
    /// const resp = await ctx.submitOrder({
    ///   symbol: "700.HK",
    ///   orderType: OrderType.LO,
    ///   side: OrderSide.Buy,
    ///   timeInForce: TimeInForceType.Day,
    ///   submittedPrice: new Decimal("50"),
    ///   submittedQuantity: 200,
    /// });
    /// console.log(resp.toString());
    /// ```
    #[napi]
    pub async fn subscribe(&self, topics: Vec<TopicType>) -> Result<()> {
        self.ctx
            .subscribe(topics.into_iter().map(Into::into))
            .await
            .map_err(ErrorNewType)?;
        Ok(())
    }

    /// Unsubscribe
    #[napi]
    pub async fn unsubscribe(&self, topics: Vec<TopicType>) -> Result<()> {
        self.ctx
            .unsubscribe(topics.into_iter().map(Into::into))
            .await
            .map_err(ErrorNewType)?;
        Ok(())
    }

    /// Get history executions
    ///
    /// `side` may be `Unknown` on Longbridge US accounts.
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.historyExecutions({
    ///   symbol: "700.HK",
    ///   startAt: new Date(2022, 5, 9),
    ///   endAt: new Date(2022, 5, 12),
    /// });
    /// for (let obj of resp) {
    ///   console.log(obj.toString());
    /// }
    /// ```
    #[napi]
    pub async fn history_executions(
        &self,
        opts: Option<GetHistoryExecutionsOptions>,
    ) -> Result<Vec<Execution>> {
        self.ctx
            .history_executions(opts.map(Into::into))
            .await
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect()
    }

    /// Get today executions
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.todayExecutions({ symbol: "700.HK" });
    /// for (let obj of resp) {
    ///   console.log(obj.toString());
    /// }
    /// ```
    #[napi]
    pub async fn today_executions(
        &self,
        opts: Option<GetTodayExecutionsOptions>,
    ) -> Result<Vec<Execution>> {
        self.ctx
            .today_executions(opts.map(Into::into))
            .await
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect()
    }

    /// Get all executions
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `historyExecutions` instead.
    #[napi]
    pub async fn all_executions(
        &self,
        opts: Option<GetAllExecutionsOptions>,
    ) -> Result<AllExecutionsResponse> {
        self.ctx
            .all_executions(opts.map(Into::into))
            .await
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Get history orders
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const {
    ///   OAuth, Config,
    ///   TradeContext,
    ///   OrderStatus,
    ///   OrderSide,
    ///   Market,
    /// } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.historyOrders({
    ///   symbol: "700.HK",
    ///   status: [OrderStatus.Filled, OrderStatus.New],
    ///   side: OrderSide.Buy,
    ///   market: Market.HK,
    ///   startAt: new Date(2022, 5, 9),
    ///   endAt: new Date(2022, 5, 12),
    /// });
    /// for (let obj of resp) {
    ///   console.log(obj.toString());
    /// }
    /// ```
    #[napi]
    pub async fn history_orders(
        &self,
        opts: Option<GetHistoryOrdersOptions>,
    ) -> Result<Vec<Order>> {
        self.ctx
            .history_orders(opts.map(Into::into))
            .await
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect()
    }

    /// Get today orders
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const {
    ///   OAuth, Config,
    ///   TradeContext,
    ///   OrderStatus,
    ///   OrderSide,
    ///   Market,
    /// } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.todayOrders({
    ///   symbol: "700.HK",
    ///   status: [OrderStatus.Filled, OrderStatus.New],
    ///   side: OrderSide.Buy,
    ///   market: Market.HK,
    /// });
    /// for (let obj of resp) {
    ///   console.log(obj.toString());
    /// }
    /// ```
    #[napi]
    pub async fn today_orders(&self, opts: Option<GetTodayOrdersOptions>) -> Result<Vec<Order>> {
        self.ctx
            .today_orders(opts.map(Into::into))
            .await
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect()
    }

    /// Replace order
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext, Decimal } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// await ctx.replaceOrder({
    ///   orderId: "709043056541253632",
    ///   quantity: 100,
    ///   price: new Decimal("300"),
    /// });
    /// ```
    #[napi]
    pub fn replace_order<'env>(
        &self,
        env: &'env Env,
        opts: ReplaceOrderOptions<'env>,
    ) -> Result<PromiseRaw<'env, ()>> {
        let ctx = self.ctx.clone();
        let opts = longbridge::trade::ReplaceOrderOptions::try_from(opts)?;
        env.spawn_future(async move {
            ctx.replace_order(opts).await.map_err(ErrorNewType)?;
            Ok(())
        })
    }

    /// Submit order
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const {
    ///   OAuth, Config,
    ///   TradeContext,
    ///   OrderType,
    ///   OrderSide,
    ///   Decimal,
    ///   TimeInForceType,
    /// } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.submitOrder({
    ///   symbol: "700.HK",
    ///   orderType: OrderType.LO,
    ///   side: OrderSide.Buy,
    ///   timeInForce: TimeInForceType.Day,
    ///   submittedQuantity: 200,
    ///   submittedPrice: new Decimal("300"),
    /// });
    /// console.log(resp.toString());
    /// ```
    #[napi]
    pub fn submit_order<'env>(
        &self,
        env: &'env Env,
        opts: SubmitOrderOptions<'env>,
    ) -> Result<PromiseRaw<'env, SubmitOrderResponse>> {
        let ctx = self.ctx.clone();
        let opts = longbridge::trade::SubmitOrderOptions::try_from(opts)?;
        env.spawn_future(async move {
            let res = ctx.submit_order(opts).await.map_err(ErrorNewType)?;
            SubmitOrderResponse::try_from(res)
        })
    }

    /// Submit a multi-leg option combination order (such as vertical spreads,
    /// straddles, strangles, collars, etc.). All legs are submitted together
    /// as a single strategy order.
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const {
    ///   OAuth, Config,
    ///   TradeContext,
    ///   OrderType,
    ///   OrderSide,
    ///   Decimal,
    ///   MultiLegStrategy,
    /// } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.submitMultileg({
    ///   side: OrderSide.Buy,
    ///   orderType: OrderType.LO,
    ///   submittedQuantity: new Decimal("1"),
    ///   strategy: MultiLegStrategy.VerticalCallSpread,
    ///   submittedPrice: new Decimal("1.5"),
    ///   legs: [
    ///     { symbol: "QQQ260731C764000.US", ratioQuantity: new Decimal("1") },
    ///     { symbol: "QQQ260731C767000.US", ratioQuantity: new Decimal("1") },
    ///   ],
    /// });
    /// console.log(resp.toString());
    /// ```
    #[napi]
    pub fn submit_multileg<'env>(
        &self,
        env: &'env Env,
        opts: SubmitMultiLegOrderOptions<'env>,
    ) -> Result<PromiseRaw<'env, SubmitOrderResponse>> {
        let ctx = self.ctx.clone();
        let opts = longbridge::trade::SubmitMultiLegOrderOptions::try_from(opts)?;
        env.spawn_future(async move {
            let res = ctx.submit_multileg(opts).await.map_err(ErrorNewType)?;
            SubmitOrderResponse::try_from(res)
        })
    }

    /// Cancel order
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// await ctx.cancelOrder("709043056541253632");
    /// ```
    #[napi]
    pub async fn cancel_order(&self, order_id: String, is_attached: Option<bool>) -> Result<()> {
        let mut opts = longbridge::trade::CancelOrderOptions::new(order_id);
        if is_attached.unwrap_or(false) {
            opts = opts.is_attached();
        }
        self.ctx.cancel_order(opts).await.map_err(ErrorNewType)?;
        Ok(())
    }

    /// Get account balance
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `usCashAndBuyPower` (or `usAssetOverview`) instead.
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.accountBalance();
    /// for (let obj of resp) {
    ///   console.log(obj.toString());
    /// }
    /// ```
    #[napi]
    pub async fn account_balance(&self, currency: Option<String>) -> Result<Vec<AccountBalance>> {
        self.ctx
            .account_balance(currency.as_deref())
            .await
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect::<Result<Vec<_>>>()
    }

    /// Get cash flow
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `usTransactionHistory` instead.
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext } = require('longbridge');
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.cashFlow({
    ///   startAt: new Date(2022, 5, 9),
    ///   endAt: new Date(2022, 5, 12),
    /// });
    /// for (let obj of resp) {
    ///   console.log(obj.toString());
    /// }
    /// ```
    #[napi]
    pub async fn cash_flow(&self, opts: GetCashFlowOptions) -> Result<Vec<CashFlow>> {
        self.ctx
            .cash_flow(opts.into())
            .await
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect::<Result<Vec<_>>>()
    }

    /// Get fund positions
    ///
    /// AP accounts only: US data-center accounts have no fund holdings and
    /// get a region error. No US equivalent.
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext } = require('longbridge')
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.fundPositions();
    /// console.log(resp);
    /// ```
    #[napi]
    pub async fn fund_positions(
        &self,
        symbols: Option<Vec<String>>,
    ) -> Result<FundPositionsResponse> {
        self.ctx
            .fund_positions(GetFundPositionsOptions::new().symbols(symbols.unwrap_or_default()))
            .await
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Get stock positions
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `usAssetOverview` (`stockList`) instead.
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext } = require('longbridge')
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.stockPositions();
    /// console.log(resp);
    /// ```
    #[napi]
    pub async fn stock_positions(
        &self,
        symbols: Option<Vec<String>>,
    ) -> Result<StockPositionsResponse> {
        self.ctx
            .stock_positions(GetStockPositionsOptions::new().symbols(symbols.unwrap_or_default()))
            .await
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Get margin ratio
    ///
    /// AP accounts only: US data-center accounts get a region error. No US
    /// equivalent; for US margin info see `usCashAndBuyPower`
    /// (`marginStatus`).
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext } = require('longbridge')
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.marginRatio("700.HK");
    /// console.log(resp);
    /// ```
    #[napi]
    pub async fn margin_ratio(&self, symbol: String) -> Result<MarginRatio> {
        self.ctx
            .margin_ratio(symbol)
            .await
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Get the risk assessment (suitability questionnaire) result of the
    /// current member
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext } = require('longbridge')
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.riskAssessment();
    /// console.log(resp);
    /// ```
    #[napi]
    pub async fn risk_assessment(&self) -> Result<RiskAssessment> {
        Ok(self
            .ctx
            .risk_assessment()
            .await
            .map_err(ErrorNewType)?
            .into())
    }

    /// Get order detail
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `usOrderDetail` instead.
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext } = require('longbridge')
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.orderDetail("701276261045858304");
    /// console.log(resp);
    /// ```
    #[napi]
    pub async fn order_detail(&self, order_id: String) -> Result<OrderDetail> {
        self.ctx
            .order_detail(order_id)
            .await
            .map_err(ErrorNewType)?
            .try_into()
    }

    // ── US-market methods ─────────────────────────────────────────────────

    /// Query US order list. Returns JSON string. US token required.
    /// symbol: user-facing symbol e.g. "AAPL.US"; action: 0=all/1=buy/2=sell.
    #[napi]
    pub fn us_query_orders<'env>(
        &self,
        env: &'env Env,
        symbol: Option<String>,
        action: i32,
        start_at: i64,
        end_at: i64,
        query_type: i32,
        page: i32,
        limit: i32,
    ) -> Result<PromiseRaw<'env, String>> {
        let ctx = self.ctx.clone();
        let opts = longbridge::trade::GetUSHistoryOrders {
            symbol,
            side: match action {
                1 => longbridge::trade::OrderSide::Buy,
                2 => longbridge::trade::OrderSide::Sell,
                _ => longbridge::trade::OrderSide::Unknown,
            },
            start_at,
            end_at,
            query_type,
            page,
            limit,
        };
        env.spawn_future(async move {
            let resp = ctx.us_query_orders(opts).await.map_err(ErrorNewType)?;
            serde_json::to_string(&resp).map_err(|e| napi::Error::from_reason(e.to_string()))
        })
    }

    /// Get US order detail. US token required.
    #[napi]
    pub fn us_order_detail<'env>(
        &self,
        env: &'env Env,
        order_id: String,
    ) -> Result<PromiseRaw<'env, crate::trade::types::USOrderDetailResponse>> {
        let ctx = self.ctx.clone();
        env.spawn_future(async move {
            Ok(ctx
                .us_order_detail(order_id)
                .await
                .map_err(ErrorNewType)?
                .into())
        })
    }

    /// Get US account asset overview. US token required.
    #[napi]
    pub fn us_asset_overview<'env>(
        &self,
        env: &'env Env,
    ) -> Result<PromiseRaw<'env, crate::trade::types::USAssetOverview>> {
        let ctx = self.ctx.clone();
        env.spawn_future(
            async move { Ok(ctx.us_asset_overview().await.map_err(ErrorNewType)?.into()) },
        )
    }

    /// Get US realized P&L. US token required.
    #[napi]
    pub fn us_realized_pl<'env>(
        &self,
        env: &'env Env,
        currency: String,
        category: Option<String>,
    ) -> Result<PromiseRaw<'env, crate::trade::types::USRealizedPL>> {
        let ctx = self.ctx.clone();
        env.spawn_future(async move {
            Ok(ctx
                .us_realized_pl(longbridge::trade::GetUSRealizedPLOptions {
                    currency,
                    category: category.unwrap_or_default(),
                })
                .await
                .map_err(ErrorNewType)?
                .into())
        })
    }

    /// Get cash, buying power and margin status for the US account. US token
    /// required.
    ///
    /// `currency`: optional, e.g. `"USD"`.
    #[napi]
    pub fn us_cash_and_buy_power<'env>(
        &self,
        env: &'env Env,
        currency: Option<String>,
    ) -> Result<PromiseRaw<'env, crate::trade::types::USCashAndBuyPower>> {
        let ctx = self.ctx.clone();
        env.spawn_future(async move {
            Ok(ctx
                .us_cash_and_buy_power(currency.as_deref())
                .await
                .map_err(ErrorNewType)?
                .into())
        })
    }

    /// Get the quantity of a US holding that is available to trade. US token
    /// required.
    ///
    /// `equityType`: `"STOCK"` (default), `"OPTION"` or `"CRYPTO"`;
    /// `positionSide`: `"LONG"` (default) or `"SHORT"`.
    #[napi]
    pub fn us_available_holding<'env>(
        &self,
        env: &'env Env,
        symbol: String,
        equity_type: Option<String>,
        position_side: Option<String>,
    ) -> Result<PromiseRaw<'env, crate::trade::types::USAvailableHolding>> {
        let ctx = self.ctx.clone();
        env.spawn_future(async move {
            Ok(ctx
                .us_available_holding(longbridge::trade::GetUSAvailableHoldingOptions {
                    symbol,
                    equity_type: equity_type.unwrap_or_default(),
                    position_side: position_side.unwrap_or_default(),
                })
                .await
                .map_err(ErrorNewType)?
                .into())
        })
    }

    /// Get the US account transaction history, one page at a time. US token
    /// required.
    #[napi]
    pub fn us_transaction_history<'env>(
        &self,
        env: &'env Env,
        opts: GetUSTransactionHistoryOptions,
    ) -> Result<PromiseRaw<'env, crate::trade::types::USTransactionHistory>> {
        let ctx = self.ctx.clone();
        let opts = opts.into();
        env.spawn_future(async move {
            Ok(ctx
                .us_transaction_history(opts)
                .await
                .map_err(ErrorNewType)?
                .into())
        })
    }

    /// Get the exchange rates used by the US account. US token required.
    #[napi]
    pub fn us_exchange_rates<'env>(
        &self,
        env: &'env Env,
    ) -> Result<PromiseRaw<'env, crate::trade::types::USExchangeRates>> {
        let ctx = self.ctx.clone();
        env.spawn_future(
            async move { Ok(ctx.us_exchange_rates().await.map_err(ErrorNewType)?.into()) },
        )
    }

    #[napi]
    pub async fn order_detail_attached(&self, order_id: String) -> Result<OrderDetail> {
        self.ctx
            .order_detail(longbridge::trade::GetOrderDetailOptions::new(order_id).is_attached())
            .await
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Estimating the maximum purchase quantity for Hong Kong and US stocks,
    /// warrants, and options
    ///
    /// #### Example
    ///
    /// ```javascript
    /// const { OAuth, Config, TradeContext, OrderType, OrderSide } = require('longbridge')
    ///
    /// const oauth = await OAuth.build('your-client-id', (_, url) => console.log('Visit:', url));
    /// const ctx = TradeContext.new(Config.fromOAuth(oauth));
    /// const resp = await ctx.estimateMaxPurchaseQuantity({
    ///   symbol: "700.HK",
    ///   orderType: OrderType.LO,
    ///   side: OrderSide.Buy,
    /// });
    /// console.log(resp);
    /// ```
    #[napi]
    pub fn estimate_max_purchase_quantity<'env>(
        &self,
        env: &'env Env,
        opts: EstimateMaxPurchaseQuantityOptions<'env>,
    ) -> Result<PromiseRaw<'env, EstimateMaxPurchaseQuantityResponse>> {
        let ctx = self.ctx.clone();
        let opts = longbridge::trade::EstimateMaxPurchaseQuantityOptions::from(opts);
        env.spawn_future(async move {
            let res = ctx
                .estimate_max_purchase_quantity(opts)
                .await
                .map_err(ErrorNewType)?;
            EstimateMaxPurchaseQuantityResponse::try_from(res)
        })
    }

    /// Estimate a multi-leg option combination's maximum tradable quantity and
    /// margin impact before submitting the order (US market only).
    #[napi]
    pub fn estimate_multileg_available_quantity<'env>(
        &self,
        env: &'env Env,
        opts: EstimateMultiLegAvailableQuantityOptions<'env>,
    ) -> Result<PromiseRaw<'env, EstimateMultiLegAvailableQuantityResponse>> {
        let ctx = self.ctx.clone();
        let opts = longbridge::trade::EstimateMultiLegAvailableQuantityOptions::from(opts);
        env.spawn_future(async move {
            let res = ctx
                .estimate_multileg_available_quantity(opts)
                .await
                .map_err(ErrorNewType)?;
            EstimateMultiLegAvailableQuantityResponse::try_from(res)
        })
    }
}
