use std::borrow::Cow;

use jni::{
    JNIEnv,
    errors::Result,
    objects::{JObject, JValueOwned},
};
use longbridge_java_macros::impl_java_enum;

use crate::{
    init::DERIVATIVE_TYPE_CLASS,
    types::{ClassLoader, FromJValue, IntoJValue, JSignature},
};

impl_java_enum!(
    "com/longbridge/ErrorKind",
    longbridge::SimpleErrorKind,
    [Http, OpenApi, Other, OAuth]
);

impl_java_enum!(
    "com/longbridge/Language",
    longbridge::Language,
    [ZH_CN, ZH_HK, EN]
);

impl_java_enum!(
    "com/longbridge/PushCandlestickMode",
    longbridge::PushCandlestickMode,
    [Realtime, Confirmed]
);

impl_java_enum!(
    "com/longbridge/QuoteTransport",
    longbridge::QuoteTransport,
    [WebSocket, Http]
);

impl_java_enum!(
    "com/longbridge/Market",
    longbridge::Market,
    [Unknown, US, HK, CN, SG, Crypto]
);

impl_java_enum!(
    "com/longbridge/quote/TradeStatus",
    longbridge::quote::TradeStatus,
    [
        Normal,
        Halted,
        Delisted,
        Fuse,
        PrepareList,
        CodeMoved,
        ToBeOpened,
        SplitStockHalts,
        Expired,
        WarrantPrepareList,
        SuspendTrade
    ]
);

impl_java_enum!(
    "com/longbridge/quote/TradeSession",
    longbridge::quote::TradeSession,
    [Intraday, Pre, Post, Overnight]
);

impl_java_enum!(
    "com/longbridge/quote/TradeDirection",
    longbridge::quote::TradeDirection,
    [Neutral, Down, Up]
);

#[derive(Debug, Copy, Clone, Hash, Eq, PartialEq)]
enum DerivativeType {
    Option,
    Warrant,
}

pub(crate) struct DerivativeTypes(Vec<DerivativeType>);

impl From<longbridge::quote::DerivativeType> for DerivativeTypes {
    fn from(ty: longbridge::quote::DerivativeType) -> Self {
        let mut res = Vec::new();
        if ty.contains(longbridge::quote::DerivativeType::OPTION) {
            res.push(DerivativeType::Option);
        }
        if ty.contains(longbridge::quote::DerivativeType::WARRANT) {
            res.push(DerivativeType::Warrant);
        }
        DerivativeTypes(res)
    }
}

impl JSignature for DerivativeTypes {
    fn signature() -> Cow<'static, str> {
        concat!("[L", "com/longbridge/quote/DerivativeType", ";").into()
    }
}

impl IntoJValue for DerivativeTypes {
    fn into_jvalue<'a>(self, env: &mut JNIEnv<'a>) -> Result<JValueOwned<'a>> {
        let cls = DERIVATIVE_TYPE_CLASS.get().unwrap();
        let array = env.new_object_array(self.0.len() as i32, cls, JObject::null())?;
        for (i, obj) in self.0.into_iter().enumerate() {
            let value = match obj {
                DerivativeType::Option => env.get_static_field(
                    cls,
                    "Option",
                    concat!("L", "com/longbridge/quote/DerivativeType", ";"),
                )?,
                DerivativeType::Warrant => env.get_static_field(
                    cls,
                    "Warrant",
                    concat!("L", "com/longbridge/quote/DerivativeType", ";"),
                )?,
            };
            env.set_object_array_element(&array, i as i32, value.l()?)?;
        }
        Ok(array.into())
    }
}

impl_java_enum!(
    "com/longbridge/quote/OptionType",
    longbridge::quote::OptionType,
    [Unknown, American, Europe]
);

impl_java_enum!(
    "com/longbridge/quote/OptionDirection",
    longbridge::quote::OptionDirection,
    [Unknown, Put, Call]
);

