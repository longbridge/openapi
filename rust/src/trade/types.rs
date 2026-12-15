use std::collections::BTreeMap;

use num_enum::{FromPrimitive, IntoPrimitive};
use rust_decimal::Decimal;
use serde::{Deserialize, Deserializer, Serialize, Serializer};
use strum_macros::{Display, EnumString};
use time::{Date, OffsetDateTime};

use crate::{Market, serde_utils};

/// Order type
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
#[allow(clippy::upper_case_acronyms)]
pub enum OrderType {
    /// Unknown
    Unknown,
    /// Limit Order
    #[strum(serialize = "LO")]
    LO,
    /// Enhanced Limit Order
    #[strum(serialize = "ELO")]
    ELO,
    /// Market Order
    #[strum(serialize = "MO")]
    MO,
    /// At-auction Order
    #[strum(serialize = "AO")]
    AO,
    /// At-auction Limit Order
    #[strum(serialize = "ALO")]
    ALO,
    /// Odd Lots
    #[strum(serialize = "ODD")]
    ODD,
    /// Limit If Touched
    #[strum(serialize = "LIT")]
    LIT,
    /// Market If Touched
    #[strum(serialize = "MIT")]
    MIT,
    /// Trailing Limit If Touched (Trailing Amount)
    #[strum(serialize = "TSLPAMT")]
    TSLPAMT,
    /// Trailing Limit If Touched (Trailing Percent)
    #[strum(serialize = "TSLPPCT")]
    TSLPPCT,
    /// Trailing Market If Touched (Trailing Amount)
    #[strum(serialize = "TSMAMT")]
    TSMAMT,
    /// Trailing Market If Touched (Trailing Percent)
    #[strum(serialize = "TSMPCT")]
    TSMPCT,
    /// Special Limit Order
    #[strum(serialize = "SLO")]
    SLO,
}

/// Order status
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum OrderStatus {
    /// Unknown
    Unknown,
    /// Not reported
    #[strum(serialize = "NotReported")]
    NotReported,
    /// Not reported (Replaced Order)
    #[strum(serialize = "ReplacedNotReported")]
    ReplacedNotReported,
    /// Not reported (Protected Order)
    #[strum(serialize = "ProtectedNotReported")]
    ProtectedNotReported,
    /// Not reported (Conditional Order)
    #[strum(serialize = "VarietiesNotReported")]
    VarietiesNotReported,
    /// Filled
    #[strum(serialize = "FilledStatus")]
    Filled,
    /// Wait To New
    #[strum(serialize = "WaitToNew")]
    WaitToNew,
    /// New
    #[strum(serialize = "NewStatus")]
    New,
    /// Wait To Replace
    #[strum(serialize = "WaitToReplace")]
    WaitToReplace,
    /// Pending Replace
    #[strum(serialize = "PendingReplaceStatus")]
    PendingReplace,
    /// Replaced
    #[strum(serialize = "ReplacedStatus")]
    Replaced,
    /// Partial Filled
    #[strum(serialize = "PartialFilledStatus")]
    PartialFilled,
    /// Wait To Cancel
    #[strum(serialize = "WaitToCancel")]
    WaitToCancel,
    /// Pending Cancel
    #[strum(serialize = "PendingCancelStatus")]
    PendingCancel,
    /// Rejected
    #[strum(serialize = "RejectedStatus")]
    Rejected,
    /// Canceled
    #[strum(serialize = "CanceledStatus")]
    Canceled,
    /// Expired
    #[strum(serialize = "ExpiredStatus")]
    Expired,
    /// Partial Withdrawal
    #[strum(serialize = "PartialWithdrawal")]
    PartialWithdrawal,
    /// Monitoring (Time-Conditional Order)
    #[strum(serialize = "DelayedNotReported")]
    DelayedNotReported,
}

/// Execution
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct Execution {
    /// Order ID
    pub order_id: String,
    /// Execution ID
    pub trade_id: String,
    /// Security code
    pub symbol: String,
    /// Trade done time
    #[serde(
        serialize_with = "time::serde::rfc3339::serialize",
        deserialize_with = "serde_utils::timestamp::deserialize"
    )]
    pub trade_done_at: OffsetDateTime,
    /// Executed quantity
    pub quantity: Decimal,
    /// Executed price
    pub price: Decimal,
    /// Order side. `Unknown` when the response omits it, as
    /// `/v1/trade/execution/history` does for Longbridge US accounts.
    #[serde(default)]
    pub side: OrderSide,
}

/// Response for get all executions request
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct AllExecutionsResponse {
    /// Has more records
    pub has_more: bool,
    /// Execution list
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trades: Vec<Execution>,
}

/// Order side
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum OrderSide {
    /// Unknown
    Unknown,
    /// Buy
    #[strum(serialize = "Buy")]
    Buy,
    /// Sell
    #[strum(serialize = "Sell")]
    Sell,
}

/// Order trigger price type
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum TriggerPriceType {
    /// Unknown
    Unknown,
    /// Limit If Touched
    #[strum(serialize = "LIT")]
    LimitIfTouched,
    /// Market If Touched
    #[strum(serialize = "MIT")]
    MarketIfTouched,
}

/// Order tag
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum OrderTag {
    /// Unknown
    Unknown,
    /// Normal Order
    #[strum(serialize = "Normal")]
    Normal,
    /// Long term Order
    #[strum(serialize = "Gtc")]
    LongTerm,
    /// Grey Order
    #[strum(serialize = "Grey")]
    Grey,
}

/// Time in force Type
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum TimeInForceType {
    /// Unknown
    Unknown,
    /// Day Order
    #[strum(serialize = "Day")]
    Day,
    /// Good Til Canceled Order
    #[strum(serialize = "GTC")]
    GoodTilCanceled,
    /// Good Til Date Order
    #[strum(serialize = "GTD")]
    GoodTilDate,
}

/// Trigger status
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum TriggerStatus {
    /// Unknown
    Unknown,
    /// Deactive
    #[strum(serialize = "DEACTIVE")]
    Deactive,
    /// Active
    #[strum(serialize = "ACTIVE")]
    Active,
    /// Released
    #[strum(serialize = "RELEASED")]
    Released,
}

/// Enable or disable outside regular trading hours
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum OutsideRTH {
    /// Unknown
    Unknown,
    /// Regular trading hour only
    #[strum(serialize = "RTH_ONLY")]
    RTHOnly,
    /// Any time
    #[strum(serialize = "ANY_TIME")]
    AnyTime,
    /// Overnight
    #[strum(serialize = "OVERNIGHT")]
    Overnight,
    /// Option pre-market
    #[strum(serialize = "OPTION_PRE_MARKET")]
    OptionPreMarket,
    /// Option pre-market and overnight
    #[strum(serialize = "PRE_MARKET_AND_OVERNIGHT")]
    PreMarketAndOvernight,
}

/// Attached order type
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum AttachedOrderType {
    /// Unknown
    Unknown,
    /// Take profit
    #[strum(serialize = "PROFIT_TAKER")]
    ProfitTaker,
    /// Stop loss
    #[strum(serialize = "STOP_LOSS")]
    StopLoss,
    /// Bracket order
    #[strum(serialize = "BRACKET")]
    Bracket,
}

/// Attached order detail
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct AttachedOrderDetail {
    /// Attached order ID
    pub order_id: String,
    /// Attached order type
    pub attached_type_display: AttachedOrderType,
    /// Trigger price
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub trigger_price: Option<Decimal>,
    /// Quantity
    pub quantity: Decimal,
    /// Executed quantity
    pub executed_qty: Decimal,
    /// Order status
    pub status: OrderStatus,
    /// Last updated time (unix timestamp seconds)
    #[serde(
        serialize_with = "time::serde::rfc3339::serialize",
        deserialize_with = "serde_utils::timestamp::deserialize"
    )]
    pub updated_at: OffsetDateTime,
    /// Whether withdrawn
    pub withdrawn: bool,
    /// GTD date
    #[serde(with = "serde_utils::date_opt")]
    pub gtd: Option<Date>,
    /// Time in force
    pub time_in_force: TimeInForceType,
    /// Counter order ID
    pub counter_id: String,
    /// Trigger status
    #[serde(with = "serde_utils::trigger_status")]
    pub trigger_status: Option<TriggerStatus>,
    /// Executed amount
    pub executed_amount: Decimal,
    /// Tag
    pub tag: OrderTag,
    /// Submitted time (unix timestamp seconds)
    #[serde(
        serialize_with = "time::serde::rfc3339::serialize",
        deserialize_with = "serde_utils::timestamp::deserialize"
    )]
    pub submitted_at: OffsetDateTime,
    /// Executed price
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub executed_price: Option<Decimal>,
    /// Force RTH only
    #[serde(with = "serde_utils::outside_rth")]
    pub force_only_rth: Option<OutsideRTH>,
    /// Whether reviewed
    pub reviewed: bool,
    /// Order type to submit after trigger
    pub activate_order_type: OrderType,
    /// RTH setting for activated order
    #[serde(with = "serde_utils::outside_rth")]
    pub activate_rth: Option<OutsideRTH>,
    /// Submit price (limit price)
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub submit_price: Option<Decimal>,
    /// Bid/ask depth level of the limit order submitted price
    #[serde(
        default,
        deserialize_with = "serde_utils::int32_opt_null_or_0_is_none::deserialize",
        serialize_with = "serde_utils::int32_opt_0_is_none::serialize"
    )]
    pub limit_depth_level: Option<i32>,
}

/// Multi-leg strategy
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum MultiLegStrategy {
    /// Unknown
    Unknown,
    /// Covered call (covered stock)
    #[strum(to_string = "CoveredCall", serialize = "0")]
    CoveredCall,
    /// Covered put (covered stock)
    #[strum(to_string = "CoveredPut", serialize = "1")]
    CoveredPut,
    /// Vertical call spread
    #[strum(to_string = "VerticalCallSpread", serialize = "2")]
    VerticalCallSpread,
    /// Vertical put spread
    #[strum(to_string = "VerticalPutSpread", serialize = "3")]
    VerticalPutSpread,
    /// Collar
    #[strum(to_string = "Collar", serialize = "4")]
    Collar,
    /// Straddle
    #[strum(to_string = "Straddle", serialize = "5")]
    Straddle,
    /// Strangle
    #[strum(to_string = "Strangle", serialize = "6")]
    Strangle,
    /// Calendar call spread
    #[strum(to_string = "CalendarCallSpread", serialize = "7")]
    CalendarCallSpread,
    /// Calendar put spread
    #[strum(to_string = "CalendarPutSpread", serialize = "8")]
    CalendarPutSpread,
}

/// Multi-leg position direction
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum MultiLegPosition {
    /// Unknown
    Unknown,
    /// Long
    #[strum(serialize = "LONG")]
    Long,
    /// Short
    #[strum(serialize = "SHORT")]
    Short,
}

/// Option contract type
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum ContractDirection {
    /// Unknown
    Unknown,
    /// Call
    #[strum(serialize = "C")]
    Call,
    /// Put
    #[strum(serialize = "P")]
    Put,
}

/// A leg of a multi-leg combination order
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct MultiLegOrderLeg {
    /// Option symbol, in `ticker.region` format
    pub symbol: String,
    /// Order side
    pub side: OrderSide,
    /// Position direction
    pub position: MultiLegPosition,
    /// Leg ratio quantity
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub ratio_quantity: Decimal,
    /// Strike price
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub strike_price: Option<Decimal>,
    /// Option expiry date
    #[serde(default, with = "serde_utils::date_ymd_opt")]
    pub expire_date: Option<Date>,
    /// Contract type
    pub contract_direction: ContractDirection,
}

