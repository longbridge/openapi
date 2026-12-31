//! Async trade context backed by longbridge's native async API.

use std::sync::Arc;

use longbridge::trade::{
    CancelOrderOptions, EstimateMaxPurchaseQuantityOptions,
    EstimateMultiLegAvailableQuantityOptions, EstimateMultiLegOrderLeg, GetAllExecutionsOptions,
    GetCashFlowOptions, GetFundPositionsOptions, GetHistoryExecutionsOptions,
    GetHistoryOrdersOptions, GetOrderDetailOptions, GetStockPositionsOptions,
    GetTodayExecutionsOptions, GetTodayOrdersOptions, ReplaceOrderOptions, SubmitMultiLegOrderLeg,
    SubmitMultiLegOrderOptions, SubmitOrderOptions, TradeContext,
};
use parking_lot::Mutex;
use pyo3::{prelude::*, types::PyType};

use crate::{
    config::Config,
    decimal::PyDecimal,
    error::ErrorNewType,
    time::{PyDateWrapper, PyInstantWrapper, PyOffsetDateTimeWrapper},
    trade::{
        context::Callbacks,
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

/// Async trade context. Create via `AsyncTradeContext.create(config)`
/// (synchronous, no await needed). Use in asyncio.
#[pyclass]
pub(crate) struct AsyncTradeContext {
    ctx: Arc<TradeContext>,
    callbacks: Arc<Mutex<Callbacks>>,
}

#[pymethods]
impl AsyncTradeContext {
    /// Create an async trade context (synchronous, no await needed).
    /// Pass `loop_=asyncio.get_running_loop()` when using async
    /// callbacks (e.g. `async def` for `set_on_order_changed`) so they are
    /// scheduled.
    #[classmethod]
    #[pyo3(signature = (config, loop_=None))]
    fn create(_cls: &Bound<PyType>, config: &Config, loop_: Option<Bound<PyAny>>) -> Self {
        let config = Arc::new(config.0.clone());
        let event_loop = Arc::new(loop_.map(|l| l.unbind()));
        let (ctx, mut event_rx) = TradeContext::new(config);
        let callbacks = Arc::new(Mutex::new(Callbacks::default()));
        let callbacks_clone = callbacks.clone();
        let event_loop_clone = event_loop.clone();
        pyo3_async_runtimes::tokio::get_runtime().spawn(async move {
            while let Some(event) = event_rx.recv().await {
                pyo3::Python::attach(|py| {
                    let loop_ref = event_loop_clone.as_ref().as_ref().map(|l| l.bind(py));
                    #[allow(clippy::needless_option_as_deref)]
                    handle_push_event(&callbacks_clone.lock(), event, loop_ref.as_deref());
                });
            }
        });
        AsyncTradeContext {
            ctx: Arc::new(ctx),
            callbacks,
        }
    }

    /// Set order changed callback. May be sync or async (coroutines are
    /// scheduled).
    fn set_on_order_changed(&self, py: Python<'_>, callback: Py<PyAny>) {
        if callback.is_none(py) {
            self.callbacks.lock().order_changed = None;
        } else {
            self.callbacks.lock().order_changed = Some(callback);
        }
    }

    /// Set grid order changed callback. May be sync or async (coroutines are
    /// scheduled).
    fn set_on_grid_order_changed(&self, py: Python<'_>, callback: Py<PyAny>) {
        if callback.is_none(py) {
            self.callbacks.lock().grid_order_changed = None;
        } else {
            self.callbacks.lock().grid_order_changed = Some(callback);
        }
    }

    /// Subscribe. Returns awaitable.
    fn subscribe(&self, py: Python<'_>, topics: Vec<TopicType>) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let topics: Vec<longbridge::trade::TopicType> =
            topics.into_iter().map(Into::into).collect();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            ctx.subscribe(topics).await.map_err(ErrorNewType)?;
            Ok(())
        })
        .map(|b| b.unbind())
    }

    /// Unsubscribe. Returns awaitable.
    fn unsubscribe(&self, py: Python<'_>, topics: Vec<TopicType>) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let topics: Vec<longbridge::trade::TopicType> =
            topics.into_iter().map(Into::into).collect();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            ctx.unsubscribe(topics).await.map_err(ErrorNewType)?;
            Ok(())
        })
        .map(|b| b.unbind())
    }

    /// Get history executions. Returns awaitable.
    #[pyo3(signature = (symbol = None, start_at = None, end_at = None))]
    fn history_executions(
        &self,
        py: Python<'_>,
        symbol: Option<String>,
        start_at: Option<PyOffsetDateTimeWrapper>,
        end_at: Option<PyOffsetDateTimeWrapper>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = GetHistoryExecutionsOptions::new();
        if let Some(s) = symbol {
            opts = opts.symbol(s);
        }
        if let Some(s) = start_at {
            opts = opts.start_at(s.0);
        }
        if let Some(e) = end_at {
            opts = opts.end_at(e.0);
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let v = ctx
                .history_executions(Some(opts))
                .await
                .map_err(ErrorNewType)?;
            v.into_iter()
                .map(|x| -> PyResult<Execution> { x.try_into() })
                .collect::<PyResult<Vec<Execution>>>()
        })
        .map(|b| b.unbind())
    }

    /// Get today executions. Returns awaitable.
    #[pyo3(signature = (symbol = None, order_id = None))]
    fn today_executions(
        &self,
        py: Python<'_>,
        symbol: Option<String>,
        order_id: Option<String>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = GetTodayExecutionsOptions::new();
        if let Some(s) = symbol {
            opts = opts.symbol(s);
        }
        if let Some(o) = order_id {
            opts = opts.order_id(o);
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let v = ctx
                .today_executions(Some(opts))
                .await
                .map_err(ErrorNewType)?;
            v.into_iter()
                .map(|x| -> PyResult<Execution> { x.try_into() })
                .collect::<PyResult<Vec<Execution>>>()
        })
        .map(|b| b.unbind())
    }

    /// Get all executions. Returns awaitable.
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `history_executions` instead.
    #[pyo3(signature = (symbol = None, order_id = None, start_at = None, end_at = None, page = None))]
    fn all_executions(
        &self,
        py: Python<'_>,
        symbol: Option<String>,
        order_id: Option<String>,
        start_at: Option<PyOffsetDateTimeWrapper>,
        end_at: Option<PyOffsetDateTimeWrapper>,
        page: Option<u64>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = GetAllExecutionsOptions::new();
        if let Some(s) = symbol {
            opts = opts.symbol(s);
        }
        if let Some(o) = order_id {
            opts = opts.order_id(o);
        }
        if let Some(s) = start_at {
            opts = opts.start_at(s.0);
        }
        if let Some(e) = end_at {
            opts = opts.end_at(e.0);
        }
        if let Some(p) = page {
            opts = opts.page(p);
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: AllExecutionsResponse = ctx
                .all_executions(Some(opts))
                .await
                .map_err(ErrorNewType)?
                .try_into()?;
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Get history orders. Returns awaitable.
    #[allow(clippy::too_many_arguments)]
    #[pyo3(signature = (symbol = None, status = None, side = None, market = None, start_at = None, end_at = None))]
    fn history_orders(
        &self,
        py: Python<'_>,
        symbol: Option<String>,
        status: Option<Vec<OrderStatus>>,
        side: Option<OrderSide>,
        market: Option<Market>,
        start_at: Option<PyOffsetDateTimeWrapper>,
        end_at: Option<PyOffsetDateTimeWrapper>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = GetHistoryOrdersOptions::new();
        if let Some(s) = symbol {
            opts = opts.symbol(s);
        }
        opts = opts.status(status.unwrap_or_default().into_iter().map(Into::into));
        if let Some(s) = side {
            opts = opts.side(s.into());
        }
        if let Some(m) = market {
            opts = opts.market(m.into());
        }
        if let Some(s) = start_at {
            opts = opts.start_at(s.0);
        }
        if let Some(e) = end_at {
            opts = opts.end_at(e.0);
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let v = ctx.history_orders(Some(opts)).await.map_err(ErrorNewType)?;
            v.into_iter()
                .map(|x| -> PyResult<Order> { x.try_into() })
                .collect::<PyResult<Vec<Order>>>()
        })
        .map(|b| b.unbind())
    }

    /// Get today orders. Returns awaitable.
    #[allow(clippy::too_many_arguments)]
    #[pyo3(signature = (symbol = None, status = None, side = None, market = None, order_id = None, is_attached = false))]
    fn today_orders(
        &self,
        py: Python<'_>,
        symbol: Option<String>,
        status: Option<Vec<OrderStatus>>,
        side: Option<OrderSide>,
        market: Option<Market>,
        order_id: Option<String>,
        is_attached: bool,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = GetTodayOrdersOptions::new();
        if let Some(s) = symbol {
            opts = opts.symbol(s);
        }
        opts = opts.status(status.unwrap_or_default().into_iter().map(Into::into));
        if let Some(s) = side {
            opts = opts.side(s.into());
        }
        if let Some(m) = market {
            opts = opts.market(m.into());
        }
        if let Some(o) = order_id {
            opts = opts.order_id(o);
        }
        if is_attached {
            opts = opts.is_attached();
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let v = ctx.today_orders(Some(opts)).await.map_err(ErrorNewType)?;
            v.into_iter()
                .map(|x| -> PyResult<Order> { x.try_into() })
                .collect::<PyResult<Vec<Order>>>()
        })
        .map(|b| b.unbind())
    }

    /// Replace order. Returns awaitable.
    #[pyo3(signature = (order_id, quantity, price = None, trigger_price = None, limit_offset = None, trailing_amount = None, trailing_percent = None, limit_depth_level = None, trigger_count = None, monitor_price = None, remark = None, attached_params = None, delayed_until = None, clear_delayed_until = false))]
    #[allow(clippy::too_many_arguments)]
    fn replace_order(
        &self,
        py: Python<'_>,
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
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = ReplaceOrderOptions::new(order_id, quantity.into());
        if let Some(p) = price {
            opts = opts.price(p.into());
        }
        if let Some(p) = trigger_price {
            opts = opts.trigger_price(p.into());
        }
        if let Some(p) = limit_offset {
            opts = opts.limit_offset(p.into());
        }
        if let Some(p) = trailing_amount {
            opts = opts.trailing_amount(p.into());
        }
        if let Some(p) = trailing_percent {
            opts = opts.trailing_percent(p.into());
        }
        if let Some(l) = limit_depth_level {
            opts = opts.limit_depth_level(l);
        }
        if let Some(c) = trigger_count {
            opts = opts.trigger_count(c);
        }
        if let Some(p) = monitor_price {
            opts = opts.monitor_price(p.into());
        }
        if let Some(r) = remark {
            opts = opts.remark(r);
        }
        if let Some(p) = attached_params {
            opts = opts.attached_params(p.0);
        }
        if clear_delayed_until {
            opts = opts.clear_delayed_until();
        } else if let Some(delayed_until) = delayed_until {
            opts = opts.delayed_until(delayed_until.0);
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            ctx.replace_order(opts).await.map_err(ErrorNewType)?;
            Ok(())
        })
        .map(|b| b.unbind())
    }

    /// Submit order. Returns awaitable.
    #[pyo3(signature = (symbol, order_type, side, submitted_quantity, time_in_force, submitted_price = None, trigger_price = None, limit_offset = None, trailing_amount = None, trailing_percent = None, expire_date = None, outside_rth = None, limit_depth_level = None, trigger_count = None, monitor_price = None, remark = None, client_request_id = None, attached_params = None, delayed_until = None))]
    #[allow(clippy::too_many_arguments)]
    fn submit_order(
        &self,
        py: Python<'_>,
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
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = SubmitOrderOptions::new(
            symbol,
            order_type.into(),
            side.into(),
            submitted_quantity.into(),
            time_in_force.into(),
        );
        if let Some(p) = submitted_price {
            opts = opts.submitted_price(p.into());
        }
        if let Some(p) = trigger_price {
            opts = opts.trigger_price(p.into());
        }
        if let Some(p) = limit_offset {
            opts = opts.limit_offset(p.into());
        }
        if let Some(p) = trailing_amount {
            opts = opts.trailing_amount(p.into());
        }
        if let Some(p) = trailing_percent {
            opts = opts.trailing_percent(p.into());
        }
        if let Some(d) = expire_date {
            opts = opts.expire_date(d.0);
        }
        if let Some(o) = outside_rth {
            opts = opts.outside_rth(o.into());
        }
        if let Some(l) = limit_depth_level {
            opts = opts.limit_depth_level(l);
        }
        if let Some(c) = trigger_count {
            opts = opts.trigger_count(c);
        }
        if let Some(p) = monitor_price {
            opts = opts.monitor_price(p.into());
        }
        if let Some(r) = remark {
            opts = opts.remark(r);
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
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: SubmitOrderResponse = ctx
                .submit_order(opts)
                .await
                .map_err(ErrorNewType)?
                .try_into()?;
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Submit a multi-leg option combination order. Returns awaitable.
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
        py: Python<'_>,
        side: OrderSide,
        order_type: OrderType,
        submitted_quantity: PyDecimal,
        strategy: MultiLegStrategy,
        legs: Vec<(String, PyDecimal)>,
        submitted_price: Option<PyDecimal>,
        remark: Option<String>,
        client_request_id: Option<String>,
        delayed_until: Option<PyInstantWrapper>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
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
        if let Some(p) = submitted_price {
            opts = opts.submitted_price(p.into());
        }
        if let Some(r) = remark {
            opts = opts.remark(r);
        }
        if let Some(id) = client_request_id {
            opts = opts.client_request_id(id);
        }
        if let Some(delayed_until) = delayed_until {
            opts = opts.delayed_until(delayed_until.0);
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: SubmitOrderResponse = ctx
                .submit_multileg(opts)
                .await
                .map_err(ErrorNewType)?
                .try_into()?;
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Cancel order. Returns awaitable.
    #[pyo3(signature = (order_id, is_attached = false))]
    fn cancel_order(
        &self,
        py: Python<'_>,
        order_id: String,
        is_attached: bool,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = CancelOrderOptions::new(order_id);
        if is_attached {
            opts = opts.is_attached();
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            ctx.cancel_order(opts).await.map_err(ErrorNewType)?;
            Ok(())
        })
        .map(|b| b.unbind())
    }

    /// Get account balance. Returns awaitable.
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_cash_and_buy_power` (or `us_asset_overview`) instead.
    #[pyo3(signature = (currency = None))]
    fn account_balance(&self, py: Python<'_>, currency: Option<String>) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let v = ctx
                .account_balance(currency.as_deref())
                .await
                .map_err(ErrorNewType)?;
            v.into_iter()
                .map(|x| -> PyResult<AccountBalance> { x.try_into() })
                .collect::<PyResult<Vec<AccountBalance>>>()
        })
        .map(|b| b.unbind())
    }

    /// Get cash flow. Returns awaitable.
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_transaction_history` instead.
    #[allow(clippy::too_many_arguments)]
    #[pyo3(signature = (start_at, end_at, business_type = None, symbol = None, page = None, size = None))]
    fn cash_flow(
        &self,
        py: Python<'_>,
        start_at: PyOffsetDateTimeWrapper,
        end_at: PyOffsetDateTimeWrapper,
        business_type: Option<BalanceType>,
        symbol: Option<String>,
        page: Option<usize>,
        size: Option<usize>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = GetCashFlowOptions::new(start_at.0, end_at.0);
        if let Some(b) = business_type {
            opts = opts.business_type(b.into());
        }
        if let Some(s) = symbol {
            opts = opts.symbol(s);
        }
        if let Some(p) = page {
            opts = opts.page(p);
        }
        if let Some(s) = size {
            opts = opts.size(s);
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let v = ctx.cash_flow(opts).await.map_err(ErrorNewType)?;
            v.into_iter()
                .map(|x| -> PyResult<CashFlow> { x.try_into() })
                .collect::<PyResult<Vec<CashFlow>>>()
        })
        .map(|b| b.unbind())
    }

    /// Get fund positions. Returns awaitable.
    ///
    /// AP accounts only: US data-center accounts have no fund holdings and
    /// get a region error. No US equivalent.
    #[pyo3(signature = (symbols = None))]
    fn fund_positions(&self, py: Python<'_>, symbols: Option<Vec<String>>) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let opts = GetFundPositionsOptions::new().symbols(symbols.unwrap_or_default());
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: FundPositionsResponse = ctx
                .fund_positions(opts)
                .await
                .map_err(ErrorNewType)?
                .try_into()?;
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Get stock positions. Returns awaitable.
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_asset_overview` (`stock_list`) instead.
    #[pyo3(signature = (symbols = None))]
    fn stock_positions(&self, py: Python<'_>, symbols: Option<Vec<String>>) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let opts = GetStockPositionsOptions::new().symbols(symbols.unwrap_or_default());
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: StockPositionsResponse = ctx
                .stock_positions(opts)
                .await
                .map_err(ErrorNewType)?
                .try_into()?;
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Get margin ratio. Returns awaitable.
    ///
    /// AP accounts only: US data-center accounts get a region error. No US
    /// equivalent; for US margin info see `us_cash_and_buy_power`
    /// (`margin_status`).
    fn margin_ratio(&self, py: Python<'_>, symbol: String) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: MarginRatio = ctx
                .margin_ratio(symbol)
                .await
                .map_err(ErrorNewType)?
                .try_into()?;
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Get the risk assessment (suitability questionnaire) result of the
    /// current member. Returns awaitable.
    fn risk_assessment(&self, py: Python<'_>) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: RiskAssessment = ctx.risk_assessment().await.map_err(ErrorNewType)?.into();
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Get order detail. Returns awaitable.
    ///
    /// AP accounts only: US data-center accounts get a region error; use
    /// `us_order_detail` instead.
    #[pyo3(signature = (order_id, is_attached = false))]
    fn order_detail(
        &self,
        py: Python<'_>,
        order_id: String,
        is_attached: bool,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = GetOrderDetailOptions::new(order_id);
        if is_attached {
            opts = opts.is_attached();
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: OrderDetail = ctx
                .order_detail(opts)
                .await
                .map_err(ErrorNewType)?
                .try_into()?;
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    // ── US-market async methods ───────────────────────────────────────────

    /// Query US order list (JSON string). US token required. Returns awaitable.
    /// symbol: user-facing symbol e.g. "AAPL.US"; action: 0=all/1=buy/2=sell.
    #[pyo3(signature = (symbol = None, action = 0, start_at = 0, end_at = 0, query_type = 0, page = 1, limit = 20))]
    fn us_query_orders(
        &self,
        py: Python<'_>,
        symbol: Option<String>,
        action: i32,
        start_at: i64,
        end_at: i64,
        query_type: i32,
        page: i32,
        limit: i32,
    ) -> PyResult<Py<PyAny>> {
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
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let resp = ctx.us_query_orders(opts).await.map_err(ErrorNewType)?;
            let s = serde_json::to_string(&resp)
                .map_err(|e| pyo3::exceptions::PyValueError::new_err(e.to_string()))?;
            Ok(s)
        })
        .map(|b| b.unbind())
    }

    /// Get US order detail. US token required. Returns awaitable.
    fn us_order_detail(&self, py: Python<'_>, order_id: String) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let resp: crate::trade::types::USOrderDetailResponse = ctx
                .us_order_detail(order_id)
                .await
                .map_err(ErrorNewType)?
                .into();
            Ok(resp)
        })
        .map(|b| b.unbind())
    }

    /// Get US account asset overview. US token required. Returns awaitable.
    fn us_asset_overview(&self, py: Python<'_>) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: crate::trade::types::USAssetOverview =
                ctx.us_asset_overview().await.map_err(ErrorNewType)?.into();
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Get US realized P&L. US token required. Returns awaitable.
    fn us_realized_pl(
        &self,
        py: Python<'_>,
        currency: String,
        category: Option<String>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: crate::trade::types::USRealizedPL = ctx
                .us_realized_pl(longbridge::trade::GetUSRealizedPLOptions {
                    currency,
                    category: category.unwrap_or_default(),
                })
                .await
                .map_err(ErrorNewType)?
                .into();
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Get cash, buying power and margin status for the US account. US token
    /// required. Returns awaitable.
    #[pyo3(signature = (currency = None))]
    fn us_cash_and_buy_power(
        &self,
        py: Python<'_>,
        currency: Option<String>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: crate::trade::types::USCashAndBuyPower = ctx
                .us_cash_and_buy_power(currency.as_deref())
                .await
                .map_err(ErrorNewType)?
                .into();
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Get the quantity of a US holding that is available to trade. US token
    /// required. Returns awaitable.
    #[pyo3(signature = (symbol, equity_type = None, position_side = None))]
    fn us_available_holding(
        &self,
        py: Python<'_>,
        symbol: String,
        equity_type: Option<String>,
        position_side: Option<String>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: crate::trade::types::USAvailableHolding = ctx
                .us_available_holding(longbridge::trade::GetUSAvailableHoldingOptions {
                    symbol,
                    equity_type: equity_type.unwrap_or_default(),
                    position_side: position_side.unwrap_or_default(),
                })
                .await
                .map_err(ErrorNewType)?
                .into();
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Get the US account transaction history. US token required. Returns
    /// awaitable.
    #[allow(clippy::too_many_arguments)]
    #[pyo3(signature = (start_at, end_at, page = 1, size = 20, types = None, currency = None))]
    fn us_transaction_history(
        &self,
        py: Python<'_>,
        start_at: PyOffsetDateTimeWrapper,
        end_at: PyOffsetDateTimeWrapper,
        page: i32,
        size: i32,
        types: Option<Vec<String>>,
        currency: Option<String>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts = longbridge::trade::GetUSTransactionHistoryOptions::new(start_at.0, end_at.0);
        opts.page = page;
        opts.size = size;
        opts.types = types.unwrap_or_default();
        opts.currency = currency.unwrap_or_default();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: crate::trade::types::USTransactionHistory = ctx
                .us_transaction_history(opts)
                .await
                .map_err(ErrorNewType)?
                .into();
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Get the exchange rates used by the US account. US token required.
    /// Returns awaitable.
    fn us_exchange_rates(&self, py: Python<'_>) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: crate::trade::types::USExchangeRates =
                ctx.us_exchange_rates().await.map_err(ErrorNewType)?.into();
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Estimate max purchase quantity. Returns awaitable.
    #[allow(clippy::too_many_arguments)]
    #[pyo3(signature = (symbol, order_type, side, price = None, currency = None, order_id = None, fractional_shares = false))]
    fn estimate_max_purchase_quantity(
        &self,
        py: Python<'_>,
        symbol: String,
        order_type: OrderType,
        side: OrderSide,
        price: Option<PyDecimal>,
        currency: Option<String>,
        order_id: Option<String>,
        fractional_shares: bool,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
        let mut opts =
            EstimateMaxPurchaseQuantityOptions::new(symbol, order_type.into(), side.into());
        if let Some(p) = price {
            opts = opts.price(p.into());
        }
        if let Some(c) = currency {
            opts = opts.currency(c);
        }
        if let Some(o) = order_id {
            opts = opts.order_id(o);
        }
        if fractional_shares {
            opts = opts.fractional_shares();
        }
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: EstimateMaxPurchaseQuantityResponse = ctx
                .estimate_max_purchase_quantity(opts)
                .await
                .map_err(ErrorNewType)?
                .try_into()?;
            Ok(r)
        })
        .map(|b| b.unbind())
    }

    /// Estimate a multi-leg option combination's maximum tradable quantity and
    /// margin impact before submitting the order (US market only).
    #[allow(clippy::too_many_arguments)]
    #[pyo3(signature = (side, order_type, submitted_quantity, strategy, legs, submitted_price = None))]
    fn estimate_multileg_available_quantity(
        &self,
        py: Python<'_>,
        side: OrderSide,
        order_type: OrderType,
        submitted_quantity: PyDecimal,
        strategy: MultiLegStrategy,
        legs: Vec<String>,
        submitted_price: Option<PyDecimal>,
    ) -> PyResult<Py<PyAny>> {
        let ctx = self.ctx.clone();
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
        pyo3_async_runtimes::tokio::future_into_py(py, async move {
            let r: EstimateMultiLegAvailableQuantityResponse = ctx
                .estimate_multileg_available_quantity(opts)
                .await
                .map_err(ErrorNewType)?
                .try_into()?;
            Ok(r)
        })
        .map(|b| b.unbind())
    }
}