impl_java_enum!(
    "com/longbridge/quote/OptionExpiryCycleType",
    longbridge::quote::OptionExpiryCycleType,
    [Unknown, Monthly, Weekly, Quarterly]
);

impl_java_enum!(
    "com/longbridge/quote/OptionStandardAttr",
    longbridge::quote::OptionStandardAttr,
    [Unknown, Normal, Old]
);

impl_java_enum!(
    "com/longbridge/quote/WarrantType",
    longbridge::quote::WarrantType,
    [Unknown, Call, Put, Bull, Bear, Inline]
);

impl_java_enum!(
    "com/longbridge/quote/Period",
    longbridge::quote::Period,
    [
        #[java(remote = "UnknownPeriod")]
        Unknown,
        #[java(remote = "OneMinute")]
        Min_1,
        #[java(remote = "TwoMinute")]
        Min_2,
        #[java(remote = "ThreeMinute")]
        Min_3,
        #[java(remote = "FiveMinute")]
        Min_5,
        #[java(remote = "TenMinute")]
        Min_10,
        #[java(remote = "FifteenMinute")]
        Min_15,
        #[java(remote = "TwentyMinute")]
        Min_20,
        #[java(remote = "ThirtyMinute")]
        Min_30,
        #[java(remote = "FortyFiveMinute")]
        Min_45,
        #[java(remote = "SixtyMinute")]
        Min_60,
        #[java(remote = "TwoHour")]
        Min_120,
        #[java(remote = "ThreeHour")]
        Min_180,
        #[java(remote = "FourHour")]
        Min_240,
        Day,
        Week,
        Month,
        #[java(remote = "Quarter")]
        Quarter,
        Year,
    ]
);

impl_java_enum!(
    "com/longbridge/quote/AdjustType",
    longbridge::quote::AdjustType,
    [NoAdjust, ForwardAdjust]
);

impl_java_enum!(
    "com/longbridge/quote/SecurityBoard",
    longbridge::quote::SecurityBoard,
    [
        Unknown,
        USMain,
        USPink,
        USDJI,
        USNSDQ,
        USSector,
        USOption,
        USOptionS,
        HKEquity,
        HKPreIPO,
        HKWarrant,
        HKHS,
        HKSector,
        SHMainConnect,
        SHMainNonConnect,
        SHSTAR,
        CNIX,
        CNSector,
        SZMainConnect,
        SZMainNonConnect,
        SZGEMConnect,
        SZGEMNonConnect,
        SGMain,
        STI,
        SGSector,
        SPXIndex,
        VIXIndex,
    ]
);

impl_java_enum!(
    "com/longbridge/quote/SecuritiesUpdateMode",
    longbridge::quote::SecuritiesUpdateMode,
    [Add, Remove, Replace]
);

impl_java_enum!(
    "com/longbridge/quote/PinnedMode",
    longbridge::quote::PinnedMode,
    [Add, Remove]
);

impl_java_enum!(
    "com/longbridge/quote/CalcIndex",
    longbridge::quote::CalcIndex,
    [
        LastDone,
        ChangeValue,
        ChangeRate,
        Volume,
        Turnover,
        YtdChangeRate,
        TurnoverRate,
        TotalMarketValue,
        CapitalFlow,
        Amplitude,
        VolumeRatio,
        PeTtmRatio,
        PbRatio,
        DividendRatioTtm,
        FiveDayChangeRate,
        TenDayChangeRate,
        HalfYearChangeRate,
        FiveMinutesChangeRate,
        ExpiryDate,
        StrikePrice,
        UpperStrikePrice,
        LowerStrikePrice,
        OutstandingQty,
        OutstandingRatio,
        Premium,
        ItmOtm,
        ImpliedVolatility,
        WarrantDelta,
        CallPrice,
        ToCallPrice,
        EffectiveLeverage,
        LeverageRatio,
        ConversionRatio,
        BalancePoint,
        OpenInterest,
        Delta,
        Gamma,
        Theta,
        Vega,
        Rho,
    ]
);