/// Multi-leg strategy information
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct MultiLegInfo {
    /// Multi-leg strategy
    pub strategy: MultiLegStrategy,
    /// Strategy name
    pub strategy_name: String,
    /// Multi-leg combination ID
    pub multileg_id: String,
    /// Multi-leg combination code
    pub code: String,
    /// Legs of the combination order
    #[serde(default)]
    pub legs: Vec<MultiLegOrderLeg>,
}

/// Order
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct Order {
    /// Order ID
    pub order_id: String,
    /// Order status
    pub status: OrderStatus,
    /// Stock name
    pub stock_name: String,
    /// Submitted quantity
    pub quantity: Decimal,
    /// Executed quantity
    pub executed_quantity: Decimal,
    /// Submitted price
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub price: Option<Decimal>,
    /// Executed price
    #[serde(with = "serde_utils::decimal_opt_0_is_none")]
    pub executed_price: Option<Decimal>,
    /// Submitted time
    #[serde(
        serialize_with = "time::serde::rfc3339::serialize",
        deserialize_with = "serde_utils::timestamp::deserialize"
    )]
    pub submitted_at: OffsetDateTime,
    /// Order side
    pub side: OrderSide,
    /// Security code
    pub symbol: String,
    /// Order type
    pub order_type: OrderType,
    /// Last done
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub last_done: Option<Decimal>,
    /// `LIT` / `MIT` Order Trigger Price
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub trigger_price: Option<Decimal>,
    /// Rejected Message or remark
    pub msg: String,
    /// Order tag
    pub tag: OrderTag,
    /// Time in force type
    pub time_in_force: TimeInForceType,
    /// Long term order expire date
    #[serde(with = "serde_utils::date_opt")]
    pub expire_date: Option<Date>,
    /// Last updated time
    #[serde(
        deserialize_with = "serde_utils::timestamp_opt::deserialize",
        serialize_with = "serde_utils::rfc3339_opt::serialize"
    )]
    pub updated_at: Option<OffsetDateTime>,
    /// Conditional order trigger time
    #[serde(
        deserialize_with = "serde_utils::timestamp_opt::deserialize",
        serialize_with = "serde_utils::rfc3339_opt::serialize"
    )]
    pub trigger_at: Option<OffsetDateTime>,
    /// `TSMAMT` / `TSLPAMT` order trailing amount
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub trailing_amount: Option<Decimal>,
    /// `TSMPCT` / `TSLPPCT` order trailing percent
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub trailing_percent: Option<Decimal>,
    /// `TSLPAMT` / `TSLPPCT` order limit offset amount
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub limit_offset: Option<Decimal>,
    /// Conditional order trigger status
    #[serde(with = "serde_utils::trigger_status")]
    pub trigger_status: Option<TriggerStatus>,
    /// Currency
    pub currency: String,
    /// Enable or disable outside regular trading hours
    #[serde(with = "serde_utils::outside_rth")]
    pub outside_rth: Option<OutsideRTH>,
    /// Limit depth level
    #[serde(with = "serde_utils::int32_opt_0_is_none")]
    pub limit_depth_level: Option<i32>,
    /// Trigger count
    #[serde(with = "serde_utils::int32_opt_0_is_none")]
    pub trigger_count: Option<i32>,
    /// Monitor price
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub monitor_price: Option<Decimal>,
    /// Remark
    pub remark: String,
    /// Time-condition submit time (`None` when the order is not a
    /// time-condition order)
    #[serde(
        default,
        deserialize_with = "serde_utils::timestamp_opt_lenient::deserialize",
        serialize_with = "serde_utils::rfc3339_opt::serialize"
    )]
    pub delayed_until: Option<OffsetDateTime>,
    /// Attached orders
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub attached_orders: Vec<AttachedOrderDetail>,
    /// Multi-leg strategy information (only present for multi-leg option
    /// combination orders)
    #[serde(default)]
    pub multi_leg: Option<MultiLegInfo>,
}

/// Commission-free Status
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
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
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum DeductionStatus {
    /// Unknown
    Unknown,
    /// Pending Settlement
    #[strum(serialize = "NONE")]
    None,
    /// Settled with no data
    #[strum(serialize = "NO_DATA")]
    NoData,
    /// Settled and pending distribution
    #[strum(serialize = "PENDING")]
    Pending,
    /// Settled and distributed
    #[strum(serialize = "DONE")]
    Done,
}

/// Charge category code
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, EnumString, Display)]
pub enum ChargeCategoryCode {
    /// Unknown
    Unknown,
    /// Broker
    #[strum(serialize = "BROKER_FEES")]
    Broker,
    /// Third
    #[strum(serialize = "THIRD_FEES")]
    Third,
}

/// Order history detail
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct OrderHistoryDetail {
    /// Executed price for executed orders, submitted price for expired,
    /// canceled, rejected orders, etc.
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub price: Decimal,
    /// Executed quantity for executed orders, remaining quantity for expired,
    /// canceled, rejected orders, etc.
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub quantity: Decimal,
    /// Order status
    pub status: OrderStatus,
    /// Execution or error message
    pub msg: String,
    /// Occurrence time
    #[serde(
        serialize_with = "time::serde::rfc3339::serialize",
        deserialize_with = "serde_utils::timestamp::deserialize"
    )]
    pub time: OffsetDateTime,
}

/// Order charge fee
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct OrderChargeFee {
    /// Charge code
    pub code: String,
    /// Charge name
    pub name: String,
    /// Charge amount
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub amount: Decimal,
    /// Charge currency
    pub currency: String,
}

/// Order charge item
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct OrderChargeItem {
    /// Charge category code
    pub code: ChargeCategoryCode,
    /// Charge category name
    pub name: String,
    /// Charge details
    pub fees: Vec<OrderChargeFee>,
}

/// Order charge detail
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct OrderChargeDetail {
    /// Total charges amount
    pub total_amount: Decimal,
    /// Settlement currency
    pub currency: String,
    /// Order charge items
    pub items: Vec<OrderChargeItem>,
}

/// Order detail
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct OrderDetail {
    /// Order ID
    pub order_id: String,
    /// Order status
    pub status: OrderStatus,
    /// Stock name
    pub stock_name: String,
    /// Submitted quantity
    pub quantity: Decimal,
    /// Executed quantity
    pub executed_quantity: Decimal,
    /// Submitted price
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub price: Option<Decimal>,
    /// Executed price
    #[serde(with = "serde_utils::decimal_opt_0_is_none")]
    pub executed_price: Option<Decimal>,
    /// Submitted time
    #[serde(
        serialize_with = "time::serde::rfc3339::serialize",
        deserialize_with = "serde_utils::timestamp::deserialize"
    )]
    pub submitted_at: OffsetDateTime,
    /// Order side
    pub side: OrderSide,
    /// Security code
    pub symbol: String,
    /// Order type
    pub order_type: OrderType,
    /// Last done
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub last_done: Option<Decimal>,
    /// `LIT` / `MIT` Order Trigger Price
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub trigger_price: Option<Decimal>,
    /// Rejected Message or remark
    pub msg: String,
    /// Order tag
    pub tag: OrderTag,
    /// Time in force type
    pub time_in_force: TimeInForceType,
    /// Long term order expire date
    #[serde(with = "serde_utils::date_opt")]
    pub expire_date: Option<Date>,
    /// Last updated time
    #[serde(
        deserialize_with = "serde_utils::timestamp_opt::deserialize",
        serialize_with = "serde_utils::rfc3339_opt::serialize"
    )]
    pub updated_at: Option<OffsetDateTime>,
    /// Conditional order trigger time
    #[serde(
        deserialize_with = "serde_utils::timestamp_opt::deserialize",
        serialize_with = "serde_utils::rfc3339_opt::serialize"
    )]
    pub trigger_at: Option<OffsetDateTime>,
    /// `TSMAMT` / `TSLPAMT` order trailing amount
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub trailing_amount: Option<Decimal>,
    /// `TSMPCT` / `TSLPPCT` order trailing percent
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub trailing_percent: Option<Decimal>,
    /// `TSLPAMT` / `TSLPPCT` order limit offset amount
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub limit_offset: Option<Decimal>,
    /// Conditional order trigger status
    #[serde(with = "serde_utils::trigger_status")]
    pub trigger_status: Option<TriggerStatus>,
    /// Currency
    pub currency: String,
    /// Enable or disable outside regular trading hours
    #[serde(with = "serde_utils::outside_rth")]
    pub outside_rth: Option<OutsideRTH>,
    /// Limit depth level
    #[serde(with = "serde_utils::int32_opt_0_is_none")]
    pub limit_depth_level: Option<i32>,
    /// Trigger count
    #[serde(with = "serde_utils::int32_opt_0_is_none")]
    pub trigger_count: Option<i32>,
    /// Monitor price
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub monitor_price: Option<Decimal>,
    /// Remark
    pub remark: String,
    /// Time-condition submit time (`None` when the order is not a
    /// time-condition order)
    #[serde(
        default,
        deserialize_with = "serde_utils::timestamp_opt_lenient::deserialize",
        serialize_with = "serde_utils::rfc3339_opt::serialize"
    )]
    pub delayed_until: Option<OffsetDateTime>,
    /// Commission-free Status
    pub free_status: CommissionFreeStatus,
    /// Commission-free amount
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub free_amount: Option<Decimal>,
    /// Commission-free currency
    #[serde(with = "serde_utils::symbol_opt")]
    pub free_currency: Option<String>,
    /// Deduction status
    pub deductions_status: DeductionStatus,
    /// Deduction amount
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub deductions_amount: Option<Decimal>,
    /// Deduction currency
    #[serde(with = "serde_utils::symbol_opt")]
    pub deductions_currency: Option<String>,
    /// Platform fee deduction status
    pub platform_deducted_status: DeductionStatus,
    /// Platform deduction amount
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub platform_deducted_amount: Option<Decimal>,
    /// Platform deduction currency
    #[serde(with = "serde_utils::symbol_opt")]
    pub platform_deducted_currency: Option<String>,
    /// Order history details
    pub history: Vec<OrderHistoryDetail>,
    /// Order charges
    pub charge_detail: Option<OrderChargeDetail>,
    /// Attached orders
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub attached_orders: Vec<AttachedOrderDetail>,
    /// Multi-leg strategy information (only present for multi-leg option
    /// combination orders)
    #[serde(default)]
    pub multi_leg: Option<MultiLegInfo>,
}

/// Cash info
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct CashInfo {
    /// Withdraw cash
    pub withdraw_cash: Decimal,
    /// Available cash
    pub available_cash: Decimal,
    /// Frozen cash
    pub frozen_cash: Decimal,
    /// Cash to be settled
    pub settling_cash: Decimal,
    /// Currency
    pub currency: String,
    /// Redeemable cash. Older responses omit it; it then reads as `0`.
    #[serde(default, with = "serde_utils::decimal_empty_is_0")]
    pub redemption_cash: Decimal,
}

/// Frozen transaction fee
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct FrozenTransactionFee {
    /// Currency
    pub currency: String,
    /// Frozen transaction fee amount
    pub frozen_transaction_fee: Decimal,
}

