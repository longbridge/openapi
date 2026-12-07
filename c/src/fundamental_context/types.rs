use std::os::raw::c_char;

use longbridge::fundamental::types::*;

use crate::{
    fundamental_context::enum_types::{CElementType, CInstitutionRecommend},
    types::{COption, CString, CVec, ToFFI},
};

// ── Helper macro for all-string structs ──────────────────────────
// Each string field: String → CString (owned), *const c_char (FFI)

// ── DividendList ──────────────────────────────────────────────────

/// A single dividend event for a security (C-facing FFI type).
#[repr(C)]
pub struct CDividendItem {
    /// Security symbol (e.g. `"700.HK"`).
    pub symbol: *const c_char,
    /// Unique identifier for the dividend event.
    pub id: *const c_char,
    /// Human-readable description of the dividend.
    pub desc: *const c_char,
    /// Record date ("YYYY-MM-DD").
    pub record_date: *const c_char,
    /// Ex-dividend date ("YYYY-MM-DD").
    pub ex_date: *const c_char,
    /// Payment date ("YYYY-MM-DD").
    pub payment_date: *const c_char,
}

pub(crate) struct CDividendItemOwned {
    symbol: CString,
    id: CString,
    desc: CString,
    record_date: CString,
    ex_date: CString,
    payment_date: CString,
}

impl From<DividendItem> for CDividendItemOwned {
    fn from(v: DividendItem) -> Self {
        Self {
            symbol: v.symbol.into(),
            id: v.id.into(),
            desc: v.desc.into(),
            record_date: v.record_date.into(),
            ex_date: v.ex_date.into(),
            payment_date: v.payment_date.into(),
        }
    }
}

impl ToFFI for CDividendItemOwned {
    type FFIType = CDividendItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CDividendItem {
            symbol: self.symbol.to_ffi_type(),
            id: self.id.to_ffi_type(),
            desc: self.desc.to_ffi_type(),
            record_date: self.record_date.to_ffi_type(),
            ex_date: self.ex_date.to_ffi_type(),
            payment_date: self.payment_date.to_ffi_type(),
        }
    }
}

/// List of dividend items for a security (C-facing FFI type).
#[repr(C)]
pub struct CDividendList {
    /// Pointer to the array of dividend items.
    pub list: *const CDividendItem,
    /// Number of items in the array.
    pub num_list: usize,
}

pub(crate) struct CDividendListOwned {
    list: CVec<CDividendItemOwned>,
}

impl From<DividendList> for CDividendListOwned {
    fn from(v: DividendList) -> Self {
        Self {
            list: v.list.into(),
        }
    }
}

impl ToFFI for CDividendListOwned {
    type FFIType = CDividendList;
    fn to_ffi_type(&self) -> Self::FFIType {
        CDividendList {
            list: self.list.to_ffi_type(),
            num_list: self.list.len(),
        }
    }
}

// ── InstitutionRating ─────────────────────────────────────────────

/// Aggregated institutional rating opinion counts over a date range (C-facing
/// FFI type).
#[repr(C)]
pub struct CRatingEvaluate {
    /// Number of "buy" ratings.
    pub buy: i32,
    /// Number of "outperform" ratings.
    pub over: i32,
    /// Number of "hold" ratings.
    pub hold: i32,
    /// Number of "underperform" ratings.
    pub under: i32,
    /// Number of "sell" ratings.
    pub sell: i32,
    /// Number of "no opinion" ratings.
    pub no_opinion: i32,
    /// Total number of ratings.
    pub total: i32,
    /// Start date of the evaluation period ("YYYY-MM-DD").
    pub start_date: *const c_char,
    /// End date of the evaluation period ("YYYY-MM-DD").
    pub end_date: *const c_char,
}

pub(crate) struct CRatingEvaluateOwned {
    buy: i32,
    over: i32,
    hold: i32,
    under: i32,
    sell: i32,
    no_opinion: i32,
    total: i32,
    start_date: CString,
    end_date: CString,
}

impl From<RatingEvaluate> for CRatingEvaluateOwned {
    fn from(v: RatingEvaluate) -> Self {
        Self {
            buy: v.buy,
            over: v.over,
            hold: v.hold,
            under: v.under,
            sell: v.sell,
            no_opinion: v.no_opinion,
            total: v.total,
            start_date: v.start_date.into(),
            end_date: v.end_date.into(),
        }
    }
}

impl ToFFI for CRatingEvaluateOwned {
    type FFIType = CRatingEvaluate;
    fn to_ffi_type(&self) -> Self::FFIType {
        CRatingEvaluate {
            buy: self.buy,
            over: self.over,
            hold: self.hold,
            under: self.under,
            sell: self.sell,
            no_opinion: self.no_opinion,
            total: self.total,
            start_date: self.start_date.to_ffi_type(),
            end_date: self.end_date.to_ffi_type(),
        }
    }
}

/// Institutional price-target range over a date period (C-facing FFI type).
#[repr(C)]
pub struct CRatingTarget {
    /// Highest analyst price target in the period.
    pub highest_price: *const c_char,
    /// Lowest analyst price target in the period.
    pub lowest_price: *const c_char,
    /// Previous closing price at the start of the period.
    pub prev_close: *const c_char,
    /// Start date of the target period ("YYYY-MM-DD").
    pub start_date: *const c_char,
    /// End date of the target period ("YYYY-MM-DD").
    pub end_date: *const c_char,
}

pub(crate) struct CRatingTargetOwned {
    highest_price: CString,
    lowest_price: CString,
    prev_close: CString,
    start_date: CString,
    end_date: CString,
}

impl From<RatingTarget> for CRatingTargetOwned {
    fn from(v: RatingTarget) -> Self {
        Self {
            highest_price: v
                .highest_price
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            lowest_price: v
                .lowest_price
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            prev_close: v
                .prev_close
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            start_date: v.start_date.into(),
            end_date: v.end_date.into(),
        }
    }
}

impl ToFFI for CRatingTargetOwned {
    type FFIType = CRatingTarget;
    fn to_ffi_type(&self) -> Self::FFIType {
        CRatingTarget {
            highest_price: self.highest_price.to_ffi_type(),
            lowest_price: self.lowest_price.to_ffi_type(),
            prev_close: self.prev_close.to_ffi_type(),
            start_date: self.start_date.to_ffi_type(),
            end_date: self.end_date.to_ffi_type(),
        }
    }
}

/// Summary of rating opinion counts on a specific date (C-facing FFI type).
#[repr(C)]
pub struct CRatingSummaryEvaluate {
    /// Number of "buy" ratings.
    pub buy: i32,
    /// Date of the rating summary ("YYYY-MM-DD").
    pub date: *const c_char,
    /// Number of "hold" ratings.
    pub hold: i32,
    /// Number of "sell" ratings.
    pub sell: i32,
    /// Number of "strong buy" ratings.
    pub strong_buy: i32,
    /// Number of "underperform" ratings.
    pub under: i32,
}

pub(crate) struct CRatingSummaryEvaluateOwned {
    buy: i32,
    date: CString,
    hold: i32,
    sell: i32,
    strong_buy: i32,
    under: i32,
}

impl From<RatingSummaryEvaluate> for CRatingSummaryEvaluateOwned {
    fn from(v: RatingSummaryEvaluate) -> Self {
        Self {
            buy: v.buy,
            date: v.date.into(),
            hold: v.hold,
            sell: v.sell,
            strong_buy: v.strong_buy,
            under: v.under,
        }
    }
}

impl ToFFI for CRatingSummaryEvaluateOwned {
    type FFIType = CRatingSummaryEvaluate;
    fn to_ffi_type(&self) -> Self::FFIType {
        CRatingSummaryEvaluate {
            buy: self.buy,
            date: self.date.to_ffi_type(),
            hold: self.hold,
            sell: self.sell,
            strong_buy: self.strong_buy,
            under: self.under,
        }
    }
}

/// Latest institutional rating data including evaluate counts, price targets,
/// and industry context (C-facing FFI type).
#[repr(C)]
pub struct CInstitutionRatingLatest {
    /// Aggregated opinion counts for the current period.
    pub evaluate: CRatingEvaluate,
    /// Consensus price target range for the current period.
    pub target: CRatingTarget,
    /// Industry identifier.
    pub industry_id: i64,
    /// Industry name.
    pub industry_name: *const c_char,
    /// Rank of the security within its industry by rating.
    pub industry_rank: i32,
    /// Total number of securities in the industry.
    pub industry_total: i32,
    /// Mean rating score for the industry.
    pub industry_mean: i32,
    /// Median rating score for the industry.
    pub industry_median: i32,
}

pub(crate) struct CInstitutionRatingLatestOwned {
    evaluate: CRatingEvaluateOwned,
    target: CRatingTargetOwned,
    industry_id: i64,
    industry_name: CString,
    industry_rank: i32,
    industry_total: i32,
    industry_mean: i32,
    industry_median: i32,
}

impl From<InstitutionRatingLatest> for CInstitutionRatingLatestOwned {
    fn from(v: InstitutionRatingLatest) -> Self {
        Self {
            evaluate: v.evaluate.into(),
            target: v.target.into(),
            industry_id: v.industry_id,
            industry_name: v.industry_name.into(),
            industry_rank: v.industry_rank,
            industry_total: v.industry_total,
            industry_mean: v.industry_mean,
            industry_median: v.industry_median,
        }
    }
}

impl ToFFI for CInstitutionRatingLatestOwned {
    type FFIType = CInstitutionRatingLatest;
    fn to_ffi_type(&self) -> Self::FFIType {
        CInstitutionRatingLatest {
            evaluate: self.evaluate.to_ffi_type(),
            target: self.target.to_ffi_type(),
            industry_id: self.industry_id,
            industry_name: self.industry_name.to_ffi_type(),
            industry_rank: self.industry_rank,
            industry_total: self.industry_total,
            industry_mean: self.industry_mean,
            industry_median: self.industry_median,
        }
    }
}

/// Summary of the latest institutional rating for a security (C-facing FFI
/// type).
#[repr(C)]
pub struct CInstitutionRatingSummary {
    /// Currency symbol used for price targets (e.g. `"HKD"`).
    pub ccy_symbol: *const c_char,
    /// Price change since the previous rating cycle.
    pub change: *const c_char,
    /// Aggregated opinion counts on the summary date.
    pub evaluate: CRatingSummaryEvaluate,
    /// Consensus recommendation.
    pub recommend: CInstitutionRecommend,
    /// Consensus price target value.
    pub target: *const c_char,
    /// Timestamp of the last update.
    pub updated_at: *const c_char,
}

pub(crate) struct CInstitutionRatingSummaryOwned {
    ccy_symbol: CString,
    change: CString,
    evaluate: CRatingSummaryEvaluateOwned,
    recommend: CInstitutionRecommend,
    target: CString,
    updated_at: CString,
}

impl From<InstitutionRatingSummary> for CInstitutionRatingSummaryOwned {
    fn from(v: InstitutionRatingSummary) -> Self {
        Self {
            ccy_symbol: v.ccy_symbol.into(),
            change: v.change.map(|d| d.to_string()).unwrap_or_default().into(),
            evaluate: v.evaluate.into(),
            recommend: v.recommend.into(),
            target: v.target.map(|d| d.to_string()).unwrap_or_default().into(),
            updated_at: v.updated_at.into(),
        }
    }
}

impl ToFFI for CInstitutionRatingSummaryOwned {
    type FFIType = CInstitutionRatingSummary;
    fn to_ffi_type(&self) -> Self::FFIType {
        CInstitutionRatingSummary {
            ccy_symbol: self.ccy_symbol.to_ffi_type(),
            change: self.change.to_ffi_type(),
            evaluate: self.evaluate.to_ffi_type(),
            recommend: self.recommend,
            target: self.target.to_ffi_type(),
            updated_at: self.updated_at.to_ffi_type(),
        }
    }
}

/// Full institutional rating for a security, combining latest details and a
/// summary (C-facing FFI type).
#[repr(C)]
pub struct CInstitutionRating {
    /// Most recent detailed rating data.
    pub latest: CInstitutionRatingLatest,
    /// High-level summary of the rating.
    pub summary: CInstitutionRatingSummary,
}

pub(crate) struct CInstitutionRatingOwned {
    latest: CInstitutionRatingLatestOwned,
    summary: CInstitutionRatingSummaryOwned,
}

impl From<InstitutionRating> for CInstitutionRatingOwned {
    fn from(v: InstitutionRating) -> Self {
        Self {
            latest: v.latest.into(),
            summary: v.summary.into(),
        }
    }
}

impl ToFFI for CInstitutionRatingOwned {
    type FFIType = CInstitutionRating;
    fn to_ffi_type(&self) -> Self::FFIType {
        CInstitutionRating {
            latest: self.latest.to_ffi_type(),
            summary: self.summary.to_ffi_type(),
        }
    }
}

// ── InstitutionRatingDetail ───────────────────────────────────────

/// A single data point in the historical evaluate series for institution rating
/// detail (C-facing FFI type).
#[repr(C)]
pub struct CInstitutionRatingDetailEvaluateItem {
    /// Number of "buy" ratings on this date.
    pub buy: i32,
    /// Date of this evaluate snapshot ("YYYY-MM-DD").
    pub date: *const c_char,
    /// Number of "hold" ratings on this date.
    pub hold: i32,
    /// Number of "sell" ratings on this date.
    pub sell: i32,
    /// Number of "strong buy" / "outperform" ratings on this date.
    pub strong_buy: i32,
    /// Number of "no opinion" ratings on this date.
    pub no_opinion: i32,
    /// Number of "underperform" ratings on this date.
    pub under: i32,
}

pub(crate) struct CInstitutionRatingDetailEvaluateItemOwned {
    buy: i32,
    date: CString,
    hold: i32,
    sell: i32,
    strong_buy: i32,
    no_opinion: i32,
    under: i32,
}

impl From<InstitutionRatingDetailEvaluateItem> for CInstitutionRatingDetailEvaluateItemOwned {
    fn from(v: InstitutionRatingDetailEvaluateItem) -> Self {
        Self {
            buy: v.buy,
            date: v.date.into(),
            hold: v.hold,
            sell: v.sell,
            strong_buy: v.strong_buy,
            no_opinion: v.no_opinion,
            under: v.under,
        }
    }
}

impl ToFFI for CInstitutionRatingDetailEvaluateItemOwned {
    type FFIType = CInstitutionRatingDetailEvaluateItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CInstitutionRatingDetailEvaluateItem {
            buy: self.buy,
            date: self.date.to_ffi_type(),
            hold: self.hold,
            sell: self.sell,
            strong_buy: self.strong_buy,
            no_opinion: self.no_opinion,
            under: self.under,
        }
    }
}

/// A single data point in the historical price-target series for institution
/// rating detail (C-facing FFI type).
#[repr(C)]
pub struct CInstitutionRatingDetailTargetItem {
    /// Average analyst price target on this date.
    pub avg_target: *const c_char,
    /// Date of this target snapshot ("YYYY-MM-DD").
    pub date: *const c_char,
    /// Maximum analyst price target on this date.
    pub max_target: *const c_char,
    /// Minimum analyst price target on this date.
    pub min_target: *const c_char,
    /// Whether the price target was met.
    pub meet: bool,
    /// Actual price on this date.
    pub price: *const c_char,
    /// Unix timestamp of this data point.
    pub timestamp: *const c_char,
}

pub(crate) struct CInstitutionRatingDetailTargetItemOwned {
    avg_target: CString,
    date: CString,
    max_target: CString,
    min_target: CString,
    meet: bool,
    price: CString,
    timestamp: CString,
}

impl From<InstitutionRatingDetailTargetItem> for CInstitutionRatingDetailTargetItemOwned {
    fn from(v: InstitutionRatingDetailTargetItem) -> Self {
        Self {
            avg_target: v
                .avg_target
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            date: v.date.into(),
            max_target: v
                .max_target
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            min_target: v
                .min_target
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            meet: v.meet,
            price: v.price.map(|d| d.to_string()).unwrap_or_default().into(),
            timestamp: v.timestamp.into(),
        }
    }
}