impl_java_enum!(
    "com/longbridge/quote/WarrantStatus",
    longbridge::quote::WarrantStatus,
    [Unknown, Suspend, PrepareList, Normal]
);

impl_java_enum!(
    "com/longbridge/quote/SortOrderType",
    longbridge::quote::SortOrderType,
    [Ascending, Descending]
);

impl_java_enum!(
    "com/longbridge/quote/WarrantSortBy",
    longbridge::quote::WarrantSortBy,
    [
        LastDone,
        ChangeRate,
        ChangeValue,
        Volume,
        Turnover,
        ExpiryDate,
        StrikePrice,
        UpperStrikePrice,
        LowerStrikePrice,
        OutstandingQuantity,
        OutstandingRatio,
        Premium,
        ItmOtm,
        ImpliedVolatility,
        Delta,
        CallPrice,
        ToCallPrice,
        EffectiveLeverage,
        LeverageRatio,
        ConversionRatio,
        BalancePoint,
        Status,
    ]
);

impl_java_enum!(
    "com/longbridge/quote/FilterWarrantExpiryDate",
    longbridge::quote::FilterWarrantExpiryDate,
    [LT_3, Between_3_6, Between_6_12, GT_12]
);

impl_java_enum!(
    "com/longbridge/quote/FilterWarrantInOutBoundsType",
    longbridge::quote::FilterWarrantInOutBoundsType,
    [In, Out]
);

impl_java_enum!(
    "com/longbridge/quote/SecurityListCategory",
    longbridge::quote::SecurityListCategory,
    [Overnight]
);

impl_java_enum!(
    "com/longbridge/quote/TradeSessions",
    longbridge::quote::TradeSessions,
    [Intraday, All]
);

impl_java_enum!(
    "com/longbridge/quote/Granularity",
    longbridge::quote::Granularity,
    [Unknown, Daily, Weekly, Monthly]
);

impl_java_enum!(
    "com/longbridge/trade/OrderSide",
    longbridge::trade::OrderSide,
    [Unknown, Buy, Sell]
);

impl_java_enum!(
    "com/longbridge/trade/OrderType",
    longbridge::trade::OrderType,
    [
        Unknown, LO, ELO, MO, AO, ALO, ODD, LIT, MIT, TSLPAMT, TSLPPCT, TSMAMT, TSMPCT, SLO
    ]
);

impl_java_enum!(
    "com/longbridge/trade/OrderStatus",
    longbridge::trade::OrderStatus,
    [
        Unknown,
        NotReported,
        ReplacedNotReported,
        ProtectedNotReported,
        VarietiesNotReported,
        Filled,
        WaitToNew,
        New,
        WaitToReplace,
        PendingReplace,
        Replaced,
        PartialFilled,
        WaitToCancel,
        PendingCancel,
        Rejected,
        Canceled,
        Expired,
        PartialWithdrawal,
        DelayedNotReported,
    ]
);

impl_java_enum!(
    "com/longbridge/trade/OrderTag",
    longbridge::trade::OrderTag,
    [Unknown, Normal, LongTerm, Grey,]
);

impl_java_enum!(
    "com/longbridge/trade/TriggerStatus",
    longbridge::trade::TriggerStatus,
    [Unknown, Deactive, Active, Released]
);

impl_java_enum!(
    "com/longbridge/trade/TopicType",
    longbridge::trade::TopicType,
    [Private]
);

impl_java_enum!(
    "com/longbridge/trade/TimeInForceType",
    longbridge::trade::TimeInForceType,
    [Unknown, Day, GoodTilCanceled, GoodTilDate]
);

impl_java_enum!(
    "com/longbridge/trade/OutsideRTH",
    longbridge::trade::OutsideRTH,
    [
        Unknown,
        RTHOnly,
        AnyTime,
        Overnight,
        OptionPreMarket,
        PreMarketAndOvernight
    ]
);

