use chrono::{DateTime, Utc};
use longbridge_nodejs_macros::{JsEnum, JsObject};

use crate::{decimal::Decimal, time::NaiveDate, types::Market, utils::to_datetime};

/// Topic type
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::TopicType")]
pub enum TopicType {
    /// Private notification for trade
    Private,
}

/// Trade
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::Execution")]
pub struct Execution {
    /// Order ID
    order_id: String,
    /// Execution ID
    trade_id: String,
    /// Security code
    symbol: String,
    /// Trade done time
    #[js(datetime)]
    trade_done_at: DateTime<Utc>,
    /// Executed quantity
    quantity: Decimal,
    /// Executed price
    price: Decimal,
    /// Order side. `Unknown` when the response omits it (Longbridge US
    /// `/v1/trade/execution/history`)
    side: OrderSide,
}

#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::OrderStatus")]
pub enum OrderStatus {
    /// Unknown
    Unknown,
    /// Not reported
    NotReported,
    /// Not reported (Replaced Order)
    ReplacedNotReported,
    /// Not reported (Protected Order)
    ProtectedNotReported,
    /// Not reported (Conditional Order)
    VarietiesNotReported,
    /// Filled
    Filled,
    /// Wait To New
    WaitToNew,
    /// New
    New,
    /// Wait To Replace
    WaitToReplace,
    /// Pending Replace
    PendingReplace,
    /// Replaced
    Replaced,
    /// Partial Filled
    PartialFilled,
    /// Wait To Cancel
    WaitToCancel,
    /// Pending Cancel
    PendingCancel,
    /// Rejected
    Rejected,
    /// Canceled
    Canceled,
    /// Expired
    Expired,
    /// Partial Withdrawal
    PartialWithdrawal,
    /// Monitoring (Time-Conditional Order)
    DelayedNotReported,
}

#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::OrderSide")]
pub enum OrderSide {
    /// Unknown
    Unknown,
    /// Buy
    Buy,
    /// Sell
    Sell,
}

#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::OrderType")]
#[allow(clippy::upper_case_acronyms)]
pub enum OrderType {
    /// Unknown
    Unknown,
    /// Limit Order
    LO,
    /// Enhanced Limit Order
    ELO,
    /// Market Order
    MO,
    /// At-auction Order
    AO,
    /// At-auction Limit Order
    ALO,
    /// Odd Lots
    ODD,
    /// Limit If Touched
    LIT,
    /// Market If Touched
    MIT,
    /// Trailing Limit If Touched (Trailing Amount)
    TSLPAMT,
    /// Trailing Limit If Touched (Trailing Percent)
    TSLPPCT,
    /// Trailing Market If Touched (Trailing Amount)
    TSMAMT,
    /// Trailing Market If Touched (Trailing Percent)
    TSMPCT,
    /// Special Limit Order
    SLO,
}

/// Order tag
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::OrderTag")]
pub enum OrderTag {
    /// Unknown
    Unknown,
    /// Normal Order
    Normal,
    /// Long term Order
    LongTerm,
    /// Grey Order
    Grey,
}

/// Time in force type
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::TimeInForceType")]
pub enum TimeInForceType {
    /// Unknown
    Unknown,
    /// Day Order
    Day,
    /// Good Til Canceled Order
    GoodTilCanceled,
    /// Good Til Date Order
    GoodTilDate,
}

/// Trigger status
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::TriggerStatus")]
pub enum TriggerStatus {
    /// Unknown
    Unknown,
    /// Deactive
    Deactive,
    /// Active
    Active,
    /// Released
    Released,
}

/// Enable or disable outside regular trading hours
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::OutsideRTH")]
pub enum OutsideRTH {
    /// Unknown
    Unknown,
    /// Regular trading hour only
    RTHOnly,
    /// Any time
    AnyTime,
    /// Overnight
    Overnight,
    /// Option pre-market
    OptionPreMarket,
    /// Option pre-market and overnight
    PreMarketAndOvernight,
}

/// Response for get all executions request
#[napi_derive::napi]
#[derive(Debug, JsObject)]
#[js(remote = "longbridge::trade::AllExecutionsResponse")]
pub struct AllExecutionsResponse {
    /// Has more records
    has_more: bool,
    /// Execution list
    #[js(array)]
    trades: Vec<Execution>,
}

/// Attached order type
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::AttachedOrderType")]
pub enum AttachedOrderType {
    /// Unknown
    Unknown,
    /// Profit taker
    ProfitTaker,
    /// Stop loss
    StopLoss,
    /// Bracket
    Bracket,
}

/// Attached order detail
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::AttachedOrderDetail")]
pub struct AttachedOrderDetail {
    /// Order ID
    order_id: String,
    /// Attached order type
    attached_type_display: AttachedOrderType,
    /// Trigger price
    #[js(opt)]
    trigger_price: Option<Decimal>,
    /// Submitted quantity
    quantity: Decimal,
    /// Executed quantity
    executed_qty: Decimal,
    /// Order status
    status: OrderStatus,
    /// Last updated time
    #[js(datetime)]
    updated_at: DateTime<Utc>,
    /// Whether withdrawn
    withdrawn: bool,
    /// Good till date
    #[js(opt)]
    gtd: Option<NaiveDate>,
    /// Time in force type
    time_in_force: TimeInForceType,
    /// Counter ID
    counter_id: String,
    /// Trigger status
    #[js(opt)]
    trigger_status: Option<TriggerStatus>,
    /// Executed amount
    executed_amount: Decimal,
    /// Tag
    tag: OrderTag,
    /// Submitted time
    #[js(datetime)]
    submitted_at: DateTime<Utc>,
    /// Executed price
    #[js(opt)]
    executed_price: Option<Decimal>,
    /// Force only RTH
    #[js(opt)]
    force_only_rth: Option<OutsideRTH>,
    /// Reviewed
    reviewed: bool,
    /// Activate order type
    activate_order_type: OrderType,
    /// Activate RTH
    #[js(opt)]
    activate_rth: Option<OutsideRTH>,
    /// Submit price
    #[js(opt)]
    submit_price: Option<Decimal>,
    /// Bid/ask depth level of the limit order submitted price
    #[js(opt)]
    limit_depth_level: Option<i32>,
}

/// Multi-leg strategy
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::MultiLegStrategy")]
pub enum MultiLegStrategy {
    /// Unknown
    Unknown,
    /// Covered call (covered stock)
    CoveredCall,
    /// Covered put (covered stock)
    CoveredPut,
    /// Vertical call spread
    VerticalCallSpread,
    /// Vertical put spread
    VerticalPutSpread,
    /// Collar
    Collar,
    /// Straddle
    Straddle,
    /// Strangle
    Strangle,
    /// Calendar call spread
    CalendarCallSpread,
    /// Calendar put spread
    CalendarPutSpread,
}