impl ToFFI for CInstitutionRatingDetailTargetItemOwned {
    type FFIType = CInstitutionRatingDetailTargetItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CInstitutionRatingDetailTargetItem {
            avg_target: self.avg_target.to_ffi_type(),
            date: self.date.to_ffi_type(),
            max_target: self.max_target.to_ffi_type(),
            min_target: self.min_target.to_ffi_type(),
            meet: self.meet,
            price: self.price.to_ffi_type(),
            timestamp: self.timestamp.to_ffi_type(),
        }
    }
}

/// Detailed historical institution rating data including evaluate and
/// price-target series (C-facing FFI type).
#[repr(C)]
pub struct CInstitutionRatingDetail {
    /// Currency symbol used for price targets (e.g. `"HKD"`).
    pub ccy_symbol: *const c_char,
    /// Pointer to the array of historical evaluate snapshots.
    pub evaluate_list: *const CInstitutionRatingDetailEvaluateItem,
    /// Number of items in `evaluate_list`.
    pub num_evaluate_list: usize,
    /// Percentage of price targets that were met (as a string).
    pub data_percent: *const c_char,
    /// Prediction accuracy rate for price targets (as a string).
    pub prediction_accuracy: *const c_char,
    /// Timestamp of the last update.
    pub updated_at: *const c_char,
    /// Pointer to the array of historical price-target snapshots.
    pub target_list: *const CInstitutionRatingDetailTargetItem,
    /// Number of items in `target_list`.
    pub num_target_list: usize,
}

pub(crate) struct CInstitutionRatingDetailOwned {
    ccy_symbol: CString,
    evaluate_list: CVec<CInstitutionRatingDetailEvaluateItemOwned>,
    data_percent: CString,
    prediction_accuracy: CString,
    updated_at: CString,
    target_list: CVec<CInstitutionRatingDetailTargetItemOwned>,
}

impl From<InstitutionRatingDetail> for CInstitutionRatingDetailOwned {
    fn from(v: InstitutionRatingDetail) -> Self {
        Self {
            ccy_symbol: v.ccy_symbol.into(),
            evaluate_list: v.evaluate.list.into(),
            data_percent: v
                .target
                .data_percent
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            prediction_accuracy: v
                .target
                .prediction_accuracy
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            updated_at: v.target.updated_at.into(),
            target_list: v.target.list.into(),
        }
    }
}

impl ToFFI for CInstitutionRatingDetailOwned {
    type FFIType = CInstitutionRatingDetail;
    fn to_ffi_type(&self) -> Self::FFIType {
        CInstitutionRatingDetail {
            ccy_symbol: self.ccy_symbol.to_ffi_type(),
            evaluate_list: self.evaluate_list.to_ffi_type(),
            num_evaluate_list: self.evaluate_list.len(),
            data_percent: self.data_percent.to_ffi_type(),
            prediction_accuracy: self.prediction_accuracy.to_ffi_type(),
            updated_at: self.updated_at.to_ffi_type(),
            target_list: self.target_list.to_ffi_type(),
            num_target_list: self.target_list.len(),
        }
    }
}

// ── ForecastEps ───────────────────────────────────────────────────

/// A single EPS forecast item covering a fiscal period (C-facing FFI type).
#[repr(C)]
pub struct CForecastEpsItem {
    /// Median EPS forecast across all contributing institutions.
    pub forecast_eps_median: *const c_char,
    /// Mean EPS forecast across all contributing institutions.
    pub forecast_eps_mean: *const c_char,
    /// Lowest individual EPS forecast.
    pub forecast_eps_lowest: *const c_char,
    /// Highest individual EPS forecast.
    pub forecast_eps_highest: *const c_char,
    /// Total number of institutions providing an EPS forecast.
    pub institution_total: i32,
    /// Number of institutions that revised their forecast upward.
    pub institution_up: i32,
    /// Number of institutions that revised their forecast downward.
    pub institution_down: i32,
    /// Unix timestamp of the forecast period start date.
    pub forecast_start_date: i64,
    /// Unix timestamp of the forecast period end date.
    pub forecast_end_date: i64,
}

pub(crate) struct CForecastEpsItemOwned {
    forecast_eps_median: CString,
    forecast_eps_mean: CString,
    forecast_eps_lowest: CString,
    forecast_eps_highest: CString,
    institution_total: i32,
    institution_up: i32,
    institution_down: i32,
    forecast_start_date: i64,
    forecast_end_date: i64,
}

impl From<ForecastEpsItem> for CForecastEpsItemOwned {
    fn from(v: ForecastEpsItem) -> Self {
        Self {
            forecast_eps_median: v
                .forecast_eps_median
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            forecast_eps_mean: v
                .forecast_eps_mean
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            forecast_eps_lowest: v
                .forecast_eps_lowest
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            forecast_eps_highest: v
                .forecast_eps_highest
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            institution_total: v.institution_total,
            institution_up: v.institution_up,
            institution_down: v.institution_down,
            forecast_start_date: v.forecast_start_date.unix_timestamp(),
            forecast_end_date: v.forecast_end_date.unix_timestamp(),
        }
    }
}

impl ToFFI for CForecastEpsItemOwned {
    type FFIType = CForecastEpsItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CForecastEpsItem {
            forecast_eps_median: self.forecast_eps_median.to_ffi_type(),
            forecast_eps_mean: self.forecast_eps_mean.to_ffi_type(),
            forecast_eps_lowest: self.forecast_eps_lowest.to_ffi_type(),
            forecast_eps_highest: self.forecast_eps_highest.to_ffi_type(),
            institution_total: self.institution_total,
            institution_up: self.institution_up,
            institution_down: self.institution_down,
            forecast_start_date: self.forecast_start_date,
            forecast_end_date: self.forecast_end_date,
        }
    }
}

/// Collection of EPS forecast items (C-facing FFI type).
#[repr(C)]
pub struct CForecastEps {
    /// Pointer to the array of EPS forecast items.
    pub items: *const CForecastEpsItem,
    /// Number of items in the array.
    pub num_items: usize,
}

pub(crate) struct CForecastEpsOwned {
    items: CVec<CForecastEpsItemOwned>,
}

impl From<ForecastEps> for CForecastEpsOwned {
    fn from(v: ForecastEps) -> Self {
        Self {
            items: v.items.into(),
        }
    }
}

impl ToFFI for CForecastEpsOwned {
    type FFIType = CForecastEps;
    fn to_ffi_type(&self) -> Self::FFIType {
        CForecastEps {
            items: self.items.to_ffi_type(),
            num_items: self.items.len(),
        }
    }
}

// ── ValuationPoint / ValuationMetricData ──────────────────────────

/// A single (timestamp, value) data point in a valuation time series (C-facing
/// FFI type).
#[repr(C)]
pub struct CValuationPoint {
    /// Unix timestamp of the data point.
    pub timestamp: i64,
    /// Valuation metric value at this timestamp (as a decimal string).
    pub value: *const c_char,
}

pub(crate) struct CValuationPointOwned {
    timestamp: i64,
    value: CString,
}

impl From<ValuationPoint> for CValuationPointOwned {
    fn from(v: ValuationPoint) -> Self {
        Self {
            timestamp: v.timestamp.unix_timestamp(),
            value: v.value.map(|d| d.to_string()).unwrap_or_default().into(),
        }
    }
}

impl ToFFI for CValuationPointOwned {
    type FFIType = CValuationPoint;
    fn to_ffi_type(&self) -> Self::FFIType {
        CValuationPoint {
            timestamp: self.timestamp,
            value: self.value.to_ffi_type(),
        }
    }
}

/// Historical data for a single valuation metric (e.g. PE, PB) including
/// summary statistics (C-facing FFI type).
#[repr(C)]
pub struct CValuationMetricData {
    /// Description or label of the valuation metric.
    pub desc: *const c_char,
    /// Upper bound of the fair-value band (not the period maximum; the series
    /// can rise above it).
    pub high: *const c_char,
    /// Lower bound of the fair-value band (not the period minimum; the series
    /// can fall below it).
    pub low: *const c_char,
    /// Median value of the metric over the series.
    pub median: *const c_char,
    /// Pointer to the array of time-series data points.
    pub list: *const CValuationPoint,
    /// Number of data points in `list`.
    pub num_list: usize,
}

pub(crate) struct CValuationMetricDataOwned {
    desc: CString,
    high: CString,
    low: CString,
    median: CString,
    list: CVec<CValuationPointOwned>,
}

impl From<ValuationMetricData> for CValuationMetricDataOwned {
    fn from(v: ValuationMetricData) -> Self {
        Self {
            desc: v.desc.into(),
            high: v.high.map(|d| d.to_string()).unwrap_or_default().into(),
            low: v.low.map(|d| d.to_string()).unwrap_or_default().into(),
            median: v.median.map(|d| d.to_string()).unwrap_or_default().into(),
            list: v.list.into(),
        }
    }
}

impl ToFFI for CValuationMetricDataOwned {
    type FFIType = CValuationMetricData;
    fn to_ffi_type(&self) -> Self::FFIType {
        CValuationMetricData {
            desc: self.desc.to_ffi_type(),
            high: self.high.to_ffi_type(),
            low: self.low.to_ffi_type(),
            median: self.median.to_ffi_type(),
            list: self.list.to_ffi_type(),
            num_list: self.list.len(),
        }
    }
}

// Use same type for history metrics
pub type CValuationHistoryMetric = CValuationMetricData;
pub(crate) type CValuationHistoryMetricOwned = CValuationMetricDataOwned;

impl From<ValuationHistoryMetric> for CValuationHistoryMetricOwned {
    fn from(v: ValuationHistoryMetric) -> Self {
        Self {
            desc: v.desc.into(),
            high: v.high.map(|d| d.to_string()).unwrap_or_default().into(),
            low: v.low.map(|d| d.to_string()).unwrap_or_default().into(),
            median: v.median.map(|d| d.to_string()).unwrap_or_default().into(),
            list: v.list.into(),
        }
    }
}

/// Set of valuation metric data series for a security (C-facing FFI type).
#[repr(C)]
pub struct CValuationMetricsData {
    /// Price-to-earnings ratio series, or null if unavailable.
    pub pe: *const CValuationMetricData,
    /// Price-to-book ratio series, or null if unavailable.
    pub pb: *const CValuationMetricData,
    /// Price-to-sales ratio series, or null if unavailable.
    pub ps: *const CValuationMetricData,
    /// Dividend yield series, or null if unavailable.
    pub dvd_yld: *const CValuationMetricData,
}

pub(crate) struct CValuationMetricsDataOwned {
    pe: COption<CValuationMetricDataOwned>,
    pb: COption<CValuationMetricDataOwned>,
    ps: COption<CValuationMetricDataOwned>,
    dvd_yld: COption<CValuationMetricDataOwned>,
}

impl From<ValuationMetricsData> for CValuationMetricsDataOwned {
    fn from(v: ValuationMetricsData) -> Self {
        Self {
            pe: v.pe.into(),
            pb: v.pb.into(),
            ps: v.ps.into(),
            dvd_yld: v.dvd_yld.into(),
        }
    }
}

impl ToFFI for CValuationMetricsDataOwned {
    type FFIType = CValuationMetricsData;
    fn to_ffi_type(&self) -> Self::FFIType {
        CValuationMetricsData {
            pe: self.pe.to_ffi_type(),
            pb: self.pb.to_ffi_type(),
            ps: self.ps.to_ffi_type(),
            dvd_yld: self.dvd_yld.to_ffi_type(),
        }
    }
}

/// Valuation data container holding all metric series for a security (C-facing
/// FFI type).
#[repr(C)]
pub struct CValuationData {
    /// The set of valuation metric data series (PE, PB, PS, dividend yield).
    pub metrics: CValuationMetricsData,
}

pub(crate) struct CValuationDataOwned {
    metrics: CValuationMetricsDataOwned,
}

impl From<ValuationData> for CValuationDataOwned {
    fn from(v: ValuationData) -> Self {
        Self {
            metrics: v.metrics.into(),
        }
    }
}

impl ToFFI for CValuationDataOwned {
    type FFIType = CValuationData;
    fn to_ffi_type(&self) -> Self::FFIType {
        CValuationData {
            metrics: self.metrics.to_ffi_type(),
        }
    }
}

/// Set of historical valuation metric series (PE, PB, PS) for a security
/// (C-facing FFI type).
#[repr(C)]
pub struct CValuationHistoryMetrics {
    /// Historical price-to-earnings ratio series, or null if unavailable.
    pub pe: *const CValuationHistoryMetric,
    /// Historical price-to-book ratio series, or null if unavailable.
    pub pb: *const CValuationHistoryMetric,
    /// Historical price-to-sales ratio series, or null if unavailable.
    pub ps: *const CValuationHistoryMetric,
}

pub(crate) struct CValuationHistoryMetricsOwned {
    pe: COption<CValuationHistoryMetricOwned>,
    pb: COption<CValuationHistoryMetricOwned>,
    ps: COption<CValuationHistoryMetricOwned>,
}

impl From<ValuationHistoryMetrics> for CValuationHistoryMetricsOwned {
    fn from(v: ValuationHistoryMetrics) -> Self {
        Self {
            pe: v.pe.into(),
            pb: v.pb.into(),
            ps: v.ps.into(),
        }
    }
}

impl ToFFI for CValuationHistoryMetricsOwned {
    type FFIType = CValuationHistoryMetrics;
    fn to_ffi_type(&self) -> Self::FFIType {
        CValuationHistoryMetrics {
            pe: self.pe.to_ffi_type(),
            pb: self.pb.to_ffi_type(),
            ps: self.ps.to_ffi_type(),
        }
    }
}

/// Response containing historical valuation metric series (C-facing FFI type).
#[repr(C)]
pub struct CValuationHistoryResponse {
    /// Historical price-to-earnings ratio series, or null if unavailable.
    pub pe: *const CValuationHistoryMetric,
    /// Historical price-to-book ratio series, or null if unavailable.
    pub pb: *const CValuationHistoryMetric,
    /// Historical price-to-sales ratio series, or null if unavailable.
    pub ps: *const CValuationHistoryMetric,
}

pub(crate) struct CValuationHistoryResponseOwned {
    metrics: CValuationHistoryMetricsOwned,
}

impl From<ValuationHistoryResponse> for CValuationHistoryResponseOwned {
    fn from(v: ValuationHistoryResponse) -> Self {
        Self {
            metrics: v.history.metrics.into(),
        }
    }
}

impl ToFFI for CValuationHistoryResponseOwned {
    type FFIType = CValuationHistoryResponse;
    fn to_ffi_type(&self) -> Self::FFIType {
        let m = self.metrics.to_ffi_type();
        CValuationHistoryResponse {
            pe: m.pe,
            pb: m.pb,
            ps: m.ps,
        }
    }
}

// ── CompanyOverview ───────────────────────────────────────────────

/// High-level company profile and metadata (C-facing FFI type).
#[repr(C)]
pub struct CCompanyOverview {
    /// Short display name of the company.
    pub name: *const c_char,
    /// Full legal company name.
    pub company_name: *const c_char,
    /// Year the company was founded.
    pub founded: *const c_char,
    /// Stock listing date ("YYYY-MM-DD").
    pub listing_date: *const c_char,
    /// Exchange or market where the stock is listed.
    pub market: *const c_char,
    /// Geographic region of the company's primary operations.
    pub region: *const c_char,
    /// Registered address of the company.
    pub address: *const c_char,
    /// Principal office address.
    pub office_address: *const c_char,
    /// Company website URL.
    pub website: *const c_char,
    /// IPO issue price.
    pub issue_price: *const c_char,
    /// Number of shares offered at IPO.
    pub shares_offered: *const c_char,
    /// Name of the board chairman.
    pub chairman: *const c_char,
    /// Name of the company secretary.
    pub secretary: *const c_char,
    /// Name of the auditing institution.
    pub audit_inst: *const c_char,
    /// Business category or industry classification label.
    pub category: *const c_char,
    /// Fiscal year-end date (e.g. `"12/31"`).
    pub year_end: *const c_char,
    /// Number of employees (as a string).
    pub employees: *const c_char,
    /// Corporate phone number.
    pub phone: *const c_char,
    /// Corporate fax number.
    pub fax: *const c_char,
    /// Corporate email address.
    pub email: *const c_char,
    /// Legal representative of the company.
    pub legal_repr: *const c_char,
    /// General manager or CEO name.
    pub manager: *const c_char,
    /// Stock ticker symbol.
    pub ticker: *const c_char,
    /// Business description / company profile text.
    pub profile: *const c_char,
    /// Numeric sector code.
    pub sector: i32,
}

