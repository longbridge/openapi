use std::os::raw::c_char;

use longbridge::{
    Market,
    trade::{
        AccountBalance, AllExecutionsResponse, AttachedOrderDetail, AttachedOrderType, BalanceType,
        CashFlow, CashFlowDirection, CashInfo, ContractDirection,
        EstimateMaxPurchaseQuantityResponse, EstimateMultiLegAvailableQuantityResponse, Execution,
        FrozenTransactionFee, FundPosition, FundPositionChannel, FundPositionsResponse,
        MarginRatio, MultiLegInfo, MultiLegOrderLeg, MultiLegPosition, MultiLegStrategy, Order,
        OrderChargeDetail, OrderChargeFee, OrderChargeItem, OrderDetail, OrderHistoryDetail,
        OrderSide, OrderStatus, OrderTag, OrderType, PushGridOrderChanged, PushOrderChanged,
        RiskAssessment, StockPosition, StockPositionChannel, StockPositionsResponse,
        SubmitOrderResponse, TimeInForceType,
    },
};
use time::OffsetDateTime;

use crate::{
    trade_context::enum_types::{
        CBalanceType, CCashFlowDirection, CChargeCategoryCode, CCommissionFreeStatus,
        CContractDirection, CDeductionStatus, CMultiLegPosition, CMultiLegStrategy, COrderSide,
        COrderStatus, COrderTag, COrderType, COutsideRTH, CTimeInForceType, CTriggerStatus,
    },
    types::{CDate, CDecimal, CMarket, CString, CVec, ToFFI},
};

/// Attached order type
#[derive(Debug, Copy, Clone, Eq, PartialEq)]
#[allow(clippy::enum_variant_names)]
#[repr(C)]
pub enum CAttachedOrderType {
    /// Unknown
    AttachedOrderTypeUnknown = 0,
    /// Take profit
    AttachedOrderTypeProfitTaker = 1,
    /// Stop loss
    AttachedOrderTypeStopLoss = 2,
    /// Bracket order
    AttachedOrderTypeBracket = 3,
}

impl From<AttachedOrderType> for CAttachedOrderType {
    fn from(value: AttachedOrderType) -> Self {
        match value {
            AttachedOrderType::Unknown => CAttachedOrderType::AttachedOrderTypeUnknown,
            AttachedOrderType::ProfitTaker => CAttachedOrderType::AttachedOrderTypeProfitTaker,
            AttachedOrderType::StopLoss => CAttachedOrderType::AttachedOrderTypeStopLoss,
            AttachedOrderType::Bracket => CAttachedOrderType::AttachedOrderTypeBracket,
        }
    }
}

impl From<CAttachedOrderType> for AttachedOrderType {
    fn from(value: CAttachedOrderType) -> Self {
        match value {
            CAttachedOrderType::AttachedOrderTypeUnknown => AttachedOrderType::Unknown,
            CAttachedOrderType::AttachedOrderTypeProfitTaker => AttachedOrderType::ProfitTaker,
            CAttachedOrderType::AttachedOrderTypeStopLoss => AttachedOrderType::StopLoss,
            CAttachedOrderType::AttachedOrderTypeBracket => AttachedOrderType::Bracket,
        }
    }
}

/// Attached order detail
#[repr(C)]
pub struct CAttachedOrderDetail {
    /// Attached order ID
    pub order_id: *const c_char,
    /// Attached order type
    pub attached_type_display: CAttachedOrderType,
    /// Trigger price (maybe null)
    pub trigger_price: *const CDecimal,
    /// Quantity
    pub quantity: *const CDecimal,
    /// Executed quantity
    pub executed_qty: *const CDecimal,
    /// Order status
    pub status: COrderStatus,
    /// Last updated time (unix timestamp)
    pub updated_at: i64,
    /// Whether withdrawn
    pub withdrawn: bool,
    /// GTD date (maybe null)
    pub gtd: *const CDate,
    /// Time in force type
    pub time_in_force: CTimeInForceType,
    /// Counter order ID
    pub counter_id: *const c_char,
    /// Trigger status (maybe null)
    pub trigger_status: *const CTriggerStatus,
    /// Executed amount
    pub executed_amount: *const CDecimal,
    /// Tag
    pub tag: COrderTag,
    /// Submitted time (unix timestamp)
    pub submitted_at: i64,
    /// Executed price
    pub executed_price: *const CDecimal,
    /// Force RTH only (maybe null)
    pub force_only_rth: *const COutsideRTH,
    /// Whether reviewed
    pub reviewed: bool,
    /// Order type to submit after trigger
    pub activate_order_type: COrderType,
    /// RTH setting for activated order (maybe null)
    pub activate_rth: *const COutsideRTH,
    /// Submit price (maybe null)
    pub submit_price: *const CDecimal,
    /// Bid/ask depth level of the limit order submitted price (maybe null)
    pub limit_depth_level: *const i32,
}

#[derive(Debug)]
pub(crate) struct CAttachedOrderDetailOwned {
    order_id: CString,
    attached_type_display: AttachedOrderType,
    trigger_price: Option<CDecimal>,
    quantity: CDecimal,
    executed_qty: CDecimal,
    status: OrderStatus,
    updated_at: i64,
    withdrawn: bool,
    gtd: Option<CDate>,
    time_in_force: TimeInForceType,
    counter_id: CString,
    trigger_status: Option<CTriggerStatus>,
    executed_amount: CDecimal,
    tag: OrderTag,
    submitted_at: i64,
    executed_price: Option<CDecimal>,
    force_only_rth: Option<COutsideRTH>,
    reviewed: bool,
    activate_order_type: OrderType,
    activate_rth: Option<COutsideRTH>,
    submit_price: Option<CDecimal>,
    limit_depth_level: Option<i32>,
}

impl From<AttachedOrderDetail> for CAttachedOrderDetailOwned {
    fn from(detail: AttachedOrderDetail) -> Self {
        let AttachedOrderDetail {
            order_id,
            attached_type_display,
            trigger_price,
            quantity,
            executed_qty,
            status,
            updated_at,
            withdrawn,
            gtd,
            time_in_force,
            counter_id,
            trigger_status,
            executed_amount,
            tag,
            submitted_at,
            executed_price,
            force_only_rth,
            reviewed,
            activate_order_type,
            activate_rth,
            submit_price,
            limit_depth_level,
        } = detail;
        Self {
            order_id: order_id.into(),
            attached_type_display,
            trigger_price: trigger_price.map(Into::into),
            quantity: quantity.into(),
            executed_qty: executed_qty.into(),
            status,
            updated_at: updated_at.unix_timestamp(),
            withdrawn,
            gtd: gtd.map(Into::into),
            time_in_force,
            counter_id: counter_id.into(),
            trigger_status: trigger_status.map(Into::into),
            executed_amount: executed_amount.into(),
            tag,
            submitted_at: submitted_at.unix_timestamp(),
            executed_price: executed_price.map(Into::into),
            force_only_rth: force_only_rth.map(Into::into),
            reviewed,
            activate_order_type,
            activate_rth: activate_rth.map(Into::into),
            submit_price: submit_price.map(Into::into),
            limit_depth_level,
        }
    }
}

impl ToFFI for CAttachedOrderDetailOwned {
    type FFIType = CAttachedOrderDetail;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CAttachedOrderDetailOwned {
            order_id,
            attached_type_display,
            trigger_price,
            quantity,
            executed_qty,
            status,
            updated_at,
            withdrawn,
            gtd,
            time_in_force,
            counter_id,
            trigger_status,
            executed_amount,
            tag,
            submitted_at,
            executed_price,
            force_only_rth,
            reviewed,
            activate_order_type,
            activate_rth,
            submit_price,
            limit_depth_level,
        } = self;
        CAttachedOrderDetail {
            order_id: order_id.to_ffi_type(),
            attached_type_display: (*attached_type_display).into(),
            trigger_price: trigger_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            quantity: quantity.to_ffi_type(),
            executed_qty: executed_qty.to_ffi_type(),
            status: (*status).into(),
            updated_at: *updated_at,
            withdrawn: *withdrawn,
            gtd: gtd
                .as_ref()
                .map(|value| value as *const CDate)
                .unwrap_or(std::ptr::null()),
            time_in_force: (*time_in_force).into(),
            counter_id: counter_id.to_ffi_type(),
            trigger_status: trigger_status
                .as_ref()
                .map(|value| value as *const CTriggerStatus)
                .unwrap_or(std::ptr::null()),
            executed_amount: executed_amount.to_ffi_type(),
            tag: (*tag).into(),
            submitted_at: *submitted_at,
            executed_price: executed_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            force_only_rth: force_only_rth
                .as_ref()
                .map(|value| value as *const COutsideRTH)
                .unwrap_or(std::ptr::null()),
            reviewed: *reviewed,
            activate_order_type: (*activate_order_type).into(),
            activate_rth: activate_rth
                .as_ref()
                .map(|value| value as *const COutsideRTH)
                .unwrap_or(std::ptr::null()),
            submit_price: submit_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            limit_depth_level: limit_depth_level
                .as_ref()
                .map(|value| value as *const i32)
                .unwrap_or(std::ptr::null()),
        }
    }
}

/// A leg of a multi-leg combination order
#[repr(C)]
pub struct CMultiLegOrderLeg {
    /// Option symbol, in `ticker.region` format
    pub symbol: *const c_char,
    /// Order side
    pub side: COrderSide,
    /// Position direction
    pub position: CMultiLegPosition,
    /// Leg ratio quantity
    pub ratio_quantity: *const CDecimal,
    /// Strike price (maybe null)
    pub strike_price: *const CDecimal,
    /// Option expiry date (maybe null)
    pub expire_date: *const CDate,
    /// Contract type
    pub contract_direction: CContractDirection,
}

#[derive(Debug)]
pub(crate) struct CMultiLegOrderLegOwned {
    symbol: CString,
    side: OrderSide,
    position: MultiLegPosition,
    ratio_quantity: CDecimal,
    strike_price: Option<CDecimal>,
    expire_date: Option<CDate>,
    contract_direction: ContractDirection,
}

impl From<MultiLegOrderLeg> for CMultiLegOrderLegOwned {
    fn from(leg: MultiLegOrderLeg) -> Self {
        let MultiLegOrderLeg {
            symbol,
            side,
            position,
            ratio_quantity,
            strike_price,
            expire_date,
            contract_direction,
        } = leg;
        Self {
            symbol: symbol.into(),
            side,
            position,
            ratio_quantity: ratio_quantity.into(),
            strike_price: strike_price.map(Into::into),
            expire_date: expire_date.map(Into::into),
            contract_direction,
        }
    }
}

impl ToFFI for CMultiLegOrderLegOwned {
    type FFIType = CMultiLegOrderLeg;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CMultiLegOrderLegOwned {
            symbol,
            side,
            position,
            ratio_quantity,
            strike_price,
            expire_date,
            contract_direction,
        } = self;
        CMultiLegOrderLeg {
            symbol: symbol.to_ffi_type(),
            side: (*side).into(),
            position: (*position).into(),
            ratio_quantity: ratio_quantity.to_ffi_type(),
            strike_price: strike_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            expire_date: expire_date
                .as_ref()
                .map(|value| value as *const CDate)
                .unwrap_or(std::ptr::null()),
            contract_direction: (*contract_direction).into(),
        }
    }
}

/// Multi-leg strategy information
#[repr(C)]
pub struct CMultiLegInfo {
    /// Multi-leg strategy
    pub strategy: CMultiLegStrategy,
    /// Strategy name
    pub strategy_name: *const c_char,
    /// Multi-leg combination ID
    pub multileg_id: *const c_char,
    /// Multi-leg combination code
    pub code: *const c_char,
    /// Legs of the combination order
    pub legs: *const CMultiLegOrderLeg,
    /// Number of legs
    pub num_legs: usize,
}