impl_java_enum!(
    "com/longbridge/trade/BalanceType",
    longbridge::trade::BalanceType,
    [Unknown, Cash, Stock, Fund]
);

impl_java_enum!(
    "com/longbridge/trade/CashFlowDirection",
    longbridge::trade::CashFlowDirection,
    [Unknown, Out, In]
);

impl_java_enum!(
    "com/longbridge/trade/CommissionFreeStatus",
    longbridge::trade::CommissionFreeStatus,
    [Unknown, None, Calculated, Pending, Ready]
);

impl_java_enum!(
    "com/longbridge/trade/DeductionStatus",
    longbridge::trade::DeductionStatus,
    [Unknown, None, NoData, Pending, Done]
);

impl_java_enum!(
    "com/longbridge/trade/ChargeCategoryCode",
    longbridge::trade::ChargeCategoryCode,
    [Unknown, Broker, Third]
);

impl_java_enum!(
    "com/longbridge/trade/AttachedOrderType",
    longbridge::trade::AttachedOrderType,
    [
        #[java(remote = Unknown)]
        UNKNOWN,
        #[java(remote = ProfitTaker)]
        PROFIT_TAKER,
        #[java(remote = StopLoss)]
        STOP_LOSS,
        #[java(remote = Bracket)]
        BRACKET,
    ]
);

impl_java_enum!(
    "com/longbridge/trade/MultiLegStrategy",
    longbridge::trade::MultiLegStrategy,
    [
        Unknown,
        CoveredCall,
        CoveredPut,
        VerticalCallSpread,
        VerticalPutSpread,
        Collar,
        Straddle,
        Strangle,
        CalendarCallSpread,
        CalendarPutSpread
    ]
);

impl_java_enum!(
    "com/longbridge/trade/MultiLegPosition",
    longbridge::trade::MultiLegPosition,
    [Unknown, Long, Short]
);

impl_java_enum!(
    "com/longbridge/trade/ContractDirection",
    longbridge::trade::ContractDirection,
    [Unknown, Call, Put]
);

impl_java_enum!(
    "com/longbridge/alert/AlertCondition",
    longbridge::alert::types::AlertCondition,
    [PriceRise, PriceFall, PercentRise, PercentFall]
);
impl_java_enum!(
    "com/longbridge/alert/AlertFrequency",
    longbridge::alert::types::AlertFrequency,
    [Daily, EveryTime, Once]
);
impl_java_enum!(
    "com/longbridge/dca/DCAFrequency",
    longbridge::dca::types::DCAFrequency,
    [Daily, Weekly, Fortnightly, Monthly]
);
impl_java_enum!(
    "com/longbridge/dca/DCAStatus",
    longbridge::dca::types::DCAStatus,
    [Active, Suspended, Finished]
);
impl_java_enum!(
    "com/longbridge/calendar/CalendarCategory",
    longbridge::calendar::types::CalendarCategory,
    [
        Report, Dividend, Split, Ipo, MacroData, Closed, Meeting, Merge
    ]
);
impl_java_enum!(
    "com/longbridge/calendar/CalendarPageDirection",
    longbridge::calendar::types::CalendarPageDirection,
    [Later, Earlier]
);
impl_java_enum!(
    "com/longbridge/fundamental/FinancialReportKind",
    longbridge::fundamental::types::FinancialReportKind,
    [IncomeStatement, BalanceSheet, CashFlow, All]
);
impl_java_enum!(
    "com/longbridge/fundamental/FinancialStatementKind",
    longbridge::fundamental::types::FinancialStatementKind,
    [IncomeStatement, BalanceSheet, CashFlow]
);
impl_java_enum!(
    "com/longbridge/fundamental/IndustryRankIndicator",
    longbridge::fundamental::types::IndustryRankIndicator,
    [
        LeadingGainer,
        TodayTrend,
        Popularity,
        MarketCap,
        Revenue,
        RevenueGrowth,
        NetProfit,
        NetProfitGrowth
    ]
);
impl_java_enum!(
    "com/longbridge/fundamental/IndustryRankSortType",
    longbridge::fundamental::types::IndustryRankSortType,
    [Single, Multi]
);
impl_java_enum!(
    "com/longbridge/fundamental/FinancialReportPeriod",
    longbridge::fundamental::types::FinancialReportPeriod,
    [Annual, SemiAnnual, Q1, Q2, Q3, QuarterlyFull, ThreeQ]
);
impl_java_enum!(
    "com/longbridge/market/BrokerHoldingPeriod",
    longbridge::market::types::BrokerHoldingPeriod,
    [Rct1, Rct5, Rct20, Rct60]
);
impl_java_enum!(
    "com/longbridge/market/AhPremiumPeriod",
    longbridge::market::types::AhPremiumPeriod,
    [Min1, Min5, Min15, Min30, Min60, Day, Week, Month, Year]
);
impl_java_enum!(
    "com/longbridge/portfolio/FlowDirection",
    longbridge::portfolio::types::FlowDirection,
    [Unknown, Buy, Sell]
);
impl_java_enum!(
    "com/longbridge/portfolio/AssetType",
    longbridge::portfolio::types::AssetType,
    [Unknown, Stock, Fund, Crypto]
);
impl_java_enum!(
    "com/longbridge/fundamental/InstitutionRecommend",
    longbridge::fundamental::types::InstitutionRecommend,
    [
        Unknown,
        StrongBuy,
        Buy,
        Hold,
        Sell,
        StrongSell,
        Underperform,
        NoOpinion
    ]
);
impl_java_enum!(
    "com/longbridge/agent/ConversationStatus",
    longbridge::agent::ConversationStatus,
    [Succeeded, Interrupted, Failed, Stopped]
);