pub(crate) struct CCompanyOverviewOwned {
    name: CString,
    company_name: CString,
    founded: CString,
    listing_date: CString,
    market: CString,
    region: CString,
    address: CString,
    office_address: CString,
    website: CString,
    issue_price: CString,
    shares_offered: CString,
    chairman: CString,
    secretary: CString,
    audit_inst: CString,
    category: CString,
    year_end: CString,
    employees: CString,
    phone: CString,
    fax: CString,
    email: CString,
    legal_repr: CString,
    manager: CString,
    ticker: CString,
    profile: CString,
    sector: i32,
}

impl From<CompanyOverview> for CCompanyOverviewOwned {
    fn from(v: CompanyOverview) -> Self {
        Self {
            name: v.name.into(),
            company_name: v.company_name.into(),
            founded: v.founded.into(),
            listing_date: v.listing_date.into(),
            market: v.market.into(),
            region: v.region.into(),
            address: v.address.into(),
            office_address: v.office_address.into(),
            website: v.website.into(),
            issue_price: v
                .issue_price
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            shares_offered: v.shares_offered.into(),
            chairman: v.chairman.into(),
            secretary: v.secretary.into(),
            audit_inst: v.audit_inst.into(),
            category: v.category.into(),
            year_end: v.year_end.into(),
            employees: v.employees.into(),
            phone: v.phone.into(),
            fax: v.fax.into(),
            email: v.email.into(),
            legal_repr: v.legal_repr.into(),
            manager: v.manager.into(),
            ticker: v.ticker.into(),
            profile: v.profile.into(),
            sector: v.sector,
        }
    }
}

impl ToFFI for CCompanyOverviewOwned {
    type FFIType = CCompanyOverview;
    fn to_ffi_type(&self) -> Self::FFIType {
        CCompanyOverview {
            name: self.name.to_ffi_type(),
            company_name: self.company_name.to_ffi_type(),
            founded: self.founded.to_ffi_type(),
            listing_date: self.listing_date.to_ffi_type(),
            market: self.market.to_ffi_type(),
            region: self.region.to_ffi_type(),
            address: self.address.to_ffi_type(),
            office_address: self.office_address.to_ffi_type(),
            website: self.website.to_ffi_type(),
            issue_price: self.issue_price.to_ffi_type(),
            shares_offered: self.shares_offered.to_ffi_type(),
            chairman: self.chairman.to_ffi_type(),
            secretary: self.secretary.to_ffi_type(),
            audit_inst: self.audit_inst.to_ffi_type(),
            category: self.category.to_ffi_type(),
            year_end: self.year_end.to_ffi_type(),
            employees: self.employees.to_ffi_type(),
            phone: self.phone.to_ffi_type(),
            fax: self.fax.to_ffi_type(),
            email: self.email.to_ffi_type(),
            legal_repr: self.legal_repr.to_ffi_type(),
            manager: self.manager.to_ffi_type(),
            ticker: self.ticker.to_ffi_type(),
            profile: self.profile.to_ffi_type(),
            sector: self.sector,
        }
    }
}

// ── ShareholderList ───────────────────────────────────────────────

/// A stock position held by a shareholder (C-facing FFI type).
#[repr(C)]
pub struct CShareholderStock {
    /// Security symbol (e.g. `"700.HK"`).
    pub symbol: *const c_char,
    /// Stock code.
    pub code: *const c_char,
    /// Exchange or market of the stock.
    pub market: *const c_char,
    /// Change in the holding since the previous report.
    pub chg: *const c_char,
}

pub(crate) struct CShareholderStockOwned {
    symbol: CString,
    code: CString,
    market: CString,
    chg: CString,
}

impl From<ShareholderStock> for CShareholderStockOwned {
    fn from(v: ShareholderStock) -> Self {
        Self {
            symbol: v.symbol.into(),
            code: v.code.into(),
            market: v.market.into(),
            chg: v.chg.into(),
        }
    }
}

impl ToFFI for CShareholderStockOwned {
    type FFIType = CShareholderStock;
    fn to_ffi_type(&self) -> Self::FFIType {
        CShareholderStock {
            symbol: self.symbol.to_ffi_type(),
            code: self.code.to_ffi_type(),
            market: self.market.to_ffi_type(),
            chg: self.chg.to_ffi_type(),
        }
    }
}

/// A single institutional or major shareholder entry (C-facing FFI type).
#[repr(C)]
pub struct CShareholder {
    /// Unique identifier for the shareholder.
    pub shareholder_id: *const c_char,
    /// Display name of the shareholder.
    pub shareholder_name: *const c_char,
    /// Type of institution (e.g. fund, insurance company).
    pub institution_type: *const c_char,
    /// Percentage of total shares held.
    pub percent_of_shares: *const c_char,
    /// Change in shares held since the previous report.
    pub shares_changed: *const c_char,
    /// Date of the holdings report ("YYYY-MM-DD").
    pub report_date: *const c_char,
    /// Pointer to the array of stock positions held by this shareholder.
    pub stocks: *const CShareholderStock,
    /// Number of stock positions in `stocks`.
    pub num_stocks: usize,
}

pub(crate) struct CShareholderOwned {
    shareholder_id: CString,
    shareholder_name: CString,
    institution_type: CString,
    percent_of_shares: CString,
    shares_changed: CString,
    report_date: CString,
    stocks: CVec<CShareholderStockOwned>,
}

impl From<Shareholder> for CShareholderOwned {
    fn from(v: Shareholder) -> Self {
        Self {
            shareholder_id: v.shareholder_id.into(),
            shareholder_name: v.shareholder_name.into(),
            institution_type: v.institution_type.into(),
            percent_of_shares: v
                .percent_of_shares
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            shares_changed: v
                .shares_changed
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            report_date: v.report_date.into(),
            stocks: v.stocks.into(),
        }
    }
}

impl ToFFI for CShareholderOwned {
    type FFIType = CShareholder;
    fn to_ffi_type(&self) -> Self::FFIType {
        CShareholder {
            shareholder_id: self.shareholder_id.to_ffi_type(),
            shareholder_name: self.shareholder_name.to_ffi_type(),
            institution_type: self.institution_type.to_ffi_type(),
            percent_of_shares: self.percent_of_shares.to_ffi_type(),
            shares_changed: self.shares_changed.to_ffi_type(),
            report_date: self.report_date.to_ffi_type(),
            stocks: self.stocks.to_ffi_type(),
            num_stocks: self.stocks.len(),
        }
    }
}

/// Paginated list of shareholders for a security (C-facing FFI type).
#[repr(C)]
pub struct CShareholderList {
    /// Pointer to the array of shareholder entries.
    pub shareholder_list: *const CShareholder,
    /// Number of entries in `shareholder_list`.
    pub num_shareholder_list: usize,
    /// URL to fetch the next page of results, or empty if no next page.
    pub forward_url: *const c_char,
    /// Total number of shareholders across all pages.
    pub total: i32,
}

pub(crate) struct CShareholderListOwned {
    shareholder_list: CVec<CShareholderOwned>,
    forward_url: CString,
    total: i32,
}

impl From<ShareholderList> for CShareholderListOwned {
    fn from(v: ShareholderList) -> Self {
        Self {
            shareholder_list: v.shareholder_list.into(),
            forward_url: v.forward_url.into(),
            total: v.total,
        }
    }
}

impl ToFFI for CShareholderListOwned {
    type FFIType = CShareholderList;
    fn to_ffi_type(&self) -> Self::FFIType {
        CShareholderList {
            shareholder_list: self.shareholder_list.to_ffi_type(),
            num_shareholder_list: self.shareholder_list.len(),
            forward_url: self.forward_url.to_ffi_type(),
            total: self.total,
        }
    }
}

// ── FundHolders ───────────────────────────────────────────────────

/// A single fund that holds a position in a security (C-facing FFI type).
#[repr(C)]
pub struct CFundHolder {
    /// Fund code.
    pub code: *const c_char,
    /// Security symbol held by the fund.
    pub symbol: *const c_char,
    /// Currency of the fund's reported holding value.
    pub currency: *const c_char,
    /// Fund name.
    pub name: *const c_char,
    /// Proportion of the fund's portfolio allocated to this position.
    pub position_ratio: *const c_char,
    /// Date of the holdings report ("YYYY-MM-DD").
    pub report_date: *const c_char,
}

pub(crate) struct CFundHolderOwned {
    code: CString,
    symbol: CString,
    currency: CString,
    name: CString,
    position_ratio: CString,
    report_date: CString,
}

impl From<FundHolder> for CFundHolderOwned {
    fn from(v: FundHolder) -> Self {
        Self {
            code: v.code.into(),
            symbol: v.symbol.into(),
            currency: v.currency.into(),
            name: v.name.into(),
            position_ratio: v.position_ratio.to_string().into(),
            report_date: v.report_date.into(),
        }
    }
}

impl ToFFI for CFundHolderOwned {
    type FFIType = CFundHolder;
    fn to_ffi_type(&self) -> Self::FFIType {
        CFundHolder {
            code: self.code.to_ffi_type(),
            symbol: self.symbol.to_ffi_type(),
            currency: self.currency.to_ffi_type(),
            name: self.name.to_ffi_type(),
            position_ratio: self.position_ratio.to_ffi_type(),
            report_date: self.report_date.to_ffi_type(),
        }
    }
}

/// Collection of fund holders for a security (C-facing FFI type).
#[repr(C)]
pub struct CFundHolders {
    /// Pointer to the array of fund holder entries.
    pub lists: *const CFundHolder,
    /// Number of entries in `lists`.
    pub num_lists: usize,
}

pub(crate) struct CFundHoldersOwned {
    lists: CVec<CFundHolderOwned>,
}

impl From<FundHolders> for CFundHoldersOwned {
    fn from(v: FundHolders) -> Self {
        Self {
            lists: v.lists.into(),
        }
    }
}

impl ToFFI for CFundHoldersOwned {
    type FFIType = CFundHolders;
    fn to_ffi_type(&self) -> Self::FFIType {
        CFundHolders {
            lists: self.lists.to_ffi_type(),
            num_lists: self.lists.len(),
        }
    }
}

// ── CorpActions ───────────────────────────────────────────────────

/// A single corporate action event for a security (C-facing FFI type).
#[repr(C)]
pub struct CCorpActionItem {
    /// Unique identifier for the corporate action.
    pub id: *const c_char,
    /// Action date as a Unix timestamp string.
    pub date: *const c_char,
    /// Human-readable action date string.
    pub date_str: *const c_char,
    /// Type classification of the date (e.g. record date, ex-date).
    pub date_type: *const c_char,
    /// Time zone associated with the action date.
    pub date_zone: *const c_char,
    /// Type of corporate action (e.g. dividend, split).
    pub act_type: *const c_char,
    /// Human-readable description of the action type.
    pub act_desc: *const c_char,
    /// Action details or ratio string.
    pub action: *const c_char,
    /// Whether this action occurred recently.
    pub recent: bool,
    /// Whether announcement of this action was delayed.
    pub is_delay: bool,
    /// Additional content explaining any delay.
    pub delay_content: *const c_char,
}

pub(crate) struct CCorpActionItemOwned {
    id: CString,
    date: CString,
    date_str: CString,
    date_type: CString,
    date_zone: CString,
    act_type: CString,
    act_desc: CString,
    action: CString,
    recent: bool,
    is_delay: bool,
    delay_content: CString,
}

impl From<CorpActionItem> for CCorpActionItemOwned {
    fn from(v: CorpActionItem) -> Self {
        Self {
            id: v.id.into(),
            date: v.date.into(),
            date_str: v.date_str.into(),
            date_type: v.date_type.into(),
            date_zone: v.date_zone.into(),
            act_type: v.act_type.into(),
            act_desc: v.act_desc.into(),
            action: v.action.into(),
            recent: v.recent,
            is_delay: v.is_delay,
            delay_content: v.delay_content.into(),
        }
    }
}

impl ToFFI for CCorpActionItemOwned {
    type FFIType = CCorpActionItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CCorpActionItem {
            id: self.id.to_ffi_type(),
            date: self.date.to_ffi_type(),
            date_str: self.date_str.to_ffi_type(),
            date_type: self.date_type.to_ffi_type(),
            date_zone: self.date_zone.to_ffi_type(),
            act_type: self.act_type.to_ffi_type(),
            act_desc: self.act_desc.to_ffi_type(),
            action: self.action.to_ffi_type(),
            recent: self.recent,
            is_delay: self.is_delay,
            delay_content: self.delay_content.to_ffi_type(),
        }
    }
}

/// Collection of corporate action events for a security (C-facing FFI type).
#[repr(C)]
pub struct CCorpActions {
    /// Pointer to the array of corporate action items.
    pub items: *const CCorpActionItem,
    /// Number of items in the array.
    pub num_items: usize,
}

pub(crate) struct CCorpActionsOwned {
    items: CVec<CCorpActionItemOwned>,
}

impl From<CorpActions> for CCorpActionsOwned {
    fn from(v: CorpActions) -> Self {
        Self {
            items: v.items.into(),
        }
    }
}

impl ToFFI for CCorpActionsOwned {
    type FFIType = CCorpActions;
    fn to_ffi_type(&self) -> Self::FFIType {
        CCorpActions {
            items: self.items.to_ffi_type(),
            num_items: self.items.len(),
        }
    }
}

// ── InvestRelations ───────────────────────────────────────────────

/// A security held by an institutional investor (C-facing FFI type).
#[repr(C)]
pub struct CInvestSecurity {
    /// Unique identifier for the investing company.
    pub company_id: *const c_char,
    /// Display name of the investing company.
    pub company_name: *const c_char,
    /// English name of the investing company.
    pub company_name_en: *const c_char,
    /// Simplified Chinese name of the investing company.
    pub company_name_zhcn: *const c_char,
    /// Security symbol held (e.g. `"700.HK"`).
    pub symbol: *const c_char,
    /// Currency of the holding value.
    pub currency: *const c_char,
    /// Percentage of total shares held.
    pub percent_of_shares: *const c_char,
    /// Ranking of the holding within the investor's portfolio.
    pub shares_rank: *const c_char,
    /// Market value of the holding.
    pub shares_value: *const c_char,
}

pub(crate) struct CInvestSecurityOwned {
    company_id: CString,
    company_name: CString,
    company_name_en: CString,
    company_name_zhcn: CString,
    symbol: CString,
    currency: CString,
    percent_of_shares: CString,
    shares_rank: CString,
    shares_value: CString,
}

impl From<InvestSecurity> for CInvestSecurityOwned {
    fn from(v: InvestSecurity) -> Self {
        Self {
            company_id: v.company_id.into(),
            company_name: v.company_name.into(),
            company_name_en: v.company_name_en.into(),
            company_name_zhcn: v.company_name_zhcn.into(),
            symbol: v.symbol.into(),
            currency: v.currency.into(),
            percent_of_shares: v
                .percent_of_shares
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            shares_rank: v.shares_rank.into(),
            shares_value: v
                .shares_value
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
        }
    }
}

impl ToFFI for CInvestSecurityOwned {
    type FFIType = CInvestSecurity;
    fn to_ffi_type(&self) -> Self::FFIType {
        CInvestSecurity {
            company_id: self.company_id.to_ffi_type(),
            company_name: self.company_name.to_ffi_type(),
            company_name_en: self.company_name_en.to_ffi_type(),
            company_name_zhcn: self.company_name_zhcn.to_ffi_type(),
            symbol: self.symbol.to_ffi_type(),
            currency: self.currency.to_ffi_type(),
            percent_of_shares: self.percent_of_shares.to_ffi_type(),
            shares_rank: self.shares_rank.to_ffi_type(),
            shares_value: self.shares_value.to_ffi_type(),
        }
    }
}

/// Paginated list of investment relations for a security (C-facing FFI type).
#[repr(C)]
pub struct CInvestRelations {
    /// URL to fetch the next page of results, or empty if no next page.
    pub forward_url: *const c_char,
    /// Pointer to the array of invested securities.
    pub invest_securities: *const CInvestSecurity,
    /// Number of entries in `invest_securities`.
    pub num_invest_securities: usize,
}