/// Multi-leg position direction
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::MultiLegPosition")]
pub enum MultiLegPosition {
    /// Unknown
    Unknown,
    /// Long
    Long,
    /// Short
    Short,
}

/// Option contract type
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::ContractDirection")]
pub enum ContractDirection {
    /// Unknown
    Unknown,
    /// Call
    Call,
    /// Put
    Put,
}

/// A leg of a multi-leg combination order
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::MultiLegOrderLeg")]
pub struct MultiLegOrderLeg {
    /// Option symbol, in `ticker.region` format
    symbol: String,
    /// Order side
    side: OrderSide,
    /// Position direction
    position: MultiLegPosition,
    /// Leg ratio quantity
    ratio_quantity: Decimal,
    /// Strike price
    #[js(opt)]
    strike_price: Option<Decimal>,
    /// Option expiry date
    #[js(opt)]
    expire_date: Option<NaiveDate>,
    /// Contract type
    contract_direction: ContractDirection,
}

/// Multi-leg strategy information
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::MultiLegInfo")]
pub struct MultiLegInfo {
    /// Multi-leg strategy
    strategy: MultiLegStrategy,
    /// Strategy name
    strategy_name: String,
    /// Multi-leg combination ID
    multileg_id: String,
    /// Multi-leg combination code
    code: String,
    /// Legs of the combination order
    #[js(array)]
    legs: Vec<MultiLegOrderLeg>,
}

/// Order
#[napi_derive::napi]
#[derive(Debug, JsObject)]
#[js(remote = "longbridge::trade::Order")]
pub struct Order {
    /// Order ID
    order_id: String,
    /// Order status
    status: OrderStatus,
    /// Stock name
    stock_name: String,
    /// Submitted quantity
    quantity: Decimal,
    /// Executed quantity
    executed_quantity: Decimal,
    /// Submitted price
    #[js(opt)]
    price: Option<Decimal>,
    /// Executed price
    #[js(opt)]
    executed_price: Option<Decimal>,
    /// Submitted time
    #[js(datetime)]
    submitted_at: DateTime<Utc>,
    /// Order side
    side: OrderSide,
    /// Security code
    symbol: String,
    /// Order type
    order_type: OrderType,
    /// Last done
    #[js(opt)]
    last_done: Option<Decimal>,
    /// `LIT` / `MIT` Order Trigger Price
    #[js(opt)]
    trigger_price: Option<Decimal>,
    /// Rejected Message or remark
    msg: String,
    /// Order tag
    tag: OrderTag,
    /// Time in force type
    time_in_force: TimeInForceType,
    /// Long term order expire date
    #[js(opt)]
    expire_date: Option<NaiveDate>,
    /// Last updated time
    #[js(opt, datetime)]
    updated_at: Option<DateTime<Utc>>,
    /// Conditional order trigger time
    #[js(opt, datetime)]
    trigger_at: Option<DateTime<Utc>>,
    /// `TSMAMT` / `TSLPAMT` order trailing amount
    #[js(opt)]
    trailing_amount: Option<Decimal>,
    /// `TSMPCT` / `TSLPPCT` order trailing percent
    #[js(opt)]
    trailing_percent: Option<Decimal>,
    /// `TSLPAMT` / `TSLPPCT` order limit offset amount
    #[js(opt)]
    limit_offset: Option<Decimal>,
    /// Conditional order trigger status
    #[js(opt)]
    trigger_status: Option<TriggerStatus>,
    /// Currency
    currency: String,
    /// Enable or disable outside regular trading hours
    #[js(opt)]
    outside_rth: Option<OutsideRTH>,
    /// Limit depth level
    #[js(opt)]
    limit_depth_level: Option<i32>,
    /// Trigger count
    #[js(opt)]
    trigger_count: Option<i32>,
    /// Monitor price
    #[js(opt)]
    monitor_price: Option<Decimal>,
    /// Remark
    remark: String,
    /// Time-condition submit time (not set when the order is not a
    /// time-condition order)
    #[js(opt, datetime)]
    delayed_until: Option<DateTime<Utc>>,
    /// Attached orders
    #[js(array)]
    attached_orders: Vec<AttachedOrderDetail>,
    /// Multi-leg strategy information (only present for multi-leg option
    /// combination orders)
    #[js(opt)]
    multi_leg: Option<MultiLegInfo>,
}

/// Commission-free Status
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::CommissionFreeStatus")]
pub enum CommissionFreeStatus {
    /// Unknown
    Unknown,
    /// None
    None,
    /// Commission-free amount to be calculated
    Calculated,
    /// Pending commission-free
    Pending,
    /// Commission-free applied
    Ready,
}

/// Deduction status
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::DeductionStatus")]
pub enum DeductionStatus {
    /// Unknown
    Unknown,
    /// Pending Settlement
    None,
    /// Settled with no data
    NoData,
    /// Settled and pending distribution
    Pending,
    /// Settled and distributed
    Done,
}

/// Charge category code
#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::ChargeCategoryCode")]
pub enum ChargeCategoryCode {
    /// Unknown
    Unknown,
    /// Broker
    Broker,
    /// Third
    Third,
}

/// Order history detail
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::OrderHistoryDetail")]
pub struct OrderHistoryDetail {
    /// Executed price for executed orders, submitted price for expired,
    /// canceled, rejected orders, etc.
    price: Decimal,
    /// Executed quantity for executed orders, remaining quantity for expired,
    /// canceled, rejected orders, etc.
    quantity: Decimal,
    /// Order status
    status: OrderStatus,
    /// Execution or error message
    msg: String,
    /// Occurrence time
    #[js(datetime)]
    time: DateTime<Utc>,
}

/// Order charge fee
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::OrderChargeFee")]
pub struct OrderChargeFee {
    /// Charge code
    code: String,
    /// Charge name
    name: String,
    /// Charge amount
    amount: Decimal,
    /// Charge currency
    currency: String,
}

/// Order charge item
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::OrderChargeItem")]
pub struct OrderChargeItem {
    /// Charge category code
    code: ChargeCategoryCode,
    /// Charge category name
    name: String,
    /// Charge details
    #[js(array)]
    fees: Vec<OrderChargeFee>,
}

/// Order charge detail
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::OrderChargeDetail")]
pub struct OrderChargeDetail {
    /// Total charges amount
    total_amount: Decimal,
    /// Settlement currency
    currency: String,
    /// Order charge items
    #[js(array)]
    items: Vec<OrderChargeItem>,
}