impl Default for CMultiLegInfo {
    fn default() -> Self {
        Self {
            strategy: CMultiLegStrategy::MultiLegStrategyUnknown,
            strategy_name: std::ptr::null(),
            multileg_id: std::ptr::null(),
            code: std::ptr::null(),
            legs: std::ptr::null(),
            num_legs: 0,
        }
    }
}

#[derive(Debug)]
pub(crate) struct CMultiLegInfoOwned {
    strategy: MultiLegStrategy,
    strategy_name: CString,
    multileg_id: CString,
    code: CString,
    legs: CVec<CMultiLegOrderLegOwned>,
}

impl From<MultiLegInfo> for CMultiLegInfoOwned {
    fn from(info: MultiLegInfo) -> Self {
        let MultiLegInfo {
            strategy,
            strategy_name,
            multileg_id,
            code,
            legs,
        } = info;
        Self {
            strategy,
            strategy_name: strategy_name.into(),
            multileg_id: multileg_id.into(),
            code: code.into(),
            legs: legs.into(),
        }
    }
}

impl ToFFI for CMultiLegInfoOwned {
    type FFIType = CMultiLegInfo;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CMultiLegInfoOwned {
            strategy,
            strategy_name,
            multileg_id,
            code,
            legs,
        } = self;
        CMultiLegInfo {
            strategy: (*strategy).into(),
            strategy_name: strategy_name.to_ffi_type(),
            multileg_id: multileg_id.to_ffi_type(),
            code: code.to_ffi_type(),
            legs: legs.to_ffi_type(),
            num_legs: legs.len(),
        }
    }
}

/// Options for submit attached order params
#[derive(Debug)]
#[repr(C)]
pub struct CSubmitAttachedParams {
    /// Attached order type
    pub attached_order_type: CAttachedOrderType,
    /// Take-profit trigger price (can be null)
    pub profit_taker_price: *const CDecimal,
    /// Stop-loss trigger price (can be null)
    pub stop_loss_price: *const CDecimal,
    /// Time in force type (can be null)
    pub time_in_force: *const CTimeInForceType,
    /// Expiry time unix timestamp (can be null)
    pub expire_time: *const i64,
    /// Order type to submit after trigger (can be null)
    pub activate_order_type: *const COrderType,
    /// Take-profit limit price (can be null)
    pub profit_taker_submit_price: *const CDecimal,
    /// Stop-loss limit price (can be null)
    pub stop_loss_submit_price: *const CDecimal,
    /// RTH setting for activated order (can be null)
    pub activate_rth: *const COutsideRTH,
    /// Bid/ask depth level for the take-profit limit order submitted price,
    /// valid when `activate_order_type` is `LIT` (can be null)
    pub profit_taker_depth_level: *const i32,
    /// Bid/ask depth level for the stop-loss limit order submitted price,
    /// valid when `activate_order_type` is `LIT` (can be null)
    pub stop_loss_depth_level: *const i32,
}

/// Options for replace attached order params
#[derive(Debug)]
#[repr(C)]
pub struct CReplaceAttachedParams {
    /// Attached order type
    pub attached_order_type: CAttachedOrderType,
    /// Take-profit trigger price (can be null)
    pub profit_taker_price: *const CDecimal,
    /// Stop-loss trigger price (can be null)
    pub stop_loss_price: *const CDecimal,
    /// Time in force type (can be null)
    pub time_in_force: *const CTimeInForceType,
    /// Expiry time unix timestamp (can be null)
    pub expire_time: *const i64,
    /// Order type to submit after trigger (can be null)
    pub activate_order_type: *const COrderType,
    /// Take-profit limit price (can be null)
    pub profit_taker_submit_price: *const CDecimal,
    /// Stop-loss limit price (can be null)
    pub stop_loss_submit_price: *const CDecimal,
    /// RTH setting for activated order (can be null)
    pub activate_rth: *const COutsideRTH,
    /// Take-profit order ID (can be null)
    pub profit_taker_id: *const i64,
    /// Stop-loss order ID (can be null)
    pub stop_loss_id: *const i64,
    /// Cancel all attached orders flag (can be null)
    pub cancel_all_attached: *const bool,
    /// Main order ID (can be null)
    pub main_id: *const i64,
    /// Quantity (can be null)
    pub quantity: *const CDecimal,
    /// Market price (can be null)
    pub market_price: *const CDecimal,
    /// Bid/ask depth level for the take-profit limit order submitted price,
    /// valid when `activate_order_type` is `LIT` (can be null)
    pub profit_taker_depth_level: *const i32,
    /// Bid/ask depth level for the stop-loss limit order submitted price,
    /// valid when `activate_order_type` is `LIT` (can be null)
    pub stop_loss_depth_level: *const i32,
}

/// Order changed message
#[repr(C)]
pub struct CPushOrderChanged {
    /// Order side
    pub side: COrderSide,
    /// Stock name
    pub stock_name: *const c_char,
    /// Submitted quantity
    pub submitted_quantity: *const CDecimal,
    /// Order symbol
    pub symbol: *const c_char,
    /// Order type: `LO` or `MO` only; other order types are rejected
    pub order_type: COrderType,
    /// Submitted price
    pub submitted_price: *const CDecimal,
    /// Executed quantity
    pub executed_quantity: *const CDecimal,
    /// Executed price (maybe null)
    pub executed_price: *const CDecimal,
    /// Order ID
    pub order_id: *const c_char,
    /// Currency
    pub currency: *const c_char,
    /// Order status
    pub status: COrderStatus,
    /// Submitted time
    pub submitted_at: i64,
    /// Last updated time
    pub updated_at: i64,
    /// Order trigger price (maybe null)
    pub trigger_price: *const CDecimal,
    /// Rejected message or remark
    pub msg: *const c_char,
    /// Order tag
    pub tag: COrderTag,
    /// Conditional order trigger status (maybe null)
    pub trigger_status: *const CTriggerStatus,
    /// Conditional order trigger time (maybe null)
    pub trigger_at: *const i64,
    /// Trailing amount (maybe null)
    pub trailing_amount: *const CDecimal,
    /// Trailing percent (maybe null)
    pub trailing_percent: *const CDecimal,
    /// Limit offset amount (maybe null)
    pub limit_offset: *const CDecimal,
    /// Account no
    pub account_no: *const c_char,
    /// Last share (maybe null)
    pub last_share: *const CDecimal,
    /// Last price (maybe null)
    pub last_price: *const CDecimal,
    /// Remark message
    pub remark: *const c_char,
    /// Whether multi_leg is valid (true only for multi-leg option combination
    /// orders)
    pub has_multi_leg: bool,
    /// Multi-leg strategy information (only valid when has_multi_leg is true)
    pub multi_leg: CMultiLegInfo,
}

pub struct CPushOrderChangedOwned {
    side: OrderSide,
    stock_name: CString,
    submitted_quantity: CDecimal,
    symbol: CString,
    order_type: OrderType,
    submitted_price: CDecimal,
    executed_quantity: CDecimal,
    executed_price: Option<CDecimal>,
    order_id: CString,
    currency: CString,
    status: OrderStatus,
    submitted_at: i64,
    updated_at: i64,
    trigger_price: Option<CDecimal>,
    msg: CString,
    tag: OrderTag,
    trigger_status: Option<CTriggerStatus>,
    trigger_at: Option<i64>,
    trailing_amount: Option<CDecimal>,
    trailing_percent: Option<CDecimal>,
    limit_offset: Option<CDecimal>,
    account_no: CString,
    last_share: Option<CDecimal>,
    last_price: Option<CDecimal>,
    /// Remark message
    pub remark: CString,
    multi_leg: Option<CMultiLegInfoOwned>,
}

impl From<PushOrderChanged> for CPushOrderChangedOwned {
    fn from(order_changed: PushOrderChanged) -> Self {
        let PushOrderChanged {
            side,
            stock_name,
            submitted_quantity,
            symbol,
            order_type,
            submitted_price,
            executed_quantity,
            executed_price,
            order_id,
            currency,
            status,
            submitted_at,
            updated_at,
            trigger_price,
            msg,
            tag,
            trigger_status,
            trigger_at,
            trailing_amount,
            trailing_percent,
            limit_offset,
            account_no,
            last_share,
            last_price,
            remark,
            multi_leg,
        } = order_changed;
        CPushOrderChangedOwned {
            side,
            stock_name: stock_name.into(),
            submitted_quantity: submitted_quantity.into(),
            symbol: symbol.into(),
            order_type,
            submitted_price: submitted_price.into(),
            executed_quantity: executed_quantity.into(),
            executed_price: executed_price.map(Into::into),
            order_id: order_id.into(),
            currency: currency.into(),
            status,
            submitted_at: submitted_at.unix_timestamp(),
            updated_at: updated_at.unix_timestamp(),
            trigger_price: trigger_price.map(Into::into),
            msg: msg.into(),
            tag,
            trigger_status: trigger_status.map(Into::into),
            trigger_at: trigger_at.map(OffsetDateTime::unix_timestamp),
            trailing_amount: trailing_amount.map(Into::into),
            trailing_percent: trailing_percent.map(Into::into),
            limit_offset: limit_offset.map(Into::into),
            account_no: account_no.into(),
            last_share: last_share.map(Into::into),
            last_price: last_price.map(Into::into),
            remark: remark.into(),
            multi_leg: multi_leg.map(Into::into),
        }
    }
}

impl ToFFI for CPushOrderChangedOwned {
    type FFIType = CPushOrderChanged;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CPushOrderChangedOwned {
            side,
            stock_name,
            submitted_quantity,
            symbol,
            order_type,
            submitted_price,
            executed_quantity,
            executed_price,
            order_id,
            currency,
            status,
            submitted_at,
            updated_at,
            trigger_price,
            msg,
            tag,
            trigger_status,
            trigger_at,
            trailing_amount,
            trailing_percent,
            limit_offset,
            account_no,
            last_share,
            last_price,
            remark,
            multi_leg,
        } = self;
        CPushOrderChanged {
            side: (*side).into(),
            stock_name: stock_name.to_ffi_type(),
            submitted_quantity: submitted_quantity.to_ffi_type(),
            symbol: symbol.to_ffi_type(),
            order_type: (*order_type).into(),
            submitted_price: submitted_price.to_ffi_type(),
            executed_quantity: executed_quantity.to_ffi_type(),
            executed_price: executed_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            order_id: order_id.to_ffi_type(),
            currency: currency.to_ffi_type(),
            status: (*status).into(),
            submitted_at: *submitted_at,
            updated_at: *updated_at,
            trigger_price: trigger_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            msg: msg.to_ffi_type(),
            tag: (*tag).into(),
            trigger_status: trigger_status
                .as_ref()
                .map(|value| value as *const CTriggerStatus)
                .unwrap_or(std::ptr::null()),
            trigger_at: trigger_at
                .as_ref()
                .map(|value| value as *const i64)
                .unwrap_or(std::ptr::null()),
            trailing_amount: trailing_amount
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            trailing_percent: trailing_percent
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            limit_offset: limit_offset
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            account_no: account_no.to_ffi_type(),
            last_share: last_share
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            last_price: last_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            remark: remark.to_ffi_type(),
            has_multi_leg: multi_leg.is_some(),
            multi_leg: multi_leg
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or_default(),
        }
    }
}

/// Execution
#[repr(C)]
pub struct CExecution {
    /// Order ID
    pub order_id: *const c_char,
    /// Execution ID
    pub trade_id: *const c_char,
    /// Security code
    pub symbol: *const c_char,
    /// Trade done time
    pub trade_done_at: i64,
    /// Executed quantity
    pub quantity: *const CDecimal,
    /// Executed price
    pub price: *const CDecimal,
    /// Order side. `Unknown` when the response omits it (Longbridge US
    /// `/v1/trade/execution/history`)
    pub side: COrderSide,
}

#[derive(Debug)]
pub(crate) struct CExecutionOwned {
    order_id: CString,
    trade_id: CString,
    symbol: CString,
    trade_done_at: i64,
    quantity: CDecimal,
    price: CDecimal,
    side: OrderSide,
}