// `TriggerPriceType` carries a catch-all `Unknown(i32)` data variant that the
// unit-variant `impl_java_enum!` macro cannot express, so bridge it by hand.
// The Java side is a plain enum, so an unknown wire value maps to `Unknown` and
// back to `Unknown(0)`.
#[allow(non_upper_case_globals)]
static com_longbridge_grid_TriggerPriceType: std::sync::OnceLock<jni::objects::GlobalRef> =
    std::sync::OnceLock::new();

impl ClassLoader for longbridge::grid::TriggerPriceType {
    fn init(env: &mut JNIEnv) {
        let cls = jni::descriptors::Desc::<jni::objects::JClass>::lookup(
            "com/longbridge/grid/TriggerPriceType",
            env,
        )
        .expect("com/longbridge/grid/TriggerPriceType");
        let _ = com_longbridge_grid_TriggerPriceType.set(env.new_global_ref(&*cls).unwrap());
    }

    fn class_ref() -> jni::objects::GlobalRef {
        com_longbridge_grid_TriggerPriceType.get().cloned().unwrap()
    }
}

impl JSignature for longbridge::grid::TriggerPriceType {
    #[inline]
    fn signature() -> Cow<'static, str> {
        "Lcom/longbridge/grid/TriggerPriceType;".into()
    }
}

impl FromJValue for longbridge::grid::TriggerPriceType {
    fn from_jvalue(env: &mut JNIEnv, value: JValueOwned) -> Result<Self> {
        use longbridge::grid::TriggerPriceType;

        let cls = <Self as ClassLoader>::class_ref();
        let value = value.l()?;
        if value.is_null() {
            crate::error::throw_illegal_argument(
                env,
                "argument of enum type com/longbridge/grid/TriggerPriceType must not be null",
            );
            return Err(jni::errors::Error::JavaException);
        }
        for (name, variant) in [
            ("Spread", TriggerPriceType::Spread),
            ("Percent", TriggerPriceType::Percent),
            ("Unknown", TriggerPriceType::Unknown(0)),
        ] {
            let r = env
                .get_static_field(&cls, name, "Lcom/longbridge/grid/TriggerPriceType;")?
                .l()?;
            if env.is_same_object(&value, r)? {
                return Ok(variant);
            }
        }
        crate::error::throw_illegal_argument(
            env,
            "unrecognized enum value for com/longbridge/grid/TriggerPriceType",
        );
        Err(jni::errors::Error::JavaException)
    }
}