/// Order detail
#[napi_derive::napi]
#[derive(Debug, JsObject)]
#[js(remote = "longbridge::trade::OrderDetail")]
pub struct OrderDetail {
    /// Order ID
    order_id: String,
    /// Order status
    status: OrderStatus,
    /// Stock name
    stock_name: String,
    /// Submitted quantity
    quantity: Decimal,
    /// Executed quantity
    executed_quantity: Decimal,
    /// Submitted price
    #[js(opt)]
    price: Option<Decimal>,
    /// Executed price
    #[js(opt)]
    executed_price: Option<Decimal>,
    /// Submitted time
    #[js(datetime)]
    submitted_at: DateTime<Utc>,
    /// Order side
    side: OrderSide,
    /// Security code
    symbol: String,
    /// Order type
    order_type: OrderType,
    /// Last done
    #[js(opt)]
    last_done: Option<Decimal>,
    /// `LIT` / `MIT` Order Trigger Price
    #[js(opt)]
    trigger_price: Option<Decimal>,
    /// Rejected Message or remark
    msg: String,
    /// Order tag
    tag: OrderTag,
    /// Time in force type
    time_in_force: TimeInForceType,
    /// Long term order expire date
    #[js(opt)]
    expire_date: Option<NaiveDate>,
    /// Last updated time
    #[js(opt, datetime)]
    updated_at: Option<DateTime<Utc>>,
    /// Conditional order trigger time
    #[js(opt, datetime)]
    trigger_at: Option<DateTime<Utc>>,
    /// `TSMAMT` / `TSLPAMT` order trailing amount
    #[js(opt)]
    trailing_amount: Option<Decimal>,
    /// `TSMPCT` / `TSLPPCT` order trailing percent
    #[js(opt)]
    trailing_percent: Option<Decimal>,
    /// `TSLPAMT` / `TSLPPCT` order limit offset amount
    #[js(opt)]
    limit_offset: Option<Decimal>,
    /// Conditional order trigger status
    #[js(opt)]
    trigger_status: Option<TriggerStatus>,
    /// Currency
    currency: String,
    /// Enable or disable outside regular trading hours
    #[js(opt)]
    outside_rth: Option<OutsideRTH>,
    /// Limit depth level
    #[js(opt)]
    limit_depth_level: Option<i32>,
    /// Trigger count
    #[js(opt)]
    trigger_count: Option<i32>,
    /// Monitor price
    #[js(opt)]
    monitor_price: Option<Decimal>,
    /// Remark
    remark: String,
    /// Time-condition submit time (not set when the order is not a
    /// time-condition order)
    #[js(opt, datetime)]
    delayed_until: Option<DateTime<Utc>>,
    /// Commission-free Status
    free_status: CommissionFreeStatus,
    /// Commission-free amount
    #[js(opt)]
    free_amount: Option<Decimal>,
    /// Commission-free currency
    #[js(opt)]
    free_currency: Option<String>,
    /// Deduction status
    deductions_status: DeductionStatus,
    /// Deduction amount
    #[js(opt)]
    deductions_amount: Option<Decimal>,
    /// Deduction currency
    deductions_currency: Option<String>,
    /// Platform fee deduction status
    platform_deducted_status: DeductionStatus,
    /// Platform deduction amount
    #[js(opt)]
    platform_deducted_amount: Option<Decimal>,
    /// Platform deduction currency
    #[js(opt)]
    platform_deducted_currency: Option<String>,
    /// Order history details
    #[js(array)]
    history: Vec<OrderHistoryDetail>,
    /// Order charges
    #[js(opt)]
    charge_detail: Option<OrderChargeDetail>,
    /// Attached orders
    #[js(array)]
    attached_orders: Vec<AttachedOrderDetail>,
    /// Multi-leg strategy information (only present for multi-leg option
    /// combination orders)
    #[js(opt)]
    multi_leg: Option<MultiLegInfo>,
}

/// Order changed message
#[napi_derive::napi]
#[derive(Debug, JsObject)]
#[js(remote = "longbridge::trade::PushOrderChanged")]
pub struct PushOrderChanged {
    /// Order side
    side: OrderSide,
    /// Stock name
    stock_name: String,
    /// Submitted quantity
    submitted_quantity: Decimal,
    /// Order symbol
    symbol: String,
    /// Order type
    order_type: OrderType,
    /// Submitted price
    submitted_price: Decimal,
    /// Executed quantity
    executed_quantity: Decimal,
    /// Executed price
    #[js(opt)]
    executed_price: Option<Decimal>,
    /// Order ID
    order_id: String,
    /// Currency
    currency: String,
    /// Order status
    status: OrderStatus,
    /// Submitted time
    #[js(datetime)]
    submitted_at: DateTime<Utc>,
    /// Last updated time
    #[js(datetime)]
    updated_at: DateTime<Utc>,
    /// Order trigger price
    #[js(opt)]
    trigger_price: Option<Decimal>,
    /// Rejected message or remark
    msg: String,
    /// Order tag
    tag: OrderTag,
    /// Conditional order trigger status
    #[js(opt)]
    trigger_status: Option<TriggerStatus>,
    /// Conditional order trigger time
    #[js(opt, datetime)]
    trigger_at: Option<DateTime<Utc>>,
    /// Trailing amount
    #[js(opt)]
    trailing_amount: Option<Decimal>,
    /// Trailing percent
    #[js(opt)]
    trailing_percent: Option<Decimal>,
    /// Limit offset amount
    #[js(opt)]
    limit_offset: Option<Decimal>,
    /// Account no
    account_no: String,
    /// Last share
    #[js(opt)]
    last_share: Option<Decimal>,
    /// Last price
    #[js(opt)]
    last_price: Option<Decimal>,
    /// Remark message
    remark: String,
    /// Multi-leg strategy information (only present for multi-leg option
    /// combination orders)
    #[js(opt)]
    multi_leg: Option<MultiLegInfo>,
}

/// Response for submit order request
#[napi_derive::napi]
#[derive(Debug, JsObject)]
#[js(remote = "longbridge::trade::SubmitOrderResponse")]
pub struct SubmitOrderResponse {
    /// Order id
    order_id: String,
}

/// Account balance
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::CashInfo")]
pub struct CashInfo {
    /// Withdraw cash
    withdraw_cash: Decimal,
    /// Available cash
    available_cash: Decimal,
    /// Frozen cash
    frozen_cash: Decimal,
    /// Cash to be settled
    settling_cash: Decimal,
    /// Currency
    currency: String,
    /// Redeemable cash
    redemption_cash: Decimal,
}

/// Frozen transaction fee
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::FrozenTransactionFee")]
pub struct FrozenTransactionFee {
    /// Currency
    currency: String,
    /// Frozen transaction fee amount
    frozen_transaction_fee: Decimal,
}

/// Account balance
#[napi_derive::napi]
#[derive(Debug, JsObject)]
#[js(remote = "longbridge::trade::AccountBalance")]
pub struct AccountBalance {
    /// Total cash
    total_cash: Decimal,
    /// Maximum financing amount
    max_finance_amount: Decimal,
    /// Remaining financing amount
    remaining_finance_amount: Decimal,
    /// Risk control level
    risk_level: i32,
    /// Margin call
    margin_call: Decimal,
    /// Currency
    currency: String,
    /// Cash details
    #[js(array)]
    cash_infos: Vec<CashInfo>,
    /// Net assets
    net_assets: Decimal,
    /// Initial margin
    init_margin: Decimal,
    /// Maintenance margin
    maintenance_margin: Decimal,
    /// Buy power
    buy_power: Decimal,
    /// Frozen transaction fees
    #[js(array)]
    frozen_transaction_fees: Vec<FrozenTransactionFee>,
}