impl From<Execution> for CExecutionOwned {
    fn from(execution: Execution) -> Self {
        let Execution {
            order_id,
            trade_id,
            symbol,
            trade_done_at,
            quantity,
            price,
            side,
        } = execution;
        CExecutionOwned {
            order_id: order_id.into(),
            trade_id: trade_id.into(),
            symbol: symbol.into(),
            trade_done_at: trade_done_at.unix_timestamp(),
            quantity: quantity.into(),
            price: price.into(),
            side,
        }
    }
}

impl ToFFI for CExecutionOwned {
    type FFIType = CExecution;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CExecutionOwned {
            order_id,
            trade_id,
            symbol,
            trade_done_at,
            quantity,
            price,
            side,
        } = self;
        CExecution {
            order_id: order_id.to_ffi_type(),
            trade_id: trade_id.to_ffi_type(),
            symbol: symbol.to_ffi_type(),
            trade_done_at: *trade_done_at,
            quantity: quantity.to_ffi_type(),
            price: price.to_ffi_type(),
            side: (*side).into(),
        }
    }
}

/// Options for get history executions request
#[repr(C)]
pub struct CGetHistoryExecutionsOptions {
    /// Start time (can be null)
    pub start_at: *const i64,
    /// End time (can be null)
    pub end_at: *const i64,
    /// Security code (can be null)
    pub symbol: *const c_char,
}

/// Options for get today executions request
#[repr(C)]
pub struct CGetTodayExecutionsOptions {
    /// Security code (can be null)
    pub symbol: *const c_char,
    /// Order id (can be null)
    pub order_id: *const c_char,
}

/// Options for get all executions request
#[repr(C)]
pub struct CGetAllExecutionsOptions {
    /// Security code (can be null)
    pub symbol: *const c_char,
    /// Order id (can be null)
    pub order_id: *const c_char,
    /// Start time (can be null)
    pub start_at: *const i64,
    /// End time (can be null)
    pub end_at: *const i64,
    /// Page number (can be null)
    pub page: *const u64,
}

/// All executions response
#[repr(C)]
pub struct CAllExecutionsResponse {
    /// Has more records
    pub has_more: bool,
    /// Executions
    pub trades: *const CExecution,
    /// Number of executions
    pub num_trades: usize,
}

pub(crate) struct CAllExecutionsResponseOwned {
    pub has_more: bool,
    pub trades: CVec<CExecutionOwned>,
}

impl From<AllExecutionsResponse> for CAllExecutionsResponseOwned {
    fn from(resp: AllExecutionsResponse) -> Self {
        let AllExecutionsResponse { has_more, trades } = resp;
        Self {
            has_more,
            trades: trades.into(),
        }
    }
}

impl ToFFI for CAllExecutionsResponseOwned {
    type FFIType = CAllExecutionsResponse;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CAllExecutionsResponseOwned { has_more, trades } = self;
        CAllExecutionsResponse {
            has_more: *has_more,
            trades: trades.to_ffi_type(),
            num_trades: trades.len(),
        }
    }
}

/// Order
#[repr(C)]
pub struct COrder {
    /// Order ID
    pub order_id: *const c_char,
    /// Order status
    pub status: COrderStatus,
    /// Stock name
    pub stock_name: *const c_char,
    /// Submitted quantity
    pub quantity: *const CDecimal,
    /// Executed quantity
    pub executed_quantity: *const CDecimal,
    /// Submitted price (maybe null)
    pub price: *const CDecimal,
    /// Executed price (maybe null)
    pub executed_price: *const CDecimal,
    /// Submitted time
    pub submitted_at: i64,
    /// Order side
    pub side: COrderSide,
    /// Security code
    pub symbol: *const c_char,
    /// Order type
    pub order_type: COrderType,
    /// Last done (maybe null)
    pub last_done: *const CDecimal,
    /// `LIT` / `MIT` Order Trigger Price (maybe null)
    pub trigger_price: *const CDecimal,
    /// Rejected Message or remark
    pub msg: *const c_char,
    /// Order tag
    pub tag: COrderTag,
    /// Time in force type
    pub time_in_force: CTimeInForceType,
    /// Long term order expire date (maybe null)
    pub expire_date: *const CDate,
    /// Last updated time (maybe null)
    pub updated_at: *const i64,
    /// Conditional order trigger time (maybe null)
    pub trigger_at: *const i64,
    /// `TSMAMT` / `TSLPAMT` order trailing amount (maybe null)
    pub trailing_amount: *const CDecimal,
    /// `TSMPCT` / `TSLPPCT` order trailing percent (maybe null)
    pub trailing_percent: *const CDecimal,
    /// `TSLPAMT` / `TSLPPCT` order limit offset amount (maybe null)
    pub limit_offset: *const CDecimal,
    /// Conditional order trigger status (maybe null)
    pub trigger_status: *const CTriggerStatus,
    /// Currency
    pub currency: *const c_char,
    /// Enable or disable outside regular trading hours (maybe null)
    pub outside_rth: *const COutsideRTH,
    /// Limit depth level (maybe null)
    pub limit_depth_level: *const i32,
    /// Trigger count (maybe null)
    pub trigger_count: *const i32,
    /// Monitor price (maybe null)
    pub monitor_price: *const CDecimal,
    /// Remark
    pub remark: *const c_char,
    /// Attached orders
    pub attached_orders: *const CAttachedOrderDetail,
    /// Number of attached orders
    pub num_attached_orders: usize,
    /// Whether multi_leg is valid (true only for multi-leg option combination
    /// orders)
    pub has_multi_leg: bool,
    /// Multi-leg strategy information (only valid when has_multi_leg is true)
    pub multi_leg: CMultiLegInfo,
    /// Time-condition submit time (maybe null)
    pub delayed_until: *const i64,
}

#[derive(Debug)]
pub(crate) struct COrderOwned {
    order_id: CString,
    status: OrderStatus,
    stock_name: CString,
    quantity: CDecimal,
    executed_quantity: CDecimal,
    price: Option<CDecimal>,
    executed_price: Option<CDecimal>,
    submitted_at: OffsetDateTime,
    side: OrderSide,
    symbol: CString,
    order_type: OrderType,
    last_done: Option<CDecimal>,
    trigger_price: Option<CDecimal>,
    msg: CString,
    tag: OrderTag,
    time_in_force: TimeInForceType,
    expire_date: Option<CDate>,
    updated_at: Option<i64>,
    trigger_at: Option<i64>,
    trailing_amount: Option<CDecimal>,
    trailing_percent: Option<CDecimal>,
    limit_offset: Option<CDecimal>,
    trigger_status: Option<CTriggerStatus>,
    currency: CString,
    outside_rth: Option<COutsideRTH>,
    limit_depth_level: Option<i32>,
    trigger_count: Option<i32>,
    monitor_price: Option<CDecimal>,
    remark: CString,
    delayed_until: Option<i64>,
    attached_orders: CVec<CAttachedOrderDetailOwned>,
    multi_leg: Option<CMultiLegInfoOwned>,
}

impl From<Order> for COrderOwned {
    fn from(order: Order) -> Self {
        let Order {
            order_id,
            status,
            stock_name,
            quantity,
            executed_quantity,
            price,
            executed_price,
            submitted_at,
            side,
            symbol,
            order_type,
            last_done,
            trigger_price,
            msg,
            tag,
            time_in_force,
            expire_date,
            updated_at,
            trigger_at,
            trailing_amount,
            trailing_percent,
            limit_offset,
            trigger_status,
            currency,
            outside_rth,
            limit_depth_level,
            trigger_count,
            monitor_price,
            remark,
            delayed_until,
            attached_orders,
            multi_leg,
        } = order;
        COrderOwned {
            order_id: order_id.into(),
            status,
            stock_name: stock_name.into(),
            quantity: quantity.into(),
            executed_quantity: executed_quantity.into(),
            price: price.map(Into::into),
            executed_price: executed_price.map(Into::into),
            submitted_at,
            side,
            symbol: symbol.into(),
            order_type,
            last_done: last_done.map(Into::into),
            trigger_price: trigger_price.map(Into::into),
            msg: msg.into(),
            tag,
            time_in_force,
            expire_date: expire_date.map(Into::into),
            updated_at: updated_at.map(OffsetDateTime::unix_timestamp),
            trigger_at: trigger_at.map(OffsetDateTime::unix_timestamp),
            trailing_amount: trailing_amount.map(Into::into),
            trailing_percent: trailing_percent.map(Into::into),
            limit_offset: limit_offset.map(Into::into),
            trigger_status: trigger_status.map(Into::into),
            currency: currency.into(),
            outside_rth: outside_rth.map(Into::into),
            limit_depth_level,
            trigger_count,
            monitor_price: monitor_price.map(Into::into),
            remark: remark.into(),
            delayed_until: delayed_until.map(OffsetDateTime::unix_timestamp),
            attached_orders: attached_orders.into(),
            multi_leg: multi_leg.map(Into::into),
        }
    }
}

impl ToFFI for COrderOwned {
    type FFIType = COrder;

    fn to_ffi_type(&self) -> Self::FFIType {
        let COrderOwned {
            order_id,
            status,
            stock_name,
            quantity,
            executed_quantity,
            price,
            executed_price,
            submitted_at,
            side,
            symbol,
            order_type,
            last_done,
            trigger_price,
            msg,
            tag,
            time_in_force,
            expire_date,
            updated_at,
            trigger_at,
            trailing_amount,
            trailing_percent,
            limit_offset,
            trigger_status,
            currency,
            outside_rth,
            limit_depth_level,
            trigger_count,
            monitor_price,
            remark,
            delayed_until,
            attached_orders,
            multi_leg,
        } = self;
        COrder {
            order_id: order_id.to_ffi_type(),
            status: (*status).into(),
            stock_name: stock_name.to_ffi_type(),
            quantity: quantity.to_ffi_type(),
            executed_quantity: executed_quantity.to_ffi_type(),
            price: price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            executed_price: executed_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            submitted_at: submitted_at.unix_timestamp(),
            side: (*side).into(),
            symbol: symbol.to_ffi_type(),
            order_type: (*order_type).into(),
            last_done: last_done
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            trigger_price: trigger_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            msg: msg.to_ffi_type(),
            tag: (*tag).into(),
            time_in_force: (*time_in_force).into(),
            expire_date: expire_date
                .as_ref()
                .map(|value| value as *const CDate)
                .unwrap_or(std::ptr::null()),
            updated_at: updated_at
                .as_ref()
                .map(|value| value as *const i64)
                .unwrap_or(std::ptr::null()),
            trigger_at: trigger_at
                .as_ref()
                .map(|value| value as *const i64)
                .unwrap_or(std::ptr::null()),
            trailing_amount: trailing_amount
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            trailing_percent: trailing_percent
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            limit_offset: limit_offset
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            trigger_status: trigger_status
                .as_ref()
                .map(|value| value as *const CTriggerStatus)
                .unwrap_or(std::ptr::null()),
            currency: currency.to_ffi_type(),
            outside_rth: outside_rth
                .as_ref()
                .map(|value| value as *const COutsideRTH)
                .unwrap_or(std::ptr::null()),
            limit_depth_level: limit_depth_level
                .as_ref()
                .map(|value| value as *const i32)
                .unwrap_or(std::ptr::null()),
            trigger_count: trigger_count
                .as_ref()
                .map(|value| value as *const i32)
                .unwrap_or(std::ptr::null()),
            monitor_price: monitor_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            remark: remark.to_ffi_type(),
            delayed_until: delayed_until
                .as_ref()
                .map(|value| value as *const i64)
                .unwrap_or(std::ptr::null()),
            attached_orders: attached_orders.to_ffi_type(),
            num_attached_orders: attached_orders.len(),
            has_multi_leg: multi_leg.is_some(),
            multi_leg: multi_leg
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or_default(),
        }
    }
}