/// Account balance
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct AccountBalance {
    /// Total cash
    pub total_cash: Decimal,
    /// Maximum financing amount
    pub max_finance_amount: Decimal,
    /// Remaining financing amount
    pub remaining_finance_amount: Decimal,
    /// Risk control level
    #[serde(with = "serde_utils::risk_level")]
    pub risk_level: i32,
    /// Margin call
    pub margin_call: Decimal,
    /// Currency
    pub currency: String,
    /// Cash details
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub cash_infos: Vec<CashInfo>,
    /// Net assets
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub net_assets: Decimal,
    /// Initial margin
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub init_margin: Decimal,
    /// Maintenance margin
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub maintenance_margin: Decimal,
    /// Buy power
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub buy_power: Decimal,
    /// Frozen transaction fees
    pub frozen_transaction_fees: Vec<FrozenTransactionFee>,
}

/// Balance type
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, FromPrimitive, IntoPrimitive)]
#[repr(i32)]
pub enum BalanceType {
    /// Unknown
    #[num_enum(default)]
    Unknown = 0,
    /// Cash
    Cash = 1,
    /// Stock
    Stock = 2,
    /// Fund
    Fund = 3,
}

impl Serialize for BalanceType {
    fn serialize<S: Serializer>(&self, serializer: S) -> Result<S::Ok, S::Error> {
        let value: i32 = (*self).into();
        value.serialize(serializer)
    }
}

impl<'de> Deserialize<'de> for BalanceType {
    fn deserialize<D: Deserializer<'de>>(deserializer: D) -> Result<Self, D::Error> {
        let value = i32::deserialize(deserializer)?;
        Ok(BalanceType::from(value))
    }
}

/// Cash flow direction
#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq, FromPrimitive, Serialize)]
#[repr(i32)]
pub enum CashFlowDirection {
    /// Unknown
    #[num_enum(default)]
    Unknown,
    /// Out
    Out = 1,
    /// In
    In = 2,
}

impl<'de> Deserialize<'de> for CashFlowDirection {
    fn deserialize<D: Deserializer<'de>>(deserializer: D) -> Result<Self, D::Error> {
        let value = i32::deserialize(deserializer)?;
        Ok(CashFlowDirection::from(value))
    }
}

/// Cash flow
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct CashFlow {
    /// Cash flow name
    pub transaction_flow_name: String,
    /// Outflow direction
    pub direction: CashFlowDirection,
    /// Balance type
    pub business_type: BalanceType,
    /// Cash amount
    pub balance: Decimal,
    /// Cash currency
    pub currency: String,
    /// Business time
    #[serde(
        serialize_with = "time::serde::rfc3339::serialize",
        deserialize_with = "serde_utils::timestamp::deserialize"
    )]
    pub business_time: OffsetDateTime,
    /// Associated Stock code information
    #[serde(with = "serde_utils::symbol_opt")]
    pub symbol: Option<String>,
    /// Cash flow description
    pub description: String,
}

/// Fund positions response
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct FundPositionsResponse {
    /// Channels
    #[serde(rename = "list")]
    pub channels: Vec<FundPositionChannel>,
}

/// Fund position channel
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct FundPositionChannel {
    /// Account type
    pub account_channel: String,

    /// Fund positions
    #[serde(
        default,
        deserialize_with = "crate::serde_utils::null_as_default",
        rename = "fund_info"
    )]
    pub positions: Vec<FundPosition>,
}

/// Fund position
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct FundPosition {
    /// Fund counter id (the ISIN is the last `/`-separated segment)
    #[serde(alias = "symbol")]
    pub counter_id: String,
    /// Current equity
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub current_net_asset_value: Decimal,
    /// Current equity time
    #[serde(
        serialize_with = "time::serde::rfc3339::serialize",
        deserialize_with = "serde_utils::timestamp::deserialize"
    )]
    pub net_asset_value_day: OffsetDateTime,
    /// Fund name
    pub symbol_name: String,
    /// Currency
    pub currency: String,
    /// Net cost
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub cost_net_asset_value: Decimal,
    /// Holding units
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub holding_units: Decimal,
}

/// Stock positions response
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct StockPositionsResponse {
    /// Channels
    #[serde(rename = "list")]
    pub channels: Vec<StockPositionChannel>,
}

/// Stock position channel
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct StockPositionChannel {
    /// Account type
    pub account_channel: String,

    /// Stock positions
    #[serde(
        default,
        deserialize_with = "crate::serde_utils::null_as_default",
        rename = "stock_info"
    )]
    pub positions: Vec<StockPosition>,
}

/// Stock position
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct StockPosition {
    /// Stock code
    pub symbol: String,
    /// Stock name
    pub symbol_name: String,
    /// The number of holdings
    pub quantity: Decimal,
    /// Available quantity
    pub available_quantity: Decimal,
    /// Currency
    pub currency: String,
    /// Cost Price(According to the client's choice of average purchase or
    /// diluted cost)
    #[serde(with = "serde_utils::decimal_empty_is_0")]
    pub cost_price: Decimal,
    /// Market
    pub market: Market,
    /// Initial position before market opening
    #[serde(with = "serde_utils::decimal_opt_empty_is_none")]
    pub init_quantity: Option<Decimal>,
}

/// Margin ratio
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct MarginRatio {
    /// Initial margin ratio
    pub im_factor: Decimal,
    /// Maintain the initial margin ratio
    pub mm_factor: Decimal,
    /// Forced close-out margin ratio
    pub fm_factor: Decimal,
}

/// Risk assessment (suitability questionnaire) result of the current member
///
/// Mirrors the server response of `GET /v1/members/me/risk-assessment`
/// field-for-field. Decoding is lenient: integers are accepted as JSON integers
/// or integer strings (anything else becomes 0), string fields render
/// non-string values as JSON text (null becomes empty), and a map or list
/// field holding anything other than an object / array (e.g. null, or `[]` for
/// a map) becomes empty.
#[derive(Debug, Clone, Default, Serialize, Deserialize)]
pub struct RiskAssessment {
    /// Risk level of the latest questionnaire (e.g. `A5`).
    ///
    /// The server does not document the scale, so do not infer an ordering
    /// between levels; report the value as-is. May be empty; the server does
    /// not document when.
    #[serde(default, deserialize_with = "serde_utils::string_lenient")]
    pub risk: String,
    /// Professional investor (PI) status code, as returned by the server.
    ///
    /// The server does not document the code values; treat it as an opaque
    /// identifier rather than inferring an ordering from it.
    #[serde(default, deserialize_with = "serde_utils::int32_lenient")]
    pub pi: i32,
    /// Approval states keyed by item (e.g. `car`, `cka`, `risk_audit`,
    /// `is_corporate_client`).
    ///
    /// Values are the server's strings, not booleans: `is_corporate_client`
    /// arrives as `"true"` / `"false"`, so compare the string rather than
    /// testing it for truthiness.
    #[serde(default, deserialize_with = "serde_utils::string_map_lenient")]
    pub approvals: BTreeMap<String, String>,
    /// Re-authentication flag, as returned by the server (empty when not set)
    #[serde(default, deserialize_with = "serde_utils::string_lenient")]
    pub re_authentication: String,
    /// Professional investor status end time, as returned by the server (`0`
    /// when not set).
    ///
    /// Deliberately left as the raw integer: the server does not document the
    /// unit (seconds or milliseconds), so the SDK does not convert it to a
    /// timestamp the way other `*_at` fields are converted. Confirm the unit
    /// with the gateway before interpreting a non-zero value.
    #[serde(default, deserialize_with = "serde_utils::int64_lenient")]
    pub pi_end_at: i64,
    /// Deadlines keyed by item, as returned by the server.
    ///
    /// Raw integers, with the same undocumented unit as [`Self::pi_end_at`].
    #[serde(default, deserialize_with = "serde_utils::int64_map_lenient")]
    pub deadlines: BTreeMap<String, i64>,
    /// Date of the latest risk assessment, as returned by the server (e.g.
    /// `2026-10-14`).
    ///
    /// Kept as the server's string rather than a `Date`: the server is not
    /// documented to guarantee the `yyyy-mm-dd` form. May be empty; a null or
    /// absent value also decodes to an empty string, so emptiness does not by
    /// itself mean "never assessed".
    #[serde(default, deserialize_with = "serde_utils::string_lenient")]
    pub risk_assessment_at: String,
    /// Questionnaire score
    #[serde(default, deserialize_with = "serde_utils::int32_lenient")]
    pub score: i32,
    /// Strategy risk levels of the member. The server does not document what
    /// these levels permit, so do not read them as a trading entitlement.
    #[serde(default, deserialize_with = "serde_utils::string_vec_lenient")]
    pub strategy_risk_levels: Vec<String>,
}

impl_serde_for_enum_string!(
    OrderType,
    OrderStatus,
    OrderSide,
    TriggerPriceType,
    OrderTag,
    TimeInForceType,
    TriggerStatus,
    OutsideRTH,
    CommissionFreeStatus,
    DeductionStatus,
    ChargeCategoryCode
);
impl_serde_for_enum_string!(AttachedOrderType);
impl_default_for_enum_string!(AttachedOrderType);
impl_serde_for_enum_string!(MultiLegStrategy, MultiLegPosition, ContractDirection);
impl_default_for_enum_string!(MultiLegStrategy, MultiLegPosition, ContractDirection);
impl_default_for_enum_string!(
    OrderType,
    OrderStatus,
    OrderSide,
    TriggerPriceType,
    OrderTag,
    TimeInForceType,
    TriggerStatus,
    OutsideRTH,
    CommissionFreeStatus,
    DeductionStatus,
    ChargeCategoryCode
);

// ── US-market types
// ───────────────────────────────────────────────────────────

/// Request for [`crate::TradeContext::us_query_orders`], modelled after
/// [`crate::GetHistoryOrdersOptions`] for HK/CN orders.
///
/// `query_type`: 0 = all (includes Rejected), 1 = pending, 2 = history (filled
/// only). Default 0 matches what the app shows as "past orders".
///
/// `symbol` accepts a user-facing symbol e.g. `"AAPL.US"` or `"DOGEUSD.BKKT"`
/// and is sent to the server as-is.
#[derive(Debug, Clone, Default)]
pub struct GetUSHistoryOrders {
    /// Optional symbol filter, e.g. `"AAPL.US"`.
    pub symbol: Option<String>,
    /// Direction filter. [`crate::OrderSide::Unknown`] = all (default).
    pub side: OrderSide,
    /// Start timestamp (seconds). Defaults to 90 days ago.
    pub start_at: i64,
    /// End timestamp (seconds). Defaults to now.
    pub end_at: i64,
    /// 0 = all, 1 = pending, 2 = history (filled only). Default 0.
    pub query_type: i32,
    /// Page number, 1-based. Default 1.
    pub page: i32,
    /// Page size. Default 20.
    pub limit: i32,
}

/// Alias kept for backward compatibility.
pub type QueryUSOrdersOptions = GetUSHistoryOrders;

/// Internal JSON body sent to POST /v1/us/orders/query.
#[derive(Debug, Clone, Serialize)]
pub(crate) struct USQueryOrdersBody {
    pub account_channel: String,
    pub action: i32,
    pub start_at: f64,
    pub end_at: f64,
    pub symbols: Vec<String>,
    pub security_types: Vec<String>,
    pub query_type: i32,
    pub page: i32,
    pub limit: i32,
    pub query_version: f64,
}

/// Response for [`crate::TradeContext::us_query_orders`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct QueryUSOrdersResponse {
    /// Order list (raw JSON for forward compatibility).
    /// Order ID field is `id` (not `order_id`).
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub orders: Vec<serde_json::Value>,
    /// Total number of orders matching the query.
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub total_count: i32,
}