pub(crate) struct CInvestRelationsOwned {
    forward_url: CString,
    invest_securities: CVec<CInvestSecurityOwned>,
}

impl From<InvestRelations> for CInvestRelationsOwned {
    fn from(v: InvestRelations) -> Self {
        Self {
            forward_url: v.forward_url.into(),
            invest_securities: v.invest_securities.into(),
        }
    }
}

impl ToFFI for CInvestRelationsOwned {
    type FFIType = CInvestRelations;
    fn to_ffi_type(&self) -> Self::FFIType {
        CInvestRelations {
            forward_url: self.forward_url.to_ffi_type(),
            invest_securities: self.invest_securities.to_ffi_type(),
            num_invest_securities: self.invest_securities.len(),
        }
    }
}

// ── OperatingList ─────────────────────────────────────────────────

/// A single operating/financial indicator within an operating report item
/// (C-facing FFI type).
#[repr(C)]
pub struct COperatingIndicator {
    /// Machine-readable field name for the indicator.
    pub field_name: *const c_char,
    /// Human-readable display name for the indicator.
    pub indicator_name: *const c_char,
    /// Value of the indicator (as a decimal string).
    pub indicator_value: *const c_char,
    /// Year-over-year change for the indicator.
    pub yoy: *const c_char,
}

pub(crate) struct COperatingIndicatorOwned {
    field_name: CString,
    indicator_name: CString,
    indicator_value: CString,
    yoy: CString,
}

impl From<OperatingIndicator> for COperatingIndicatorOwned {
    fn from(v: OperatingIndicator) -> Self {
        Self {
            field_name: v.field_name.into(),
            indicator_name: v.indicator_name.into(),
            indicator_value: v.indicator_value.into(),
            yoy: v.yoy.map(|d| d.to_string()).unwrap_or_default().into(),
        }
    }
}

impl ToFFI for COperatingIndicatorOwned {
    type FFIType = COperatingIndicator;
    fn to_ffi_type(&self) -> Self::FFIType {
        COperatingIndicator {
            field_name: self.field_name.to_ffi_type(),
            indicator_name: self.indicator_name.to_ffi_type(),
            indicator_value: self.indicator_value.to_ffi_type(),
            yoy: self.yoy.to_ffi_type(),
        }
    }
}

/// A single operating report entry including associated financial indicators
/// (C-facing FFI type).
#[repr(C)]
pub struct COperatingItem {
    /// Unique identifier for the operating report item.
    pub id: *const c_char,
    /// Report period identifier (e.g. `"2024Q1"`).
    pub report: *const c_char,
    /// Title of the operating report.
    pub title: *const c_char,
    /// Plain-text content of the operating report.
    pub txt: *const c_char,
    /// Whether this is the most recent operating report.
    pub latest: bool,
    /// URL to the original web page for this report.
    pub web_url: *const c_char,
    /// Currency used in the financial data.
    pub financial_currency: *const c_char,
    /// Name of the financial reporting entity.
    pub financial_name: *const c_char,
    /// Region associated with the financial report.
    pub financial_region: *const c_char,
    /// Financial report period label.
    pub financial_report: *const c_char,
    /// Pointer to the array of operating indicators for this item.
    pub indicators: *const COperatingIndicator,
    /// Number of indicators in the `indicators` array.
    pub num_indicators: usize,
}

pub(crate) struct COperatingItemOwned {
    id: CString,
    report: CString,
    title: CString,
    txt: CString,
    latest: bool,
    web_url: CString,
    financial_currency: CString,
    financial_name: CString,
    financial_region: CString,
    financial_report: CString,
    indicators: CVec<COperatingIndicatorOwned>,
}

impl From<OperatingItem> for COperatingItemOwned {
    fn from(v: OperatingItem) -> Self {
        Self {
            id: v.id.into(),
            report: v.report.into(),
            title: v.title.into(),
            txt: v.txt.into(),
            latest: v.latest,
            web_url: v.web_url.into(),
            financial_currency: v.financial.currency.into(),
            financial_name: v.financial.name.into(),
            financial_region: v.financial.region.into(),
            financial_report: v.financial.report.into(),
            indicators: v.financial.indicators.into(),
        }
    }
}

impl ToFFI for COperatingItemOwned {
    type FFIType = COperatingItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        COperatingItem {
            id: self.id.to_ffi_type(),
            report: self.report.to_ffi_type(),
            title: self.title.to_ffi_type(),
            txt: self.txt.to_ffi_type(),
            latest: self.latest,
            web_url: self.web_url.to_ffi_type(),
            financial_currency: self.financial_currency.to_ffi_type(),
            financial_name: self.financial_name.to_ffi_type(),
            financial_region: self.financial_region.to_ffi_type(),
            financial_report: self.financial_report.to_ffi_type(),
            indicators: self.indicators.to_ffi_type(),
            num_indicators: self.indicators.len(),
        }
    }
}

/// Collection of operating report items for a security (C-facing FFI type).
#[repr(C)]
pub struct COperatingList {
    /// Pointer to the array of operating report items.
    pub list: *const COperatingItem,
    /// Number of items in the array.
    pub num_list: usize,
}

pub(crate) struct COperatingListOwned {
    list: CVec<COperatingItemOwned>,
}

impl From<OperatingList> for COperatingListOwned {
    fn from(v: OperatingList) -> Self {
        Self {
            list: v.list.into(),
        }
    }
}

impl ToFFI for COperatingListOwned {
    type FFIType = COperatingList;
    fn to_ffi_type(&self) -> Self::FFIType {
        COperatingList {
            list: self.list.to_ffi_type(),
            num_list: self.list.len(),
        }
    }
}

// ── FinancialReports (serde_json::Value → JSON string) ────────────

/// Financial reports serialised as a JSON string (C-facing FFI type).
#[repr(C)]
pub struct CFinancialReports {
    /// JSON-encoded array of financial report entries.
    pub list_json: *const c_char,
}

pub(crate) struct CFinancialReportsOwned {
    list_json: CString,
}

impl From<longbridge::fundamental::FinancialReports> for CFinancialReportsOwned {
    fn from(v: longbridge::fundamental::FinancialReports) -> Self {
        Self {
            list_json: serde_json::to_string(&v.list).unwrap_or_default().into(),
        }
    }
}

impl ToFFI for CFinancialReportsOwned {
    type FFIType = CFinancialReports;
    fn to_ffi_type(&self) -> Self::FFIType {
        CFinancialReports {
            list_json: self.list_json.to_ffi_type(),
        }
    }
}

// ── FinancialConsensus ────────────────────────────────────────────

/// One consensus estimate detail for a financial metric.
#[repr(C)]
pub struct CConsensusDetail {
    /// Metric key, e.g. "revenue", "eps".
    pub key: *const c_char,
    /// Display name.
    pub name: *const c_char,
    /// Metric description.
    pub description: *const c_char,
    /// Actual reported value (empty string if not yet released).
    pub actual: *const c_char,
    /// Consensus estimate value.
    pub estimate: *const c_char,
    /// Actual minus estimate.
    pub comp_value: *const c_char,
    /// Beat/miss description.
    pub comp_desc: *const c_char,
    /// Comparison result code.
    pub comp: *const c_char,
    /// Whether actual results have been published.
    pub is_released: bool,
}

pub(crate) struct CConsensusDetailOwned {
    key: CString,
    name: CString,
    description: CString,
    actual: CString,
    estimate: CString,
    comp_value: CString,
    comp_desc: CString,
    comp: CString,
    is_released: bool,
}

impl From<longbridge::fundamental::ConsensusDetail> for CConsensusDetailOwned {
    fn from(v: longbridge::fundamental::ConsensusDetail) -> Self {
        Self {
            key: v.key.into(),
            name: v.name.into(),
            description: v.description.into(),
            actual: v.actual.map(|d| d.to_string()).unwrap_or_default().into(),
            estimate: v.estimate.map(|d| d.to_string()).unwrap_or_default().into(),
            comp_value: v
                .comp_value
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            comp_desc: v.comp_desc.into(),
            comp: v.comp.into(),
            is_released: v.is_released,
        }
    }
}

impl ToFFI for CConsensusDetailOwned {
    type FFIType = CConsensusDetail;
    fn to_ffi_type(&self) -> Self::FFIType {
        CConsensusDetail {
            key: self.key.to_ffi_type(),
            name: self.name.to_ffi_type(),
            description: self.description.to_ffi_type(),
            actual: self.actual.to_ffi_type(),
            estimate: self.estimate.to_ffi_type(),
            comp_value: self.comp_value.to_ffi_type(),
            comp_desc: self.comp_desc.to_ffi_type(),
            comp: self.comp.to_ffi_type(),
            is_released: self.is_released,
        }
    }
}

/// Consensus report for one fiscal period.
#[repr(C)]
pub struct CConsensusReport {
    /// Fiscal year, e.g. 2025.
    pub fiscal_year: i32,
    /// Fiscal period code, e.g. "Q4".
    pub fiscal_period: *const c_char,
    /// Human-readable period label, e.g. "Q4 FY2025".
    pub period_text: *const c_char,
    /// Pointer to the array of consensus detail items.
    pub details: *const CConsensusDetail,
    /// Number of items in `details`.
    pub num_details: usize,
}

pub(crate) struct CConsensusReportOwned {
    fiscal_year: i32,
    fiscal_period: CString,
    period_text: CString,
    details: CVec<CConsensusDetailOwned>,
}

impl From<longbridge::fundamental::ConsensusReport> for CConsensusReportOwned {
    fn from(v: longbridge::fundamental::ConsensusReport) -> Self {
        Self {
            fiscal_year: v.fiscal_year,
            fiscal_period: v.fiscal_period.into(),
            period_text: v.period_text.into(),
            details: v.details.into(),
        }
    }
}

impl ToFFI for CConsensusReportOwned {
    type FFIType = CConsensusReport;
    fn to_ffi_type(&self) -> Self::FFIType {
        CConsensusReport {
            fiscal_year: self.fiscal_year,
            fiscal_period: self.fiscal_period.to_ffi_type(),
            period_text: self.period_text.to_ffi_type(),
            details: self.details.to_ffi_type(),
            num_details: self.details.len(),
        }
    }
}

/// Financial consensus response.
#[repr(C)]
pub struct CFinancialConsensus {
    /// Pointer to the array of consensus reports.
    pub list: *const CConsensusReport,
    /// Number of reports in `list`.
    pub num_list: usize,
    /// Index of the most recently released period.
    pub current_index: i32,
    /// Reporting currency, e.g. "HKD".
    pub currency: *const c_char,
    /// Pointer to the array of available period type strings.
    pub opt_periods: *const *const c_char,
    /// Number of items in `opt_periods`.
    pub num_opt_periods: usize,
    /// Currently returned period type.
    pub current_period: *const c_char,
}

pub(crate) struct CFinancialConsensusOwned {
    list: CVec<CConsensusReportOwned>,
    current_index: i32,
    currency: CString,
    opt_periods: CVec<CString>,
    current_period: CString,
}

impl From<longbridge::fundamental::FinancialConsensus> for CFinancialConsensusOwned {
    fn from(v: longbridge::fundamental::FinancialConsensus) -> Self {
        Self {
            list: v.list.into(),
            current_index: v.current_index,
            currency: v.currency.into(),
            opt_periods: v
                .opt_periods
                .into_iter()
                .map(CString::from)
                .collect::<Vec<_>>()
                .into(),
            current_period: v.current_period.into(),
        }
    }
}

impl ToFFI for CFinancialConsensusOwned {
    type FFIType = CFinancialConsensus;
    fn to_ffi_type(&self) -> Self::FFIType {
        CFinancialConsensus {
            list: self.list.to_ffi_type(),
            num_list: self.list.len(),
            current_index: self.current_index,
            currency: self.currency.to_ffi_type(),
            opt_periods: self.opt_periods.to_ffi_type(),
            num_opt_periods: self.opt_periods.len(),
            current_period: self.current_period.to_ffi_type(),
        }
    }
}

// ── IndustryValuation ─────────────────────────────────────────────

/// Historical valuation snapshot for an industry peer.
#[repr(C)]
pub struct CIndustryValuationHistory {
    /// Unix timestamp string.
    pub date: *const c_char,
    /// Price-to-Earnings ratio.
    pub pe: *const c_char,
    /// Price-to-Book ratio.
    pub pb: *const c_char,
    /// Price-to-Sales ratio.
    pub ps: *const c_char,
}

pub(crate) struct CIndustryValuationHistoryOwned {
    date: CString,
    pe: CString,
    pb: CString,
    ps: CString,
}

impl From<longbridge::fundamental::IndustryValuationHistory> for CIndustryValuationHistoryOwned {
    fn from(v: longbridge::fundamental::IndustryValuationHistory) -> Self {
        Self {
            date: v.date.into(),
            pe: v.pe.map(|d| d.to_string()).unwrap_or_default().into(),
            pb: v.pb.map(|d| d.to_string()).unwrap_or_default().into(),
            ps: v.ps.map(|d| d.to_string()).unwrap_or_default().into(),
        }
    }
}

impl ToFFI for CIndustryValuationHistoryOwned {
    type FFIType = CIndustryValuationHistory;
    fn to_ffi_type(&self) -> Self::FFIType {
        CIndustryValuationHistory {
            date: self.date.to_ffi_type(),
            pe: self.pe.to_ffi_type(),
            pb: self.pb.to_ffi_type(),
            ps: self.ps.to_ffi_type(),
        }
    }
}

/// Valuation data for one industry peer security.
#[repr(C)]
pub struct CIndustryValuationItem {
    /// Security symbol.
    pub symbol: *const c_char,
    /// Company name.
    pub name: *const c_char,
    /// Reporting currency.
    pub currency: *const c_char,
    /// Total assets.
    pub assets: *const c_char,
    /// Book value per share.
    pub bps: *const c_char,
    /// Earnings per share.
    pub eps: *const c_char,
    /// Dividends per share.
    pub dps: *const c_char,
    /// Dividend yield.
    pub div_yld: *const c_char,
    /// Dividend payout ratio.
    pub div_payout_ratio: *const c_char,
    /// 5-year average dividends per share.
    pub five_y_avg_dps: *const c_char,
    /// Current PE ratio.
    pub pe: *const c_char,
    /// Pointer to the array of historical snapshots.
    pub history: *const CIndustryValuationHistory,
    /// Number of items in `history`.
    pub num_history: usize,
}

pub(crate) struct CIndustryValuationItemOwned {
    symbol: CString,
    name: CString,
    currency: CString,
    assets: CString,
    bps: CString,
    eps: CString,
    dps: CString,
    div_yld: CString,
    div_payout_ratio: CString,
    five_y_avg_dps: CString,
    pe: CString,
    history: CVec<CIndustryValuationHistoryOwned>,
}

impl From<longbridge::fundamental::IndustryValuationItem> for CIndustryValuationItemOwned {
    fn from(v: longbridge::fundamental::IndustryValuationItem) -> Self {
        Self {
            symbol: v.symbol.into(),
            name: v.name.into(),
            currency: v.currency.into(),
            assets: v.assets.map(|d| d.to_string()).unwrap_or_default().into(),
            bps: v.bps.map(|d| d.to_string()).unwrap_or_default().into(),
            eps: v.eps.map(|d| d.to_string()).unwrap_or_default().into(),
            dps: v.dps.map(|d| d.to_string()).unwrap_or_default().into(),
            div_yld: v.div_yld.map(|d| d.to_string()).unwrap_or_default().into(),
            div_payout_ratio: v
                .div_payout_ratio
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            five_y_avg_dps: v
                .five_y_avg_dps
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            pe: v.pe.map(|d| d.to_string()).unwrap_or_default().into(),
            history: v.history.into(),
        }
    }
}