/// Options for get history orders request
#[derive(Debug)]
#[repr(C)]
pub struct CGetHistoryOrdersOptions {
    /// Security symbol (can be null)
    pub symbol: *const c_char,
    /// Order status (can be null)
    pub status: *const COrderStatus,
    /// Number of order status
    pub num_status: usize,
    /// Order side (can be null)
    pub side: *const COrderSide,
    /// Market (can be null)
    pub market: *const CMarket,
    /// Start time (can be null)
    pub start_at: *const i64,
    /// End time (can be null)
    pub end_at: *const i64,
}

/// Options for get today orders request
#[derive(Debug)]
#[repr(C)]
pub struct CGetTodayOrdersOptions {
    /// Security symbol (can be null)
    pub symbol: *const c_char,
    /// Order status (can be null)
    pub status: *const COrderStatus,
    /// Number of order status
    pub num_status: usize,
    /// Order side (can be null)
    pub side: *const COrderSide,
    /// Market (can be null)
    pub market: *const CMarket,
    /// Order id (can be null)
    pub order_id: *const c_char,
    /// Filter by attached order (can be null)
    pub is_attached: *const bool,
}

/// Options for replace order request
#[derive(Debug)]
#[repr(C)]
pub struct CReplaceOrderOptions {
    /// Order ID
    pub order_id: *const c_char,
    /// Quantity
    pub quantity: *const CDecimal,
    /// Price (can be null)
    pub price: *const CDecimal,
    /// Trigger price (can be null)
    pub trigger_price: *const CDecimal,
    /// Limit offset (can be null)
    pub limit_offset: *const CDecimal,
    /// Trailing amount (can be null)
    pub trailing_amount: *const CDecimal,
    /// Trailing percent (can be null)
    pub trailing_percent: *const CDecimal,
    /// Limit depth level (can be null)
    pub limit_depth_level: *const i32,
    /// Trigger count (can be null)
    pub trigger_count: *const i32,
    /// Monitor price (can be null)
    pub monitor_price: *const CDecimal,
    /// Remark (can be null)
    pub remark: *const c_char,
    /// Attached order parameters (can be null)
    pub attached_params: *const CReplaceAttachedParams,
    /// New time-condition submit time, Unix timestamp in seconds; must be
    /// later than now and no more than 90 days ahead (can be null to keep the
    /// current time condition)
    pub delayed_until: *const i64,
    /// Clear the time condition, turning the order into a regular order
    /// (takes precedence over `delayed_until`)
    pub clear_delayed_until: bool,
}

/// Options for submit order request
#[derive(Debug)]
#[repr(C)]
pub struct CSubmitOrderOptions {
    /// Security symbol
    pub symbol: *const c_char,
    /// Order type
    pub order_type: COrderType,
    /// Order side
    pub side: COrderSide,
    /// Submitted price
    pub submitted_quantity: *const CDecimal,
    /// Time in force type
    pub time_in_force: CTimeInForceType,
    /// Submitted price (can be null)
    pub submitted_price: *const CDecimal,
    /// Trigger price (`LIT` / `MIT` Required) (can be null)
    pub trigger_price: *const CDecimal,
    /// Limit offset amount (`TSLPAMT` / `TSLPPCT` Required) (can be null)
    pub limit_offset: *const CDecimal,
    /// Trailing amount (`TSLPAMT` / `TSMAMT` Required) (can be null)
    pub trailing_amount: *const CDecimal,
    /// Trailing percent (`TSLPPCT` / `TSMAPCT` Required) (can be null)
    pub trailing_percent: *const CDecimal,
    /// Long term order expire date (Required when `time_in_force` is
    /// `GoodTilDate`) (can be null)
    pub expire_date: *const CDate,
    /// Enable or disable outside regular trading hours (can be null)
    pub outside_rth: *const COutsideRTH,
    /// Limit depth level (can be null)
    pub limit_depth_level: *const i32,
    /// Trigger count (can be null)
    pub trigger_count: *const i32,
    /// Monitor price (can be null)
    pub monitor_price: *const CDecimal,
    /// Remark (Maximum 64 characters) (can be null)
    pub remark: *const c_char,
    /// Idempotent request ID for preventing duplicate orders (can be null).
    /// If not specified, idempotency control is skipped.
    /// The server caches this ID for 10 minutes.
    pub client_request_id: *const c_char,
    /// Attached order parameters (can be null)
    pub attached_params: *const CSubmitAttachedParams,
    /// Time-condition submit time, Unix timestamp in seconds (can be null).
    /// The order is held in `DelayedNotReported` status and only submitted at
    /// this time, which must be later than now and no more than 90 days ahead.
    pub delayed_until: *const i64,
}

/// Response for submit order request
#[repr(C)]
pub struct CSubmitOrderResponse {
    /// Order id
    pub order_id: *const c_char,
}

#[derive(Debug)]
pub(crate) struct CSubmitOrderResponseOwned {
    order_id: CString,
}

impl From<SubmitOrderResponse> for CSubmitOrderResponseOwned {
    fn from(resp: SubmitOrderResponse) -> Self {
        CSubmitOrderResponseOwned {
            order_id: resp.order_id.into(),
        }
    }
}

impl ToFFI for CSubmitOrderResponseOwned {
    type FFIType = CSubmitOrderResponse;

    fn to_ffi_type(&self) -> Self::FFIType {
        CSubmitOrderResponse {
            order_id: self.order_id.to_ffi_type(),
        }
    }
}

/// A leg of a multi-leg combination order to submit
#[repr(C)]
pub struct CSubmitMultiLegOrderLeg {
    /// Option symbol, in `ticker.region` format (e.g. `QQQ260731C764000.US`)
    pub symbol: *const c_char,
    /// Leg ratio quantity — must be a positive number.  The direction of each
    /// leg is implied by the strategy together with the order side, not by the
    /// sign of this value; a negative or zero ratio is rejected by the server
    /// with `602001`.
    pub ratio_quantity: *const CDecimal,
}

/// Options for submit multi-leg order request
#[repr(C)]
pub struct CSubmitMultiLegOrderOptions {
    /// Order side
    pub side: COrderSide,
    /// Order type
    pub order_type: COrderType,
    /// Submitted quantity (number of combinations)
    pub submitted_quantity: *const CDecimal,
    /// Multi-leg strategy
    pub strategy: CMultiLegStrategy,
    /// Legs of the combination order
    pub legs: *const CSubmitMultiLegOrderLeg,
    /// Number of legs
    pub num_legs: usize,
    /// Submitted price (required for limit order types such as `LO`) (can be
    /// null)
    pub submitted_price: *const CDecimal,
    /// Remark (Maximum 255 characters) (can be null)
    pub remark: *const c_char,
    /// Idempotent request ID for preventing duplicate orders (can be null).
    /// If not specified, idempotency control is skipped.
    /// The server caches this ID for 10 minutes.
    pub client_request_id: *const c_char,
    /// Time-condition submit time, Unix timestamp in seconds (can be null);
    /// must be later than now and no more than 90 days ahead. Only `LO` / `MO`
    /// support time conditions.
    pub delayed_until: *const i64,
}

/// Account balance
#[repr(C)]
pub struct CCashInfo {
    /// Withdraw cash
    pub withdraw_cash: *const CDecimal,
    /// Available cash
    pub available_cash: *const CDecimal,
    /// Frozen cash
    pub frozen_cash: *const CDecimal,
    /// Cash to be settled
    pub settling_cash: *const CDecimal,
    /// Currency
    pub currency: *const c_char,
    /// Redeemable cash
    pub redemption_cash: *const CDecimal,
}

#[derive(Debug)]
pub(crate) struct CCashInfoOwned {
    withdraw_cash: CDecimal,
    available_cash: CDecimal,
    frozen_cash: CDecimal,
    settling_cash: CDecimal,
    currency: CString,
    redemption_cash: CDecimal,
}

impl From<CashInfo> for CCashInfoOwned {
    fn from(info: CashInfo) -> Self {
        let CashInfo {
            withdraw_cash,
            available_cash,
            frozen_cash,
            settling_cash,
            currency,
            redemption_cash,
        } = info;
        Self {
            withdraw_cash: withdraw_cash.into(),
            available_cash: available_cash.into(),
            frozen_cash: frozen_cash.into(),
            settling_cash: settling_cash.into(),
            currency: currency.into(),
            redemption_cash: redemption_cash.into(),
        }
    }
}

impl ToFFI for CCashInfoOwned {
    type FFIType = CCashInfo;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CCashInfoOwned {
            withdraw_cash,
            available_cash,
            frozen_cash,
            settling_cash,
            currency,
            redemption_cash,
        } = self;
        CCashInfo {
            withdraw_cash: withdraw_cash.to_ffi_type(),
            available_cash: available_cash.to_ffi_type(),
            frozen_cash: frozen_cash.to_ffi_type(),
            settling_cash: settling_cash.to_ffi_type(),
            currency: currency.to_ffi_type(),
            redemption_cash: redemption_cash.to_ffi_type(),
        }
    }
}

/// Frozen transaction fee entry for a given currency
#[repr(C)]
pub struct CFrozenTransactionFee {
    /// Currency of the frozen fee
    pub currency: *const c_char,
    /// Amount of transaction fee frozen for pending orders
    pub frozen_transaction_fee: *const CDecimal,
}

#[derive(Debug)]
pub(crate) struct CFrozenTransactionFeeOwned {
    currency: CString,
    frozen_transaction_fee: CDecimal,
}

impl From<FrozenTransactionFee> for CFrozenTransactionFeeOwned {
    fn from(frozen_fee: FrozenTransactionFee) -> Self {
        let FrozenTransactionFee {
            currency,
            frozen_transaction_fee,
        } = frozen_fee;
        Self {
            currency: currency.into(),
            frozen_transaction_fee: frozen_transaction_fee.into(),
        }
    }
}

impl ToFFI for CFrozenTransactionFeeOwned {
    type FFIType = CFrozenTransactionFee;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CFrozenTransactionFeeOwned {
            currency,
            frozen_transaction_fee,
        } = self;
        CFrozenTransactionFee {
            currency: currency.to_ffi_type(),
            frozen_transaction_fee: frozen_transaction_fee.to_ffi_type(),
        }
    }
}

/// Account balance
#[repr(C)]
pub struct CAccountBalance {
    /// Total cash
    pub total_cash: *const CDecimal,
    /// Maximum financing amount
    pub max_finance_amount: *const CDecimal,
    /// Remaining financing amount
    pub remaining_finance_amount: *const CDecimal,
    /// Risk control level
    pub risk_level: i32,
    /// Margin call
    pub margin_call: *const CDecimal,
    /// Currency
    pub currency: *const c_char,
    /// Cash details
    pub cash_infos: *const CCashInfo,
    /// Number of cash details
    pub num_cash_infos: usize,
    /// Net assets
    pub net_assets: *const CDecimal,
    /// Initial margin
    pub init_margin: *const CDecimal,
    /// Maintenance margin
    pub maintenance_margin: *const CDecimal,
    /// Buy power
    pub buy_power: *const CDecimal,
    /// Frozen transaction fees
    pub frozen_transaction_fees: *const CFrozenTransactionFee,
    /// Number of frozen transaction fees
    pub num_frozen_transaction_fees: usize,
}

#[derive(Debug)]
pub(crate) struct CAccountBalanceOwned {
    total_cash: CDecimal,
    max_finance_amount: CDecimal,
    remaining_finance_amount: CDecimal,
    risk_level: i32,
    margin_call: CDecimal,
    currency: CString,
    cash_infos: CVec<CCashInfoOwned>,
    net_assets: CDecimal,
    init_margin: CDecimal,
    maintenance_margin: CDecimal,
    buy_power: CDecimal,
    frozen_transaction_fees: CVec<CFrozenTransactionFeeOwned>,
}