#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::BalanceType")]
pub enum BalanceType {
    /// Unknown
    Unknown,
    /// Cash
    Cash,
    /// Stock
    Stock,
    /// Fund
    Fund,
}

#[napi_derive::napi]
#[derive(Debug, JsEnum, Hash, Eq, PartialEq, Copy, Clone)]
#[js(remote = "longbridge::trade::CashFlowDirection")]
pub enum CashFlowDirection {
    /// Unknown
    Unknown,
    /// Out
    Out,
    /// In
    In,
}

/// Account balance
#[napi_derive::napi]
#[derive(Debug, JsObject)]
#[js(remote = "longbridge::trade::CashFlow")]
pub struct CashFlow {
    /// Cash flow name
    transaction_flow_name: String,
    /// Outflow direction
    direction: CashFlowDirection,
    /// Balance type
    business_type: BalanceType,
    /// Cash amount
    balance: Decimal,
    /// Cash currency
    currency: String,
    /// Business time
    #[js(datetime)]
    business_time: DateTime<Utc>,
    /// Associated Stock code information
    symbol: Option<String>,
    /// Cash flow description
    description: String,
}

/// Fund positions response
#[napi_derive::napi]
#[derive(Debug, JsObject)]
#[js(remote = "longbridge::trade::FundPositionsResponse")]
pub struct FundPositionsResponse {
    /// Channels
    #[js(array)]
    channels: Vec<FundPositionChannel>,
}

/// Fund position channel
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::FundPositionChannel")]
pub struct FundPositionChannel {
    /// Account type
    account_channel: String,
    /// Fund positions
    #[js(array)]
    positions: Vec<FundPosition>,
}

/// Fund position
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::FundPosition")]
pub struct FundPosition {
    /// Fund counter id (the ISIN is the last `/`-separated segment)
    counter_id: String,
    /// Current equity
    current_net_asset_value: Decimal,
    /// Current equity time
    #[js(datetime)]
    net_asset_value_day: DateTime<Utc>,
    /// Fund name
    symbol_name: String,
    /// Currency
    currency: String,
    /// Net cost
    cost_net_asset_value: Decimal,
    /// Holding units
    holding_units: Decimal,
}

/// Stock positions response
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::StockPositionsResponse")]
pub struct StockPositionsResponse {
    /// Channels
    #[js(array)]
    channels: Vec<StockPositionChannel>,
}

/// Stock position channel
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::StockPositionChannel")]
pub struct StockPositionChannel {
    /// Account type
    account_channel: String,
    /// Stock positions
    #[js(array)]
    positions: Vec<StockPosition>,
}

/// Stock position
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::StockPosition")]
pub struct StockPosition {
    /// Stock code
    symbol: String,
    /// Stock name
    symbol_name: String,
    /// The number of holdings
    quantity: Decimal,
    /// Available quantity
    available_quantity: Decimal,
    /// Currency
    currency: String,
    /// Cost Price(According to the client's choice of average purchase or
    /// diluted cost)
    cost_price: Decimal,
    /// Market
    market: Market,
    /// Initial position before market opening
    #[js(opt)]
    init_quantity: Option<Decimal>,
}

/// Margin ratio
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::MarginRatio")]
pub struct MarginRatio {
    /// Initial margin ratio
    im_factor: Decimal,
    /// Maintain the initial margin ratio
    mm_factor: Decimal,
    /// Forced close-out margin ratio
    fm_factor: Decimal,
}

/// Risk assessment (suitability questionnaire) result of the current member
#[napi_derive::napi(object)]
#[derive(Debug, Clone)]
pub struct RiskAssessment {
    /// Risk level of the latest questionnaire (e.g. `A5`). The server does
    /// not document the scale, so do not infer an ordering between levels.
    pub risk: String,
    /// Professional investor (PI) status code. The server does not document
    /// the code values; treat it as opaque.
    pub pi: i32,
    /// Approval states keyed by item (e.g. `car`, `cka`, `risk_audit`).
    /// Values are strings, not booleans: `is_corporate_client` arrives as
    /// `"true"` / `"false"`.
    pub approvals: std::collections::BTreeMap<String, String>,
    /// Re-authentication flag, as returned by the server (empty when not set)
    pub re_authentication: String,
    /// Professional investor status end time, as returned by the server (`0`
    /// when not set). Raw integer: the unit (seconds or milliseconds) is not
    /// documented, so it is not converted to a timestamp.
    pub pi_end_at: i64,
    /// Deadlines keyed by item, as returned by the server. Raw integers with
    /// the same undocumented unit as `piEndAt`.
    pub deadlines: std::collections::BTreeMap<String, i64>,
    /// Date of the latest risk assessment, as returned by the server (e.g.
    /// `2026-10-14`). Kept as the server's string: the `yyyy-mm-dd` form is
    /// not documented to be guaranteed. May be empty; a null or absent value
    /// also decodes to an empty string, so emptiness does not by itself mean
    /// "never assessed".
    pub risk_assessment_at: String,
    /// Questionnaire score
    pub score: i32,
    /// Strategy risk levels of the member. The server does not document what
    /// these levels permit, so do not read them as a trading entitlement.
    pub strategy_risk_levels: Vec<String>,
}

impl From<longbridge::trade::RiskAssessment> for RiskAssessment {
    fn from(v: longbridge::trade::RiskAssessment) -> Self {
        Self {
            risk: v.risk,
            pi: v.pi,
            approvals: v.approvals,
            re_authentication: v.re_authentication,
            pi_end_at: v.pi_end_at,
            deadlines: v.deadlines,
            risk_assessment_at: v.risk_assessment_at,
            score: v.score,
            strategy_risk_levels: v.strategy_risk_levels,
        }
    }
}

/// Response for estimate maximum purchase quantity
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::EstimateMaxPurchaseQuantityResponse")]
pub struct EstimateMaxPurchaseQuantityResponse {
    /// Cash available quantity
    cash_max_qty: Decimal,
    /// Margin available quantity
    margin_max_qty: Decimal,
}