/// One order state-transition entry within [`USOrderDetail`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USOrderHistory {
    /// Execution type code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub exec_type: i32,
    /// Order status at this transition
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub status: String,
    /// Price at this transition
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub price: String,
    /// Quantity at this transition
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub qty: String,
    /// Transition time (Unix-second string)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub time: String,
    /// Message / note
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub msg: String,
    /// Whether the action was manual
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub is_manually: bool,
    /// Counterparty ID
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub opp_party_id: String,
    /// Trade match ID
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trd_match_id: String,
    /// Operator identifier
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub operator: String,
    /// Entrust channel of the operation
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub op_entrust_way: String,
    /// Cancel/reject response-to code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub cxl_rej_response_to: i32,
    /// Withdrawal reason
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub withdrawal_reason: String,
    /// Counterparty name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub opp_name: String,
    /// Execution ID
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub exec_id: String,
}

/// Action-button state for an order.
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USButtonControl {
    /// Whether the withdraw/cancel action is available
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub withdraw: i32,
    /// Whether the replace/modify action is available
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub replace: i32,
    /// Actions blocked with an exception reason
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub exceptionable: Vec<String>,
}

/// One fee category within [`USChargeDetail`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USChargeItem {
    /// Fee category code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub code: i32,
    /// Fee category name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub name: String,
    /// Individual fee amounts in this category
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub fees: Vec<String>,
}

/// Fee breakdown for an order.
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USChargeDetail {
    /// Fee currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Total fee amount
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub total_amount: String,
    /// Per-category fee breakdown
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub items: Vec<USChargeItem>,
}

/// One bracket/conditional sub-order attached to a main order.
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USAttachedOrder {
    /// Attached-order type (display code)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub attached_type_display: i32,
    /// Executed quantity
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub executed_qty: String,
    /// Order quantity
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub quantity: String,
    /// Order status
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub status: String,
    /// Trigger price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trigger_price: String,
    /// Order ID
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub order_id: String,
    /// Good-till date
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub gtd: String,
    /// Time-in-force code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub time_in_force: i32,
    /// Order tag code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub tag: i32,
    /// Order type to activate on trigger
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub activate_order_type: String,
    /// Whether to activate outside regular trading hours
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub activate_rth: i32,
    /// Submitted price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub submit_price: String,
    /// User-facing trading symbol (e.g. `"NKE.US"`)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub symbol: String,
    /// Whether the order has been withdrawn
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub withdrawn: bool,
}

/// Full typed order object within [`USOrderDetailResponse`].
/// `submitted_at` and `done_at` are raw unix-second strings.
/// `order_histories` is nested inside this object, not at the response top
/// level.
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USOrderDetail {
    /// Order ID
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub id: String,
    /// Internal account ID
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub aaid: String,
    /// Account channel
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub account_channel: String,
    /// Order action code (buy/sell)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub action: i32,
    /// User-facing trading symbol (e.g. `"NKE.US"`)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub symbol: String,
    /// User-facing underlying symbol (options only)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub underlying_symbol: String,
    /// Security type
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub security_type: String,
    /// Security name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub name: String,
    /// Order currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Trade currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trade_currency: String,
    /// Order type
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub order_type: String,
    /// Order status
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub status: String,
    /// Order price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub price: String,
    /// Order quantity
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub quantity: String,
    /// Executed quantity
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub executed_qty: String,
    /// Executed price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub executed_price: String,
    /// Executed amount
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub executed_amount: String,
    /// Operate direction
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub operate_direction: String,
    /// Time-in-force code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub time_in_force: i32,
    /// Good-till date
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub gtd: String,
    /// Order tag code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub tag: i32,
    /// Message / note
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub msg: String,
    /// Whether the order is restricted to regular trading hours
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub force_only_rth: i32,
    /// Submission time (Unix-second string)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub submitted_at: String,
    /// Completion time (Unix-second string)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub done_at: String,
    /// Trigger price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trigger_price: String,
    /// Trigger time (Unix-second string)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trigger_at: String,
    /// Trigger status code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trigger_status: i32,
    /// Trigger exchange
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trigger_exchange: String,
    /// Last-done price at trigger
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trigger_last_done: String,
    /// Number of times triggered
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trigger_count: i32,
    /// Trailing amount (trailing-stop orders)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub tailing_amount: String,
    /// Trailing percent (trailing-stop orders)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub tailing_percent: String,
    /// Limit offset (trailing-limit orders)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub limit_offset: String,
    /// Order-book depth level for limit orders
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub limit_depth_level: i32,
    /// Market price at reference
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub market_price: String,
    /// Submitted amount
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub submitted_amount: String,
    /// Estimated fee
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub estimated_fee: String,
    /// Commission-free status code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub free_status: i32,
    /// Commission-free amount
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub free_amount: String,
    /// Commission-free currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub free_currency: String,
    /// Deduction status code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub deductions_status: i32,
    /// Deduction amount
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub deductions_amount: String,
    /// Deduction currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub deductions_currency: String,
    /// Platform deduction status code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub platform_deductions_status: i32,
    /// Platform deduction amount
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub platform_deductions_amount: String,
    /// Platform deduction currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub platform_deductions_currency: String,
    /// Display account
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub display_account: String,
    /// Settlement account
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub settlement_account: String,
    /// Settlement channel
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub settlement_channel: String,
    /// Customer name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub customer_name: String,
    /// Account holder real name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub real_name: String,
    /// Account holder English name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub en_name: String,
    /// Joint-account holder real name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub joint_real_name: String,
    /// Joint-account holder English name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub joint_en_name: String,
    /// Organization ID
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub org_id: String,
    /// Broker-to-client assigned number (HK)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub bcan: String,
    /// Entrust channel code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub op_entrust_way: i32,
    /// Entrust channel name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub op_entrust_way_name: String,
    /// Remark
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub remark: String,
    /// Notice text
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub notice: String,
    /// Short-sell type code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub short_sell_type: i32,
    /// Strategy (ploy) type
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub ploy_type: String,
    /// Strategy (ploy) ID
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub ploy_id: String,
    /// Strategy (ploy) status
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub ploy_status: String,
    /// Trend direction code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trend: i32,
    /// Withdrawal reason
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub withdrawal_reason: String,
    /// Order type to activate on trigger
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub activate_order_type: String,
    /// Whether to activate outside regular trading hours
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub activate_rth: i32,
    /// Submitted price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub submit_price: String,
    /// Contract direction (options)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub contract_direction: String,
    /// Strike price (options)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub strike_price: String,
    /// Contract size (options)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub contract_size: String,
    /// Monitor price (conditional orders)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub monitor_price: String,
    /// Available action buttons
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub button_control: USButtonControl,
    /// Fee breakdown (absent when not applicable)
    pub charge_detail: Option<USChargeDetail>,
    /// Attached bracket/conditional sub-orders
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub attached_orders: Vec<USAttachedOrder>,
    /// Order state-transition history
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub order_histories: Vec<USOrderHistory>,
}

/// Response for [`crate::TradeContext::us_order_detail`].
/// Path: `GET /v1/us/orders/{order_id}`
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USOrderDetailResponse {
    /// Full typed order object; None only on error.
    pub order: Option<USOrderDetail>,
    /// Active bracket/conditional sub-order, or None.
    pub current_attached_order: Option<USOrderDetail>,
    /// Server response timestamp (milliseconds string).
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub current_millisecond: String,
}

/// One cash currency entry in [`USAssetOverview`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USCashEntry {
    /// Currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Cash frozen for pending buys
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub frozen_buy_cash: String,
    /// Outstanding (unsettled) amount
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub outstanding: String,
    /// Settled cash
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub settled_cash: String,
    /// Total amount
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub total_amount: String,
    /// Total cash
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub total_cash: String,
}

/// One cryptocurrency holding in [`USAssetOverview`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USCryptoEntry {
    /// Asset type (e.g. `"CRYPTO"`)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub asset_type: String,
    /// Trading-pair code (e.g. `"BTCUSD"`); the user-facing symbol is
    /// `"<symbol>.<market>"` (e.g. `"BTCUSD.BKKT"`)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub symbol: String,
    /// Holding quantity
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub quantity: String,
    /// Settlement currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Average cost price; empty when the server has none
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub average_cost: String,
    /// Market code (e.g. `"BKKT"`)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub market: String,
    /// Trade status
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trade_status: String,
    /// Previous close price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub prev_close: String,
    /// Latest price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub last_done: String,
    /// Market price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub market_price: String,
    /// Pre-market close price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub pretrade_close: String,
    /// Today's investment value
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub stock_invest_of_today: String,
    /// Today's profit/loss
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub today_pl: String,
    /// Today's investment value (pre-market)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub pretrade_stock_invest_of_today: String,
    /// Today's profit/loss (pre-market)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub pretrade_today_pl: String,
    /// Overnight-session latest price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub night_last_done: String,
    /// Overnight-session previous close
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub night_prev_close: String,
    /// Position side (long/short)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub position_side: String,
    /// Position open time (Unix-second string; `"0"` when unknown)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub open_position_time: String,
    /// Asset name (e.g. `"Bitcoin"`)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub name: String,
    /// Industry classification ID
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub industry_counter_id: String,
    /// Industry name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub industry_name: String,
}

/// One stock/equity position in [`USAssetOverview`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USStockEntry {
    /// Ticker code returned by the API (e.g. `"AAPL"`). See `full_symbol` for
    /// the qualified form.
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub symbol: String,
    /// Qualified user-facing symbol (e.g. `"AAPL.US"`)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub full_symbol: String,
    /// Asset type
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub asset_type: String,
    /// Holding quantity
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub quantity: String,
    /// Currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Average cost price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub average_cost: String,
    /// Market code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub market: String,
    /// Trade status
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub trade_status: String,
    /// Previous close price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub prev_close: String,
    /// Latest price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub last_done: String,
    /// Market price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub market_price: String,
    /// Pre-market close price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub pretrade_close: String,
    /// Today's stock investment value
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub stock_invest_of_today: String,
    /// Today's profit/loss
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub today_pl: String,
    /// Today's stock investment value (pre-market)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub pretrade_stock_invest_of_today: String,
    /// Today's profit/loss (pre-market)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub pretrade_today_pl: String,
    /// Overnight-session latest price
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub night_last_done: String,
    /// Overnight-session previous close
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub night_prev_close: String,
    /// Position side (long/short)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub position_side: String,
    /// Position open time (Unix-second string)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub open_position_time: String,
    /// Security name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub name: String,
    /// Industry classification ID
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub industry_counter_id: String,
    /// Industry name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub industry_name: String,
}

/// Response for [`crate::TradeContext::us_asset_overview`].
/// Field names match the actual API response from `GET /v1/us/assets/overview`.
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USAssetOverview {
    /// Account type
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub account_type: String,
    /// Account snapshot timestamp (Unix-second string → OffsetDateTime).
    #[serde(default, with = "crate::serde_utils::timestamp_opt")]
    pub asset_timestamp: Option<time::OffsetDateTime>,
    /// Cash buying power (top-level convenience field).
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub cash_buy_power: String,
    /// Overnight buying power
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub overnight_buy_power: String,
    /// Account currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Cash balances per currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub cash_list: Vec<USCashEntry>,
    /// Stock/equity positions
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub stock_list: Vec<USStockEntry>,
    /// Option positions (raw JSON)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub option_list: Vec<serde_json::Value>,
    /// Cryptocurrency holdings
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub crypto_list: Vec<USCryptoEntry>,
    /// Multi-leg option strategies (raw JSON)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub multi_leg: serde_json::Value,
}