impl From<AccountBalance> for CAccountBalanceOwned {
    fn from(info: AccountBalance) -> Self {
        let AccountBalance {
            total_cash,
            max_finance_amount,
            remaining_finance_amount,
            risk_level,
            margin_call,
            currency,
            cash_infos,
            net_assets,
            init_margin,
            maintenance_margin,
            buy_power,
            frozen_transaction_fees,
        } = info;
        Self {
            total_cash: total_cash.into(),
            max_finance_amount: max_finance_amount.into(),
            remaining_finance_amount: remaining_finance_amount.into(),
            risk_level,
            margin_call: margin_call.into(),
            currency: currency.into(),
            cash_infos: cash_infos.into(),
            net_assets: net_assets.into(),
            init_margin: init_margin.into(),
            maintenance_margin: maintenance_margin.into(),
            buy_power: buy_power.into(),
            frozen_transaction_fees: frozen_transaction_fees.into(),
        }
    }
}

impl ToFFI for CAccountBalanceOwned {
    type FFIType = CAccountBalance;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CAccountBalanceOwned {
            total_cash,
            max_finance_amount,
            remaining_finance_amount,
            risk_level,
            margin_call,
            currency,
            cash_infos,
            net_assets,
            init_margin,
            maintenance_margin,
            buy_power,
            frozen_transaction_fees,
        } = self;
        CAccountBalance {
            total_cash: total_cash.to_ffi_type(),
            max_finance_amount: max_finance_amount.to_ffi_type(),
            remaining_finance_amount: remaining_finance_amount.to_ffi_type(),
            risk_level: *risk_level,
            margin_call: margin_call.to_ffi_type(),
            currency: currency.to_ffi_type(),
            cash_infos: cash_infos.to_ffi_type(),
            num_cash_infos: cash_infos.len(),
            net_assets: net_assets.to_ffi_type(),
            init_margin: init_margin.to_ffi_type(),
            maintenance_margin: maintenance_margin.to_ffi_type(),
            buy_power: buy_power.to_ffi_type(),
            frozen_transaction_fees: frozen_transaction_fees.to_ffi_type(),
            num_frozen_transaction_fees: frozen_transaction_fees.len(),
        }
    }
}

/// Cash flow
#[repr(C)]
pub struct CCashFlow {
    /// Cash flow name
    pub transaction_flow_name: *const c_char,
    /// Outflow direction
    pub direction: CCashFlowDirection,
    /// Balance type
    pub business_type: CBalanceType,
    /// Cash amount
    pub balance: *const CDecimal,
    /// Cash currency
    pub currency: *const c_char,
    /// Business time
    pub business_time: i64,
    /// Associated Stock code information (maybe null)
    pub symbol: *const c_char,
    /// Cash flow description
    pub description: *const c_char,
}

/// Cash flow
#[repr(C)]
pub(crate) struct CCashFlowOwned {
    transaction_flow_name: CString,
    direction: CashFlowDirection,
    business_type: BalanceType,
    balance: CDecimal,
    currency: CString,
    business_time: i64,
    symbol: Option<CString>,
    description: CString,
}

impl From<CashFlow> for CCashFlowOwned {
    fn from(cash_flow: CashFlow) -> Self {
        let CashFlow {
            transaction_flow_name,
            direction,
            business_type,
            balance,
            currency,
            business_time,
            symbol,
            description,
        } = cash_flow;
        CCashFlowOwned {
            transaction_flow_name: transaction_flow_name.into(),
            direction,
            business_type,
            balance: balance.into(),
            currency: currency.into(),
            business_time: business_time.unix_timestamp(),
            symbol: symbol.map(Into::into),
            description: description.into(),
        }
    }
}

impl ToFFI for CCashFlowOwned {
    type FFIType = CCashFlow;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CCashFlowOwned {
            transaction_flow_name,
            direction,
            business_type,
            balance,
            currency,
            business_time,
            symbol,
            description,
        } = self;
        CCashFlow {
            transaction_flow_name: transaction_flow_name.to_ffi_type(),
            direction: (*direction).into(),
            business_type: (*business_type).into(),
            balance: balance.to_ffi_type(),
            currency: currency.to_ffi_type(),
            business_time: *business_time,
            symbol: match symbol {
                Some(symbol) => symbol.to_ffi_type(),
                None => std::ptr::null(),
            },
            description: description.to_ffi_type(),
        }
    }
}

/// Options for get cash flow request
#[repr(C)]
pub struct CGetCashFlowOptions {
    /// Start time
    pub start_at: i64,
    /// End time
    pub end_at: i64,
    /// Business type (can be null)
    pub business_type: *const CBalanceType,
    /// Security symbol (can be null)
    pub symbol: *const c_char,
    /// Page number (can be null)
    pub page: *const usize,
    /// Page size (can be null)
    pub size: *const usize,
}

/// Options for get fund positions request
#[repr(C)]
pub struct CGetFundPositionsOptions {
    /// Fund symbols (can be null)
    pub symbols: *const *const c_char,
    /// Number of fund symbols
    pub num_symbols: usize,
}

/// Fund positions response
#[repr(C)]
pub struct CFundPositionsResponse {
    /// Channels
    pub channels: *const CFundPositionChannel,
    /// Number of channels
    pub num_channels: usize,
}

pub(crate) struct CFundPositionsResponseOwned {
    pub channels: CVec<CFundPositionChannelOwned>,
}

impl From<FundPositionsResponse> for CFundPositionsResponseOwned {
    fn from(resp: FundPositionsResponse) -> Self {
        let FundPositionsResponse { channels } = resp;
        Self {
            channels: channels.into(),
        }
    }
}

impl ToFFI for CFundPositionsResponseOwned {
    type FFIType = CFundPositionsResponse;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CFundPositionsResponseOwned { channels } = self;
        CFundPositionsResponse {
            channels: channels.to_ffi_type(),
            num_channels: channels.len(),
        }
    }
}

/// Fund position channel
#[repr(C)]
pub struct CFundPositionChannel {
    /// Account type
    pub account_channel: *const c_char,
    /// Fund positions
    pub positions: *const CFundPosition,
    /// Number of fund positions
    pub num_positions: usize,
}

pub(crate) struct CFundPositionChannelOwned {
    account_channel: CString,
    positions: CVec<CFundPositionOwned>,
}

impl From<FundPositionChannel> for CFundPositionChannelOwned {
    fn from(channel: FundPositionChannel) -> Self {
        let FundPositionChannel {
            account_channel,
            positions,
        } = channel;
        CFundPositionChannelOwned {
            account_channel: account_channel.into(),
            positions: positions.into(),
        }
    }
}

impl ToFFI for CFundPositionChannelOwned {
    type FFIType = CFundPositionChannel;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CFundPositionChannelOwned {
            account_channel,
            positions,
        } = self;
        CFundPositionChannel {
            account_channel: account_channel.to_ffi_type(),
            positions: positions.to_ffi_type(),
            num_positions: positions.len(),
        }
    }
}

/// Fund position
#[repr(C)]
pub struct CFundPosition {
    /// Fund counter id (the ISIN is the last `/`-separated segment)
    pub counter_id: *const c_char,
    /// Current equity
    pub current_net_asset_value: *const CDecimal,
    /// Current equity time
    pub net_asset_value_day: i64,
    /// Fund name
    pub symbol_name: *const c_char,
    /// Currency
    pub currency: *const c_char,
    /// Net cost
    pub cost_net_asset_value: *const CDecimal,
    /// Holding units
    pub holding_units: *const CDecimal,
}

pub(crate) struct CFundPositionOwned {
    counter_id: CString,
    current_net_asset_value: CDecimal,
    net_asset_value_day: i64,
    symbol_name: CString,
    currency: CString,
    cost_net_asset_value: CDecimal,
    holding_units: CDecimal,
}

impl From<FundPosition> for CFundPositionOwned {
    fn from(position: FundPosition) -> Self {
        let FundPosition {
            counter_id,
            current_net_asset_value,
            net_asset_value_day,
            symbol_name,
            currency,
            cost_net_asset_value,
            holding_units,
        } = position;
        Self {
            counter_id: counter_id.into(),
            current_net_asset_value: current_net_asset_value.into(),
            net_asset_value_day: net_asset_value_day.unix_timestamp(),
            symbol_name: symbol_name.into(),
            currency: currency.into(),
            cost_net_asset_value: cost_net_asset_value.into(),
            holding_units: holding_units.into(),
        }
    }
}

impl ToFFI for CFundPositionOwned {
    type FFIType = CFundPosition;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CFundPositionOwned {
            counter_id,
            current_net_asset_value,
            net_asset_value_day,
            symbol_name,
            currency,
            cost_net_asset_value,
            holding_units,
        } = self;
        CFundPosition {
            counter_id: counter_id.to_ffi_type(),
            current_net_asset_value: current_net_asset_value.to_ffi_type(),
            net_asset_value_day: *net_asset_value_day,
            symbol_name: symbol_name.to_ffi_type(),
            currency: currency.to_ffi_type(),
            cost_net_asset_value: cost_net_asset_value.to_ffi_type(),
            holding_units: holding_units.to_ffi_type(),
        }
    }
}

/// Stock position
#[repr(C)]
pub struct CStockPosition {
    /// Stock code
    pub symbol: *const c_char,
    /// Stock name
    pub symbol_name: *const c_char,
    /// The number of holdings
    pub quantity: *const CDecimal,
    /// Available quantity
    pub available_quantity: *const CDecimal,
    /// Currency
    pub currency: *const c_char,
    /// Cost Price(According to the client's choice of average purchase or
    /// diluted cost)
    pub cost_price: *const CDecimal,
    /// Market
    pub market: CMarket,
    /// Initial position before market opening
    init_quantity: *const CDecimal,
}

pub(crate) struct CStockPositionOwned {
    /// Stock code
    symbol: CString,
    /// Stock name
    symbol_name: CString,
    /// The number of holdings
    quantity: CDecimal,
    /// Available quantity
    available_quantity: CDecimal,
    /// Currency
    currency: CString,
    /// Cost Price(According to the client's choice of average purchase or
    /// diluted cost)
    cost_price: CDecimal,
    /// Market
    market: Market,
    /// Initial position before market opening
    init_quantity: Option<CDecimal>,
}

impl From<StockPosition> for CStockPositionOwned {
    fn from(position: StockPosition) -> Self {
        let StockPosition {
            symbol,
            symbol_name,
            quantity,
            available_quantity,
            currency,
            cost_price,
            market,
            init_quantity,
        } = position;
        Self {
            symbol: symbol.into(),
            symbol_name: symbol_name.into(),
            quantity: quantity.into(),
            available_quantity: available_quantity.into(),
            currency: currency.into(),
            cost_price: cost_price.into(),
            market,
            init_quantity: init_quantity.map(Into::into),
        }
    }
}

impl ToFFI for CStockPositionOwned {
    type FFIType = CStockPosition;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CStockPositionOwned {
            symbol,
            symbol_name,
            quantity,
            available_quantity,
            currency,
            cost_price,
            market,
            init_quantity,
        } = self;
        CStockPosition {
            symbol: symbol.to_ffi_type(),
            symbol_name: symbol_name.to_ffi_type(),
            quantity: quantity.to_ffi_type(),
            available_quantity: available_quantity.to_ffi_type(),
            currency: currency.to_ffi_type(),
            cost_price: cost_price.to_ffi_type(),
            market: (*market).into(),
            init_quantity: init_quantity
                .as_ref()
                .map(|value| value.to_ffi_type())
                .unwrap_or(std::ptr::null()),
        }
    }
}

/// Stock position channel
#[repr(C)]
pub struct CStockPositionChannel {
    /// Account type
    pub account_channel: *const c_char,
    /// Stock positions
    pub positions: *const CStockPosition,
    /// Number of stock positions
    pub num_positions: usize,
}

pub(crate) struct CStockPositionChannelOwned {
    account_channel: CString,
    positions: CVec<CStockPositionOwned>,
}

impl From<StockPositionChannel> for CStockPositionChannelOwned {
    fn from(channel: StockPositionChannel) -> Self {
        let StockPositionChannel {
            account_channel,
            positions,
        } = channel;
        Self {
            account_channel: account_channel.into(),
            positions: positions.into(),
        }
    }
}