/// Response for estimating a multi-leg option combination's tradable quantity
/// and margin impact
#[napi_derive::napi]
#[derive(Debug, JsObject, Clone)]
#[js(remote = "longbridge::trade::EstimateMultiLegAvailableQuantityResponse")]
pub struct EstimateMultiLegAvailableQuantityResponse {
    /// Maximum number of combinations the account can open. The server returns
    /// `i64::MAX` (9223372036854775807) when the legs do not form the given
    /// strategy; treat that as no usable estimate
    max_open_qty: Decimal,
    /// Funds required per combination unit: the net debit at current market
    /// prices for debit (premium-paying) combinations, or the margin
    /// requirement for credit / short combinations
    unit_margin: Decimal,
    /// Change of the initial margin after placing `submittedQuantity`
    /// combinations (after minus before); `0` for debit combinations, which
    /// consume cash instead
    initial_margin_change: Decimal,
    /// Change of the maintenance margin after placing `submittedQuantity`
    /// combinations (after minus before); `0` for debit combinations, which
    /// consume cash instead
    maintenance_margin_change: Decimal,
}

// ── US-market types ──────────────────────────────────────────────────────────

/// One cash currency entry in USAssetOverview
#[napi_derive::napi(object, js_name = "USCashEntry")]
#[derive(Debug, Clone, Default)]
pub struct USCashEntry {
    pub currency: String,
    pub frozen_buy_cash: String,
    pub outstanding: String,
    pub settled_cash: String,
    pub total_amount: String,
    pub total_cash: String,
}

impl From<longbridge::trade::USCashEntry> for USCashEntry {
    fn from(v: longbridge::trade::USCashEntry) -> Self {
        Self {
            currency: v.currency,
            frozen_buy_cash: v.frozen_buy_cash,
            outstanding: v.outstanding,
            settled_cash: v.settled_cash,
            total_amount: v.total_amount,
            total_cash: v.total_cash,
        }
    }
}

/// One cryptocurrency holding in USAssetOverview
#[napi_derive::napi(object, js_name = "USCryptoEntry")]
#[derive(Debug, Clone, Default)]
pub struct USCryptoEntry {
    pub asset_type: String,
    pub symbol: String,
    pub quantity: String,
    pub currency: String,
    pub average_cost: String,
    pub market: String,
    pub trade_status: String,
    pub prev_close: String,
    pub last_done: String,
    pub market_price: String,
    pub pretrade_close: String,
    pub stock_invest_of_today: String,
    pub today_pl: String,
    pub pretrade_stock_invest_of_today: String,
    pub pretrade_today_pl: String,
    pub night_last_done: String,
    pub night_prev_close: String,
    pub position_side: String,
    pub open_position_time: String,
    pub name: String,
    pub industry_counter_id: String,
    pub industry_name: String,
}

impl From<longbridge::trade::USCryptoEntry> for USCryptoEntry {
    fn from(v: longbridge::trade::USCryptoEntry) -> Self {
        Self {
            asset_type: v.asset_type,
            symbol: v.symbol,
            quantity: v.quantity,
            currency: v.currency,
            average_cost: v.average_cost,
            market: v.market,
            trade_status: v.trade_status,
            prev_close: v.prev_close,
            last_done: v.last_done,
            market_price: v.market_price,
            pretrade_close: v.pretrade_close,
            stock_invest_of_today: v.stock_invest_of_today,
            today_pl: v.today_pl,
            pretrade_stock_invest_of_today: v.pretrade_stock_invest_of_today,
            pretrade_today_pl: v.pretrade_today_pl,
            night_last_done: v.night_last_done,
            night_prev_close: v.night_prev_close,
            position_side: v.position_side,
            open_position_time: v.open_position_time,
            name: v.name,
            industry_counter_id: v.industry_counter_id,
            industry_name: v.industry_name,
        }
    }
}

/// One stock/equity position in USAssetOverview
#[napi_derive::napi(object, js_name = "USStockEntry")]
#[derive(Debug, Clone, Default)]
pub struct USStockEntry {
    pub symbol: String,
    pub full_symbol: String,
    pub asset_type: String,
    pub quantity: String,
    pub currency: String,
    pub average_cost: String,
    pub market: String,
    pub trade_status: String,
    pub prev_close: String,
    pub last_done: String,
    pub market_price: String,
    pub pretrade_close: String,
    pub stock_invest_of_today: String,
    pub today_pl: String,
    pub pretrade_stock_invest_of_today: String,
    pub pretrade_today_pl: String,
    pub night_last_done: String,
    pub night_prev_close: String,
    pub position_side: String,
    pub open_position_time: String,
    pub name: String,
    pub industry_counter_id: String,
    pub industry_name: String,
}

impl From<longbridge::trade::USStockEntry> for USStockEntry {
    fn from(v: longbridge::trade::USStockEntry) -> Self {
        Self {
            symbol: v.symbol,
            full_symbol: v.full_symbol,
            asset_type: v.asset_type,
            quantity: v.quantity,
            currency: v.currency,
            average_cost: v.average_cost,
            market: v.market,
            trade_status: v.trade_status,
            prev_close: v.prev_close,
            last_done: v.last_done,
            market_price: v.market_price,
            pretrade_close: v.pretrade_close,
            stock_invest_of_today: v.stock_invest_of_today,
            today_pl: v.today_pl,
            pretrade_stock_invest_of_today: v.pretrade_stock_invest_of_today,
            pretrade_today_pl: v.pretrade_today_pl,
            night_last_done: v.night_last_done,
            night_prev_close: v.night_prev_close,
            position_side: v.position_side,
            open_position_time: v.open_position_time,
            name: v.name,
            industry_counter_id: v.industry_counter_id,
            industry_name: v.industry_name,
        }
    }
}

/// US account asset snapshot
#[napi_derive::napi(object, js_name = "USAssetOverview")]
#[derive(Debug, Clone, Default)]
pub struct USAssetOverview {
    pub account_type: String,
    pub asset_timestamp: i64,
    pub cash_buy_power: String,
    pub overnight_buy_power: String,
    pub currency: String,
    pub cash_list: Vec<USCashEntry>,
    pub stock_list: Vec<USStockEntry>,
    pub option_list: Vec<serde_json::Value>,
    pub crypto_list: Vec<USCryptoEntry>,
    pub multi_leg: serde_json::Value,
}

impl From<longbridge::trade::USAssetOverview> for USAssetOverview {
    fn from(v: longbridge::trade::USAssetOverview) -> Self {
        Self {
            account_type: v.account_type,
            asset_timestamp: v
                .asset_timestamp
                .map(|t| t.unix_timestamp())
                .unwrap_or_default(),
            cash_buy_power: v.cash_buy_power,
            overnight_buy_power: v.overnight_buy_power,
            currency: v.currency,
            cash_list: v.cash_list.into_iter().map(Into::into).collect(),
            stock_list: v.stock_list.into_iter().map(Into::into).collect(),
            option_list: v.option_list,
            crypto_list: v.crypto_list.into_iter().map(Into::into).collect(),
            multi_leg: v.multi_leg,
        }
    }
}

/// One time-period metric in USRealizedPLEntry
#[napi_derive::napi(object, js_name = "USRealizedPLMetric")]
#[derive(Debug, Clone, Default)]
pub struct USRealizedPLMetric {
    pub amount: String,
    pub period: i32,
    pub rate: String,
}