/// One time-period metric in a [`USRealizedPLEntry`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USRealizedPLMetric {
    /// Realized P&L amount
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub amount: String,
    /// Period code (server-defined; 2 = current month observed in testing).
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub period: i32,
    /// Realized P&L rate
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub rate: String,
}

/// One asset-category entry in [`USRealizedPL`].
/// `category`: 0 = all, 1 = stock, 2 = option, 3 = crypto (server-defined).
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USRealizedPLEntry {
    /// Asset category (0 = all, 1 = stock, 2 = option, 3 = crypto)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub category: i32,
    /// Currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Per-period realized P&L metrics
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub metrics: Vec<USRealizedPLMetric>,
}

/// Request for [`crate::TradeContext::us_realized_pl`], modelled after
/// [`crate::GetUSHistoryOrders`].
#[derive(Debug, Clone, Default)]
pub struct GetUSRealizedPLOptions {
    /// Currency, e.g. `"USD"`. Defaults to `"USD"` if empty.
    pub currency: String,
    /// Asset category filter: `""` = all, `"STOCK"`, `"OPTION"`, `"CRYPTO"`.
    pub category: String,
}

/// Response for [`crate::TradeContext::us_realized_pl`].
/// Field name matches the actual API response from `GET
/// /v1/us/assets/pl/realized`.
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USRealizedPL {
    /// Per-asset-category realized P&L entries
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub realized_pl_list: Vec<USRealizedPLEntry>,
}

/// Request for [`crate::TradeContext::us_available_holding`].
#[derive(Debug, Clone, Default)]
pub struct GetUSAvailableHoldingOptions {
    /// Security symbol, e.g. `"AAPL.US"`, an option symbol such as
    /// `"AAPL261120C345000.US"`, or a crypto pair such as `"BTCUSD.BKKT"`.
    pub symbol: String,
    /// Holding type: `"STOCK"`, `"OPTION"` or `"CRYPTO"`. Defaults to
    /// `"STOCK"` if empty.
    pub equity_type: String,
    /// Position side: `"LONG"` or `"SHORT"`. Defaults to `"LONG"` if empty.
    pub position_side: String,
}

/// Response for [`crate::TradeContext::us_available_holding`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USAvailableHolding {
    /// Quantity available to sell (long) or buy to cover (short); negative for
    /// a short position
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub available_qty: String,
}

/// Buying power in [`USCashAndBuyPower`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USBuyLimitInfo {
    /// Currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Cash buying power
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub cash_buy_power: String,
    /// Overnight buying power
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub overnight_buy_power: String,
    /// Day-trade buying power
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub day_trade_buy_power: String,
    /// Instant buying power
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub instant_buy_power: String,
    /// Intraday margin buying power
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub intraday_margin_buy_power: String,
    /// Option buying power
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub option_buy_power: String,
    /// Crypto buying power
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub crypto_buy_power: String,
    /// Margin maintenance excess used for buying power
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub mme: String,
}

/// One cash currency entry in [`USCashAndBuyPower`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USCashDetail {
    /// Currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Total cash
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub total_amount: String,
    /// Available cash
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub available_cash: String,
    /// Withdrawable cash
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub withdraw_cash: String,
    /// Cash frozen for pending orders
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub frozen_cash: String,
    /// Settled cash
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub settled_cash: String,
    /// Outstanding (unsettled) amount
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub outstanding: String,
    /// Amount held for external use (e.g. IPO or fund subscriptions)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub external_amount: String,
}

/// Margin account status in [`USCashAndBuyPower`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USMarginStatus {
    /// Currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Net liquidation value
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub nlv: String,
    /// Margin equity
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub margin_equity: String,
    /// Margin maintenance excess
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub margin_maintenance_excess: String,
    /// Maintenance margin requirement
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub mmr: String,
    /// Regulation T excess
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub reg_t_excess: String,
    /// Special memorandum account
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub sma: String,
}

/// Response for [`crate::TradeContext::us_cash_and_buy_power`].
/// Field names match `GET /v1/us/assets/cash-and-buy-power`.
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USCashAndBuyPower {
    /// Buying power
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub buy_limit_info: USBuyLimitInfo,
    /// Cash per currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub cash_list: Vec<USCashDetail>,
    /// Margin account status
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub margin_status: USMarginStatus,
}

/// Request for [`crate::TradeContext::us_transaction_history`].
#[derive(Debug, Clone)]
pub struct GetUSTransactionHistoryOptions {
    /// Start time (inclusive)
    pub start_at: OffsetDateTime,
    /// End time (inclusive)
    pub end_at: OffsetDateTime,
    /// Page number, starting at 1. Defaults to 1 if 0.
    pub page: i32,
    /// Page size. Defaults to 20 if 0.
    pub size: i32,
    /// Transaction types to include; empty means all. Values:
    /// `"TT_DEPOSIT_AND_WITHDRAWAL"`, `"TT_STOCKS_AND_ETFS_TRADING"`,
    /// `"TT_OPTIONS_TRADING"`, `"TT_CRYPTO_TRADING"`, `"TT_CORPORATE_ACTION"`,
    /// `"TT_TRANSFER_IN_AND_OUT"`, `"TT_CRYPTO_TRANSFER"`,
    /// `"TT_MARGIN_FINANCING"`, `"TT_OTHER"`.
    pub types: Vec<String>,
    /// Currency filter, e.g. `"USD"`; empty means all.
    pub currency: String,
}

impl GetUSTransactionHistoryOptions {
    /// Create a request for transactions between `start_at` and `end_at`.
    pub fn new(start_at: OffsetDateTime, end_at: OffsetDateTime) -> Self {
        Self {
            start_at,
            end_at,
            page: 1,
            size: 20,
            types: Vec::new(),
            currency: String::new(),
        }
    }
}

/// One record in [`USTransactionHistory`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USTransaction {
    /// Display title
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub title: String,
    /// Business code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub biz_code: String,
    /// Business code name
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub biz_code_name: String,
    /// Amount; negative for outflows
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub amount: String,
    /// Currency
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub currency: String,
    /// Security symbol, if the record relates to one (e.g. `"AAPL.US"`)
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub symbol: String,
    /// Market code
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub market: String,
    /// Holding type
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub equity_type: String,
    /// Position side
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub position_side: String,
    /// Quantity
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub quantity: String,
    /// Quantity description
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub quantity_description: String,
    /// Reference number
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub ref_no: String,
    /// Remark
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub remark: String,
    /// Creation time
    #[serde(
        default,
        deserialize_with = "crate::serde_utils::timestamp_opt_lenient::deserialize",
        serialize_with = "crate::serde_utils::rfc3339_opt::serialize"
    )]
    pub create_at: Option<OffsetDateTime>,
    /// Completion time
    #[serde(
        default,
        deserialize_with = "crate::serde_utils::timestamp_opt_lenient::deserialize",
        serialize_with = "crate::serde_utils::rfc3339_opt::serialize"
    )]
    pub done_at: Option<OffsetDateTime>,
}

/// Response for [`crate::TradeContext::us_transaction_history`].
/// Field names match `POST /v1/us/assets/transaction-history`.
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USTransactionHistory {
    /// Current page number
    #[serde(default, with = "crate::serde_utils::int64_str")]
    pub current_page: i64,
    /// Records on this page. The API returns no total count: a page shorter
    /// than the requested size is the last one.
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    pub items: Vec<USTransaction>,
}

/// One exchange rate in [`USExchangeRates`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct USExchangeRate {
    /// Account channel the rates apply to, e.g. `"us_lb_apex"` (outer
    /// `universal_exchanges` key)
    pub universal_key: String,
    /// Rate type, e.g. `"am"` or `"reference"` (inner `spec_exchanges` key)
    pub spec_key: String,
    /// Base currency
    pub base_currency: String,
    /// Other (quote) currency
    pub other_currency: String,
    /// Bid rate
    pub bid_rate: String,
    /// Offer rate
    pub offer_rate: String,
    /// Average rate
    pub average_rate: String,
}

/// Response for [`crate::TradeContext::us_exchange_rates`].
///
/// The upstream response is a two-level map
/// (`universal_exchanges.<key>.spec_exchanges.<key>.exchanges[]`); it is
/// flattened into a single list, sorted by the two upstream map keys, with
/// the keys kept on each entry as [`USExchangeRate::universal_key`] and
/// [`USExchangeRate::spec_key`].
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
#[serde(from = "RawUSExchangeRates")]
pub struct USExchangeRates {
    /// Exchange rates
    pub exchanges: Vec<USExchangeRate>,
}

#[derive(Deserialize, Default)]
struct RawUSExchangeRate {
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    base_currency: String,
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    other_currency: String,
    #[serde(default, with = "crate::serde_utils::value_as_opt_string")]
    bid_rate: Option<String>,
    #[serde(default, with = "crate::serde_utils::value_as_opt_string")]
    offer_rate: Option<String>,
    #[serde(default, with = "crate::serde_utils::value_as_opt_string")]
    average_rate: Option<String>,
}

#[derive(Deserialize, Default)]
struct RawUSSpecExchanges {
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    exchanges: Vec<RawUSExchangeRate>,
}

#[derive(Deserialize, Default)]
struct RawUSUniversalExchanges {
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    spec_exchanges: BTreeMap<String, RawUSSpecExchanges>,
}

#[derive(Deserialize, Default)]
struct RawUSExchangeRates {
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    universal_exchanges: BTreeMap<String, RawUSUniversalExchanges>,
    /// Already-flattened form, so that the serialized [`USExchangeRates`]
    /// deserializes back.
    #[serde(default, deserialize_with = "crate::serde_utils::null_as_default")]
    exchanges: Vec<USExchangeRate>,
}

impl From<RawUSExchangeRates> for USExchangeRates {
    fn from(raw: RawUSExchangeRates) -> Self {
        let mut exchanges = raw.exchanges;
        for (universal_key, universal) in raw.universal_exchanges {
            for (spec_key, spec) in universal.spec_exchanges {
                exchanges.extend(spec.exchanges.into_iter().map(|rate| USExchangeRate {
                    universal_key: universal_key.clone(),
                    spec_key: spec_key.clone(),
                    base_currency: rate.base_currency,
                    other_currency: rate.other_currency,
                    bid_rate: rate.bid_rate.unwrap_or_default(),
                    offer_rate: rate.offer_rate.unwrap_or_default(),
                    average_rate: rate.average_rate.unwrap_or_default(),
                }));
            }
        }
        Self { exchanges }
    }
}

#[cfg(test)]
mod tests {
    use time::macros::datetime;

    use super::*;