impl ToFFI for CIndustryValuationItemOwned {
    type FFIType = CIndustryValuationItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CIndustryValuationItem {
            symbol: self.symbol.to_ffi_type(),
            name: self.name.to_ffi_type(),
            currency: self.currency.to_ffi_type(),
            assets: self.assets.to_ffi_type(),
            bps: self.bps.to_ffi_type(),
            eps: self.eps.to_ffi_type(),
            dps: self.dps.to_ffi_type(),
            div_yld: self.div_yld.to_ffi_type(),
            div_payout_ratio: self.div_payout_ratio.to_ffi_type(),
            five_y_avg_dps: self.five_y_avg_dps.to_ffi_type(),
            pe: self.pe.to_ffi_type(),
            history: self.history.to_ffi_type(),
            num_history: self.history.len(),
        }
    }
}

/// List of industry valuation items.
#[repr(C)]
pub struct CIndustryValuationList {
    /// Pointer to the array of industry valuation items.
    pub list: *const CIndustryValuationItem,
    /// Number of items in `list`.
    pub num_list: usize,
}

pub(crate) struct CIndustryValuationListOwned {
    list: CVec<CIndustryValuationItemOwned>,
}

impl From<longbridge::fundamental::IndustryValuationList> for CIndustryValuationListOwned {
    fn from(v: longbridge::fundamental::IndustryValuationList) -> Self {
        Self {
            list: v.list.into(),
        }
    }
}

impl ToFFI for CIndustryValuationListOwned {
    type FFIType = CIndustryValuationList;
    fn to_ffi_type(&self) -> Self::FFIType {
        CIndustryValuationList {
            list: self.list.to_ffi_type(),
            num_list: self.list.len(),
        }
    }
}

// ── IndustryValuationDist ─────────────────────────────────────────

/// Distribution statistics for one valuation metric within an industry.
///
/// @deprecated the industry valuation distribution API is being taken offline;
/// this will be removed in the next major version.
#[repr(C)]
pub struct CValuationDist {
    /// Minimum value in the industry.
    pub low: *const c_char,
    /// Maximum value in the industry.
    pub high: *const c_char,
    /// Median value in the industry.
    pub median: *const c_char,
    /// Current value of the queried security.
    pub value: *const c_char,
    /// Percentile ranking (0-1 range as string).
    pub ranking: *const c_char,
    /// Ordinal rank index (1-based).
    pub rank_index: *const c_char,
    /// Total number of securities in the industry.
    pub rank_total: *const c_char,
}

pub(crate) struct CValuationDistOwned {
    low: CString,
    high: CString,
    median: CString,
    value: CString,
    ranking: CString,
    rank_index: CString,
    rank_total: CString,
}

#[allow(deprecated)]
impl From<longbridge::fundamental::ValuationDist> for CValuationDistOwned {
    fn from(v: longbridge::fundamental::ValuationDist) -> Self {
        Self {
            low: v.low.map(|d| d.to_string()).unwrap_or_default().into(),
            high: v.high.map(|d| d.to_string()).unwrap_or_default().into(),
            median: v.median.map(|d| d.to_string()).unwrap_or_default().into(),
            value: v.value.map(|d| d.to_string()).unwrap_or_default().into(),
            ranking: v.ranking.map(|d| d.to_string()).unwrap_or_default().into(),
            rank_index: v.rank_index.into(),
            rank_total: v.rank_total.into(),
        }
    }
}

impl ToFFI for CValuationDistOwned {
    type FFIType = CValuationDist;
    fn to_ffi_type(&self) -> Self::FFIType {
        CValuationDist {
            low: self.low.to_ffi_type(),
            high: self.high.to_ffi_type(),
            median: self.median.to_ffi_type(),
            value: self.value.to_ffi_type(),
            ranking: self.ranking.to_ffi_type(),
            rank_index: self.rank_index.to_ffi_type(),
            rank_total: self.rank_total.to_ffi_type(),
        }
    }
}

/// Industry valuation distribution for PE, PB, PS ratios.
///
/// @deprecated the industry valuation distribution API is being taken offline;
/// this will be removed in the next major version.
#[repr(C)]
pub struct CIndustryValuationDist {
    /// PE ratio distribution, or null if unavailable.
    pub pe: *const CValuationDist,
    /// PB ratio distribution, or null if unavailable.
    pub pb: *const CValuationDist,
    /// PS ratio distribution, or null if unavailable.
    pub ps: *const CValuationDist,
}

pub(crate) struct CIndustryValuationDistOwned {
    pe: COption<CValuationDistOwned>,
    pb: COption<CValuationDistOwned>,
    ps: COption<CValuationDistOwned>,
}

#[allow(deprecated)]
impl From<longbridge::fundamental::IndustryValuationDist> for CIndustryValuationDistOwned {
    fn from(v: longbridge::fundamental::IndustryValuationDist) -> Self {
        Self {
            pe: v.pe.into(),
            pb: v.pb.into(),
            ps: v.ps.into(),
        }
    }
}

impl ToFFI for CIndustryValuationDistOwned {
    type FFIType = CIndustryValuationDist;
    fn to_ffi_type(&self) -> Self::FFIType {
        CIndustryValuationDist {
            pe: self.pe.to_ffi_type(),
            pb: self.pb.to_ffi_type(),
            ps: self.ps.to_ffi_type(),
        }
    }
}

// ── ExecutiveList ─────────────────────────────────────────────────

/// One executive or board member.
#[repr(C)]
pub struct CProfessional {
    /// Internal wiki person ID.
    pub id: *const c_char,
    /// Full name.
    pub name: *const c_char,
    /// Full name in Simplified Chinese.
    pub name_zhcn: *const c_char,
    /// Full name in English.
    pub name_en: *const c_char,
    /// Job title.
    pub title: *const c_char,
    /// Biography text.
    pub biography: *const c_char,
    /// URL to the person's photo.
    pub photo: *const c_char,
    /// URL to the wiki profile page.
    pub wiki_url: *const c_char,
}

pub(crate) struct CProfessionalOwned {
    id: CString,
    name: CString,
    name_zhcn: CString,
    name_en: CString,
    title: CString,
    biography: CString,
    photo: CString,
    wiki_url: CString,
}

impl From<longbridge::fundamental::Professional> for CProfessionalOwned {
    fn from(v: longbridge::fundamental::Professional) -> Self {
        Self {
            id: v.id.into(),
            name: v.name.into(),
            name_zhcn: v.name_zhcn.into(),
            name_en: v.name_en.into(),
            title: v.title.into(),
            biography: v.biography.into(),
            photo: v.photo.into(),
            wiki_url: v.wiki_url.into(),
        }
    }
}

impl ToFFI for CProfessionalOwned {
    type FFIType = CProfessional;
    fn to_ffi_type(&self) -> Self::FFIType {
        CProfessional {
            id: self.id.to_ffi_type(),
            name: self.name.to_ffi_type(),
            name_zhcn: self.name_zhcn.to_ffi_type(),
            name_en: self.name_en.to_ffi_type(),
            title: self.title.to_ffi_type(),
            biography: self.biography.to_ffi_type(),
            photo: self.photo.to_ffi_type(),
            wiki_url: self.wiki_url.to_ffi_type(),
        }
    }
}

/// Executives for one security.
#[repr(C)]
pub struct CExecutiveGroup {
    /// Security symbol.
    pub symbol: *const c_char,
    /// Link to the company wiki page.
    pub forward_url: *const c_char,
    /// Total number of executives.
    pub total: i32,
    /// Pointer to the array of professionals.
    pub professionals: *const CProfessional,
    /// Number of items in `professionals`.
    pub num_professionals: usize,
}

pub(crate) struct CExecutiveGroupOwned {
    symbol: CString,
    forward_url: CString,
    total: i32,
    professionals: CVec<CProfessionalOwned>,
}

impl From<longbridge::fundamental::ExecutiveGroup> for CExecutiveGroupOwned {
    fn from(v: longbridge::fundamental::ExecutiveGroup) -> Self {
        Self {
            symbol: v.symbol.unwrap_or_default().into(),
            forward_url: v.forward_url.into(),
            total: v.total,
            professionals: v.professionals.into(),
        }
    }
}

impl ToFFI for CExecutiveGroupOwned {
    type FFIType = CExecutiveGroup;
    fn to_ffi_type(&self) -> Self::FFIType {
        CExecutiveGroup {
            symbol: self.symbol.to_ffi_type(),
            forward_url: self.forward_url.to_ffi_type(),
            total: self.total,
            professionals: self.professionals.to_ffi_type(),
            num_professionals: self.professionals.len(),
        }
    }
}

/// List of executive groups per security.
#[repr(C)]
pub struct CExecutiveList {
    /// Pointer to the array of executive groups.
    pub professional_list: *const CExecutiveGroup,
    /// Number of groups in `professional_list`.
    pub num_professional_list: usize,
}

pub(crate) struct CExecutiveListOwned {
    professional_list: CVec<CExecutiveGroupOwned>,
}

impl From<longbridge::fundamental::ExecutiveList> for CExecutiveListOwned {
    fn from(v: longbridge::fundamental::ExecutiveList) -> Self {
        Self {
            professional_list: v.professional_list.into(),
        }
    }
}

impl ToFFI for CExecutiveListOwned {
    type FFIType = CExecutiveList;
    fn to_ffi_type(&self) -> Self::FFIType {
        CExecutiveList {
            professional_list: self.professional_list.to_ffi_type(),
            num_professional_list: self.professional_list.len(),
        }
    }
}

// ── BuybackData ───────────────────────────────────────────────────

/// TTM (trailing twelve months) buyback summary.
#[repr(C)]
pub struct CRecentBuybacks {
    /// Reporting currency.
    pub currency: *const c_char,
    /// Net buyback amount TTM.
    pub net_buyback_ttm: *const c_char,
    /// Net buyback yield TTM.
    pub net_buyback_yield_ttm: *const c_char,
}

pub(crate) struct CRecentBuybacksOwned {
    currency: CString,
    net_buyback_ttm: CString,
    net_buyback_yield_ttm: CString,
}

impl From<longbridge::fundamental::RecentBuybacks> for CRecentBuybacksOwned {
    fn from(v: longbridge::fundamental::RecentBuybacks) -> Self {
        Self {
            currency: v.currency.into(),
            net_buyback_ttm: v
                .net_buyback_ttm
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            net_buyback_yield_ttm: v
                .net_buyback_yield_ttm
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
        }
    }
}

impl ToFFI for CRecentBuybacksOwned {
    type FFIType = CRecentBuybacks;
    fn to_ffi_type(&self) -> Self::FFIType {
        CRecentBuybacks {
            currency: self.currency.to_ffi_type(),
            net_buyback_ttm: self.net_buyback_ttm.to_ffi_type(),
            net_buyback_yield_ttm: self.net_buyback_yield_ttm.to_ffi_type(),
        }
    }
}

/// Historical annual buyback data point.
#[repr(C)]
pub struct CBuybackHistoryItem {
    /// Fiscal year label, e.g. "FY2024".
    pub fiscal_year: *const c_char,
    /// Fiscal year date range string.
    pub fiscal_year_range: *const c_char,
    /// Net buyback amount.
    pub net_buyback: *const c_char,
    /// Net buyback yield.
    pub net_buyback_yield: *const c_char,
    /// Year-over-year net buyback growth rate.
    pub net_buyback_growth_rate: *const c_char,
    /// Reporting currency.
    pub currency: *const c_char,
}

pub(crate) struct CBuybackHistoryItemOwned {
    fiscal_year: CString,
    fiscal_year_range: CString,
    net_buyback: CString,
    net_buyback_yield: CString,
    net_buyback_growth_rate: CString,
    currency: CString,
}

impl From<longbridge::fundamental::BuybackHistoryItem> for CBuybackHistoryItemOwned {
    fn from(v: longbridge::fundamental::BuybackHistoryItem) -> Self {
        Self {
            fiscal_year: v.fiscal_year.into(),
            fiscal_year_range: v.fiscal_year_range.into(),
            net_buyback: v
                .net_buyback
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            net_buyback_yield: v
                .net_buyback_yield
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            net_buyback_growth_rate: v
                .net_buyback_growth_rate
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            currency: v.currency.into(),
        }
    }
}

impl ToFFI for CBuybackHistoryItemOwned {
    type FFIType = CBuybackHistoryItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CBuybackHistoryItem {
            fiscal_year: self.fiscal_year.to_ffi_type(),
            fiscal_year_range: self.fiscal_year_range.to_ffi_type(),
            net_buyback: self.net_buyback.to_ffi_type(),
            net_buyback_yield: self.net_buyback_yield.to_ffi_type(),
            net_buyback_growth_rate: self.net_buyback_growth_rate.to_ffi_type(),
            currency: self.currency.to_ffi_type(),
        }
    }
}

/// Buyback payout and cash-flow ratios.
#[repr(C)]
pub struct CBuybackRatios {
    /// Net buyback payout ratio.
    pub net_buyback_payout_ratio: *const c_char,
    /// Net buyback to free cash-flow ratio.
    pub net_buyback_to_cashflow_ratio: *const c_char,
}

pub(crate) struct CBuybackRatiosOwned {
    net_buyback_payout_ratio: CString,
    net_buyback_to_cashflow_ratio: CString,
}

impl From<longbridge::fundamental::BuybackRatios> for CBuybackRatiosOwned {
    fn from(v: longbridge::fundamental::BuybackRatios) -> Self {
        Self {
            net_buyback_payout_ratio: v
                .net_buyback_payout_ratio
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
            net_buyback_to_cashflow_ratio: v
                .net_buyback_to_cashflow_ratio
                .map(|d| d.to_string())
                .unwrap_or_default()
                .into(),
        }
    }
}

impl ToFFI for CBuybackRatiosOwned {
    type FFIType = CBuybackRatios;
    fn to_ffi_type(&self) -> Self::FFIType {
        CBuybackRatios {
            net_buyback_payout_ratio: self.net_buyback_payout_ratio.to_ffi_type(),
            net_buyback_to_cashflow_ratio: self.net_buyback_to_cashflow_ratio.to_ffi_type(),
        }
    }
}

/// Buyback data response.
#[repr(C)]
pub struct CBuybackData {
    /// TTM buyback summary, or null if unavailable.
    pub recent_buybacks: *const CRecentBuybacks,
    /// Pointer to the array of historical buyback items.
    pub buyback_history: *const CBuybackHistoryItem,
    /// Number of items in `buyback_history`.
    pub num_buyback_history: usize,
    /// Pointer to the array of buyback ratios.
    pub buyback_ratios: *const CBuybackRatios,
    /// Number of items in `buyback_ratios`.
    pub num_buyback_ratios: usize,
}

pub(crate) struct CBuybackDataOwned {
    recent_buybacks: COption<CRecentBuybacksOwned>,
    buyback_history: CVec<CBuybackHistoryItemOwned>,
    buyback_ratios: CVec<CBuybackRatiosOwned>,
}

impl From<longbridge::fundamental::BuybackData> for CBuybackDataOwned {
    fn from(v: longbridge::fundamental::BuybackData) -> Self {
        Self {
            recent_buybacks: v.recent_buybacks.into(),
            buyback_history: v.buyback_history.into(),
            buyback_ratios: v.buyback_ratios.into(),
        }
    }
}

impl ToFFI for CBuybackDataOwned {
    type FFIType = CBuybackData;
    fn to_ffi_type(&self) -> Self::FFIType {
        CBuybackData {
            recent_buybacks: self.recent_buybacks.to_ffi_type(),
            buyback_history: self.buyback_history.to_ffi_type(),
            num_buyback_history: self.buyback_history.len(),
            buyback_ratios: self.buyback_ratios.to_ffi_type(),
            num_buyback_ratios: self.buyback_ratios.len(),
        }
    }
}

// ── StockRatings ──────────────────────────────────────────────────

/// A leaf rating indicator with a raw value.
#[repr(C)]
pub struct CRatingLeafIndicator {
    /// Indicator display name.
    pub name: *const c_char,
    /// Formatted value string.
    pub value: *const c_char,
    /// Value type hint, e.g. "percent".
    pub value_type: *const c_char,
    /// Score (serialised as JSON string).
    pub score: *const c_char,
    /// Letter grade.
    pub letter: *const c_char,
}

pub(crate) struct CRatingLeafIndicatorOwned {
    name: CString,
    value: CString,
    value_type: CString,
    score: CString,
    letter: CString,
}