impl From<longbridge::trade::USRealizedPLMetric> for USRealizedPLMetric {
    fn from(v: longbridge::trade::USRealizedPLMetric) -> Self {
        Self {
            amount: v.amount,
            period: v.period,
            rate: v.rate,
        }
    }
}

/// One asset-category entry in USRealizedPL
#[napi_derive::napi(object, js_name = "USRealizedPLEntry")]
#[derive(Debug, Clone, Default)]
pub struct USRealizedPLEntry {
    pub category: i32,
    pub currency: String,
    pub metrics: Vec<USRealizedPLMetric>,
}

impl From<longbridge::trade::USRealizedPLEntry> for USRealizedPLEntry {
    fn from(v: longbridge::trade::USRealizedPLEntry) -> Self {
        Self {
            category: v.category,
            currency: v.currency,
            metrics: v.metrics.into_iter().map(Into::into).collect(),
        }
    }
}

/// Realized P&L response for a US account
#[napi_derive::napi(object, js_name = "USRealizedPL")]
#[derive(Debug, Clone, Default)]
pub struct USRealizedPL {
    pub realized_pl_list: Vec<USRealizedPLEntry>,
}

impl From<longbridge::trade::USRealizedPL> for USRealizedPL {
    fn from(v: longbridge::trade::USRealizedPL) -> Self {
        Self {
            realized_pl_list: v.realized_pl_list.into_iter().map(Into::into).collect(),
        }
    }
}

/// Quantity of a US holding that is available to trade
#[napi_derive::napi(object, js_name = "USAvailableHolding")]
#[derive(Debug, Clone, Default)]
pub struct USAvailableHolding {
    pub available_qty: String,
}

impl From<longbridge::trade::USAvailableHolding> for USAvailableHolding {
    fn from(v: longbridge::trade::USAvailableHolding) -> Self {
        Self {
            available_qty: v.available_qty,
        }
    }
}

/// Buying power in USCashAndBuyPower
#[napi_derive::napi(object, js_name = "USBuyLimitInfo")]
#[derive(Debug, Clone, Default)]
pub struct USBuyLimitInfo {
    pub currency: String,
    pub cash_buy_power: String,
    pub overnight_buy_power: String,
    pub day_trade_buy_power: String,
    pub instant_buy_power: String,
    pub intraday_margin_buy_power: String,
    pub option_buy_power: String,
    pub crypto_buy_power: String,
    pub mme: String,
}

impl From<longbridge::trade::USBuyLimitInfo> for USBuyLimitInfo {
    fn from(v: longbridge::trade::USBuyLimitInfo) -> Self {
        Self {
            currency: v.currency,
            cash_buy_power: v.cash_buy_power,
            overnight_buy_power: v.overnight_buy_power,
            day_trade_buy_power: v.day_trade_buy_power,
            instant_buy_power: v.instant_buy_power,
            intraday_margin_buy_power: v.intraday_margin_buy_power,
            option_buy_power: v.option_buy_power,
            crypto_buy_power: v.crypto_buy_power,
            mme: v.mme,
        }
    }
}

/// One cash currency entry in USCashAndBuyPower
#[napi_derive::napi(object, js_name = "USCashDetail")]
#[derive(Debug, Clone, Default)]
pub struct USCashDetail {
    pub currency: String,
    pub total_amount: String,
    pub available_cash: String,
    pub withdraw_cash: String,
    pub frozen_cash: String,
    pub settled_cash: String,
    pub outstanding: String,
    pub external_amount: String,
}

impl From<longbridge::trade::USCashDetail> for USCashDetail {
    fn from(v: longbridge::trade::USCashDetail) -> Self {
        Self {
            currency: v.currency,
            total_amount: v.total_amount,
            available_cash: v.available_cash,
            withdraw_cash: v.withdraw_cash,
            frozen_cash: v.frozen_cash,
            settled_cash: v.settled_cash,
            outstanding: v.outstanding,
            external_amount: v.external_amount,
        }
    }
}

/// Margin account status in USCashAndBuyPower
#[napi_derive::napi(object, js_name = "USMarginStatus")]
#[derive(Debug, Clone, Default)]
pub struct USMarginStatus {
    pub currency: String,
    pub nlv: String,
    pub margin_equity: String,
    pub margin_maintenance_excess: String,
    pub mmr: String,
    pub reg_t_excess: String,
    pub sma: String,
}

impl From<longbridge::trade::USMarginStatus> for USMarginStatus {
    fn from(v: longbridge::trade::USMarginStatus) -> Self {
        Self {
            currency: v.currency,
            nlv: v.nlv,
            margin_equity: v.margin_equity,
            margin_maintenance_excess: v.margin_maintenance_excess,
            mmr: v.mmr,
            reg_t_excess: v.reg_t_excess,
            sma: v.sma,
        }
    }
}

/// Cash, buying power and margin status of a US account
#[napi_derive::napi(object, js_name = "USCashAndBuyPower")]
#[derive(Debug, Clone, Default)]
pub struct USCashAndBuyPower {
    pub buy_limit_info: USBuyLimitInfo,
    pub cash_list: Vec<USCashDetail>,
    pub margin_status: USMarginStatus,
}

impl From<longbridge::trade::USCashAndBuyPower> for USCashAndBuyPower {
    fn from(v: longbridge::trade::USCashAndBuyPower) -> Self {
        Self {
            buy_limit_info: v.buy_limit_info.into(),
            cash_list: v.cash_list.into_iter().map(Into::into).collect(),
            margin_status: v.margin_status.into(),
        }
    }
}

/// One record in USTransactionHistory
#[napi_derive::napi(object, js_name = "USTransaction")]
#[derive(Debug, Clone, Default)]
pub struct USTransaction {
    pub title: String,
    pub biz_code: String,
    pub biz_code_name: String,
    pub amount: String,
    pub currency: String,
    pub symbol: String,
    pub market: String,
    pub equity_type: String,
    pub position_side: String,
    pub quantity: String,
    pub quantity_description: String,
    pub ref_no: String,
    pub remark: String,
    pub create_at: Option<DateTime<Utc>>,
    pub done_at: Option<DateTime<Utc>>,
}

impl From<longbridge::trade::USTransaction> for USTransaction {
    fn from(v: longbridge::trade::USTransaction) -> Self {
        Self {
            title: v.title,
            biz_code: v.biz_code,
            biz_code_name: v.biz_code_name,
            amount: v.amount,
            currency: v.currency,
            symbol: v.symbol,
            market: v.market,
            equity_type: v.equity_type,
            position_side: v.position_side,
            quantity: v.quantity,
            quantity_description: v.quantity_description,
            ref_no: v.ref_no,
            remark: v.remark,
            create_at: v.create_at.map(to_datetime),
            done_at: v.done_at.map(to_datetime),
        }
    }
}