impl ToFFI for CStockPositionChannelOwned {
    type FFIType = CStockPositionChannel;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CStockPositionChannelOwned {
            account_channel,
            positions,
        } = self;
        CStockPositionChannel {
            account_channel: account_channel.to_ffi_type(),
            positions: positions.to_ffi_type(),
            num_positions: positions.len(),
        }
    }
}

/// Stock positions response
#[repr(C)]
pub struct CStockPositionsResponse {
    /// Channels
    pub channels: *const CStockPositionChannel,
    /// Number of channels
    pub num_channels: usize,
}

pub(crate) struct CStockPositionsResponseOwned {
    channels: CVec<CStockPositionChannelOwned>,
}

impl From<StockPositionsResponse> for CStockPositionsResponseOwned {
    fn from(resp: StockPositionsResponse) -> Self {
        let StockPositionsResponse { channels } = resp;
        CStockPositionsResponseOwned {
            channels: channels.into(),
        }
    }
}

impl ToFFI for CStockPositionsResponseOwned {
    type FFIType = CStockPositionsResponse;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CStockPositionsResponseOwned { channels } = self;
        CStockPositionsResponse {
            channels: channels.to_ffi_type(),
            num_channels: channels.len(),
        }
    }
}

/// Options for get stock positions request
#[repr(C)]
pub struct CGetStockPositionsOptions {
    /// Fund symbols (can be null)
    pub symbols: *const *const c_char,
    /// Number of stock symbols
    pub num_symbols: usize,
}

/// Margin ratio
#[repr(C)]
pub struct CMarginRatio {
    /// Initial margin ratio
    pub im_factor: *const CDecimal,
    /// Maintain the initial margin ratio
    pub mm_factor: *const CDecimal,
    /// Forced close-out margin ratio
    pub fm_factor: *const CDecimal,
}

#[derive(Debug)]
pub(crate) struct CMarginRatioOwned {
    im_factor: CDecimal,
    mm_factor: CDecimal,
    fm_factor: CDecimal,
}

impl From<MarginRatio> for CMarginRatioOwned {
    fn from(resp: MarginRatio) -> Self {
        let MarginRatio {
            im_factor,
            mm_factor,
            fm_factor,
        } = resp;
        CMarginRatioOwned {
            im_factor: im_factor.into(),
            mm_factor: mm_factor.into(),
            fm_factor: fm_factor.into(),
        }
    }
}

impl ToFFI for CMarginRatioOwned {
    type FFIType = CMarginRatio;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CMarginRatioOwned {
            im_factor,
            mm_factor,
            fm_factor,
        } = self;
        CMarginRatio {
            im_factor: im_factor.to_ffi_type(),
            mm_factor: mm_factor.to_ffi_type(),
            fm_factor: fm_factor.to_ffi_type(),
        }
    }
}

/// Historical status record for a single order transition
#[repr(C)]
pub struct COrderHistoryDetail {
    /// Order price at the time of this status transition
    pub price: *const CDecimal,
    /// Order quantity at the time of this status transition
    pub quantity: *const CDecimal,
    /// Order status for this history entry
    pub status: COrderStatus,
    /// Rejection or remark message associated with this transition
    pub msg: *const c_char,
    /// Unix timestamp of this status transition
    pub time: i64,
}

#[derive(Debug)]
pub(crate) struct COrderHistoryDetailOwned {
    price: CDecimal,
    quantity: CDecimal,
    status: COrderStatus,
    msg: CString,
    time: i64,
}

impl From<OrderHistoryDetail> for COrderHistoryDetailOwned {
    fn from(value: OrderHistoryDetail) -> Self {
        COrderHistoryDetailOwned {
            price: value.price.into(),
            quantity: value.quantity.into(),
            status: value.status.into(),
            msg: value.msg.into(),
            time: value.time.unix_timestamp(),
        }
    }
}

impl ToFFI for COrderHistoryDetailOwned {
    type FFIType = COrderHistoryDetail;

    fn to_ffi_type(&self) -> Self::FFIType {
        let COrderHistoryDetailOwned {
            price,
            quantity,
            status,
            msg,
            time,
        } = self;
        COrderHistoryDetail {
            price: price.to_ffi_type(),
            quantity: quantity.to_ffi_type(),
            status: *status,
            msg: msg.to_ffi_type(),
            time: *time,
        }
    }
}

/// Order charge fee
#[repr(C)]
pub struct COrderChargeFee {
    /// Charge code
    pub code: *const c_char,
    /// Charge name
    pub name: *const c_char,
    /// Charge amount
    pub amount: *const CDecimal,
    /// Charge currency
    pub currency: *const c_char,
}

#[derive(Debug)]
pub(crate) struct COrderChargeFeeOwned {
    code: CString,
    name: CString,
    amount: CDecimal,
    currency: CString,
}

impl From<OrderChargeFee> for COrderChargeFeeOwned {
    fn from(value: OrderChargeFee) -> Self {
        COrderChargeFeeOwned {
            code: value.code.into(),
            name: value.name.into(),
            amount: value.amount.into(),
            currency: value.currency.into(),
        }
    }
}

impl ToFFI for COrderChargeFeeOwned {
    type FFIType = COrderChargeFee;

    fn to_ffi_type(&self) -> Self::FFIType {
        let COrderChargeFeeOwned {
            code,
            name,
            amount,
            currency,
        } = self;
        COrderChargeFee {
            code: code.to_ffi_type(),
            name: name.to_ffi_type(),
            amount: amount.to_ffi_type(),
            currency: currency.to_ffi_type(),
        }
    }
}

/// Order charge item
#[repr(C)]
pub struct COrderChargeItem {
    /// Charge category code
    pub code: CChargeCategoryCode,
    /// Charge category name
    pub name: *const c_char,
    /// Charge details
    pub fees: *const COrderChargeFee,
    /// Number of charge details
    pub num_fees: usize,
}

#[derive(Debug)]
pub(crate) struct COrderChargeItemOwned {
    code: CChargeCategoryCode,
    name: CString,
    fees: CVec<COrderChargeFeeOwned>,
}

impl From<OrderChargeItem> for COrderChargeItemOwned {
    fn from(value: OrderChargeItem) -> Self {
        COrderChargeItemOwned {
            code: value.code.into(),
            name: value.name.into(),
            fees: value.fees.into(),
        }
    }
}

impl ToFFI for COrderChargeItemOwned {
    type FFIType = COrderChargeItem;

    fn to_ffi_type(&self) -> Self::FFIType {
        let COrderChargeItemOwned { code, name, fees } = self;
        COrderChargeItem {
            code: *code,
            name: name.to_ffi_type(),
            fees: fees.to_ffi_type(),
            num_fees: fees.len(),
        }
    }
}

/// Order charge detail
#[derive(Clone)]
#[repr(C)]
pub struct COrderChargeDetail {
    /// Total charges amount
    pub total_amount: *const CDecimal,
    /// Settlement currency
    pub currency: *const c_char,
    /// Order charge items
    pub items: *const COrderChargeItem,
    /// Number of items
    pub num_items: usize,
}

impl Default for COrderChargeDetail {
    fn default() -> Self {
        Self {
            total_amount: std::ptr::null(),
            currency: std::ptr::null(),
            items: std::ptr::null(),
            num_items: 0,
        }
    }
}

#[derive(Debug)]
pub(crate) struct COrderChargeDetailOwned {
    /// Total charges amount
    total_amount: CDecimal,
    /// Settlement currency
    currency: CString,
    /// Order charge items
    items: CVec<COrderChargeItemOwned>,
}

impl From<OrderChargeDetail> for COrderChargeDetailOwned {
    fn from(value: OrderChargeDetail) -> Self {
        Self {
            total_amount: value.total_amount.into(),
            currency: value.currency.into(),
            items: value.items.into(),
        }
    }
}

impl ToFFI for COrderChargeDetailOwned {
    type FFIType = COrderChargeDetail;

    fn to_ffi_type(&self) -> Self::FFIType {
        COrderChargeDetail {
            total_amount: self.total_amount.to_ffi_type(),
            currency: self.currency.to_ffi_type(),
            items: self.items.to_ffi_type(),
            num_items: self.items.len(),
        }
    }
}

/// Order detail
#[repr(C)]
pub struct COrderDetail {
    /// Order ID
    pub order_id: *const c_char,
    /// Order status
    pub status: COrderStatus,
    /// Stock name
    pub stock_name: *const c_char,
    /// Submitted quantity
    pub quantity: *const CDecimal,
    /// Executed quantity
    pub executed_quantity: *const CDecimal,
    /// Submitted price (maybe null)
    pub price: *const CDecimal,
    /// Executed price (maybe null)
    pub executed_price: *const CDecimal,
    /// Submitted time
    pub submitted_at: i64,
    /// Order side
    pub side: COrderSide,
    /// Security code
    pub symbol: *const c_char,
    /// Order type
    pub order_type: COrderType,
    /// Last done (maybe null)
    pub last_done: *const CDecimal,
    /// `LIT` / `MIT` Order Trigger Price (maybe null)
    pub trigger_price: *const CDecimal,
    /// Rejected Message or remark
    pub msg: *const c_char,
    /// Order tag
    pub tag: COrderTag,
    /// Time in force type
    pub time_in_force: CTimeInForceType,
    /// Long term order expire date (maybe null)
    pub expire_date: *const CDate,
    /// Last updated time (maybe null)
    pub updated_at: *const i64,
    /// Conditional order trigger time (maybe null)
    pub trigger_at: *const i64,
    /// `TSMAMT` / `TSLPAMT` order trailing amount (maybe null)
    pub trailing_amount: *const CDecimal,
    /// `TSMPCT` / `TSLPPCT` order trailing percent (maybe null)
    pub trailing_percent: *const CDecimal,
    /// `TSLPAMT` / `TSLPPCT` order limit offset amount (maybe null)
    pub limit_offset: *const CDecimal,
    /// Conditional order trigger status (maybe null)
    pub trigger_status: *const CTriggerStatus,
    /// Currency
    pub currency: *const c_char,
    /// Enable or disable outside regular trading hours (maybe null)
    pub outside_rth: *const COutsideRTH,
    /// Limit depth level (maybe null)
    pub limit_depth_level: *const i32,
    /// Trigger count (maybe null)
    pub trigger_count: *const i32,
    /// Monitor price (maybe null)
    pub monitor_price: *const CDecimal,
    /// Remark
    pub remark: *const c_char,
    /// Commission-free Status
    pub free_status: CCommissionFreeStatus,
    /// Commission-free amount
    pub free_amount: *const CDecimal,
    /// Commission-free currency
    pub free_currency: *const c_char,
    /// Deduction status
    pub deductions_status: CDeductionStatus,
    /// Deduction amount
    pub deductions_amount: *const CDecimal,
    /// Deduction currency
    pub deductions_currency: *const c_char,
    /// Platform fee deduction status
    pub platform_deducted_status: CDeductionStatus,
    /// Platform deduction amount
    pub platform_deducted_amount: *const CDecimal,
    /// Platform deduction currency
    pub platform_deducted_currency: *const c_char,
    /// Order history details
    pub history: *const COrderHistoryDetail,
    /// Number of history
    pub num_history: usize,
    /// Whether charge_detail is valid (false when the order has no charge info)
    pub has_charge_detail: bool,
    /// Order charges (only valid when has_charge_detail is true)
    pub charge_detail: COrderChargeDetail,
    /// Attached orders
    pub attached_orders: *const CAttachedOrderDetail,
    /// Number of attached orders
    pub num_attached_orders: usize,
    /// Whether multi_leg is valid (true only for multi-leg option combination
    /// orders)
    pub has_multi_leg: bool,
    /// Multi-leg strategy information (only valid when has_multi_leg is true)
    pub multi_leg: CMultiLegInfo,
    /// Time-condition submit time (maybe null)
    pub delayed_until: *const i64,
}