impl From<longbridge::fundamental::RatingLeafIndicator> for CRatingLeafIndicatorOwned {
    fn from(v: longbridge::fundamental::RatingLeafIndicator) -> Self {
        Self {
            name: v.name.into(),
            value: v.value.into(),
            value_type: v.value_type.into(),
            score: v.score.map(|f| f.to_string()).unwrap_or_default().into(),
            letter: v.letter.into(),
        }
    }
}

impl ToFFI for CRatingLeafIndicatorOwned {
    type FFIType = CRatingLeafIndicator;
    fn to_ffi_type(&self) -> Self::FFIType {
        CRatingLeafIndicator {
            name: self.name.to_ffi_type(),
            value: self.value.to_ffi_type(),
            value_type: self.value_type.to_ffi_type(),
            score: self.score.to_ffi_type(),
            letter: self.letter.to_ffi_type(),
        }
    }
}

/// A rating indicator node (parent or leaf).
#[repr(C)]
pub struct CRatingIndicator {
    /// Indicator display name.
    pub name: *const c_char,
    /// Score (serialised as JSON string).
    pub score: *const c_char,
    /// Letter grade.
    pub letter: *const c_char,
}

pub(crate) struct CRatingIndicatorOwned {
    name: CString,
    score: CString,
    letter: CString,
}

impl From<longbridge::fundamental::RatingIndicator> for CRatingIndicatorOwned {
    fn from(v: longbridge::fundamental::RatingIndicator) -> Self {
        Self {
            name: v.name.into(),
            score: v.score.map(|f| f.to_string()).unwrap_or_default().into(),
            letter: v.letter.into(),
        }
    }
}

impl ToFFI for CRatingIndicatorOwned {
    type FFIType = CRatingIndicator;
    fn to_ffi_type(&self) -> Self::FFIType {
        CRatingIndicator {
            name: self.name.to_ffi_type(),
            score: self.score.to_ffi_type(),
            letter: self.letter.to_ffi_type(),
        }
    }
}

/// A group of sub-indicators under one category indicator.
#[repr(C)]
pub struct CRatingSubIndicatorGroup {
    /// Parent indicator for this group.
    pub indicator: CRatingIndicator,
    /// Pointer to the array of leaf sub-indicators.
    pub sub_indicators: *const CRatingLeafIndicator,
    /// Number of items in `sub_indicators`.
    pub num_sub_indicators: usize,
}

pub(crate) struct CRatingSubIndicatorGroupOwned {
    indicator: CRatingIndicatorOwned,
    sub_indicators: CVec<CRatingLeafIndicatorOwned>,
}

impl From<longbridge::fundamental::RatingSubIndicatorGroup> for CRatingSubIndicatorGroupOwned {
    fn from(v: longbridge::fundamental::RatingSubIndicatorGroup) -> Self {
        Self {
            indicator: v.indicator.into(),
            sub_indicators: v.sub_indicators.into(),
        }
    }
}

impl ToFFI for CRatingSubIndicatorGroupOwned {
    type FFIType = CRatingSubIndicatorGroup;
    fn to_ffi_type(&self) -> Self::FFIType {
        CRatingSubIndicatorGroup {
            indicator: self.indicator.to_ffi_type(),
            sub_indicators: self.sub_indicators.to_ffi_type(),
            num_sub_indicators: self.sub_indicators.len(),
        }
    }
}

/// One rating category (e.g. growth, profitability).
#[repr(C)]
pub struct CRatingCategory {
    /// Category type code.
    pub kind: i32,
    /// Pointer to the array of sub-indicator groups.
    pub sub_indicators: *const CRatingSubIndicatorGroup,
    /// Number of items in `sub_indicators`.
    pub num_sub_indicators: usize,
}

pub(crate) struct CRatingCategoryOwned {
    kind: i32,
    sub_indicators: CVec<CRatingSubIndicatorGroupOwned>,
}

impl From<longbridge::fundamental::RatingCategory> for CRatingCategoryOwned {
    fn from(v: longbridge::fundamental::RatingCategory) -> Self {
        Self {
            kind: v.kind,
            sub_indicators: v.sub_indicators.into(),
        }
    }
}

impl ToFFI for CRatingCategoryOwned {
    type FFIType = CRatingCategory;
    fn to_ffi_type(&self) -> Self::FFIType {
        CRatingCategory {
            kind: self.kind,
            sub_indicators: self.sub_indicators.to_ffi_type(),
            num_sub_indicators: self.sub_indicators.len(),
        }
    }
}

/// Stock ratings response.
#[repr(C)]
pub struct CStockRatings {
    /// Style display name.
    pub style_txt_name: *const c_char,
    /// Scale display name.
    pub scale_txt_name: *const c_char,
    /// Report period display text.
    pub report_period_txt: *const c_char,
    /// Composite score (JSON string).
    pub multi_score: *const c_char,
    /// Composite score letter grade.
    pub multi_letter: *const c_char,
    /// Score change vs previous period.
    pub multi_score_change: i32,
    /// Industry name.
    pub industry_name: *const c_char,
    /// Industry rank (JSON string).
    pub industry_rank: *const c_char,
    /// Total securities in the industry (JSON string).
    pub industry_total: *const c_char,
    /// Industry mean score (JSON string).
    pub industry_mean_score: *const c_char,
    /// Industry median score (JSON string).
    pub industry_median_score: *const c_char,
    /// Pointer to the array of rating categories.
    pub ratings: *const CRatingCategory,
    /// Number of items in `ratings`.
    pub num_ratings: usize,
}

pub(crate) struct CStockRatingsOwned {
    style_txt_name: CString,
    scale_txt_name: CString,
    report_period_txt: CString,
    multi_score: CString,
    multi_letter: CString,
    multi_score_change: i32,
    industry_name: CString,
    industry_rank: CString,
    industry_total: CString,
    industry_mean_score: CString,
    industry_median_score: CString,
    ratings: CVec<CRatingCategoryOwned>,
}

impl From<longbridge::fundamental::StockRatings> for CStockRatingsOwned {
    fn from(v: longbridge::fundamental::StockRatings) -> Self {
        Self {
            style_txt_name: v.style_txt_name.into(),
            scale_txt_name: v.scale_txt_name.into(),
            report_period_txt: v.report_period_txt.into(),
            multi_score: v
                .multi_score
                .map(|f| f.to_string())
                .unwrap_or_default()
                .into(),
            multi_letter: v.multi_letter.into(),
            multi_score_change: v.multi_score_change,
            industry_name: v.industry_name.into(),
            industry_rank: v
                .industry_rank
                .map(|n| n.to_string())
                .unwrap_or_default()
                .into(),
            industry_total: v
                .industry_total
                .map(|n| n.to_string())
                .unwrap_or_default()
                .into(),
            industry_mean_score: v
                .industry_mean_score
                .map(|f| f.to_string())
                .unwrap_or_default()
                .into(),
            industry_median_score: v
                .industry_median_score
                .map(|f| f.to_string())
                .unwrap_or_default()
                .into(),
            ratings: v.ratings.into(),
        }
    }
}

impl ToFFI for CStockRatingsOwned {
    type FFIType = CStockRatings;
    fn to_ffi_type(&self) -> Self::FFIType {
        CStockRatings {
            style_txt_name: self.style_txt_name.to_ffi_type(),
            scale_txt_name: self.scale_txt_name.to_ffi_type(),
            report_period_txt: self.report_period_txt.to_ffi_type(),
            multi_score: self.multi_score.to_ffi_type(),
            multi_letter: self.multi_letter.to_ffi_type(),
            multi_score_change: self.multi_score_change,
            industry_name: self.industry_name.to_ffi_type(),
            industry_rank: self.industry_rank.to_ffi_type(),
            industry_total: self.industry_total.to_ffi_type(),
            industry_mean_score: self.industry_mean_score.to_ffi_type(),
            industry_median_score: self.industry_median_score.to_ffi_type(),
            ratings: self.ratings.to_ffi_type(),
            num_ratings: self.ratings.len(),
        }
    }
}

// ── ShareholderTopResponse ────────────────────────────────────────

/// Top-shareholder list response. `data` is a NUL-terminated JSON string.
#[repr(C)]
pub struct CShareholderTopResponse {
    /// Raw top-shareholder data as a JSON string
    pub data: *const c_char,
}

pub(crate) struct CShareholderTopResponseOwned {
    data: CString,
}

impl From<ShareholderTopResponse> for CShareholderTopResponseOwned {
    fn from(v: ShareholderTopResponse) -> Self {
        let json = serde_json::to_string(&v.data).unwrap_or_default();
        Self { data: json.into() }
    }
}

impl ToFFI for CShareholderTopResponseOwned {
    type FFIType = CShareholderTopResponse;
    fn to_ffi_type(&self) -> Self::FFIType {
        CShareholderTopResponse {
            data: self.data.to_ffi_type(),
        }
    }
}

// ── ShareholderDetailResponse ─────────────────────────────────────

/// Shareholder detail response. `data` is a NUL-terminated JSON string.
#[repr(C)]
pub struct CShareholderDetailResponse {
    /// Raw shareholder detail data as a JSON string
    pub data: *const c_char,
}

pub(crate) struct CShareholderDetailResponseOwned {
    data: CString,
}

impl From<ShareholderDetailResponse> for CShareholderDetailResponseOwned {
    fn from(v: ShareholderDetailResponse) -> Self {
        let json = serde_json::to_string(&v.data).unwrap_or_default();
        Self { data: json.into() }
    }
}

impl ToFFI for CShareholderDetailResponseOwned {
    type FFIType = CShareholderDetailResponse;
    fn to_ffi_type(&self) -> Self::FFIType {
        CShareholderDetailResponse {
            data: self.data.to_ffi_type(),
        }
    }
}

// ── ValuationComparisonResponse ───────────────────────────────────

/// One historical valuation data point.
#[repr(C)]
pub struct CValuationHistoryPoint {
    /// Date in RFC 3339 format
    pub date: *const c_char,
    /// P/E ratio
    pub pe: *const c_char,
    /// P/B ratio
    pub pb: *const c_char,
    /// P/S ratio
    pub ps: *const c_char,
}

pub(crate) struct CValuationHistoryPointOwned {
    date: CString,
    pe: CString,
    pb: CString,
    ps: CString,
}

impl From<ValuationHistoryPoint> for CValuationHistoryPointOwned {
    fn from(v: ValuationHistoryPoint) -> Self {
        Self {
            date: v.date.into(),
            pe: v.pe.into(),
            pb: v.pb.into(),
            ps: v.ps.into(),
        }
    }
}

impl ToFFI for CValuationHistoryPointOwned {
    type FFIType = CValuationHistoryPoint;
    fn to_ffi_type(&self) -> Self::FFIType {
        CValuationHistoryPoint {
            date: self.date.to_ffi_type(),
            pe: self.pe.to_ffi_type(),
            pb: self.pb.to_ffi_type(),
            ps: self.ps.to_ffi_type(),
        }
    }
}

/// One security's valuation comparison item.
#[repr(C)]
pub struct CValuationComparisonItem {
    /// Symbol, e.g. "AAPL.US"
    pub symbol: *const c_char,
    /// Security name
    pub name: *const c_char,
    /// Currency
    pub currency: *const c_char,
    /// Market capitalisation
    pub market_value: *const c_char,
    /// Latest closing price
    pub price_close: *const c_char,
    /// P/E ratio
    pub pe: *const c_char,
    /// P/B ratio
    pub pb: *const c_char,
    /// P/S ratio
    pub ps: *const c_char,
    /// Return on equity
    pub roe: *const c_char,
    /// Earnings per share
    pub eps: *const c_char,
    /// Book value per share
    pub bps: *const c_char,
    /// Dividends per share
    pub dps: *const c_char,
    /// Dividend yield
    pub div_yld: *const c_char,
    /// Total assets
    pub assets: *const c_char,
    /// Pointer to the array of historical valuation points
    pub history: *const CValuationHistoryPoint,
    /// Number of items in `history`
    pub num_history: usize,
}

pub(crate) struct CValuationComparisonItemOwned {
    symbol: CString,
    name: CString,
    currency: CString,
    market_value: CString,
    price_close: CString,
    pe: CString,
    pb: CString,
    ps: CString,
    roe: CString,
    eps: CString,
    bps: CString,
    dps: CString,
    div_yld: CString,
    assets: CString,
    history: CVec<CValuationHistoryPointOwned>,
}

impl From<ValuationComparisonItem> for CValuationComparisonItemOwned {
    fn from(v: ValuationComparisonItem) -> Self {
        Self {
            symbol: v.symbol.into(),
            name: v.name.into(),
            currency: v.currency.into(),
            market_value: v.market_value.into(),
            price_close: v.price_close.into(),
            pe: v.pe.into(),
            pb: v.pb.into(),
            ps: v.ps.into(),
            roe: v.roe.into(),
            eps: v.eps.into(),
            bps: v.bps.into(),
            dps: v.dps.into(),
            div_yld: v.div_yld.into(),
            assets: v.assets.into(),
            history: v.history.into(),
        }
    }
}

impl ToFFI for CValuationComparisonItemOwned {
    type FFIType = CValuationComparisonItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CValuationComparisonItem {
            symbol: self.symbol.to_ffi_type(),
            name: self.name.to_ffi_type(),
            currency: self.currency.to_ffi_type(),
            market_value: self.market_value.to_ffi_type(),
            price_close: self.price_close.to_ffi_type(),
            pe: self.pe.to_ffi_type(),
            pb: self.pb.to_ffi_type(),
            ps: self.ps.to_ffi_type(),
            roe: self.roe.to_ffi_type(),
            eps: self.eps.to_ffi_type(),
            bps: self.bps.to_ffi_type(),
            dps: self.dps.to_ffi_type(),
            div_yld: self.div_yld.to_ffi_type(),
            assets: self.assets.to_ffi_type(),
            history: self.history.to_ffi_type(),
            num_history: self.history.len(),
        }
    }
}

/// Valuation comparison response.
#[repr(C)]
pub struct CValuationComparisonResponse {
    /// Pointer to the array of valuation comparison items
    pub list: *const CValuationComparisonItem,
    /// Number of items in `list`
    pub num_list: usize,
}

pub(crate) struct CValuationComparisonResponseOwned {
    list: CVec<CValuationComparisonItemOwned>,
}

impl From<ValuationComparisonResponse> for CValuationComparisonResponseOwned {
    fn from(v: ValuationComparisonResponse) -> Self {
        Self {
            list: v.list.into(),
        }
    }
}

impl ToFFI for CValuationComparisonResponseOwned {
    type FFIType = CValuationComparisonResponse;
    fn to_ffi_type(&self) -> Self::FFIType {
        CValuationComparisonResponse {
            list: self.list.to_ffi_type(),
            num_list: self.list.len(),
        }
    }
}

// ── BusinessSegments ──────────────────────────────────────────────

/// One business or regional segment item (latest snapshot).
#[repr(C)]
pub struct CBusinessSegmentItem {
    /// Segment name.
    pub name: *const c_char,
    /// Percentage of total revenue.
    pub percent: *const c_char,
    /// Absolute value, in the response's currency. Empty when the server does
    /// not supply one.
    pub value: *const c_char,
    /// Stable identifier for the segment. Empty when the server does not
    /// supply one.
    pub id: *const c_char,
    /// Year-on-year change for this segment. Empty when the server does not
    /// supply one.
    pub yoy: *const c_char,
}

pub(crate) struct CBusinessSegmentItemOwned {
    name: CString,
    percent: CString,
    value: CString,
    id: CString,
    yoy: CString,
}

impl From<longbridge::fundamental::BusinessSegmentItem> for CBusinessSegmentItemOwned {
    fn from(v: longbridge::fundamental::BusinessSegmentItem) -> Self {
        Self {
            name: v.name.into(),
            percent: v.percent.into(),
            value: v.value.into(),
            id: v.id.into(),
            yoy: v.yoy.into(),
        }
    }
}

impl ToFFI for CBusinessSegmentItemOwned {
    type FFIType = CBusinessSegmentItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CBusinessSegmentItem {
            name: self.name.to_ffi_type(),
            percent: self.percent.to_ffi_type(),
            value: self.value.to_ffi_type(),
            id: self.id.to_ffi_type(),
            yoy: self.yoy.to_ffi_type(),
        }
    }
}