impl IntoJValue for longbridge::grid::TriggerPriceType {
    fn into_jvalue<'a>(self, env: &mut JNIEnv<'a>) -> Result<JValueOwned<'a>> {
        use longbridge::grid::TriggerPriceType;

        let cls = <Self as ClassLoader>::class_ref();
        let name = match self {
            TriggerPriceType::Spread => "Spread",
            TriggerPriceType::Percent => "Percent",
            TriggerPriceType::Unknown(_) => "Unknown",
        };
        env.get_static_field(&cls, name, "Lcom/longbridge/grid/TriggerPriceType;")
    }
}

// `GridLimitEvent` carries a catch-all `Unknown(i32)` data variant that the
// unit-variant `impl_java_enum!` macro cannot express, so bridge it by hand.
// The Java side is a plain enum, so an unknown wire value maps to `Unknown` and
// back to `Unknown(0)`.
#[allow(non_upper_case_globals)]
static com_longbridge_grid_GridLimitEvent: std::sync::OnceLock<jni::objects::GlobalRef> =
    std::sync::OnceLock::new();

impl ClassLoader for longbridge::grid::GridLimitEvent {
    fn init(env: &mut JNIEnv) {
        let cls = jni::descriptors::Desc::<jni::objects::JClass>::lookup(
            "com/longbridge/grid/GridLimitEvent",
            env,
        )
        .expect("com/longbridge/grid/GridLimitEvent");
        let _ = com_longbridge_grid_GridLimitEvent.set(env.new_global_ref(&*cls).unwrap());
    }

    fn class_ref() -> jni::objects::GlobalRef {
        com_longbridge_grid_GridLimitEvent.get().cloned().unwrap()
    }
}

impl JSignature for longbridge::grid::GridLimitEvent {
    #[inline]
    fn signature() -> Cow<'static, str> {
        "Lcom/longbridge/grid/GridLimitEvent;".into()
    }
}

impl FromJValue for longbridge::grid::GridLimitEvent {
    fn from_jvalue(env: &mut JNIEnv, value: JValueOwned) -> Result<Self> {
        use longbridge::grid::GridLimitEvent;

        let cls = <Self as ClassLoader>::class_ref();
        let value = value.l()?;
        if value.is_null() {
            crate::error::throw_illegal_argument(
                env,
                "argument of enum type com/longbridge/grid/GridLimitEvent must not be null",
            );
            return Err(jni::errors::Error::JavaException);
        }
        for (name, variant) in [
            ("Ignore", GridLimitEvent::Ignore),
            ("CloseAtLast", GridLimitEvent::CloseAtLast),
            ("Unknown", GridLimitEvent::Unknown(0)),
        ] {
            let r = env
                .get_static_field(&cls, name, "Lcom/longbridge/grid/GridLimitEvent;")?
                .l()?;
            if env.is_same_object(&value, r)? {
                return Ok(variant);
            }
        }
        crate::error::throw_illegal_argument(
            env,
            "unrecognized enum value for com/longbridge/grid/GridLimitEvent",
        );
        Err(jni::errors::Error::JavaException)
    }
}

impl IntoJValue for longbridge::grid::GridLimitEvent {
    fn into_jvalue<'a>(self, env: &mut JNIEnv<'a>) -> Result<JValueOwned<'a>> {
        use longbridge::grid::GridLimitEvent;

        let cls = <Self as ClassLoader>::class_ref();
        let name = match self {
            GridLimitEvent::Ignore => "Ignore",
            GridLimitEvent::CloseAtLast => "CloseAtLast",
            GridLimitEvent::Unknown(_) => "Unknown",
        };
        env.get_static_field(&cls, name, "Lcom/longbridge/grid/GridLimitEvent;")
    }
}