#[derive(Debug)]
pub(crate) struct COrderDetailOwned {
    order_id: CString,
    status: OrderStatus,
    stock_name: CString,
    quantity: CDecimal,
    executed_quantity: CDecimal,
    price: Option<CDecimal>,
    executed_price: Option<CDecimal>,
    submitted_at: OffsetDateTime,
    side: OrderSide,
    symbol: CString,
    order_type: OrderType,
    last_done: Option<CDecimal>,
    trigger_price: Option<CDecimal>,
    msg: CString,
    tag: OrderTag,
    time_in_force: TimeInForceType,
    expire_date: Option<CDate>,
    updated_at: Option<i64>,
    trigger_at: Option<i64>,
    trailing_amount: Option<CDecimal>,
    trailing_percent: Option<CDecimal>,
    limit_offset: Option<CDecimal>,
    trigger_status: Option<CTriggerStatus>,
    currency: CString,
    outside_rth: Option<COutsideRTH>,
    limit_depth_level: Option<i32>,
    trigger_count: Option<i32>,
    monitor_price: Option<CDecimal>,
    remark: CString,
    delayed_until: Option<i64>,
    free_status: CCommissionFreeStatus,
    free_amount: Option<CDecimal>,
    free_currency: Option<CString>,
    deductions_status: CDeductionStatus,
    deductions_amount: Option<CDecimal>,
    deductions_currency: Option<CString>,
    platform_deducted_status: CDeductionStatus,
    platform_deducted_amount: Option<CDecimal>,
    platform_deducted_currency: Option<CString>,
    history: CVec<COrderHistoryDetailOwned>,
    charge_detail: Option<COrderChargeDetailOwned>,
    attached_orders: CVec<CAttachedOrderDetailOwned>,
    multi_leg: Option<CMultiLegInfoOwned>,
}

impl From<OrderDetail> for COrderDetailOwned {
    fn from(order: OrderDetail) -> Self {
        let OrderDetail {
            order_id,
            status,
            stock_name,
            quantity,
            executed_quantity,
            price,
            executed_price,
            submitted_at,
            side,
            symbol,
            order_type,
            last_done,
            trigger_price,
            msg,
            tag,
            time_in_force,
            expire_date,
            updated_at,
            trigger_at,
            trailing_amount,
            trailing_percent,
            limit_offset,
            trigger_status,
            currency,
            outside_rth,
            limit_depth_level,
            trigger_count,
            monitor_price,
            remark,
            delayed_until,
            free_status,
            free_amount,
            free_currency,
            deductions_status,
            deductions_amount,
            deductions_currency,
            platform_deducted_status,
            platform_deducted_amount,
            platform_deducted_currency,
            history,
            charge_detail,
            attached_orders,
            multi_leg,
        } = order;
        COrderDetailOwned {
            order_id: order_id.into(),
            status,
            stock_name: stock_name.into(),
            quantity: quantity.into(),
            executed_quantity: executed_quantity.into(),
            price: price.map(Into::into),
            executed_price: executed_price.map(Into::into),
            submitted_at,
            side,
            symbol: symbol.into(),
            order_type,
            last_done: last_done.map(Into::into),
            trigger_price: trigger_price.map(Into::into),
            msg: msg.into(),
            tag,
            time_in_force,
            expire_date: expire_date.map(Into::into),
            updated_at: updated_at.map(OffsetDateTime::unix_timestamp),
            trigger_at: trigger_at.map(OffsetDateTime::unix_timestamp),
            trailing_amount: trailing_amount.map(Into::into),
            trailing_percent: trailing_percent.map(Into::into),
            limit_offset: limit_offset.map(Into::into),
            trigger_status: trigger_status.map(Into::into),
            currency: currency.into(),
            outside_rth: outside_rth.map(Into::into),
            limit_depth_level,
            trigger_count,
            monitor_price: monitor_price.map(Into::into),
            remark: remark.into(),
            delayed_until: delayed_until.map(OffsetDateTime::unix_timestamp),
            free_status: free_status.into(),
            free_amount: free_amount.map(Into::into),
            free_currency: free_currency.map(Into::into),
            deductions_status: deductions_status.into(),
            deductions_amount: deductions_amount.map(Into::into),
            deductions_currency: deductions_currency.map(Into::into),
            platform_deducted_status: platform_deducted_status.into(),
            platform_deducted_amount: platform_deducted_amount.map(Into::into),
            platform_deducted_currency: platform_deducted_currency.map(Into::into),
            history: history.into(),
            charge_detail: charge_detail.map(Into::into),
            attached_orders: attached_orders.into(),
            multi_leg: multi_leg.map(Into::into),
        }
    }
}

impl ToFFI for COrderDetailOwned {
    type FFIType = COrderDetail;

    fn to_ffi_type(&self) -> Self::FFIType {
        let COrderDetailOwned {
            order_id,
            status,
            stock_name,
            quantity,
            executed_quantity,
            price,
            executed_price,
            submitted_at,
            side,
            symbol,
            order_type,
            last_done,
            trigger_price,
            msg,
            tag,
            time_in_force,
            expire_date,
            updated_at,
            trigger_at,
            trailing_amount,
            trailing_percent,
            limit_offset,
            trigger_status,
            currency,
            outside_rth,
            limit_depth_level,
            trigger_count,
            monitor_price,
            remark,
            delayed_until,
            free_status,
            free_amount,
            free_currency,
            deductions_status,
            deductions_amount,
            deductions_currency,
            platform_deducted_status,
            platform_deducted_amount,
            platform_deducted_currency,
            history,
            charge_detail,
            attached_orders,
            multi_leg,
        } = self;
        COrderDetail {
            order_id: order_id.to_ffi_type(),
            status: (*status).into(),
            stock_name: stock_name.to_ffi_type(),
            quantity: quantity.to_ffi_type(),
            executed_quantity: executed_quantity.to_ffi_type(),
            price: price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            executed_price: executed_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            submitted_at: submitted_at.unix_timestamp(),
            side: (*side).into(),
            symbol: symbol.to_ffi_type(),
            order_type: (*order_type).into(),
            last_done: last_done
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            trigger_price: trigger_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            msg: msg.to_ffi_type(),
            tag: (*tag).into(),
            time_in_force: (*time_in_force).into(),
            expire_date: expire_date
                .as_ref()
                .map(|value| value as *const CDate)
                .unwrap_or(std::ptr::null()),
            updated_at: updated_at
                .as_ref()
                .map(|value| value as *const i64)
                .unwrap_or(std::ptr::null()),
            trigger_at: trigger_at
                .as_ref()
                .map(|value| value as *const i64)
                .unwrap_or(std::ptr::null()),
            trailing_amount: trailing_amount
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            trailing_percent: trailing_percent
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            limit_offset: limit_offset
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            trigger_status: trigger_status
                .as_ref()
                .map(|value| value as *const CTriggerStatus)
                .unwrap_or(std::ptr::null()),
            currency: currency.to_ffi_type(),
            outside_rth: outside_rth
                .as_ref()
                .map(|value| value as *const COutsideRTH)
                .unwrap_or(std::ptr::null()),
            limit_depth_level: limit_depth_level
                .as_ref()
                .map(|value| value as *const i32)
                .unwrap_or(std::ptr::null()),
            trigger_count: trigger_count
                .as_ref()
                .map(|value| value as *const i32)
                .unwrap_or(std::ptr::null()),
            monitor_price: monitor_price
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            remark: remark.to_ffi_type(),
            delayed_until: delayed_until
                .as_ref()
                .map(|value| value as *const i64)
                .unwrap_or(std::ptr::null()),
            free_status: *free_status,
            free_amount: free_amount
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            free_currency: free_currency
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            deductions_status: *deductions_status,
            deductions_amount: deductions_amount
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            deductions_currency: deductions_currency
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            platform_deducted_status: *platform_deducted_status,
            platform_deducted_amount: platform_deducted_amount
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            platform_deducted_currency: platform_deducted_currency
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or(std::ptr::null()),
            history: history.to_ffi_type(),
            num_history: history.len(),
            has_charge_detail: charge_detail.is_some(),
            charge_detail: charge_detail
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or_default(),
            attached_orders: attached_orders.to_ffi_type(),
            num_attached_orders: attached_orders.len(),
            has_multi_leg: multi_leg.is_some(),
            multi_leg: multi_leg
                .as_ref()
                .map(ToFFI::to_ffi_type)
                .unwrap_or_default(),
        }
    }
}

/// Options for estimate maximum purchase quantity
#[derive(Debug)]
#[repr(C)]
pub struct CEstimateMaxPurchaseQuantityOptions {
    /// Security symbol to estimate for
    pub symbol: *const c_char,
    /// Order type
    pub order_type: COrderType,
    /// Order price; may be null for market orders
    pub price: *const CDecimal,
    /// Order side (buy or sell)
    pub side: COrderSide,
    /// Settlement currency to use for the estimate (can be null)
    pub currency: *const c_char,
    /// Existing order ID to exclude from available funds calculation (can be
    /// null)
    pub order_id: *const c_char,
    /// Whether to allow fractional share quantities in the result
    pub fractional_shares: bool,
}

/// Options for estimate maximum purchase quantity
#[repr(C)]
pub struct CEstimateMaxPurchaseQuantityResponse {
    /// Cash available quantity
    pub cash_max_qty: *const CDecimal,
    /// Margin available quantity
    pub margin_max_qty: *const CDecimal,
}

impl From<EstimateMaxPurchaseQuantityResponse> for CEstimateMaxPurchaseQuantityResponseOwned {
    fn from(value: EstimateMaxPurchaseQuantityResponse) -> Self {
        CEstimateMaxPurchaseQuantityResponseOwned {
            cash_max_qty: value.cash_max_qty.into(),
            margin_max_qty: value.margin_max_qty.into(),
        }
    }
}

#[derive(Debug)]
#[repr(C)]
pub struct CEstimateMaxPurchaseQuantityResponseOwned {
    /// Cash available quantity
    pub cash_max_qty: CDecimal,
    /// Margin available quantity
    pub margin_max_qty: CDecimal,
}

impl ToFFI for CEstimateMaxPurchaseQuantityResponseOwned {
    type FFIType = CEstimateMaxPurchaseQuantityResponse;

    fn to_ffi_type(&self) -> Self::FFIType {
        CEstimateMaxPurchaseQuantityResponse {
            cash_max_qty: self.cash_max_qty.to_ffi_type(),
            margin_max_qty: self.margin_max_qty.to_ffi_type(),
        }
    }
}

/// A leg of a multi-leg combination for the pre-trade estimate
#[repr(C)]
pub struct CEstimateMultiLegOrderLeg {
    /// Option or underlying-stock symbol, in `ticker.region` format
    /// (e.g. `QQQ260731C764000.US`)
    pub symbol: *const c_char,
    /// Leg order side (reserved; not in use for now) (can be null)
    pub side: *const COrderSide,
}

/// Options for estimating a multi-leg option combination's tradable quantity
/// and margin impact
#[repr(C)]
pub struct CEstimateMultiLegAvailableQuantityOptions {
    /// Order side of the combination
    pub side: COrderSide,
    /// Order type
    pub order_type: COrderType,
    /// Submitted quantity (number of combinations)
    pub submitted_quantity: *const CDecimal,
    /// Multi-leg strategy
    pub strategy: CMultiLegStrategy,
    /// Legs of the combination
    pub legs: *const CEstimateMultiLegOrderLeg,
    /// Number of legs
    pub num_legs: usize,
    /// Submitted price (required for `LO`; the
    /// estimate is currently computed from market prices, so it does not change
    /// the result) (can be null)
    pub submitted_price: *const CDecimal,
}