/// One page of US account transaction history
#[napi_derive::napi(object, js_name = "USTransactionHistory")]
#[derive(Debug, Clone, Default)]
pub struct USTransactionHistory {
    pub current_page: i64,
    pub items: Vec<USTransaction>,
}

impl From<longbridge::trade::USTransactionHistory> for USTransactionHistory {
    fn from(v: longbridge::trade::USTransactionHistory) -> Self {
        Self {
            current_page: v.current_page,
            items: v.items.into_iter().map(Into::into).collect(),
        }
    }
}

/// One exchange rate in USExchangeRates
#[napi_derive::napi(object, js_name = "USExchangeRate")]
#[derive(Debug, Clone, Default)]
pub struct USExchangeRate {
    pub universal_key: String,
    pub spec_key: String,
    pub base_currency: String,
    pub other_currency: String,
    pub bid_rate: String,
    pub offer_rate: String,
    pub average_rate: String,
}

impl From<longbridge::trade::USExchangeRate> for USExchangeRate {
    fn from(v: longbridge::trade::USExchangeRate) -> Self {
        Self {
            universal_key: v.universal_key,
            spec_key: v.spec_key,
            base_currency: v.base_currency,
            other_currency: v.other_currency,
            bid_rate: v.bid_rate,
            offer_rate: v.offer_rate,
            average_rate: v.average_rate,
        }
    }
}

/// Exchange rates of a US account
#[napi_derive::napi(object, js_name = "USExchangeRates")]
#[derive(Debug, Clone, Default)]
pub struct USExchangeRates {
    pub exchanges: Vec<USExchangeRate>,
}

impl From<longbridge::trade::USExchangeRates> for USExchangeRates {
    fn from(v: longbridge::trade::USExchangeRates) -> Self {
        Self {
            exchanges: v.exchanges.into_iter().map(Into::into).collect(),
        }
    }
}

/// One order state-transition entry within USOrderDetail.
#[napi_derive::napi(object, js_name = "USOrderHistory")]
#[derive(Debug, Clone, Default)]
pub struct USOrderHistory {
    pub exec_type: i32,
    pub status: String,
    pub price: String,
    pub qty: String,
    pub time: String,
    pub msg: String,
    pub is_manually: bool,
    pub opp_party_id: String,
    pub trd_match_id: String,
    pub operator: String,
    pub op_entrust_way: String,
    pub cxl_rej_response_to: i32,
    pub withdrawal_reason: String,
    pub opp_name: String,
    pub exec_id: String,
}

impl From<longbridge::trade::USOrderHistory> for USOrderHistory {
    fn from(v: longbridge::trade::USOrderHistory) -> Self {
        Self {
            exec_type: v.exec_type,
            status: v.status,
            price: v.price,
            qty: v.qty,
            time: v.time,
            msg: v.msg,
            is_manually: v.is_manually,
            opp_party_id: v.opp_party_id,
            trd_match_id: v.trd_match_id,
            operator: v.operator,
            op_entrust_way: v.op_entrust_way,
            cxl_rej_response_to: v.cxl_rej_response_to,
            withdrawal_reason: v.withdrawal_reason,
            opp_name: v.opp_name,
            exec_id: v.exec_id,
        }
    }
}

/// Action-button state for an order.
#[napi_derive::napi(object, js_name = "USButtonControl")]
#[derive(Debug, Clone, Default)]
pub struct USButtonControl {
    pub withdraw: i32,
    pub replace: i32,
    pub exceptionable: Vec<String>,
}

impl From<longbridge::trade::USButtonControl> for USButtonControl {
    fn from(v: longbridge::trade::USButtonControl) -> Self {
        Self {
            withdraw: v.withdraw,
            replace: v.replace,
            exceptionable: v.exceptionable,
        }
    }
}

/// One fee category within USChargeDetail.
#[napi_derive::napi(object, js_name = "USChargeItem")]
#[derive(Debug, Clone, Default)]
pub struct USChargeItem {
    pub code: i32,
    pub name: String,
    pub fees: Vec<String>,
}

impl From<longbridge::trade::USChargeItem> for USChargeItem {
    fn from(v: longbridge::trade::USChargeItem) -> Self {
        Self {
            code: v.code,
            name: v.name,
            fees: v.fees,
        }
    }
}

/// Fee breakdown for an order.
#[napi_derive::napi(object, js_name = "USChargeDetail")]
#[derive(Debug, Clone, Default)]
pub struct USChargeDetail {
    pub currency: String,
    pub total_amount: String,
    pub items: Vec<USChargeItem>,
}

impl From<longbridge::trade::USChargeDetail> for USChargeDetail {
    fn from(v: longbridge::trade::USChargeDetail) -> Self {
        Self {
            currency: v.currency,
            total_amount: v.total_amount,
            items: v.items.into_iter().map(Into::into).collect(),
        }
    }
}

/// One bracket/conditional sub-order attached to a main order.
#[napi_derive::napi(object, js_name = "USAttachedOrder")]
#[derive(Debug, Clone, Default)]
pub struct USAttachedOrder {
    pub attached_type_display: i32,
    pub executed_qty: String,
    pub quantity: String,
    pub status: String,
    pub trigger_price: String,
    pub order_id: String,
    pub gtd: String,
    pub time_in_force: i32,
    pub tag: i32,
    pub activate_order_type: String,
    pub activate_rth: i32,
    pub submit_price: String,
    pub symbol: String,
    pub withdrawn: bool,
}

impl From<longbridge::trade::USAttachedOrder> for USAttachedOrder {
    fn from(v: longbridge::trade::USAttachedOrder) -> Self {
        Self {
            attached_type_display: v.attached_type_display,
            executed_qty: v.executed_qty,
            quantity: v.quantity,
            status: v.status,
            trigger_price: v.trigger_price,
            order_id: v.order_id,
            gtd: v.gtd,
            time_in_force: v.time_in_force,
            tag: v.tag,
            activate_order_type: v.activate_order_type,
            activate_rth: v.activate_rth,
            submit_price: v.submit_price,
            symbol: v.symbol,
            withdrawn: v.withdrawn,
        }
    }
}