/// Current business segment breakdown for a security.
#[repr(C)]
pub struct CBusinessSegments {
    /// Report date, `YYYYMMDD`.
    pub date: *const c_char,
    /// Total revenue.
    pub total: *const c_char,
    /// Reporting currency.
    pub currency: *const c_char,
    /// Fiscal period label, e.g. `2026.Q2`. Follows the issuer's own fiscal
    /// calendar, so it does not always match the calendar year of `fp_end`.
    pub report_txt: *const c_char,
    /// First day of the reported period, `YYYY.MM.DD`.
    pub fp_start: *const c_char,
    /// Last day of the reported period, `YYYY.MM.DD`.
    pub fp_end: *const c_char,
    /// Year-on-year change of `total`. Empty when the server does not supply
    /// one.
    pub yoy: *const c_char,
    /// Pointer to business segment items.
    pub business: *const CBusinessSegmentItem,
    /// Number of items in `business`.
    pub num_business: usize,
    /// Pointer to regional segment items, in the same shape as `business`.
    pub regionals: *const CBusinessSegmentItem,
    /// Number of items in `regionals`.
    pub num_regionals: usize,
}

pub(crate) struct CBusinessSegmentsOwned {
    date: CString,
    total: CString,
    currency: CString,
    report_txt: CString,
    fp_start: CString,
    fp_end: CString,
    yoy: CString,
    business: CVec<CBusinessSegmentItemOwned>,
    regionals: CVec<CBusinessSegmentItemOwned>,
}

impl From<longbridge::fundamental::BusinessSegments> for CBusinessSegmentsOwned {
    fn from(v: longbridge::fundamental::BusinessSegments) -> Self {
        Self {
            date: v.date.into(),
            total: v.total.into(),
            currency: v.currency.into(),
            report_txt: v.report_txt.into(),
            fp_start: v.fp_start.into(),
            fp_end: v.fp_end.into(),
            yoy: v.yoy.into(),
            business: v.business.into(),
            regionals: v.regionals.into(),
        }
    }
}

impl ToFFI for CBusinessSegmentsOwned {
    type FFIType = CBusinessSegments;
    fn to_ffi_type(&self) -> Self::FFIType {
        CBusinessSegments {
            date: self.date.to_ffi_type(),
            total: self.total.to_ffi_type(),
            currency: self.currency.to_ffi_type(),
            report_txt: self.report_txt.to_ffi_type(),
            fp_start: self.fp_start.to_ffi_type(),
            fp_end: self.fp_end.to_ffi_type(),
            yoy: self.yoy.to_ffi_type(),
            business: self.business.to_ffi_type(),
            num_business: self.business.len(),
            regionals: self.regionals.to_ffi_type(),
            num_regionals: self.regionals.len(),
        }
    }
}

// ── BusinessSegmentsHistory ───────────────────────────────────────

/// One business/regional segment item in a historical snapshot.
#[repr(C)]
pub struct CBusinessSegmentHistoryItem {
    /// Segment name.
    pub name: *const c_char,
    /// Percentage of total.
    pub percent: *const c_char,
    /// Absolute value.
    pub value: *const c_char,
}

pub(crate) struct CBusinessSegmentHistoryItemOwned {
    name: CString,
    percent: CString,
    value: CString,
}

impl From<longbridge::fundamental::BusinessSegmentHistoryItem>
    for CBusinessSegmentHistoryItemOwned
{
    fn from(v: longbridge::fundamental::BusinessSegmentHistoryItem) -> Self {
        Self {
            name: v.name.into(),
            percent: v.percent.into(),
            value: v.value.into(),
        }
    }
}

impl ToFFI for CBusinessSegmentHistoryItemOwned {
    type FFIType = CBusinessSegmentHistoryItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CBusinessSegmentHistoryItem {
            name: self.name.to_ffi_type(),
            percent: self.percent.to_ffi_type(),
            value: self.value.to_ffi_type(),
        }
    }
}

/// One historical business segments snapshot.
#[repr(C)]
pub struct CBusinessSegmentsHistoricalItem {
    /// Report date.
    pub date: *const c_char,
    /// Total revenue.
    pub total: *const c_char,
    /// Reporting currency.
    pub currency: *const c_char,
    /// Pointer to business segment breakdown items.
    pub business: *const CBusinessSegmentHistoryItem,
    /// Number of items in `business`.
    pub num_business: usize,
    /// Pointer to regional breakdown items.
    pub regionals: *const CBusinessSegmentHistoryItem,
    /// Number of items in `regionals`.
    pub num_regionals: usize,
}

pub(crate) struct CBusinessSegmentsHistoricalItemOwned {
    date: CString,
    total: CString,
    currency: CString,
    business: CVec<CBusinessSegmentHistoryItemOwned>,
    regionals: CVec<CBusinessSegmentHistoryItemOwned>,
}

impl From<longbridge::fundamental::BusinessSegmentsHistoricalItem>
    for CBusinessSegmentsHistoricalItemOwned
{
    fn from(v: longbridge::fundamental::BusinessSegmentsHistoricalItem) -> Self {
        Self {
            date: v.date.into(),
            total: v.total.into(),
            currency: v.currency.into(),
            business: v.business.into(),
            regionals: v.regionals.into(),
        }
    }
}

impl ToFFI for CBusinessSegmentsHistoricalItemOwned {
    type FFIType = CBusinessSegmentsHistoricalItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CBusinessSegmentsHistoricalItem {
            date: self.date.to_ffi_type(),
            total: self.total.to_ffi_type(),
            currency: self.currency.to_ffi_type(),
            business: self.business.to_ffi_type(),
            num_business: self.business.len(),
            regionals: self.regionals.to_ffi_type(),
            num_regionals: self.regionals.len(),
        }
    }
}

/// Historical business segment breakdowns for a security.
#[repr(C)]
pub struct CBusinessSegmentsHistory {
    /// Pointer to historical snapshot items.
    pub historical: *const CBusinessSegmentsHistoricalItem,
    /// Number of items in `historical`.
    pub num_historical: usize,
}

pub(crate) struct CBusinessSegmentsHistoryOwned {
    historical: CVec<CBusinessSegmentsHistoricalItemOwned>,
}

impl From<longbridge::fundamental::BusinessSegmentsHistory> for CBusinessSegmentsHistoryOwned {
    fn from(v: longbridge::fundamental::BusinessSegmentsHistory) -> Self {
        Self {
            historical: v.historical.into(),
        }
    }
}

impl ToFFI for CBusinessSegmentsHistoryOwned {
    type FFIType = CBusinessSegmentsHistory;
    fn to_ffi_type(&self) -> Self::FFIType {
        CBusinessSegmentsHistory {
            historical: self.historical.to_ffi_type(),
            num_historical: self.historical.len(),
        }
    }
}

// ── InstitutionRatingViews ────────────────────────────────────────

/// One historical institutional rating distribution snapshot.
#[repr(C)]
pub struct CInstitutionRatingViewItem {
    /// Date (unix timestamp string).
    pub date: *const c_char,
    /// Number of "Buy" ratings.
    pub buy: *const c_char,
    /// Number of "Outperform" ratings.
    pub over: *const c_char,
    /// Number of "Hold" ratings.
    pub hold: *const c_char,
    /// Number of "Underperform" ratings.
    pub under: *const c_char,
    /// Number of "Sell" ratings.
    pub sell: *const c_char,
    /// Total analyst count.
    pub total: *const c_char,
}

pub(crate) struct CInstitutionRatingViewItemOwned {
    date: CString,
    buy: CString,
    over: CString,
    hold: CString,
    under: CString,
    sell: CString,
    total: CString,
}

impl From<longbridge::fundamental::InstitutionRatingViewItem> for CInstitutionRatingViewItemOwned {
    fn from(v: longbridge::fundamental::InstitutionRatingViewItem) -> Self {
        Self {
            date: v.date.into(),
            buy: v.buy.into(),
            over: v.over.into(),
            hold: v.hold.into(),
            under: v.under.into(),
            sell: v.sell.into(),
            total: v.total.into(),
        }
    }
}

impl ToFFI for CInstitutionRatingViewItemOwned {
    type FFIType = CInstitutionRatingViewItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CInstitutionRatingViewItem {
            date: self.date.to_ffi_type(),
            buy: self.buy.to_ffi_type(),
            over: self.over.to_ffi_type(),
            hold: self.hold.to_ffi_type(),
            under: self.under.to_ffi_type(),
            sell: self.sell.to_ffi_type(),
            total: self.total.to_ffi_type(),
        }
    }
}

/// Historical institutional rating views time-series for a security.
#[repr(C)]
pub struct CInstitutionRatingViews {
    /// Pointer to rating view items.
    pub elist: *const CInstitutionRatingViewItem,
    /// Number of items in `elist`.
    pub num_elist: usize,
}

pub(crate) struct CInstitutionRatingViewsOwned {
    elist: CVec<CInstitutionRatingViewItemOwned>,
}

impl From<longbridge::fundamental::InstitutionRatingViews> for CInstitutionRatingViewsOwned {
    fn from(v: longbridge::fundamental::InstitutionRatingViews) -> Self {
        Self {
            elist: v.elist.into(),
        }
    }
}

impl ToFFI for CInstitutionRatingViewsOwned {
    type FFIType = CInstitutionRatingViews;
    fn to_ffi_type(&self) -> Self::FFIType {
        CInstitutionRatingViews {
            elist: self.elist.to_ffi_type(),
            num_elist: self.elist.len(),
        }
    }
}

// ── IndustryRank ──────────────────────────────────────────────────

/// One ranked industry item.
#[repr(C)]
pub struct CIndustryRankItem {
    /// Industry / sector name.
    pub name: *const c_char,
    /// Industry symbol.
    pub symbol: *const c_char,
    /// Change percentage.
    pub chg: *const c_char,
    /// Name of the leading stock.
    pub leading_name: *const c_char,
    /// Ticker of the leading stock.
    pub leading_ticker: *const c_char,
    /// Change percentage of the leading stock.
    pub leading_chg: *const c_char,
    /// Value label name.
    pub value_name: *const c_char,
    /// Value data.
    pub value_data: *const c_char,
}

pub(crate) struct CIndustryRankItemOwned {
    name: CString,
    symbol: CString,
    chg: CString,
    leading_name: CString,
    leading_ticker: CString,
    leading_chg: CString,
    value_name: CString,
    value_data: CString,
}

impl From<longbridge::fundamental::IndustryRankItem> for CIndustryRankItemOwned {
    fn from(v: longbridge::fundamental::IndustryRankItem) -> Self {
        Self {
            name: v.name.into(),
            symbol: v.symbol.into(),
            chg: v.chg.into(),
            leading_name: v.leading_name.into(),
            leading_ticker: v.leading_ticker.into(),
            leading_chg: v.leading_chg.into(),
            value_name: v.value_name.into(),
            value_data: v.value_data.into(),
        }
    }
}

impl ToFFI for CIndustryRankItemOwned {
    type FFIType = CIndustryRankItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CIndustryRankItem {
            name: self.name.to_ffi_type(),
            symbol: self.symbol.to_ffi_type(),
            chg: self.chg.to_ffi_type(),
            leading_name: self.leading_name.to_ffi_type(),
            leading_ticker: self.leading_ticker.to_ffi_type(),
            leading_chg: self.leading_chg.to_ffi_type(),
            value_name: self.value_name.to_ffi_type(),
            value_data: self.value_data.to_ffi_type(),
        }
    }
}

/// A group of ranked industry items.
#[repr(C)]
pub struct CIndustryRankGroup {
    /// Pointer to ranked items.
    pub lists: *const CIndustryRankItem,
    /// Number of items in `lists`.
    pub num_lists: usize,
}

pub(crate) struct CIndustryRankGroupOwned {
    lists: CVec<CIndustryRankItemOwned>,
}

impl From<longbridge::fundamental::IndustryRankGroup> for CIndustryRankGroupOwned {
    fn from(v: longbridge::fundamental::IndustryRankGroup) -> Self {
        Self {
            lists: v.lists.into(),
        }
    }
}

impl ToFFI for CIndustryRankGroupOwned {
    type FFIType = CIndustryRankGroup;
    fn to_ffi_type(&self) -> Self::FFIType {
        CIndustryRankGroup {
            lists: self.lists.to_ffi_type(),
            num_lists: self.lists.len(),
        }
    }
}

/// Industry rank response.
#[repr(C)]
pub struct CIndustryRankResponse {
    /// Pointer to grouped rank items.
    pub items: *const CIndustryRankGroup,
    /// Number of groups in `items`.
    pub num_items: usize,
}

pub(crate) struct CIndustryRankResponseOwned {
    items: CVec<CIndustryRankGroupOwned>,
}

impl From<longbridge::fundamental::IndustryRankResponse> for CIndustryRankResponseOwned {
    fn from(v: longbridge::fundamental::IndustryRankResponse) -> Self {
        Self {
            items: v.items.into(),
        }
    }
}

impl ToFFI for CIndustryRankResponseOwned {
    type FFIType = CIndustryRankResponse;
    fn to_ffi_type(&self) -> Self::FFIType {
        CIndustryRankResponse {
            items: self.items.to_ffi_type(),
            num_items: self.items.len(),
        }
    }
}

// ── IndustryPeers ─────────────────────────────────────────────────

/// Top-level industry info in the peers response.
#[repr(C)]
pub struct CIndustryPeersTop {
    /// Industry name.
    pub name: *const c_char,
    /// Market code.
    pub market: *const c_char,
}

pub(crate) struct CIndustryPeersTopOwned {
    name: CString,
    market: CString,
}

impl From<longbridge::fundamental::IndustryPeersTop> for CIndustryPeersTopOwned {
    fn from(v: longbridge::fundamental::IndustryPeersTop) -> Self {
        Self {
            name: v.name.into(),
            market: v.market.into(),
        }
    }
}

impl ToFFI for CIndustryPeersTopOwned {
    type FFIType = CIndustryPeersTop;
    fn to_ffi_type(&self) -> Self::FFIType {
        CIndustryPeersTop {
            name: self.name.to_ffi_type(),
            market: self.market.to_ffi_type(),
        }
    }
}

/// A node in the industry peer chain (recursive children serialised as JSON).
#[repr(C)]
pub struct CIndustryPeerNode {
    /// Node name.
    pub name: *const c_char,
    /// Node symbol.
    pub symbol: *const c_char,
    /// Number of stocks in this node.
    pub stock_num: i32,
    /// Change percentage.
    pub chg: *const c_char,
    /// Year-to-date change.
    pub ytd_chg: *const c_char,
    /// Child nodes serialised as a JSON string (may be NULL if empty).
    pub next_json: *const c_char,
}

pub(crate) struct CIndustryPeerNodeOwned {
    name: CString,
    symbol: CString,
    stock_num: i32,
    chg: CString,
    ytd_chg: CString,
    next_json: CString,
}

impl From<longbridge::fundamental::IndustryPeerNode> for CIndustryPeerNodeOwned {
    fn from(v: longbridge::fundamental::IndustryPeerNode) -> Self {
        let next_json = if v.next.is_empty() {
            String::new()
        } else {
            serde_json::to_string(&v.next).unwrap_or_default()
        };
        Self {
            name: v.name.into(),
            symbol: v.symbol.into(),
            stock_num: v.stock_num,
            chg: v.chg.into(),
            ytd_chg: v.ytd_chg.into(),
            next_json: next_json.into(),
        }
    }
}

impl ToFFI for CIndustryPeerNodeOwned {
    type FFIType = CIndustryPeerNode;
    fn to_ffi_type(&self) -> Self::FFIType {
        CIndustryPeerNode {
            name: self.name.to_ffi_type(),
            symbol: self.symbol.to_ffi_type(),
            stock_num: self.stock_num,
            chg: self.chg.to_ffi_type(),
            ytd_chg: self.ytd_chg.to_ffi_type(),
            next_json: self.next_json.to_ffi_type(),
        }
    }
}

/// Industry peer chain response.
#[repr(C)]
pub struct CIndustryPeersResponse {
    /// Top-level industry node info (NULL if absent).
    pub top: *const CIndustryPeersTop,
    /// Root peer chain node (NULL if absent).
    pub chain: *const CIndustryPeerNode,
}