// `GridTimeInForce` carries a catch-all `Unknown(i32)` data variant that the
// unit-variant `impl_java_enum!` macro cannot express, so bridge it by hand.
// The Java side is a plain enum, so an unknown wire value maps to `Unknown` and
// back to `Unknown(0)`.
#[allow(non_upper_case_globals)]
static com_longbridge_grid_GridTimeInForce: std::sync::OnceLock<jni::objects::GlobalRef> =
    std::sync::OnceLock::new();

impl ClassLoader for longbridge::grid::GridTimeInForce {
    fn init(env: &mut JNIEnv) {
        let cls = jni::descriptors::Desc::<jni::objects::JClass>::lookup(
            "com/longbridge/grid/GridTimeInForce",
            env,
        )
        .expect("com/longbridge/grid/GridTimeInForce");
        let _ = com_longbridge_grid_GridTimeInForce.set(env.new_global_ref(&*cls).unwrap());
    }

    fn class_ref() -> jni::objects::GlobalRef {
        com_longbridge_grid_GridTimeInForce.get().cloned().unwrap()
    }
}

impl JSignature for longbridge::grid::GridTimeInForce {
    #[inline]
    fn signature() -> Cow<'static, str> {
        "Lcom/longbridge/grid/GridTimeInForce;".into()
    }
}

impl FromJValue for longbridge::grid::GridTimeInForce {
    fn from_jvalue(env: &mut JNIEnv, value: JValueOwned) -> Result<Self> {
        use longbridge::grid::GridTimeInForce;

        let cls = <Self as ClassLoader>::class_ref();
        let value = value.l()?;
        if value.is_null() {
            crate::error::throw_illegal_argument(
                env,
                "argument of enum type com/longbridge/grid/GridTimeInForce must not be null",
            );
            return Err(jni::errors::Error::JavaException);
        }
        for (name, variant) in [
            ("Day", GridTimeInForce::Day),
            ("GoodTilCanceled", GridTimeInForce::GoodTilCanceled),
            ("GoodTilDate", GridTimeInForce::GoodTilDate),
            ("Unknown", GridTimeInForce::Unknown(0)),
        ] {
            let r = env
                .get_static_field(&cls, name, "Lcom/longbridge/grid/GridTimeInForce;")?
                .l()?;
            if env.is_same_object(&value, r)? {
                return Ok(variant);
            }
        }
        crate::error::throw_illegal_argument(
            env,
            "unrecognized enum value for com/longbridge/grid/GridTimeInForce",
        );
        Err(jni::errors::Error::JavaException)
    }
}

impl IntoJValue for longbridge::grid::GridTimeInForce {
    fn into_jvalue<'a>(self, env: &mut JNIEnv<'a>) -> Result<JValueOwned<'a>> {
        use longbridge::grid::GridTimeInForce;

        let cls = <Self as ClassLoader>::class_ref();
        let name = match self {
            GridTimeInForce::Day => "Day",
            GridTimeInForce::GoodTilCanceled => "GoodTilCanceled",
            GridTimeInForce::GoodTilDate => "GoodTilDate",
            GridTimeInForce::Unknown(_) => "Unknown",
        };
        env.get_static_field(&cls, name, "Lcom/longbridge/grid/GridTimeInForce;")
    }
}

impl_java_enum!(
    "com/longbridge/asset/BankCardStatus",
    longbridge::asset::BankCardStatus,
    [Unknown, Unverified, UnderReview, Verified]
);

impl_java_enum!(
    "com/longbridge/asset/BankCardWitnessState",
    longbridge::asset::BankCardWitnessState,
    [Unknown, NotRequired, Pending, Witnessed]
);

impl_java_enum!(
    "com/longbridge/asset/BankCardBindState",
    longbridge::asset::BankCardBindState,
    [Unknown, Binding, Bound, Failed]
);

