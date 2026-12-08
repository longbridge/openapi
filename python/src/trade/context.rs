use std::sync::Arc;

use longbridge::{
    blocking::TradeContextSync,
    trade::{
        CancelOrderOptions, EstimateMaxPurchaseQuantityOptions,
        EstimateMultiLegAvailableQuantityOptions, EstimateMultiLegOrderLeg,
        GetAllExecutionsOptions, GetCashFlowOptions, GetFundPositionsOptions,
        GetHistoryExecutionsOptions, GetHistoryOrdersOptions, GetOrderDetailOptions,
        GetStockPositionsOptions, GetTodayExecutionsOptions, GetTodayOrdersOptions,
        ReplaceOrderOptions, SubmitMultiLegOrderLeg, SubmitMultiLegOrderOptions,
        SubmitOrderOptions,
    },
};
use parking_lot::Mutex;
use pyo3::{Py, PyAny, PyResult, Python, pyclass, pymethods};

use crate::{
    config::Config,
    decimal::PyDecimal,
    error::ErrorNewType,
    time::{PyDateWrapper, PyInstantWrapper, PyOffsetDateTimeWrapper},
    trade::{
        push::handle_push_event,
        types::{
            AccountBalance, AllExecutionsResponse, BalanceType, CashFlow,
            EstimateMaxPurchaseQuantityResponse, EstimateMultiLegAvailableQuantityResponse,
            Execution, FundPositionsResponse, MarginRatio, MultiLegStrategy, Order, OrderDetail,
            OrderSide, OrderStatus, OrderType, OutsideRTH, ReplaceAttachedParams, RiskAssessment,
            StockPositionsResponse, SubmitAttachedParams, SubmitOrderResponse, TimeInForceType,
            TopicType,
        },
    },
    types::Market,
};

#[derive(Debug, Default)]
pub(crate) struct Callbacks {
    pub(crate) order_changed: Option<Py<PyAny>>,
    pub(crate) grid_order_changed: Option<Py<PyAny>>,
}

#[pyclass]
pub(crate) struct TradeContext {
    ctx: TradeContextSync,
    callbacks: Arc<Mutex<Callbacks>>,
}

#[pymethods]
impl TradeContext {
    #[new]
    fn new(config: &Config) -> Self {
        let config = Arc::new(config.0.clone());
        let callbacks = Arc::new(Mutex::new(Callbacks::default()));
        let ctx = TradeContextSync::new(config, {
            let callbacks = callbacks.clone();
            move |event| {
                handle_push_event(&callbacks.lock(), event, None);
            }
        });
        Self { ctx, callbacks }
    }

    /// Set order changed callback, after receiving the order changed event, it
    /// will call back to this function.
    fn set_on_order_changed(&self, py: Python<'_>, callback: Py<PyAny>) {
        if callback.is_none(py) {
            self.callbacks.lock().order_changed = None;
        } else {
            self.callbacks.lock().order_changed = Some(callback);
        }
    }

    /// Set grid order changed callback, after receiving the grid order changed
    /// event, it will call back to this function.
    fn set_on_grid_order_changed(&self, py: Python<'_>, callback: Py<PyAny>) {
        if callback.is_none(py) {
            self.callbacks.lock().grid_order_changed = None;
        } else {
            self.callbacks.lock().grid_order_changed = Some(callback);
        }
    }

    /// Subscribe
    fn subscribe(&self, topics: Vec<TopicType>) -> PyResult<()> {
        self.ctx
            .subscribe(topics.into_iter().map(Into::into))
            .map_err(ErrorNewType)?;
        Ok(())
    }

    /// Unsubscribe
    fn unsubscribe(&self, topics: Vec<TopicType>) -> PyResult<()> {
        self.ctx
            .unsubscribe(topics.into_iter().map(Into::into))
            .map_err(ErrorNewType)?;
        Ok(())
    }

    /// Get history executions
    #[pyo3(signature = (symbol = None, start_at = None, end_at = None))]
    fn history_executions(
        &self,
        symbol: Option<String>,
        start_at: Option<PyOffsetDateTimeWrapper>,
        end_at: Option<PyOffsetDateTimeWrapper>,
    ) -> PyResult<Vec<Execution>> {
        let mut opts = GetHistoryExecutionsOptions::new();

        if let Some(symbol) = symbol {
            opts = opts.symbol(symbol);
        }
        if let Some(start_at) = start_at {
            opts = opts.start_at(start_at.0);
        }
        if let Some(end_at) = end_at {
            opts = opts.end_at(end_at.0);
        }

        self.ctx
            .history_executions(Some(opts))
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect()
    }