pub(crate) struct CIndustryPeersResponseOwned {
    top: COption<CIndustryPeersTopOwned>,
    chain: COption<CIndustryPeerNodeOwned>,
}

impl From<longbridge::fundamental::IndustryPeersResponse> for CIndustryPeersResponseOwned {
    fn from(v: longbridge::fundamental::IndustryPeersResponse) -> Self {
        Self {
            top: v.top.into(),
            chain: v.chain.into(),
        }
    }
}

impl ToFFI for CIndustryPeersResponseOwned {
    type FFIType = CIndustryPeersResponse;
    fn to_ffi_type(&self) -> Self::FFIType {
        CIndustryPeersResponse {
            top: self.top.to_ffi_type(),
            chain: self.chain.to_ffi_type(),
        }
    }
}

// ── FinancialReportSnapshot ───────────────────────────────────────

/// A forecast metric in the financial report snapshot.
#[repr(C)]
pub struct CSnapshotForecastMetric {
    /// Actual value.
    pub value: *const c_char,
    /// Year-over-year change.
    pub yoy: *const c_char,
    /// Beat/miss description.
    pub cmp_desc: *const c_char,
    /// Consensus estimate value.
    pub est_value: *const c_char,
}

pub(crate) struct CSnapshotForecastMetricOwned {
    value: CString,
    yoy: CString,
    cmp_desc: CString,
    est_value: CString,
}

impl From<longbridge::fundamental::SnapshotForecastMetric> for CSnapshotForecastMetricOwned {
    fn from(v: longbridge::fundamental::SnapshotForecastMetric) -> Self {
        Self {
            value: v.value.into(),
            yoy: v.yoy.into(),
            cmp_desc: v.cmp_desc.into(),
            est_value: v.est_value.into(),
        }
    }
}

impl ToFFI for CSnapshotForecastMetricOwned {
    type FFIType = CSnapshotForecastMetric;
    fn to_ffi_type(&self) -> Self::FFIType {
        CSnapshotForecastMetric {
            value: self.value.to_ffi_type(),
            yoy: self.yoy.to_ffi_type(),
            cmp_desc: self.cmp_desc.to_ffi_type(),
            est_value: self.est_value.to_ffi_type(),
        }
    }
}

/// A reported metric in the financial report snapshot.
#[repr(C)]
pub struct CSnapshotReportedMetric {
    /// Actual value.
    pub value: *const c_char,
    /// Year-over-year change.
    pub yoy: *const c_char,
}

pub(crate) struct CSnapshotReportedMetricOwned {
    value: CString,
    yoy: CString,
}

impl From<longbridge::fundamental::SnapshotReportedMetric> for CSnapshotReportedMetricOwned {
    fn from(v: longbridge::fundamental::SnapshotReportedMetric) -> Self {
        Self {
            value: v.value.into(),
            yoy: v.yoy.into(),
        }
    }
}

impl ToFFI for CSnapshotReportedMetricOwned {
    type FFIType = CSnapshotReportedMetric;
    fn to_ffi_type(&self) -> Self::FFIType {
        CSnapshotReportedMetric {
            value: self.value.to_ffi_type(),
            yoy: self.yoy.to_ffi_type(),
        }
    }
}

/// Financial report snapshot (earnings snapshot) for a security.
#[repr(C)]
pub struct CFinancialReportSnapshot {
    /// Company name.
    pub name: *const c_char,
    /// Ticker code.
    pub ticker: *const c_char,
    /// Fiscal period start date.
    pub fp_start: *const c_char,
    /// Fiscal period end date.
    pub fp_end: *const c_char,
    /// Reporting currency.
    pub currency: *const c_char,
    /// Report description.
    pub report_desc: *const c_char,
    /// Forecast revenue (NULL if absent).
    pub fo_revenue: *const CSnapshotForecastMetric,
    /// Forecast EBIT (NULL if absent).
    pub fo_ebit: *const CSnapshotForecastMetric,
    /// Forecast EPS (NULL if absent).
    pub fo_eps: *const CSnapshotForecastMetric,
    /// Reported revenue (NULL if absent).
    pub fr_revenue: *const CSnapshotReportedMetric,
    /// Reported net profit (NULL if absent).
    pub fr_profit: *const CSnapshotReportedMetric,
    /// Reported operating cash flow (NULL if absent).
    pub fr_operate_cash: *const CSnapshotReportedMetric,
    /// Reported investing cash flow (NULL if absent).
    pub fr_invest_cash: *const CSnapshotReportedMetric,
    /// Reported financing cash flow (NULL if absent).
    pub fr_finance_cash: *const CSnapshotReportedMetric,
    /// Reported total assets (NULL if absent).
    pub fr_total_assets: *const CSnapshotReportedMetric,
    /// Reported total liabilities (NULL if absent).
    pub fr_total_liability: *const CSnapshotReportedMetric,
    /// ROE TTM.
    pub fr_roe_ttm: *const c_char,
    /// Profit margin.
    pub fr_profit_margin: *const c_char,
    /// Profit margin TTM.
    pub fr_profit_margin_ttm: *const c_char,
    /// Asset turnover TTM.
    pub fr_asset_turn_ttm: *const c_char,
    /// Leverage TTM.
    pub fr_leverage_ttm: *const c_char,
    /// Debt-to-assets ratio.
    pub fr_debt_assets_ratio: *const c_char,
}

pub(crate) struct CFinancialReportSnapshotOwned {
    name: CString,
    ticker: CString,
    fp_start: CString,
    fp_end: CString,
    currency: CString,
    report_desc: CString,
    fo_revenue: COption<CSnapshotForecastMetricOwned>,
    fo_ebit: COption<CSnapshotForecastMetricOwned>,
    fo_eps: COption<CSnapshotForecastMetricOwned>,
    fr_revenue: COption<CSnapshotReportedMetricOwned>,
    fr_profit: COption<CSnapshotReportedMetricOwned>,
    fr_operate_cash: COption<CSnapshotReportedMetricOwned>,
    fr_invest_cash: COption<CSnapshotReportedMetricOwned>,
    fr_finance_cash: COption<CSnapshotReportedMetricOwned>,
    fr_total_assets: COption<CSnapshotReportedMetricOwned>,
    fr_total_liability: COption<CSnapshotReportedMetricOwned>,
    fr_roe_ttm: CString,
    fr_profit_margin: CString,
    fr_profit_margin_ttm: CString,
    fr_asset_turn_ttm: CString,
    fr_leverage_ttm: CString,
    fr_debt_assets_ratio: CString,
}

impl From<longbridge::fundamental::FinancialReportSnapshot> for CFinancialReportSnapshotOwned {
    fn from(v: longbridge::fundamental::FinancialReportSnapshot) -> Self {
        Self {
            name: v.name.into(),
            ticker: v.ticker.into(),
            fp_start: v.fp_start.into(),
            fp_end: v.fp_end.into(),
            currency: v.currency.into(),
            report_desc: v.report_desc.into(),
            fo_revenue: v.fo_revenue.into(),
            fo_ebit: v.fo_ebit.into(),
            fo_eps: v.fo_eps.into(),
            fr_revenue: v.fr_revenue.into(),
            fr_profit: v.fr_profit.into(),
            fr_operate_cash: v.fr_operate_cash.into(),
            fr_invest_cash: v.fr_invest_cash.into(),
            fr_finance_cash: v.fr_finance_cash.into(),
            fr_total_assets: v.fr_total_assets.into(),
            fr_total_liability: v.fr_total_liability.into(),
            fr_roe_ttm: v.fr_roe_ttm.into(),
            fr_profit_margin: v.fr_profit_margin.into(),
            fr_profit_margin_ttm: v.fr_profit_margin_ttm.into(),
            fr_asset_turn_ttm: v.fr_asset_turn_ttm.into(),
            fr_leverage_ttm: v.fr_leverage_ttm.into(),
            fr_debt_assets_ratio: v.fr_debt_assets_ratio.into(),
        }
    }
}

impl ToFFI for CFinancialReportSnapshotOwned {
    type FFIType = CFinancialReportSnapshot;
    fn to_ffi_type(&self) -> Self::FFIType {
        CFinancialReportSnapshot {
            name: self.name.to_ffi_type(),
            ticker: self.ticker.to_ffi_type(),
            fp_start: self.fp_start.to_ffi_type(),
            fp_end: self.fp_end.to_ffi_type(),
            currency: self.currency.to_ffi_type(),
            report_desc: self.report_desc.to_ffi_type(),
            fo_revenue: self.fo_revenue.to_ffi_type(),
            fo_ebit: self.fo_ebit.to_ffi_type(),
            fo_eps: self.fo_eps.to_ffi_type(),
            fr_revenue: self.fr_revenue.to_ffi_type(),
            fr_profit: self.fr_profit.to_ffi_type(),
            fr_operate_cash: self.fr_operate_cash.to_ffi_type(),
            fr_invest_cash: self.fr_invest_cash.to_ffi_type(),
            fr_finance_cash: self.fr_finance_cash.to_ffi_type(),
            fr_total_assets: self.fr_total_assets.to_ffi_type(),
            fr_total_liability: self.fr_total_liability.to_ffi_type(),
            fr_roe_ttm: self.fr_roe_ttm.to_ffi_type(),
            fr_profit_margin: self.fr_profit_margin.to_ffi_type(),
            fr_profit_margin_ttm: self.fr_profit_margin_ttm.to_ffi_type(),
            fr_asset_turn_ttm: self.fr_asset_turn_ttm.to_ffi_type(),
            fr_leverage_ttm: self.fr_leverage_ttm.to_ffi_type(),
            fr_debt_assets_ratio: self.fr_debt_assets_ratio.to_ffi_type(),
        }
    }
}

// ── EtfAssetAllocation ────────────────────────────────────────────

/// Localized name entry (locale → name)
#[repr(C)]
pub struct CLocaleName {
    /// Locale (e.g. `zh-CN`)
    pub locale: *const c_char,
    /// Localized name
    pub name: *const c_char,
}

pub(crate) struct CLocaleNameOwned {
    locale: CString,
    name: CString,
}

impl From<(String, String)> for CLocaleNameOwned {
    fn from((locale, name): (String, String)) -> Self {
        Self {
            locale: locale.into(),
            name: name.into(),
        }
    }
}

impl ToFFI for CLocaleNameOwned {
    type FFIType = CLocaleName;
    fn to_ffi_type(&self) -> Self::FFIType {
        CLocaleName {
            locale: self.locale.to_ffi_type(),
            name: self.name.to_ffi_type(),
        }
    }
}

/// Holding detail of an ETF asset allocation element (holdings only)
#[repr(C)]
pub struct CHoldingDetail {
    /// Industry ID
    pub industry_id: *const c_char,
    /// Industry name
    pub industry_name: *const c_char,
    /// Index counter ID (e.g. `BK/US/CP99000`)
    pub index: *const c_char,
    /// Index name
    pub index_name: *const c_char,
    /// Holding type (e.g. `E` for stock)
    pub holding_type: *const c_char,
    /// Holding type name
    pub holding_type_name: *const c_char,
}

pub(crate) struct CHoldingDetailOwned {
    industry_id: CString,
    industry_name: CString,
    index: CString,
    index_name: CString,
    holding_type: CString,
    holding_type_name: CString,
}

impl From<HoldingDetail> for CHoldingDetailOwned {
    fn from(v: HoldingDetail) -> Self {
        Self {
            industry_id: v.industry_id.into(),
            industry_name: v.industry_name.into(),
            index: v.index.into(),
            index_name: v.index_name.into(),
            holding_type: v.holding_type.into(),
            holding_type_name: v.holding_type_name.into(),
        }
    }
}

impl ToFFI for CHoldingDetailOwned {
    type FFIType = CHoldingDetail;
    fn to_ffi_type(&self) -> Self::FFIType {
        CHoldingDetail {
            industry_id: self.industry_id.to_ffi_type(),
            industry_name: self.industry_name.to_ffi_type(),
            index: self.index.to_ffi_type(),
            index_name: self.index_name.to_ffi_type(),
            holding_type: self.holding_type.to_ffi_type(),
            holding_type_name: self.holding_type_name.to_ffi_type(),
        }
    }
}

/// One element of an ETF asset allocation group
#[repr(C)]
pub struct CAssetAllocationItem {
    /// Element name
    pub name: *const c_char,
    /// Security code (holdings only, e.g. `NVDA`)
    pub code: *const c_char,
    /// Position ratio (e.g. `0.0861114`)
    pub position_ratio: *const c_char,
    /// Security symbol (holdings only, e.g. `NVDA.US`)
    pub symbol: *const c_char,
    /// Pointer to array of localized name entries
    pub name_locales: *const CLocaleName,
    /// Number of elements in the localized name array
    pub num_name_locales: usize,
    /// Holding detail (holdings only, maybe null)
    pub holding_detail: *const CHoldingDetail,
}

pub(crate) struct CAssetAllocationItemOwned {
    name: CString,
    code: CString,
    position_ratio: CString,
    symbol: CString,
    name_locales: CVec<CLocaleNameOwned>,
    holding_detail: COption<CHoldingDetailOwned>,
}

impl From<AssetAllocationItem> for CAssetAllocationItemOwned {
    fn from(v: AssetAllocationItem) -> Self {
        let mut name_locales = v.name_locales.into_iter().collect::<Vec<_>>();
        name_locales.sort();
        Self {
            name: v.name.into(),
            code: v.code.into(),
            position_ratio: v.position_ratio.into(),
            symbol: v.symbol.into(),
            name_locales: name_locales.into(),
            holding_detail: v.holding_detail.into(),
        }
    }
}

impl ToFFI for CAssetAllocationItemOwned {
    type FFIType = CAssetAllocationItem;
    fn to_ffi_type(&self) -> Self::FFIType {
        CAssetAllocationItem {
            name: self.name.to_ffi_type(),
            code: self.code.to_ffi_type(),
            position_ratio: self.position_ratio.to_ffi_type(),
            symbol: self.symbol.to_ffi_type(),
            name_locales: self.name_locales.to_ffi_type(),
            num_name_locales: self.name_locales.len(),
            holding_detail: self.holding_detail.to_ffi_type(),
        }
    }
}

/// One ETF asset allocation group (grouped by element type)
#[repr(C)]
pub struct CAssetAllocationGroup {
    /// Report date (e.g. `20260601`)
    pub report_date: *const c_char,
    /// Element type of this group
    pub asset_type: CElementType,
    /// Pointer to array of elements
    pub lists: *const CAssetAllocationItem,
    /// Number of elements in the array
    pub num_lists: usize,
}

pub(crate) struct CAssetAllocationGroupOwned {
    report_date: CString,
    asset_type: ElementType,
    lists: CVec<CAssetAllocationItemOwned>,
}

impl From<AssetAllocationGroup> for CAssetAllocationGroupOwned {
    fn from(v: AssetAllocationGroup) -> Self {
        Self {
            report_date: v.report_date.into(),
            asset_type: v.asset_type,
            lists: v.lists.into(),
        }
    }
}

impl ToFFI for CAssetAllocationGroupOwned {
    type FFIType = CAssetAllocationGroup;
    fn to_ffi_type(&self) -> Self::FFIType {
        CAssetAllocationGroup {
            report_date: self.report_date.to_ffi_type(),
            asset_type: self.asset_type.into(),
            lists: self.lists.to_ffi_type(),
            num_lists: self.lists.len(),
        }
    }
}

/// ETF asset allocation response
#[repr(C)]
pub struct CAssetAllocationResponse {
    /// Pointer to array of asset allocation groups
    pub info: *const CAssetAllocationGroup,
    /// Number of elements in the array
    pub num_info: usize,
}

pub(crate) struct CAssetAllocationResponseOwned {
    info: CVec<CAssetAllocationGroupOwned>,
}

impl From<AssetAllocationResponse> for CAssetAllocationResponseOwned {
    fn from(v: AssetAllocationResponse) -> Self {
        Self {
            info: v.info.into(),
        }
    }
}

impl ToFFI for CAssetAllocationResponseOwned {
    type FFIType = CAssetAllocationResponse;
    fn to_ffi_type(&self) -> Self::FFIType {
        CAssetAllocationResponse {
            info: self.info.to_ffi_type(),
            num_info: self.info.len(),
        }
    }
}