impl_java_enum!(
    "com/longbridge/asset/AuthorizationStatus",
    longbridge::asset::AuthorizationStatus,
    [Unknown, Unauthorized, Authorized, Authorizing, Failed]
);

impl_java_enum!(
    "com/longbridge/asset/StockTransferInState",
    longbridge::asset::StockTransferInState,
    [
        Unknown,
        Submitted,
        Cancelled,
        Completed,
        Processing,
        PartiallyCompleted,
        Failed
    ]
);

impl_java_enum!(
    "com/longbridge/asset/StockTransferOutState",
    longbridge::asset::StockTransferOutState,
    [
        Unknown,
        Submitted,
        Processing,
        Executing,
        Completed,
        Cancelled,
        PartiallyCompleted,
        Failed,
        Rejected
    ]
);

impl_java_enum!(
    "com/longbridge/asset/TransferStockState",
    longbridge::asset::TransferStockState,
    [Unknown, Processing, Succeeded, Failed]
);

impl_java_enum!(
    "com/longbridge/asset/RewardType",
    longbridge::asset::RewardType,
    [Unknown, Cash, Gift, Coupon, Task]
);

impl_java_enum!(
    "com/longbridge/asset/RewardDetailKind",
    longbridge::asset::RewardDetailKind,
    [None, Cash, Card, Prize]
);

impl_java_enum!(
    "com/longbridge/asset/RewardStatus",
    longbridge::asset::RewardStatus,
    [
        Unknown,
        Upcoming,
        Cancelled,
        ExitedActivity,
        Unclaimed,
        Issuing,
        Issued,
        Failed,
        Exchanged,
        Expired,
        Refunded
    ]
);

impl_java_enum!(
    "com/longbridge/asset/RewardDeliverStatus",
    longbridge::asset::RewardDeliverStatus,
    [
        Unknown,
        NotActivated,
        ActivatedOrShipping,
        Consumed,
        EVoucherActivating,
        EVoucherExpired,
        EVoucherInvalid,
        AddressMissing,
        AddressFilled,
        Shipping
    ]
);

impl_java_enum!(
    "com/longbridge/asset/CouponTargetType",
    longbridge::asset::CouponTargetType,
    [Unknown, Stock, UsOption, HkWarrant, Etf, Lof]
);

impl_java_enum!(
    "com/longbridge/asset/IpoCouponTargetType",
    longbridge::asset::IpoCouponTargetType,
    [Unknown, Financing, Cash]
);

impl_java_enum!(
    "com/longbridge/asset/CommissionUnlimitedType",
    longbridge::asset::CommissionUnlimitedType,
    [
        Unknown,
        Proportionate,
        Full,
        Lifetime,
        ByAmountPer,
        ByRatePer
    ]
);

impl_java_enum!(
    "com/longbridge/asset/QuoteInvestorType",
    longbridge::asset::QuoteInvestorType,
    [Unknown, Any, NonProfessional, Professional]
);

impl_java_enum!(
    "com/longbridge/asset/CouponStatus",
    longbridge::asset::CouponStatus,
    [Unknown, Unused, Used, Expired, Redeeming, InUse, Processing]
);

impl_java_enum!(
    "com/longbridge/asset/DepositState",
    longbridge::asset::DepositState,
    [
        Unknown,
        Processing,
        Credited,
        Failed,
        Cancelled,
        Invalidated,
        Rejected
    ]
);

impl_java_enum!(
    "com/longbridge/asset/WithdrawalState",
    longbridge::asset::WithdrawalState,
    [
        Unknown,
        Submitted,
        Processing,
        Rejected,
        Cancelled,
        Remitted,
        Failed,
        Refunded,
        ApprovedAwaitingPayout,
        LargeAmountReview,
        ChangePendingApproval,
        DeletionPendingApproval,
        Deleted,
        RejectionPendingApproval,
        AwaitingConfirmation
    ]
);

impl_java_enum!(
    "com/longbridge/asset/CouponOrderType",
    longbridge::asset::CouponOrderType,
    [Locked, Settled]
);