/// Full typed order object within USOrderDetailResponse.
#[napi_derive::napi(object, js_name = "USOrderDetail")]
#[derive(Debug, Clone, Default)]
pub struct USOrderDetail {
    pub id: String,
    pub aaid: String,
    pub account_channel: String,
    pub action: i32,
    pub symbol: String,
    pub underlying_symbol: String,
    pub security_type: String,
    pub name: String,
    pub currency: String,
    pub trade_currency: String,
    pub order_type: String,
    pub status: String,
    pub price: String,
    pub quantity: String,
    pub executed_qty: String,
    pub executed_price: String,
    pub executed_amount: String,
    pub operate_direction: String,
    pub time_in_force: i32,
    pub gtd: String,
    pub tag: i32,
    pub msg: String,
    pub force_only_rth: i32,
    pub submitted_at: String,
    pub done_at: String,
    pub trigger_price: String,
    pub trigger_at: String,
    pub trigger_status: i32,
    pub trigger_exchange: String,
    pub trigger_last_done: String,
    pub trigger_count: i32,
    pub tailing_amount: String,
    pub tailing_percent: String,
    pub limit_offset: String,
    pub limit_depth_level: i32,
    pub market_price: String,
    pub submitted_amount: String,
    pub estimated_fee: String,
    pub free_status: i32,
    pub free_amount: String,
    pub free_currency: String,
    pub deductions_status: i32,
    pub deductions_amount: String,
    pub deductions_currency: String,
    pub platform_deductions_status: i32,
    pub platform_deductions_amount: String,
    pub platform_deductions_currency: String,
    pub display_account: String,
    pub settlement_account: String,
    pub settlement_channel: String,
    pub customer_name: String,
    pub real_name: String,
    pub en_name: String,
    pub joint_real_name: String,
    pub joint_en_name: String,
    pub org_id: String,
    pub bcan: String,
    pub op_entrust_way: i32,
    pub op_entrust_way_name: String,
    pub remark: String,
    pub notice: String,
    pub short_sell_type: i32,
    pub ploy_type: String,
    pub ploy_id: String,
    pub ploy_status: String,
    pub trend: i32,
    pub withdrawal_reason: String,
    pub activate_order_type: String,
    pub activate_rth: i32,
    pub submit_price: String,
    pub contract_direction: String,
    pub strike_price: String,
    pub contract_size: String,
    pub monitor_price: String,
    pub button_control: USButtonControl,
    pub charge_detail: Option<USChargeDetail>,
    pub attached_orders: Vec<USAttachedOrder>,
    pub order_histories: Vec<USOrderHistory>,
}

impl From<longbridge::trade::USOrderDetail> for USOrderDetail {
    fn from(v: longbridge::trade::USOrderDetail) -> Self {
        Self {
            id: v.id,
            aaid: v.aaid,
            account_channel: v.account_channel,
            action: v.action,
            symbol: v.symbol,
            underlying_symbol: v.underlying_symbol,
            security_type: v.security_type,
            name: v.name,
            currency: v.currency,
            trade_currency: v.trade_currency,
            order_type: v.order_type,
            status: v.status,
            price: v.price,
            quantity: v.quantity,
            executed_qty: v.executed_qty,
            executed_price: v.executed_price,
            executed_amount: v.executed_amount,
            operate_direction: v.operate_direction,
            time_in_force: v.time_in_force,
            gtd: v.gtd,
            tag: v.tag,
            msg: v.msg,
            force_only_rth: v.force_only_rth,
            submitted_at: v.submitted_at,
            done_at: v.done_at,
            trigger_price: v.trigger_price,
            trigger_at: v.trigger_at,
            trigger_status: v.trigger_status,
            trigger_exchange: v.trigger_exchange,
            trigger_last_done: v.trigger_last_done,
            trigger_count: v.trigger_count,
            tailing_amount: v.tailing_amount,
            tailing_percent: v.tailing_percent,
            limit_offset: v.limit_offset,
            limit_depth_level: v.limit_depth_level,
            market_price: v.market_price,
            submitted_amount: v.submitted_amount,
            estimated_fee: v.estimated_fee,
            free_status: v.free_status,
            free_amount: v.free_amount,
            free_currency: v.free_currency,
            deductions_status: v.deductions_status,
            deductions_amount: v.deductions_amount,
            deductions_currency: v.deductions_currency,
            platform_deductions_status: v.platform_deductions_status,
            platform_deductions_amount: v.platform_deductions_amount,
            platform_deductions_currency: v.platform_deductions_currency,
            display_account: v.display_account,
            settlement_account: v.settlement_account,
            settlement_channel: v.settlement_channel,
            customer_name: v.customer_name,
            real_name: v.real_name,
            en_name: v.en_name,
            joint_real_name: v.joint_real_name,
            joint_en_name: v.joint_en_name,
            org_id: v.org_id,
            bcan: v.bcan,
            op_entrust_way: v.op_entrust_way,
            op_entrust_way_name: v.op_entrust_way_name,
            remark: v.remark,
            notice: v.notice,
            short_sell_type: v.short_sell_type,
            ploy_type: v.ploy_type,
            ploy_id: v.ploy_id,
            ploy_status: v.ploy_status,
            trend: v.trend,
            withdrawal_reason: v.withdrawal_reason,
            activate_order_type: v.activate_order_type,
            activate_rth: v.activate_rth,
            submit_price: v.submit_price,
            contract_direction: v.contract_direction,
            strike_price: v.strike_price,
            contract_size: v.contract_size,
            monitor_price: v.monitor_price,
            button_control: v.button_control.into(),
            charge_detail: v.charge_detail.map(Into::into),
            attached_orders: v.attached_orders.into_iter().map(Into::into).collect(),
            order_histories: v.order_histories.into_iter().map(Into::into).collect(),
        }
    }
}

/// Response for us_order_detail.
#[napi_derive::napi(object, js_name = "USOrderDetailResponse")]
#[derive(Debug, Clone, Default)]
pub struct USOrderDetailResponse {
    pub order: Option<USOrderDetail>,
    pub current_attached_order: Option<USOrderDetail>,
    pub current_millisecond: String,
}

impl From<longbridge::trade::USOrderDetailResponse> for USOrderDetailResponse {
    fn from(v: longbridge::trade::USOrderDetailResponse) -> Self {
        Self {
            order: v.order.map(Into::into),
            current_attached_order: v.current_attached_order.map(Into::into),
            current_millisecond: v.current_millisecond,
        }
    }
}

// ── Grid trading types ────────────────────────────────────────────────────

/// Grid trading master-order changed message.
#[napi_derive::napi]
#[derive(Debug, JsObject)]
#[js(remote = "longbridge::trade::PushGridOrderChanged")]
pub struct PushGridOrderChanged {
    /// Grid master order ID
    order_id: String,
    /// Order status
    status: String,
    /// Security symbol (e.g. `700.HK`)
    symbol: String,
    /// Suspend reason, if any
    suspend_reason: String,
    /// Submitted base price
    submitted_base_price: String,
    /// Current base price
    current_base_price: String,
    /// Upper price bound
    upper_limit_price: String,
    /// Lower price bound
    lower_limit_price: String,
    /// Trigger price type
    trigger_price_type: i32,
    /// Quantity per trigger
    trigger_quantity: String,
    /// Settlement currency
    settlement_currency: String,
    /// Time in force (`0` = Day, `1` = GTC, `6` = GTD)
    time_in_force: i32,
    /// Regular trading hours flag
    rth: i32,
    /// Sell-side order type when depth is 0
    grid_order_type_up: String,
    /// Buy-side order type when depth is 0
    grid_order_type_down: String,
}