/// Response for estimating a multi-leg option combination's tradable quantity
/// and margin impact
#[repr(C)]
pub struct CEstimateMultiLegAvailableQuantityResponse {
    /// Maximum number of combinations the account can open. The server returns
    /// `i64::MAX` (9223372036854775807) when the legs do not form the given
    /// strategy; treat that as no usable estimate
    pub max_open_qty: *const CDecimal,
    /// Funds required per combination unit: the net debit at current market
    /// prices for debit (premium-paying) combinations, or the margin
    /// requirement for credit / short combinations
    pub unit_margin: *const CDecimal,
    /// Change of the initial margin after placing `submitted_quantity`
    /// combinations (after minus before); `0` for debit combinations, which
    /// consume cash instead
    pub initial_margin_change: *const CDecimal,
    /// Change of the maintenance margin after placing `submitted_quantity`
    /// combinations (after minus before); `0` for debit combinations, which
    /// consume cash instead
    pub maintenance_margin_change: *const CDecimal,
}

#[derive(Debug)]
#[repr(C)]
pub struct CEstimateMultiLegAvailableQuantityResponseOwned {
    max_open_qty: CDecimal,
    unit_margin: CDecimal,
    initial_margin_change: CDecimal,
    maintenance_margin_change: CDecimal,
}

impl From<EstimateMultiLegAvailableQuantityResponse>
    for CEstimateMultiLegAvailableQuantityResponseOwned
{
    fn from(value: EstimateMultiLegAvailableQuantityResponse) -> Self {
        CEstimateMultiLegAvailableQuantityResponseOwned {
            max_open_qty: value.max_open_qty.into(),
            unit_margin: value.unit_margin.into(),
            initial_margin_change: value.initial_margin_change.into(),
            maintenance_margin_change: value.maintenance_margin_change.into(),
        }
    }
}

impl ToFFI for CEstimateMultiLegAvailableQuantityResponseOwned {
    type FFIType = CEstimateMultiLegAvailableQuantityResponse;

    fn to_ffi_type(&self) -> Self::FFIType {
        CEstimateMultiLegAvailableQuantityResponse {
            max_open_qty: self.max_open_qty.to_ffi_type(),
            unit_margin: self.unit_margin.to_ffi_type(),
            initial_margin_change: self.initial_margin_change.to_ffi_type(),
            maintenance_margin_change: self.maintenance_margin_change.to_ffi_type(),
        }
    }
}

// ââ Grid trading push (stays on the trade context)
// ââââââââââââââââââââââââââââââââââ

/// Grid trading master-order changed message.
#[repr(C)]
pub struct CPushGridOrderChanged {
    /// Grid master order ID
    pub order_id: *const c_char,
    /// Order status
    pub status: *const c_char,
    /// Security symbol (e.g. `700.HK`)
    pub symbol: *const c_char,
    /// Suspend reason, if any
    pub suspend_reason: *const c_char,
    /// Submitted base price
    pub submitted_base_price: *const c_char,
    /// Current base price
    pub current_base_price: *const c_char,
    /// Upper price bound
    pub upper_limit_price: *const c_char,
    /// Lower price bound
    pub lower_limit_price: *const c_char,
    /// Trigger price type
    pub trigger_price_type: i32,
    /// Quantity per trigger
    pub trigger_quantity: *const c_char,
    /// Settlement currency
    pub settlement_currency: *const c_char,
    /// Time in force (`0` = Day, `1` = GTC, `6` = GTD)
    pub time_in_force: i32,
    /// Regular trading hours flag
    pub rth: i32,
    /// Sell-side order type when depth is 0
    pub grid_order_type_up: *const c_char,
    /// Buy-side order type when depth is 0
    pub grid_order_type_down: *const c_char,
}

#[derive(Debug)]
pub(crate) struct CPushGridOrderChangedOwned {
    order_id: CString,
    status: CString,
    symbol: CString,
    suspend_reason: CString,
    submitted_base_price: CString,
    current_base_price: CString,
    upper_limit_price: CString,
    lower_limit_price: CString,
    trigger_price_type: i32,
    trigger_quantity: CString,
    settlement_currency: CString,
    time_in_force: i32,
    rth: i32,
    grid_order_type_up: CString,
    grid_order_type_down: CString,
}

impl From<PushGridOrderChanged> for CPushGridOrderChangedOwned {
    fn from(p: PushGridOrderChanged) -> Self {
        CPushGridOrderChangedOwned {
            order_id: p.order_id.into(),
            status: p.status.into(),
            symbol: p.symbol.into(),
            suspend_reason: p.suspend_reason.into(),
            submitted_base_price: p.submitted_base_price.into(),
            current_base_price: p.current_base_price.into(),
            upper_limit_price: p.upper_limit_price.into(),
            lower_limit_price: p.lower_limit_price.into(),
            trigger_price_type: p.trigger_price_type,
            trigger_quantity: p.trigger_quantity.into(),
            settlement_currency: p.settlement_currency.into(),
            time_in_force: p.time_in_force,
            rth: p.rth,
            grid_order_type_up: p.grid_order_type_up.into(),
            grid_order_type_down: p.grid_order_type_down.into(),
        }
    }
}

impl ToFFI for CPushGridOrderChangedOwned {
    type FFIType = CPushGridOrderChanged;

    fn to_ffi_type(&self) -> Self::FFIType {
        CPushGridOrderChanged {
            order_id: self.order_id.to_ffi_type(),
            status: self.status.to_ffi_type(),
            symbol: self.symbol.to_ffi_type(),
            suspend_reason: self.suspend_reason.to_ffi_type(),
            submitted_base_price: self.submitted_base_price.to_ffi_type(),
            current_base_price: self.current_base_price.to_ffi_type(),
            upper_limit_price: self.upper_limit_price.to_ffi_type(),
            lower_limit_price: self.lower_limit_price.to_ffi_type(),
            trigger_price_type: self.trigger_price_type,
            trigger_quantity: self.trigger_quantity.to_ffi_type(),
            settlement_currency: self.settlement_currency.to_ffi_type(),
            time_in_force: self.time_in_force,
            rth: self.rth,
            grid_order_type_up: self.grid_order_type_up.to_ffi_type(),
            grid_order_type_down: self.grid_order_type_down.to_ffi_type(),
        }
    }
}

/// One `approvals` entry of [`CRiskAssessment`]
#[repr(C)]
pub struct CRiskAssessmentApproval {
    /// Approval item (e.g. `car`, `cka`, `risk_audit`)
    pub key: *const c_char,
    /// Approval state (e.g. `pass`). A string, not a boolean:
    /// `is_corporate_client` arrives as `"true"` / `"false"`.
    pub value: *const c_char,
}

#[derive(Debug)]
pub(crate) struct CRiskAssessmentApprovalOwned {
    key: CString,
    value: CString,
}

impl From<(String, String)> for CRiskAssessmentApprovalOwned {
    fn from((key, value): (String, String)) -> Self {
        Self {
            key: key.into(),
            value: value.into(),
        }
    }
}

impl ToFFI for CRiskAssessmentApprovalOwned {
    type FFIType = CRiskAssessmentApproval;

    fn to_ffi_type(&self) -> Self::FFIType {
        CRiskAssessmentApproval {
            key: self.key.to_ffi_type(),
            value: self.value.to_ffi_type(),
        }
    }
}

/// One `deadlines` entry of [`CRiskAssessment`]
#[repr(C)]
pub struct CRiskAssessmentDeadline {
    /// Deadline item
    pub key: *const c_char,
    /// Deadline value, as returned by the server. The unit (seconds or
    /// milliseconds) is not documented, so the SDK does not interpret it.
    pub value: i64,
}

#[derive(Debug)]
pub(crate) struct CRiskAssessmentDeadlineOwned {
    key: CString,
    value: i64,
}

impl From<(String, i64)> for CRiskAssessmentDeadlineOwned {
    fn from((key, value): (String, i64)) -> Self {
        Self {
            key: key.into(),
            value,
        }
    }
}

impl ToFFI for CRiskAssessmentDeadlineOwned {
    type FFIType = CRiskAssessmentDeadline;

    fn to_ffi_type(&self) -> Self::FFIType {
        CRiskAssessmentDeadline {
            key: self.key.to_ffi_type(),
            value: self.value,
        }
    }
}

/// Risk assessment (suitability questionnaire) result of the current member
#[repr(C)]
pub struct CRiskAssessment {
    /// Risk level of the latest questionnaire (e.g. `A5`). The server does not
    /// document the scale, so do not infer an ordering between levels.
    pub risk: *const c_char,
    /// Professional investor (PI) status code. The server does not document
    /// the code values; treat it as opaque.
    pub pi: i32,
    /// Approval states, sorted by key
    pub approvals: *const CRiskAssessmentApproval,
    /// Number of approval entries
    pub num_approvals: usize,
    /// Re-authentication flag, as returned by the server (empty when not set)
    pub re_authentication: *const c_char,
    /// Professional investor status end time, as returned by the server (`0`
    /// when not set). The unit (seconds or milliseconds) is not documented, so
    /// the SDK does not interpret it.
    pub pi_end_at: i64,
    /// Deadlines, sorted by key. Raw integers with the same undocumented unit
    /// as `pi_end_at`.
    pub deadlines: *const CRiskAssessmentDeadline,
    /// Number of deadline entries
    pub num_deadlines: usize,
    /// Date of the latest risk assessment, as returned by the server (e.g.
    /// `2026-10-14`). Kept as the server's string: the `yyyy-mm-dd` form is not
    /// documented to be guaranteed. May be empty; a JSON null or an absent
    /// value also decodes to an empty string, so emptiness does not by itself
    /// mean "never assessed".
    pub risk_assessment_at: *const c_char,
    /// Questionnaire score
    pub score: i32,
    /// Strategy risk levels of the member. The server does not document what
    /// these levels permit, so do not read them as a trading entitlement.
    pub strategy_risk_levels: *const *const c_char,
    /// Number of strategy risk levels
    pub num_strategy_risk_levels: usize,
}

#[derive(Debug)]
pub(crate) struct CRiskAssessmentOwned {
    risk: CString,
    pi: i32,
    approvals: CVec<CRiskAssessmentApprovalOwned>,
    re_authentication: CString,
    pi_end_at: i64,
    deadlines: CVec<CRiskAssessmentDeadlineOwned>,
    risk_assessment_at: CString,
    score: i32,
    strategy_risk_levels: CVec<CString>,
}

impl From<RiskAssessment> for CRiskAssessmentOwned {
    fn from(resp: RiskAssessment) -> Self {
        let RiskAssessment {
            risk,
            pi,
            approvals,
            re_authentication,
            pi_end_at,
            deadlines,
            risk_assessment_at,
            score,
            strategy_risk_levels,
        } = resp;
        // `BTreeMap` iterates in key order, so the arrays are key-sorted.
        let approvals = approvals.into_iter().collect::<Vec<_>>();
        let deadlines = deadlines.into_iter().collect::<Vec<_>>();
        CRiskAssessmentOwned {
            risk: risk.into(),
            pi,
            approvals: approvals.into(),
            re_authentication: re_authentication.into(),
            pi_end_at,
            deadlines: deadlines.into(),
            risk_assessment_at: risk_assessment_at.into(),
            score,
            strategy_risk_levels: strategy_risk_levels.into(),
        }
    }
}

impl ToFFI for CRiskAssessmentOwned {
    type FFIType = CRiskAssessment;

    fn to_ffi_type(&self) -> Self::FFIType {
        let CRiskAssessmentOwned {
            risk,
            pi,
            approvals,
            re_authentication,
            pi_end_at,
            deadlines,
            risk_assessment_at,
            score,
            strategy_risk_levels,
        } = self;
        CRiskAssessment {
            risk: risk.to_ffi_type(),
            pi: *pi,
            approvals: approvals.to_ffi_type(),
            num_approvals: approvals.len(),
            re_authentication: re_authentication.to_ffi_type(),
            pi_end_at: *pi_end_at,
            deadlines: deadlines.to_ffi_type(),
            num_deadlines: deadlines.len(),
            risk_assessment_at: risk_assessment_at.to_ffi_type(),
            score: *score,
            strategy_risk_levels: strategy_risk_levels.to_ffi_type(),
            num_strategy_risk_levels: strategy_risk_levels.len(),
        }
    }
}