    #[test]
    fn execution_without_side_defaults_to_unknown() {
        // `/v1/trade/execution/history` on a Longbridge US account returns
        // trades with no `side`; they must still deserialize.
        let data = r#"{
            "order_id": "1000000000000000001",
            "trade_id": "1000000000000000001-1",
            "symbol": "ETHUSD.BKKT",
            "trade_done_at": "1790203596",
            "quantity": "0.168",
            "price": "2690.34165646"
        }"#;
        let execution: Execution = serde_json::from_str(data).expect("execution without side");
        assert_eq!(
            execution.side,
            OrderSide::Unknown,
            "missing side defaults to Unknown"
        );
        assert_eq!(execution.symbol, "ETHUSD.BKKT", "symbol is kept");
    }

    #[test]
    fn us_exchange_rates_response() {
        let data = r#"{
            "universal_exchanges": {
                "2": {"spec_exchanges": {"USD": {"exchanges": [
                    {"base_currency": "USD", "other_currency": "HKD", "bid_rate": 7.8, "offer_rate": "7.85", "average_rate": null}
                ]}}},
                "1": {"spec_exchanges": {
                    "b": {"exchanges": [{"base_currency": "USD", "other_currency": "CNH", "bid_rate": "7.1"}]},
                    "a": {"exchanges": null}
                }}
            }
        }"#;
        let resp: USExchangeRates = serde_json::from_str(data).unwrap();
        assert_eq!(resp.exchanges.len(), 2);
        assert_eq!(resp.exchanges[0].universal_key, "1");
        assert_eq!(resp.exchanges[0].spec_key, "b");
        assert_eq!(resp.exchanges[0].other_currency, "CNH");
        assert_eq!(resp.exchanges[0].offer_rate, "");
        assert_eq!(resp.exchanges[1].universal_key, "2");
        assert_eq!(resp.exchanges[1].spec_key, "USD");
        assert_eq!(resp.exchanges[1].bid_rate, "7.8");
        assert_eq!(resp.exchanges[1].offer_rate, "7.85");
        assert_eq!(resp.exchanges[1].average_rate, "");

        let json = serde_json::to_string(&resp).unwrap();
        let back: USExchangeRates = serde_json::from_str(&json).unwrap();
        assert_eq!(back.exchanges.len(), 2);
        assert_eq!(back.exchanges[1].bid_rate, "7.8");
    }

    #[test]
    fn us_cash_and_buy_power_response() {
        let data = r#"{
            "buy_limit_info": {"currency": "USD", "cash_buy_power": "100.5", "overnight_buy_power": "90"},
            "cash_list": [{"currency": "USD", "total_amount": "120", "available_cash": "100.5", "withdraw_cash": "80", "frozen_cash": null}],
            "margin_status": {"currency": "USD", "nlv": "1200"}
        }"#;
        let resp: USCashAndBuyPower = serde_json::from_str(data).unwrap();
        assert_eq!(resp.buy_limit_info.cash_buy_power, "100.5");
        assert_eq!(resp.cash_list[0].withdraw_cash, "80");
        assert_eq!(resp.cash_list[0].frozen_cash, "");
        assert_eq!(resp.margin_status.nlv, "1200");
    }

    #[test]
    fn us_transaction_history_response() {
        let data = r#"{
            "current_page": "2",
            "items": [
                {"title": "Buy", "amount": "-100", "currency": "USD", "symbol": "AAPL.US", "create_at": "1792600000", "done_at": 1792600060},
                {"title": "Buy", "amount": "-10", "currency": "USD", "symbol": "BTCUSD.BKKT", "counter_id": "VA/BKKT/BTCUSD", "done_at": "0"}
            ]
        }"#;
        let resp: USTransactionHistory = serde_json::from_str(data).unwrap();
        assert_eq!(resp.current_page, 2);
        assert_eq!(resp.items[0].symbol, "AAPL.US");
        assert_eq!(
            resp.items[0].create_at.unwrap().unix_timestamp(),
            1792600000
        );
        assert_eq!(resp.items[0].done_at.unwrap().unix_timestamp(), 1792600060);
        assert_eq!(resp.items[1].symbol, "BTCUSD.BKKT");
        assert!(resp.items[1].done_at.is_none());
    }

    /// Shapes (field names, JSON types, map keys) as returned by US prod.
    #[test]
    fn us_asset_responses_as_returned_by_prod() {
        let data = r#"{
            "current_page": 1,
            "items": [{
                "amount": "0.5", "biz_code": "LVAVNSCR", "biz_code_name": "Cryptocurrency Deposit",
                "counter_id": "VA/BKKT/BTCUSD", "create_at": "1791478565", "currency": "",
                "done_at": "1791478565", "equity_type": "CRYPTO", "market": "BKKT",
                "position_side": "LONG", "quantity": "0.5", "quantity_description": "0.5",
                "ref_no": "R1", "remark": "", "symbol": "BTCUSD.BKKT",
                "title": "Cryptocurrency Deposit: BTCUSD"
            }]
        }"#;
        let resp: USTransactionHistory = serde_json::from_str(data).unwrap();
        assert_eq!(resp.current_page, 1);
        assert_eq!(resp.items[0].symbol, "BTCUSD.BKKT");
        assert_eq!(resp.items[0].equity_type, "CRYPTO");
        assert_eq!(resp.items[0].done_at.unwrap().unix_timestamp(), 1791478565);

        let data = r#"{"universal_exchanges": {"us_lb_apex": {"spec_exchanges": {
            "reference": {"exchanges": [{"average_rate": 1, "base_currency": "USD", "bid_rate": 1, "offer_rate": 1, "other_currency": "USD"}]},
            "am": {"exchanges": [{"average_rate": 1, "base_currency": "USD", "bid_rate": 1, "offer_rate": 1, "other_currency": "USD"}]}
        }}}}"#;
        let resp: USExchangeRates = serde_json::from_str(data).unwrap();
        let keys: Vec<_> = resp
            .exchanges
            .iter()
            .map(|e| (e.universal_key.as_str(), e.spec_key.as_str()))
            .collect();
        assert_eq!(keys, [("us_lb_apex", "am"), ("us_lb_apex", "reference")]);
        assert_eq!(resp.exchanges[0].average_rate, "1");

        let data = r#"{
            "account_type": "1", "asset_timestamp": "1792661597", "currency": "USD",
            "stock_list": [{"symbol": "MULL", "full_symbol": "MULL.US", "counter_id": "ETF/US/MULL", "quantity": "10", "market": "US"}],
            "crypto_list": [{
                "asset_type": "CRYPTO", "average_cost": "", "counter_id": "VA/BKKT/ETHUSD",
                "currency": "USD", "last_done": "2500", "market": "BKKT", "market_price": "2500",
                "name": "Ethereum", "open_position_time": "0", "position_side": "LONG",
                "quantity": "0.1", "symbol": "ETHUSD", "today_pl": "", "trade_status": "105"
            }],
            "option_list": [], "multi_leg": {"holdings": []}
        }"#;
        let resp: USAssetOverview = serde_json::from_str(data).unwrap();
        assert_eq!(resp.asset_timestamp.unwrap().unix_timestamp(), 1792661597);
        assert_eq!(resp.stock_list[0].full_symbol, "MULL.US");
        let crypto = &resp.crypto_list[0];
        assert_eq!(crypto.symbol, "ETHUSD");
        assert_eq!(crypto.market, "BKKT");
        assert_eq!(crypto.quantity, "0.1");
        assert_eq!(crypto.name, "Ethereum");
        assert_eq!(crypto.market_price, "2500");
    }

    #[test]
    fn fund_position_response() {
        let data = r#"
        {
            "list": [{
                "account_channel": "lb",
                "fund_info": [{
                    "counter_id": "UT/FD/HK0000447943",
                    "symbol_name": "高腾亚洲收益基金",
                    "currency": "USD",
                    "holding_units": "5.000",
                    "current_net_asset_value": "0",
                    "cost_net_asset_value": "0.00",
                    "net_asset_value_day": "1649865600"
                }]
            }]
        }
        "#;

        let resp: FundPositionsResponse = serde_json::from_str(data).unwrap();
        assert_eq!(resp.channels.len(), 1);

        let channel = &resp.channels[0];
        assert_eq!(channel.account_channel, "lb");
        assert_eq!(channel.positions.len(), 1);

        let position = &channel.positions[0];
        assert_eq!(position.counter_id, "UT/FD/HK0000447943");
        assert_eq!(position.symbol_name, "高腾亚洲收益基金");
        assert_eq!(position.currency, "USD");
        assert_eq!(position.current_net_asset_value, decimal!(0i32));
        assert_eq!(position.cost_net_asset_value, decimal!(0i32));
        assert_eq!(position.holding_units, decimal!(5i32));
        assert_eq!(position.net_asset_value_day, datetime!(2022-4-14 0:00 +8));

        // Transition compatibility: the legacy `symbol` key (which carried a
        // bare ISIN) still deserializes into `counter_id` via the serde alias.
        let legacy = r#"{"list":[{"account_channel":"lb","fund_info":[{"symbol":"HK0000447943","symbol_name":"x","currency":"USD","holding_units":"0","current_net_asset_value":"0","cost_net_asset_value":"0","net_asset_value_day":"1649865600"}]}]}"#;
        let resp: FundPositionsResponse = serde_json::from_str(legacy).unwrap();
        assert_eq!(resp.channels[0].positions[0].counter_id, "HK0000447943");
    }

    #[test]
    fn stock_position_response() {
        let data = r#"
        {
            "list": [
              {
                "account_channel": "lb",
                "stock_info": [
                  {
                    "symbol": "700.HK",
                    "symbol_name": "腾讯控股",
                    "currency": "HK",
                    "quantity": "650",
                    "available_quantity": "-450",
                    "cost_price": "457.53",
                    "market": "HK",
                    "init_quantity": "2000"
                  },
                  {
                    "symbol": "9991.HK",
                    "symbol_name": "宝尊电商-SW",
                    "currency": "HK",
                    "quantity": "200",
                    "available_quantity": "0",
                    "cost_price": "32.25",
                    "market": "HK",
                    "init_quantity": ""
                  }
                ]
              }
            ]
          }
        "#;

        let resp: StockPositionsResponse = serde_json::from_str(data).unwrap();
        assert_eq!(resp.channels.len(), 1);

        let channel = &resp.channels[0];
        assert_eq!(channel.account_channel, "lb");
        assert_eq!(channel.positions.len(), 2);

        let position = &channel.positions[0];
        assert_eq!(position.symbol, "700.HK");
        assert_eq!(position.symbol_name, "腾讯控股");
        assert_eq!(position.currency, "HK");
        assert_eq!(position.quantity, decimal!(650));
        assert_eq!(position.available_quantity, decimal!(-450));
        assert_eq!(position.cost_price, decimal!(457.53f32));
        assert_eq!(position.market, Market::HK);
        assert_eq!(position.init_quantity, Some(decimal!(2000)));

        let position = &channel.positions[0];
        assert_eq!(position.symbol, "700.HK");
        assert_eq!(position.symbol_name, "腾讯控股");
        assert_eq!(position.currency, "HK");
        assert_eq!(position.quantity, decimal!(650));
        assert_eq!(position.available_quantity, decimal!(-450));
        assert_eq!(position.cost_price, decimal!(457.53f32));
        assert_eq!(position.market, Market::HK);

        let position = &channel.positions[1];
        assert_eq!(position.symbol, "9991.HK");
        assert_eq!(position.symbol_name, "宝尊电商-SW");
        assert_eq!(position.currency, "HK");
        assert_eq!(position.quantity, decimal!(200));
        assert_eq!(position.available_quantity, decimal!(0));
        assert_eq!(position.cost_price, decimal!(32.25f32));
        assert_eq!(position.init_quantity, None);
    }

    #[test]
    fn cash_flow() {
        let data = r#"
        {
            "list": [
              {
                "transaction_flow_name": "BuyContract-Stocks",
                "direction": 1,
                "balance": "-248.60",
                "currency": "USD",
                "business_type": 1,
                "business_time": "1621507957",
                "symbol": "AAPL.US",
                "description": "AAPL"
              },
              {
                "transaction_flow_name": "BuyContract-Stocks",
                "direction": 1,
                "balance": "-125.16",
                "currency": "USD",
                "business_type": 2,
                "business_time": "1621504824",
                "symbol": "AAPL.US",
                "description": "AAPL"
              }
            ]
          }
          "#;

        #[derive(Debug, Deserialize)]
        struct Response {
            list: Vec<CashFlow>,
        }

        let resp: Response = serde_json::from_str(data).unwrap();
        assert_eq!(resp.list.len(), 2);

        let cashflow = &resp.list[0];
        assert_eq!(cashflow.transaction_flow_name, "BuyContract-Stocks");
        assert_eq!(cashflow.direction, CashFlowDirection::Out);
        assert_eq!(cashflow.balance, decimal!(-248.60f32));
        assert_eq!(cashflow.currency, "USD");
        assert_eq!(cashflow.business_type, BalanceType::Cash);
        assert_eq!(cashflow.business_time, datetime!(2021-05-20 18:52:37 +8));
        assert_eq!(cashflow.symbol.as_deref(), Some("AAPL.US"));
        assert_eq!(cashflow.description, "AAPL");

        let cashflow = &resp.list[1];
        assert_eq!(cashflow.transaction_flow_name, "BuyContract-Stocks");
        assert_eq!(cashflow.direction, CashFlowDirection::Out);
        assert_eq!(cashflow.balance, decimal!(-125.16f32));
        assert_eq!(cashflow.currency, "USD");
        assert_eq!(cashflow.business_type, BalanceType::Stock);
        assert_eq!(cashflow.business_time, datetime!(2021-05-20 18:00:24 +8));
        assert_eq!(cashflow.symbol.as_deref(), Some("AAPL.US"));
        assert_eq!(cashflow.description, "AAPL");
    }

    #[test]
    fn account_balance() {
        let data = r#"
        {
            "list": [
              {
                "total_cash": "1759070010.72",
                "max_finance_amount": "977582000",
                "remaining_finance_amount": "0",
                "risk_level": "1",
                "margin_call": "2598051051.50",
                "currency": "HKD",
                "cash_infos": [
                  {
                    "withdraw_cash": "97592.30",
                    "available_cash": "195902464.37",
                    "frozen_cash": "11579339.13",
                    "settling_cash": "207288537.81",
                    "currency": "HKD",
                    "redemption_cash": "1500.25"
                  },
                  {
                    "withdraw_cash": "199893416.74",
                    "available_cash": "199893416.74",
                    "frozen_cash": "28723.76",
                    "settling_cash": "-276806.51",
                    "currency": "USD"
                  }
                ],
                "net_assets": "11111.12",
                "init_margin": "2222.23",
                "maintenance_margin": "3333.45",
                "buy_power": "1234.67",
                "frozen_transaction_fees": [
                    {
                        "currency": "HKD",
                        "frozen_transaction_fee": "123"
                    }
                ]
              }
            ]
          }"#;

        #[derive(Debug, Deserialize)]
        struct Response {
            list: Vec<AccountBalance>,
        }

        let resp: Response = serde_json::from_str(data).unwrap();
        assert_eq!(resp.list.len(), 1);

        let balance = &resp.list[0];
        assert_eq!(balance.total_cash, "1759070010.72".parse().unwrap());
        assert_eq!(balance.max_finance_amount, "977582000".parse().unwrap());
        assert_eq!(balance.remaining_finance_amount, decimal!(0i32));
        assert_eq!(balance.risk_level, 1);
        assert_eq!(balance.margin_call, "2598051051.50".parse().unwrap());
        assert_eq!(balance.currency, "HKD");
        assert_eq!(balance.net_assets, "11111.12".parse().unwrap());
        assert_eq!(balance.init_margin, "2222.23".parse().unwrap());
        assert_eq!(balance.maintenance_margin, "3333.45".parse().unwrap());
        assert_eq!(balance.buy_power, "1234.67".parse().unwrap());

        assert_eq!(balance.cash_infos.len(), 2);

        let cash_info = &balance.cash_infos[0];
        assert_eq!(cash_info.withdraw_cash, "97592.30".parse().unwrap());
        assert_eq!(cash_info.available_cash, "195902464.37".parse().unwrap());
        assert_eq!(cash_info.frozen_cash, "11579339.13".parse().unwrap());
        assert_eq!(cash_info.settling_cash, "207288537.81".parse().unwrap());
        assert_eq!(cash_info.currency, "HKD");
        assert_eq!(cash_info.redemption_cash, "1500.25".parse().unwrap());

        let cash_info = &balance.cash_infos[1];
        assert_eq!(cash_info.withdraw_cash, "199893416.74".parse().unwrap());
        assert_eq!(cash_info.available_cash, "199893416.74".parse().unwrap());
        assert_eq!(cash_info.frozen_cash, "28723.76".parse().unwrap());
        assert_eq!(cash_info.settling_cash, "-276806.51".parse().unwrap());
        // An entry without `redemption_cash` (older gateways) still decodes.
        assert_eq!(cash_info.redemption_cash, Decimal::ZERO);
        assert_eq!(cash_info.currency, "USD");

        assert_eq!(balance.frozen_transaction_fees.len(), 1);

        let frozen_transaction_fee = &balance.frozen_transaction_fees[0];
        assert_eq!(frozen_transaction_fee.currency, "HKD");
        assert_eq!(
            frozen_transaction_fee.frozen_transaction_fee,
            "123".parse().unwrap()
        );
    }

    #[test]
    fn history_orders() {
        let data = r#"
        {
            "orders": [
              {
                "currency": "HKD",
                "executed_price": "0.000",
                "executed_quantity": "0",
                "expire_date": "",
                "last_done": "",
                "limit_offset": "",
                "msg": "",
                "order_id": "706388312699592704",
                "order_type": "ELO",
                "outside_rth": "UnknownOutsideRth",
                "price": "11.900",
                "quantity": "200",
                "side": "Buy",
                "status": "RejectedStatus",
                "stock_name": "Bank of East Asia Ltd/The",
                "submitted_at": "1651644897",
                "symbol": "23.HK",
                "tag": "Normal",
                "time_in_force": "Day",
                "trailing_amount": "",
                "trailing_percent": "",
                "trigger_at": "0",
                "trigger_price": "",
                "trigger_status": "NOT_USED",
                "updated_at": "1651644898",
                "limit_depth_level": 0,
                "trigger_count": 0,
                "monitor_price": "",
                "remark": "abc",
                "delayed_until": "1767225600"
              }
            ]
          }
        "#;

        #[derive(Deserialize)]
        struct Response {
            orders: Vec<Order>,
        }

        let resp: Response = serde_json::from_str(data).unwrap();
        assert_eq!(resp.orders.len(), 1);

        let order = &resp.orders[0];
        assert_eq!(order.currency, "HKD");
        assert!(order.executed_price.is_none());
        assert_eq!(order.executed_quantity, decimal!(0));
        assert!(order.expire_date.is_none());
        assert!(order.last_done.is_none());
        assert!(order.limit_offset.is_none());
        assert_eq!(order.msg, "");
        assert_eq!(order.order_id, "706388312699592704");
        assert_eq!(order.order_type, OrderType::ELO);
        assert!(order.outside_rth.is_none());
        assert_eq!(order.price, Some("11.900".parse().unwrap()));
        assert_eq!(order.quantity, decimal!(200));
        assert_eq!(order.side, OrderSide::Buy);
        assert_eq!(order.status, OrderStatus::Rejected);
        assert_eq!(order.stock_name, "Bank of East Asia Ltd/The");
        assert_eq!(order.submitted_at, datetime!(2022-05-04 14:14:57 +8));
        assert_eq!(order.symbol, "23.HK");
        assert_eq!(order.tag, OrderTag::Normal);
        assert_eq!(order.time_in_force, TimeInForceType::Day);
        assert!(order.trailing_amount.is_none());
        assert!(order.trailing_percent.is_none());
        assert!(order.trigger_at.is_none());
        assert!(order.trigger_price.is_none());
        assert!(order.trigger_status.is_none());
        assert_eq!(order.updated_at, Some(datetime!(2022-05-04 14:14:58 +8)));
        assert_eq!(order.remark, "abc");
        assert_eq!(order.delayed_until, Some(datetime!(2026-01-01 00:00 UTC)));
    }

    #[test]
    fn today_orders() {
        let data = r#"
        {
            "orders": [
              {
                "currency": "HKD",
                "executed_price": "0.000",
                "executed_quantity": "0",
                "expire_date": "",
                "last_done": "",
                "limit_offset": "",
                "msg": "",
                "order_id": "706388312699592704",
                "order_type": "ELO",
                "outside_rth": "UnknownOutsideRth",
                "price": "11.900",
                "quantity": "200",
                "side": "Buy",
                "status": "RejectedStatus",
                "stock_name": "Bank of East Asia Ltd/The",
                "submitted_at": "1651644897",
                "symbol": "23.HK",
                "tag": "Normal",
                "time_in_force": "Day",
                "trailing_amount": "",
                "trailing_percent": "",
                "trigger_at": "0",
                "trigger_price": "",
                "trigger_status": "NOT_USED",
                "updated_at": "1651644898",
                "limit_depth_level": 0,
                "trigger_count": 0,
                "monitor_price": "",
                "remark": "abc"
              }
            ]
          }
        "#;

        #[derive(Deserialize)]
        struct Response {
            orders: Vec<Order>,
        }

        let resp: Response = serde_json::from_str(data).unwrap();
        assert_eq!(resp.orders.len(), 1);

        let order = &resp.orders[0];
        assert_eq!(order.currency, "HKD");
        assert!(order.executed_price.is_none());
        assert_eq!(order.executed_quantity, decimal!(0));
        assert!(order.expire_date.is_none());
        assert!(order.last_done.is_none());
        assert!(order.limit_offset.is_none());
        assert_eq!(order.msg, "");
        assert_eq!(order.order_id, "706388312699592704");
        assert_eq!(order.order_type, OrderType::ELO);
        assert!(order.outside_rth.is_none());
        assert_eq!(order.price, Some("11.900".parse().unwrap()));
        assert_eq!(order.quantity, decimal!(200));
        assert_eq!(order.side, OrderSide::Buy);
        assert_eq!(order.status, OrderStatus::Rejected);
        assert_eq!(order.stock_name, "Bank of East Asia Ltd/The");
        assert_eq!(order.submitted_at, datetime!(2022-05-04 14:14:57 +8));
        assert_eq!(order.symbol, "23.HK");
        assert_eq!(order.tag, OrderTag::Normal);
        assert_eq!(order.time_in_force, TimeInForceType::Day);
        assert!(order.trailing_amount.is_none());
        assert!(order.trailing_percent.is_none());
        assert!(order.trigger_at.is_none());
        assert!(order.trigger_price.is_none());
        assert!(order.trigger_status.is_none());
        assert_eq!(order.updated_at, Some(datetime!(2022-05-04 14:14:58 +8)));
        assert_eq!(order.remark, "abc");
        assert!(order.delayed_until.is_none());
    }

    #[test]
    fn history_executions() {
        let data = r#"
        {
            "has_more": false,
            "trades": [
              {
                "order_id": "693664675163312128",
                "price": "388",
                "quantity": "100",
                "symbol": "700.HK",
                "trade_done_at": "1648611351",
                "trade_id": "693664675163312128-1648611351433741210",
                "side": "Buy"
              }
            ]
          }
        "#;

        #[derive(Deserialize)]
        struct Response {
            trades: Vec<Execution>,
        }

        let resp: Response = serde_json::from_str(data).unwrap();
        assert_eq!(resp.trades.len(), 1);

        let execution = &resp.trades[0];
        assert_eq!(execution.order_id, "693664675163312128");
        assert_eq!(execution.price, "388".parse().unwrap());
        assert_eq!(execution.quantity, decimal!(100));
        assert_eq!(execution.symbol, "700.HK");
        assert_eq!(execution.trade_done_at, datetime!(2022-03-30 11:35:51 +8));
        assert_eq!(execution.trade_id, "693664675163312128-1648611351433741210");
        assert_eq!(execution.side, OrderSide::Buy);
    }

    #[test]
    fn order_detail() {
        let data = r#"
        {
            "order_id": "828940451093708800",
            "status": "FilledStatus",
            "stock_name": "Apple",
            "quantity": "10",
            "executed_quantity": "10",
            "price": "200.000",
            "executed_price": "164.660",
            "submitted_at": "1680863604",
            "side": "Buy",
            "symbol": "AAPL.US",
            "order_type": "LO",
            "last_done": "164.660",
            "trigger_price": "0.0000",
            "msg": "",
            "tag": "Normal",
            "time_in_force": "Day",
            "expire_date": "2023-04-10",
            "updated_at": "1681113000",
            "trigger_at": "0",
            "trailing_amount": "",
            "trailing_percent": "",
            "limit_offset": "",
            "trigger_status": "NOT_USED",
            "outside_rth": "ANY_TIME",
            "currency": "USD",
            "limit_depth_level": 0,
            "trigger_count": 0,
            "monitor_price": "",
            "remark": "1680863603.927165",
            "delayed_until": "0",
            "free_status": "None",
            "free_amount": "",
            "free_currency": "",
            "deductions_status": "NONE",
            "deductions_amount": "",
            "deductions_currency": "",
            "platform_deducted_status": "NONE",
            "platform_deducted_amount": "",
            "platform_deducted_currency": "",
            "history": [{
                "price": "164.6600",
                "quantity": "10",
                "status": "FilledStatus",
                "msg": "Execution of 10",
                "time": "1681113000"
            }, {
                "price": "200.0000",
                "quantity": "10",
                "status": "NewStatus",
                "msg": "",
                "time": "1681113000"
            }],
            "charge_detail": {
                "items": [{
                    "code": "BROKER_FEES",
                    "name": "Broker Fees",
                    "fees": []
                }, {
                    "code": "THIRD_FEES",
                    "name": "Third-party Fees",
                    "fees": []
                }],
                "total_amount": "0",
                "currency": "USD"
            }
        }
        "#;

        let detail = serde_json::from_str::<OrderDetail>(data).unwrap();
        assert!(
            detail.delayed_until.is_none(),
            "\"0\" means no time condition"
        );

        let mut value: serde_json::Value = serde_json::from_str(data).unwrap();
        value["status"] = "DelayedNotReported".into();
        value["delayed_until"] = "1767225600".into();
        let detail = serde_json::from_value::<OrderDetail>(value).unwrap();
        assert_eq!(detail.status, OrderStatus::DelayedNotReported);
        assert_eq!(detail.delayed_until, Some(datetime!(2026-01-01 00:00 UTC)));

        // The spec marks delayed_until nullable.
        let mut value: serde_json::Value = serde_json::from_str(data).unwrap();
        value["delayed_until"] = serde_json::Value::Null;
        let detail = serde_json::from_value::<OrderDetail>(value).unwrap();
        assert!(detail.delayed_until.is_none());

        // A malformed value in this new field must not fail the whole response.
        for (raw, expected) in [
            (
                serde_json::json!(1767225600),
                Some(datetime!(2026-01-01 00:00 UTC)),
            ),
            (serde_json::json!("abc"), None),
            (serde_json::json!("99999999999999"), None),
            (serde_json::json!(""), None),
            (serde_json::json!("-5"), None),
        ] {
            let mut value: serde_json::Value = serde_json::from_str(data).unwrap();
            value["delayed_until"] = raw.clone();
            let detail = serde_json::from_value::<OrderDetail>(value).unwrap();
            assert_eq!(detail.delayed_until, expected, "{raw}");
        }
    }

    #[test]
    fn attached_order_limit_depth_level() {
        let data = r#"
        {
            "order_id": "706388312699592705",
            "attached_type_display": "STOP_LOSS",
            "trigger_price": "10.500",
            "quantity": "200",
            "executed_qty": "0",
            "status": "NewStatus",
            "updated_at": "1651644898",
            "withdrawn": false,
            "gtd": "",
            "time_in_force": "Day",
            "counter_id": "",
            "trigger_status": "NOT_USED",
            "executed_amount": "0",
            "tag": "Normal",
            "submitted_at": "1651644897",
            "executed_price": "0.000",
            "force_only_rth": "RTH_ONLY",
            "reviewed": false,
            "activate_order_type": "MIT",
            "activate_rth": "RTH_ONLY",
            "submit_price": "",
            "limit_depth_level": 0
        }
        "#;
        for (raw, expected) in [
            (serde_json::json!(0), None),
            (serde_json::json!(3), Some(3)),
            (serde_json::json!(-2), Some(-2)),
            (serde_json::json!("3"), Some(3)),
            (serde_json::json!("abc"), None),
            (serde_json::Value::Null, None),
        ] {
            let mut value: serde_json::Value = serde_json::from_str(data).unwrap();
            value["limit_depth_level"] = raw.clone();
            let detail = serde_json::from_value::<AttachedOrderDetail>(value).unwrap();
            assert_eq!(detail.limit_depth_level, expected, "{raw}");
        }

        // Responses that predate the field still deserialize.
        let mut value: serde_json::Value = serde_json::from_str(data).unwrap();
        value.as_object_mut().unwrap().remove("limit_depth_level");
        let detail = serde_json::from_value::<AttachedOrderDetail>(value).unwrap();
        assert!(detail.limit_depth_level.is_none());
    }

    #[test]
    fn risk_assessment_decode() {
        // Real test-env response (2026-11-16).
        let ra: RiskAssessment = serde_json::from_str(
            r#"{"approvals":{"car":"pass","cka":"pass","is_corporate_client":"false","risk_audit":"pass"},
                "deadlines":{},"pi":0,"pi_end_at":"0","re_authentication":"","risk":"A5",
                "risk_assessment_at":"2026-10-14","score":0,"strategy_risk_levels":[]}"#,
        )
        .unwrap();
        assert_eq!(ra.risk, "A5");
        assert_eq!(ra.pi, 0);
        assert_eq!(ra.pi_end_at, 0);
        assert_eq!(ra.re_authentication, "");
        assert_eq!(ra.risk_assessment_at, "2026-10-14");
        assert_eq!(ra.score, 0);
        assert!(ra.strategy_risk_levels.is_empty());
        assert!(ra.deadlines.is_empty());
        assert_eq!(ra.approvals.len(), 4);
        assert_eq!(ra.approvals["car"], "pass");
        assert_eq!(ra.approvals["is_corporate_client"], "false");

        // int64 as strings or numbers, int32 as strings, non-string approval
        // values, null list.
        let ra: RiskAssessment = serde_json::from_str(
            r#"{"risk":"R1","pi":"1","pi_end_at":1790000000,"score":"42",
                "deadlines":{"pi":"1790000000","risk":1790000001,"x":null},
                "approvals":{"flag":true,"n":3},"strategy_risk_levels":null}"#,
        )
        .unwrap();
        assert_eq!(ra.pi, 1);
        assert_eq!(ra.pi_end_at, 1790000000);
        assert_eq!(ra.score, 42);
        assert_eq!(ra.deadlines["pi"], 1790000000);
        assert_eq!(ra.deadlines["risk"], 1790000001);
        assert_eq!(ra.deadlines["x"], 0);
        assert_eq!(ra.approvals["flag"], "true");
        assert_eq!(ra.approvals["n"], "3");
        assert!(ra.strategy_risk_levels.is_empty());

        // Floats, out-of-range ints and non-numeric strings become 0;
        // non-string string fields render as JSON text; null list elements
        // become empty strings.
        let ra: RiskAssessment = serde_json::from_str(
            r#"{"risk":5,"re_authentication":true,"risk_assessment_at":null,"pi":1.5,
                "score":3000000000,"pi_end_at":1.79e9,
                "deadlines":{"a":-2,"b":-2.7,"c":"x","d":18446744073709551615},
                "approvals":{"o":{"b":1,"a":2}},"strategy_risk_levels":["S1",null,3]}"#,
        )
        .unwrap();
        assert_eq!(ra.risk, "5");
        assert_eq!(ra.re_authentication, "true");
        assert_eq!(ra.risk_assessment_at, "");
        assert_eq!((ra.pi, ra.score, ra.pi_end_at), (0, 0, 0));
        assert_eq!(
            ra.deadlines.into_iter().collect::<Vec<_>>(),
            vec![
                ("a".to_string(), -2),
                ("b".to_string(), 0),
                ("c".to_string(), 0),
                ("d".to_string(), 0)
            ]
        );
        assert_eq!(ra.approvals["o"], r#"{"a":2,"b":1}"#);
        assert_eq!(ra.strategy_risk_levels, vec!["S1", "", "3"]);

        // Maps serialize in key order.
        let ra: RiskAssessment =
            serde_json::from_str(r#"{"approvals":{"z":"1","a":"2","m":"3"}}"#).unwrap();
        let json = serde_json::to_string(&ra).unwrap();
        assert!(json.contains(r#""approvals":{"a":"2","m":"3","z":"1"}"#));

        // Wrong-shaped maps and lists become empty instead of failing the call.
        let ra: RiskAssessment = serde_json::from_str(
            r#"{"approvals":[],"deadlines":"x","strategy_risk_levels":{"a":1}}"#,
        )
        .unwrap();
        assert!(ra.approvals.is_empty() && ra.deadlines.is_empty());
        assert!(ra.strategy_risk_levels.is_empty());
        let ra: RiskAssessment = serde_json::from_str(r#"{"strategy_risk_levels":"S1"}"#).unwrap();
        assert!(ra.strategy_risk_levels.is_empty());

        // Empty object and null maps still decode.
        let ra: RiskAssessment =
            serde_json::from_str(r#"{"approvals":null,"deadlines":null}"#).unwrap();
        assert!(ra.risk.is_empty());
        assert_eq!(ra.score, 0);
        assert!(ra.approvals.is_empty() && ra.deadlines.is_empty());
    }

    #[test]
    fn outside_rth_round_trips_every_wire_value() {
        #[derive(Debug, Serialize, Deserialize)]
        struct Holder {
            #[serde(with = "crate::serde_utils::outside_rth")]
            outside_rth: Option<OutsideRTH>,
        }

        for (wire, want) in [
            ("RTH_ONLY", OutsideRTH::RTHOnly),
            ("ANY_TIME", OutsideRTH::AnyTime),
            ("OVERNIGHT", OutsideRTH::Overnight),
            ("OPTION_PRE_MARKET", OutsideRTH::OptionPreMarket),
            (
                "PRE_MARKET_AND_OVERNIGHT",
                OutsideRTH::PreMarketAndOvernight,
            ),
        ] {
            let holder: Holder =
                serde_json::from_value(serde_json::json!({ "outside_rth": wire })).unwrap();
            assert_eq!(holder.outside_rth, Some(want), "decode {wire}");
            assert_eq!(
                serde_json::to_value(&holder).unwrap()["outside_rth"],
                wire,
                "encode {wire}"
            );
        }
    }
}