    /// Get today executions
    #[pyo3(signature = (symbol = None, order_id = None))]
    fn today_executions(
        &self,
        symbol: Option<String>,
        order_id: Option<String>,
    ) -> PyResult<Vec<Execution>> {
        let mut opts = GetTodayExecutionsOptions::new();

        if let Some(symbol) = symbol {
            opts = opts.symbol(symbol);
        }
        if let Some(order_id) = order_id {
            opts = opts.order_id(order_id);
        }

        self.ctx
            .today_executions(Some(opts))
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect()
    }

    /// Get all executions
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `history_executions` instead.
    #[pyo3(signature = (symbol = None, order_id = None, start_at = None, end_at = None, page = None))]
    fn all_executions(
        &self,
        symbol: Option<String>,
        order_id: Option<String>,
        start_at: Option<PyOffsetDateTimeWrapper>,
        end_at: Option<PyOffsetDateTimeWrapper>,
        page: Option<u64>,
    ) -> PyResult<AllExecutionsResponse> {
        let mut opts = GetAllExecutionsOptions::new();

        if let Some(symbol) = symbol {
            opts = opts.symbol(symbol);
        }
        if let Some(order_id) = order_id {
            opts = opts.order_id(order_id);
        }
        if let Some(start_at) = start_at {
            opts = opts.start_at(start_at.0);
        }
        if let Some(end_at) = end_at {
            opts = opts.end_at(end_at.0);
        }
        if let Some(page) = page {
            opts = opts.page(page);
        }

        self.ctx
            .all_executions(Some(opts))
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Get history orders
    #[pyo3(signature = (symbol = None, status = None, side = None, market = None, start_at = None, end_at = None))]
    fn history_orders(
        &self,
        symbol: Option<String>,
        status: Option<Vec<OrderStatus>>,
        side: Option<OrderSide>,
        market: Option<Market>,
        start_at: Option<PyOffsetDateTimeWrapper>,
        end_at: Option<PyOffsetDateTimeWrapper>,
    ) -> PyResult<Vec<Order>> {
        let mut opts = GetHistoryOrdersOptions::new();

        if let Some(symbol) = symbol {
            opts = opts.symbol(symbol);
        }
        opts = opts.status(status.unwrap_or_default().into_iter().map(Into::into));
        if let Some(side) = side {
            opts = opts.side(side.into());
        }
        if let Some(market) = market {
            opts = opts.market(market.into());
        }
        if let Some(start_at) = start_at {
            opts = opts.start_at(start_at.0);
        }
        if let Some(end_at) = end_at {
            opts = opts.end_at(end_at.0);
        }

        self.ctx
            .history_orders(Some(opts))
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect()
    }

    /// Get today orders
    #[pyo3(signature = (symbol = None, status = None, side = None, market = None, order_id = None, is_attached = false))]
    fn today_orders(
        &self,
        symbol: Option<String>,
        status: Option<Vec<OrderStatus>>,
        side: Option<OrderSide>,
        market: Option<Market>,
        order_id: Option<String>,
        is_attached: bool,
    ) -> PyResult<Vec<Order>> {
        let mut opts = GetTodayOrdersOptions::new();

        if let Some(symbol) = symbol {
            opts = opts.symbol(symbol);
        }
        opts = opts.status(status.unwrap_or_default().into_iter().map(Into::into));
        if let Some(side) = side {
            opts = opts.side(side.into());
        }
        if let Some(market) = market {
            opts = opts.market(market.into());
        }
        if let Some(order_id) = order_id {
            opts = opts.order_id(order_id);
        }
        if is_attached {
            opts = opts.is_attached();
        }

        self.ctx
            .today_orders(Some(opts))
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect()
    }

    /// Replace order
    #[pyo3(signature = (order_id, quantity, price = None, trigger_price = None, limit_offset = None, trailing_amount = None, trailing_percent = None, limit_depth_level = None, trigger_count = None, monitor_price = None, remark = None, attached_params = None, delayed_until = None, clear_delayed_until = false))]
    #[allow(clippy::too_many_arguments)]
    fn replace_order(
        &self,
        order_id: String,
        quantity: PyDecimal,
        price: Option<PyDecimal>,
        trigger_price: Option<PyDecimal>,
        limit_offset: Option<PyDecimal>,
        trailing_amount: Option<PyDecimal>,
        trailing_percent: Option<PyDecimal>,
        limit_depth_level: Option<i32>,
        trigger_count: Option<i32>,
        monitor_price: Option<PyDecimal>,
        remark: Option<String>,
        attached_params: Option<ReplaceAttachedParams>,
        delayed_until: Option<PyInstantWrapper>,
        clear_delayed_until: bool,
    ) -> PyResult<()> {
        let mut opts = ReplaceOrderOptions::new(order_id, quantity.into());

        if let Some(price) = price {
            opts = opts.price(price.into());
        }
        if let Some(trigger_price) = trigger_price {
            opts = opts.trigger_price(trigger_price.into());
        }
        if let Some(limit_offset) = limit_offset {
            opts = opts.limit_offset(limit_offset.into());
        }
        if let Some(trailing_amount) = trailing_amount {
            opts = opts.trailing_amount(trailing_amount.into());
        }
        if let Some(trailing_percent) = trailing_percent {
            opts = opts.trailing_percent(trailing_percent.into());
        }
        if let Some(limit_depth_level) = limit_depth_level {
            opts = opts.limit_depth_level(limit_depth_level);
        }
        if let Some(trigger_count) = trigger_count {
            opts = opts.trigger_count(trigger_count);
        }
        if let Some(monitor_price) = monitor_price {
            opts = opts.monitor_price(monitor_price.into());
        }
        if let Some(remark) = remark {
            opts = opts.remark(remark);
        }
        if let Some(p) = attached_params {
            opts = opts.attached_params(p.0);
        }
        if clear_delayed_until {
            opts = opts.clear_delayed_until();
        } else if let Some(delayed_until) = delayed_until {
            opts = opts.delayed_until(delayed_until.0);
        }

        self.ctx.replace_order(opts).map_err(ErrorNewType)?;
        Ok(())
    }

    /// Submit order
    #[pyo3(signature = (symbol, order_type, side, submitted_quantity, time_in_force, submitted_price = None, trigger_price = None, limit_offset = None, trailing_amount = None, trailing_percent = None, expire_date = None, outside_rth = None, limit_depth_level = None, trigger_count = None, monitor_price = None, remark = None, client_request_id = None, attached_params = None, delayed_until = None))]
    #[allow(clippy::too_many_arguments)]
    fn submit_order(
        &self,
        symbol: String,
        order_type: OrderType,
        side: OrderSide,
        submitted_quantity: PyDecimal,
        time_in_force: TimeInForceType,
        submitted_price: Option<PyDecimal>,
        trigger_price: Option<PyDecimal>,
        limit_offset: Option<PyDecimal>,
        trailing_amount: Option<PyDecimal>,
        trailing_percent: Option<PyDecimal>,
        expire_date: Option<PyDateWrapper>,
        outside_rth: Option<OutsideRTH>,
        limit_depth_level: Option<i32>,
        trigger_count: Option<i32>,
        monitor_price: Option<PyDecimal>,
        remark: Option<String>,
        client_request_id: Option<String>,
        attached_params: Option<SubmitAttachedParams>,
        delayed_until: Option<PyInstantWrapper>,
    ) -> PyResult<SubmitOrderResponse> {
        let mut opts = SubmitOrderOptions::new(
            symbol,
            order_type.into(),
            side.into(),
            submitted_quantity.into(),
            time_in_force.into(),
        );

        if let Some(submitted_price) = submitted_price {
            opts = opts.submitted_price(submitted_price.into());
        }
        if let Some(trigger_price) = trigger_price {
            opts = opts.trigger_price(trigger_price.into());
        }
        if let Some(limit_offset) = limit_offset {
            opts = opts.limit_offset(limit_offset.into());
        }
        if let Some(trailing_amount) = trailing_amount {
            opts = opts.trailing_amount(trailing_amount.into());
        }
        if let Some(trailing_percent) = trailing_percent {
            opts = opts.trailing_percent(trailing_percent.into());
        }
        if let Some(expire_date) = expire_date {
            opts = opts.expire_date(expire_date.0);
        }
        if let Some(outside_rth) = outside_rth {
            opts = opts.outside_rth(outside_rth.into());
        }
        if let Some(limit_depth_level) = limit_depth_level {
            opts = opts.limit_depth_level(limit_depth_level);
        }
        if let Some(trigger_count) = trigger_count {
            opts = opts.trigger_count(trigger_count);
        }
        if let Some(monitor_price) = monitor_price {
            opts = opts.monitor_price(monitor_price.into());
        }
        if let Some(remark) = remark {
            opts = opts.remark(remark);
        }
        if let Some(id) = client_request_id {
            opts = opts.client_request_id(id);
        }
        if let Some(p) = attached_params {
            opts = opts.attached_params(p.0);
        }
        if let Some(delayed_until) = delayed_until {
            opts = opts.delayed_until(delayed_until.0);
        }

        self.ctx
            .submit_order(opts)
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Submit a multi-leg option combination order (such as vertical spreads,
    /// straddles, strangles, collars, etc.). All legs are submitted together
    /// as a single strategy order.
    ///
    /// `legs` is a list of `(symbol, ratio_quantity)` tuples.  Each
    /// `ratio_quantity` must be a positive number: the direction of a leg is
    /// implied by `strategy` together with `side`, not by the sign of the
    /// ratio, and a negative or zero ratio is rejected by the server with
    /// `602001`.
    #[pyo3(signature = (side, order_type, submitted_quantity, strategy, legs, submitted_price = None, remark = None, client_request_id = None, delayed_until = None))]
    #[allow(clippy::too_many_arguments)]
    fn submit_multileg(
        &self,
        side: OrderSide,
        order_type: OrderType,
        submitted_quantity: PyDecimal,
        strategy: MultiLegStrategy,
        legs: Vec<(String, PyDecimal)>,
        submitted_price: Option<PyDecimal>,
        remark: Option<String>,
        client_request_id: Option<String>,
        delayed_until: Option<PyInstantWrapper>,
    ) -> PyResult<SubmitOrderResponse> {
        let legs = legs
            .into_iter()
            .map(|(symbol, ratio_quantity)| {
                SubmitMultiLegOrderLeg::new(symbol, ratio_quantity.into())
            })
            .collect::<Vec<_>>();
        let mut opts = SubmitMultiLegOrderOptions::new(
            side.into(),
            order_type.into(),
            submitted_quantity.into(),
            strategy.into(),
            legs,
        );
        if let Some(submitted_price) = submitted_price {
            opts = opts.submitted_price(submitted_price.into());
        }
        if let Some(remark) = remark {
            opts = opts.remark(remark);
        }
        if let Some(id) = client_request_id {
            opts = opts.client_request_id(id);
        }
        if let Some(delayed_until) = delayed_until {
            opts = opts.delayed_until(delayed_until.0);
        }
        self.ctx
            .submit_multileg(opts)
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Cancel order
    #[pyo3(signature = (order_id, is_attached = false))]
    fn cancel_order(&self, order_id: String, is_attached: bool) -> PyResult<()> {
        let mut opts = CancelOrderOptions::new(order_id);
        if is_attached {
            opts = opts.is_attached();
        }
        self.ctx.cancel_order(opts).map_err(ErrorNewType)?;
        Ok(())
    }

    /// Get account balance
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_cash_and_buy_power` (or `us_asset_overview`) instead.
    #[pyo3(signature = (currency = None))]
    fn account_balance(&self, currency: Option<String>) -> PyResult<Vec<AccountBalance>> {
        self.ctx
            .account_balance(currency.as_deref())
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect::<PyResult<Vec<_>>>()
    }

    /// Get cash flow
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_transaction_history` instead.
    #[pyo3(signature = (start_at, end_at, business_type = None, symbol = None, page = None, size = None))]
    fn cash_flow(
        &self,
        start_at: PyOffsetDateTimeWrapper,
        end_at: PyOffsetDateTimeWrapper,
        business_type: Option<BalanceType>,
        symbol: Option<String>,
        page: Option<usize>,
        size: Option<usize>,
    ) -> PyResult<Vec<CashFlow>> {
        let mut opts = GetCashFlowOptions::new(start_at.0, end_at.0);

        if let Some(business_type) = business_type {
            opts = opts.business_type(business_type.into());
        }
        if let Some(symbol) = symbol {
            opts = opts.symbol(symbol);
        }
        if let Some(page) = page {
            opts = opts.page(page);
        }
        if let Some(size) = size {
            opts = opts.size(size);
        }

        self.ctx
            .cash_flow(opts)
            .map_err(ErrorNewType)?
            .into_iter()
            .map(TryInto::try_into)
            .collect::<PyResult<Vec<_>>>()
    }

    /// Get fund positions
    ///
    /// AP accounts only: US data-center accounts have no fund holdings and
    /// get a region error. No US equivalent.
    #[pyo3(signature = (symbols = None))]
    fn fund_positions(&self, symbols: Option<Vec<String>>) -> PyResult<FundPositionsResponse> {
        self.ctx
            .fund_positions(GetFundPositionsOptions::new().symbols(symbols.unwrap_or_default()))
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Get stock positions
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_asset_overview` (`stock_list`) instead.
    #[pyo3(signature = (symbols = None))]
    fn stock_positions(&self, symbols: Option<Vec<String>>) -> PyResult<StockPositionsResponse> {
        self.ctx
            .stock_positions(GetStockPositionsOptions::new().symbols(symbols.unwrap_or_default()))
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Get margin ratio
    ///
    /// AP accounts only: US data-center accounts get a region error. No US
    /// equivalent; for US margin info see `us_cash_and_buy_power`
    /// (`margin_status`).
    fn margin_ratio(&self, symbol: String) -> PyResult<MarginRatio> {
        self.ctx
            .margin_ratio(symbol)
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Get the risk assessment (suitability questionnaire) result of the
    /// current member
    fn risk_assessment(&self) -> PyResult<RiskAssessment> {
        Ok(self.ctx.risk_assessment().map_err(ErrorNewType)?.into())
    }

    /// Get order detail
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_order_detail` instead.
    #[pyo3(signature = (order_id, is_attached = false))]
    fn order_detail(&self, order_id: String, is_attached: bool) -> PyResult<OrderDetail> {
        let mut opts = GetOrderDetailOptions::new(order_id);
        if is_attached {
            opts = opts.is_attached();
        }
        self.ctx
            .order_detail(opts)
            .map_err(ErrorNewType)?
            .try_into()
    }

    // ── US-market methods ─────────────────────────────────────────────────

    /// Query US order list (returns JSON string). US token required.
    /// symbol: user-facing symbol e.g. "AAPL.US"; action: 0=all/1=buy/2=sell.
    #[pyo3(signature = (symbol = None, action = 0, start_at = 0, end_at = 0, query_type = 0, page = 1, limit = 20))]
    fn us_query_orders(
        &self,
        symbol: Option<String>,
        action: i32,
        start_at: i64,
        end_at: i64,
        query_type: i32,
        page: i32,
        limit: i32,
    ) -> PyResult<String> {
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
        let resp = self.ctx.us_query_orders(opts).map_err(ErrorNewType)?;
        serde_json::to_string(&resp)
            .map_err(|e| pyo3::exceptions::PyValueError::new_err(e.to_string()))
    }
    /// Get US order detail. US token required.
    fn us_order_detail(
        &self,
        order_id: String,
    ) -> PyResult<crate::trade::types::USOrderDetailResponse> {
        Ok(self
            .ctx
            .us_order_detail(order_id)
            .map_err(ErrorNewType)?
            .into())
    }

    /// Get US account asset overview. US token required.
    fn us_asset_overview(&self) -> PyResult<crate::trade::types::USAssetOverview> {
        Ok(self.ctx.us_asset_overview().map_err(ErrorNewType)?.into())
    }

    /// Get US realized P&L. US token required.
    fn us_realized_pl(
        &self,
        currency: String,
        category: Option<String>,
    ) -> PyResult<crate::trade::types::USRealizedPL> {
        Ok(self
            .ctx
            .us_realized_pl(longbridge::trade::GetUSRealizedPLOptions {
                currency,
                category: category.unwrap_or_default(),
            })
            .map_err(ErrorNewType)?
            .into())
    }

    /// Get cash, buying power and margin status for the US account. US token
    /// required.
    #[pyo3(signature = (currency = None))]
    fn us_cash_and_buy_power(
        &self,
        currency: Option<String>,
    ) -> PyResult<crate::trade::types::USCashAndBuyPower> {
        Ok(self
            .ctx
            .us_cash_and_buy_power(currency.as_deref())
            .map_err(ErrorNewType)?
            .into())
    }

    /// Get the quantity of a US holding that is available to trade. US token
    /// required.
    #[pyo3(signature = (symbol, equity_type = None, position_side = None))]
    fn us_available_holding(
        &self,
        symbol: String,
        equity_type: Option<String>,
        position_side: Option<String>,
    ) -> PyResult<crate::trade::types::USAvailableHolding> {
        Ok(self
            .ctx
            .us_available_holding(longbridge::trade::GetUSAvailableHoldingOptions {
                symbol,
                equity_type: equity_type.unwrap_or_default(),
                position_side: position_side.unwrap_or_default(),
            })
            .map_err(ErrorNewType)?
            .into())
    }

    /// Get the US account transaction history. US token required.
    #[pyo3(signature = (start_at, end_at, page = 1, size = 20, types = None, currency = None))]
    fn us_transaction_history(
        &self,
        start_at: PyOffsetDateTimeWrapper,
        end_at: PyOffsetDateTimeWrapper,
        page: i32,
        size: i32,
        types: Option<Vec<String>>,
        currency: Option<String>,
    ) -> PyResult<crate::trade::types::USTransactionHistory> {
        let mut opts = longbridge::trade::GetUSTransactionHistoryOptions::new(start_at.0, end_at.0);
        opts.page = page;
        opts.size = size;
        opts.types = types.unwrap_or_default();
        opts.currency = currency.unwrap_or_default();
        Ok(self
            .ctx
            .us_transaction_history(opts)
            .map_err(ErrorNewType)?
            .into())
    }

    /// Get the exchange rates used by the US account. US token required.
    fn us_exchange_rates(&self) -> PyResult<crate::trade::types::USExchangeRates> {
        Ok(self.ctx.us_exchange_rates().map_err(ErrorNewType)?.into())
    }

    /// Estimating the maximum purchase quantity for Hong Kong and US stocks,
    /// warrants, and options
    #[allow(clippy::too_many_arguments)]
    #[pyo3(signature = (symbol, order_type, side, price = None, currency = None, order_id = None, fractional_shares = false))]
    pub fn estimate_max_purchase_quantity(
        &self,
        symbol: String,
        order_type: OrderType,
        side: OrderSide,
        price: Option<PyDecimal>,
        currency: Option<String>,
        order_id: Option<String>,
        fractional_shares: bool,
    ) -> PyResult<EstimateMaxPurchaseQuantityResponse> {
        let mut opts =
            EstimateMaxPurchaseQuantityOptions::new(symbol, order_type.into(), side.into());

        if let Some(price) = price {
            opts = opts.price(price.into());
        }
        if let Some(currency) = currency {
            opts = opts.currency(currency);
        }
        if let Some(order_id) = order_id {
            opts = opts.order_id(order_id);
        }
        if fractional_shares {
            opts = opts.fractional_shares();
        }

        self.ctx
            .estimate_max_purchase_quantity(opts)
            .map_err(ErrorNewType)?
            .try_into()
    }

    /// Estimate a multi-leg option combination's maximum tradable quantity and
    /// margin impact before submitting the order (US market only).
    #[pyo3(signature = (side, order_type, submitted_quantity, strategy, legs, submitted_price = None))]
    fn estimate_multileg_available_quantity(
        &self,
        side: OrderSide,
        order_type: OrderType,
        submitted_quantity: PyDecimal,
        strategy: MultiLegStrategy,
        legs: Vec<String>,
        submitted_price: Option<PyDecimal>,
    ) -> PyResult<EstimateMultiLegAvailableQuantityResponse> {
        let legs = legs
            .into_iter()
            .map(EstimateMultiLegOrderLeg::new)
            .collect::<Vec<_>>();
        let mut opts = EstimateMultiLegAvailableQuantityOptions::new(
            side.into(),
            order_type.into(),
            submitted_quantity.into(),
            strategy.into(),
            legs,
        );
        if let Some(submitted_price) = submitted_price {
            opts = opts.submitted_price(submitted_price.into());
        }
        self.ctx
            .estimate_multileg_available_quantity(opts)
            .map_err(ErrorNewType)?
            .try_into()
    }
}
