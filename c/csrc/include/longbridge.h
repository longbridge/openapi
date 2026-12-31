#ifndef _LONGBRIDGE_H_
#define _LONGBRIDGE_H_

#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

/**
 * Quote
 */
#define LB_SUBFLAGS_QUOTE 1

/**
 * Depth
 */
#define LB_SUBFLAGS_DEPTH 2

/**
 * Broker
 */
#define LB_SUBFLAGS_BROKER 4

/**
 * Trade
 */
#define LB_SUBFLAGS_TRADE 8

/**
 * US stock options
 */
#define LB_DERIVATIVE_TYPE_OPTION 1

/**
 * HK warrants
 */
#define LB_DERIVATIVE_TYPE_WARRANT 2

/**
 * Update name of watchlist group
 */
#define LB_WATCHLIST_GROUP_NAME 1

/**
 * Update securities of watchlist group
 */
#define LB_WATCHLIST_GROUP_SECURITIES 2

/**
 * Kind of a [`crate::agent_context::types::CConversationStreamEvent`]. Only
 * the field matching this kind is non-null, all others are null.
 */
typedef enum lb_conversation_stream_event_type_t {
  /**
   * The run has started; `chat_started` is non-null
   */
  ChatStarted,
  /**
   * Observed right after `ChatStarted` on every run seen so far;
   * `workflow_started` is non-null
   */
  WorkflowStarted,
  /**
   * An incremental piece of the answer; `message` is non-null
   */
  Message,
  /**
   * A heartbeat with no payload, observed at arbitrary points in the
   * stream (including in between `Message` chunks); every field below is
   * null
   */
  Ping,
  /**
   * The Agent has entered the reasoning phase; `thinking_started` is
   * non-null
   */
  ThinkingStarted,
  /**
   * The reasoning phase is over; `thinking_finished` is non-null
   */
  ThinkingFinished,
  /**
   * An ordinary tool call has started; `node_tool_use_started` is
   * non-null
   */
  NodeToolUseStarted,
  /**
   * An ordinary tool call has ended; `node_tool_use_finished` is
   * non-null
   */
  NodeToolUseFinished,
  /**
   * The Agent has spawned a subagent to work on a sub-task;
   * `subagent_started` is non-null
   */
  SubagentStarted,
  /**
   * The subagent has called one of its own tools; `subagent_progress` is
   * non-null
   */
  SubagentProgress,
  /**
   * The subagent has finished its sub-task; `subagent_finished` is
   * non-null
   */
  SubagentFinished,
  /**
   * The Agent has delegated to another Agent as a tool;
   * `agent_tool_started` is non-null
   */
  AgentToolStarted,
  /**
   * The delegated Agent has called one of its own tools;
   * `agent_tool_progress` is non-null
   */
  AgentToolProgress,
  /**
   * The delegated Agent's run has finished; `agent_tool_finished` is
   * non-null
   */
  AgentToolFinished,
  /**
   * The run is paused: the Agent needs more information or confirmation
   * from you; `human_interaction_required` is non-null. Unlike
   * `WorkflowFinished`, this is emitted instead of (never alongside)
   * `WorkflowFinished` for the same run
   */
  HumanInteractionRequired,
  /**
   * Sensitive content in the user query was masked before processing;
   * `query_masked` is non-null
   */
  QueryMasked,
  /**
   * The Agent created or updated its task plan; `plan_changed` is
   * non-null
   */
  PlanChanged,
  /**
   * A context-compression pass has started; `context_compress_started`
   * is non-null
   */
  ContextCompressStarted,
  /**
   * The context-compression pass has finished;
   * `context_compress_finished` is non-null
   */
  ContextCompressFinished,
  /**
   * Observed once all `Message` events for this round have been sent;
   * `chat_finished` is non-null
   */
  ChatFinished,
  /**
   * The run finished successfully, with a failure, or stopped by the
   * user; `workflow_finished` is non-null. Never emitted for an
   * interrupted run — see `HumanInteractionRequired` for that case
   */
  WorkflowFinished,
  /**
   * The server auto-generating a short title for the conversation;
   * `chat_title_updated` is non-null
   */
  ChatTitleUpdated,
  /**
   * An event type not recognized by this SDK version; `other_json` is
   * non-null and contains the raw event JSON
   */
  Other,
} lb_conversation_stream_event_type_t;

/**
 * Final run status of a conversation
 */
typedef enum lb_conversation_status_t {
  /**
   * The run completed successfully
   */
  ConversationStatusSucceeded,
  /**
   * The run is paused, waiting for
   * `lb_agent_context_continue_conversation`/
   * `lb_agent_context_continue_conversation_streamed`
   */
  ConversationStatusInterrupted,
  /**
   * The run failed
   */
  ConversationStatusFailed,
  /**
   * The run was stopped
   */
  ConversationStatusStopped,
} lb_conversation_status_t;

/**
 * Alert trigger condition
 */
typedef enum lb_alert_condition_t {
  /**
   * Price rises above threshold
   */
  AlertConditionPriceRise,
  /**
   * Price falls below threshold
   */
  AlertConditionPriceFall,
  /**
   * Percentage rises above threshold
   */
  AlertConditionPercentRise,
  /**
   * Percentage falls below threshold
   */
  AlertConditionPercentFall,
} lb_alert_condition_t;

/**
 * Alert notification frequency
 */
typedef enum lb_alert_frequency_t {
  /**
   * Trigger at most once per day
   */
  AlertFrequencyDaily,
  /**
   * Trigger every time the condition is met
   */
  AlertFrequencyEveryTime,
  /**
   * Trigger only the first time
   */
  AlertFrequencyOnce,
} lb_alert_frequency_t;

/**
 * State of a stock transfer-in application
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_stock_transfer_in_state_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  StockTransferInStateUnknown,
  /**
   * Submitted (server code 0)
   */
  StockTransferInStateSubmitted,
  /**
   * Cancelled (server code 1)
   */
  StockTransferInStateCancelled,
  /**
   * Completed (server code 3)
   */
  StockTransferInStateCompleted,
  /**
   * Processing (server code 5)
   */
  StockTransferInStateProcessing,
  /**
   * Partially completed (server code 7)
   */
  StockTransferInStatePartiallyCompleted,
  /**
   * Failed (server code 8)
   */
  StockTransferInStateFailed,
} lb_stock_transfer_in_state_t;

/**
 * State of a stock transfer-out application
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_stock_transfer_out_state_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  StockTransferOutStateUnknown,
  /**
   * Submitted (the only state that can still be cancelled) (server code 0)
   */
  StockTransferOutStateSubmitted,
  /**
   * Processing (server code 1)
   */
  StockTransferOutStateProcessing,
  /**
   * Executing (server code 2)
   */
  StockTransferOutStateExecuting,
  /**
   * Completed (server code 3)
   */
  StockTransferOutStateCompleted,
  /**
   * Cancelled (server code 4)
   */
  StockTransferOutStateCancelled,
  /**
   * Partially completed (server code 5)
   */
  StockTransferOutStatePartiallyCompleted,
  /**
   * Failed (server code 6)
   */
  StockTransferOutStateFailed,
  /**
   * Rejected (server code 7)
   */
  StockTransferOutStateRejected,
} lb_stock_transfer_out_state_t;

/**
 * Type of a reward record
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_reward_type_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  RewardTypeUnknown,
  /**
   * Cash reward (server code 0)
   */
  RewardTypeCash,
  /**
   * Gift (prize) (server code 1)
   */
  RewardTypeGift,
  /**
   * Coupon (server code 2)
   */
  RewardTypeCoupon,
  /**
   * Task reward (server code 3)
   */
  RewardTypeTask,
} lb_reward_type_t;

/**
 * Which orders of a coupon to list
 */
typedef enum lb_coupon_order_type_t {
  /**
   * Orders the coupon is locked to (in progress)
   */
  CouponOrderTypeLocked,
  /**
   * Orders whose rebate has been settled
   */
  CouponOrderTypeSettled,
} lb_coupon_order_type_t;

/**
 * State of a deposit record
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_deposit_state_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  DepositStateUnknown,
  /**
   * Processing (server code 0)
   */
  DepositStateProcessing,
  /**
   * Credited to the account (server code 1)
   */
  DepositStateCredited,
  /**
   * Failed (server code 2)
   */
  DepositStateFailed,
  /**
   * Cancelled (server code 3)
   */
  DepositStateCancelled,
  /**
   * Invalidated (server code 4)
   */
  DepositStateInvalidated,
  /**
   * Rejected (server code 5)
   */
  DepositStateRejected,
} lb_deposit_state_t;

/**
 * Financial calendar event category
 */
typedef enum lb_calendar_category_t {
  /**
   * Earnings reports
   */
  CalendarCategoryReport,
  /**
   * Dividend announcements
   */
  CalendarCategoryDividend,
  /**
   * Stock splits
   */
  CalendarCategorySplit,
  /**
   * IPOs
   */
  CalendarCategoryIpo,
  /**
   * Macro-economic data
   */
  CalendarCategoryMacroData,
  /**
   * Market closure days
   */
  CalendarCategoryClosed,
  /**
   * Shareholder / analyst meetings
   */
  CalendarCategoryMeeting,
  /**
   * Stock consolidations / mergers
   */
  CalendarCategoryMerge,
} lb_calendar_category_t;

/**
 * Pagination direction for finance_calendar (the `next` query parameter)
 */
typedef enum lb_calendar_page_direction_t {
  /**
   * Page towards later dates
   */
  CalendarPageDirectionLater,
  /**
   * Page towards earlier dates
   */
  CalendarPageDirectionEarlier,
} lb_calendar_page_direction_t;

/**
 * Language identifer
 */
typedef enum lb_language_t {
  /**
   * zh-CN
   */
  Language_ZH_CN,
  /**
   * zh-HK
   */
  Language_ZH_HK,
  /**
   * en
   */
  Language_EN,
} lb_language_t;

/**
 * Language identifer
 */
typedef enum lb_push_candlestick_mode_t {
  /**
   * Real-time
   */
  PushCandlestickMode_Realtime,
  /**
   * Confirmed
   */
  PushCandlestickMode_Confirmed,
} lb_push_candlestick_mode_t;

/**
 * Transport used by the quote pull APIs
 */
typedef enum lb_quote_transport_t {
  /**
   * Send pull requests over the quote WebSocket connection (default)
   */
  QuoteTransport_WebSocket,
  /**
   * Send pull requests over HTTP (`POST /quote/...`) where the API has a
   * REST equivalent, falling back to the WebSocket for the rest. Using
   * only HTTP-backed APIs never opens a WebSocket connection.
   */
  QuoteTransport_Http,
} lb_quote_transport_t;

/**
 * DCA investment frequency
 */
typedef enum lb_dca_frequency_t {
  /**
   * Invest every trading day
   */
  DcaFrequencyDaily,
  /**
   * Invest once per week
   */
  DcaFrequencyWeekly,
  /**
   * Invest every two weeks
   */
  DcaFrequencyFortnightly,
  /**
   * Invest once per month
   */
  DcaFrequencyMonthly,
} lb_dca_frequency_t;

/**
 * Error kind
 */
typedef enum lb_error_kind_t {
  /**
   * HTTP error
   */
  ErrorKindHttp,
  /**
   * OpenAPI error
   */
  ErrorKindOpenApi,
  /**
   * Other error
   */
  ErrorKindOther,
  /**
   * OAuth error
   */
  ErrorKindOAuth,
} lb_error_kind_t;

/**
 * Financial report kind
 */
typedef enum lb_financial_report_kind_t {
  /**
   * Income statement
   */
  FinancialReportKindIncomeStatement,
  /**
   * Balance sheet
   */
  FinancialReportKindBalanceSheet,
  /**
   * Cash flow statement
   */
  FinancialReportKindCashFlow,
  /**
   * All statements (default)
   */
  FinancialReportKindAll,
} lb_financial_report_kind_t;

/**
 * Market type
 */
typedef enum lb_market_t {
  /**
   * Unknown
   */
  MarketUnknown,
  /**
   * US market
   */
  MarketUS,
  /**
   * HK market
   */
  MarketHK,
  /**
   * CN market
   */
  MarketCN,
  /**
   * SG market
   */
  MarketSG,
  /**
   * Crypto market
   */
  MarketCrypto,
} lb_market_t;

/**
 * Ranking indicator for industry rank
 */
typedef enum lb_industry_rank_indicator_t {
  /**
   * Leading gainer
   */
  IndustryRankIndicatorLeadingGainer,
  /**
   * Today's trend
   */
  IndustryRankIndicatorTodayTrend,
  /**
   * Popularity
   */
  IndustryRankIndicatorPopularity,
  /**
   * Market capitalisation
   */
  IndustryRankIndicatorMarketCap,
  /**
   * Revenue
   */
  IndustryRankIndicatorRevenue,
  /**
   * Revenue growth
   */
  IndustryRankIndicatorRevenueGrowth,
  /**
   * Net profit
   */
  IndustryRankIndicatorNetProfit,
  /**
   * Net profit growth
   */
  IndustryRankIndicatorNetProfitGrowth,
} lb_industry_rank_indicator_t;

/**
 * Sort mode for industry rank
 */
typedef enum lb_industry_rank_sort_type_t {
  /**
   * Rank by the single selected indicator
   */
  IndustryRankSortTypeSingle,
  /**
   * Rank by a composite of several indicators
   */
  IndustryRankSortTypeMulti,
} lb_industry_rank_sort_type_t;

/**
 * Broker holding lookback period
 */
typedef enum lb_broker_holding_period_t {
  /**
   * 1 recent trading day
   */
  BrokerHoldingPeriodRct1,
  /**
   * 5 recent trading days
   */
  BrokerHoldingPeriodRct5,
  /**
   * 20 recent trading days
   */
  BrokerHoldingPeriodRct20,
  /**
   * 60 recent trading days
   */
  BrokerHoldingPeriodRct60,
} lb_broker_holding_period_t;

/**
 * A/H premium K-line period
 */
typedef enum lb_ah_premium_period_t {
  /**
   * 1-minute
   */
  AhPremiumPeriodMin1,
  /**
   * 5-minute
   */
  AhPremiumPeriodMin5,
  /**
   * 15-minute
   */
  AhPremiumPeriodMin15,
  /**
   * 30-minute
   */
  AhPremiumPeriodMin30,
  /**
   * 60-minute
   */
  AhPremiumPeriodMin60,
  /**
   * Daily
   */
  AhPremiumPeriodDay,
  /**
   * Weekly
   */
  AhPremiumPeriodWeek,
  /**
   * Monthly
   */
  AhPremiumPeriodMonth,
  /**
   * Yearly
   */
  AhPremiumPeriodYear,
} lb_ah_premium_period_t;

/**
 * Trade status
 */
typedef enum lb_trade_status_t {
  /**
   * Normal
   */
  TradeStatusNormal,
  /**
   * Suspension
   */
  TradeStatusHalted,
  /**
   * Delisted
   */
  TradeStatusDelisted,
  /**
   * Fuse
   */
  TradeStatusFuse,
  /**
   * Papare List
   */
  TradeStatusPrepareList,
  /**
   * Code Moved
   */
  TradeStatusCodeMoved,
  /**
   * To Be Opened
   */
  TradeStatusToBeOpened,
  /**
   * Split Stock Halts
   */
  TradeStatusSplitStockHalts,
  /**
   * Expired
   */
  TradeStatusExpired,
  /**
   * Warrant To BeListed
   */
  TradeStatusWarrantPrepareList,
  /**
   * Suspend
   */
  TradeStatusSuspendTrade,
} lb_trade_status_t;

/**
 * Trade session
 */
typedef enum lb_trade_session_t {
  /**
   * Trading
   */
  TradeSessionIntraday,
  /**
   * Pre-Trading
   */
  TradeSessionPre,
  /**
   * Post-Trading
   */
  TradeSessionPost,
  /**
   * Post-Trading
   */
  TradeSessionOvernight,
} lb_trade_session_t;

/**
 * Trade direction
 */
typedef enum lb_trade_direction_t {
  /**
   * Neutral
   */
  TradeDirectionNeutral,
  /**
   * Down
   */
  TradeDirectionDown,
  /**
   * Up
   */
  TradeDirectionUp,
} lb_trade_direction_t;

/**
 * Candlestick period
 */
typedef enum lb_period_t {
  /**
   * Unknown
   */
  PeriodUnknown,
  /**
   * One Minute
   */
  PeriodMin1,
  /**
   * Two Minutes
   */
  PeriodMin2,
  /**
   * Three Minutes
   */
  PeriodMin3,
  /**
   * Five Minutes
   */
  PeriodMin5,
  /**
   * Ten Minutes
   */
  PeriodMin10,
  /**
   * Fifteen Minutes
   */
  PeriodMin15,
  /**
   * Twenty Minutes
   */
  PeriodMin20,
  /**
   * Thirty Minutes
   */
  PeriodMin30,
  /**
   * Forty-Five Minutes
   */
  PeriodMin45,
  /**
   * One Hour
   */
  PeriodMin60,
  /**
   * Two Hours
   */
  PeriodMin120,
  /**
   * Three Hours
   */
  PeriodMin180,
  /**
   * Four Hours
   */
  PeriodMin240,
  /**
   * Daily
   */
  PeriodDay,
  /**
   * Weekly
   */
  PeriodWeek,
  /**
   * Monthly
   */
  PeriodMonth,
  /**
   * Quarterly
   */
  PeriodQuarter,
  /**
   * Yearly
   */
  PeriodYear,
} lb_period_t;

/**
 * Trade sessions
 */
typedef enum lb_trade_sessions_t {
  /**
   * Intraday
   */
  TradeSessionsIntraday = 0,
  /**
   * All
   */
  TradeSessionsAll = 100,
} lb_trade_sessions_t;

/**
 * Adjust type
 */
typedef enum lb_adjust_type_t {
  /**
   * Actual
   */
  AdjustTypeNoAdjust,
  /**
   * Adjust forward
   */
  AdjustTypeForward,
} lb_adjust_type_t;

/**
 * Warrant sort by
 */
typedef enum lb_warrant_sort_by_t {
  /**
   * Last done
   */
  WarrantSortByLastDone,
  /**
   * Change rate
   */
  WarrantSortByChangeRate,
  /**
   * Change value
   */
  WarrantSortByChangeValue,
  /**
   * Volume
   */
  WarrantSortByVolume,
  /**
   * Turnover
   */
  WarrantSortByTurnover,
  /**
   * Expiry date
   */
  WarrantSortByExpiryDate,
  /**
   * Strike price
   */
  WarrantSortByStrikePrice,
  /**
   * Upper strike price
   */
  WarrantSortByUpperStrikePrice,
  /**
   * Lower strike price
   */
  WarrantSortByLowerStrikePrice,
  /**
   * Outstanding quantity
   */
  WarrantSortByOutstandingQuantity,
  /**
   * Outstanding ratio
   */
  WarrantSortByOutstandingRatio,
  /**
   * Premium
   */
  WarrantSortByPremium,
  /**
   * In/out of the bound
   */
  WarrantSortByItmOtm,
  /**
   * Implied volatility
   */
  WarrantSortByImpliedVolatility,
  /**
   * Greek value delta
   */
  WarrantSortByDelta,
  /**
   * Call price
   */
  WarrantSortByCallPrice,
  /**
   * Price interval from the call price
   */
  WarrantSortByToCallPrice,
  /**
   * Effective leverage
   */
  WarrantSortByEffectiveLeverage,
  /**
   * Leverage ratio
   */
  WarrantSortByLeverageRatio,
  /**
   * Conversion ratio
   */
  WarrantSortByConversionRatio,
  /**
   * Breakeven point
   */
  WarrantSortByBalancePoint,
  /**
   * Status
   */
  WarrantSortByStatus,
} lb_warrant_sort_by_t;

/**
 * Sort order type
 */
typedef enum lb_sort_order_type_t {
  /**
   * Ascending
   */
  SortOrderAscending,
  /**
   * Descending
   */
  SortOrderDescending,
} lb_sort_order_type_t;

/**
 * Warrant type
 */
typedef enum lb_warrant_type_t {
  /**
   * Unknown
   */
  WarrantTypeUnknown,
  /**
   * Put
   */
  WarrantTypePut,
  /**
   * Call
   */
  WarrantTypeCall,
  /**
   * Bull
   */
  WarrantTypeBull,
  /**
   * Bear
   */
  WarrantTypeBear,
  /**
   * Inline
   */
  WarrantTypeInline,
} lb_warrant_type_t;

/**
 * Filter warrant expiry date type
 */
typedef enum lb_filter_warrant_expiry_date_t {
  /**
   * Less than 3 months
   */
  WarrantExpiryDate_LT_3,
  /**
   * 3 - 6 months
   */
  WarrantExpiryDate_Between_3_6,
  /**
   * 6 - 12 months
   */
  WarrantExpiryDate_Between_6_12,
  /**
   * Greater than 12 months
   */
  WarrantExpiryDate_GT_12,
} lb_filter_warrant_expiry_date_t;

/**
 * Filter warrant in/out of the bounds type
 */
typedef enum lb_filter_warrant_in_out_bounds_type_t {
  /**
   * In bounds
   */
  WarrantInOutBoundsType_In,
  /**
   * Out bounds
   */
  WarrantInOutBoundsType_Out,
} lb_filter_warrant_in_out_bounds_type_t;

/**
 * Warrant status
 */
typedef enum lb_warrant_status_t {
  /**
   * Unknown
   */
  WarrantStatusUnknown,
  /**
   * Suspend
   */
  WarrantStatusSuspend,
  /**
   * Prepare List
   */
  WarrantStatusPrepareList,
  /**
   * Normal
   */
  WarrantStatusNormal,
} lb_warrant_status_t;

/**
 * Calc index
 */
typedef enum lb_calc_index_t {
  /**
   * Latest price
   */
  CalcIndexLastDone,
  /**
   * Change value
   */
  CalcIndexChangeValue,
  /**
   * Change rate
   */
  CalcIndexChangeRate,
  /**
   * Volume
   */
  CalcIndexVolume,
  /**
   * Turnover
   */
  CalcIndexTurnover,
  /**
   * Year-to-date change ratio
   */
  CalcIndexYtdChangeRate,
  /**
   * Turnover rate
   */
  CalcIndexTurnoverRate,
  /**
   * Total market value
   */
  CalcIndexTotalMarketValue,
  /**
   * Capital flow
   */
  CalcIndexCapitalFlow,
  /**
   * Amplitude
   */
  CalcIndexAmplitude,
  /**
   * Volume ratio
   */
  CalcIndexVolumeRatio,
  /**
   * PE (TTM)
   */
  CalcIndexPeTtmRatio,
  /**
   * PB
   */
  CalcIndexPbRatio,
  /**
   * Dividend ratio (TTM)
   */
  CalcIndexDividendRatioTtm,
  /**
   * Five days change ratio
   */
  CalcIndexFiveDayChangeRate,
  /**
   * Ten days change ratio
   */
  CalcIndexTenDayChangeRate,
  /**
   * Half year change ratio
   */
  CalcIndexHalfYearChangeRate,
  /**
   * Five minutes change ratio
   */
  CalcIndexFiveMinutesChangeRate,
  /**
   * Expiry date
   */
  CalcIndexExpiryDate,
  /**
   * Strike price
   */
  CalcIndexStrikePrice,
  /**
   * Upper bound price
   */
  CalcIndexUpperStrikePrice,
  /**
   * Lower bound price
   */
  CalcIndexLowerStrikePrice,
  /**
   * Outstanding quantity
   */
  CalcIndexOutstandingQty,
  /**
   * Outstanding ratio
   */
  CalcIndexOutstandingRatio,
  /**
   * Premium
   */
  CalcIndexPremium,
  /**
   * In/out of the bound
   */
  CalcIndexItmOtm,
  /**
   * Implied volatility
   */
  CalcIndexImpliedVolatility,
  /**
   * Warrant delta
   */
  CalcIndexWarrantDelta,
  /**
   * Call price
   */
  CalcIndexCallPrice,
  /**
   * Price interval from the call price
   */
  CalcIndexToCallPrice,
  /**
   * Effective leverage
   */
  CalcIndexEffectiveLeverage,
  /**
   * Leverage ratio
   */
  CalcIndexLeverageRatio,
  /**
   * Conversion ratio
   */
  CalcIndexConversionRatio,
  /**
   * Breakeven point
   */
  CalcIndexBalancePoint,
  /**
   * Open interest
   */
  CalcIndexOpenInterest,
  /**
   * Delta
   */
  CalcIndexDelta,
  /**
   * Gamma
   */
  CalcIndexGamma,
  /**
   * Theta
   */
  CalcIndexTheta,
  /**
   * Vega
   */
  CalcIndexVega,
  /**
   * Rho
   */
  CalcIndexRho,
} lb_calc_index_t;

/**
 * Trade session
 */
typedef enum lb_securities_update_mode_t {
  /**
   * Add securities
   */
  SecuritiesUpdateModeAdd,
  /**
   * Remove securities
   */
  SecuritiesUpdateModeRemove,
  /**
   * Replace securities
   */
  SecuritiesUpdateModeReplace,
} lb_securities_update_mode_t;

/**
 * Security list category
 */
typedef enum lb_security_list_category_t {
  /**
   * Overnight
   */
  SecurityListCategoryOvernight,
} lb_security_list_category_t;

/**
 * Order side
 */
typedef enum lb_order_side_t {
  /**
   * Unknown
   */
  OrderSideUnknown,
  /**
   * Buy
   */
  OrderSideBuy,
  /**
   * Sell
   */
  OrderSideSell,
} lb_order_side_t;

/**
 * Order type
 */
typedef enum lb_order_type_t {
  /**
   * Unknown
   */
  OrderTypeUnknown,
  /**
   * Limit Order
   */
  OrderTypeLO,
  /**
   * Enhanced Limit Order
   */
  OrderTypeELO,
  /**
   * Market Order
   */
  OrderTypeMO,
  /**
   * At-auction Order
   */
  OrderTypeAO,
  /**
   * At-auction Limit Order
   */
  OrderTypeALO,
  /**
   * Odd Lots
   */
  OrderTypeODD,
  /**
   * Limit If Touched
   */
  OrderTypeLIT,
  /**
   * Market If Touched
   */
  OrderTypeMIT,
  /**
   * Trailing Limit If Touched (Trailing Amount)
   */
  OrderTypeTSLPAMT,
  /**
   * Trailing Limit If Touched (Trailing Percent)
   */
  OrderTypeTSLPPCT,
  /**
   * Trailing Market If Touched (Trailing Amount)
   */
  OrderTypeTSMAMT,
  /**
   * Trailing Market If Touched (Trailing Percent)
   */
  OrderTypeTSMPCT,
  /**
   * Special Limit Order
   */
  OrderTypeSLO,
} lb_order_type_t;

/**
 * Order status
 */
typedef enum lb_order_status_t {
  /**
   * Unknown
   */
  OrderStatusUnknown,
  /**
   * Not reported
   */
  OrderStatusNotReported,
  /**
   * Not reported (Replaced Order)
   */
  OrderStatusReplacedNotReported,
  /**
   * Not reported (Protected Order)
   */
  OrderStatusProtectedNotReported,
  /**
   * Not reported (Conditional Order)
   */
  OrderStatusVarietiesNotReported,
  /**
   * Filled
   */
  OrderStatusFilled,
  /**
   * Wait To New
   */
  OrderStatusWaitToNew,
  /**
   * New
   */
  OrderStatusNew,
  /**
   * Wait To Replace
   */
  OrderStatusWaitToReplace,
  /**
   * Pending Replace
   */
  OrderStatusPendingReplace,
  /**
   * Replaced
   */
  OrderStatusReplaced,
  /**
   * Partial Filled
   */
  OrderStatusPartialFilled,
  /**
   * Wait To Cancel
   */
  OrderStatusWaitToCancel,
  /**
   * Pending Cancel
   */
  OrderStatusPendingCancel,
  /**
   * Rejected
   */
  OrderStatusRejected,
  /**
   * Canceled
   */
  OrderStatusCanceled,
  /**
   * Expired
   */
  OrderStatusExpired,
  /**
   * Partial Withdrawal
   */
  OrderStatusPartialWithdrawal,
  /**
   * Monitoring (Time-Conditional Order)
   */
  OrderStatusDelayedNotReported,
} lb_order_status_t;

/**
 * Order tag
 */
typedef enum lb_order_tag_t {
  /**
   * Unknown
   */
  OrderTagUnknown,
  /**
   * Normal Order
   */
  OrderTagNormal,
  /**
   * Long term Order
   */
  OrderTagLongTerm,
  /**
   * Grey Order
   */
  OrderTagGrey,
} lb_order_tag_t;

/**
 * Order tag
 */
typedef enum lb_trigger_status_t {
  /**
   * Unknown
   */
  TriggerStatusUnknown,
  /**
   * Deactive
   */
  TriggerStatusDeactive,
  /**
   * Active
   */
  TriggerStatusActive,
  /**
   * Released
   */
  TriggerStatusReleased,
} lb_trigger_status_t;

/**
 * Multi-leg strategy
 */
typedef enum CMultiLegStrategy {
  /**
   * Unknown
   */
  MultiLegStrategyUnknown,
  /**
   * Covered call (covered stock)
   */
  MultiLegStrategyCoveredCall,
  /**
   * Covered put (covered stock)
   */
  MultiLegStrategyCoveredPut,
  /**
   * Vertical call spread
   */
  MultiLegStrategyVerticalCallSpread,
  /**
   * Vertical put spread
   */
  MultiLegStrategyVerticalPutSpread,
  /**
   * Collar
   */
  MultiLegStrategyCollar,
  /**
   * Straddle
   */
  MultiLegStrategyStraddle,
  /**
   * Strangle
   */
  MultiLegStrategyStrangle,
  /**
   * Calendar call spread
   */
  MultiLegStrategyCalendarCallSpread,
  /**
   * Calendar put spread
   */
  MultiLegStrategyCalendarPutSpread,
} CMultiLegStrategy;

/**
 * Multi-leg position direction
 */
typedef enum CMultiLegPosition {
  /**
   * Unknown
   */
  MultiLegPositionUnknown,
  /**
   * Long
   */
  MultiLegPositionLong,
  /**
   * Short
   */
  MultiLegPositionShort,
} CMultiLegPosition;

/**
 * Option contract type
 */
typedef enum CContractDirection {
  /**
   * Unknown
   */
  ContractDirectionUnknown,
  /**
   * Call
   */
  ContractDirectionCall,
  /**
   * Put
   */
  ContractDirectionPut,
} CContractDirection;

/**
 * Topic type
 */
typedef enum lb_topic_type_t {
  /**
   * Trading
   */
  TopicPrivate,
} lb_topic_type_t;

/**
 * Attached order type
 */
typedef enum CAttachedOrderType {
  /**
   * Unknown
   */
  AttachedOrderTypeUnknown = 0,
  /**
   * Take profit
   */
  AttachedOrderTypeProfitTaker = 1,
  /**
   * Stop loss
   */
  AttachedOrderTypeStopLoss = 2,
  /**
   * Bracket order
   */
  AttachedOrderTypeBracket = 3,
} CAttachedOrderType;

/**
 * Time in force Type
 */
typedef enum lb_time_in_force_type_t {
  /**
   * Unknown
   */
  TimeInForceUnknown,
  /**
   * Day Order
   */
  TimeInForceDay,
  /**
   * Good Til Canceled Order
   */
  TimeInForceGoodTilCanceled,
  /**
   * Good Til Date Order
   */
  TimeInForceGoodTilDate,
} lb_time_in_force_type_t;

/**
 * Enable or disable outside regular trading hours
 */
typedef enum lb_outside_rth_t {
  /**
   * Unknown
   */
  OutsideRTHUnknown,
  /**
   * Regular trading hour only
   */
  OutsideRTHOnly,
  /**
   * Any time
   */
  OutsideRTHAnyTime,
  /**
   * Overnight
   */
  OutsideRTHOvernight,
  /**
   * Option pre-market
   */
  OutsideRTHOptionPreMarket,
  /**
   * Option pre-market and overnight
   */
  OutsideRTHPreMarketAndOvernight,
} lb_outside_rth_t;

/**
 * Balance type
 */
typedef enum lb_balance_type_t {
  /**
   * Unknown
   */
  BalanceTypeUnknown,
  /**
   * Cash
   */
  BalanceTypeCash,
  /**
   * Stock
   */
  BalanceTypeStock,
  /**
   * Fund
   */
  BalanceTypeFund,
} lb_balance_type_t;

/**
 * Adjust type
 */
typedef enum lb_security_board_t {
  /**
   * Unknown
   */
  SecurityBoardUnknown,
  /**
   * US Main Board
   */
  SecurityBoardUSMain,
  /**
   * US Pink Board
   */
  SecurityBoardUSPink,
  /**
   * Dow Jones Industrial Average
   */
  SecurityBoardUSDJI,
  /**
   * Nasdsaq Index
   */
  SecurityBoardUSNSDQ,
  /**
   * US Industry Board
   */
  SecurityBoardUSSector,
  /**
   * US Option
   */
  SecurityBoardUSOption,
  /**
   * US Sepecial Option
   */
  SecurityBoardUSOptionS,
  /**
   * Hong Kong Equity Securities
   */
  SecurityBoardHKEquity,
  /**
   * HK PreIPO Security
   */
  SecurityBoardHKPreIPO,
  /**
   * HK Warrant
   */
  SecurityBoardHKWarrant,
  /**
   * Hang Seng Index
   */
  SecurityBoardHKHS,
  /**
   * HK Industry Board
   */
  SecurityBoardHKSector,
  /**
   * SH Main Board(Connect)
   */
  SecurityBoardSHMainConnect,
  /**
   * SH Main Board(Non Connect)
   */
  SecurityBoardSHMainNonConnect,
  /**
   * SH Science and Technology Innovation Board
   */
  SecurityBoardSHSTAR,
  /**
   * CN Index
   */
  SecurityBoardCNIX,
  /**
   * CN Industry Board
   */
  SecurityBoardCNSector,
  /**
   * SZ Main Board(Connect)
   */
  SecurityBoardSZMainConnect,
  /**
   * SZ Main Board(Non Connect)
   */
  SecurityBoardSZMainNonConnect,
  /**
   * SZ Gem Board(Connect)
   */
  SecurityBoardSZGEMConnect,
  /**
   * SZ Gem Board(Non Connect)
   */
  SecurityBoardSZGEMNonConnect,
  /**
   * SG Main Board
   */
  SecurityBoardSGMain,
  /**
   * Singapore Straits Index
   */
  SecurityBoardSTI,
  /**
   * SG Industry Board
   */
  SecurityBoardSGSector,
  /**
   * S&P 500 Index
   */
  SecurityBoardSPXIndex,
  /**
   * CBOE Volatility Index
   */
  SecurityBoardVIXIndex,
} lb_security_board_t;

/**
 * Option type
 */
typedef enum lb_option_type_t {
  /**
   * Unknown
   */
  OptionTypeUnknown,
  /**
   * American
   */
  OptionTypeAmerican,
  /**
   * Enrope
   */
  OptionTypeEurope,
} lb_option_type_t;

/**
 * Option direction
 */
typedef enum lb_option_direction_t {
  /**
   * Unknown
   */
  OptionDirectionUnknown,
  /**
   * Put
   */
  OptionDirectionPut,
  /**
   * Call
   */
  OptionDirectionCall,
} lb_option_direction_t;

/**
 * Special expiration cycle of an option contract
 */
typedef enum lb_option_expiry_cycle_type_t {
  /**
   * Unknown
   */
  OptionExpiryCycleTypeUnknown,
  /**
   * Standard monthly option
   */
  OptionExpiryCycleTypeMonthly,
  /**
   * Weekly option, expires weekly
   */
  OptionExpiryCycleTypeWeekly,
  /**
   * Quarterly option, expires quarterly
   */
  OptionExpiryCycleTypeQuarterly,
} lb_option_expiry_cycle_type_t;

/**
 * Whether an option contract is a legacy contract left over from a corporate
 * action
 */
typedef enum lb_option_standard_attr_t {
  /**
   * Unknown
   */
  OptionStandardAttrUnknown,
  /**
   * A normal, active contract
   */
  OptionStandardAttrNormal,
  /**
   * A legacy contract produced by a corporate action
   */
  OptionStandardAttrOld,
} lb_option_standard_attr_t;

/**
 * Cash flow direction
 */
typedef enum lb_cash_flow_direction_t {
  /**
   * Unknown
   */
  CashFlowDirectionUnknown,
  /**
   * Out
   */
  CashFlowDirectionOut,
  /**
   * In
   */
  CashFlowDirectionIn,
} lb_cash_flow_direction_t;

/**
 * Commission-free Status
 */
typedef enum lb_commission_free_status_t {
  /**
   * Unknown
   */
  CommissionFreeStatusUnknown,
  /**
   * None
   */
  CommissionFreeStatusNone,
  /**
   * Commission-free amount to be calculated
   */
  CommissionFreeStatusCalculated,
  /**
   * Pending commission-free
   */
  CommissionFreeStatusPending,
  /**
   * Commission-free applied
   */
  CommissionFreeStatusReady,
} lb_commission_free_status_t;

/**
 * Deduction status
 */
typedef enum lb_deduction_status_t {
  /**
   * Unknown
   */
  DeductionStatusUnknown,
  /**
   * Pending Settlement
   */
  DeductionStatusNone,
  /**
   * Commission-free amount to be calculated
   */
  DeductionStatusNoData,
  /**
   * Pending commission-free
   */
  DeductionStatusPending,
  /**
   * Commission-free applied
   */
  DeductionStatusDone,
} lb_deduction_status_t;

/**
 * Charge category code
 */
typedef enum lb_charge_category_code_t {
  /**
   * Unknown
   */
  ChargeCategoryCodeUnknown,
  /**
   * Broker
   */
  ChargeCategoryCodeBroker,
  /**
   * Third
   */
  ChargeCategoryCodeThird,
} lb_charge_category_code_t;

/**
 * Status of a bank-card authorization or of an eDDA application
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_authorization_status_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  AuthorizationStatusUnknown,
  /**
   * Not authorized (server code 0)
   */
  AuthorizationStatusUnauthorized,
  /**
   * Authorized (server code 1)
   */
  AuthorizationStatusAuthorized,
  /**
   * Authorization in progress (server code 2)
   */
  AuthorizationStatusAuthorizing,
  /**
   * Authorization failed (server code 3)
   */
  AuthorizationStatusFailed,
} lb_authorization_status_t;

/**
 * Verification status of a bank card
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_bank_card_status_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  BankCardStatusUnknown,
  /**
   * Not verified (server code 0)
   */
  BankCardStatusUnverified,
  /**
   * Under review (server code 1)
   */
  BankCardStatusUnderReview,
  /**
   * Verified (server code 2)
   */
  BankCardStatusVerified,
} lb_bank_card_status_t;

/**
 * Witness (in-person / video verification) state of a bank card
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_bank_card_witness_state_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  BankCardWitnessStateUnknown,
  /**
   * Witnessing not required (server code 1)
   */
  BankCardWitnessStateNotRequired,
  /**
   * Witnessing pending (server code 2)
   */
  BankCardWitnessStatePending,
  /**
   * Witnessed (server code 3)
   */
  BankCardWitnessStateWitnessed,
} lb_bank_card_witness_state_t;

/**
 * Binding state of a bank card
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_bank_card_bind_state_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  BankCardBindStateUnknown,
  /**
   * Binding in progress (server code 0)
   */
  BankCardBindStateBinding,
  /**
   * Bound (server code 1)
   */
  BankCardBindStateBound,
  /**
   * Binding failed (server code 2)
   */
  BankCardBindStateFailed,
} lb_bank_card_bind_state_t;

/**
 * State of one stock inside a stock transfer application
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_transfer_stock_state_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  TransferStockStateUnknown,
  /**
   * Processing (server code 0)
   */
  TransferStockStateProcessing,
  /**
   * Succeeded (server code 1)
   */
  TransferStockStateSucceeded,
  /**
   * Failed (server code 2)
   */
  TransferStockStateFailed,
} lb_transfer_stock_state_t;

/**
 * Which upstream detail object a reward record came from
 */
typedef enum lb_reward_detail_kind_t {
  /**
   * No known detail object (e.g. a task reward); only the reward type is
   * set
   */
  RewardDetailKindNone,
  /**
   * The `cash` object
   */
  RewardDetailKindCash,
  /**
   * The `card` (coupon) object
   */
  RewardDetailKindCard,
  /**
   * The `prize` (gift) object
   */
  RewardDetailKindPrize,
} lb_reward_detail_kind_t;

/**
 * Status of a coupon
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_coupon_status_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  CouponStatusUnknown,
  /**
   * Unused (server code 0)
   */
  CouponStatusUnused,
  /**
   * Used (server code 1)
   */
  CouponStatusUsed,
  /**
   * Expired (server code 2)
   */
  CouponStatusExpired,
  /**
   * Being redeemed (server code 3)
   */
  CouponStatusRedeeming,
  /**
   * In use (server code 4)
   */
  CouponStatusInUse,
  /**
   * Processing (server code 5)
   */
  CouponStatusProcessing,
} lb_coupon_status_t;

/**
 * Status of a reward record
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_reward_status_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  RewardStatusUnknown,
  /**
   * Upcoming (server code 0)
   */
  RewardStatusUpcoming,
  /**
   * Cancelled (server code 1)
   */
  RewardStatusCancelled,
  /**
   * The user exited the activity (server code 2)
   */
  RewardStatusExitedActivity,
  /**
   * Not claimed yet (server code 8)
   */
  RewardStatusUnclaimed,
  /**
   * Being issued (server code 10)
   */
  RewardStatusIssuing,
  /**
   * Issued (server code 12)
   */
  RewardStatusIssued,
  /**
   * Issuing failed (server code 13)
   */
  RewardStatusFailed,
  /**
   * Exchanged (server code 16)
   */
  RewardStatusExchanged,
  /**
   * Expired (server code 17)
   */
  RewardStatusExpired,
  /**
   * Refunded (server code 18)
   */
  RewardStatusRefunded,
} lb_reward_status_t;

/**
 * Delivery status of an issued prize
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_reward_deliver_status_t {
  /**
   * Unknown: an undocumented code, or no delivery status (never sent to the
   * server)
   */
  RewardDeliverStatusUnknown,
  /**
   * Not activated (server code 0)
   */
  RewardDeliverStatusNotActivated,
  /**
   * Activated, or shipping (server code 1)
   */
  RewardDeliverStatusActivatedOrShipping,
  /**
   * Consumed (server code 2)
   */
  RewardDeliverStatusConsumed,
  /**
   * E-voucher activating (server code 5)
   */
  RewardDeliverStatusEVoucherActivating,
  /**
   * E-voucher expired before activation (server code 6)
   */
  RewardDeliverStatusEVoucherExpired,
  /**
   * E-voucher invalid (server code 7)
   */
  RewardDeliverStatusEVoucherInvalid,
  /**
   * Shipping address missing (server code 8)
   */
  RewardDeliverStatusAddressMissing,
  /**
   * Shipping address filled (server code 9)
   */
  RewardDeliverStatusAddressFilled,
  /**
   * Shipping (server code 10)
   */
  RewardDeliverStatusShipping,
} lb_reward_deliver_status_t;

/**
 * Instrument type a coupon applies to
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_coupon_target_type_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  CouponTargetTypeUnknown,
  /**
   * Stocks (server code 0, `StockTrade`)
   */
  CouponTargetTypeStock,
  /**
   * US stock options (server code 1, `UsStockOptions`)
   */
  CouponTargetTypeUsOption,
  /**
   * HK warrants (server code 2, `HkStockWarrant`)
   */
  CouponTargetTypeHkWarrant,
  /**
   * ETF (server code 3)
   */
  CouponTargetTypeEtf,
  /**
   * LOF (server code 4)
   */
  CouponTargetTypeLof,
} lb_coupon_target_type_t;

/**
 * Kind of commission coupon (the server's `unlimited` code). The meanings are
 * the ones the Longbridge app gives the codes; the proto names are given in
 * brackets.
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_commission_unlimited_type_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  CommissionUnlimitedTypeUnknown,
  /**
   * Time-limited free commission (`Proportionate`, server code 0)
   */
  CommissionUnlimitedTypeProportionate,
  /**
   * Commission rebate (`Full`, server code 1)
   */
  CommissionUnlimitedTypeFull,
  /**
   * Commission deduction (`Lifetime`, server code 2)
   */
  CommissionUnlimitedTypeLifetime,
  /**
   * Per-use card with a fixed amount per use: `amount / usage_count`
   * (`ByAmountPer`, server code 6)
   */
  CommissionUnlimitedTypeByAmountPer,
  /**
   * Per-use discount card, capped at `amount_limit` per use (`ByRatePer`,
   * server code 7)
   */
  CommissionUnlimitedTypeByRatePer,
} lb_commission_unlimited_type_t;

/**
 * Investor type a quote coupon applies to
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_quote_investor_type_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  QuoteInvestorTypeUnknown,
  /**
   * Any investor (server code 0, `INVESTOR_TYPE_ANY`)
   */
  QuoteInvestorTypeAny,
  /**
   * Non-professional investors (server code 1,
   * `INVESTOR_TYPE_NON_PROFESSIONAL`)
   */
  QuoteInvestorTypeNonProfessional,
  /**
   * Professional investors (server code 2, `INVESTOR_TYPE_PROFESSIONAL`)
   */
  QuoteInvestorTypeProfessional,
} lb_quote_investor_type_t;

/**
 * IPO subscription type an IPO commission coupon applies to
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_ipo_coupon_target_type_t {
  /**
   * Unknown: unset or an undocumented code (never sent to the server)
   */
  IpoCouponTargetTypeUnknown,
  /**
   * Financing (margin) IPO subscription (server code 1, `FinancingIPO`)
   */
  IpoCouponTargetTypeFinancing,
  /**
   * Cash IPO subscription (server code 2, `CashIPO`)
   */
  IpoCouponTargetTypeCash,
} lb_ipo_coupon_target_type_t;

/**
 * State of a withdrawal record
 *
 * The numeric values of this enum are not the server codes; each
 * member's description names its server code.
 */
typedef enum lb_withdrawal_state_t {
  /**
   * Unknown: an undocumented code (never sent to the server)
   */
  WithdrawalStateUnknown,
  /**
   * Submitted (server code 0)
   */
  WithdrawalStateSubmitted,
  /**
   * Processing (server code 1)
   */
  WithdrawalStateProcessing,
  /**
   * Rejected (server code 2)
   */
  WithdrawalStateRejected,
  /**
   * Cancelled (server code 3)
   */
  WithdrawalStateCancelled,
  /**
   * Remitted (server code 4)
   */
  WithdrawalStateRemitted,
  /**
   * Failed (server code 5)
   */
  WithdrawalStateFailed,
  /**
   * Refunded (server code 6)
   */
  WithdrawalStateRefunded,
  /**
   * Approved, awaiting payout (server code 7)
   */
  WithdrawalStateApprovedAwaitingPayout,
  /**
   * Large-amount review (server code 8)
   */
  WithdrawalStateLargeAmountReview,
  /**
   * Change pending approval (server code 9)
   */
  WithdrawalStateChangePendingApproval,
  /**
   * Deletion pending approval (server code 10)
   */
  WithdrawalStateDeletionPendingApproval,
  /**
   * Deleted (server code 11)
   */
  WithdrawalStateDeleted,
  /**
   * Rejection pending approval (server code 12)
   */
  WithdrawalStateRejectionPendingApproval,
  /**
   * Awaiting confirmation (server code 15)
   */
  WithdrawalStateAwaitingConfirmation,
} lb_withdrawal_state_t;

/**
 * Data granularity
 */
typedef enum lb_granularity_t {
  /**
   * Unknown
   */
  GranularityUnknown,
  /**
   * Daily
   */
  GranularityDaily,
  /**
   * Weekly
   */
  GranularityWeekly,
  /**
   * Monthly
   */
  GranularityMonthly,
} lb_granularity_t;

/**
 * Institutional analyst recommendation
 */
typedef enum lb_institution_recommend_t {
  /**
   * Unknown
   */
  InstitutionRecommendUnknown,
  /**
   * Strong buy
   */
  InstitutionRecommendStrongBuy,
  /**
   * Buy
   */
  InstitutionRecommendBuy,
  /**
   * Hold
   */
  InstitutionRecommendHold,
  /**
   * Sell
   */
  InstitutionRecommendSell,
  /**
   * Strong sell
   */
  InstitutionRecommendStrongSell,
  /**
   * Underperform
   */
  InstitutionRecommendUnderperform,
  /**
   * No opinion
   */
  InstitutionRecommendNoOpinion,
} lb_institution_recommend_t;

/**
 * DCA plan status
 */
typedef enum lb_dca_status_t {
  /**
   * Plan is active
   */
  DcaStatusActive,
  /**
   * Plan has been paused
   */
  DcaStatusSuspended,
  /**
   * Plan has finished
   */
  DcaStatusFinished,
} lb_dca_status_t;

/**
 * Financial report period
 */
typedef enum lb_financial_report_period_t {
  /**
   * Annual report
   */
  FinancialReportPeriodAnnual,
  /**
   * Semi-annual report
   */
  FinancialReportPeriodSemiAnnual,
  /**
   * Q1 report
   */
  FinancialReportPeriodQ1,
  /**
   * Q2 report
   */
  FinancialReportPeriodQ2,
  /**
   * Q3 report
   */
  FinancialReportPeriodQ3,
  /**
   * Full quarterly report
   */
  FinancialReportPeriodQuarterlyFull,
  /**
   * Three-quarter report (first three quarters)
   */
  FinancialReportPeriodThreeQ,
} lb_financial_report_period_t;

/**
 * Flow direction
 */
typedef enum lb_flow_direction_t {
  /**
   * Unknown direction
   */
  FlowDirectionUnknown,
  /**
   * Buy
   */
  FlowDirectionBuy,
  /**
   * Sell
   */
  FlowDirectionSell,
} lb_flow_direction_t;

/**
 * Asset type
 */
typedef enum lb_asset_type_t {
  /**
   * Unknown type
   */
  AssetTypeUnknown,
  /**
   * Stock
   */
  AssetTypeStock,
  /**
   * Fund
   */
  AssetTypeFund,
  /**
   * Crypto
   */
  AssetTypeCrypto,
} lb_asset_type_t;

/**
 * ETF asset allocation element type
 */
typedef enum lb_element_type_t {
  /**
   * Unknown
   */
  ElementTypeUnknown,
  /**
   * Holdings
   */
  ElementTypeHoldings,
  /**
   * Regional
   */
  ElementTypeRegional,
  /**
   * Asset class
   */
  ElementTypeAssetClass,
  /**
   * Industry
   */
  ElementTypeIndustry,
} lb_element_type_t;

/**
 * AI Agent conversation context
 */
typedef struct lb_agent_context_t lb_agent_context_t;

typedef struct lb_alert_context_t lb_alert_context_t;

/**
 * Asset context
 */
typedef struct lb_asset_context_t lb_asset_context_t;

typedef struct lb_calendar_context_t lb_calendar_context_t;

/**
 * Configuration options for Longbridge SDK
 */
typedef struct lb_config_t lb_config_t;

/**
 * Content context
 */
typedef struct lb_content_context_t lb_content_context_t;

typedef struct lb_dca_context_t lb_dca_context_t;

typedef struct lb_decimal_t lb_decimal_t;

typedef struct lb_error_t lb_error_t;

typedef struct lb_fund_context_t lb_fund_context_t;

typedef struct lb_fundamental_context_t lb_fundamental_context_t;

typedef struct lb_grid_context_t lb_grid_context_t;

/**
 * A HTTP client for Longbridge OpenAPI
 */
typedef struct lb_http_client_t lb_http_client_t;

typedef struct lb_http_result_t lb_http_result_t;

/**
 * Market data context
 */
typedef struct lb_market_context_t lb_market_context_t;

/**
 * OAuth 2.0 client — owns the Rust `OAuth` instance (opaque handle)
 *
 * Callers must never dereference or inspect the struct layout.
 * Always free with `lb_oauth_free`.
 */
typedef struct lb_oauth_t lb_oauth_t;

typedef struct lb_portfolio_context_t lb_portfolio_context_t;

/**
 * Quote context
 */
typedef struct lb_quote_context_t lb_quote_context_t;

typedef struct lb_screener_context_t lb_screener_context_t;

typedef struct lb_sharelist_context_t lb_sharelist_context_t;

/**
 * Trade context
 */
typedef struct lb_trade_context_t lb_trade_context_t;

typedef struct lb_async_result_t {
  const void *ctx;
  const struct lb_error_t *error;
  void *data;
  uintptr_t length;
  void *userdata;
} lb_async_result_t;

typedef void (*lb_async_callback_t)(const struct lb_async_result_t*);

/**
 * Options for `lb_agent_context_agents` (all fields can be null)
 */
typedef struct lb_get_agents_options_t {
  /**
   * Page number, starts at 1 (can be null)
   */
  const int32_t *page;
  /**
   * Page size (can be null)
   */
  const int32_t *limit;
  /**
   * Fuzzy search by Agent name (can be null)
   */
  const char *name;
} lb_get_agents_options_t;

/**
 * One answer to a [`CInterrupt`] question, used as an entry of
 * [`CAnswersByToolCallEntry::answers`]
 */
typedef struct lb_answer_question_t {
  /**
   * Question text, must match `CQuestion::question` verbatim
   */
  const char *question;
  /**
   * Your answer text
   */
  const char *answer;
} lb_answer_question_t;

/**
 * Answers for one `tool_call_id`, used as an entry of the `answers` array of
 * `lb_agent_context_continue_conversation`/
 * `lb_agent_context_continue_conversation_streamed`.
 *
 * The Rust core's `AnswersByToolCall` is a
 * `HashMap<String, HashMap<String, String>>` keyed by `tool_call_id`, then by
 * question text. Since C has no native map type, it's flattened into an
 * array of `(tool_call_id, [(question, answer)])` entries — this array of
 * `CAnswersByToolCallEntry` mirrors the outer map, and each entry's
 * `answers` array (of `CAnswerQuestion`) mirrors the inner map.
 */
typedef struct lb_answers_by_tool_call_entry_t {
  /**
   * Tool call ID, see [`CInterrupt::tool_call_id`]
   */
  const char *tool_call_id;
  /**
   * Answers to the questions raised for this tool call
   */
  const struct lb_answer_question_t *answers;
  /**
   * Number of answers
   */
  uintptr_t num_answers;
} lb_answers_by_tool_call_entry_t;

/**
 * Payload of a `ChatStarted` conversation stream event
 */
typedef struct lb_chat_started_payload_t {
  /**
   * Conversation identifier
   */
  const char *chat_uid;
  /**
   * Numeric conversation identifier
   */
  int64_t chat_id;
  /**
   * Message ID of this round
   */
  const char *message_id;
  /**
   * Error code; empty when absent
   */
  const char *error;
  /**
   * Error message; empty when absent
   */
  const char *error_message;
} lb_chat_started_payload_t;

/**
 * `inputs` of a `WorkflowStarted` conversation stream event
 */
typedef struct lb_workflow_started_inputs_t {
  /**
   * ID of the owning conversation
   */
  int64_t chat_id;
  /**
   * Conversation identifier
   */
  const char *chat_uid;
  /**
   * Message ID of this round
   */
  const char *message_id;
  /**
   * The question that was asked
   */
  const char *query;
} lb_workflow_started_inputs_t;

/**
 * Payload of a `WorkflowStarted` conversation stream event, observed right
 * after `ChatStarted` on every run seen so far
 */
typedef struct lb_workflow_started_payload_t {
  /**
   * Whether this run's answer was served from a cache
   */
  bool hit_cache;
  /**
   * Echoes the run's inputs
   */
  const struct lb_workflow_started_inputs_t *inputs;
  /**
   * Unix timestamp in seconds
   */
  int64_t started_at;
  /**
   * Internal workflow run ID
   */
  int64_t workflow_id;
} lb_workflow_started_payload_t;

/**
 * Payload of a `Message` conversation stream event — an incremental text
 * chunk. This is the highest-frequency event; concatenate `text` fragments
 * in arrival order.
 */
typedef struct lb_message_payload_t {
  /**
   * Incremental text fragment
   */
  const char *text;
  /**
   * `answer` — final answer text; `think` — reasoning process; `process`
   * — stage progress description
   */
  const char *message_type;
  /**
   * Identifier of the stream segment this fragment belongs to. Fragments
   * with the same `key` form one continuous block — group by `key` when
   * rendering
   */
  const char *key;
  /**
   * Time this segment started, Unix timestamp in seconds
   */
  int64_t started_at;
  /**
   * Stage identifier; only present when `message_type` is `"process"`
   */
  const char *stage;
  /**
   * Stage title while running; only present when `message_type` is
   * `"process"`
   */
  const char *stage_title;
  /**
   * Stage title after it finishes; only present when `message_type` is
   * `"process"`
   */
  const char *stage_finished_title;
  /**
   * Extra payload attached to the fragment, as a JSON string; empty when
   * absent
   */
  const char *outputs_json;
} lb_message_payload_t;

/**
 * Payload of a `ThinkingStarted` conversation stream event — the Agent has
 * entered the reasoning phase (analyzing the question, planning tool
 * calls). Between this and `ThinkingFinished`, `Message` events with
 * `message_type == "think"` and tool-call events may arrive.
 */
typedef struct lb_thinking_started_payload_t {
  /**
   * Start time, Unix timestamp in seconds
   */
  int64_t started_at;
} lb_thinking_started_payload_t;

/**
 * Payload of a `ThinkingFinished` conversation stream event — the
 * reasoning phase is over; answer text (`Message` with `message_type ==
 * "answer"`) follows.
 */
typedef struct lb_thinking_finished_payload_t {
  /**
   * Finish time, Unix timestamp in seconds
   */
  int64_t finished_at;
  /**
   * Reasoning duration in seconds
   */
  int32_t elapsed_time;
} lb_thinking_finished_payload_t;

/**
 * Payload of a `NodeToolUseStarted` conversation stream event — an
 * ordinary tool call has started. Match it to its `NodeToolUseFinished`
 * counterpart by `tool_use_id`.
 */
typedef struct lb_node_tool_use_started_payload_t {
  /**
   * Unique ID of this call; matches the finished event
   */
  const char *tool_use_id;
  /**
   * Localized display name of the tool
   */
  const char *tool_name;
  /**
   * Locale-stable tool identifier; use this for logic keyed on the tool
   * kind
   */
  const char *tool_func_name;
  /**
   * Call arguments as a JSON string
   */
  const char *tool_args;
  /**
   * Progress text suitable for direct display, e.g. `"Searching the
   * web…"`
   */
  const char *tips;
  /**
   * Short tags accompanying `tips`; may be empty
   */
  const char *const *tip_chips;
  /**
   * Number of tags in `tip_chips`
   */
  uintptr_t num_tip_chips;
  /**
   * Round number. Calls in the same round (same `iteration`) run in
   * parallel
   */
  int32_t iteration;
  /**
   * Start time, Unix timestamp in seconds
   */
  int64_t started_at;
} lb_node_tool_use_started_payload_t;

/**
 * A source referenced by the answer
 */
typedef struct lb_reference_t {
  /**
   * Reference index
   */
  int32_t index;
  /**
   * Original reference index as provided by the source
   */
  int32_t original_index;
  /**
   * Reference type (wire field `type`)
   */
  const char *ref_type;
  /**
   * Reference identifier
   */
  const char *id;
  /**
   * Reference title
   */
  const char *title;
  /**
   * Reference URL
   */
  const char *url;
  /**
   * Full nested reference payload, as a JSON string; empty when absent
   */
  const char *content_json;
} lb_reference_t;

/**
 * `outputs` of a `NodeToolUseFinished` conversation stream event — only
 * carries fields meant for display
 */
typedef struct lb_node_tool_use_outputs_t {
  /**
   * Sources referenced by the tool result
   */
  const struct lb_reference_t *references;
  /**
   * Number of references
   */
  uintptr_t num_references;
  /**
   * Domains of the referenced sources
   */
  const char *const *reference_domains;
  /**
   * Number of reference domains
   */
  uintptr_t num_reference_domains;
  /**
   * The query the tool executed; empty when absent
   */
  const char *query;
  /**
   * Raw response text of the tool; empty when absent
   */
  const char *text;
  /**
   * Parsed request arguments, as a JSON string; empty when absent
   */
  const char *tool_args_json;
  /**
   * Structured result, as a JSON string; present only for selected
   * tools, empty when absent
   */
  const char *data_json;
} lb_node_tool_use_outputs_t;

/**
 * Payload of a `NodeToolUseFinished` conversation stream event — the tool
 * call has ended.
 */
typedef struct lb_node_tool_use_finished_payload_t {
  /**
   * Matches the `tool_use_id` of the started event
   */
  const char *tool_use_id;
  /**
   * `succeeded` / `failed`
   */
  const char *status;
  /**
   * Error description on failure
   */
  const char *error;
  /**
   * Call duration in seconds
   */
  double elapsed_time;
  /**
   * Start time, Unix timestamp in seconds
   */
  int64_t started_at;
  /**
   * Localized display name
   */
  const char *tool_name;
  /**
   * Locale-stable tool identifier
   */
  const char *tool_func_name;
  /**
   * Call arguments as a JSON string
   */
  const char *tool_args;
  /**
   * Tool category
   */
  const char *tool_type;
  /**
   * Progress text
   */
  const char *tips;
  /**
   * Short tags; may be empty
   */
  const char *const *tip_chips;
  /**
   * Number of tags in `tip_chips`
   */
  uintptr_t num_tip_chips;
  /**
   * Round number
   */
  int32_t iteration;
  /**
   * `true` if the call happened during the thinking phase
   */
  bool is_thinking;
  /**
   * Filtered call results, for display
   */
  const struct lb_node_tool_use_outputs_t *outputs;
} lb_node_tool_use_finished_payload_t;

/**
 * Payload of a `SubagentStarted` conversation stream event. When the Agent
 * spawns a subagent to work on a sub-task, the subagent's lifecycle is
 * reported with this dedicated event family instead of `NodeToolUse*`.
 */
typedef struct lb_subagent_started_payload_t {
  /**
   * ID of the node that spawned the subagent
   */
  const char *node_id;
  /**
   * Unique ID of this spawn; matches the finished event
   */
  const char *tool_use_id;
  /**
   * Start time, Unix timestamp in seconds
   */
  int64_t started_at;
  /**
   * Goal assigned to the subagent
   */
  const char *goal;
  /**
   * Full task prompt given to the subagent
   */
  const char *prompt;
  /**
   * Subagent identifier; may be empty
   */
  const char *subagent_id;
  /**
   * Tools granted to the subagent, as a JSON array string; empty when
   * absent
   */
  const char *tools_json;
} lb_subagent_started_payload_t;

/**
 * Payload of a `SubagentProgress` conversation stream event, emitted every
 * time the subagent calls one of its own tools. Use it to render a live
 * timeline inside the subagent card.
 */
typedef struct lb_subagent_progress_payload_t {
  /**
   * ID of the node that spawned the subagent
   */
  const char *node_id;
  /**
   * `tool_use_id` of the owning `SubagentStarted` event
   */
  const char *parent_tool_call_id;
  /**
   * Name of the tool the subagent called
   */
  const char *subagent_tool_name;
  /**
   * Arguments of that call, as a JSON string
   */
  const char *subagent_tool_args;
  /**
   * Status of that call: `running` / `succeeded` / `failed`
   */
  const char *subagent_status;
  /**
   * Duration of that call in milliseconds
   */
  int64_t subagent_duration_ms;
  /**
   * The subagent's internal round number
   */
  int32_t subagent_iteration;
  /**
   * Start time, Unix timestamp in seconds
   */
  int64_t started_at;
} lb_subagent_progress_payload_t;

/**
 * `outputs` of a `SubagentFinished` conversation stream event
 */
typedef struct lb_subagent_outputs_t {
  /**
   * The goal that was assigned to the subagent; empty when absent
   */
  const char *goal;
  /**
   * The subagent's result; empty when absent
   */
  const char *result;
  /**
   * Timeline of tool calls the subagent made, as a JSON array string;
   * empty when absent
   */
  const char *subagent_tools_json;
} lb_subagent_outputs_t;

/**
 * Payload of a `SubagentFinished` conversation stream event
 */
typedef struct lb_subagent_finished_payload_t {
  /**
   * ID of the node that spawned the subagent
   */
  const char *node_id;
  /**
   * Matches the `tool_use_id` of `SubagentStarted`
   */
  const char *tool_use_id;
  /**
   * `succeeded` / `failed`
   */
  const char *status;
  /**
   * Start time, Unix timestamp in seconds
   */
  int64_t started_at;
  /**
   * Total subagent duration in seconds
   */
  double elapsed_time;
  /**
   * Error description on failure
   */
  const char *error;
  /**
   * Subagent result: `goal`, `result`, and the timeline of tool calls it
   * made
   */
  const struct lb_subagent_outputs_t *outputs;
} lb_subagent_finished_payload_t;

/**
 * Payload of an `AgentToolStarted` conversation stream event. When the
 * Agent delegates to another Agent as a tool, that inner run is reported
 * with the `AgentTool*` family — the shape mirrors the subagent events.
 */
typedef struct lb_agent_tool_started_payload_t {
  /**
   * ID of the calling node
   */
  const char *node_id;
  /**
   * Unique ID of this call; matches the finished event
   */
  const char *tool_use_id;
  /**
   * Identifier of the Agent being called
   */
  const char *agent_tool_name;
  /**
   * Display title; may be empty
   */
  const char *title;
  /**
   * Start time, Unix timestamp in seconds
   */
  int64_t started_at;
  /**
   * Call arguments as a JSON string
   */
  const char *tool_args;
  /**
   * Localized display name
   */
  const char *tool_name;
  /**
   * Progress text; may be empty
   */
  const char *tips;
  /**
   * Short tags; may be empty
   */
  const char *const *tip_chips;
  /**
   * Number of tags in `tip_chips`
   */
  uintptr_t num_tip_chips;
  /**
   * `true` if called during the thinking phase
   */
  bool is_thinking;
} lb_agent_tool_started_payload_t;

/**
 * Payload of an `AgentToolProgress` conversation stream event, emitted for
 * each inner tool call the delegated Agent makes.
 */
typedef struct lb_agent_tool_progress_payload_t {
  /**
   * ID of the calling node
   */
  const char *node_id;
  /**
   * `tool_use_id` of the owning `AgentToolStarted` event
   */
  const char *parent_tool_call_id;
  /**
   * Identifier of the Agent being called
   */
  const char *agent_tool_name;
  /**
   * Name of the inner tool the delegated Agent called
   */
  const char *inner_tool_name;
  /**
   * Arguments of that inner call, as a JSON string
   */
  const char *inner_tool_args;
  /**
   * Status of the inner call: `running` / `succeeded` / `failed`
   */
  const char *status;
  /**
   * Duration of the inner call in milliseconds
   */
  int64_t duration_ms;
  /**
   * Start time, Unix timestamp in seconds
   */
  int64_t started_at;
  /**
   * `true` if during the thinking phase
   */
  bool is_thinking;
} lb_agent_tool_progress_payload_t;

/**
 * Payload of an `AgentToolFinished` conversation stream event
 */
typedef struct lb_agent_tool_finished_payload_t {
  /**
   * ID of the calling node
   */
  const char *node_id;
  /**
   * Matches the `tool_use_id` of `AgentToolStarted`
   */
  const char *tool_use_id;
  /**
   * Identifier of the Agent being called
   */
  const char *agent_tool_name;
  /**
   * `succeeded` / `failed`
   */
  const char *status;
  /**
   * Start time, Unix timestamp in seconds
   */
  int64_t started_at;
  /**
   * Total duration in seconds
   */
  double elapsed_time;
  /**
   * Error description on failure
   */
  const char *error;
  /**
   * Call arguments as a JSON string
   */
  const char *tool_args;
  /**
   * Result of the delegated Agent, as a JSON string; empty when absent
   */
  const char *outputs_json;
  /**
   * Tool category
   */
  const char *tool_type;
  /**
   * Progress text; may be empty
   */
  const char *tips;
  /**
   * Short tags; may be empty
   */
  const char *const *tip_chips;
  /**
   * Number of tags in `tip_chips`
   */
  uintptr_t num_tip_chips;
  /**
   * `true` if during the thinking phase
   */
  bool is_thinking;
} lb_agent_tool_finished_payload_t;

/**
 * One option of a [`CQuestion`]
 */
typedef struct lb_question_option_t {
  /**
   * Short UI label for the option
   */
  const char *label;
  /**
   * Option text
   */
  const char *description;
} lb_question_option_t;

/**
 * One question the Agent needs you to answer
 */
typedef struct lb_question_t {
  /**
   * Question text
   */
  const char *question;
  /**
   * Options; empty means free-form answer
   */
  const struct lb_question_option_t *options;
  /**
   * Number of options
   */
  uintptr_t num_options;
  /**
   * Whether multiple options may be selected
   */
  bool multi_select;
} lb_question_t;

/**
 * A single interaction requested while an Agent workflow is paused
 */
typedef struct lb_human_interaction_t {
  /**
   * Tool call that requested the interaction
   */
  const char *tool_call_id;
  /**
   * Stable key expected by the answers map when continuing
   */
  const char *interrupt_id;
  /**
   * Interaction type such as `ask_human` or `trade_password`
   */
  const char *interaction_type;
  /**
   * Human-readable tool name
   */
  const char *tool_name;
  /**
   * Questions and answer options presented to the user
   */
  const struct lb_question_t *questions;
  /**
   * Number of questions
   */
  uintptr_t num_questions;
  /**
   * Original tool arguments as a JSON string; empty when absent
   */
  const char *tool_args_json;
} lb_human_interaction_t;

/**
 * Present when a conversation run is interrupted, waiting for
 * `lb_agent_context_continue_conversation`
 */
typedef struct lb_interrupt_t {
  /**
   * ID of the node that triggered the interrupt
   */
  const char *node_id;
  /**
   * Tool call ID of this inquiry; used as the answer key when continuing
   */
  const char *tool_call_id;
  /**
   * Questions you need to answer
   */
  const struct lb_question_t *questions;
  /**
   * Number of questions
   */
  uintptr_t num_questions;
  /**
   * Full interaction descriptors used to render and answer the pause
   */
  const struct lb_human_interaction_t *interactions;
  /**
   * Number of interactions
   */
  uintptr_t num_interactions;
  /**
   * ID of the paused message
   */
  int64_t message_id;
  /**
   * ID of the owning conversation
   */
  int64_t chat_id;
} lb_interrupt_t;

/**
 * Present when a conversation run failed
 */
typedef struct lb_agent_error_t {
  /**
   * Error code
   */
  int32_t code;
  /**
   * Error message
   */
  const char *message;
} lb_agent_error_t;

/**
 * Response for `lb_agent_context_conversation`,
 * `lb_agent_context_continue_conversation`, and the final result of the
 * streamed counterparts
 */
typedef struct lb_conversation_response_t {
  /**
   * Conversation identifier, used for follow-up questions and
   * troubleshooting
   */
  const char *chat_uid;
  /**
   * Message ID of this round
   */
  const char *message_id;
  /**
   * Final run status
   */
  enum lb_conversation_status_t status;
  /**
   * Final answer text; valid when `status` is
   * `ConversationStatusSucceeded`
   */
  const char *answer;
  /**
   * Sources referenced by the answer
   */
  const struct lb_reference_t *references;
  /**
   * Number of references
   */
  uintptr_t num_references;
  /**
   * Suggested follow-up questions ("you might also ask"); empty when absent
   */
  const char *const *further_questions;
  /**
   * Number of follow-up questions
   */
  uintptr_t num_further_questions;
  /**
   * Run duration in seconds
   */
  double elapsed_time;
  /**
   * Present only when `status` is `ConversationStatusInterrupted` (can be
   * null)
   */
  const struct lb_interrupt_t *interrupt;
  /**
   * Present only when the run failed (can be null)
   */
  const struct lb_agent_error_t *error;
} lb_conversation_response_t;

/**
 * Payload of a `QueryMasked` conversation stream event — sensitive content
 * in the user query was masked before processing. Display `masked_query`
 * instead of the original query.
 */
typedef struct lb_query_masked_payload_t {
  /**
   * The original user query
   */
  const char *raw_query;
  /**
   * The masked query
   */
  const char *masked_query;
} lb_query_masked_payload_t;

/**
 * Payload of a `PlanChanged` conversation stream event — the Agent created
 * or updated its task plan.
 */
typedef struct lb_plan_changed_payload_t {
  /**
   * ID of the planning node
   */
  const char *node_id;
  /**
   * Time of the change, Unix timestamp in seconds
   */
  int64_t started_at;
  /**
   * The current plan content, as a JSON string; empty when absent
   */
  const char *outputs_json;
  /**
   * Identifies the planning tool
   */
  const char *tool_name;
} lb_plan_changed_payload_t;

/**
 * Payload of a `ContextCompressStarted` conversation stream event, marking
 * the start of a context-compression pass triggered by a long
 * conversation. Unlike other events, `started_at` here is an RFC 3339
 * string.
 */
typedef struct lb_context_compress_started_payload_t {
  /**
   * Start time, RFC 3339
   */
  const char *started_at;
  /**
   * Compression input summary, as a JSON string; empty when absent
   */
  const char *inputs_json;
} lb_context_compress_started_payload_t;

/**
 * Payload of a `ContextCompressFinished` conversation stream event. Unlike
 * other events, `created_at` here is an RFC 3339 string.
 */
typedef struct lb_context_compress_finished_payload_t {
  /**
   * Finish time, RFC 3339
   */
  const char *created_at;
  /**
   * Compression input summary, as a JSON string; empty when absent
   */
  const char *inputs_json;
  /**
   * Compression result summary, as a JSON string; empty when absent
   */
  const char *outputs_json;
} lb_context_compress_finished_payload_t;

/**
 * Payload of a `ChatFinished` conversation stream event, observed once all
 * `Message` events for this round have been sent, shortly before
 * `WorkflowFinished`
 */
typedef struct lb_chat_finished_payload_t {
  /**
   * ID of the owning conversation
   */
  int64_t chat_id;
  /**
   * Conversation identifier
   */
  const char *chat_uid;
  /**
   * Message ID of this round
   */
  const char *message_id;
  /**
   * Empty string in every run observed so far
   */
  const char *error;
  /**
   * Empty string in every run observed so far
   */
  const char *error_message;
} lb_chat_finished_payload_t;

/**
 * Payload of a `ChatTitleUpdated` conversation stream event — the server
 * auto-generates a short title for the conversation as a UI convenience.
 * Can arrive before *or* after `WorkflowFinished`; not tied to the run's
 * outcome.
 */
typedef struct lb_chat_title_updated_payload_t {
  /**
   * ID of the owning conversation
   */
  int64_t chat_id;
  /**
   * Conversation identifier
   */
  const char *chat_uid;
  /**
   * Where the title came from, e.g. `"ai_generated"`
   */
  const char *source;
  /**
   * The new (possibly truncated) title
   */
  const char *title;
  /**
   * Unix timestamp in seconds
   */
  int64_t updated_at;
} lb_chat_title_updated_payload_t;

/**
 * One event observed while streaming `lb_agent_context_conversation_streamed`
 * or `lb_agent_context_continue_conversation_streamed`.
 *
 * This is a tagged union: `kind` tells you which one field below is
 * non-null; all others are always null. When `kind` is `Ping` (a
 * heartbeat with no payload), every field below is null.
 */
typedef struct lb_conversation_stream_event_t {
  /**
   * Discriminant, tells you which field below is populated
   */
  enum lb_conversation_stream_event_type_t kind;
  /**
   * Non-null when `kind` is `ChatStarted`
   */
  const struct lb_chat_started_payload_t *chat_started;
  /**
   * Non-null when `kind` is `WorkflowStarted`, observed right after
   * `ChatStarted` on every run seen so far
   */
  const struct lb_workflow_started_payload_t *workflow_started;
  /**
   * Non-null when `kind` is `Message`
   */
  const struct lb_message_payload_t *message;
  /**
   * Non-null when `kind` is `ThinkingStarted`, the Agent entering the
   * reasoning phase
   */
  const struct lb_thinking_started_payload_t *thinking_started;
  /**
   * Non-null when `kind` is `ThinkingFinished`, the reasoning phase
   * ending
   */
  const struct lb_thinking_finished_payload_t *thinking_finished;
  /**
   * Non-null when `kind` is `NodeToolUseStarted`, an ordinary tool call
   * starting
   */
  const struct lb_node_tool_use_started_payload_t *node_tool_use_started;
  /**
   * Non-null when `kind` is `NodeToolUseFinished`, an ordinary tool call
   * ending
   */
  const struct lb_node_tool_use_finished_payload_t *node_tool_use_finished;
  /**
   * Non-null when `kind` is `SubagentStarted`, the Agent spawning a
   * subagent to work on a sub-task
   */
  const struct lb_subagent_started_payload_t *subagent_started;
  /**
   * Non-null when `kind` is `SubagentProgress`, the subagent calling one
   * of its own tools
   */
  const struct lb_subagent_progress_payload_t *subagent_progress;
  /**
   * Non-null when `kind` is `SubagentFinished`, the subagent finishing
   * its sub-task
   */
  const struct lb_subagent_finished_payload_t *subagent_finished;
  /**
   * Non-null when `kind` is `AgentToolStarted`, the Agent delegating to
   * another Agent as a tool
   */
  const struct lb_agent_tool_started_payload_t *agent_tool_started;
  /**
   * Non-null when `kind` is `AgentToolProgress`, the delegated Agent
   * calling one of its own tools
   */
  const struct lb_agent_tool_progress_payload_t *agent_tool_progress;
  /**
   * Non-null when `kind` is `AgentToolFinished`, the delegated Agent's
   * run finishing
   */
  const struct lb_agent_tool_finished_payload_t *agent_tool_finished;
  /**
   * Non-null when `kind` is `HumanInteractionRequired`, carrying the
   * run's outcome for an interrupted run. Unlike `WorkflowFinished`, this
   * is emitted instead of (never alongside) `WorkflowFinished` for the
   * same run
   */
  const struct lb_conversation_response_t *human_interaction_required;
  /**
   * Non-null when `kind` is `QueryMasked`, sensitive content in the user
   * query having been masked before processing
   */
  const struct lb_query_masked_payload_t *query_masked;
  /**
   * Non-null when `kind` is `PlanChanged`, the Agent creating or
   * updating its task plan
   */
  const struct lb_plan_changed_payload_t *plan_changed;
  /**
   * Non-null when `kind` is `ContextCompressStarted`, a
   * context-compression pass starting
   */
  const struct lb_context_compress_started_payload_t *context_compress_started;
  /**
   * Non-null when `kind` is `ContextCompressFinished`, a
   * context-compression pass finishing
   */
  const struct lb_context_compress_finished_payload_t *context_compress_finished;
  /**
   * Non-null when `kind` is `ChatFinished`, observed once all `Message`
   * events for this round have been sent
   */
  const struct lb_chat_finished_payload_t *chat_finished;
  /**
   * Non-null when `kind` is `WorkflowFinished`, carrying the run's
   * outcome — not necessarily the last event of the stream, since the
   * server may still emit a few more housekeeping events before actually
   * closing the connection
   */
  const struct lb_conversation_response_t *workflow_finished;
  /**
   * Non-null when `kind` is `ChatTitleUpdated`, the server auto-generating
   * a short title for the conversation
   */
  const struct lb_chat_title_updated_payload_t *chat_title_updated;
  /**
   * Non-null when `kind` is `Other`; the SSE envelope's `event` field (the
   * event type name)
   */
  const char *other_event;
  /**
   * Non-null when `kind` is `Other`; raw JSON of an event type not
   * recognized by this SDK version
   */
  const char *other_json;
} lb_conversation_stream_event_t;

/**
 * Called once for every event observed while streaming a conversation. See
 * `lb_agent_context_conversation_streamed`/
 * `lb_agent_context_continue_conversation_streamed`.
 *
 * Unlike the `lb_xxx_context_set_on_xxx` push callbacks, this callback is
 * scoped to a single streamed call — it's supplied directly as an argument
 * and is never stored on the context.
 */
typedef void (*lb_conversation_event_callback_t)(const struct lb_agent_context_t*,
                                                 const struct lb_conversation_stream_event_t*,
                                                 void*);

typedef void (*lb_free_userdata_func_t)(void*);

/**
 * Trigger value of a price alert (exactly one field is populated).
 */
typedef struct CAlertValueMap {
  /**
   * Absolute price threshold as a decimal string (empty string if not set).
   */
  const char *price;
  /**
   * Percentage-change threshold (NULL if not set).
   */
  const double *chg;
} CAlertValueMap;

/**
 * A single alert indicator configuration for a symbol.
 */
typedef struct lb_alert_item_t {
  /**
   * Unique alert identifier.
   */
  const char *id;
  /**
   * Identifier of the indicator that triggers this alert.
   */
  const char *indicator_id;
  /**
   * Whether this alert is currently enabled.
   */
  bool enabled;
  /**
   * Alert notification frequency code.
   */
  int32_t frequency;
  /**
   * Scope of the alert (e.g. per-symbol or global).
   */
  int32_t scope;
  /**
   * Human-readable description text for the alert.
   */
  const char *text;
  /**
   * Pointer to an array of state codes associated with this alert.
   */
  const int32_t *state;
  /**
   * Number of elements in the `state` array.
   */
  uintptr_t num_state;
  /**
   * Trigger value of the alert.
   */
  struct CAlertValueMap value_map;
} lb_alert_item_t;

/**
 * Options for the stock transfer-in list
 */
typedef struct lb_get_stock_transfers_in_options_t {
  /**
   * Market filter: `HK`, `US`, `CN` or `SG` (can be null)
   */
  const char *market;
  /**
   * State filter (can be null for all states; `StockTransferInStateUnknown`
   * is ignored). Sent to the server as the state's server code, not as the C
   * enum value.
   */
  const enum lb_stock_transfer_in_state_t *state;
  /**
   * Only applications created at or after this unix timestamp (can be
   * null)
   */
  const int64_t *start;
  /**
   * Only applications created at or before this unix timestamp (can be
   * null)
   */
  const int64_t *end;
  /**
   * Page number (can be null, default 1)
   */
  const int32_t *page;
  /**
   * Page size (can be null, default 20, max 50)
   */
  const int32_t *size;
} lb_get_stock_transfers_in_options_t;

/**
 * Options for the stock transfer-out list
 */
typedef struct lb_get_stock_transfers_out_options_t {
  /**
   * Market filter: `HK`, `US`, `CN` or `SG` (can be null)
   */
  const char *market;
  /**
   * State filter (can be null for all states; `StockTransferOutStateUnknown`
   * is ignored). Sent to the server as the state's server code, not as the C
   * enum value.
   */
  const enum lb_stock_transfer_out_state_t *state;
  /**
   * Only applications created at or after this unix timestamp (can be
   * null)
   */
  const int64_t *start;
  /**
   * Only applications created at or before this unix timestamp (can be
   * null)
   */
  const int64_t *end;
  /**
   * Page number (can be null, default 1)
   */
  const int32_t *page;
  /**
   * Page size (can be null, default 20, max 50)
   */
  const int32_t *size;
} lb_get_stock_transfers_out_options_t;

/**
 * Options for the reward record list
 */
typedef struct lb_get_reward_records_options_t {
  /**
   * Page number (can be null, default 1)
   */
  const int32_t *page;
  /**
   * Page size (can be null, max 50)
   */
  const int32_t *page_size;
  /**
   * Reward type filter (can be null for all types; `RewardTypeUnknown` is
   * ignored)
   */
  const enum lb_reward_type_t *reward_type;
} lb_get_reward_records_options_t;

/**
 * Options for the coupon list
 */
typedef struct lb_get_coupons_options_t {
  /**
   * Page number (can be null, default 1)
   */
  const int32_t *page;
  /**
   * Page size (can be null, max 50)
   */
  const int32_t *page_size;
  /**
   * List expired coupons instead of the ones that have not expired
   */
  bool expired;
  /**
   * Coupon type filter, e.g. `commission` (can be null for all types)
   */
  const char *card_type;
} lb_get_coupons_options_t;

/**
 * Options for the deposit list
 */
typedef struct lb_get_deposits_options_t {
  /**
   * Page number (can be null, default 1)
   */
  const int32_t *page;
  /**
   * Page size (can be null; default 20, max 20: larger values are sent as
   * 20, and 0 or a negative value as the default 20)
   */
  const int32_t *size;
  /**
   * State filter (can be null)
   */
  const enum lb_deposit_state_t *states;
  /**
   * Number of states
   */
  uintptr_t num_states;
  /**
   * Currency filter, e.g. `HKD` (can be null)
   */
  const char *const *currencies;
  /**
   * Number of currencies
   */
  uintptr_t num_currencies;
  /**
   * Only deposits applied at or after this unix timestamp (can be null)
   */
  const int64_t *start;
  /**
   * Only deposits applied at or before this unix timestamp (can be null)
   */
  const int64_t *end;
} lb_get_deposits_options_t;

/**
 * Options for the withdrawal list
 */
typedef struct lb_get_withdrawals_options_t {
  /**
   * Page number (can be null, default 1)
   */
  const int32_t *page;
  /**
   * Page size (can be null; default 20, max 50: larger values are sent as
   * 50, and 0 or a negative value as the default 20)
   */
  const int32_t *size;
  /**
   * Only withdrawals applied at or after this unix timestamp (can be null)
   */
  const int64_t *start;
  /**
   * Only withdrawals applied at or before this unix timestamp (can be null)
   */
  const int64_t *end;
} lb_get_withdrawals_options_t;

/**
 * Options for the fund list request.
 */
typedef struct lb_get_funds_options_t {
  /**
   * Server-defined filter object as a JSON string (can be null). Invalid
   * JSON fails the call with a JSON decode error.
   */
  const char *filter;
  /**
   * Quick-filter ids (can be null)
   */
  const int64_t *quick_ids;
  /**
   * Number of quick-filter ids
   */
  uintptr_t num_quick_ids;
  /**
   * Earning-rate time intervals (can be null)
   */
  const char *const *time_interval;
  /**
   * Number of time intervals
   */
  uintptr_t num_time_interval;
} lb_get_funds_options_t;

/**
 * Options for the fund analysis / trend / comparison request.
 */
typedef struct lb_get_fund_analysis_options_t {
  /**
   * Analysis period (can be null)
   */
  const int32_t *period;
} lb_get_fund_analysis_options_t;

/**
 * Paging options (page / size).
 */
typedef struct lb_fund_page_options_t {
  /**
   * Page number (can be null)
   */
  const int32_t *page;
  /**
   * Page size (can be null)
   */
  const int32_t *size;
} lb_fund_page_options_t;

/**
 * Net-value range options (relative months / years before now).
 */
typedef struct lb_fund_nav_range_options_t {
  /**
   * Number of months before now (can be null)
   */
  const int32_t *month_before;
  /**
   * Number of years before now (can be null)
   */
  const int32_t *year_before;
} lb_fund_nav_range_options_t;

/**
 * Options for the fund holdings request.
 */
typedef struct lb_get_fund_holdings_options_t {
  /**
   * Scene (can be null)
   */
  const int32_t *scene;
} lb_get_fund_holdings_options_t;

/**
 * Options for the fund stock-holdings (reverse) request.
 */
typedef struct lb_get_fund_stock_holdings_options_t {
  /**
   * Maximum number of stocks to return (can be null)
   */
  const int32_t *limit;
} lb_get_fund_stock_holdings_options_t;

/**
 * Options for the fund positions overview request.
 */
typedef struct lb_fund_positions_options_t {
  /**
   * Account channel (can be null)
   */
  const char *account_channel;
  /**
   * Account id (can be null)
   */
  const int64_t *aaid;
} lb_fund_positions_options_t;

/**
 * Options for a single fund position detail request.
 */
typedef struct lb_get_fund_position_options_t {
  /**
   * Account channel (can be null)
   */
  const char *account_channel;
  /**
   * Account id (can be null)
   */
  const int64_t *aaid;
  /**
   * Range start (can be null)
   */
  const char *start;
  /**
   * Range end (can be null)
   */
  const char *end;
} lb_get_fund_position_options_t;

/**
 * Options for a single fund position cumulative-profit request.
 */
typedef struct lb_get_fund_position_profits_options_t {
  /**
   * Account channel (can be null)
   */
  const char *account_channel;
  /**
   * Account id (can be null)
   */
  const int64_t *aaid;
  /**
   * Range start (can be null)
   */
  const char *start;
  /**
   * Range end (can be null)
   */
  const char *end;
  /**
   * Page number (can be null)
   */
  const int32_t *page;
  /**
   * Page size (can be null)
   */
  const int32_t *size;
} lb_get_fund_position_profits_options_t;

/**
 * Options for a single fund position dividend request.
 */
typedef struct lb_get_fund_position_dividends_options_t {
  /**
   * Account channel (can be null)
   */
  const char *account_channel;
  /**
   * Account id (can be null)
   */
  const int64_t *aaid;
  /**
   * Currency (can be null)
   */
  const char *currency;
  /**
   * Range start (unix seconds) (can be null)
   */
  const int64_t *start;
  /**
   * Range end (unix seconds) (can be null)
   */
  const int64_t *end;
  /**
   * Page number (can be null)
   */
  const int32_t *page;
  /**
   * Page size (can be null)
   */
  const int32_t *size;
} lb_get_fund_position_dividends_options_t;

/**
 * Options for the fund orders list request.
 */
typedef struct lb_get_fund_orders_options_t {
  /**
   * Filter by fund counter ids (can be null)
   */
  const char *const *counter_ids;
  /**
   * Number of fund counter ids
   */
  uintptr_t num_counter_ids;
  /**
   * Filter by actions (comma-separated) (can be null)
   */
  const char *actions;
  /**
   * Filter by states (comma-separated) (can be null)
   */
  const char *states;
  /**
   * Filter by currency (can be null)
   */
  const char *currency;
  /**
   * Range start (unix seconds) (can be null)
   */
  const int64_t *start;
  /**
   * Range end (unix seconds) (can be null)
   */
  const int64_t *end;
  /**
   * Page number (can be null)
   */
  const int32_t *page;
  /**
   * Page size (can be null)
   */
  const int32_t *size;
} lb_get_fund_orders_options_t;

/**
 * Options for the fund transactions (cash-flow) list request.
 */
typedef struct lb_get_fund_transactions_options_t {
  /**
   * Account channel (can be null)
   */
  const char *account_channel;
  /**
   * Business type (can be null)
   */
  const char *business_type;
  /**
   * Category (can be null)
   */
  const char *category;
  /**
   * Currencies (comma-separated) (can be null)
   */
  const char *currencies;
  /**
   * Range start (unix seconds) (can be null)
   */
  const int64_t *start;
  /**
   * Range end (unix seconds) (can be null)
   */
  const int64_t *end;
  /**
   * Page number (can be null)
   */
  const int32_t *page;
  /**
   * Page size (can be null)
   */
  const int32_t *size;
} lb_get_fund_transactions_options_t;

/**
 * Options for validating a fund order.
 */
typedef struct lb_validate_fund_order_options_t {
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Action (buy/sell)
   */
  const char *action;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Amount (for amount-based orders) (can be null)
   */
  const char *amount;
  /**
   * Units (for unit-based orders) (can be null)
   */
  const char *units;
  /**
   * Dividend option (can be null)
   */
  const int32_t *dividend_option;
  /**
   * Fund source (can be null)
   */
  const int32_t *fund_source;
  /**
   * Account channel (can be null)
   */
  const char *account_channel;
} lb_validate_fund_order_options_t;

/**
 * Options for submitting a fund order.
 */
typedef struct lb_submit_fund_order_options_t {
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Action (buy/sell)
   */
  const char *action;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Amount (for amount-based orders) (can be null)
   */
  const char *amount;
  /**
   * Units (for unit-based orders) (can be null)
   */
  const char *units;
  /**
   * Dividend option (can be null)
   */
  const int32_t *dividend_option;
  /**
   * Fee (can be null)
   */
  const char *fee;
  /**
   * Whether to sell all (can be null)
   */
  const bool *is_sell_all;
  /**
   * Remark (can be null)
   */
  const char *remark;
  /**
   * Trade method (can be null)
   */
  const int32_t *trade_method;
} lb_submit_fund_order_options_t;

/**
 * Grid trading rule — parameters for submit / replace.
 */
typedef struct lb_grid_trade_rule_t {
  /**
   * Base price the grid is anchored to (can be null)
   */
  const struct lb_decimal_t *submitted_base_price;
  /**
   * Upper price bound (can be null)
   */
  const struct lb_decimal_t *upper_limit_price;
  /**
   * Lower price bound (can be null)
   */
  const struct lb_decimal_t *lower_limit_price;
  /**
   * Trigger price type (only `1` / `2` allowed) (can be null)
   */
  const int32_t *trigger_price_type;
  /**
   * Upward trigger spread (absolute) (can be null)
   */
  const struct lb_decimal_t *trigger_spread_up;
  /**
   * Downward trigger spread (absolute) (can be null)
   */
  const struct lb_decimal_t *trigger_spread_down;
  /**
   * Upward trigger percent (can be null)
   */
  const struct lb_decimal_t *trigger_percent_up;
  /**
   * Downward trigger percent (can be null)
   */
  const struct lb_decimal_t *trigger_percent_down;
  /**
   * Whether a single grid level may trigger multiple times (can be null)
   */
  const bool *multiple_trigger;
  /**
   * Time in force (`0` = Day, `1` = GTC, `6` = GTD) (can be null)
   */
  const int32_t *time_in_force;
  /**
   * Quantity handled when the upper bound is reached (can be null)
   */
  const struct lb_decimal_t *upper_limit_quantity;
  /**
   * Quantity handled when the lower bound is reached (can be null)
   */
  const struct lb_decimal_t *lower_limit_quantity;
  /**
   * Expiry time (unix seconds), used with GTD (can be null)
   */
  const int64_t *expire_time;
  /**
   * Action when the upper bound is reached (only `1` / `2` allowed) (can be
   * null)
   */
  const int32_t *upper_limit_event;
  /**
   * Action when the lower bound is reached (only `1` / `2` allowed) (can be
   * null)
   */
  const int32_t *lower_limit_event;
  /**
   * Sell-side order-book depth (-5..5, `0` = use `grid_order_type_up`) (can
   * be null)
   */
  const int32_t *trigger_sell_depth;
  /**
   * Buy-side order-book depth (-5..5, `0` = use `grid_order_type_down`) (can
   * be null)
   */
  const int32_t *trigger_buy_depth;
  /**
   * Quantity per trigger (can be null)
   */
  const struct lb_decimal_t *trigger_quantity;
  /**
   * Whether short selling is allowed (can be null)
   */
  const bool *support_shortsell;
  /**
   * Regular trading hours flag (`0` / `1` / `2`) (can be null)
   */
  const int32_t *rth;
  /**
   * Sell-side order type when depth is `0` (`GMO` / `GLO` / `GTG`) (can be
   * null)
   */
  const char *grid_order_type_up;
  /**
   * Buy-side order type when depth is `0` (`GMO` / `GLO` / `GTG`) (can be
   * null)
   */
  const char *grid_order_type_down;
} lb_grid_trade_rule_t;

/**
 * Options for submit grid trading order request
 */
typedef struct lb_submit_grid_order_options_t {
  /**
   * Security symbol (e.g. `700.HK`)
   */
  const char *symbol;
  /**
   * Settlement currency
   */
  const char *settlement_currency;
  /**
   * Grid trading rule
   */
  struct lb_grid_trade_rule_t grid_trading_rule;
} lb_submit_grid_order_options_t;

/**
 * Options for replace grid trading order request
 */
typedef struct lb_replace_grid_order_options_t {
  /**
   * Grid master order ID
   */
  const char *order_id;
  /**
   * Grid trading rule
   */
  struct lb_grid_trade_rule_t grid_trading_rule;
} lb_replace_grid_order_options_t;

/**
 * Options for get grid trading orders (list) request
 */
typedef struct lb_get_grid_orders_options_t {
  /**
   * Page number (can be null)
   */
  const int32_t *page;
  /**
   * Page size (can be null)
   */
  const int32_t *limit;
  /**
   * Market (can be null)
   */
  const enum lb_market_t *market;
  /**
   * Comma-joined status filter (e.g. `Performing,Suspended`) (can be null)
   */
  const char *status;
  /**
   * Security symbol filter (e.g. `700.HK`) (can be null)
   */
  const char *symbol;
  /**
   * Sort field (can be null)
   */
  const char *sort_by;
  /**
   * Sort order (can be null)
   */
  const char *sort_order;
} lb_get_grid_orders_options_t;

/**
 * Options for query grid trading orders by IDs request
 */
typedef struct lb_get_grid_orders_by_ids_options_t {
  /**
   * Grid master order IDs
   */
  const char *const *order_ids;
  /**
   * Number of order IDs
   */
  uintptr_t num_order_ids;
} lb_get_grid_orders_by_ids_options_t;

/**
 * Options for get grid trading order detail request
 */
typedef struct lb_get_grid_order_detail_options_t {
  /**
   * Grid master order ID
   */
  const char *order_id;
  /**
   * History cursor for paging through the trigger history (can be null)
   */
  const char *history_id;
  /**
   * Page size (can be null)
   */
  const int32_t *limit;
} lb_get_grid_order_detail_options_t;

/**
 * Options for get grid trading trigger history request
 */
typedef struct lb_get_grid_trigger_history_options_t {
  /**
   * Grid master order ID
   */
  const char *grid_order_id;
  /**
   * Page number (can be null)
   */
  const int32_t *page;
  /**
   * Page size (can be null)
   */
  const int32_t *limit;
} lb_get_grid_trigger_history_options_t;

/**
 * HTTP Header
 */
typedef struct lb_http_header_t {
  const char *name;
  const char *value;
} lb_http_header_t;

/**
 * Quote message
 */
typedef struct lb_push_quote_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Latest price
   */
  const struct lb_decimal_t *last_done;
  /**
   * Open
   */
  const struct lb_decimal_t *open;
  /**
   * High
   */
  const struct lb_decimal_t *high;
  /**
   * Low
   */
  const struct lb_decimal_t *low;
  /**
   * Time of latest price
   */
  int64_t timestamp;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Turnover
   */
  const struct lb_decimal_t *turnover;
  /**
   * Security trading status
   */
  enum lb_trade_status_t trade_status;
  /**
   * Trade session
   */
  enum lb_trade_session_t trade_session;
  /**
   * Increase volume between pushes
   */
  int64_t current_volume;
  /**
   * Increase turnover between pushes
   */
  const struct lb_decimal_t *current_turnover;
} lb_push_quote_t;

typedef void (*lb_quote_callback_t)(const struct lb_quote_context_t*,
                                    const struct lb_push_quote_t*,
                                    void*);

/**
 * Depth
 */
typedef struct lb_depth_t {
  /**
   * Position
   */
  int32_t position;
  /**
   * Price
   */
  const struct lb_decimal_t *price;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Number of orders
   */
  int64_t order_num;
} lb_depth_t;

/**
 * Quote message
 */
typedef struct lb_push_depth_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Ask depth
   */
  const struct lb_depth_t *asks;
  /**
   * Number of asks
   */
  uintptr_t num_asks;
  /**
   * Bid depth
   */
  const struct lb_depth_t *bids;
  /**
   * Number of bids
   */
  uintptr_t num_bids;
} lb_push_depth_t;

typedef void (*lb_depth_callback_t)(const struct lb_quote_context_t*,
                                    const struct lb_push_depth_t*,
                                    void*);

/**
 * Brokers
 */
typedef struct lb_brokers_t {
  /**
   * Position
   */
  int32_t position;
  /**
   * Broker IDs
   */
  const int32_t *broker_ids;
  /**
   * Number of broker IDs
   */
  uintptr_t num_broker_ids;
} lb_brokers_t;

/**
 * Brokers message
 */
typedef struct lb_push_brokers_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Ask depth
   */
  const struct lb_brokers_t *ask_brokers;
  /**
   * Number of ask brokers
   */
  uintptr_t num_ask_brokers;
  /**
   * Bid depth
   */
  const struct lb_brokers_t *bid_brokers;
  /**
   * Number of bid brokers
   */
  uintptr_t num_bid_brokers;
} lb_push_brokers_t;

typedef void (*lb_brokers_callback_t)(const struct lb_quote_context_t*,
                                      const struct lb_push_brokers_t*,
                                      void*);

/**
 * Trade
 */
typedef struct lb_trade_t {
  /**
   * Price
   */
  const struct lb_decimal_t *price;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Time of trading
   */
  int64_t timestamp;
  /**
   * Trade type
   *
   * HK
   *
   * - `*` - Overseas trade
   * - `D` - Odd-lot trade
   * - `M` - Non-direct off-exchange trade
   * - `P` - Late trade (Off-exchange previous day)
   * - `U` - Auction trade
   * - `X` - Direct off-exchange trade
   * - `Y` - Automatch internalized
   * - `<empty string>` -  Automatch normal
   *
   * US
   *
   * - `<empty string>` - Regular sale
   * - `A` - Acquisition
   * - `B` - Bunched trade
   * - `D` - Distribution
   * - `F` - Intermarket sweep
   * - `G` - Bunched sold trades
   * - `H` - Price variation trade
   * - `I` - Odd lot trade
   * - `K` - Rule 155 trde(NYSE MKT)
   * - `M` - Market center close price
   * - `P` - Prior reference price
   * - `Q` - Market center open price
   * - `S` - Split trade
   * - `V` - Contingent trade
   * - `W` - Average price trade
   * - `X` - Cross trade
   * - `1` - Stopped stock(Regular trade)
   */
  const char *trade_type;
  /**
   * Trade direction
   */
  enum lb_trade_direction_t direction;
  /**
   * Trade session
   */
  enum lb_trade_session_t trade_session;
} lb_trade_t;

/**
 * Trades message
 */
typedef struct lb_push_trades_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Trades data
   */
  const struct lb_trade_t *trades;
  /**
   * Number of trades
   */
  uintptr_t num_trades;
} lb_push_trades_t;

typedef void (*lb_trades_callback_t)(const struct lb_quote_context_t*,
                                     const struct lb_push_trades_t*,
                                     void*);

/**
 * Candlestick
 */
typedef struct lb_candlestick_t {
  /**
   * Close price
   */
  const struct lb_decimal_t *close;
  /**
   * Open price
   */
  const struct lb_decimal_t *open;
  /**
   * Low price
   */
  const struct lb_decimal_t *low;
  /**
   * High price
   */
  const struct lb_decimal_t *high;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Turnover
   */
  const struct lb_decimal_t *turnover;
  /**
   * Timestamp
   */
  int64_t timestamp;
  /**
   * Trade session
   */
  enum lb_trade_session_t trade_session;
} lb_candlestick_t;

/**
 * Candlestick updated message
 */
typedef struct lb_push_candlestick_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Period type
   */
  enum lb_period_t period;
  /**
   * Candlestick
   */
  struct lb_candlestick_t candlestick;
  /**
   * Is confirmed
   */
  bool is_confirmed;
} lb_push_candlestick_t;

typedef void (*lb_candlestick_callback_t)(const struct lb_quote_context_t*,
                                          const struct lb_push_candlestick_t*,
                                          void*);

typedef struct lb_date_t {
  int32_t year;
  uint8_t month;
  uint8_t day;
} lb_date_t;

typedef struct lb_time_t {
  uint8_t hour;
  uint8_t minute;
  uint8_t second;
} lb_time_t;

typedef struct lb_datetime_t {
  struct lb_date_t date;
  struct lb_time_t time;
} lb_datetime_t;

/**
 * An request to create a watchlist group
 */
typedef struct lb_create_watchlist_group_t {
  /**
   * Group name
   */
  const char *name;
  /**
   * Securities
   */
  const char *const *securities;
  /**
   * Number of securities
   */
  uintptr_t num_securities;
} lb_create_watchlist_group_t;

/**
 * An request to update a watchlist group
 */
typedef struct lb_update_watchlist_group_t {
  /**
   * Flags
   */
  uint32_t flags;
  /**
   * Group id
   */
  int64_t id;
  /**
   * Group name
   */
  const char *name;
  /**
   * Securities
   */
  const char *const *securities;
  /**
   * Number of securities
   */
  uintptr_t num_securities;
  /**
   * Securities update mode
   */
  enum lb_securities_update_mode_t mode;
} lb_update_watchlist_group_t;

/**
 * A leg of a multi-leg combination order
 */
typedef struct CMultiLegOrderLeg {
  /**
   * Option symbol, in `ticker.region` format
   */
  const char *symbol;
  /**
   * Order side
   */
  enum lb_order_side_t side;
  /**
   * Position direction
   */
  enum CMultiLegPosition position;
  /**
   * Leg ratio quantity
   */
  const struct lb_decimal_t *ratio_quantity;
  /**
   * Strike price (maybe null)
   */
  const struct lb_decimal_t *strike_price;
  /**
   * Option expiry date (maybe null)
   */
  const struct lb_date_t *expire_date;
  /**
   * Contract type
   */
  enum CContractDirection contract_direction;
} CMultiLegOrderLeg;

/**
 * Multi-leg strategy information
 */
typedef struct CMultiLegInfo {
  /**
   * Multi-leg strategy
   */
  enum CMultiLegStrategy strategy;
  /**
   * Strategy name
   */
  const char *strategy_name;
  /**
   * Multi-leg combination ID
   */
  const char *multileg_id;
  /**
   * Multi-leg combination code
   */
  const char *code;
  /**
   * Legs of the combination order
   */
  const struct CMultiLegOrderLeg *legs;
  /**
   * Number of legs
   */
  uintptr_t num_legs;
} CMultiLegInfo;

/**
 * Order changed message
 */
typedef struct lb_push_order_changed_t {
  /**
   * Order side
   */
  enum lb_order_side_t side;
  /**
   * Stock name
   */
  const char *stock_name;
  /**
   * Submitted quantity
   */
  const struct lb_decimal_t *submitted_quantity;
  /**
   * Order symbol
   */
  const char *symbol;
  /**
   * Order type: `LO` or `MO` only; other order types are rejected
   */
  enum lb_order_type_t order_type;
  /**
   * Submitted price
   */
  const struct lb_decimal_t *submitted_price;
  /**
   * Executed quantity
   */
  const struct lb_decimal_t *executed_quantity;
  /**
   * Executed price (maybe null)
   */
  const struct lb_decimal_t *executed_price;
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Order status
   */
  enum lb_order_status_t status;
  /**
   * Submitted time
   */
  int64_t submitted_at;
  /**
   * Last updated time
   */
  int64_t updated_at;
  /**
   * Order trigger price (maybe null)
   */
  const struct lb_decimal_t *trigger_price;
  /**
   * Rejected message or remark
   */
  const char *msg;
  /**
   * Order tag
   */
  enum lb_order_tag_t tag;
  /**
   * Conditional order trigger status (maybe null)
   */
  const enum lb_trigger_status_t *trigger_status;
  /**
   * Conditional order trigger time (maybe null)
   */
  const int64_t *trigger_at;
  /**
   * Trailing amount (maybe null)
   */
  const struct lb_decimal_t *trailing_amount;
  /**
   * Trailing percent (maybe null)
   */
  const struct lb_decimal_t *trailing_percent;
  /**
   * Limit offset amount (maybe null)
   */
  const struct lb_decimal_t *limit_offset;
  /**
   * Account no
   */
  const char *account_no;
  /**
   * Last share (maybe null)
   */
  const struct lb_decimal_t *last_share;
  /**
   * Last price (maybe null)
   */
  const struct lb_decimal_t *last_price;
  /**
   * Remark message
   */
  const char *remark;
  /**
   * Whether multi_leg is valid (true only for multi-leg option combination
   * orders)
   */
  bool has_multi_leg;
  /**
   * Multi-leg strategy information (only valid when has_multi_leg is true)
   */
  struct CMultiLegInfo multi_leg;
} lb_push_order_changed_t;

typedef void (*lb_order_changed_callback_t)(const struct lb_trade_context_t*,
                                            const struct lb_push_order_changed_t*,
                                            void*);

/**
 * Grid trading master-order changed message.
 */
typedef struct lb_push_grid_order_changed_t {
  /**
   * Grid master order ID
   */
  const char *order_id;
  /**
   * Order status
   */
  const char *status;
  /**
   * Security symbol (e.g. `700.HK`)
   */
  const char *symbol;
  /**
   * Suspend reason, if any
   */
  const char *suspend_reason;
  /**
   * Submitted base price
   */
  const char *submitted_base_price;
  /**
   * Current base price
   */
  const char *current_base_price;
  /**
   * Upper price bound
   */
  const char *upper_limit_price;
  /**
   * Lower price bound
   */
  const char *lower_limit_price;
  /**
   * Trigger price type
   */
  int32_t trigger_price_type;
  /**
   * Quantity per trigger
   */
  const char *trigger_quantity;
  /**
   * Settlement currency
   */
  const char *settlement_currency;
  /**
   * Time in force (`0` = Day, `1` = GTC, `6` = GTD)
   */
  int32_t time_in_force;
  /**
   * Regular trading hours flag
   */
  int32_t rth;
  /**
   * Sell-side order type when depth is 0
   */
  const char *grid_order_type_up;
  /**
   * Buy-side order type when depth is 0
   */
  const char *grid_order_type_down;
} lb_push_grid_order_changed_t;

typedef void (*COnGridOrderChangedCallback)(const struct lb_trade_context_t*,
                                            const struct lb_push_grid_order_changed_t*,
                                            void*);

/**
 * Options for get history executions request
 */
typedef struct lb_get_history_executions_options_t {
  /**
   * Start time (can be null)
   */
  const int64_t *start_at;
  /**
   * End time (can be null)
   */
  const int64_t *end_at;
  /**
   * Security code (can be null)
   */
  const char *symbol;
} lb_get_history_executions_options_t;

/**
 * Options for get today executions request
 */
typedef struct lb_get_today_executions_options_t {
  /**
   * Security code (can be null)
   */
  const char *symbol;
  /**
   * Order id (can be null)
   */
  const char *order_id;
} lb_get_today_executions_options_t;

/**
 * Options for get all executions request
 */
typedef struct lb_get_all_executions_options_t {
  /**
   * Security code (can be null)
   */
  const char *symbol;
  /**
   * Order id (can be null)
   */
  const char *order_id;
  /**
   * Start time (can be null)
   */
  const int64_t *start_at;
  /**
   * End time (can be null)
   */
  const int64_t *end_at;
  /**
   * Page number (can be null)
   */
  const uint64_t *page;
} lb_get_all_executions_options_t;

/**
 * Options for get history orders request
 */
typedef struct lb_get_history_orders_options_t {
  /**
   * Security symbol (can be null)
   */
  const char *symbol;
  /**
   * Order status (can be null)
   */
  const enum lb_order_status_t *status;
  /**
   * Number of order status
   */
  uintptr_t num_status;
  /**
   * Order side (can be null)
   */
  const enum lb_order_side_t *side;
  /**
   * Market (can be null)
   */
  const enum lb_market_t *market;
  /**
   * Start time (can be null)
   */
  const int64_t *start_at;
  /**
   * End time (can be null)
   */
  const int64_t *end_at;
} lb_get_history_orders_options_t;

/**
 * Options for get today orders request
 */
typedef struct lb_get_today_orders_options_t {
  /**
   * Security symbol (can be null)
   */
  const char *symbol;
  /**
   * Order status (can be null)
   */
  const enum lb_order_status_t *status;
  /**
   * Number of order status
   */
  uintptr_t num_status;
  /**
   * Order side (can be null)
   */
  const enum lb_order_side_t *side;
  /**
   * Market (can be null)
   */
  const enum lb_market_t *market;
  /**
   * Order id (can be null)
   */
  const char *order_id;
  /**
   * Filter by attached order (can be null)
   */
  const bool *is_attached;
} lb_get_today_orders_options_t;

/**
 * Options for replace attached order params
 */
typedef struct CReplaceAttachedParams {
  /**
   * Attached order type
   */
  enum CAttachedOrderType attached_order_type;
  /**
   * Take-profit trigger price (can be null)
   */
  const struct lb_decimal_t *profit_taker_price;
  /**
   * Stop-loss trigger price (can be null)
   */
  const struct lb_decimal_t *stop_loss_price;
  /**
   * Time in force type (can be null)
   */
  const enum lb_time_in_force_type_t *time_in_force;
  /**
   * Expiry time unix timestamp (can be null)
   */
  const int64_t *expire_time;
  /**
   * Order type to submit after trigger (can be null)
   */
  const enum lb_order_type_t *activate_order_type;
  /**
   * Take-profit limit price (can be null)
   */
  const struct lb_decimal_t *profit_taker_submit_price;
  /**
   * Stop-loss limit price (can be null)
   */
  const struct lb_decimal_t *stop_loss_submit_price;
  /**
   * RTH setting for activated order (can be null)
   */
  const enum lb_outside_rth_t *activate_rth;
  /**
   * Take-profit order ID (can be null)
   */
  const int64_t *profit_taker_id;
  /**
   * Stop-loss order ID (can be null)
   */
  const int64_t *stop_loss_id;
  /**
   * Cancel all attached orders flag (can be null)
   */
  const bool *cancel_all_attached;
  /**
   * Main order ID (can be null)
   */
  const int64_t *main_id;
  /**
   * Quantity (can be null)
   */
  const struct lb_decimal_t *quantity;
  /**
   * Market price (can be null)
   */
  const struct lb_decimal_t *market_price;
  /**
   * Bid/ask depth level for the take-profit limit order submitted price,
   * valid when `activate_order_type` is `LIT` (can be null)
   */
  const int32_t *profit_taker_depth_level;
  /**
   * Bid/ask depth level for the stop-loss limit order submitted price,
   * valid when `activate_order_type` is `LIT` (can be null)
   */
  const int32_t *stop_loss_depth_level;
} CReplaceAttachedParams;

/**
 * Options for replace order request
 */
typedef struct lb_replace_order_options_t {
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * Quantity
   */
  const struct lb_decimal_t *quantity;
  /**
   * Price (can be null)
   */
  const struct lb_decimal_t *price;
  /**
   * Trigger price (can be null)
   */
  const struct lb_decimal_t *trigger_price;
  /**
   * Limit offset (can be null)
   */
  const struct lb_decimal_t *limit_offset;
  /**
   * Trailing amount (can be null)
   */
  const struct lb_decimal_t *trailing_amount;
  /**
   * Trailing percent (can be null)
   */
  const struct lb_decimal_t *trailing_percent;
  /**
   * Limit depth level (can be null)
   */
  const int32_t *limit_depth_level;
  /**
   * Trigger count (can be null)
   */
  const int32_t *trigger_count;
  /**
   * Monitor price (can be null)
   */
  const struct lb_decimal_t *monitor_price;
  /**
   * Remark (can be null)
   */
  const char *remark;
  /**
   * Attached order parameters (can be null)
   */
  const struct CReplaceAttachedParams *attached_params;
  /**
   * New time-condition submit time, Unix timestamp in seconds; must be
   * later than now and no more than 90 days ahead (can be null to keep the
   * current time condition)
   */
  const int64_t *delayed_until;
  /**
   * Clear the time condition, turning the order into a regular order
   * (takes precedence over `delayed_until`)
   */
  bool clear_delayed_until;
} lb_replace_order_options_t;

/**
 * Options for submit attached order params
 */
typedef struct CSubmitAttachedParams {
  /**
   * Attached order type
   */
  enum CAttachedOrderType attached_order_type;
  /**
   * Take-profit trigger price (can be null)
   */
  const struct lb_decimal_t *profit_taker_price;
  /**
   * Stop-loss trigger price (can be null)
   */
  const struct lb_decimal_t *stop_loss_price;
  /**
   * Time in force type (can be null)
   */
  const enum lb_time_in_force_type_t *time_in_force;
  /**
   * Expiry time unix timestamp (can be null)
   */
  const int64_t *expire_time;
  /**
   * Order type to submit after trigger (can be null)
   */
  const enum lb_order_type_t *activate_order_type;
  /**
   * Take-profit limit price (can be null)
   */
  const struct lb_decimal_t *profit_taker_submit_price;
  /**
   * Stop-loss limit price (can be null)
   */
  const struct lb_decimal_t *stop_loss_submit_price;
  /**
   * RTH setting for activated order (can be null)
   */
  const enum lb_outside_rth_t *activate_rth;
  /**
   * Bid/ask depth level for the take-profit limit order submitted price,
   * valid when `activate_order_type` is `LIT` (can be null)
   */
  const int32_t *profit_taker_depth_level;
  /**
   * Bid/ask depth level for the stop-loss limit order submitted price,
   * valid when `activate_order_type` is `LIT` (can be null)
   */
  const int32_t *stop_loss_depth_level;
} CSubmitAttachedParams;

/**
 * Options for submit order request
 */
typedef struct lb_submit_order_options_t {
  /**
   * Security symbol
   */
  const char *symbol;
  /**
   * Order type
   */
  enum lb_order_type_t order_type;
  /**
   * Order side
   */
  enum lb_order_side_t side;
  /**
   * Submitted price
   */
  const struct lb_decimal_t *submitted_quantity;
  /**
   * Time in force type
   */
  enum lb_time_in_force_type_t time_in_force;
  /**
   * Submitted price (can be null)
   */
  const struct lb_decimal_t *submitted_price;
  /**
   * Trigger price (`LIT` / `MIT` Required) (can be null)
   */
  const struct lb_decimal_t *trigger_price;
  /**
   * Limit offset amount (`TSLPAMT` / `TSLPPCT` Required) (can be null)
   */
  const struct lb_decimal_t *limit_offset;
  /**
   * Trailing amount (`TSLPAMT` / `TSMAMT` Required) (can be null)
   */
  const struct lb_decimal_t *trailing_amount;
  /**
   * Trailing percent (`TSLPPCT` / `TSMAPCT` Required) (can be null)
   */
  const struct lb_decimal_t *trailing_percent;
  /**
   * Long term order expire date (Required when `time_in_force` is
   * `GoodTilDate`) (can be null)
   */
  const struct lb_date_t *expire_date;
  /**
   * Enable or disable outside regular trading hours (can be null)
   */
  const enum lb_outside_rth_t *outside_rth;
  /**
   * Limit depth level (can be null)
   */
  const int32_t *limit_depth_level;
  /**
   * Trigger count (can be null)
   */
  const int32_t *trigger_count;
  /**
   * Monitor price (can be null)
   */
  const struct lb_decimal_t *monitor_price;
  /**
   * Remark (Maximum 64 characters) (can be null)
   */
  const char *remark;
  /**
   * Idempotent request ID for preventing duplicate orders (can be null).
   * If not specified, idempotency control is skipped.
   * The server caches this ID for 10 minutes.
   */
  const char *client_request_id;
  /**
   * Attached order parameters (can be null)
   */
  const struct CSubmitAttachedParams *attached_params;
  /**
   * Time-condition submit time, Unix timestamp in seconds (can be null).
   * The order is held in `DelayedNotReported` status and only submitted at
   * this time, which must be later than now and no more than 90 days ahead.
   */
  const int64_t *delayed_until;
} lb_submit_order_options_t;

/**
 * A leg of a multi-leg combination order to submit
 */
typedef struct CSubmitMultiLegOrderLeg {
  /**
   * Option symbol, in `ticker.region` format (e.g. `QQQ260731C764000.US`)
   */
  const char *symbol;
  /**
   * Leg ratio quantity — must be a positive number.  The direction of each
   * leg is implied by the strategy together with the order side, not by the
   * sign of this value; a negative or zero ratio is rejected by the server
   * with `602001`.
   */
  const struct lb_decimal_t *ratio_quantity;
} CSubmitMultiLegOrderLeg;

/**
 * Options for submit multi-leg order request
 */
typedef struct CSubmitMultiLegOrderOptions {
  /**
   * Order side
   */
  enum lb_order_side_t side;
  /**
   * Order type
   */
  enum lb_order_type_t order_type;
  /**
   * Submitted quantity (number of combinations)
   */
  const struct lb_decimal_t *submitted_quantity;
  /**
   * Multi-leg strategy
   */
  enum CMultiLegStrategy strategy;
  /**
   * Legs of the combination order
   */
  const struct CSubmitMultiLegOrderLeg *legs;
  /**
   * Number of legs
   */
  uintptr_t num_legs;
  /**
   * Submitted price (required for limit order types such as `LO`) (can be
   * null)
   */
  const struct lb_decimal_t *submitted_price;
  /**
   * Remark (Maximum 255 characters) (can be null)
   */
  const char *remark;
  /**
   * Idempotent request ID for preventing duplicate orders (can be null).
   * If not specified, idempotency control is skipped.
   * The server caches this ID for 10 minutes.
   */
  const char *client_request_id;
  /**
   * Time-condition submit time, Unix timestamp in seconds (can be null);
   * must be later than now and no more than 90 days ahead. Only `LO` / `MO`
   * support time conditions.
   */
  const int64_t *delayed_until;
} CSubmitMultiLegOrderOptions;

/**
 * Options for get cash flow request
 */
typedef struct lb_get_cash_flow_options_t {
  /**
   * Start time
   */
  int64_t start_at;
  /**
   * End time
   */
  int64_t end_at;
  /**
   * Business type (can be null)
   */
  const enum lb_balance_type_t *business_type;
  /**
   * Security symbol (can be null)
   */
  const char *symbol;
  /**
   * Page number (can be null)
   */
  const uintptr_t *page;
  /**
   * Page size (can be null)
   */
  const uintptr_t *size;
} lb_get_cash_flow_options_t;

/**
 * Options for get fund positions request
 */
typedef struct lb_get_fund_positions_options_t {
  /**
   * Fund symbols (can be null)
   */
  const char *const *symbols;
  /**
   * Number of fund symbols
   */
  uintptr_t num_symbols;
} lb_get_fund_positions_options_t;

/**
 * Options for get stock positions request
 */
typedef struct lb_get_stock_positions_options_t {
  /**
   * Fund symbols (can be null)
   */
  const char *const *symbols;
  /**
   * Number of stock symbols
   */
  uintptr_t num_symbols;
} lb_get_stock_positions_options_t;

/**
 * Options for estimate maximum purchase quantity
 */
typedef struct lb_estimate_max_purchase_quantity_options_t {
  /**
   * Security symbol to estimate for
   */
  const char *symbol;
  /**
   * Order type
   */
  enum lb_order_type_t order_type;
  /**
   * Order price; may be null for market orders
   */
  const struct lb_decimal_t *price;
  /**
   * Order side (buy or sell)
   */
  enum lb_order_side_t side;
  /**
   * Settlement currency to use for the estimate (can be null)
   */
  const char *currency;
  /**
   * Existing order ID to exclude from available funds calculation (can be
   * null)
   */
  const char *order_id;
  /**
   * Whether to allow fractional share quantities in the result
   */
  bool fractional_shares;
} lb_estimate_max_purchase_quantity_options_t;

/**
 * A leg of a multi-leg combination for the pre-trade estimate
 */
typedef struct lb_estimate_multileg_order_leg_t {
  /**
   * Option or underlying-stock symbol, in `ticker.region` format
   * (e.g. `QQQ260731C764000.US`)
   */
  const char *symbol;
  /**
   * Leg order side (reserved; not in use for now) (can be null)
   */
  const enum lb_order_side_t *side;
} lb_estimate_multileg_order_leg_t;

/**
 * Options for estimating a multi-leg option combination's tradable quantity
 * and margin impact
 */
typedef struct lb_estimate_multileg_available_quantity_options_t {
  /**
   * Order side of the combination
   */
  enum lb_order_side_t side;
  /**
   * Order type
   */
  enum lb_order_type_t order_type;
  /**
   * Submitted quantity (number of combinations)
   */
  const struct lb_decimal_t *submitted_quantity;
  /**
   * Multi-leg strategy
   */
  enum CMultiLegStrategy strategy;
  /**
   * Legs of the combination
   */
  const struct lb_estimate_multileg_order_leg_t *legs;
  /**
   * Number of legs
   */
  uintptr_t num_legs;
  /**
   * Submitted price (required for `LO`; the
   * estimate is currently computed from market prices, so it does not change
   * the result) (can be null)
   */
  const struct lb_decimal_t *submitted_price;
} lb_estimate_multileg_available_quantity_options_t;

/**
 * Active subscription for a security
 */
typedef struct lb_subscription_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Bitmask of subscribed sub-types
   */
  uint8_t sub_types;
  /**
   * Pointer to array of subscribed candlestick periods
   */
  const enum lb_period_t *candlesticks;
  /**
   * Number of elements in the array.
   */
  uintptr_t num_candlesticks;
} lb_subscription_t;

/**
 * Security
 */
typedef struct lb_security_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Security name (zh-CN)
   */
  const char *name_cn;
  /**
   * Security name (en)
   */
  const char *name_en;
  /**
   * Security name (zh-HK)
   */
  const char *name_hk;
} lb_security_t;

/**
 * The basic information of securities
 */
typedef struct lb_security_static_info_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Security name (zh-CN)
   */
  const char *name_cn;
  /**
   * Security name (en)
   */
  const char *name_en;
  /**
   * Security name (zh-HK)
   */
  const char *name_hk;
  /**
   * Exchange which the security belongs to
   */
  const char *exchange;
  /**
   * Trading currency
   */
  const char *currency;
  /**
   * Lot size
   */
  int32_t lot_size;
  /**
   * Total shares
   */
  int64_t total_shares;
  /**
   * Circulating shares
   */
  int64_t circulating_shares;
  /**
   * HK shares (only HK stocks)
   */
  int64_t hk_shares;
  /**
   * Earnings per share
   */
  const struct lb_decimal_t *eps;
  /**
   * Earnings per share (TTM)
   */
  const struct lb_decimal_t *eps_ttm;
  /**
   * Net assets per share
   */
  const struct lb_decimal_t *bps;
  /**
   * Dividend (per share), **not** the dividend yield (ratio).
   */
  const struct lb_decimal_t *dividend_yield;
  /**
   * Types of supported derivatives
   */
  uint8_t stock_derivatives;
  /**
   * Board
   */
  enum lb_security_board_t board;
} lb_security_static_info_t;

/**
 * Quote of US pre/post market
 */
typedef struct lb_prepost_quote_t {
  /**
   * Latest price
   */
  const struct lb_decimal_t *last_done;
  /**
   * Time of latest price
   */
  int64_t timestamp;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Turnover
   */
  const struct lb_decimal_t *turnover;
  /**
   * High
   */
  const struct lb_decimal_t *high;
  /**
   * Low
   */
  const struct lb_decimal_t *low;
  /**
   * Close of the last trade session
   */
  const struct lb_decimal_t *prev_close;
} lb_prepost_quote_t;

/**
 * Quote of securitity
 */
typedef struct lb_security_quote_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Latest price
   */
  const struct lb_decimal_t *last_done;
  /**
   * Yesterday's close
   */
  const struct lb_decimal_t *prev_close;
  /**
   * Open
   */
  const struct lb_decimal_t *open;
  /**
   * High
   */
  const struct lb_decimal_t *high;
  /**
   * Low
   */
  const struct lb_decimal_t *low;
  /**
   * Time of latest price
   */
  int64_t timestamp;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Turnover
   */
  const struct lb_decimal_t *turnover;
  /**
   * Security trading status
   */
  enum lb_trade_status_t trade_status;
  /**
   * Quote of US pre market
   */
  const struct lb_prepost_quote_t *pre_market_quote;
  /**
   * Quote of US post market
   */
  const struct lb_prepost_quote_t *post_market_quote;
  /**
   * Quote of US overnight market
   */
  const struct lb_prepost_quote_t *overnight_quote;
} lb_security_quote_t;

/**
 * Quote of option
 */
typedef struct lb_option_quote_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Latest price
   */
  const struct lb_decimal_t *last_done;
  /**
   * Yesterday's close
   */
  const struct lb_decimal_t *prev_close;
  /**
   * Open
   */
  const struct lb_decimal_t *open;
  /**
   * High
   */
  const struct lb_decimal_t *high;
  /**
   * Low
   */
  const struct lb_decimal_t *low;
  /**
   * Time of latest price
   */
  int64_t timestamp;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Turnover
   */
  const struct lb_decimal_t *turnover;
  /**
   * Security trading status
   */
  enum lb_trade_status_t trade_status;
  /**
   * Implied volatility
   */
  const struct lb_decimal_t *implied_volatility;
  /**
   * Number of open positions
   */
  int64_t open_interest;
  /**
   * Exprity date
   */
  struct lb_date_t expiry_date;
  /**
   * Strike price
   */
  const struct lb_decimal_t *strike_price;
  /**
   * Contract multiplier
   */
  const struct lb_decimal_t *contract_multiplier;
  /**
   * Option type
   */
  enum lb_option_type_t contract_type;
  /**
   * Contract size
   */
  const struct lb_decimal_t *contract_size;
  /**
   * Option direction
   */
  enum lb_option_direction_t direction;
  /**
   * Underlying security historical volatility of the option
   */
  const struct lb_decimal_t *historical_volatility;
  /**
   * Underlying security symbol of the option
   */
  const char *underlying_symbol;
} lb_option_quote_t;

/**
 * Quote of warrant
 */
typedef struct lb_warrant_quote_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Latest price
   */
  const struct lb_decimal_t *last_done;
  /**
   * Yesterday's close
   */
  const struct lb_decimal_t *prev_close;
  /**
   * Open
   */
  const struct lb_decimal_t *open;
  /**
   * High
   */
  const struct lb_decimal_t *high;
  /**
   * Low
   */
  const struct lb_decimal_t *low;
  /**
   * Time of latest price
   */
  int64_t timestamp;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Turnover
   */
  const struct lb_decimal_t *turnover;
  /**
   * Security trading status
   */
  enum lb_trade_status_t trade_status;
  /**
   * Implied volatility
   */
  const struct lb_decimal_t *implied_volatility;
  /**
   * Exprity date
   */
  struct lb_date_t expiry_date;
  /**
   * Last tradalbe date
   */
  struct lb_date_t last_trade_date;
  /**
   * Outstanding ratio
   */
  const struct lb_decimal_t *outstanding_ratio;
  /**
   * Outstanding quantity
   */
  int64_t outstanding_quantity;
  /**
   * Conversion ratio
   */
  const struct lb_decimal_t *conversion_ratio;
  /**
   * Warrant type
   */
  enum lb_warrant_type_t category;
  /**
   * Strike price
   */
  const struct lb_decimal_t *strike_price;
  /**
   * Upper bound price
   */
  const struct lb_decimal_t *upper_strike_price;
  /**
   * Lower bound price
   */
  const struct lb_decimal_t *lower_strike_price;
  /**
   * Call price
   */
  const struct lb_decimal_t *call_price;
  /**
   * Underlying security symbol of the warrant
   */
  const char *underlying_symbol;
} lb_warrant_quote_t;

/**
 * Quote message
 */
typedef struct lb_security_depth_t {
  /**
   * Ask depth
   */
  const struct lb_depth_t *asks;
  /**
   * Number of asks
   */
  uintptr_t num_asks;
  /**
   * Bid depth
   */
  const struct lb_depth_t *bids;
  /**
   * Number of bids
   */
  uintptr_t num_bids;
} lb_security_depth_t;

/**
 * Security brokers
 */
typedef struct lb_security_brokers_t {
  /**
   * Ask brokers
   */
  const struct lb_brokers_t *ask_brokers;
  /**
   * Number of ask brokers
   */
  uintptr_t num_ask_brokers;
  /**
   * Bid brokers
   */
  const struct lb_brokers_t *bid_brokers;
  /**
   * Number of bid brokers
   */
  uintptr_t num_bid_brokers;
} lb_security_brokers_t;

/**
 * Participant info
 */
typedef struct lb_participant_info_t {
  /**
   * Broker IDs
   */
  const int32_t *broker_ids;
  /**
   * Number of broker IDs
   */
  uintptr_t num_broker_ids;
  /**
   * Participant name (zh-CN)
   */
  const char *name_cn;
  /**
   * Participant name (en)
   */
  const char *name_en;
  /**
   * Participant name (zh-HK)
   */
  const char *name_hk;
} lb_participant_info_t;

/**
 * Intraday line
 */
typedef struct lb_intraday_line_t {
  /**
   * Close price of the minute
   */
  const struct lb_decimal_t *price;
  /**
   * Start time of the minute
   */
  int64_t timestamp;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Turnover
   */
  const struct lb_decimal_t *turnover;
  /**
   * Average price
   */
  const struct lb_decimal_t *avg_price;
} lb_intraday_line_t;

/**
 * A single option contract of an option chain
 */
typedef struct lb_option_chain_contract_t {
  /**
   * Option contract code, in `ticker.region` format
   */
  const char *symbol;
  /**
   * Expiry date, in US Eastern time
   */
  struct lb_date_t expiry_date;
  /**
   * Strike price
   */
  const struct lb_decimal_t *strike_price;
  /**
   * Contract direction
   */
  enum lb_option_direction_t direction;
  /**
   * Special expiration cycle of the contract
   */
  enum lb_option_expiry_cycle_type_t option_type;
  /**
   * Whether the contract is a legacy contract left over from a corporate
   * action
   */
  enum lb_option_standard_attr_t standard_attr;
  /**
   * Number of days remaining until the option expires, `0` on the expiry
   * day and negative once expired
   */
  int32_t days_to_expiry;
} lb_option_chain_contract_t;

/**
 * Issuer info
 */
typedef struct lb_issuer_info_t {
  /**
   * Issuer ID
   */
  int32_t issuer_id;
  /**
   * Issuer name (zh-CN)
   */
  const char *name_cn;
  /**
   * Issuer name (en)
   */
  const char *name_en;
  /**
   * Issuer name (zh-HK)
   */
  const char *name_hk;
} lb_issuer_info_t;

/**
 * The information of trading session
 */
typedef struct lb_trading_session_info_t {
  /**
   * Being trading time
   */
  struct lb_time_t begin_time;
  /**
   * End trading time
   */
  struct lb_time_t end_time;
  /**
   * Trading session
   */
  enum lb_trade_session_t trade_session;
} lb_trading_session_info_t;

/**
 * Market trading session
 */
typedef struct lb_market_trading_session_t {
  /**
   * Market
   */
  enum lb_market_t market;
  /**
   * Trading sessions
   */
  const struct lb_trading_session_info_t *trade_sessions;
  /**
   * Number trading sessions
   */
  uintptr_t num_trade_sessions;
} lb_market_trading_session_t;

/**
 * Market trading days
 */
typedef struct lb_market_trading_days_t {
  /**
   * Trading days
   */
  const struct lb_date_t *trading_days;
  /**
   * Number of trading days
   */
  uintptr_t num_trading_days;
  /**
   * Half trading days
   */
  const struct lb_date_t *half_trading_days;
  /**
   * Number of half trading days
   */
  uintptr_t num_half_trading_days;
} lb_market_trading_days_t;

/**
 * Capital flow line data point
 */
typedef struct lb_capital_flow_line_t {
  /**
   * Inflow capital data
   */
  const struct lb_decimal_t *inflow;
  /**
   * Time
   */
  int64_t timestamp;
} lb_capital_flow_line_t;

/**
 * Capital distribution
 */
typedef struct lb_capital_distribution_t {
  /**
   * Large order
   */
  const struct lb_decimal_t *large;
  /**
   * Medium order
   */
  const struct lb_decimal_t *medium;
  /**
   * Small order
   */
  const struct lb_decimal_t *small;
} lb_capital_distribution_t;

/**
 * Capital distribution response
 */
typedef struct lb_capital_distribution_response_t {
  /**
   * Time
   */
  int64_t timestamp;
  /**
   * Inflow capital data
   */
  struct lb_capital_distribution_t capital_in;
  /**
   * Outflow capital data
   */
  struct lb_capital_distribution_t capital_out;
} lb_capital_distribution_response_t;

/**
 * Real-time quote
 */
typedef struct lb_realtime_quote_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Latest price
   */
  const struct lb_decimal_t *last_done;
  /**
   * Open
   */
  const struct lb_decimal_t *open;
  /**
   * High
   */
  const struct lb_decimal_t *high;
  /**
   * Low
   */
  const struct lb_decimal_t *low;
  /**
   * Time of latest price
   */
  int64_t timestamp;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Turnover
   */
  const struct lb_decimal_t *turnover;
  /**
   * Security trading status
   */
  enum lb_trade_status_t trade_status;
} lb_realtime_quote_t;

/**
 * Execution
 */
typedef struct lb_execution_t {
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * Execution ID
   */
  const char *trade_id;
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Trade done time
   */
  int64_t trade_done_at;
  /**
   * Executed quantity
   */
  const struct lb_decimal_t *quantity;
  /**
   * Executed price
   */
  const struct lb_decimal_t *price;
  /**
   * Order side. `Unknown` when the response omits it (Longbridge US
   * `/v1/trade/execution/history`)
   */
  enum lb_order_side_t side;
} lb_execution_t;

/**
 * All executions response
 */
typedef struct lb_all_executions_response_t {
  /**
   * Has more records
   */
  bool has_more;
  /**
   * Executions
   */
  const struct lb_execution_t *trades;
  /**
   * Number of executions
   */
  uintptr_t num_trades;
} lb_all_executions_response_t;

/**
 * Attached order detail
 */
typedef struct CAttachedOrderDetail {
  /**
   * Attached order ID
   */
  const char *order_id;
  /**
   * Attached order type
   */
  enum CAttachedOrderType attached_type_display;
  /**
   * Trigger price (maybe null)
   */
  const struct lb_decimal_t *trigger_price;
  /**
   * Quantity
   */
  const struct lb_decimal_t *quantity;
  /**
   * Executed quantity
   */
  const struct lb_decimal_t *executed_qty;
  /**
   * Order status
   */
  enum lb_order_status_t status;
  /**
   * Last updated time (unix timestamp)
   */
  int64_t updated_at;
  /**
   * Whether withdrawn
   */
  bool withdrawn;
  /**
   * GTD date (maybe null)
   */
  const struct lb_date_t *gtd;
  /**
   * Time in force type
   */
  enum lb_time_in_force_type_t time_in_force;
  /**
   * Counter order ID
   */
  const char *counter_id;
  /**
   * Trigger status (maybe null)
   */
  const enum lb_trigger_status_t *trigger_status;
  /**
   * Executed amount
   */
  const struct lb_decimal_t *executed_amount;
  /**
   * Tag
   */
  enum lb_order_tag_t tag;
  /**
   * Submitted time (unix timestamp)
   */
  int64_t submitted_at;
  /**
   * Executed price
   */
  const struct lb_decimal_t *executed_price;
  /**
   * Force RTH only (maybe null)
   */
  const enum lb_outside_rth_t *force_only_rth;
  /**
   * Whether reviewed
   */
  bool reviewed;
  /**
   * Order type to submit after trigger
   */
  enum lb_order_type_t activate_order_type;
  /**
   * RTH setting for activated order (maybe null)
   */
  const enum lb_outside_rth_t *activate_rth;
  /**
   * Submit price (maybe null)
   */
  const struct lb_decimal_t *submit_price;
  /**
   * Bid/ask depth level of the limit order submitted price (maybe null)
   */
  const int32_t *limit_depth_level;
} CAttachedOrderDetail;

/**
 * Order
 */
typedef struct lb_order_t {
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * Order status
   */
  enum lb_order_status_t status;
  /**
   * Stock name
   */
  const char *stock_name;
  /**
   * Submitted quantity
   */
  const struct lb_decimal_t *quantity;
  /**
   * Executed quantity
   */
  const struct lb_decimal_t *executed_quantity;
  /**
   * Submitted price (maybe null)
   */
  const struct lb_decimal_t *price;
  /**
   * Executed price (maybe null)
   */
  const struct lb_decimal_t *executed_price;
  /**
   * Submitted time
   */
  int64_t submitted_at;
  /**
   * Order side
   */
  enum lb_order_side_t side;
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Order type
   */
  enum lb_order_type_t order_type;
  /**
   * Last done (maybe null)
   */
  const struct lb_decimal_t *last_done;
  /**
   * `LIT` / `MIT` Order Trigger Price (maybe null)
   */
  const struct lb_decimal_t *trigger_price;
  /**
   * Rejected Message or remark
   */
  const char *msg;
  /**
   * Order tag
   */
  enum lb_order_tag_t tag;
  /**
   * Time in force type
   */
  enum lb_time_in_force_type_t time_in_force;
  /**
   * Long term order expire date (maybe null)
   */
  const struct lb_date_t *expire_date;
  /**
   * Last updated time (maybe null)
   */
  const int64_t *updated_at;
  /**
   * Conditional order trigger time (maybe null)
   */
  const int64_t *trigger_at;
  /**
   * `TSMAMT` / `TSLPAMT` order trailing amount (maybe null)
   */
  const struct lb_decimal_t *trailing_amount;
  /**
   * `TSMPCT` / `TSLPPCT` order trailing percent (maybe null)
   */
  const struct lb_decimal_t *trailing_percent;
  /**
   * `TSLPAMT` / `TSLPPCT` order limit offset amount (maybe null)
   */
  const struct lb_decimal_t *limit_offset;
  /**
   * Conditional order trigger status (maybe null)
   */
  const enum lb_trigger_status_t *trigger_status;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Enable or disable outside regular trading hours (maybe null)
   */
  const enum lb_outside_rth_t *outside_rth;
  /**
   * Limit depth level (maybe null)
   */
  const int32_t *limit_depth_level;
  /**
   * Trigger count (maybe null)
   */
  const int32_t *trigger_count;
  /**
   * Monitor price (maybe null)
   */
  const struct lb_decimal_t *monitor_price;
  /**
   * Remark
   */
  const char *remark;
  /**
   * Attached orders
   */
  const struct CAttachedOrderDetail *attached_orders;
  /**
   * Number of attached orders
   */
  uintptr_t num_attached_orders;
  /**
   * Whether multi_leg is valid (true only for multi-leg option combination
   * orders)
   */
  bool has_multi_leg;
  /**
   * Multi-leg strategy information (only valid when has_multi_leg is true)
   */
  struct CMultiLegInfo multi_leg;
  /**
   * Time-condition submit time (maybe null)
   */
  const int64_t *delayed_until;
} lb_order_t;

/**
 * Frozen transaction fee entry for a given currency
 */
typedef struct lb_frozen_transaction_fee_t {
  /**
   * Currency of the frozen fee
   */
  const char *currency;
  /**
   * Amount of transaction fee frozen for pending orders
   */
  const struct lb_decimal_t *frozen_transaction_fee;
} lb_frozen_transaction_fee_t;

/**
 * Account balance
 */
typedef struct lb_cash_info_t {
  /**
   * Withdraw cash
   */
  const struct lb_decimal_t *withdraw_cash;
  /**
   * Available cash
   */
  const struct lb_decimal_t *available_cash;
  /**
   * Frozen cash
   */
  const struct lb_decimal_t *frozen_cash;
  /**
   * Cash to be settled
   */
  const struct lb_decimal_t *settling_cash;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Redeemable cash
   */
  const struct lb_decimal_t *redemption_cash;
} lb_cash_info_t;

/**
 * Account balance
 */
typedef struct lb_account_balance_t {
  /**
   * Total cash
   */
  const struct lb_decimal_t *total_cash;
  /**
   * Maximum financing amount
   */
  const struct lb_decimal_t *max_finance_amount;
  /**
   * Remaining financing amount
   */
  const struct lb_decimal_t *remaining_finance_amount;
  /**
   * Risk control level
   */
  int32_t risk_level;
  /**
   * Margin call
   */
  const struct lb_decimal_t *margin_call;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Cash details
   */
  const struct lb_cash_info_t *cash_infos;
  /**
   * Number of cash details
   */
  uintptr_t num_cash_infos;
  /**
   * Net assets
   */
  const struct lb_decimal_t *net_assets;
  /**
   * Initial margin
   */
  const struct lb_decimal_t *init_margin;
  /**
   * Maintenance margin
   */
  const struct lb_decimal_t *maintenance_margin;
  /**
   * Buy power
   */
  const struct lb_decimal_t *buy_power;
  /**
   * Frozen transaction fees
   */
  const struct lb_frozen_transaction_fee_t *frozen_transaction_fees;
  /**
   * Number of frozen transaction fees
   */
  uintptr_t num_frozen_transaction_fees;
} lb_account_balance_t;

/**
 * Cash flow
 */
typedef struct lb_cash_flow_t {
  /**
   * Cash flow name
   */
  const char *transaction_flow_name;
  /**
   * Outflow direction
   */
  enum lb_cash_flow_direction_t direction;
  /**
   * Balance type
   */
  enum lb_balance_type_t business_type;
  /**
   * Cash amount
   */
  const struct lb_decimal_t *balance;
  /**
   * Cash currency
   */
  const char *currency;
  /**
   * Business time
   */
  int64_t business_time;
  /**
   * Associated Stock code information (maybe null)
   */
  const char *symbol;
  /**
   * Cash flow description
   */
  const char *description;
} lb_cash_flow_t;

/**
 * Fund position
 */
typedef struct lb_fund_position_t {
  /**
   * Fund counter id (the ISIN is the last `/`-separated segment)
   */
  const char *counter_id;
  /**
   * Current equity
   */
  const struct lb_decimal_t *current_net_asset_value;
  /**
   * Current equity time
   */
  int64_t net_asset_value_day;
  /**
   * Fund name
   */
  const char *symbol_name;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Net cost
   */
  const struct lb_decimal_t *cost_net_asset_value;
  /**
   * Holding units
   */
  const struct lb_decimal_t *holding_units;
} lb_fund_position_t;

/**
 * Fund position channel
 */
typedef struct lb_fund_position_channel_t {
  /**
   * Account type
   */
  const char *account_channel;
  /**
   * Fund positions
   */
  const struct lb_fund_position_t *positions;
  /**
   * Number of fund positions
   */
  uintptr_t num_positions;
} lb_fund_position_channel_t;

/**
 * Fund positions response
 */
typedef struct lb_fund_position_response_t {
  /**
   * Channels
   */
  const struct lb_fund_position_channel_t *channels;
  /**
   * Number of channels
   */
  uintptr_t num_channels;
} lb_fund_position_response_t;

/**
 * Stock position
 */
typedef struct lb_stock_position_t {
  /**
   * Stock code
   */
  const char *symbol;
  /**
   * Stock name
   */
  const char *symbol_name;
  /**
   * The number of holdings
   */
  const struct lb_decimal_t *quantity;
  /**
   * Available quantity
   */
  const struct lb_decimal_t *available_quantity;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Cost Price(According to the client's choice of average purchase or
   * diluted cost)
   */
  const struct lb_decimal_t *cost_price;
  /**
   * Market
   */
  enum lb_market_t market;
  /**
   * Initial position before market opening
   */
  const struct lb_decimal_t *init_quantity;
} lb_stock_position_t;

/**
 * Stock position channel
 */
typedef struct lb_stock_position_channel_t {
  /**
   * Account type
   */
  const char *account_channel;
  /**
   * Stock positions
   */
  const struct lb_stock_position_t *positions;
  /**
   * Number of stock positions
   */
  uintptr_t num_positions;
} lb_stock_position_channel_t;

/**
 * Stock positions response
 */
typedef struct lb_stock_position_response_t {
  /**
   * Channels
   */
  const struct lb_stock_position_channel_t *channels;
  /**
   * Number of channels
   */
  uintptr_t num_channels;
} lb_stock_position_response_t;

/**
 * Response for submit order request
 */
typedef struct lb_submit_order_response_t {
  /**
   * Order id
   */
  const char *order_id;
} lb_submit_order_response_t;

/**
 * Watchlist security
 */
typedef struct lb_watchlist_security_t {
  /**
   * Security symbol
   */
  const char *symbol;
  /**
   * Market
   */
  enum lb_market_t market;
  /**
   * Security name
   */
  const char *name;
  /**
   * Watched price (maybe null)
   */
  const struct lb_decimal_t *watched_price;
  /**
   * Watched time
   */
  int64_t watched_at;
} lb_watchlist_security_t;

/**
 * Watchlist group
 */
typedef struct lb_watchlist_group_t {
  /**
   * Group id
   */
  int64_t id;
  /**
   * Group name
   */
  const char *name;
  /**
   * Securities
   */
  const struct lb_watchlist_security_t *securities;
  /**
   * Number of securities
   */
  uintptr_t num_securities;
} lb_watchlist_group_t;

/**
 * Margin ratio
 */
typedef struct lb_margin_ratio_t {
  /**
   * Initial margin ratio
   */
  const struct lb_decimal_t *im_factor;
  /**
   * Maintain the initial margin ratio
   */
  const struct lb_decimal_t *mm_factor;
  /**
   * Forced close-out margin ratio
   */
  const struct lb_decimal_t *fm_factor;
} lb_margin_ratio_t;

/**
 * One `approvals` entry of [`CRiskAssessment`]
 */
typedef struct lb_risk_assessment_approval_t {
  /**
   * Approval item (e.g. `car`, `cka`, `risk_audit`)
   */
  const char *key;
  /**
   * Approval state (e.g. `pass`). A string, not a boolean:
   * `is_corporate_client` arrives as `"true"` / `"false"`.
   */
  const char *value;
} lb_risk_assessment_approval_t;

/**
 * One `deadlines` entry of [`CRiskAssessment`]
 */
typedef struct lb_risk_assessment_deadline_t {
  /**
   * Deadline item
   */
  const char *key;
  /**
   * Deadline value, as returned by the server. The unit (seconds or
   * milliseconds) is not documented, so the SDK does not interpret it.
   */
  int64_t value;
} lb_risk_assessment_deadline_t;

/**
 * Risk assessment (suitability questionnaire) result of the current member
 */
typedef struct lb_risk_assessment_t {
  /**
   * Risk level of the latest questionnaire (e.g. `A5`). The server does not
   * document the scale, so do not infer an ordering between levels.
   */
  const char *risk;
  /**
   * Professional investor (PI) status code. The server does not document
   * the code values; treat it as opaque.
   */
  int32_t pi;
  /**
   * Approval states, sorted by key
   */
  const struct lb_risk_assessment_approval_t *approvals;
  /**
   * Number of approval entries
   */
  uintptr_t num_approvals;
  /**
   * Re-authentication flag, as returned by the server (empty when not set)
   */
  const char *re_authentication;
  /**
   * Professional investor status end time, as returned by the server (`0`
   * when not set). The unit (seconds or milliseconds) is not documented, so
   * the SDK does not interpret it.
   */
  int64_t pi_end_at;
  /**
   * Deadlines, sorted by key. Raw integers with the same undocumented unit
   * as `pi_end_at`.
   */
  const struct lb_risk_assessment_deadline_t *deadlines;
  /**
   * Number of deadline entries
   */
  uintptr_t num_deadlines;
  /**
   * Date of the latest risk assessment, as returned by the server (e.g.
   * `2026-10-14`). Kept as the server's string: the `yyyy-mm-dd` form is not
   * documented to be guaranteed. May be empty; a JSON null or an absent
   * value also decodes to an empty string, so emptiness does not by itself
   * mean "never assessed".
   */
  const char *risk_assessment_at;
  /**
   * Questionnaire score
   */
  int32_t score;
  /**
   * Strategy risk levels of the member. The server does not document what
   * these levels permit, so do not read them as a trading entitlement.
   */
  const char *const *strategy_risk_levels;
  /**
   * Number of strategy risk levels
   */
  uintptr_t num_strategy_risk_levels;
} lb_risk_assessment_t;

/**
 * Historical status record for a single order transition
 */
typedef struct lb_order_history_detail_t {
  /**
   * Order price at the time of this status transition
   */
  const struct lb_decimal_t *price;
  /**
   * Order quantity at the time of this status transition
   */
  const struct lb_decimal_t *quantity;
  /**
   * Order status for this history entry
   */
  enum lb_order_status_t status;
  /**
   * Rejection or remark message associated with this transition
   */
  const char *msg;
  /**
   * Unix timestamp of this status transition
   */
  int64_t time;
} lb_order_history_detail_t;

/**
 * Order charge fee
 */
typedef struct lb_order_charge_fee_t {
  /**
   * Charge code
   */
  const char *code;
  /**
   * Charge name
   */
  const char *name;
  /**
   * Charge amount
   */
  const struct lb_decimal_t *amount;
  /**
   * Charge currency
   */
  const char *currency;
} lb_order_charge_fee_t;

/**
 * Order charge item
 */
typedef struct lb_order_charge_item_t {
  /**
   * Charge category code
   */
  enum lb_charge_category_code_t code;
  /**
   * Charge category name
   */
  const char *name;
  /**
   * Charge details
   */
  const struct lb_order_charge_fee_t *fees;
  /**
   * Number of charge details
   */
  uintptr_t num_fees;
} lb_order_charge_item_t;

/**
 * Order charge detail
 */
typedef struct lb_order_charge_detail_t {
  /**
   * Total charges amount
   */
  const struct lb_decimal_t *total_amount;
  /**
   * Settlement currency
   */
  const char *currency;
  /**
   * Order charge items
   */
  const struct lb_order_charge_item_t *items;
  /**
   * Number of items
   */
  uintptr_t num_items;
} lb_order_charge_detail_t;

/**
 * Order detail
 */
typedef struct lb_order_detail_t {
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * Order status
   */
  enum lb_order_status_t status;
  /**
   * Stock name
   */
  const char *stock_name;
  /**
   * Submitted quantity
   */
  const struct lb_decimal_t *quantity;
  /**
   * Executed quantity
   */
  const struct lb_decimal_t *executed_quantity;
  /**
   * Submitted price (maybe null)
   */
  const struct lb_decimal_t *price;
  /**
   * Executed price (maybe null)
   */
  const struct lb_decimal_t *executed_price;
  /**
   * Submitted time
   */
  int64_t submitted_at;
  /**
   * Order side
   */
  enum lb_order_side_t side;
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Order type
   */
  enum lb_order_type_t order_type;
  /**
   * Last done (maybe null)
   */
  const struct lb_decimal_t *last_done;
  /**
   * `LIT` / `MIT` Order Trigger Price (maybe null)
   */
  const struct lb_decimal_t *trigger_price;
  /**
   * Rejected Message or remark
   */
  const char *msg;
  /**
   * Order tag
   */
  enum lb_order_tag_t tag;
  /**
   * Time in force type
   */
  enum lb_time_in_force_type_t time_in_force;
  /**
   * Long term order expire date (maybe null)
   */
  const struct lb_date_t *expire_date;
  /**
   * Last updated time (maybe null)
   */
  const int64_t *updated_at;
  /**
   * Conditional order trigger time (maybe null)
   */
  const int64_t *trigger_at;
  /**
   * `TSMAMT` / `TSLPAMT` order trailing amount (maybe null)
   */
  const struct lb_decimal_t *trailing_amount;
  /**
   * `TSMPCT` / `TSLPPCT` order trailing percent (maybe null)
   */
  const struct lb_decimal_t *trailing_percent;
  /**
   * `TSLPAMT` / `TSLPPCT` order limit offset amount (maybe null)
   */
  const struct lb_decimal_t *limit_offset;
  /**
   * Conditional order trigger status (maybe null)
   */
  const enum lb_trigger_status_t *trigger_status;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Enable or disable outside regular trading hours (maybe null)
   */
  const enum lb_outside_rth_t *outside_rth;
  /**
   * Limit depth level (maybe null)
   */
  const int32_t *limit_depth_level;
  /**
   * Trigger count (maybe null)
   */
  const int32_t *trigger_count;
  /**
   * Monitor price (maybe null)
   */
  const struct lb_decimal_t *monitor_price;
  /**
   * Remark
   */
  const char *remark;
  /**
   * Commission-free Status
   */
  enum lb_commission_free_status_t free_status;
  /**
   * Commission-free amount
   */
  const struct lb_decimal_t *free_amount;
  /**
   * Commission-free currency
   */
  const char *free_currency;
  /**
   * Deduction status
   */
  enum lb_deduction_status_t deductions_status;
  /**
   * Deduction amount
   */
  const struct lb_decimal_t *deductions_amount;
  /**
   * Deduction currency
   */
  const char *deductions_currency;
  /**
   * Platform fee deduction status
   */
  enum lb_deduction_status_t platform_deducted_status;
  /**
   * Platform deduction amount
   */
  const struct lb_decimal_t *platform_deducted_amount;
  /**
   * Platform deduction currency
   */
  const char *platform_deducted_currency;
  /**
   * Order history details
   */
  const struct lb_order_history_detail_t *history;
  /**
   * Number of history
   */
  uintptr_t num_history;
  /**
   * Whether charge_detail is valid (false when the order has no charge info)
   */
  bool has_charge_detail;
  /**
   * Order charges (only valid when has_charge_detail is true)
   */
  struct lb_order_charge_detail_t charge_detail;
  /**
   * Attached orders
   */
  const struct CAttachedOrderDetail *attached_orders;
  /**
   * Number of attached orders
   */
  uintptr_t num_attached_orders;
  /**
   * Whether multi_leg is valid (true only for multi-leg option combination
   * orders)
   */
  bool has_multi_leg;
  /**
   * Multi-leg strategy information (only valid when has_multi_leg is true)
   */
  struct CMultiLegInfo multi_leg;
  /**
   * Time-condition submit time (maybe null)
   */
  const int64_t *delayed_until;
} lb_order_detail_t;

/**
 * Statement item
 */
typedef struct lb_statement_item_t {
  /**
   * Statement date (integer, e.g. 20250301)
   */
  int32_t dt;
  /**
   * File key
   */
  const char *file_key;
} lb_statement_item_t;

/**
 * An authorization attached to a bank card (eDDA, bank securities account,
 * FPS, ...)
 */
typedef struct lb_bank_card_authorization_t {
  /**
   * Authorization flow: `hk_edda` / `hk_sdda` (eDDA), `hk_bank_sec`,
   * `hk_fps`, ...
   */
  const char *flow_id;
  /**
   * Display name of the authorization
   */
  const char *name;
  /**
   * Authorized currency
   */
  const char *currency;
  /**
   * Authorization status
   */
  enum lb_authorization_status_t status;
  /**
   * The server's numeric code of `status`, also when it is a code
   * this SDK does not know (`status` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *status_raw;
  /**
   * Failure reason (empty unless the authorization failed)
   */
  const char *message;
  /**
   * Whether this authorization is supported for the card
   */
  bool is_support;
  /**
   * Maximum amount per debit (null when not set)
   */
  const struct lb_decimal_t *max_amount;
  /**
   * Whether the per-debit amount is unlimited
   */
  bool max_amount_unlimited;
  /**
   * Maximum number of debits per day (null when not set)
   */
  const int64_t *daily_max_count;
  /**
   * Whether the daily debit count is unlimited
   */
  bool daily_max_count_unlimited;
  /**
   * Expiry date of the authorization as a unix timestamp (null when not set
   * and for a long-term authorization: the server's 9999-12-31 "never
   * expires" sentinel is null; see `long_term_valid`)
   */
  const int64_t *expiry_date;
  /**
   * Whether the authorization never expires
   */
  bool long_term_valid;
  /**
   * Whether submitted documents are under review
   */
  bool doc_reviewing;
  /**
   * Whether the "no prior deposit" check is under review
   */
  bool no_prior_deposit_reviewing;
} lb_bank_card_authorization_t;

/**
 * A linked bank card (holder name, address and ID documents are not modelled)
 */
typedef struct lb_bank_card_t {
  /**
   * Bank card ID (pass to edda_applications)
   */
  const char *id;
  /**
   * Bank ID
   */
  const char *bank_id;
  /**
   * Bank name
   */
  const char *bank;
  /**
   * Bank name in English
   */
  const char *bank_en;
  /**
   * Bank code
   */
  const char *bank_code;
  /**
   * Bank account number, as returned by the server (not masked)
   */
  const char *account;
  /**
   * Account type
   */
  const char *account_type;
  /**
   * Country or region of the bank (e.g. `Hong Kong`; not a currency)
   */
  const char *country;
  /**
   * Country or region as displayed in the app, as returned by the server
   */
  const char *country_display;
  /**
   * Region code
   */
  const char *region;
  /**
   * Region name
   */
  const char *region_name;
  /**
   * SWIFT code
   */
  const char *swift_code;
  /**
   * Remark
   */
  const char *remark;
  /**
   * Verification status
   */
  enum lb_bank_card_status_t status;
  /**
   * The server's numeric code of `status`, also when it is a code
   * this SDK does not know (`status` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *status_raw;
  /**
   * Witness state
   */
  enum lb_bank_card_witness_state_t witness_state;
  /**
   * The server's numeric code of `witness_state`, also when it is a code
   * this SDK does not know (`witness_state` is then `Unknown`); null when
   * the value is missing or is not a code
   */
  const int32_t *witness_state_raw;
  /**
   * Whether the card supports witnessing
   */
  bool support_witness;
  /**
   * Binding state
   */
  enum lb_bank_card_bind_state_t bind_state;
  /**
   * The server's numeric code of `bind_state`, also when it is a code
   * this SDK does not know (`bind_state` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *bind_state_raw;
  /**
   * Binding hint text
   */
  const char *bind_tip;
  /**
   * Withdrawal fee text, as returned by the server
   */
  const char *withdraw_fee;
  /**
   * Time the card was added as a unix timestamp (null when not set)
   */
  const int64_t *created_at;
  /**
   * Authorizations attached to the card
   */
  const struct lb_bank_card_authorization_t *auth_list;
  /**
   * Number of `auth_list`
   */
  uintptr_t num_auth_list;
  /**
   * Why binding the card failed (empty unless binding failed)
   */
  const char *bind_fail_reason;
} lb_bank_card_t;

/**
 * An eDDA authorization application of a bank card
 */
typedef struct lb_edda_application_t {
  /**
   * Application ID
   */
  const char *id;
  /**
   * Authorization flow: `hk_edda` (authorized at the bank) or `hk_sdda`
   * (authorized in the app)
   */
  const char *flow_id;
  /**
   * Display name of the authorization
   */
  const char *name;
  /**
   * Authorized currency
   */
  const char *currency;
  /**
   * Application status
   */
  enum lb_authorization_status_t status;
  /**
   * The server's numeric code of `status`, also when it is a code
   * this SDK does not know (`status` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *status_raw;
  /**
   * Failure reason (empty unless the application failed)
   */
  const char *message;
  /**
   * Time the application was filed as a unix timestamp (null when not
   * set)
   */
  const int64_t *created_at;
  /**
   * Time the application was last updated as a unix timestamp (null when
   * not set)
   */
  const int64_t *updated_at;
} lb_edda_application_t;

/**
 * One stock in a stock transfer application
 */
typedef struct lb_transfer_stock_t {
  /**
   * Stock code
   */
  const char *code;
  /**
   * Stock name
   */
  const char *name;
  /**
   * Stock name in English
   */
  const char *name_en;
  /**
   * Market
   */
  const char *market;
  /**
   * Counter ID
   */
  const char *counter_id;
  /**
   * Quantity (null when not set)
   */
  const struct lb_decimal_t *amount;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Cost price (null when not set)
   */
  const struct lb_decimal_t *cost;
  /**
   * State code of this stock in the transfer
   */
  enum lb_transfer_stock_state_t state_code;
  /**
   * The server's numeric code of `state_code`, also when it is a code
   * this SDK does not know (`state_code` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *state_code_raw;
  /**
   * Quantity held in street name, as returned by the server (null when
   * not set)
   */
  const struct lb_decimal_t *street_amount;
  /**
   * Quantity held by a nominee, as returned by the server (null when not
   * set)
   */
  const struct lb_decimal_t *nominee_amount;
  /**
   * Quantity held in the holder's own name, as returned by the server
   * (null when not set)
   */
  const struct lb_decimal_t *own_amount;
  /**
   * Number of share certificates, as returned by the server
   */
  int64_t certificate_count;
  /**
   * Position side
   */
  const char *position_side;
} lb_transfer_stock_t;

/**
 * A stock transfer-in application (another broker -> this account)
 */
typedef struct lb_stock_transfer_in_t {
  /**
   * Record ID
   */
  const char *id;
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * Market
   */
  const char *market;
  /**
   * Name of the other broker
   */
  const char *broker;
  /**
   * ID of the other broker
   */
  const char *broker_id;
  /**
   * English name of the other broker
   */
  const char *broker_en;
  /**
   * Broker code of the other broker
   */
  const char *broker_code;
  /**
   * Account number at the other broker, as returned by the server (not
   * masked)
   */
  const char *account;
  /**
   * State text, as returned by the server
   */
  const char *state;
  /**
   * State code
   */
  enum lb_stock_transfer_in_state_t state_code;
  /**
   * The server's numeric code of `state_code`, also when it is a code
   * this SDK does not know (`state_code` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *state_code_raw;
  /**
   * App-side state: `noticed` means the user tapped "I have notified the
   * broker" in the app; `default` otherwise
   */
  const char *app_state;
  /**
   * Whether the application can still be cancelled or changed
   */
  bool can_modify;
  /**
   * Created time as a unix timestamp (null when not set)
   */
  const int64_t *created_at;
  /**
   * Updated time as a unix timestamp (null when not set)
   */
  const int64_t *updated_at;
  /**
   * Processing start time as a unix timestamp (null when not set)
   */
  const int64_t *process_at;
  /**
   * Execution time as a unix timestamp (null when not executed)
   */
  const int64_t *exec_at;
  /**
   * Remark
   */
  const char *remark;
  /**
   * Reason (e.g. for a failure)
   */
  const char *reason;
  /**
   * Stocks in the application
   */
  const struct lb_transfer_stock_t *stocks;
  /**
   * Number of `stocks`
   */
  uintptr_t num_stocks;
  /**
   * Time the other broker agreed as a unix timestamp (null when not set)
   */
  const int64_t *agree_at;
  /**
   * Time the application was refused as a unix timestamp (null when not
   * set)
   */
  const int64_t *refuse_at;
  /**
   * Time the application was cancelled as a unix timestamp (null when not
   * set)
   */
  const int64_t *cancel_at;
} lb_stock_transfer_in_t;

/**
 * Response for the stock transfer-in list
 */
typedef struct lb_stock_transfer_in_response_t {
  /**
   * Records
   */
  const struct lb_stock_transfer_in_t *records;
  /**
   * Number of `records`
   */
  uintptr_t num_records;
  /**
   * Total number of records
   */
  int64_t total;
} lb_stock_transfer_in_response_t;

/**
 * A stock transfer-out application (this account -> another broker)
 */
typedef struct lb_stock_transfer_out_t {
  /**
   * Record ID
   */
  const char *id;
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * Market
   */
  const char *market;
  /**
   * Name of the other broker
   */
  const char *broker;
  /**
   * ID of the other broker
   */
  const char *broker_id;
  /**
   * English name of the other broker
   */
  const char *broker_en;
  /**
   * Broker code of the other broker
   */
  const char *broker_code;
  /**
   * Account number at the other broker, as returned by the server (not
   * masked)
   */
  const char *account;
  /**
   * State text, as returned by the server
   */
  const char *state;
  /**
   * State code (only `Submitted` applications can be cancelled)
   */
  enum lb_stock_transfer_out_state_t state_code;
  /**
   * The server's numeric code of `state_code`, also when it is a code
   * this SDK does not know (`state_code` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *state_code_raw;
  /**
   * App-side state: `noticed` means the user tapped "I have notified the
   * broker" in the app (the user's own confirmation, not a Longbridge
   * action); `default` otherwise
   */
  const char *app_state;
  /**
   * Created time as a unix timestamp (null when not set)
   */
  const int64_t *created_at;
  /**
   * Updated time as a unix timestamp (null when not set)
   */
  const int64_t *updated_at;
  /**
   * Processing start time as a unix timestamp (null when not set)
   */
  const int64_t *process_at;
  /**
   * Execution time as a unix timestamp (null when not executed)
   */
  const int64_t *exec_at;
  /**
   * Time the other broker agreed as a unix timestamp (null when not set)
   */
  const int64_t *agree_at;
  /**
   * Time the application was refused as a unix timestamp (null when not set)
   */
  const int64_t *refuse_at;
  /**
   * Time the application was cancelled as a unix timestamp (null when not
   * set)
   */
  const int64_t *cancel_at;
  /**
   * Remark
   */
  const char *remark;
  /**
   * Reason (e.g. for a rejection)
   */
  const char *reason;
  /**
   * Stocks in the application
   */
  const struct lb_transfer_stock_t *stocks;
  /**
   * Number of `stocks`
   */
  uintptr_t num_stocks;
} lb_stock_transfer_out_t;

/**
 * A reward record from the reward center (prize redemption secrets
 * `coupon_secret`, cash card codes `cash_card_code` and shipping contacts are
 * not modelled)
 */
typedef struct lb_reward_record_t {
  /**
   * Reward type: named after the first detail object the server sent
   * (`cash`, `card`, `prize`, in that order), else the server's
   * `reward_type` code
   */
  enum lb_reward_type_t reward_type;
  /**
   * The server's numeric code of `reward_type`, also when it is a code
   * this SDK does not know (`reward_type` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *reward_type_raw;
  /**
   * The detail object the fields below came from
   */
  enum lb_reward_detail_kind_t detail_kind;
  /**
   * Record ID
   */
  const char *record_id;
  /**
   * Title of the activity that granted the reward
   */
  const char *activity_title;
  /**
   * Reward title
   */
  const char *title;
  /**
   * Reward description
   */
  const char *description;
  /**
   * Coupon type (coupon rewards), e.g. `commission`
   */
  const char *card_type;
  /**
   * Coupon status code (coupon rewards), as returned by the server
   */
  enum lb_coupon_status_t card_status;
  /**
   * The server's numeric code of `card_status`, also when it is a code
   * this SDK does not know (`card_status` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *card_status_raw;
  /**
   * Prize type code (gift rewards; `0` = physical goods), null when not set
   */
  const int32_t *prize_type;
  /**
   * Amount (null when not set)
   */
  const struct lb_decimal_t *amount;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Reward status
   */
  enum lb_reward_status_t status;
  /**
   * The server's numeric code of `status`, also when it is a code
   * this SDK does not know (`status` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *status_raw;
  /**
   * Delivery status (issued gift rewards only)
   */
  enum lb_reward_deliver_status_t deliver_status;
  /**
   * The server's numeric code of `deliver_status` (e.g. 11 where
   * `deliver_status` reads `AddressFilled`), also when it is a code this SDK
   * does not know (`deliver_status` is then `Unknown`); null when the value
   * is missing or is not a code
   */
  const int32_t *deliver_status_raw;
  /**
   * Exit status code, as returned by the server
   */
  int32_t exit_status;
  /**
   * Time the reward was sent as a unix timestamp (null when not set)
   */
  const int64_t *send_time;
  /**
   * Start time as a unix timestamp (null when not set)
   */
  const int64_t *start_time;
  /**
   * End time as a unix timestamp (null when not set)
   */
  const int64_t *end_time;
  /**
   * Effective time as a unix timestamp (null when not set)
   */
  const int64_t *effective_time;
  /**
   * Deadline to claim the reward as a unix timestamp (null when not set)
   */
  const int64_t *receive_deadline;
} lb_reward_record_t;

/**
 * Response for the reward record list
 */
typedef struct lb_reward_records_response_t {
  /**
   * Reward records
   */
  const struct lb_reward_record_t *list;
  /**
   * Number of `list`
   */
  uintptr_t num_list;
  /**
   * Total number of records
   */
  int64_t total;
} lb_reward_records_response_t;

/**
 * Commission terms of a commission coupon (`commission`)
 */
typedef struct lb_coupon_commission_t {
  /**
   * Markets the coupon applies to
   */
  const char *const *markets;
  /**
   * Number of `markets`
   */
  uintptr_t num_markets;
  /**
   * Rebate rate, as returned by the server
   */
  const char *rebate_rate;
  /**
   * Instrument types the coupon applies to
   */
  const enum lb_coupon_target_type_t *bz_types;
  /**
   * Number of `bz_types` (always equal to `num_bz_types_raw`)
   */
  uintptr_t num_bz_types;
  /**
   * The server's numeric codes of `bz_types`, including codes this
   * SDK does not know (`Unknown` in `bz_types`); always the same
   * length and order as `bz_types`: elements that are neither a code
   * nor a known name are left out of both
   */
  const int32_t *bz_types_raw;
  /**
   * Number of `bz_types_raw` (always equal to `num_bz_types`)
   */
  uintptr_t num_bz_types_raw;
  /**
   * Remaining commission balance (null when not set)
   */
  const struct lb_decimal_t *commission_balance;
  /**
   * Commission duration in seconds (the app reads 200 years or more as
   * lifetime free commission)
   */
  int64_t commission_duration;
  /**
   * Kind of commission coupon (the server's `unlimited` code)
   */
  enum lb_commission_unlimited_type_t unlimited;
  /**
   * The server's numeric code of `unlimited`, also when it is a code
   * this SDK does not know (`unlimited` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *unlimited_raw;
  /**
   * Commission expiry time as a unix timestamp (null when not set)
   */
  const int64_t *commission_expired_time;
  /**
   * Number of times used
   */
  int64_t usage_count;
  /**
   * Number of uses left
   */
  int64_t lave_usage_count;
  /**
   * Settlement model, as returned by the server
   */
  const char *settlement_model;
  /**
   * Amount cap per use of a per-use discount card (`ByRatePer`), as returned
   * by the server
   */
  int64_t amount_limit;
  /**
   * Whether the coupon can be combined with other coupons
   */
  bool superposition;
} lb_coupon_commission_t;

/**
 * Terms of an AI benefit coupon (`ai_benefit`)
 */
typedef struct lb_coupon_ai_benefit_t {
  /**
   * Length of the benefit in days
   */
  int32_t benefit_days;
  /**
   * Start of the benefit as a unix timestamp (null when not set)
   */
  const int64_t *benefit_start;
  /**
   * End of the benefit as a unix timestamp (null when not set)
   */
  const int64_t *benefit_end;
  /**
   * Benefit tag, as returned by the server
   */
  const char *benefit_tag;
} lb_coupon_ai_benefit_t;

/**
 * Terms of a cash coupon (`cash`)
 */
typedef struct lb_coupon_cash_t {
  /**
   * Receive duration, as returned by the server (its unit and meaning are
   * not confirmed)
   */
  int64_t receive_duration;
} lb_coupon_cash_t;

/**
 * A store of a coffee coupon
 */
typedef struct lb_coupon_coffee_store_t {
  /**
   * Store ID
   */
  int64_t store_id;
  /**
   * Store name
   */
  const char *store_name;
} lb_coupon_coffee_store_t;

/**
 * Terms of a coffee coupon (`coffee_coupon`)
 */
typedef struct lb_coupon_coffee_t {
  /**
   * Coupon channel, as returned by the server
   */
  const char *coupon_channel;
  /**
   * Coupon ID, as returned by the server
   */
  const char *coupon_id;
  /**
   * Voucher template code, e.g. `coffee-50` (not a personal redemption code)
   */
  const char *coupon_no;
  /**
   * Whether the coupon can be used at every store
   */
  bool is_available_all_store;
  /**
   * Period type (e.g. `day`), as returned by the server
   */
  const char *period_type;
  /**
   * ID of the store the coupon was settled at (`0` when not settled)
   */
  int64_t settled_store_id;
  /**
   * IDs of the stores the coupon can be used at
   */
  const int64_t *store_id_list;
  /**
   * Number of `store_id_list`
   */
  uintptr_t num_store_id_list;
  /**
   * Stores the coupon can be used at
   */
  const struct lb_coupon_coffee_store_t *store_list;
  /**
   * Number of `store_list`
   */
  uintptr_t num_store_list;
  /**
   * Threshold, as returned by the server
   */
  int64_t threshold;
  /**
   * Use limit (`total` or `period`), as returned by the server
   */
  const char *use_limit;
} lb_coupon_coffee_t;

/**
 * A counter (security) of a crypto coupon
 */
typedef struct lb_coupon_crypto_counter_t {
  /**
   * Counter ID
   */
  const char *counter_id;
} lb_coupon_crypto_counter_t;

/**
 * Fallback of a crypto coupon
 */
typedef struct lb_coupon_crypto_fallback_t {
  /**
   * Whether the fallback is enabled
   */
  bool enabled;
  /**
   * Counter ID
   */
  const char *counter_id;
} lb_coupon_crypto_fallback_t;

/**
 * Terms of a crypto coupon (`crypto`)
 */
typedef struct lb_coupon_crypto_t {
  /**
   * Fallback
   */
  struct lb_coupon_crypto_fallback_t fallback;
  /**
   * Optional counters
   */
  const struct lb_coupon_crypto_counter_t *optional_counters;
  /**
   * Number of `optional_counters`
   */
  uintptr_t num_optional_counters;
} lb_coupon_crypto_t;

/**
 * Terms of a finance interest coupon (`finance_interest`). The meaning of
 * these fields is not confirmed; they are returned as the server sends them.
 */
typedef struct lb_coupon_finance_interest_t {
  /**
   * Discount mode, as returned by the server
   */
  int32_t discount_mode;
  /**
   * Discount rate (null when not set)
   */
  const struct lb_decimal_t *discount_rate;
  /**
   * Whether the coupon can be combined with other coupons
   */
  bool superposition;
} lb_coupon_finance_interest_t;

/**
 * Terms of a fund deduction coupon (`fund_deduct`)
 */
typedef struct lb_coupon_fund_deduct_t {
  /**
   * Maximum risk level, as returned by the server
   */
  int32_t max_risk_level;
  /**
   * Minimum order amount, as returned by the server
   */
  const char *min_order_amount;
  /**
   * Order types, as returned by the server
   */
  const char *const *order_types;
  /**
   * Number of `order_types`
   */
  uintptr_t num_order_types;
  /**
   * Underlying type, as returned by the server
   */
  const char *underlying_type;
  /**
   * Underlying values, as returned by the server
   */
  const char *const *underlying_values;
  /**
   * Number of `underlying_values`
   */
  uintptr_t num_underlying_values;
  /**
   * Underlying names, as returned by the server
   */
  const char *const *underlying_names;
  /**
   * Number of `underlying_names`
   */
  uintptr_t num_underlying_names;
} lb_coupon_fund_deduct_t;

/**
 * Terms of a quote (market data) or fundamental-data coupon (`quote` /
 * `fundamental`)
 */
typedef struct lb_coupon_quote_t {
  /**
   * Current end time as a unix timestamp (null when not set)
   */
  const int64_t *current_end_time;
  /**
   * Whether the coupon is inapplicable, as returned by the server
   */
  bool inapplicable;
  /**
   * Investor type the coupon applies to
   */
  enum lb_quote_investor_type_t investor_type;
  /**
   * The server's numeric code of `investor_type`, also when it is a code
   * this SDK does not know (`investor_type` is then `Unknown`); null when
   * the value is missing or is not a code
   */
  const int32_t *investor_type_raw;
  /**
   * Whether the coupon is activated manually
   */
  bool manual_activate;
  /**
   * Markets
   */
  const char *const *markets;
  /**
   * Number of `markets`
   */
  uintptr_t num_markets;
  /**
   * Investor type of the member, as returned by the server
   */
  int32_t member_investor_type;
  /**
   * Paired SPU number, as returned by the server
   */
  const char *pair_spu_no;
  /**
   * Quote duration in seconds (the app reads 200 years or more as lifetime)
   */
  int64_t quote_duration;
  /**
   * Quote market
   */
  const char *quote_market;
  /**
   * Quote tags
   */
  const char *const *quote_tags;
  /**
   * Number of `quote_tags`
   */
  uintptr_t num_quote_tags;
  /**
   * Whether the coupon can be combined with other coupons
   */
  bool superposition;
} lb_coupon_quote_t;

/**
 * Terms of an IPO coupon (`ipo`)
 */
typedef struct lb_coupon_ipo_t {
  /**
   * Subscription ID
   */
  const char *subscription_id;
} lb_coupon_ipo_t;

/**
 * Terms of an IPO commission coupon (`ipo_commission`)
 */
typedef struct lb_coupon_ipo_commission_t {
  /**
   * IPO subscription types the coupon applies to
   */
  const enum lb_ipo_coupon_target_type_t *bz_types;
  /**
   * Number of `bz_types` (always equal to `num_bz_types_raw`)
   */
  uintptr_t num_bz_types;
  /**
   * The server's numeric codes of `bz_types`, including codes this
   * SDK does not know (`Unknown` in `bz_types`); always the same
   * length and order as `bz_types`: elements that are neither a code
   * nor a known name are left out of both
   */
  const int32_t *bz_types_raw;
  /**
   * Number of `bz_types_raw` (always equal to `num_bz_types`)
   */
  uintptr_t num_bz_types_raw;
  /**
   * Counter ID
   */
  const char *counter_id;
  /**
   * Counter name
   */
  const char *counter_name;
  /**
   * Financing limit, as returned by the server
   */
  const char *financing_limit;
} lb_coupon_ipo_commission_t;

/**
 * Terms of an IPO interest coupon (`ipo_interest`)
 */
typedef struct lb_coupon_ipo_interest_t {
  /**
   * Annual interest discount rate, as returned by the server (the app
   * computes the daily discount as rate × financed amount / 365)
   */
  const char *discount_rate;
} lb_coupon_ipo_interest_t;

/**
 * Terms of a platform fee deduction coupon (`platform_fee_deduct`)
 */
typedef struct lb_coupon_platform_fee_deduct_t {
  /**
   * Instrument types the coupon applies to
   */
  const enum lb_coupon_target_type_t *bz_types;
  /**
   * Number of `bz_types` (always equal to `num_bz_types_raw`)
   */
  uintptr_t num_bz_types;
  /**
   * The server's numeric codes of `bz_types`, including codes this
   * SDK does not know (`Unknown` in `bz_types`); always the same
   * length and order as `bz_types`: elements that are neither a code
   * nor a known name are left out of both
   */
  const int32_t *bz_types_raw;
  /**
   * Number of `bz_types_raw` (always equal to `num_bz_types`)
   */
  uintptr_t num_bz_types_raw;
  /**
   * Counter ID
   */
  const char *counter_id;
  /**
   * Counter name
   */
  const char *counter_name;
  /**
   * Markets the coupon applies to
   */
  const char *const *markets;
  /**
   * Number of `markets`
   */
  uintptr_t num_markets;
  /**
   * Number of times used
   */
  int64_t usage_count;
  /**
   * Number of uses left
   */
  int64_t lave_usage_count;
  /**
   * Whether the coupon can be combined with other coupons
   */
  bool superposition;
} lb_coupon_platform_fee_deduct_t;

/**
 * An optional counter of a stock coupon
 */
typedef struct lb_coupon_stock_counter_t {
  /**
   * Counter ID
   */
  const char *counter_id;
  /**
   * Shares, as returned by the server
   */
  const char *shares;
} lb_coupon_stock_counter_t;

/**
 * Fallback of a stock coupon
 */
typedef struct lb_coupon_stock_fallback_t {
  /**
   * Whether the fallback is enabled
   */
  bool enabled;
  /**
   * Fallback type (the server's `type`), as returned by the server
   */
  const char *fallback_type;
  /**
   * Counter ID
   */
  const char *counter_id;
  /**
   * Shares, as returned by the server
   */
  const char *shares;
} lb_coupon_stock_fallback_t;

/**
 * Terms of a stock coupon (`stock`)
 */
typedef struct lb_coupon_stock_t {
  /**
   * Counter ID
   */
  const char *counter_id;
  /**
   * Counter name
   */
  const char *counter_name;
  /**
   * Amount (null when not set)
   */
  const struct lb_decimal_t *amount;
  /**
   * Redemption type (`by_card_value` or `shares_number`), as returned by the
   * server
   */
  const char *redemption_type;
  /**
   * Delivery way (`card_exchange` or `account_transfer`), as returned by the
   * server
   */
  const char *send_way;
  /**
   * Optional counters
   */
  const struct lb_coupon_stock_counter_t *optional_counters;
  /**
   * Number of `optional_counters`
   */
  uintptr_t num_optional_counters;
  /**
   * Fallback
   */
  struct lb_coupon_stock_fallback_t fallback;
} lb_coupon_stock_t;

/**
 * One `amounts` entry of [`CCouponStockFragment`]
 */
typedef struct lb_coupon_stock_fragment_amount_t {
  /**
   * Key, as returned by the server
   */
  const char *key;
  /**
   * Value, as returned by the server
   */
  const char *value;
} lb_coupon_stock_fragment_amount_t;

/**
 * Terms of a stock fragment coupon (`stock_fragment`)
 */
typedef struct lb_coupon_stock_fragment_t {
  /**
   * Counter ID
   */
  const char *counter_id;
  /**
   * Counter name
   */
  const char *counter_name;
  /**
   * Market
   */
  const char *market;
  /**
   * Markets
   */
  const char *const *markets;
  /**
   * Number of `markets`
   */
  uintptr_t num_markets;
  /**
   * Instrument type the coupon applies to
   */
  enum lb_coupon_target_type_t underlying_type;
  /**
   * The server's numeric code of `underlying_type`, also when it is a code
   * this SDK does not know (`underlying_type` is then `Unknown`); null when
   * the value is missing or is not a code
   */
  const int32_t *underlying_type_raw;
  /**
   * Amounts, as returned by the server, key-sorted
   */
  const struct lb_coupon_stock_fragment_amount_t *amounts;
  /**
   * Number of `amounts`
   */
  uintptr_t num_amounts;
} lb_coupon_stock_fragment_t;

/**
 * A coupon (reward card)
 */
typedef struct lb_coupon_t {
  /**
   * Coupon ID (32 hex characters; pass to coupon_orders)
   */
  const char *card_id;
  /**
   * Coupon type, e.g. `commission`, `platform_fee_deduct`, `stock`, `quote`,
   * `cash`
   */
  const char *card_type;
  /**
   * Title
   */
  const char *title;
  /**
   * Secondary title
   */
  const char *title_sec;
  /**
   * Description
   */
  const char *description;
  /**
   * Terms and details
   */
  const char *detail;
  /**
   * Status
   */
  enum lb_coupon_status_t card_status;
  /**
   * The server's numeric code of `card_status`, also when it is a code
   * this SDK does not know (`card_status` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *card_status_raw;
  /**
   * Start of validity as a unix timestamp (null when not set)
   */
  const int64_t *start_time;
  /**
   * End of validity (none when not set or when the coupon never expires;
   * see `no_expiry`) as a unix timestamp (null when not set)
   */
  const int64_t *end_time;
  /**
   * Whether the coupon never expires (the server's end time is in or after
   * 2100)
   */
  bool no_expiry;
  /**
   * Activation time (none when not activated) as a unix timestamp (null when
   * not set)
   */
  const int64_t *activate_time;
  /**
   * Amount (null when not set)
   */
  const struct lb_decimal_t *amount;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Trading sessions the coupon applies to, as display text
   */
  const char *available_trade_session;
  /**
   * Trading sessions the coupon applies to, as returned by the server
   */
  const char *const *trade_sessions;
  /**
   * Number of `trade_sessions`
   */
  uintptr_t num_trade_sessions;
  /**
   * Subscription ID, as returned by the server
   */
  const char *subscription_id;
  /**
   * Terms of an AI benefit coupon (null for other coupon types)
   */
  const struct lb_coupon_ai_benefit_t *ai_benefit;
  /**
   * Terms of a cash coupon (null for other coupon types)
   */
  const struct lb_coupon_cash_t *cash;
  /**
   * Terms of a coffee coupon (null for other coupon types)
   */
  const struct lb_coupon_coffee_t *coffee_coupon;
  /**
   * Terms of a commission coupon (null for other coupon types)
   */
  const struct lb_coupon_commission_t *commission;
  /**
   * Terms of a crypto coupon (null for other coupon types)
   */
  const struct lb_coupon_crypto_t *crypto;
  /**
   * Terms of a finance interest coupon (null for other coupon types)
   */
  const struct lb_coupon_finance_interest_t *finance_interest;
  /**
   * Terms of a fund deduction coupon (null for other coupon types)
   */
  const struct lb_coupon_fund_deduct_t *fund_deduct;
  /**
   * Terms of a fundamental-data coupon (null for other coupon types)
   */
  const struct lb_coupon_quote_t *fundamental;
  /**
   * Terms of an IPO coupon (null for other coupon types)
   */
  const struct lb_coupon_ipo_t *ipo;
  /**
   * Terms of an IPO commission coupon (null for other coupon types)
   */
  const struct lb_coupon_ipo_commission_t *ipo_commission;
  /**
   * Terms of an IPO interest coupon (null for other coupon types)
   */
  const struct lb_coupon_ipo_interest_t *ipo_interest;
  /**
   * Terms of a platform fee deduction coupon (null for other coupon types)
   */
  const struct lb_coupon_platform_fee_deduct_t *platform_fee_deduct;
  /**
   * Terms of a quote (market data) coupon (null for other coupon types)
   */
  const struct lb_coupon_quote_t *quote;
  /**
   * Terms of a stock coupon (null for other coupon types)
   */
  const struct lb_coupon_stock_t *stock;
  /**
   * Terms of a stock fragment coupon (null for other coupon types)
   */
  const struct lb_coupon_stock_fragment_t *stock_fragment;
} lb_coupon_t;

/**
 * Response for the coupon list
 */
typedef struct lb_coupons_response_t {
  /**
   * Pinned coupons shown above the list (repeated on every page)
   */
  const struct lb_coupon_t *top_list;
  /**
   * Number of `top_list`
   */
  uintptr_t num_top_list;
  /**
   * Coupons on this page
   */
  const struct lb_coupon_t *list;
  /**
   * Number of `list`
   */
  uintptr_t num_list;
  /**
   * Pinned coupons shown below the list (repeated on every page)
   */
  const struct lb_coupon_t *bottom_list;
  /**
   * Number of `bottom_list`
   */
  uintptr_t num_bottom_list;
  /**
   * Total number of coupons
   */
  int64_t total;
  /**
   * Number of expired coupons
   */
  int64_t expired_count;
} lb_coupons_response_t;

/**
 * An order a coupon was applied to
 */
typedef struct lb_coupon_order_t {
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * State text, as returned by the server
   */
  const char *state;
  /**
   * State value, as returned by the server (e.g. `FilledStatus`)
   */
  const char *state_val;
  /**
   * Executed price (null when not set)
   */
  const struct lb_decimal_t *executed_price;
  /**
   * Executed quantity (null when not set)
   */
  const struct lb_decimal_t *executed_quantity;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Settlement currency
   */
  const char *settlement_currency;
  /**
   * Rebate amount (null when not set)
   */
  const struct lb_decimal_t *rebate;
  /**
   * Rebate date, as returned by the server
   */
  const char *rebate_dt;
} lb_coupon_order_t;

/**
 * A deposit record (receipt images are not modelled)
 */
typedef struct lb_deposit_t {
  /**
   * Record ID
   */
  const char *id;
  /**
   * Created time as a unix timestamp (null when not set)
   */
  const int64_t *created_at;
  /**
   * Updated time as a unix timestamp (null when not set)
   */
  const int64_t *updated_at;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Notified (applied) amount (null when not set)
   */
  const struct lb_decimal_t *amount;
  /**
   * Received amount (`0` = not received yet; null when not set)
   */
  const struct lb_decimal_t *receivable_amount;
  /**
   * State text, as returned by the server
   */
  const char *state;
  /**
   * State code
   */
  enum lb_deposit_state_t state_code;
  /**
   * The server's numeric code of `state_code`, also when it is a code
   * this SDK does not know (`state_code` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *state_code_raw;
  /**
   * Sub-state code, as returned by the server
   */
  int32_t sub_state_code;
  /**
   * Deposit method ID
   */
  const char *bank_operation_type_id;
  /**
   * Deposit method name
   */
  const char *bank_operation_type_name;
  /**
   * Reference number
   */
  const char *reference_no;
  /**
   * Whether the deposit can still be cancelled
   */
  bool can_cancel;
  /**
   * SWIFT code of the paying bank
   */
  const char *user_bank_swift_code;
  /**
   * Number of receipts uploaded with the deposit
   */
  int64_t voucher_count;
} lb_deposit_t;

/**
 * A withdrawal record
 */
typedef struct lb_withdrawal_t {
  /**
   * Record ID
   */
  const char *id;
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * Created time as a unix timestamp (null when not set)
   */
  const int64_t *created_at;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Applied amount (null when not set)
   */
  const struct lb_decimal_t *amount;
  /**
   * Fee (null when not set)
   */
  const struct lb_decimal_t *fee;
  /**
   * Amount paid out (null when not set)
   */
  const struct lb_decimal_t *settlement_amount;
  /**
   * State code
   */
  enum lb_withdrawal_state_t state_code;
  /**
   * The server's numeric code of `state_code`, also when it is a code
   * this SDK does not know (`state_code` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *state_code_raw;
  /**
   * Raw state, as returned by the server
   */
  const char *raw_state;
  /**
   * State display text, as returned by the server
   */
  const char *state_description;
  /**
   * Receiving bank account number, as returned by the server (not masked)
   */
  const char *bank_account;
  /**
   * Receiving bank account, as displayed in the app
   */
  const char *display_bank_account;
  /**
   * SWIFT code of the receiving bank
   */
  const char *user_bank_swift_code;
  /**
   * Account channel
   */
  const char *account_channel;
} lb_withdrawal_t;

/**
 * One page of deposit records
 *
 * The server also returns a `total`, but it follows the page size rather
 * than the record count, so it is not modelled; see `has_more`.
 */
typedef struct lb_deposits_response_t {
  /**
   * Deposit records, newest first
   */
  const struct lb_deposit_t *items;
  /**
   * Number of `items`
   */
  uintptr_t num_items;
  /**
   * A full page came back (as many records as the page size sent, at most
   * 20), so the next page may hold more
   */
  bool has_more;
} lb_deposits_response_t;

/**
 * Response for the withdrawal list
 */
typedef struct lb_withdrawals_response_t {
  /**
   * Withdrawal records
   */
  const struct lb_withdrawal_t *list;
  /**
   * Number of `list`
   */
  uintptr_t num_list;
  /**
   * Total number of records
   */
  int64_t total;
  /**
   * A full page came back (as many records as the page size sent), so the
   * next page may hold more
   */
  bool has_more;
} lb_withdrawals_response_t;

/**
 * A deposit record's details (receipt images are not modelled, only their
 * number)
 *
 * `remark` is the reviewer's note (for example why a deposit was rejected)
 * only as the Longbridge app shows it to the customer: the server also
 * returns notes meant for staff, and those are dropped while decoding, so
 * the record never carries them. The server's correction-request template
 * (which may carry the holder's name) is not modelled.
 */
typedef struct lb_deposit_detail_t {
  /**
   * Record ID
   */
  const char *id;
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * Bill ID
   */
  const char *bill_id;
  /**
   * Created time as a unix timestamp (null when not set)
   */
  const int64_t *created_at;
  /**
   * Updated time as a unix timestamp (null when not set)
   */
  const int64_t *updated_at;
  /**
   * Time the deposit was credited to the account as a unix timestamp (null
   * when not set)
   */
  const int64_t *account_at;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Notified (applied) amount (null when not set)
   */
  const struct lb_decimal_t *amount;
  /**
   * Received amount (`0` = not received yet; null when not set)
   */
  const struct lb_decimal_t *receivable_amount;
  /**
   * Fee (null when not set)
   */
  const struct lb_decimal_t *fee;
  /**
   * State text, as returned by the server
   */
  const char *state;
  /**
   * State code
   */
  enum lb_deposit_state_t state_code;
  /**
   * The server's numeric code of `state_code`, also when it is a code
   * this SDK does not know (`state_code` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *state_code_raw;
  /**
   * Sub-state code, as returned by the server
   */
  int32_t sub_state_code;
  /**
   * The reviewer's note on the deposit (e.g. why it was rejected),
   * trimmed, as the Longbridge app shows it to the customer: present only
   * when the server marks it customer-visible, the deposit is
   * not credited, and the note is not blank; NULL otherwise
   */
  const char *remark;
  /**
   * Whether the server marks the reviewer's note customer-visible (the app
   * also hides it once the deposit is credited; see `remark`)
   */
  bool client_to_see_remark;
  /**
   * Deposit method ID
   */
  const char *bank_operation_type_id;
  /**
   * Deposit method name
   */
  const char *bank_operation_type_name;
  /**
   * Reference number
   */
  const char *reference_no;
  /**
   * Serial number of the payment channel
   */
  const char *channel_serial_no;
  /**
   * Whether the deposit can still be cancelled
   */
  bool can_cancel;
  /**
   * Whether a reminder can be sent for the deposit
   */
  bool can_reminder;
  /**
   * Account channel
   */
  const char *account_channel;
  /**
   * Securities account number
   */
  const char *account_no;
  /**
   * Name of the receiving (Longbridge) bank
   */
  const char *lb_bank_name;
  /**
   * Account number at the receiving (Longbridge) bank
   */
  const char *lb_bank_account;
  /**
   * Code of the receiving (Longbridge) bank
   */
  const char *lb_bank_code;
  /**
   * Address of the receiving (Longbridge) bank
   */
  const char *lb_bank_addr;
  /**
   * Account holder name at the receiving (Longbridge) bank
   */
  const char *lb_bank_user_name;
  /**
   * FPS account
   */
  const char *fps_account;
  /**
   * ID of the receiving bank
   */
  const char *to_bank_id;
  /**
   * Name of the receiving bank
   */
  const char *to_bank_name;
  /**
   * Name of the paying bank
   */
  const char *user_bank_name;
  /**
   * Account number at the paying bank, as returned by the server
   */
  const char *user_bank_account;
  /**
   * SWIFT code of the paying bank
   */
  const char *user_bank_swift_code;
  /**
   * ID of the paying bank card
   */
  const char *user_card_id;
  /**
   * Name of the paying bank (Ant Bank deposits)
   */
  const char *ant_user_bank_name;
  /**
   * Fields the customer is asked to correct, as returned by the server
   */
  const char *const *modify_fields;
  /**
   * Number of `modify_fields`
   */
  uintptr_t num_modify_fields;
  /**
   * Kind of correction requested, as returned by the server
   */
  int32_t need_modify_field_type;
  /**
   * Number of receipts uploaded with the deposit
   */
  int64_t voucher_count;
} lb_deposit_detail_t;

/**
 * One sub-step of a withdrawal progress step
 */
typedef struct lb_withdrawal_progress_sub_step_t {
  /**
   * Node key, as returned by the server
   */
  const char *node;
  /**
   * Title
   */
  const char *title;
  /**
   * Time the sub-step happened as a unix timestamp (null when not set)
   */
  const int64_t *time;
} lb_withdrawal_progress_sub_step_t;

/**
 * One step of a withdrawal's progress (applied, reviewed, remitted, …)
 */
typedef struct lb_withdrawal_progress_step_t {
  /**
   * Node key, as returned by the server
   */
  const char *node;
  /**
   * Phase, as returned by the server
   */
  const char *phase;
  /**
   * Title
   */
  const char *title;
  /**
   * Description
   */
  const char *desc;
  /**
   * State code of the step, as returned by the server
   */
  int32_t state;
  /**
   * Time the step happened as a unix timestamp (null when not set)
   */
  const int64_t *time;
  /**
   * Estimated time of the step, when it has not happened yet, as a unix
   * timestamp (null when not set)
   */
  const int64_t *estimate_time;
  /**
   * Description of the estimate
   */
  const char *estimate_desc;
  /**
   * Sub-steps
   */
  const struct lb_withdrawal_progress_sub_step_t *sub_steps;
  /**
   * Number of `sub_steps`
   */
  uintptr_t num_sub_steps;
} lb_withdrawal_progress_step_t;

/**
 * A withdrawal record's details
 *
 * The payee's name and postal address and the history of payee-card changes
 * are not modelled: like the other account APIs, the SDK leaves out the
 * holder's personal details. `admin_remark` and
 * `statement_remark` are the notes the Longbridge app shows the customer on
 * the withdrawal's detail page.
 */
typedef struct lb_withdrawal_detail_t {
  /**
   * Record ID
   */
  const char *id;
  /**
   * Order ID
   */
  const char *order_id;
  /**
   * External order number
   */
  const char *external_order_no;
  /**
   * Created time as a unix timestamp (null when not set)
   */
  const int64_t *created_at;
  /**
   * Updated time as a unix timestamp (null when not set)
   */
  const int64_t *updated_at;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Applied amount (null when not set)
   */
  const struct lb_decimal_t *amount;
  /**
   * Fee (null when not set)
   */
  const struct lb_decimal_t *fee;
  /**
   * Money-market fund fee (null when not set)
   */
  const struct lb_decimal_t *mmf_fee;
  /**
   * Settlement, as returned by the server
   */
  const char *settlement;
  /**
   * State code
   */
  enum lb_withdrawal_state_t state_code;
  /**
   * The server's numeric code of `state_code`, also when it is a code
   * this SDK does not know (`state_code` is then `Unknown`); null when the
   * value is missing or is not a code
   */
  const int32_t *state_code_raw;
  /**
   * State display text, as returned by the server
   */
  const char *state_description;
  /**
   * Note on the withdrawal from Longbridge, shown to the customer in the
   * app
   */
  const char *admin_remark;
  /**
   * Note on the withdrawal's statement, shown to the customer in the app
   */
  const char *statement_remark;
  /**
   * Application type, as returned by the server
   */
  int32_t apply_type;
  /**
   * Payment method, as returned by the server
   */
  const char *payment_method;
  /**
   * Account channel
   */
  const char *account_channel;
  /**
   * Securities account number
   */
  const char *securities_account;
  /**
   * ID of the receiving bank card
   */
  const char *card_id;
  /**
   * Name of the receiving bank
   */
  const char *bank;
  /**
   * English name of the receiving bank
   */
  const char *bank_en;
  /**
   * Receiving bank account number, as returned by the server
   */
  const char *account;
  /**
   * SWIFT code of the receiving bank
   */
  const char *swift_code;
  /**
   * Whether the payee address can still be edited
   */
  bool can_edit_address;
  /**
   * Whether the receiving card can still be changed
   */
  bool can_edit_card;
  /**
   * Progress steps, in order
   */
  const struct lb_withdrawal_progress_step_t *progress;
  /**
   * Number of `progress`
   */
  uintptr_t num_progress;
} lb_withdrawal_detail_t;

/**
 * Response for submit grid trading order request
 */
typedef struct lb_submit_grid_order_response_t {
  /**
   * Grid master order id
   */
  const char *order_id;
} lb_submit_grid_order_response_t;

/**
 * A grid trading order (element of the list / by-ids responses).
 */
typedef struct lb_grid_order_t {
  /**
   * Grid master order ID
   */
  const char *order_id;
  /**
   * Security symbol (e.g. `700.HK`)
   */
  const char *symbol;
  /**
   * Stock name
   */
  const char *stock_name;
  /**
   * Market
   */
  const char *market;
  /**
   * Order status
   */
  const char *status;
  /**
   * Grid running status
   */
  const char *grid_status;
  /**
   * Submitted base price (can be null)
   */
  const struct lb_decimal_t *submitted_base_price;
  /**
   * Current base price (can be null)
   */
  const struct lb_decimal_t *current_base_price;
  /**
   * Base price before the last trigger (can be null)
   */
  const struct lb_decimal_t *pre_trigger_base_price;
  /**
   * Base price after the last trigger (can be null)
   */
  const struct lb_decimal_t *post_trigger_base_price;
  /**
   * Upper price bound (can be null)
   */
  const struct lb_decimal_t *upper_limit_price;
  /**
   * Lower price bound (can be null)
   */
  const struct lb_decimal_t *lower_limit_price;
  /**
   * Trigger price type (`1` = spread, `2` = percent)
   */
  int32_t trigger_price_type;
  /**
   * Upward trigger spread (can be null)
   */
  const struct lb_decimal_t *trigger_spread_up;
  /**
   * Downward trigger spread (can be null)
   */
  const struct lb_decimal_t *trigger_spread_down;
  /**
   * Upward trigger percent (can be null)
   */
  const struct lb_decimal_t *trigger_percent_up;
  /**
   * Downward trigger percent (can be null)
   */
  const struct lb_decimal_t *trigger_percent_down;
  /**
   * Pullback percent (can be null)
   */
  const struct lb_decimal_t *pullback_percent;
  /**
   * Pullback spread (can be null)
   */
  const struct lb_decimal_t *pullback_spread;
  /**
   * Rebound percent (can be null)
   */
  const struct lb_decimal_t *rebound_percent;
  /**
   * Rebound spread (can be null)
   */
  const struct lb_decimal_t *rebound_spread;
  /**
   * Sell-side execution order type (e.g. `MO`)
   */
  const char *trigger_sell_order_type;
  /**
   * Buy-side execution order type (e.g. `MO`)
   */
  const char *trigger_buy_order_type;
  /**
   * Sell-side order-book depth
   */
  int32_t trigger_sell_depth;
  /**
   * Buy-side order-book depth
   */
  int32_t trigger_buy_depth;
  /**
   * Quantity per trigger (can be null)
   */
  const struct lb_decimal_t *trigger_quantity;
  /**
   * Quantity per sell trigger (can be null)
   */
  const struct lb_decimal_t *trigger_sell_quantity;
  /**
   * Quantity per buy trigger (can be null)
   */
  const struct lb_decimal_t *trigger_buy_quantity;
  /**
   * Quantity handled at the upper bound (can be null)
   */
  const struct lb_decimal_t *upper_limit_quantity;
  /**
   * Quantity handled at the lower bound (can be null)
   */
  const struct lb_decimal_t *lower_limit_quantity;
  /**
   * Action at the upper bound
   */
  int32_t upper_limit_event;
  /**
   * Action at the lower bound
   */
  int32_t lower_limit_event;
  /**
   * Whether a single grid level may trigger multiple times
   */
  bool multiple_trigger;
  /**
   * Number of times the grid has triggered
   */
  int32_t trigger_times;
  /**
   * Accumulated bought quantity (can be null)
   */
  const struct lb_decimal_t *total_buy_quantity;
  /**
   * Accumulated sold quantity (can be null)
   */
  const struct lb_decimal_t *total_sell_quantity;
  /**
   * Accumulated profit balance (can be null)
   */
  const struct lb_decimal_t *total_profit_balance;
  /**
   * Settlement currency
   */
  const char *settlement_currency;
  /**
   * Time in force (`0` = Day, `1` = GTC, `6` = GTD)
   */
  int32_t time_in_force;
  /**
   * Expiry date (`YYYY-MM-DD`, GTD)
   */
  const char *gtd;
  /**
   * Created time (unix timestamp, maybe null)
   */
  const int64_t *created_at;
  /**
   * Regular trading hours flag
   */
  int32_t rth;
  /**
   * Whether short selling is allowed
   */
  bool support_shortsell;
  /**
   * Sell-side grid order type (`GMO` / `GLO` / `GTG`)
   */
  const char *grid_order_type_up;
  /**
   * Buy-side grid order type (`GMO` / `GLO` / `GTG`)
   */
  const char *grid_order_type_down;
} lb_grid_order_t;

/**
 * A triggered sub-order carried in the grid order detail.
 */
typedef struct lb_grid_order_sub_order_t {
  /**
   * Sub-order ID
   */
  const char *id;
  /**
   * Order price (can be null)
   */
  const struct lb_decimal_t *price;
  /**
   * Order type
   */
  const char *order_type;
  /**
   * Order quantity (can be null)
   */
  const struct lb_decimal_t *quantity;
  /**
   * Executed quantity (can be null)
   */
  const struct lb_decimal_t *executed_qty;
  /**
   * Buy / sell direction
   */
  int32_t action;
  /**
   * Order status
   */
  const char *status;
  /**
   * Submitted time (unix timestamp, maybe null)
   */
  const int64_t *submitted_at;
  /**
   * Regular trading hours flag
   */
  int32_t rth;
} lb_grid_order_sub_order_t;

/**
 * A grid order lifecycle-history entry carried in the grid order detail.
 */
typedef struct lb_grid_order_history_t {
  /**
   * History entry ID (paging cursor)
   */
  const char *history_id;
  /**
   * Created time (unix timestamp, maybe null)
   */
  const int64_t *created_at;
  /**
   * Status at this point
   */
  const char *status;
  /**
   * Suspend reason, if any
   */
  const char *suspend_reason;
  /**
   * Additional reason detail, if any
   */
  const char *reason;
} lb_grid_order_history_t;

/**
 * Detail of a grid trading order.
 */
typedef struct lb_grid_order_detail_t {
  /**
   * Grid master order ID
   */
  const char *order_id;
  /**
   * Security symbol (e.g. `700.HK`)
   */
  const char *symbol;
  /**
   * Stock name
   */
  const char *stock_name;
  /**
   * Order status
   */
  const char *status;
  /**
   * Grid running status
   */
  const char *grid_status;
  /**
   * Suspend reason, if any
   */
  const char *suspend_reason;
  /**
   * Sleeping reason, if any
   */
  const char *sleeping_reason;
  /**
   * Submitted base price (can be null)
   */
  const struct lb_decimal_t *submitted_base_price;
  /**
   * Current base price (can be null)
   */
  const struct lb_decimal_t *current_base_price;
  /**
   * Upper price bound (can be null)
   */
  const struct lb_decimal_t *upper_limit_price;
  /**
   * Lower price bound (can be null)
   */
  const struct lb_decimal_t *lower_limit_price;
  /**
   * Trigger price type (`1` = spread, `2` = percent)
   */
  int32_t trigger_price_type;
  /**
   * Upward trigger spread (can be null)
   */
  const struct lb_decimal_t *trigger_spread_up;
  /**
   * Downward trigger spread (can be null)
   */
  const struct lb_decimal_t *trigger_spread_down;
  /**
   * Upward trigger percent (can be null)
   */
  const struct lb_decimal_t *trigger_percent_up;
  /**
   * Downward trigger percent (can be null)
   */
  const struct lb_decimal_t *trigger_percent_down;
  /**
   * Pullback percent (can be null)
   */
  const struct lb_decimal_t *pullback_percent;
  /**
   * Pullback spread (can be null)
   */
  const struct lb_decimal_t *pullback_spread;
  /**
   * Rebound percent (can be null)
   */
  const struct lb_decimal_t *rebound_percent;
  /**
   * Rebound spread (can be null)
   */
  const struct lb_decimal_t *rebound_spread;
  /**
   * Whether a single grid level may trigger multiple times
   */
  bool multiple_trigger;
  /**
   * Time in force (`0` = Day, `1` = GTC, `6` = GTD)
   */
  int32_t time_in_force;
  /**
   * Quantity per trigger (can be null)
   */
  const struct lb_decimal_t *trigger_quantity;
  /**
   * Quantity per sell trigger (can be null)
   */
  const struct lb_decimal_t *trigger_sell_quantity;
  /**
   * Quantity per buy trigger (can be null)
   */
  const struct lb_decimal_t *trigger_buy_quantity;
  /**
   * Quantity handled at the upper bound (can be null)
   */
  const struct lb_decimal_t *upper_limit_quantity;
  /**
   * Quantity handled at the lower bound (can be null)
   */
  const struct lb_decimal_t *lower_limit_quantity;
  /**
   * Action at the upper bound
   */
  int32_t upper_limit_event;
  /**
   * Action at the lower bound
   */
  int32_t lower_limit_event;
  /**
   * Sell-side order-book depth
   */
  int32_t trigger_sell_depth;
  /**
   * Buy-side order-book depth
   */
  int32_t trigger_buy_depth;
  /**
   * Created time (unix timestamp, maybe null)
   */
  const int64_t *created_at;
  /**
   * Last updated time (unix timestamp, maybe null)
   */
  const int64_t *updated_at;
  /**
   * Settlement currency
   */
  const char *settlement_currency;
  /**
   * Expiry time (unix timestamp, maybe null)
   */
  const int64_t *expire_time;
  /**
   * Expiry date (`YYYY-MM-DD`, GTD)
   */
  const char *gtd;
  /**
   * Triggered sub-orders
   */
  const struct lb_grid_order_sub_order_t *grid_sub_orders;
  /**
   * Number of triggered sub-orders
   */
  uintptr_t num_grid_sub_orders;
  /**
   * Whether there are more sub-orders to page
   */
  bool sub_has_more;
  /**
   * Lifecycle history entries
   */
  const struct lb_grid_order_history_t *grid_order_history;
  /**
   * Number of lifecycle history entries
   */
  uintptr_t num_grid_order_history;
  /**
   * Whether there are more history entries to page
   */
  bool history_has_more;
  /**
   * Whether short selling is allowed
   */
  bool support_shortsell;
  /**
   * Regular trading hours flag
   */
  int32_t rth;
  /**
   * Sell-side grid order type (`GMO` / `GLO` / `GTG`)
   */
  const char *grid_order_type_up;
  /**
   * Buy-side grid order type (`GMO` / `GLO` / `GTG`)
   */
  const char *grid_order_type_down;
} lb_grid_order_detail_t;

/**
 * A grid trigger-history entry (one triggered order).
 */
typedef struct lb_trigger_order_t {
  /**
   * Triggered order ID
   */
  const char *id;
  /**
   * Order status
   */
  const char *status;
  /**
   * Stock name
   */
  const char *name;
  /**
   * Security symbol (e.g. `700.HK`)
   */
  const char *symbol;
  /**
   * Order price (can be null)
   */
  const struct lb_decimal_t *price;
  /**
   * Order quantity (can be null)
   */
  const struct lb_decimal_t *quantity;
  /**
   * Executed average price (can be null)
   */
  const struct lb_decimal_t *executed_price;
  /**
   * Executed total quantity (can be null)
   */
  const struct lb_decimal_t *executed_qty;
  /**
   * Submitted time (unix timestamp, maybe null)
   */
  const int64_t *submitted_at;
  /**
   * Buy / sell direction
   */
  int32_t action;
  /**
   * Order type
   */
  const char *order_type;
  /**
   * Trigger price (can be null)
   */
  const struct lb_decimal_t *trigger_price;
  /**
   * Rejection reason, if any
   */
  const char *msg;
  /**
   * Settlement currency
   */
  const char *currency;
  /**
   * Latest quote price (can be null)
   */
  const struct lb_decimal_t *last_done;
  /**
   * Last updated time (unix timestamp, maybe null)
   */
  const int64_t *updated_at;
  /**
   * Time in force (`0` = Day, `1` = GTC, `6` = GTD)
   */
  int32_t time_in_force;
  /**
   * Expiry date (`YYYY-MM-DD`, GTD)
   */
  const char *gtd;
  /**
   * Trigger time (unix timestamp, maybe null)
   */
  const int64_t *trigger_at;
  /**
   * Conditional trigger status
   */
  int32_t trigger_status;
} lb_trigger_order_t;

/**
 * A price-step (bid-size) rule entry from the symbol-info response.
 */
typedef struct lb_grid_bid_size_t {
  /**
   * Range start price (inclusive) (can be null)
   */
  const struct lb_decimal_t *str_proceed;
  /**
   * Range end price (can be null)
   */
  const struct lb_decimal_t *end_proceed;
  /**
   * Price step within the range (can be null)
   */
  const struct lb_decimal_t *bid_size;
} lb_grid_bid_size_t;

/**
 * Channel / authorization info nested in the symbol-info response.
 */
typedef struct lb_grid_channel_info_t {
  /**
   * Whether the strategy compliance authorization has been granted
   */
  bool strategy_granted;
  /**
   * Whether the RTH toggle is supported
   */
  bool support_rth;
  /**
   * Trading currency
   */
  const char *currency;
  /**
   * Supported settlement currencies
   */
  const char *const *settlement_currency;
  /**
   * Number of supported settlement currencies
   */
  uintptr_t num_settlement_currency;
} lb_grid_channel_info_t;

/**
 * Security (symbol) info used to build a grid order.
 */
typedef struct lb_grid_symbol_info_t {
  /**
   * Security name
   */
  const char *name;
  /**
   * Latest quote price (can be null)
   */
  const struct lb_decimal_t *last_done;
  /**
   * Board lot size (can be null)
   */
  const struct lb_decimal_t *lot_size;
  /**
   * Buy-side board lot size (can be null)
   */
  const struct lb_decimal_t *buy_lot_size;
  /**
   * Sell-side board lot size (can be null)
   */
  const struct lb_decimal_t *sell_lot_size;
  /**
   * Price-step (bid-size) rule table
   */
  const struct lb_grid_bid_size_t *bid_sizes;
  /**
   * Number of bid-size entries
   */
  uintptr_t num_bid_sizes;
  /**
   * Channel / authorization info (strategy grant, RTH, currencies)
   */
  struct lb_grid_channel_info_t channel_info;
} lb_grid_symbol_info_t;

/**
 * Response for get grid trading orders (list) request
 */
typedef struct lb_grid_orders_response_t {
  /**
   * Grid orders
   */
  const struct lb_grid_order_t *grid_order;
  /**
   * Number of grid orders
   */
  uintptr_t num_grid_order;
  /**
   * Whether there are more pages
   */
  bool has_more;
} lb_grid_orders_response_t;

/**
 * Response for get grid trading trigger history request
 */
typedef struct lb_grid_trigger_history_response_t {
  /**
   * Trigger history entries
   */
  const struct lb_trigger_order_t *trigger_orders;
  /**
   * Number of trigger history entries
   */
  uintptr_t num_trigger_orders;
  /**
   * Whether there are more pages
   */
  bool has_more;
} lb_grid_trigger_history_response_t;

/**
 * Fund analysis (level 1).
 */
typedef struct lb_fund_analysis_t {
  /**
   * Actual period
   */
  int32_t actual_period;
  /**
   * Cost level (JSON string)
   */
  const char *cost_level;
  /**
   * Return ability (JSON string)
   */
  const char *return_ability;
  /**
   * Risk ability (JSON string)
   */
  const char *risk_ability;
  /**
   * Updated at
   */
  const char *updated_at;
  /**
   * Value for money (JSON string)
   */
  const char *value_for_money;
  /**
   * Whether visible
   */
  bool visible;
} lb_fund_analysis_t;

/**
 * Fund analysis detail (level 2).
 */
typedef struct lb_fund_analysis_detail_t {
  /**
   * Actual period
   */
  int32_t actual_period;
  /**
   * Available periods
   */
  const int32_t *available_periods;
  /**
   * Number of available periods
   */
  uintptr_t num_available_periods;
  /**
   * Cost level (JSON string)
   */
  const char *cost_level;
  /**
   * Return ability (JSON string)
   */
  const char *return_ability;
  /**
   * Risk ability (JSON string)
   */
  const char *risk_ability;
  /**
   * Updated at
   */
  const char *updated_at;
  /**
   * Value for money (JSON string)
   */
  const char *value_for_money;
  /**
   * Whether visible
   */
  bool visible;
} lb_fund_analysis_detail_t;

/**
 * A fund annual return entry.
 */
typedef struct lb_fund_annual_return_t {
  /**
   * Change percent
   */
  const char *change_percent;
  /**
   * Year
   */
  int32_t year;
} lb_fund_annual_return_t;

/**
 * A single holding entry inside a fund's asset allocation.
 */
typedef struct lb_fund_asset_allocation_item_t {
  /**
   * Security code
   */
  const char *code;
  /**
   * Security counter id
   */
  const char *counter_id;
  /**
   * Name
   */
  const char *name;
  /**
   * Position ratio
   */
  const char *position_ratio;
} lb_fund_asset_allocation_item_t;

/**
 * A fund's asset allocation.
 */
typedef struct lb_fund_asset_allocation_t {
  /**
   * Asset type
   */
  int32_t asset_type;
  /**
   * Allocation entries
   */
  const struct lb_fund_asset_allocation_item_t *lists;
  /**
   * Number of allocation entries
   */
  uintptr_t num_lists;
  /**
   * Report date
   */
  const char *report_date;
} lb_fund_asset_allocation_t;

/**
 * A fund entry in the fund list.
 */
typedef struct lb_fund_brief_t {
  /**
   * Asset class
   */
  int32_t asset_class;
  /**
   * Asset class name
   */
  const char *asset_class_name;
  /**
   * Fund code
   */
  const char *code;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Description
   */
  const char *description;
  /**
   * Earning rate
   */
  const char *earning_rate;
  /**
   * Whether the user is holding this fund
   */
  bool holding;
  /**
   * ISIN
   */
  const char *isin;
  /**
   * Fund name
   */
  const char *name;
  /**
   * Product
   */
  const char *product;
  /**
   * Minimum purchase amount
   */
  const char *purchase_amount;
  /**
   * Recommendation text
   */
  const char *recommendation_text;
  /**
   * Risk level
   */
  int32_t risk_level;
  /**
   * Risk level name
   */
  const char *risk_level_name;
  /**
   * Time interval of the earning rate
   */
  const char *time_interval;
  /**
   * Unit value
   */
  const char *unit_value;
} lb_fund_brief_t;

/**
 * A dated value point.
 */
typedef struct lb_fund_dated_value_t {
  /**
   * Date (unix seconds)
   */
  int64_t date;
  /**
   * Value
   */
  const char *value;
} lb_fund_dated_value_t;

/**
 * Fund detail.
 */
typedef struct lb_fund_detail_t {
  /**
   * Additional purchase amount
   */
  const char *additional_purchase_amount;
  /**
   * Affirm day
   */
  int32_t affirm_day;
  /**
   * Amount affirm day
   */
  const char *amount_affirm_day;
  /**
   * Asset allocation, or null if unavailable
   */
  const struct lb_fund_asset_allocation_t *asset_allocation;
  /**
   * Asset class
   */
  int32_t asset_class;
  /**
   * Asset class name
   */
  const char *asset_class_name;
  /**
   * Bill purchase rate
   */
  const char *bill_purchase_rate;
  /**
   * Channel
   */
  const char *channel;
  /**
   * Close period
   */
  const char *close_period;
  /**
   * Fund code
   */
  const char *code;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Cut off time
   */
  const char *cut_off_time;
  /**
   * Whether it is a derivative
   */
  bool derivatives;
  /**
   * Done day
   */
  int32_t done_day;
  /**
   * Excess return fee
   */
  const char *excess_return_fee;
  /**
   * GST rate
   */
  const char *gst_rate;
  /**
   * Introduction
   */
  const char *introduce;
  /**
   * Whether it is a cash-plus fund
   */
  bool is_cash_plus;
  /**
   * Whether it is a complex product
   */
  bool is_complex;
  /**
   * Whether it is a new cash-plus fund
   */
  bool is_new_cash_plus;
  /**
   * Whether it is a Yinghebao fund
   */
  bool is_yinghebao;
  /**
   * ISIN
   */
  const char *isin;
  /**
   * Management rate
   */
  const char *manage_rate;
  /**
   * Manager
   */
  const char *manager;
  /**
   * Minimum holding cash
   */
  const char *min_hold_cash;
  /**
   * Minimum holding share
   */
  const char *min_hold_share;
  /**
   * Minimum sell share
   */
  const char *min_sell_share;
  /**
   * Month raise day
   */
  const char *month_raise_day;
  /**
   * Fund name
   */
  const char *name;
  /**
   * Net value deadline
   */
  const char *nav_deadline;
  /**
   * Whether it is no-load
   */
  bool no_load;
  /**
   * Open date
   */
  const char *open_date;
  /**
   * Open period
   */
  const char *open_period;
  /**
   * Product
   */
  const char *product;
  /**
   * Product information locals
   */
  const char *product_information_locals;
  /**
   * Profile
   */
  const char *profile;
  /**
   * Whether purchasable
   */
  int32_t purchasable;
  /**
   * Purchase affirm day
   */
  const char *purchase_affirm_day;
  /**
   * Minimum purchase amount
   */
  const char *purchase_amount;
  /**
   * Purchase rate
   */
  const char *purchase_rate;
  /**
   * Rating
   */
  int32_t rating;
  /**
   * Whether redeemable
   */
  int32_t redeemable;
  /**
   * Redemption advance day
   */
  const char *redemption_advance_day;
  /**
   * Redemption amount
   */
  const char *redemption_amount;
  /**
   * Redemption close period text
   */
  const char *redemption_close_period_shows;
  /**
   * Redemption done day
   */
  const char *redemption_done_day;
  /**
   * Redemption open day text
   */
  const char *redemption_open_day_shows;
  /**
   * Risk level
   */
  int32_t risk_level;
  /**
   * Risk level name
   */
  const char *risk_level_name;
  /**
   * Verify status
   */
  int32_t verify_status;
  /**
   * Whether it is a virtual currency fund
   */
  bool virtual_currency;
  /**
   * Year to date yield
   */
  const char *year_to_date_yield;
  /**
   * Year to date yield type
   */
  int32_t ytd_yield_type;
} lb_fund_detail_t;

/**
 * A cash dividend record for a held fund.
 */
typedef struct lb_fund_dividend_t {
  /**
   * Amount
   */
  const char *amount;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Date (unix seconds)
   */
  int64_t date;
  /**
   * Dividend method
   */
  const char *div_method;
  /**
   * Fund name
   */
  const char *name;
} lb_fund_dividend_t;

/**
 * The user's dividend records for a held fund.
 */
typedef struct lb_fund_dividends_t {
  /**
   * Currency
   */
  const char *currency;
  /**
   * Dividend records
   */
  const struct lb_fund_dividend_t *div_cash_infos;
  /**
   * Number of dividend records
   */
  uintptr_t num_div_cash_infos;
  /**
   * Latest dividend date (unix seconds)
   */
  int64_t lastest_date;
  /**
   * Total cash dividend
   */
  const char *total_div_cash;
} lb_fund_dividends_t;

/**
 * Fund list filter options. Each list holds JSON-encoded option objects.
 */
typedef struct lb_fund_filters_t {
  /**
   * Asset class options (JSON strings)
   */
  const char *const *asset_class;
  /**
   * Number of asset class options
   */
  uintptr_t num_asset_class;
  /**
   * Company options (JSON strings)
   */
  const char *const *company;
  /**
   * Number of company options
   */
  uintptr_t num_company;
  /**
   * Currency options (JSON strings)
   */
  const char *const *currency;
  /**
   * Number of currency options
   */
  uintptr_t num_currency;
  /**
   * Industry category options (JSON strings)
   */
  const char *const *industry_category_name;
  /**
   * Number of industry category options
   */
  uintptr_t num_industry_category_name;
  /**
   * Risk level options (JSON strings)
   */
  const char *const *risk_level;
  /**
   * Number of risk level options
   */
  uintptr_t num_risk_level;
} lb_fund_filters_t;

/**
 * A single fund holding (top-10 holdings).
 */
typedef struct lb_fund_holding_t {
  /**
   * Bond type
   */
  const char *bond_type;
  /**
   * Bond type name
   */
  const char *bond_type_name;
  /**
   * Country name
   */
  const char *country_name;
  /**
   * Holding type
   */
  const char *holding_type;
  /**
   * Industry name
   */
  const char *industry_name;
  /**
   * Market value
   */
  const char *market_value;
  /**
   * Maturity date
   */
  const char *maturity_date;
  /**
   * Name
   */
  const char *name;
  /**
   * Share change
   */
  const char *share_change;
  /**
   * Share change percent
   */
  const char *share_change_percent;
  /**
   * Shares
   */
  const char *shares;
  /**
   * Weighting
   */
  const char *weighting;
} lb_fund_holding_t;

/**
 * A fund's top-10 holdings.
 */
typedef struct lb_fund_holdings_t {
  /**
   * Holding entries
   */
  const struct lb_fund_holding_t *holdings;
  /**
   * Number of holding entries
   */
  uintptr_t num_holdings;
  /**
   * Report date
   */
  const char *report_date;
  /**
   * Total weighting
   */
  const char *weighting;
} lb_fund_holdings_t;

/**
 * A named contrast performance series.
 */
typedef struct lb_fund_named_contrast_t {
  /**
   * Series name
   */
  const char *name;
  /**
   * Performance points (JSON strings)
   */
  const char *const *performances;
  /**
   * Number of performance points
   */
  uintptr_t num_performances;
} lb_fund_named_contrast_t;

/**
 * A fund net-asset-value data point (latest / historical).
 */
typedef struct lb_fund_nav_value_t {
  /**
   * Net value change
   */
  const char *change;
  /**
   * Net value change percent
   */
  const char *change_percent;
  /**
   * Formatted change percent
   */
  const char *change_percent_format;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Fund name
   */
  const char *counter_name;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Formatted date
   */
  const char *date_format;
  /**
   * ISIN
   */
  const char *isin;
  /**
   * Last update time (unix seconds)
   */
  int64_t last_update_time;
  /**
   * Net value
   */
  const char *value;
  /**
   * Formatted net value
   */
  const char *value_format;
} lb_fund_nav_value_t;

/**
 * A fund order (list view).
 */
typedef struct lb_fund_order_t {
  /**
   * Action (buy/sell)
   */
  const char *action;
  /**
   * Amount
   */
  const char *amount;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Created at (unix seconds)
   */
  int64_t created_at;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Fund name
   */
  const char *fund_name;
  /**
   * Order id
   */
  int64_t id;
  /**
   * Whether it is an auto (DCA) order
   */
  bool is_auto;
  /**
   * Net worth
   */
  const char *net_worth;
  /**
   * Product type
   */
  const char *product_type;
  /**
   * State
   */
  const char *state;
  /**
   * State description
   */
  const char *state_desc;
  /**
   * Units
   */
  const char *units;
} lb_fund_order_t;

/**
 * A keyword block in a fund order detail.
 */
typedef struct lb_fund_order_keyword_t {
  /**
   * Content
   */
  const char *content;
  /**
   * Group
   */
  const char *group;
  /**
   * Key
   */
  const char *key;
  /**
   * Line strategy
   */
  const char *line_strategy;
  /**
   * Title
   */
  const char *title;
} lb_fund_order_keyword_t;

/**
 * The full information of a fund order.
 */
typedef struct lb_fund_order_info_t {
  /**
   * Account id
   */
  int64_t aaid;
  /**
   * Account channel
   */
  const char *account_channel;
  /**
   * Action (buy/sell)
   */
  const char *action;
  /**
   * Amount
   */
  const char *amount;
  /**
   * Channel
   */
  const char *channel;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Created at (unix seconds)
   */
  int64_t created_at;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Dividend option
   */
  const char *dividend_option;
  /**
   * Equity time (unix seconds)
   */
  int64_t eq_at;
  /**
   * Fee
   */
  const char *fee;
  /**
   * Fund name
   */
  const char *fund_name;
  /**
   * Fund source
   */
  const char *fund_source;
  /**
   * Histories
   */
  const char *histories;
  /**
   * Order id
   */
  int64_t id;
  /**
   * Message
   */
  const char *message;
  /**
   * Net worth
   */
  const char *net_worth;
  /**
   * Price time (unix seconds)
   */
  int64_t price_at;
  /**
   * Processed at (unix seconds)
   */
  int64_t processed_at;
  /**
   * Product type
   */
  const char *product_type;
  /**
   * Whether repurchaseable
   */
  bool repurchaseable;
  /**
   * Sale proceeds
   */
  const char *sale_proceeds;
  /**
   * Sales charge
   */
  const char *sales_charge;
  /**
   * Sales price
   */
  const char *sales_price;
  /**
   * Sales unit
   */
  const char *sales_unit;
  /**
   * State
   */
  const char *state;
  /**
   * State description
   */
  const char *state_desc;
  /**
   * Status
   */
  int32_t status;
  /**
   * Extended status
   */
  int32_t status_ex;
  /**
   * T+ description
   */
  const char *t_description;
  /**
   * Time partition
   */
  const char *time_partition;
  /**
   * Total amount
   */
  const char *total_amount;
  /**
   * Transaction at (unix seconds)
   */
  int64_t transaction_at;
  /**
   * Units
   */
  const char *units;
  /**
   * Withdraw at (unix seconds)
   */
  int64_t withdraw_at;
  /**
   * Whether withdrawable
   */
  bool withdrawable;
} lb_fund_order_info_t;

/**
 * A processing stage in a fund order detail.
 */
typedef struct lb_fund_order_stage_t {
  /**
   * Description
   */
  const char *desc;
  /**
   * Key
   */
  const char *key;
  /**
   * Link
   */
  const char *link;
  /**
   * Link text
   */
  const char *link_text;
  /**
   * Progress
   */
  const char *progress;
  /**
   * Stage
   */
  const char *stage;
} lb_fund_order_stage_t;

/**
 * Fund order detail.
 */
typedef struct lb_fund_order_detail_t {
  /**
   * Keyword blocks
   */
  const struct lb_fund_order_keyword_t *keywords;
  /**
   * Number of keyword blocks
   */
  uintptr_t num_keywords;
  /**
   * The order
   */
  const struct lb_fund_order_info_t *order;
  /**
   * Processing stages
   */
  const struct lb_fund_order_stage_t *stages;
  /**
   * Number of processing stages
   */
  uintptr_t num_stages;
} lb_fund_order_detail_t;

/**
 * The result of submitting a fund order.
 */
typedef struct lb_fund_order_submit_response_t {
  /**
   * Action (buy/sell)
   */
  const char *action;
  /**
   * Amount
   */
  const char *amount;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Created at (unix seconds)
   */
  int64_t created_at;
  /**
   * Fund name
   */
  const char *fund_name;
  /**
   * Order id
   */
  int64_t id;
  /**
   * Message
   */
  const char *msg;
  /**
   * Status
   */
  int32_t status;
  /**
   * Units
   */
  const char *units;
} lb_fund_order_submit_response_t;

/**
 * The result of validating a fund order.
 */
typedef struct lb_fund_order_validation_t {
  /**
   * Auth token to carry into submit
   */
  const char *auth_token;
  /**
   * Risk-assessment eval address
   */
  const char *eval_address;
  /**
   * Fund risk level
   */
  int32_t fund_risk_level;
  /**
   * Message
   */
  const char *msg;
  /**
   * User PI status
   */
  int32_t user_pi;
  /**
   * User risk level
   */
  int32_t user_risk_level;
} lb_fund_order_validation_t;

/**
 * A fund's detailed performance figures.
 */
typedef struct lb_fund_performance_t {
  /**
   * Annualized return (5y)
   */
  const char *annualized_return_five;
  /**
   * Annualized return (1y)
   */
  const char *annualized_return_one;
  /**
   * Annualized return (10y)
   */
  const char *annualized_return_ten;
  /**
   * Annualized return (3y)
   */
  const char *annualized_return_three;
  /**
   * Annualized return (2y)
   */
  const char *annualized_return_two;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Fund name
   */
  const char *fund_name;
  /**
   * Rank (5y)
   */
  int32_t performance_rank_five_years;
  /**
   * Rank (1d)
   */
  int32_t performance_rank_one_day;
  /**
   * Rank (1m)
   */
  int32_t performance_rank_one_month;
  /**
   * Rank (1w)
   */
  int32_t performance_rank_one_week;
  /**
   * Rank (1y)
   */
  int32_t performance_rank_one_year;
  /**
   * Rank (6m)
   */
  int32_t performance_rank_six_months;
  /**
   * Rank (10y)
   */
  int32_t performance_rank_ten_years;
  /**
   * Rank (3m)
   */
  int32_t performance_rank_three_months;
  /**
   * Rank (3y)
   */
  int32_t performance_rank_three_years;
  /**
   * Rank (2y)
   */
  int32_t performance_rank_two_years;
  /**
   * Rank (ytd)
   */
  int32_t performance_rank_ytd;
  /**
   * Return (5y)
   */
  const char *performance_return_five_years;
  /**
   * Return (1d)
   */
  const char *performance_return_one_day;
  /**
   * Return (1m)
   */
  const char *performance_return_one_month;
  /**
   * Return (1w)
   */
  const char *performance_return_one_week;
  /**
   * Return (1y)
   */
  const char *performance_return_one_year;
  /**
   * Return (6m)
   */
  const char *performance_return_six_months;
  /**
   * Return (10y)
   */
  const char *performance_return_ten_years;
  /**
   * Return (3m)
   */
  const char *performance_return_three_months;
  /**
   * Return (3y)
   */
  const char *performance_return_three_years;
  /**
   * Return (2y)
   */
  const char *performance_return_two_years;
  /**
   * Return (ytd)
   */
  const char *performance_return_ytd;
  /**
   * Total peers (5y)
   */
  int32_t performance_total_five_years;
  /**
   * Total peers (1d)
   */
  int32_t performance_total_one_day;
  /**
   * Total peers (1m)
   */
  int32_t performance_total_one_month;
  /**
   * Total peers (1w)
   */
  int32_t performance_total_one_week;
  /**
   * Total peers (1y)
   */
  int32_t performance_total_one_year;
  /**
   * Total peers (6m)
   */
  int32_t performance_total_six_months;
  /**
   * Total peers (10y)
   */
  int32_t performance_total_ten_years;
  /**
   * Total peers (3m)
   */
  int32_t performance_total_three_months;
  /**
   * Total peers (3y)
   */
  int32_t performance_total_three_years;
  /**
   * Total peers (2y)
   */
  int32_t performance_total_two_years;
  /**
   * Total peers (ytd)
   */
  int32_t performance_total_ytd;
  /**
   * Seven days annualized
   */
  const char *seven_days_annualized;
  /**
   * Ten thousand price
   */
  const char *ten_thousand_price;
  /**
   * Update time (unix seconds)
   */
  int64_t update_time;
} lb_fund_performance_t;

/**
 * Fund performance comparison.
 */
typedef struct lb_fund_performance_comparison_t {
  /**
   * Contrast performance series
   */
  const struct lb_fund_named_contrast_t *contrast_performances;
  /**
   * Number of contrast performance series
   */
  uintptr_t num_contrast_performances;
  /**
   * Fund performances (JSON strings)
   */
  const char *const *fund_performances;
  /**
   * Number of fund performances
   */
  uintptr_t num_fund_performances;
} lb_fund_performance_comparison_t;

/**
 * A recent performance point used by the hot-fund list.
 */
typedef struct lb_fund_performance_point_t {
  /**
   * Date
   */
  const char *date;
  /**
   * Last done value
   */
  const char *last_done;
} lb_fund_performance_point_t;

/**
 * Detail values of a single fund position.
 */
typedef struct lb_fund_position_detail_values_t {
  /**
   * Amount
   */
  const char *amount;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Holding cost
   */
  const char *holding_cost;
  /**
   * Holding profit
   */
  const char *holding_profit;
  /**
   * Holding profit rate
   */
  const char *holding_profit_rate;
  /**
   * Holding units
   */
  const char *holding_units;
  /**
   * Holding value
   */
  const char *holding_value;
  /**
   * Pending buy value
   */
  const char *pending_buy_value;
  /**
   * Pending sell value
   */
  const char *pending_sell_value;
  /**
   * Accumulated profit (to date)
   */
  const char *profit_amount_accum_td;
  /**
   * Accumulated profit rate (to date)
   */
  const char *profit_amount_accum_td_rate;
  /**
   * Recent profit
   */
  const char *recent_profit;
  /**
   * Recent trading day (unix seconds)
   */
  int64_t recent_tradingday;
  /**
   * Recent unit value
   */
  const char *recent_unit_value;
  /**
   * Sold pending-confirm units
   */
  const char *sold_pending_confirm_units;
} lb_fund_position_detail_values_t;

/**
 * A fund unit-value point (position view).
 */
typedef struct lb_fund_unit_value_t {
  /**
   * Date (unix seconds)
   */
  int64_t date;
  /**
   * Day increase rate
   */
  const char *day_increase_rate;
  /**
   * Total value
   */
  const char *total_value;
  /**
   * Unit value
   */
  const char *unit_value;
} lb_fund_unit_value_t;

/**
 * Detail of a single fund position.
 */
typedef struct lb_fund_position_detail_t {
  /**
   * Detail values
   */
  const struct lb_fund_position_detail_values_t *detail_values;
  /**
   * Accumulated profit series
   */
  const struct lb_fund_dated_value_t *sum_profit;
  /**
   * Number of accumulated-profit points
   */
  uintptr_t num_sum_profit;
  /**
   * Unit value series
   */
  const struct lb_fund_unit_value_t *ut_value;
  /**
   * Number of unit-value points
   */
  uintptr_t num_ut_value;
} lb_fund_position_detail_t;

/**
 * A single fund position held by the user.
 */
typedef struct lb_fund_position_item_t {
  /**
   * Holding amount
   */
  const char *amount;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Frozen units
   */
  const char *freeze_units;
  /**
   * Holding profit
   */
  const char *holding_profit;
  /**
   * Holding units
   */
  const char *holding_units;
  /**
   * Fund name
   */
  const char *name;
  /**
   * Recent profit
   */
  const char *recent_profit;
  /**
   * Recent trading day (unix seconds)
   */
  int64_t recent_trading_day;
  /**
   * Accumulated recent profit
   */
  const char *sum_recent_profit;
} lb_fund_position_item_t;

/**
 * A held-fund net-value point (position view).
 */
typedef struct lb_fund_position_nav_t {
  /**
   * Net value change
   */
  const char *change;
  /**
   * Net value change percent
   */
  const char *change_percent;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Fund name
   */
  const char *counter_name;
  /**
   * Last update time (unix seconds)
   */
  int64_t last_update_time;
  /**
   * Net value
   */
  const char *value;
} lb_fund_position_nav_t;

/**
 * Performance figures for a held fund.
 */
typedef struct lb_fund_position_performance_t {
  /**
   * Annualized return (5y)
   */
  const char *annualized_return_five;
  /**
   * Annualized return (1y)
   */
  const char *annualized_return_one;
  /**
   * Annualized return (10y)
   */
  const char *annualized_return_ten;
  /**
   * Annualized return (3y)
   */
  const char *annualized_return_three;
  /**
   * Annualized return (2y)
   */
  const char *annualized_return_two;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Fund name
   */
  const char *fund_name;
  /**
   * Return (5y)
   */
  const char *performance_return_five_years;
  /**
   * Return (1d)
   */
  const char *performance_return_one_day;
  /**
   * Return (1m)
   */
  const char *performance_return_one_month;
  /**
   * Return (1w)
   */
  const char *performance_return_one_week;
  /**
   * Return (1y)
   */
  const char *performance_return_one_year;
  /**
   * Return (6m)
   */
  const char *performance_return_six_months;
  /**
   * Return (10y)
   */
  const char *performance_return_ten_years;
  /**
   * Return (3m)
   */
  const char *performance_return_three_months;
  /**
   * Return (3y)
   */
  const char *performance_return_three_years;
  /**
   * Return (2y)
   */
  const char *performance_return_two_years;
  /**
   * Return (ytd)
   */
  const char *performance_return_ytd;
  /**
   * Update time (unix seconds)
   */
  int64_t update_time;
} lb_fund_position_performance_t;

/**
 * The user's cumulative profit for a held fund.
 */
typedef struct lb_fund_position_profits_t {
  /**
   * Currency
   */
  const char *currency;
  /**
   * Profit series
   */
  const struct lb_fund_dated_value_t *history_value;
  /**
   * Number of profit points
   */
  uintptr_t num_history_value;
  /**
   * Last update time (unix seconds)
   */
  int64_t last_update_time;
  /**
   * Total profit
   */
  const char *sum_profit;
} lb_fund_position_profits_t;

/**
 * The user's fund positions overview.
 */
typedef struct lb_fund_positions_t {
  /**
   * Account channel
   */
  const char *account_channel;
  /**
   * Position entries
   */
  const struct lb_fund_position_item_t *list;
  /**
   * Number of position entries
   */
  uintptr_t num_list;
  /**
   * Pending buy orders amount
   */
  const char *pending_buy_orders;
  /**
   * Recent trading day (unix seconds)
   */
  int64_t recent_trading_day;
  /**
   * Sold pending credit orders amount
   */
  const char *sold_pending_credit_orders;
} lb_fund_positions_t;

/**
 * A fund quarterly return entry.
 */
typedef struct lb_fund_quarterly_return_t {
  /**
   * Change percent
   */
  const char *change_percent;
  /**
   * Quarter
   */
  int32_t quarter;
  /**
   * Year
   */
  int32_t year;
} lb_fund_quarterly_return_t;

/**
 * A stock held by the fund (reverse lookup).
 */
typedef struct lb_fund_stock_holding_t {
  /**
   * Stock code
   */
  const char *code;
  /**
   * Stock counter id
   */
  const char *counter_id;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Stock name
   */
  const char *name;
  /**
   * Position ratio
   */
  const char *position_ratio;
  /**
   * Report date
   */
  const char *report_date;
} lb_fund_stock_holding_t;

/**
 * A fund transaction / cash-flow record.
 */
typedef struct lb_fund_transaction_t {
  /**
   * Amount
   */
  const char *amount;
  /**
   * Category
   */
  const char *category;
  /**
   * Created at (unix seconds)
   */
  int64_t created_at;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Description
   */
  const char *description;
  /**
   * Detail created at (unix seconds)
   */
  int64_t detail_created_at;
  /**
   * Detail type
   */
  const char *detail_type;
  /**
   * Done at (unix seconds)
   */
  int64_t done_at;
  /**
   * Quantity description
   */
  const char *quantity_description;
  /**
   * Redirect page
   */
  const char *redirect_page;
  /**
   * Redirect page (v2)
   */
  const char *redirect_page_v2;
  /**
   * Reference number
   */
  const char *ref_no;
  /**
   * Stock quantity
   */
  const char *stock_quantity;
  /**
   * Transaction type
   */
  const char *tx_type;
  /**
   * Type name
   */
  const char *type_name;
} lb_fund_transaction_t;

/**
 * A benchmark contrast series in a fund trend chart.
 */
typedef struct lb_fund_trend_contrast_t {
  /**
   * Benchmark name
   */
  const char *benchmark_name;
  /**
   * Performance points (JSON strings)
   */
  const char *const *performances;
  /**
   * Number of performance points
   */
  uintptr_t num_performances;
} lb_fund_trend_contrast_t;

/**
 * Fund trend chart.
 */
typedef struct lb_fund_trend_t {
  /**
   * Actual period
   */
  int32_t actual_period;
  /**
   * Available periods
   */
  const int32_t *available_periods;
  /**
   * Number of available periods
   */
  uintptr_t num_available_periods;
  /**
   * Category average performances (JSON strings)
   */
  const char *const *category_average_performances;
  /**
   * Number of category average performances
   */
  uintptr_t num_category_average_performances;
  /**
   * Benchmark contrast performances, or null if unavailable
   */
  const struct lb_fund_trend_contrast_t *contrast_performances;
  /**
   * Fund performances (JSON strings)
   */
  const char *const *fund_performances;
  /**
   * Number of fund performances
   */
  uintptr_t num_fund_performances;
} lb_fund_trend_t;

/**
 * A hot-selling fund entry.
 */
typedef struct lb_hot_fund_t {
  /**
   * Asset class
   */
  int32_t asset_class;
  /**
   * Asset class name
   */
  const char *asset_class_name;
  /**
   * Fund counter id
   */
  const char *counter_id;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Earning rate
   */
  const char *earning_rate;
  /**
   * Recent performance points
   */
  const struct lb_fund_performance_point_t *fund_performances;
  /**
   * Number of recent performance points
   */
  uintptr_t num_fund_performances;
  /**
   * Fund name
   */
  const char *name;
  /**
   * Minimum purchase amount
   */
  const char *purchase_amount;
  /**
   * Recommendation text
   */
  const char *recommendation_text;
  /**
   * Risk level
   */
  int32_t risk_level;
  /**
   * Risk level name
   */
  const char *risk_level_name;
  /**
   * Time interval of the earning rate
   */
  const char *time_interval;
} lb_hot_fund_t;

/**
 * Options for estimate maximum purchase quantity
 */
typedef struct lb_estimate_max_purchase_quantity_response_t {
  /**
   * Cash available quantity
   */
  const struct lb_decimal_t *cash_max_qty;
  /**
   * Margin available quantity
   */
  const struct lb_decimal_t *margin_max_qty;
} lb_estimate_max_purchase_quantity_response_t;

/**
 * Response for estimating a multi-leg option combination's tradable quantity
 * and margin impact
 */
typedef struct lb_estimate_multileg_available_quantity_response_t {
  /**
   * Maximum number of combinations the account can open. The server returns
   * `i64::MAX` (9223372036854775807) when the legs do not form the given
   * strategy; treat that as no usable estimate
   */
  const struct lb_decimal_t *max_open_qty;
  /**
   * Funds required per combination unit: the net debit at current market
   * prices for debit (premium-paying) combinations, or the margin
   * requirement for credit / short combinations
   */
  const struct lb_decimal_t *unit_margin;
  /**
   * Change of the initial margin after placing `submitted_quantity`
   * combinations (after minus before); `0` for debit combinations, which
   * consume cash instead
   */
  const struct lb_decimal_t *initial_margin_change;
  /**
   * Change of the maintenance margin after placing `submitted_quantity`
   * combinations (after minus before); `0` for debit combinations, which
   * consume cash instead
   */
  const struct lb_decimal_t *maintenance_margin_change;
} lb_estimate_multileg_available_quantity_response_t;

/**
 * Security calc index response
 */
typedef struct lb_security_calc_index_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Latest price
   */
  const struct lb_decimal_t *last_done;
  /**
   * Change value
   */
  const struct lb_decimal_t *change_value;
  /**
   * Change ratio
   */
  const struct lb_decimal_t *change_rate;
  /**
   * Volume
   */
  const int64_t *volume;
  /**
   * Turnover
   */
  const struct lb_decimal_t *turnover;
  /**
   * Year-to-date change ratio
   */
  const struct lb_decimal_t *ytd_change_rate;
  /**
   * Turnover rate
   */
  const struct lb_decimal_t *turnover_rate;
  /**
   * Total market value
   */
  const struct lb_decimal_t *total_market_value;
  /**
   * Capital flow
   */
  const struct lb_decimal_t *capital_flow;
  /**
   * Amplitude
   */
  const struct lb_decimal_t *amplitude;
  /**
   * Volume ratio
   */
  const struct lb_decimal_t *volume_ratio;
  /**
   * PE (TTM)
   */
  const struct lb_decimal_t *pe_ttm_ratio;
  /**
   * PB
   */
  const struct lb_decimal_t *pb_ratio;
  /**
   * Dividend ratio (TTM)
   */
  const struct lb_decimal_t *dividend_ratio_ttm;
  /**
   * Five days change ratio
   */
  const struct lb_decimal_t *five_day_change_rate;
  /**
   * Ten days change ratio
   */
  const struct lb_decimal_t *ten_day_change_rate;
  /**
   * Half year change ratio
   */
  const struct lb_decimal_t *half_year_change_rate;
  /**
   * Five minutes change ratio
   */
  const struct lb_decimal_t *five_minutes_change_rate;
  /**
   * Expiry date
   */
  const struct lb_date_t *expiry_date;
  /**
   * Strike price
   */
  const struct lb_decimal_t *strike_price;
  /**
   * Upper bound price
   */
  const struct lb_decimal_t *upper_strike_price;
  /**
   * Lower bound price
   */
  const struct lb_decimal_t *lower_strike_price;
  /**
   * Outstanding quantity
   */
  const int64_t *outstanding_qty;
  /**
   * Outstanding ratio
   */
  const struct lb_decimal_t *outstanding_ratio;
  /**
   * Premium
   */
  const struct lb_decimal_t *premium;
  /**
   * In/out of the bound
   */
  const struct lb_decimal_t *itm_otm;
  /**
   * Implied volatility
   */
  const struct lb_decimal_t *implied_volatility;
  /**
   * Warrant delta
   */
  const struct lb_decimal_t *warrant_delta;
  /**
   * Call price
   */
  const struct lb_decimal_t *call_price;
  /**
   * Price interval from the call price
   */
  const struct lb_decimal_t *to_call_price;
  /**
   * Effective leverage
   */
  const struct lb_decimal_t *effective_leverage;
  /**
   * Leverage ratio
   */
  const struct lb_decimal_t *leverage_ratio;
  /**
   * Conversion ratio
   */
  const struct lb_decimal_t *conversion_ratio;
  /**
   * Breakeven point
   */
  const struct lb_decimal_t *balance_point;
  /**
   * Open interest
   */
  const int64_t *open_interest;
  /**
   * Delta. Measures the expected change in option price for a $1 move in the
   * underlying asset price.
   */
  const struct lb_decimal_t *delta;
  /**
   * Gamma. Measures the expected change in Delta for a $1 move in the
   * underlying asset price.
   */
  const struct lb_decimal_t *gamma;
  /**
   * Theta. Measures the expected change in option price as one day passes;
   * the raw value has been divided by 365 to convert to a daily value,
   * representing the impact of one day's time decay on the option price.
   */
  const struct lb_decimal_t *theta;
  /**
   * Vega. Measures the expected change in option price when implied
   * volatility (IV) moves by 1 (i.e. 100%); divide the raw value by 100 to
   * get the expected price change per 1% move in IV.
   */
  const struct lb_decimal_t *vega;
  /**
   * Rho. Measures the expected change in option price when the risk-free
   * interest rate moves by 1 (i.e. 100%); divide the raw value by 100 to get
   * the expected price change per 1% move in the interest rate.
   */
  const struct lb_decimal_t *rho;
} lb_security_calc_index_t;

/**
 * Warrant info
 */
typedef struct lb_warrant_info_t {
  /**
   * Security code
   */
  const char *symbol;
  /**
   * Warrant type
   */
  enum lb_warrant_type_t warrant_type;
  /**
   * Security name
   */
  const char *name;
  /**
   * Latest price
   */
  const struct lb_decimal_t *last_done;
  /**
   * Quote change rate
   */
  const struct lb_decimal_t *change_rate;
  /**
   * Quote change
   */
  const struct lb_decimal_t *change_value;
  /**
   * Volume
   */
  int64_t volume;
  /**
   * Turnover
   */
  const struct lb_decimal_t *turnover;
  /**
   * Expiry date
   */
  const struct lb_date_t *expiry_date;
  /**
   * Strike price
   */
  const struct lb_decimal_t *strike_price;
  /**
   * Upper strike price
   */
  const struct lb_decimal_t *upper_strike_price;
  /**
   * Lower strike price
   */
  const struct lb_decimal_t *lower_strike_price;
  /**
   * Outstanding quantity
   */
  int64_t outstanding_qty;
  /**
   * Outstanding ratio
   */
  const struct lb_decimal_t *outstanding_ratio;
  /**
   * Premium
   */
  const struct lb_decimal_t *premium;
  /**
   * In/out of the bound
   */
  const struct lb_decimal_t *itm_otm;
  /**
   * Implied volatility
   */
  const struct lb_decimal_t *implied_volatility;
  /**
   * Delta
   */
  const struct lb_decimal_t *delta;
  /**
   * Call price
   */
  const struct lb_decimal_t *call_price;
  /**
   * Price interval from the call price
   */
  const struct lb_decimal_t *to_call_price;
  /**
   * Effective leverage
   */
  const struct lb_decimal_t *effective_leverage;
  /**
   * Leverage ratio
   */
  const struct lb_decimal_t *leverage_ratio;
  /**
   * Conversion ratio
   */
  const struct lb_decimal_t *conversion_ratio;
  /**
   * Breakeven point
   */
  const struct lb_decimal_t *balance_point;
  /**
   * Status
   */
  enum lb_warrant_status_t status;
} lb_warrant_info_t;

/**
 * Quote package detail
 */
typedef struct lb_quote_package_detail_t {
  /**
   * Key
   */
  const char *key;
  /**
   * Name
   */
  const char *name;
  /**
   * Description
   */
  const char *description;
  /**
   * Start at
   */
  int64_t start_at;
  /**
   * End at
   */
  int64_t end_at;
} lb_quote_package_detail_t;

/**
 * Market temperature
 */
typedef struct lb_market_temperature_t {
  /**
   * Temperature value
   */
  int32_t temperature;
  /**
   * Temperature description
   */
  const char *description;
  /**
   * Market valuation
   */
  int32_t valuation;
  /**
   * Market sentiment
   */
  int32_t sentiment;
  /**
   * Time
   */
  int64_t timestamp;
} lb_market_temperature_t;

/**
 * Historical market temperature response
 */
typedef struct lb_history_market_temperature_response_t {
  /**
   * Granularity
   */
  enum lb_granularity_t granularity;
  /**
   * Records
   */
  const struct lb_market_temperature_t *records;
  /**
   * Number of records
   */
  uintptr_t num_records;
} lb_history_market_temperature_response_t;

/**
 * Filing item
 */
typedef struct lb_filing_item_t {
  /**
   * Filing ID
   */
  const char *id;
  /**
   * Title
   */
  const char *title;
  /**
   * Description
   */
  const char *description;
  /**
   * File name
   */
  const char *file_name;
  /**
   * File URLs
   */
  const char *const *file_urls;
  /**
   * Number of file URLs
   */
  uintptr_t num_file_urls;
  /**
   * Published time (Unix timestamp)
   */
  int64_t published_at;
} lb_filing_item_t;

/**
 * Topic author
 */
typedef struct lb_topic_author_t {
  /**
   * Member ID
   */
  const char *member_id;
  /**
   * Display name
   */
  const char *name;
  /**
   * Avatar URL
   */
  const char *avatar;
} lb_topic_author_t;

/**
 * Topic image
 */
typedef struct lb_topic_image_t {
  /**
   * Original image URL
   */
  const char *url;
  /**
   * Small thumbnail URL
   */
  const char *sm;
  /**
   * Large image URL
   */
  const char *lg;
} lb_topic_image_t;

/**
 * My topic item (topic created by the current authenticated user)
 */
typedef struct lb_owned_topic_t {
  /**
   * Topic ID
   */
  const char *id;
  /**
   * Title
   */
  const char *title;
  /**
   * Plain text excerpt
   */
  const char *description;
  /**
   * Markdown body
   */
  const char *body;
  /**
   * Author
   */
  struct lb_topic_author_t author;
  /**
   * Related stock tickers
   */
  const char *const *tickers;
  /**
   * Number of tickers
   */
  uintptr_t num_tickers;
  /**
   * Hashtag names
   */
  const char *const *hashtags;
  /**
   * Number of hashtags
   */
  uintptr_t num_hashtags;
  /**
   * Images
   */
  const struct lb_topic_image_t *images;
  /**
   * Number of images
   */
  uintptr_t num_images;
  /**
   * Likes count
   */
  int32_t likes_count;
  /**
   * Comments count
   */
  int32_t comments_count;
  /**
   * Views count
   */
  int32_t views_count;
  /**
   * Shares count
   */
  int32_t shares_count;
  /**
   * Content type: "article" or "post"
   */
  const char *topic_type;
  /**
   * URL to the full topic page
   */
  const char *detail_url;
  /**
   * Created time (Unix timestamp)
   */
  int64_t created_at;
  /**
   * Updated time (Unix timestamp)
   */
  int64_t updated_at;
} lb_owned_topic_t;

/**
 * Topic item
 */
typedef struct lb_topic_item_t {
  /**
   * Topic ID
   */
  const char *id;
  /**
   * Title
   */
  const char *title;
  /**
   * Description
   */
  const char *description;
  /**
   * URL
   */
  const char *url;
  /**
   * Published time (Unix timestamp)
   */
  int64_t published_at;
  /**
   * Comments count
   */
  int32_t comments_count;
  /**
   * Likes count
   */
  int32_t likes_count;
  /**
   * Shares count
   */
  int32_t shares_count;
} lb_topic_item_t;

/**
 * News item
 */
typedef struct lb_news_item_t {
  /**
   * News ID
   */
  const char *id;
  /**
   * Title
   */
  const char *title;
  /**
   * Description
   */
  const char *description;
  /**
   * URL
   */
  const char *url;
  /**
   * Published time (Unix timestamp)
   */
  int64_t published_at;
  /**
   * Comments count
   */
  int32_t comments_count;
  /**
   * Likes count
   */
  int32_t likes_count;
  /**
   * Shares count
   */
  int32_t shares_count;
} lb_news_item_t;

/**
 * Market trading time item describing the current status of a single market.
 */
typedef struct lb_market_time_item_t {
  /**
   * Market identifier.
   */
  enum lb_market_t market;
  /**
   * Current market trade status code. See the market status definition for
   * the complete code table.
   */
  int32_t trade_status;
  /**
   * Timestamp of the current trade status as an ISO-8601 string.
   */
  const char *timestamp;
  /**
   * Delayed market trade status code.
   */
  int32_t delay_trade_status;
  /**
   * Timestamp of the delayed trade status as an ISO-8601 string.
   */
  const char *delay_timestamp;
  /**
   * Sub-status code for the current trade status.
   */
  int32_t sub_status;
  /**
   * Sub-status code for the delayed trade status.
   */
  int32_t delay_sub_status;
} lb_market_time_item_t;

/**
 * Response containing the trading status for all markets.
 */
typedef struct lb_market_status_response_t {
  /**
   * Pointer to array of market time items.
   */
  const struct lb_market_time_item_t *market_time;
  /**
   * Number of elements in the array.
   */
  uintptr_t num_market_time;
} lb_market_status_response_t;

/**
 * A single broker entry in a broker holding top list.
 */
typedef struct lb_broker_holding_entry_t {
  /**
   * Name of the broker.
   */
  const char *name;
  /**
   * Participant number identifying the broker.
   */
  const char *parti_number;
  /**
   * Change value as a decimal string.
   */
  const char *chg;
  /**
   * Whether this broker is marked as a strong holder.
   */
  bool strong;
} lb_broker_holding_entry_t;

/**
 * Top broker holdings for a security, split into top buyers and top sellers.
 */
typedef struct lb_broker_holding_top_t {
  /**
   * Pointer to array of top-buying broker entries.
   */
  const struct lb_broker_holding_entry_t *buy;
  /**
   * Number of elements in the buy array.
   */
  uintptr_t num_buy;
  /**
   * Pointer to array of top-selling broker entries.
   */
  const struct lb_broker_holding_entry_t *sell;
  /**
   * Number of elements in the sell array.
   */
  uintptr_t num_sell;
  /**
   * Timestamp of the last update as an ISO-8601 string.
   */
  const char *updated_at;
} lb_broker_holding_top_t;

/**
 * A set of holding change values over multiple time windows.
 */
typedef struct lb_broker_holding_changes_t {
  /**
   * Current value as a decimal string.
   */
  const char *value;
  /**
   * Change over 1 day as a decimal string.
   */
  const char *chg_1;
  /**
   * Change over 5 days as a decimal string.
   */
  const char *chg_5;
  /**
   * Change over 20 days as a decimal string.
   */
  const char *chg_20;
  /**
   * Change over 60 days as a decimal string.
   */
  const char *chg_60;
} lb_broker_holding_changes_t;

/**
 * Detailed holding information for a single broker in the broker holding
 * detail list.
 */
typedef struct lb_broker_holding_detail_item_t {
  /**
   * Name of the broker.
   */
  const char *name;
  /**
   * Participant number identifying the broker.
   */
  const char *parti_number;
  /**
   * Holding ratio and its changes over multiple time windows.
   */
  struct lb_broker_holding_changes_t ratio;
  /**
   * Absolute share count and its changes over multiple time windows.
   */
  struct lb_broker_holding_changes_t shares;
  /**
   * Whether this broker is marked as a strong holder.
   */
  bool strong;
} lb_broker_holding_detail_item_t;

/**
 * Full broker holding detail response for a security.
 */
typedef struct lb_broker_holding_detail_t {
  /**
   * Pointer to array of broker holding detail items.
   */
  const struct lb_broker_holding_detail_item_t *list;
  /**
   * Number of elements in the array.
   */
  uintptr_t num_list;
  /**
   * Timestamp of the last update as an ISO-8601 string.
   */
  const char *updated_at;
} lb_broker_holding_detail_t;

/**
 * A single day's broker holding record.
 */
typedef struct lb_broker_holding_daily_item_t {
  /**
   * Date of the record as a string (e.g. `"2024-01-15"`).
   */
  const char *date;
  /**
   * Total shares held by the broker on this date as a decimal string.
   */
  const char *holding;
  /**
   * Holding ratio as a decimal string.
   */
  const char *ratio;
  /**
   * Day-over-day change in holdings as a decimal string.
   */
  const char *chg;
} lb_broker_holding_daily_item_t;

/**
 * Historical daily broker holding records for a security.
 */
typedef struct lb_broker_holding_daily_history_t {
  /**
   * Pointer to array of daily broker holding items.
   */
  const struct lb_broker_holding_daily_item_t *list;
  /**
   * Number of elements in the array.
   */
  uintptr_t num_list;
} lb_broker_holding_daily_history_t;

/**
 * A single candlestick data point for the A/H share premium.
 */
typedef struct lb_ah_premium_kline_t {
  /**
   * A-share price as a decimal string.
   */
  const char *aprice;
  /**
   * A-share previous close price as a decimal string.
   */
  const char *apreclose;
  /**
   * H-share price as a decimal string.
   */
  const char *hprice;
  /**
   * H-share previous close price as a decimal string.
   */
  const char *hpreclose;
  /**
   * CNY/HKD currency exchange rate as a decimal string.
   */
  const char *currency_rate;
  /**
   * A/H premium rate as a decimal string.
   */
  const char *ahpremium_rate;
  /**
   * Price spread between A-share and H-share as a decimal string.
   */
  const char *price_spread;
  /**
   * Unix timestamp (seconds) of this data point.
   */
  int64_t timestamp;
} lb_ah_premium_kline_t;

/**
 * Historical A/H premium kline data.
 */
typedef struct lb_ah_premium_klines_t {
  /**
   * Pointer to array of A/H premium kline data points.
   */
  const struct lb_ah_premium_kline_t *klines;
  /**
   * Number of elements in the array.
   */
  uintptr_t num_klines;
} lb_ah_premium_klines_t;

/**
 * Intraday A/H premium data for the current trading session.
 */
typedef struct lb_ah_premium_intraday_t {
  /**
   * Pointer to array of intraday A/H premium kline data points.
   */
  const struct lb_ah_premium_kline_t *klines;
  /**
   * Number of elements in the array.
   */
  uintptr_t num_klines;
} lb_ah_premium_intraday_t;

/**
 * Trade volume breakdown at a single price level.
 */
typedef struct lb_trade_price_level_t {
  /**
   * Total buy-side trade amount at this price level as a decimal string.
   */
  const char *buy_amount;
  /**
   * Total neutral (unknown direction) trade amount at this price level as a
   * decimal string.
   */
  const char *neutral_amount;
  /**
   * Price of this level as a decimal string.
   */
  const char *price;
  /**
   * Total sell-side trade amount at this price level as a decimal string.
   */
  const char *sell_amount;
} lb_trade_price_level_t;

/**
 * Aggregated trade statistics for a security over a period.
 */
typedef struct lb_trade_statistics_t {
  /**
   * Volume-weighted average price as a decimal string.
   */
  const char *avgprice;
  /**
   * Total buy-side trade amount as a decimal string.
   */
  const char *buy;
  /**
   * Total neutral (unknown direction) trade amount as a decimal string.
   */
  const char *neutral;
  /**
   * Previous close price as a decimal string.
   */
  const char *preclose;
  /**
   * Total sell-side trade amount as a decimal string.
   */
  const char *sell;
  /**
   * Timestamp of the statistics snapshot as an ISO-8601 string.
   */
  const char *timestamp;
  /**
   * Total traded amount (buy + sell + neutral) as a decimal string.
   */
  const char *total_amount;
  /**
   * Pointer to array of trade date strings (e.g. `"2024-01-15"`).
   */
  const char *const *trade_date;
  /**
   * Number of elements in the trade_date array.
   */
  uintptr_t num_trade_date;
  /**
   * Total number of individual trades as a decimal string.
   */
  const char *trades_count;
} lb_trade_statistics_t;

/**
 * Full trade statistics response combining aggregate stats and per-price-level
 * breakdown.
 */
typedef struct lb_trade_stats_response_t {
  /**
   * Aggregated trade statistics for the security.
   */
  struct lb_trade_statistics_t statistics;
  /**
   * Pointer to array of per-price-level trade breakdowns.
   */
  const struct lb_trade_price_level_t *trades;
  /**
   * Number of elements in the trades array.
   */
  uintptr_t num_trades;
} lb_trade_stats_response_t;

/**
 * A single market anomaly alert item.
 */
typedef struct lb_anomaly_item_t {
  /**
   * Security symbol (e.g. `"700.HK"`).
   */
  const char *symbol;
  /**
   * Security name string.
   */
  const char *name;
  /**
   * Name of the anomaly alert type.
   */
  const char *alert_name;
  /**
   * Unix timestamp (seconds) when the alert was triggered.
   */
  int64_t alert_time;
  /**
   * Pointer to array of change value strings describing the anomaly.
   */
  const char *const *change_values;
  /**
   * Number of elements in the change_values array.
   */
  uintptr_t num_change_values;
  /**
   * Sentiment/emotion indicator for the anomaly (positive/negative
   * direction).
   */
  int32_t emotion;
} lb_anomaly_item_t;

/**
 * Response containing a list of market anomaly alerts.
 */
typedef struct lb_anomaly_response_t {
  /**
   * Whether all anomaly alerts are turned off.
   */
  bool all_off;
  /**
   * Pointer to array of anomaly alert items.
   */
  const struct lb_anomaly_item_t *changes;
  /**
   * Number of elements in the changes array.
   */
  uintptr_t num_changes;
} lb_anomaly_response_t;

/**
 * A constituent stock within an index.
 */
typedef struct lb_constituent_stock_t {
  /**
   * Security symbol (e.g. `"700.HK"`).
   */
  const char *symbol;
  /**
   * Security name string.
   */
  const char *name;
  /**
   * Latest traded price as a decimal string.
   */
  const char *last_done;
  /**
   * Previous close price as a decimal string.
   */
  const char *prev_close;
  /**
   * Net capital inflow for the stock as a decimal string.
   */
  const char *inflow;
  /**
   * Outstanding balance (remaining sell-side liquidity) as a decimal string.
   */
  const char *balance;
  /**
   * Total traded amount for the session as a decimal string.
   */
  const char *amount;
  /**
   * Total issued shares as a decimal string.
   */
  const char *total_shares;
  /**
   * Pointer to array of tag strings associated with the stock.
   */
  const char *const *tags;
  /**
   * Number of elements in the tags array.
   */
  uintptr_t num_tags;
  /**
   * Brief introductory description of the stock.
   */
  const char *intro;
  /**
   * Market identifier string (e.g. `"HK"`, `"US"`).
   */
  const char *market;
  /**
   * Number of circulating (publicly tradeable) shares as a decimal string.
   */
  const char *circulating_shares;
  /**
   * Whether the quote data for this stock is delayed.
   */
  bool delay;
  /**
   * Price change (from previous close) as a decimal string.
   */
  const char *chg;
  /**
   * Current trade status code for the stock.
   */
  int32_t trade_status;
} lb_constituent_stock_t;

/**
 * Index constituent data including breadth statistics and the list of member
 * stocks.
 */
typedef struct lb_index_constituents_t {
  /**
   * Number of constituent stocks that declined in this session.
   */
  int32_t fall_num;
  /**
   * Number of constituent stocks that were unchanged in this session.
   */
  int32_t flat_num;
  /**
   * Number of constituent stocks that advanced in this session.
   */
  int32_t rise_num;
  /**
   * Pointer to array of constituent stock data.
   */
  const struct lb_constituent_stock_t *stocks;
  /**
   * Number of elements in the stocks array.
   */
  uintptr_t num_stocks;
} lb_index_constituents_t;

/**
 * A single dividend event for a security (C-facing FFI type).
 */
typedef struct lb_dividend_item_t {
  /**
   * Security symbol (e.g. `"700.HK"`).
   */
  const char *symbol;
  /**
   * Unique identifier for the dividend event.
   */
  const char *id;
  /**
   * Human-readable description of the dividend.
   */
  const char *desc;
  /**
   * Record date ("YYYY-MM-DD").
   */
  const char *record_date;
  /**
   * Ex-dividend date ("YYYY-MM-DD").
   */
  const char *ex_date;
  /**
   * Payment date ("YYYY-MM-DD").
   */
  const char *payment_date;
} lb_dividend_item_t;

/**
 * List of dividend items for a security (C-facing FFI type).
 */
typedef struct lb_dividend_list_t {
  /**
   * Pointer to the array of dividend items.
   */
  const struct lb_dividend_item_t *list;
  /**
   * Number of items in the array.
   */
  uintptr_t num_list;
} lb_dividend_list_t;

/**
 * Aggregated institutional rating opinion counts over a date range (C-facing
 * FFI type).
 */
typedef struct lb_rating_evaluate_t {
  /**
   * Number of "buy" ratings.
   */
  int32_t buy;
  /**
   * Number of "outperform" ratings.
   */
  int32_t over;
  /**
   * Number of "hold" ratings.
   */
  int32_t hold;
  /**
   * Number of "underperform" ratings.
   */
  int32_t under;
  /**
   * Number of "sell" ratings.
   */
  int32_t sell;
  /**
   * Number of "no opinion" ratings.
   */
  int32_t no_opinion;
  /**
   * Total number of ratings.
   */
  int32_t total;
  /**
   * Start date of the evaluation period ("YYYY-MM-DD").
   */
  const char *start_date;
  /**
   * End date of the evaluation period ("YYYY-MM-DD").
   */
  const char *end_date;
} lb_rating_evaluate_t;

/**
 * Institutional price-target range over a date period (C-facing FFI type).
 */
typedef struct lb_rating_target_t {
  /**
   * Highest analyst price target in the period.
   */
  const char *highest_price;
  /**
   * Lowest analyst price target in the period.
   */
  const char *lowest_price;
  /**
   * Previous closing price at the start of the period.
   */
  const char *prev_close;
  /**
   * Start date of the target period ("YYYY-MM-DD").
   */
  const char *start_date;
  /**
   * End date of the target period ("YYYY-MM-DD").
   */
  const char *end_date;
} lb_rating_target_t;

/**
 * Summary of rating opinion counts on a specific date (C-facing FFI type).
 */
typedef struct lb_rating_summary_evaluate_t {
  /**
   * Number of "buy" ratings.
   */
  int32_t buy;
  /**
   * Date of the rating summary ("YYYY-MM-DD").
   */
  const char *date;
  /**
   * Number of "hold" ratings.
   */
  int32_t hold;
  /**
   * Number of "sell" ratings.
   */
  int32_t sell;
  /**
   * Number of "strong buy" ratings.
   */
  int32_t strong_buy;
  /**
   * Number of "underperform" ratings.
   */
  int32_t under;
} lb_rating_summary_evaluate_t;

/**
 * Latest institutional rating data including evaluate counts, price targets,
 * and industry context (C-facing FFI type).
 */
typedef struct lb_institution_rating_latest_t {
  /**
   * Aggregated opinion counts for the current period.
   */
  struct lb_rating_evaluate_t evaluate;
  /**
   * Consensus price target range for the current period.
   */
  struct lb_rating_target_t target;
  /**
   * Industry identifier.
   */
  int64_t industry_id;
  /**
   * Industry name.
   */
  const char *industry_name;
  /**
   * Rank of the security within its industry by rating.
   */
  int32_t industry_rank;
  /**
   * Total number of securities in the industry.
   */
  int32_t industry_total;
  /**
   * Mean rating score for the industry.
   */
  int32_t industry_mean;
  /**
   * Median rating score for the industry.
   */
  int32_t industry_median;
} lb_institution_rating_latest_t;

/**
 * Summary of the latest institutional rating for a security (C-facing FFI
 * type).
 */
typedef struct lb_institution_rating_summary_t {
  /**
   * Currency symbol used for price targets (e.g. `"HKD"`).
   */
  const char *ccy_symbol;
  /**
   * Price change since the previous rating cycle.
   */
  const char *change;
  /**
   * Aggregated opinion counts on the summary date.
   */
  struct lb_rating_summary_evaluate_t evaluate;
  /**
   * Consensus recommendation.
   */
  enum lb_institution_recommend_t recommend;
  /**
   * Consensus price target value.
   */
  const char *target;
  /**
   * Timestamp of the last update.
   */
  const char *updated_at;
} lb_institution_rating_summary_t;

/**
 * Full institutional rating for a security, combining latest details and a
 * summary (C-facing FFI type).
 */
typedef struct lb_institution_rating_t {
  /**
   * Most recent detailed rating data.
   */
  struct lb_institution_rating_latest_t latest;
  /**
   * High-level summary of the rating.
   */
  struct lb_institution_rating_summary_t summary;
} lb_institution_rating_t;

/**
 * A single data point in the historical evaluate series for institution rating
 * detail (C-facing FFI type).
 */
typedef struct lb_institution_rating_detail_evaluate_item_t {
  /**
   * Number of "buy" ratings on this date.
   */
  int32_t buy;
  /**
   * Date of this evaluate snapshot ("YYYY-MM-DD").
   */
  const char *date;
  /**
   * Number of "hold" ratings on this date.
   */
  int32_t hold;
  /**
   * Number of "sell" ratings on this date.
   */
  int32_t sell;
  /**
   * Number of "strong buy" / "outperform" ratings on this date.
   */
  int32_t strong_buy;
  /**
   * Number of "no opinion" ratings on this date.
   */
  int32_t no_opinion;
  /**
   * Number of "underperform" ratings on this date.
   */
  int32_t under;
} lb_institution_rating_detail_evaluate_item_t;

/**
 * A single data point in the historical price-target series for institution
 * rating detail (C-facing FFI type).
 */
typedef struct lb_institution_rating_detail_target_item_t {
  /**
   * Average analyst price target on this date.
   */
  const char *avg_target;
  /**
   * Date of this target snapshot ("YYYY-MM-DD").
   */
  const char *date;
  /**
   * Maximum analyst price target on this date.
   */
  const char *max_target;
  /**
   * Minimum analyst price target on this date.
   */
  const char *min_target;
  /**
   * Whether the price target was met.
   */
  bool meet;
  /**
   * Actual price on this date.
   */
  const char *price;
  /**
   * Unix timestamp of this data point.
   */
  const char *timestamp;
} lb_institution_rating_detail_target_item_t;

/**
 * Detailed historical institution rating data including evaluate and
 * price-target series (C-facing FFI type).
 */
typedef struct lb_institution_rating_detail_t {
  /**
   * Currency symbol used for price targets (e.g. `"HKD"`).
   */
  const char *ccy_symbol;
  /**
   * Pointer to the array of historical evaluate snapshots.
   */
  const struct lb_institution_rating_detail_evaluate_item_t *evaluate_list;
  /**
   * Number of items in `evaluate_list`.
   */
  uintptr_t num_evaluate_list;
  /**
   * Percentage of price targets that were met (as a string).
   */
  const char *data_percent;
  /**
   * Prediction accuracy rate for price targets (as a string).
   */
  const char *prediction_accuracy;
  /**
   * Timestamp of the last update.
   */
  const char *updated_at;
  /**
   * Pointer to the array of historical price-target snapshots.
   */
  const struct lb_institution_rating_detail_target_item_t *target_list;
  /**
   * Number of items in `target_list`.
   */
  uintptr_t num_target_list;
} lb_institution_rating_detail_t;

/**
 * A single EPS forecast item covering a fiscal period (C-facing FFI type).
 */
typedef struct lb_forecast_eps_item_t {
  /**
   * Median EPS forecast across all contributing institutions.
   */
  const char *forecast_eps_median;
  /**
   * Mean EPS forecast across all contributing institutions.
   */
  const char *forecast_eps_mean;
  /**
   * Lowest individual EPS forecast.
   */
  const char *forecast_eps_lowest;
  /**
   * Highest individual EPS forecast.
   */
  const char *forecast_eps_highest;
  /**
   * Total number of institutions providing an EPS forecast.
   */
  int32_t institution_total;
  /**
   * Number of institutions that revised their forecast upward.
   */
  int32_t institution_up;
  /**
   * Number of institutions that revised their forecast downward.
   */
  int32_t institution_down;
  /**
   * Unix timestamp of the forecast period start date.
   */
  int64_t forecast_start_date;
  /**
   * Unix timestamp of the forecast period end date.
   */
  int64_t forecast_end_date;
} lb_forecast_eps_item_t;

/**
 * Collection of EPS forecast items (C-facing FFI type).
 */
typedef struct lb_forecast_eps_t {
  /**
   * Pointer to the array of EPS forecast items.
   */
  const struct lb_forecast_eps_item_t *items;
  /**
   * Number of items in the array.
   */
  uintptr_t num_items;
} lb_forecast_eps_t;

/**
 * A single (timestamp, value) data point in a valuation time series (C-facing
 * FFI type).
 */
typedef struct lb_valuation_point_t {
  /**
   * Unix timestamp of the data point.
   */
  int64_t timestamp;
  /**
   * Valuation metric value at this timestamp (as a decimal string).
   */
  const char *value;
} lb_valuation_point_t;

/**
 * Historical data for a single valuation metric (e.g. PE, PB) including
 * summary statistics (C-facing FFI type).
 */
typedef struct lb_valuation_metric_data_t {
  /**
   * Description or label of the valuation metric.
   */
  const char *desc;
  /**
   * Upper bound of the fair-value band (not the period maximum; the series
   * can rise above it).
   */
  const char *high;
  /**
   * Lower bound of the fair-value band (not the period minimum; the series
   * can fall below it).
   */
  const char *low;
  /**
   * Median value of the metric over the series.
   */
  const char *median;
  /**
   * Pointer to the array of time-series data points.
   */
  const struct lb_valuation_point_t *list;
  /**
   * Number of data points in `list`.
   */
  uintptr_t num_list;
} lb_valuation_metric_data_t;

/**
 * Set of valuation metric data series for a security (C-facing FFI type).
 */
typedef struct lb_valuation_metrics_data_t {
  /**
   * Price-to-earnings ratio series, or null if unavailable.
   */
  const struct lb_valuation_metric_data_t *pe;
  /**
   * Price-to-book ratio series, or null if unavailable.
   */
  const struct lb_valuation_metric_data_t *pb;
  /**
   * Price-to-sales ratio series, or null if unavailable.
   */
  const struct lb_valuation_metric_data_t *ps;
  /**
   * Dividend yield series, or null if unavailable.
   */
  const struct lb_valuation_metric_data_t *dvd_yld;
} lb_valuation_metrics_data_t;

/**
 * Valuation data container holding all metric series for a security (C-facing
 * FFI type).
 */
typedef struct lb_valuation_data_t {
  /**
   * The set of valuation metric data series (PE, PB, PS, dividend yield).
   */
  struct lb_valuation_metrics_data_t metrics;
} lb_valuation_data_t;

typedef struct lb_valuation_metric_data_t CValuationHistoryMetric;

/**
 * Set of historical valuation metric series (PE, PB, PS) for a security
 * (C-facing FFI type).
 */
typedef struct lb_valuation_history_metrics_t {
  /**
   * Historical price-to-earnings ratio series, or null if unavailable.
   */
  const CValuationHistoryMetric *pe;
  /**
   * Historical price-to-book ratio series, or null if unavailable.
   */
  const CValuationHistoryMetric *pb;
  /**
   * Historical price-to-sales ratio series, or null if unavailable.
   */
  const CValuationHistoryMetric *ps;
} lb_valuation_history_metrics_t;

/**
 * Response containing historical valuation metric series (C-facing FFI type).
 */
typedef struct lb_valuation_history_response_t {
  /**
   * Historical price-to-earnings ratio series, or null if unavailable.
   */
  const CValuationHistoryMetric *pe;
  /**
   * Historical price-to-book ratio series, or null if unavailable.
   */
  const CValuationHistoryMetric *pb;
  /**
   * Historical price-to-sales ratio series, or null if unavailable.
   */
  const CValuationHistoryMetric *ps;
} lb_valuation_history_response_t;

/**
 * High-level company profile and metadata (C-facing FFI type).
 */
typedef struct lb_company_overview_t {
  /**
   * Short display name of the company.
   */
  const char *name;
  /**
   * Full legal company name.
   */
  const char *company_name;
  /**
   * Year the company was founded.
   */
  const char *founded;
  /**
   * Stock listing date ("YYYY-MM-DD").
   */
  const char *listing_date;
  /**
   * Exchange or market where the stock is listed.
   */
  const char *market;
  /**
   * Geographic region of the company's primary operations.
   */
  const char *region;
  /**
   * Registered address of the company.
   */
  const char *address;
  /**
   * Principal office address.
   */
  const char *office_address;
  /**
   * Company website URL.
   */
  const char *website;
  /**
   * IPO issue price.
   */
  const char *issue_price;
  /**
   * Number of shares offered at IPO.
   */
  const char *shares_offered;
  /**
   * Name of the board chairman.
   */
  const char *chairman;
  /**
   * Name of the company secretary.
   */
  const char *secretary;
  /**
   * Name of the auditing institution.
   */
  const char *audit_inst;
  /**
   * Business category or industry classification label.
   */
  const char *category;
  /**
   * Fiscal year-end date (e.g. `"12/31"`).
   */
  const char *year_end;
  /**
   * Number of employees (as a string).
   */
  const char *employees;
  /**
   * Corporate phone number.
   */
  const char *phone;
  /**
   * Corporate fax number.
   */
  const char *fax;
  /**
   * Corporate email address.
   */
  const char *email;
  /**
   * Legal representative of the company.
   */
  const char *legal_repr;
  /**
   * General manager or CEO name.
   */
  const char *manager;
  /**
   * Stock ticker symbol.
   */
  const char *ticker;
  /**
   * Business description / company profile text.
   */
  const char *profile;
  /**
   * Numeric sector code.
   */
  int32_t sector;
} lb_company_overview_t;

/**
 * A stock position held by a shareholder (C-facing FFI type).
 */
typedef struct lb_shareholder_stock_t {
  /**
   * Security symbol (e.g. `"700.HK"`).
   */
  const char *symbol;
  /**
   * Stock code.
   */
  const char *code;
  /**
   * Exchange or market of the stock.
   */
  const char *market;
  /**
   * Change in the holding since the previous report.
   */
  const char *chg;
} lb_shareholder_stock_t;

/**
 * A single institutional or major shareholder entry (C-facing FFI type).
 */
typedef struct lb_shareholder_t {
  /**
   * Unique identifier for the shareholder.
   */
  const char *shareholder_id;
  /**
   * Display name of the shareholder.
   */
  const char *shareholder_name;
  /**
   * Type of institution (e.g. fund, insurance company).
   */
  const char *institution_type;
  /**
   * Percentage of total shares held.
   */
  const char *percent_of_shares;
  /**
   * Change in shares held since the previous report.
   */
  const char *shares_changed;
  /**
   * Date of the holdings report ("YYYY-MM-DD").
   */
  const char *report_date;
  /**
   * Pointer to the array of stock positions held by this shareholder.
   */
  const struct lb_shareholder_stock_t *stocks;
  /**
   * Number of stock positions in `stocks`.
   */
  uintptr_t num_stocks;
} lb_shareholder_t;

/**
 * Paginated list of shareholders for a security (C-facing FFI type).
 */
typedef struct lb_shareholder_list_t {
  /**
   * Pointer to the array of shareholder entries.
   */
  const struct lb_shareholder_t *shareholder_list;
  /**
   * Number of entries in `shareholder_list`.
   */
  uintptr_t num_shareholder_list;
  /**
   * URL to fetch the next page of results, or empty if no next page.
   */
  const char *forward_url;
  /**
   * Total number of shareholders across all pages.
   */
  int32_t total;
} lb_shareholder_list_t;

/**
 * A single fund that holds a position in a security (C-facing FFI type).
 */
typedef struct lb_fund_holder_t {
  /**
   * Fund code.
   */
  const char *code;
  /**
   * Security symbol held by the fund.
   */
  const char *symbol;
  /**
   * Currency of the fund's reported holding value.
   */
  const char *currency;
  /**
   * Fund name.
   */
  const char *name;
  /**
   * Proportion of the fund's portfolio allocated to this position.
   */
  const char *position_ratio;
  /**
   * Date of the holdings report ("YYYY-MM-DD").
   */
  const char *report_date;
} lb_fund_holder_t;

/**
 * Collection of fund holders for a security (C-facing FFI type).
 */
typedef struct lb_fund_holders_t {
  /**
   * Pointer to the array of fund holder entries.
   */
  const struct lb_fund_holder_t *lists;
  /**
   * Number of entries in `lists`.
   */
  uintptr_t num_lists;
} lb_fund_holders_t;

/**
 * A single corporate action event for a security (C-facing FFI type).
 */
typedef struct lb_corp_action_item_t {
  /**
   * Unique identifier for the corporate action.
   */
  const char *id;
  /**
   * Action date as a Unix timestamp string.
   */
  const char *date;
  /**
   * Human-readable action date string.
   */
  const char *date_str;
  /**
   * Type classification of the date (e.g. record date, ex-date).
   */
  const char *date_type;
  /**
   * Time zone associated with the action date.
   */
  const char *date_zone;
  /**
   * Type of corporate action (e.g. dividend, split).
   */
  const char *act_type;
  /**
   * Human-readable description of the action type.
   */
  const char *act_desc;
  /**
   * Action details or ratio string.
   */
  const char *action;
  /**
   * Whether this action occurred recently.
   */
  bool recent;
  /**
   * Whether announcement of this action was delayed.
   */
  bool is_delay;
  /**
   * Additional content explaining any delay.
   */
  const char *delay_content;
} lb_corp_action_item_t;

/**
 * Collection of corporate action events for a security (C-facing FFI type).
 */
typedef struct lb_corp_actions_t {
  /**
   * Pointer to the array of corporate action items.
   */
  const struct lb_corp_action_item_t *items;
  /**
   * Number of items in the array.
   */
  uintptr_t num_items;
} lb_corp_actions_t;

/**
 * A security held by an institutional investor (C-facing FFI type).
 */
typedef struct lb_invest_security_t {
  /**
   * Unique identifier for the investing company.
   */
  const char *company_id;
  /**
   * Display name of the investing company.
   */
  const char *company_name;
  /**
   * English name of the investing company.
   */
  const char *company_name_en;
  /**
   * Simplified Chinese name of the investing company.
   */
  const char *company_name_zhcn;
  /**
   * Security symbol held (e.g. `"700.HK"`).
   */
  const char *symbol;
  /**
   * Currency of the holding value.
   */
  const char *currency;
  /**
   * Percentage of total shares held.
   */
  const char *percent_of_shares;
  /**
   * Ranking of the holding within the investor's portfolio.
   */
  const char *shares_rank;
  /**
   * Market value of the holding.
   */
  const char *shares_value;
} lb_invest_security_t;

/**
 * Paginated list of investment relations for a security (C-facing FFI type).
 */
typedef struct lb_invest_relations_t {
  /**
   * URL to fetch the next page of results, or empty if no next page.
   */
  const char *forward_url;
  /**
   * Pointer to the array of invested securities.
   */
  const struct lb_invest_security_t *invest_securities;
  /**
   * Number of entries in `invest_securities`.
   */
  uintptr_t num_invest_securities;
} lb_invest_relations_t;

/**
 * A single operating/financial indicator within an operating report item
 * (C-facing FFI type).
 */
typedef struct lb_operating_indicator_t {
  /**
   * Machine-readable field name for the indicator.
   */
  const char *field_name;
  /**
   * Human-readable display name for the indicator.
   */
  const char *indicator_name;
  /**
   * Value of the indicator (as a decimal string).
   */
  const char *indicator_value;
  /**
   * Year-over-year change for the indicator.
   */
  const char *yoy;
} lb_operating_indicator_t;

/**
 * A single operating report entry including associated financial indicators
 * (C-facing FFI type).
 */
typedef struct lb_operating_item_t {
  /**
   * Unique identifier for the operating report item.
   */
  const char *id;
  /**
   * Report period identifier (e.g. `"2024Q1"`).
   */
  const char *report;
  /**
   * Title of the operating report.
   */
  const char *title;
  /**
   * Plain-text content of the operating report.
   */
  const char *txt;
  /**
   * Whether this is the most recent operating report.
   */
  bool latest;
  /**
   * URL to the original web page for this report.
   */
  const char *web_url;
  /**
   * Currency used in the financial data.
   */
  const char *financial_currency;
  /**
   * Name of the financial reporting entity.
   */
  const char *financial_name;
  /**
   * Region associated with the financial report.
   */
  const char *financial_region;
  /**
   * Financial report period label.
   */
  const char *financial_report;
  /**
   * Pointer to the array of operating indicators for this item.
   */
  const struct lb_operating_indicator_t *indicators;
  /**
   * Number of indicators in the `indicators` array.
   */
  uintptr_t num_indicators;
} lb_operating_item_t;

/**
 * Collection of operating report items for a security (C-facing FFI type).
 */
typedef struct lb_operating_list_t {
  /**
   * Pointer to the array of operating report items.
   */
  const struct lb_operating_item_t *list;
  /**
   * Number of items in the array.
   */
  uintptr_t num_list;
} lb_operating_list_t;

/**
 * Financial reports serialised as a JSON string (C-facing FFI type).
 */
typedef struct lb_financial_reports_t {
  /**
   * JSON-encoded array of financial report entries.
   */
  const char *list_json;
} lb_financial_reports_t;

/**
 * One consensus estimate detail for a financial metric.
 */
typedef struct lb_consensus_detail_t {
  /**
   * Metric key, e.g. "revenue", "eps".
   */
  const char *key;
  /**
   * Display name.
   */
  const char *name;
  /**
   * Metric description.
   */
  const char *description;
  /**
   * Actual reported value (empty string if not yet released).
   */
  const char *actual;
  /**
   * Consensus estimate value.
   */
  const char *estimate;
  /**
   * Actual minus estimate.
   */
  const char *comp_value;
  /**
   * Beat/miss description.
   */
  const char *comp_desc;
  /**
   * Comparison result code.
   */
  const char *comp;
  /**
   * Whether actual results have been published.
   */
  bool is_released;
} lb_consensus_detail_t;

/**
 * Consensus report for one fiscal period.
 */
typedef struct lb_consensus_report_t {
  /**
   * Fiscal year, e.g. 2025.
   */
  int32_t fiscal_year;
  /**
   * Fiscal period code, e.g. "Q4".
   */
  const char *fiscal_period;
  /**
   * Human-readable period label, e.g. "Q4 FY2025".
   */
  const char *period_text;
  /**
   * Pointer to the array of consensus detail items.
   */
  const struct lb_consensus_detail_t *details;
  /**
   * Number of items in `details`.
   */
  uintptr_t num_details;
} lb_consensus_report_t;

/**
 * Financial consensus response.
 */
typedef struct lb_financial_consensus_t {
  /**
   * Pointer to the array of consensus reports.
   */
  const struct lb_consensus_report_t *list;
  /**
   * Number of reports in `list`.
   */
  uintptr_t num_list;
  /**
   * Index of the most recently released period.
   */
  int32_t current_index;
  /**
   * Reporting currency, e.g. "HKD".
   */
  const char *currency;
  /**
   * Pointer to the array of available period type strings.
   */
  const char *const *opt_periods;
  /**
   * Number of items in `opt_periods`.
   */
  uintptr_t num_opt_periods;
  /**
   * Currently returned period type.
   */
  const char *current_period;
} lb_financial_consensus_t;

/**
 * Historical valuation snapshot for an industry peer.
 */
typedef struct lb_industry_valuation_history_t {
  /**
   * Unix timestamp string.
   */
  const char *date;
  /**
   * Price-to-Earnings ratio.
   */
  const char *pe;
  /**
   * Price-to-Book ratio.
   */
  const char *pb;
  /**
   * Price-to-Sales ratio.
   */
  const char *ps;
} lb_industry_valuation_history_t;

/**
 * Valuation data for one industry peer security.
 */
typedef struct lb_industry_valuation_item_t {
  /**
   * Security symbol.
   */
  const char *symbol;
  /**
   * Company name.
   */
  const char *name;
  /**
   * Reporting currency.
   */
  const char *currency;
  /**
   * Total assets.
   */
  const char *assets;
  /**
   * Book value per share.
   */
  const char *bps;
  /**
   * Earnings per share.
   */
  const char *eps;
  /**
   * Dividends per share.
   */
  const char *dps;
  /**
   * Dividend yield.
   */
  const char *div_yld;
  /**
   * Dividend payout ratio.
   */
  const char *div_payout_ratio;
  /**
   * 5-year average dividends per share.
   */
  const char *five_y_avg_dps;
  /**
   * Current PE ratio.
   */
  const char *pe;
  /**
   * Pointer to the array of historical snapshots.
   */
  const struct lb_industry_valuation_history_t *history;
  /**
   * Number of items in `history`.
   */
  uintptr_t num_history;
} lb_industry_valuation_item_t;

/**
 * List of industry valuation items.
 */
typedef struct lb_industry_valuation_list_t {
  /**
   * Pointer to the array of industry valuation items.
   */
  const struct lb_industry_valuation_item_t *list;
  /**
   * Number of items in `list`.
   */
  uintptr_t num_list;
} lb_industry_valuation_list_t;

/**
 * Distribution statistics for one valuation metric within an industry.
 *
 * @deprecated the industry valuation distribution API is being taken offline;
 * this will be removed in the next major version.
 */
typedef struct lb_valuation_dist_t {
  /**
   * Minimum value in the industry.
   */
  const char *low;
  /**
   * Maximum value in the industry.
   */
  const char *high;
  /**
   * Median value in the industry.
   */
  const char *median;
  /**
   * Current value of the queried security.
   */
  const char *value;
  /**
   * Percentile ranking (0-1 range as string).
   */
  const char *ranking;
  /**
   * Ordinal rank index (1-based).
   */
  const char *rank_index;
  /**
   * Total number of securities in the industry.
   */
  const char *rank_total;
} lb_valuation_dist_t;

/**
 * Industry valuation distribution for PE, PB, PS ratios.
 *
 * @deprecated the industry valuation distribution API is being taken offline;
 * this will be removed in the next major version.
 */
typedef struct lb_industry_valuation_dist_t {
  /**
   * PE ratio distribution, or null if unavailable.
   */
  const struct lb_valuation_dist_t *pe;
  /**
   * PB ratio distribution, or null if unavailable.
   */
  const struct lb_valuation_dist_t *pb;
  /**
   * PS ratio distribution, or null if unavailable.
   */
  const struct lb_valuation_dist_t *ps;
} lb_industry_valuation_dist_t;

/**
 * One executive or board member.
 */
typedef struct lb_professional_t {
  /**
   * Internal wiki person ID.
   */
  const char *id;
  /**
   * Full name.
   */
  const char *name;
  /**
   * Full name in Simplified Chinese.
   */
  const char *name_zhcn;
  /**
   * Full name in English.
   */
  const char *name_en;
  /**
   * Job title.
   */
  const char *title;
  /**
   * Biography text.
   */
  const char *biography;
  /**
   * URL to the person's photo.
   */
  const char *photo;
  /**
   * URL to the wiki profile page.
   */
  const char *wiki_url;
} lb_professional_t;

/**
 * Executives for one security.
 */
typedef struct lb_executive_group_t {
  /**
   * Security symbol.
   */
  const char *symbol;
  /**
   * Link to the company wiki page.
   */
  const char *forward_url;
  /**
   * Total number of executives.
   */
  int32_t total;
  /**
   * Pointer to the array of professionals.
   */
  const struct lb_professional_t *professionals;
  /**
   * Number of items in `professionals`.
   */
  uintptr_t num_professionals;
} lb_executive_group_t;

/**
 * List of executive groups per security.
 */
typedef struct lb_executive_list_t {
  /**
   * Pointer to the array of executive groups.
   */
  const struct lb_executive_group_t *professional_list;
  /**
   * Number of groups in `professional_list`.
   */
  uintptr_t num_professional_list;
} lb_executive_list_t;

/**
 * TTM (trailing twelve months) buyback summary.
 */
typedef struct lb_recent_buybacks_t {
  /**
   * Reporting currency.
   */
  const char *currency;
  /**
   * Net buyback amount TTM.
   */
  const char *net_buyback_ttm;
  /**
   * Net buyback yield TTM.
   */
  const char *net_buyback_yield_ttm;
} lb_recent_buybacks_t;

/**
 * Historical annual buyback data point.
 */
typedef struct lb_buyback_history_item_t {
  /**
   * Fiscal year label, e.g. "FY2024".
   */
  const char *fiscal_year;
  /**
   * Fiscal year date range string.
   */
  const char *fiscal_year_range;
  /**
   * Net buyback amount.
   */
  const char *net_buyback;
  /**
   * Net buyback yield.
   */
  const char *net_buyback_yield;
  /**
   * Year-over-year net buyback growth rate.
   */
  const char *net_buyback_growth_rate;
  /**
   * Reporting currency.
   */
  const char *currency;
} lb_buyback_history_item_t;

/**
 * Buyback payout and cash-flow ratios.
 */
typedef struct lb_buyback_ratios_t {
  /**
   * Net buyback payout ratio.
   */
  const char *net_buyback_payout_ratio;
  /**
   * Net buyback to free cash-flow ratio.
   */
  const char *net_buyback_to_cashflow_ratio;
} lb_buyback_ratios_t;

/**
 * Buyback data response.
 */
typedef struct lb_buyback_data_t {
  /**
   * TTM buyback summary, or null if unavailable.
   */
  const struct lb_recent_buybacks_t *recent_buybacks;
  /**
   * Pointer to the array of historical buyback items.
   */
  const struct lb_buyback_history_item_t *buyback_history;
  /**
   * Number of items in `buyback_history`.
   */
  uintptr_t num_buyback_history;
  /**
   * Pointer to the array of buyback ratios.
   */
  const struct lb_buyback_ratios_t *buyback_ratios;
  /**
   * Number of items in `buyback_ratios`.
   */
  uintptr_t num_buyback_ratios;
} lb_buyback_data_t;

/**
 * A leaf rating indicator with a raw value.
 */
typedef struct lb_rating_leaf_indicator_t {
  /**
   * Indicator display name.
   */
  const char *name;
  /**
   * Formatted value string.
   */
  const char *value;
  /**
   * Value type hint, e.g. "percent".
   */
  const char *value_type;
  /**
   * Score (serialised as JSON string).
   */
  const char *score;
  /**
   * Letter grade.
   */
  const char *letter;
} lb_rating_leaf_indicator_t;

/**
 * A rating indicator node (parent or leaf).
 */
typedef struct lb_rating_indicator_t {
  /**
   * Indicator display name.
   */
  const char *name;
  /**
   * Score (serialised as JSON string).
   */
  const char *score;
  /**
   * Letter grade.
   */
  const char *letter;
} lb_rating_indicator_t;

/**
 * A group of sub-indicators under one category indicator.
 */
typedef struct lb_rating_sub_indicator_group_t {
  /**
   * Parent indicator for this group.
   */
  struct lb_rating_indicator_t indicator;
  /**
   * Pointer to the array of leaf sub-indicators.
   */
  const struct lb_rating_leaf_indicator_t *sub_indicators;
  /**
   * Number of items in `sub_indicators`.
   */
  uintptr_t num_sub_indicators;
} lb_rating_sub_indicator_group_t;

/**
 * One rating category (e.g. growth, profitability).
 */
typedef struct lb_rating_category_t {
  /**
   * Category type code.
   */
  int32_t kind;
  /**
   * Pointer to the array of sub-indicator groups.
   */
  const struct lb_rating_sub_indicator_group_t *sub_indicators;
  /**
   * Number of items in `sub_indicators`.
   */
  uintptr_t num_sub_indicators;
} lb_rating_category_t;

/**
 * Stock ratings response.
 */
typedef struct lb_stock_ratings_t {
  /**
   * Style display name.
   */
  const char *style_txt_name;
  /**
   * Scale display name.
   */
  const char *scale_txt_name;
  /**
   * Report period display text.
   */
  const char *report_period_txt;
  /**
   * Composite score (JSON string).
   */
  const char *multi_score;
  /**
   * Composite score letter grade.
   */
  const char *multi_letter;
  /**
   * Score change vs previous period.
   */
  int32_t multi_score_change;
  /**
   * Industry name.
   */
  const char *industry_name;
  /**
   * Industry rank (JSON string).
   */
  const char *industry_rank;
  /**
   * Total securities in the industry (JSON string).
   */
  const char *industry_total;
  /**
   * Industry mean score (JSON string).
   */
  const char *industry_mean_score;
  /**
   * Industry median score (JSON string).
   */
  const char *industry_median_score;
  /**
   * Pointer to the array of rating categories.
   */
  const struct lb_rating_category_t *ratings;
  /**
   * Number of items in `ratings`.
   */
  uintptr_t num_ratings;
} lb_stock_ratings_t;

/**
 * One business or regional segment item (latest snapshot).
 */
typedef struct lb_business_segment_item_t {
  /**
   * Segment name.
   */
  const char *name;
  /**
   * Percentage of total revenue.
   */
  const char *percent;
  /**
   * Absolute value, in the response's currency. Empty when the server does
   * not supply one.
   */
  const char *value;
  /**
   * Stable identifier for the segment. Empty when the server does not
   * supply one.
   */
  const char *id;
  /**
   * Year-on-year change for this segment. Empty when the server does not
   * supply one.
   */
  const char *yoy;
} lb_business_segment_item_t;

/**
 * Current business segment breakdown for a security.
 */
typedef struct lb_business_segments_t {
  /**
   * Report date, `YYYYMMDD`.
   */
  const char *date;
  /**
   * Total revenue.
   */
  const char *total;
  /**
   * Reporting currency.
   */
  const char *currency;
  /**
   * Fiscal period label, e.g. `2026.Q2`. Follows the issuer's own fiscal
   * calendar, so it does not always match the calendar year of `fp_end`.
   */
  const char *report_txt;
  /**
   * First day of the reported period, `YYYY.MM.DD`.
   */
  const char *fp_start;
  /**
   * Last day of the reported period, `YYYY.MM.DD`.
   */
  const char *fp_end;
  /**
   * Year-on-year change of `total`. Empty when the server does not supply
   * one.
   */
  const char *yoy;
  /**
   * Pointer to business segment items.
   */
  const struct lb_business_segment_item_t *business;
  /**
   * Number of items in `business`.
   */
  uintptr_t num_business;
  /**
   * Pointer to regional segment items, in the same shape as `business`.
   */
  const struct lb_business_segment_item_t *regionals;
  /**
   * Number of items in `regionals`.
   */
  uintptr_t num_regionals;
} lb_business_segments_t;

/**
 * One business/regional segment item in a historical snapshot.
 */
typedef struct lb_business_segment_history_item_t {
  /**
   * Segment name.
   */
  const char *name;
  /**
   * Percentage of total.
   */
  const char *percent;
  /**
   * Absolute value.
   */
  const char *value;
} lb_business_segment_history_item_t;

/**
 * One historical business segments snapshot.
 */
typedef struct lb_business_segments_historical_item_t {
  /**
   * Report date.
   */
  const char *date;
  /**
   * Total revenue.
   */
  const char *total;
  /**
   * Reporting currency.
   */
  const char *currency;
  /**
   * Pointer to business segment breakdown items.
   */
  const struct lb_business_segment_history_item_t *business;
  /**
   * Number of items in `business`.
   */
  uintptr_t num_business;
  /**
   * Pointer to regional breakdown items.
   */
  const struct lb_business_segment_history_item_t *regionals;
  /**
   * Number of items in `regionals`.
   */
  uintptr_t num_regionals;
} lb_business_segments_historical_item_t;

/**
 * Historical business segment breakdowns for a security.
 */
typedef struct lb_business_segments_history_t {
  /**
   * Pointer to historical snapshot items.
   */
  const struct lb_business_segments_historical_item_t *historical;
  /**
   * Number of items in `historical`.
   */
  uintptr_t num_historical;
} lb_business_segments_history_t;

/**
 * One historical institutional rating distribution snapshot.
 */
typedef struct lb_institution_rating_view_item_t {
  /**
   * Date (unix timestamp string).
   */
  const char *date;
  /**
   * Number of "Buy" ratings.
   */
  const char *buy;
  /**
   * Number of "Outperform" ratings.
   */
  const char *over;
  /**
   * Number of "Hold" ratings.
   */
  const char *hold;
  /**
   * Number of "Underperform" ratings.
   */
  const char *under;
  /**
   * Number of "Sell" ratings.
   */
  const char *sell;
  /**
   * Total analyst count.
   */
  const char *total;
} lb_institution_rating_view_item_t;

/**
 * Historical institutional rating views time-series for a security.
 */
typedef struct lb_institution_rating_views_t {
  /**
   * Pointer to rating view items.
   */
  const struct lb_institution_rating_view_item_t *elist;
  /**
   * Number of items in `elist`.
   */
  uintptr_t num_elist;
} lb_institution_rating_views_t;

/**
 * One ranked industry item.
 */
typedef struct lb_industry_rank_item_t {
  /**
   * Industry / sector name.
   */
  const char *name;
  /**
   * Industry symbol.
   */
  const char *symbol;
  /**
   * Change percentage.
   */
  const char *chg;
  /**
   * Name of the leading stock.
   */
  const char *leading_name;
  /**
   * Ticker of the leading stock.
   */
  const char *leading_ticker;
  /**
   * Change percentage of the leading stock.
   */
  const char *leading_chg;
  /**
   * Value label name.
   */
  const char *value_name;
  /**
   * Value data.
   */
  const char *value_data;
} lb_industry_rank_item_t;

/**
 * A group of ranked industry items.
 */
typedef struct lb_industry_rank_group_t {
  /**
   * Pointer to ranked items.
   */
  const struct lb_industry_rank_item_t *lists;
  /**
   * Number of items in `lists`.
   */
  uintptr_t num_lists;
} lb_industry_rank_group_t;

/**
 * Industry rank response.
 */
typedef struct lb_industry_rank_response_t {
  /**
   * Pointer to grouped rank items.
   */
  const struct lb_industry_rank_group_t *items;
  /**
   * Number of groups in `items`.
   */
  uintptr_t num_items;
} lb_industry_rank_response_t;

/**
 * Top-level industry info in the peers response.
 */
typedef struct lb_industry_peers_top_t {
  /**
   * Industry name.
   */
  const char *name;
  /**
   * Market code.
   */
  const char *market;
} lb_industry_peers_top_t;

/**
 * A node in the industry peer chain (recursive children serialised as JSON).
 */
typedef struct lb_industry_peer_node_t {
  /**
   * Node name.
   */
  const char *name;
  /**
   * Node symbol.
   */
  const char *symbol;
  /**
   * Number of stocks in this node.
   */
  int32_t stock_num;
  /**
   * Change percentage.
   */
  const char *chg;
  /**
   * Year-to-date change.
   */
  const char *ytd_chg;
  /**
   * Child nodes serialised as a JSON string (may be NULL if empty).
   */
  const char *next_json;
} lb_industry_peer_node_t;

/**
 * Industry peer chain response.
 */
typedef struct lb_industry_peers_response_t {
  /**
   * Top-level industry node info (NULL if absent).
   */
  const struct lb_industry_peers_top_t *top;
  /**
   * Root peer chain node (NULL if absent).
   */
  const struct lb_industry_peer_node_t *chain;
} lb_industry_peers_response_t;

/**
 * A forecast metric in the financial report snapshot.
 */
typedef struct lb_snapshot_forecast_metric_t {
  /**
   * Actual value.
   */
  const char *value;
  /**
   * Year-over-year change.
   */
  const char *yoy;
  /**
   * Beat/miss description.
   */
  const char *cmp_desc;
  /**
   * Consensus estimate value.
   */
  const char *est_value;
} lb_snapshot_forecast_metric_t;

/**
 * A reported metric in the financial report snapshot.
 */
typedef struct lb_snapshot_reported_metric_t {
  /**
   * Actual value.
   */
  const char *value;
  /**
   * Year-over-year change.
   */
  const char *yoy;
} lb_snapshot_reported_metric_t;

/**
 * Financial report snapshot (earnings snapshot) for a security.
 */
typedef struct lb_financial_report_snapshot_t {
  /**
   * Company name.
   */
  const char *name;
  /**
   * Ticker code.
   */
  const char *ticker;
  /**
   * Fiscal period start date.
   */
  const char *fp_start;
  /**
   * Fiscal period end date.
   */
  const char *fp_end;
  /**
   * Reporting currency.
   */
  const char *currency;
  /**
   * Report description.
   */
  const char *report_desc;
  /**
   * Forecast revenue (NULL if absent).
   */
  const struct lb_snapshot_forecast_metric_t *fo_revenue;
  /**
   * Forecast EBIT (NULL if absent).
   */
  const struct lb_snapshot_forecast_metric_t *fo_ebit;
  /**
   * Forecast EPS (NULL if absent).
   */
  const struct lb_snapshot_forecast_metric_t *fo_eps;
  /**
   * Reported revenue (NULL if absent).
   */
  const struct lb_snapshot_reported_metric_t *fr_revenue;
  /**
   * Reported net profit (NULL if absent).
   */
  const struct lb_snapshot_reported_metric_t *fr_profit;
  /**
   * Reported operating cash flow (NULL if absent).
   */
  const struct lb_snapshot_reported_metric_t *fr_operate_cash;
  /**
   * Reported investing cash flow (NULL if absent).
   */
  const struct lb_snapshot_reported_metric_t *fr_invest_cash;
  /**
   * Reported financing cash flow (NULL if absent).
   */
  const struct lb_snapshot_reported_metric_t *fr_finance_cash;
  /**
   * Reported total assets (NULL if absent).
   */
  const struct lb_snapshot_reported_metric_t *fr_total_assets;
  /**
   * Reported total liabilities (NULL if absent).
   */
  const struct lb_snapshot_reported_metric_t *fr_total_liability;
  /**
   * ROE TTM.
   */
  const char *fr_roe_ttm;
  /**
   * Profit margin.
   */
  const char *fr_profit_margin;
  /**
   * Profit margin TTM.
   */
  const char *fr_profit_margin_ttm;
  /**
   * Asset turnover TTM.
   */
  const char *fr_asset_turn_ttm;
  /**
   * Leverage TTM.
   */
  const char *fr_leverage_ttm;
  /**
   * Debt-to-assets ratio.
   */
  const char *fr_debt_assets_ratio;
} lb_financial_report_snapshot_t;

/**
 * A key-value pair carrying calendar data fields.
 */
typedef struct lb_calendar_data_kv_t {
  /**
   * Field key name.
   */
  const char *key;
  /**
   * Display value.
   */
  const char *value;
  /**
   * Type of the value (e.g. "string", "number").
   */
  const char *value_type;
  /**
   * Raw, unformatted value.
   */
  const char *value_raw;
} lb_calendar_data_kv_t;

/**
 * Detailed information for a single calendar event.
 */
typedef struct lb_calendar_event_info_t {
  /**
   * Associated ticker symbol (may be empty).
   */
  const char *symbol;
  /**
   * Market the symbol belongs to (e.g. "US", "HK").
   */
  const char *market;
  /**
   * Human-readable event description / content.
   */
  const char *content;
  /**
   * Display name of the issuer or counter party.
   */
  const char *counter_name;
  /**
   * Classification of the date field (e.g. "announce", "ex-dividend").
   */
  const char *date_type;
  /**
   * Event date string (e.g. "2025-03-15").
   */
  const char *date;
  /**
   * Unique identifier used to retrieve the associated chart.
   */
  const char *chart_uid;
  /**
   * Pointer to an array of extra key-value data pairs for this event.
   */
  const struct lb_calendar_data_kv_t *data_kv;
  /**
   * Number of elements in the `data_kv` array.
   */
  uintptr_t num_data_kv;
  /**
   * Event type identifier string.
   */
  const char *event_type;
  /**
   * Full datetime string for events with a specific time component.
   */
  const char *datetime;
  /**
   * URL of the icon image representing this event.
   */
  const char *icon;
  /**
   * Star / importance rating for the event (higher is more important).
   */
  int32_t star;
  /**
   * Unique event ID.
   */
  const char *id;
  /**
   * Financial-market local time string for this event.
   */
  const char *financial_market_time;
  /**
   * Currency code relevant to the event (e.g. "USD").
   */
  const char *currency;
  /**
   * Activity type classification string.
   */
  const char *activity_type;
} lb_calendar_event_info_t;

/**
 * A group of calendar events that share the same date.
 */
typedef struct lb_calendar_date_group_t {
  /**
   * Date string for this group (e.g. "2025-03-15").
   */
  const char *date;
  /**
   * Total number of events on this date.
   */
  int32_t count;
  /**
   * Pointer to an array of event info items.
   */
  const struct lb_calendar_event_info_t *infos;
  /**
   * Number of elements in the `infos` array.
   */
  uintptr_t num_infos;
} lb_calendar_date_group_t;

/**
 * Response containing calendar events grouped by date.
 */
typedef struct lb_calendar_events_response_t {
  /**
   * Reference date string used for the query (e.g. "2025-03-15").
   */
  const char *date;
  /**
   * Pointer to an array of date-grouped event lists.
   */
  const struct lb_calendar_date_group_t *list;
  /**
   * Number of elements in the `list` array.
   */
  uintptr_t num_list;
  /**
   * Pagination cursor; pass as start to fetch the next page, empty when
   * there are no more pages.
   */
  const char *next_date;
} lb_calendar_events_response_t;

/**
 * A single currency exchange rate entry.
 */
typedef struct lb_exchange_rate_t {
  /**
   * Mid (average) exchange rate between the two currencies.
   */
  double average_rate;
  /**
   * Base currency code (e.g. "USD").
   */
  const char *base_currency;
  /**
   * Bid rate (buy price) for the base currency.
   */
  double bid_rate;
  /**
   * Offer rate (sell price) for the base currency.
   */
  double offer_rate;
  /**
   * Counter currency code (e.g. "HKD").
   */
  const char *other_currency;
} lb_exchange_rate_t;

/**
 * Collection of exchange rate entries.
 */
typedef struct lb_exchange_rates_t {
  /**
   * Pointer to an array of exchange rate items.
   */
  const struct lb_exchange_rate_t *exchanges;
  /**
   * Number of elements in the `exchanges` array.
   */
  uintptr_t num_exchanges;
} lb_exchange_rates_t;

/**
 * A symbol together with all of its associated alert indicators.
 */
typedef struct lb_alert_symbol_group_t {
  /**
   * Full symbol string (e.g. "700.HK").
   */
  const char *symbol;
  /**
   * Short ticker code without market suffix.
   */
  const char *code;
  /**
   * Market the symbol belongs to (e.g. "HK", "US").
   */
  const char *market;
  /**
   * Display name of the security.
   */
  const char *name;
  /**
   * Latest price as a string.
   */
  const char *price;
  /**
   * Absolute price change as a string.
   */
  const char *chg;
  /**
   * Percentage price change as a string.
   */
  const char *p_chg;
  /**
   * Product type string (e.g. "stock", "fund").
   */
  const char *product;
  /**
   * Pointer to an array of alert indicator items for this symbol.
   */
  const struct lb_alert_item_t *indicators;
  /**
   * Number of elements in the `indicators` array.
   */
  uintptr_t num_indicators;
} lb_alert_symbol_group_t;

/**
 * Top-level response containing alert symbol groups.
 */
typedef struct lb_alert_list_t {
  /**
   * Pointer to an array of symbol group items.
   */
  const struct lb_alert_symbol_group_t *lists;
  /**
   * Number of elements in the `lists` array.
   */
  uintptr_t num_lists;
} lb_alert_list_t;

/**
 * DCA (dollar-cost averaging) plan details.
 */
typedef struct lb_dca_plan_t {
  /**
   * Unique plan identifier.
   */
  const char *plan_id;
  /**
   * Current status of the plan.
   */
  enum lb_dca_status_t status;
  /**
   * Stock symbol (e.g. "AAPL.US").
   */
  const char *symbol;
  /**
   * Member ID that owns this plan.
   */
  const char *member_id;
  /**
   * Account identifier (AAID).
   */
  const char *aaid;
  /**
   * Account channel identifier.
   */
  const char *account_channel;
  /**
   * Display-friendly account name.
   */
  const char *display_account;
  /**
   * Market code.
   */
  enum lb_market_t market;
  /**
   * Investment amount per period (decimal string).
   */
  const char *per_invest_amount;
  /**
   * Investment frequency.
   */
  enum lb_dca_frequency_t invest_frequency;
  /**
   * Day of the week on which investment is executed (if weekly frequency).
   */
  const char *invest_day_of_week;
  /**
   * Day of the month on which investment is executed (if monthly frequency).
   */
  const char *invest_day_of_month;
  /**
   * Whether margin financing is allowed for this plan.
   */
  bool allow_margin_finance;
  /**
   * After-hours trading setting.
   */
  const char *alter_hours;
  /**
   * Plan creation timestamp (ISO 8601 string).
   */
  const char *created_at;
  /**
   * Plan last-updated timestamp (ISO 8601 string).
   */
  const char *updated_at;
  /**
   * Next scheduled trading date (ISO 8601 date string).
   */
  const char *next_trd_date;
  /**
   * Stock display name.
   */
  const char *stock_name;
  /**
   * Cumulative invested amount (decimal string).
   */
  const char *cum_amount;
  /**
   * Total number of investment executions to date.
   */
  int64_t issue_number;
  /**
   * Average cost per share across all executions (decimal string).
   */
  const char *average_cost;
  /**
   * Cumulative profit/loss (decimal string).
   */
  const char *cum_profit;
} lb_dca_plan_t;

/**
 * List of DCA plans.
 */
typedef struct lb_dca_list_t {
  /**
   * Pointer to the array of DCA plans.
   */
  const struct lb_dca_plan_t *plans;
  /**
   * Number of plans in the array.
   */
  uintptr_t num_plans;
} lb_dca_list_t;

/**
 * Aggregate statistics across all DCA plans for a user.
 */
typedef struct lb_dca_stats_t {
  /**
   * Number of currently active plans (decimal string).
   */
  const char *active_count;
  /**
   * Number of finished plans (decimal string).
   */
  const char *finished_count;
  /**
   * Number of suspended plans (decimal string).
   */
  const char *suspended_count;
  /**
   * Pointer to the array of nearest upcoming plans.
   */
  const struct lb_dca_plan_t *nearest_plans;
  /**
   * Number of plans in the nearest_plans array.
   */
  uintptr_t num_nearest_plans;
  /**
   * Days remaining until the next scheduled investment (decimal string).
   */
  const char *rest_days;
  /**
   * Total invested amount across all plans (decimal string).
   */
  const char *total_amount;
  /**
   * Total profit/loss across all plans (decimal string).
   */
  const char *total_profit;
} lb_dca_stats_t;

/**
 * DCA support information for a single security.
 */
typedef struct lb_dca_support_info_t {
  /**
   * Stock symbol (e.g. "AAPL.US").
   */
  const char *symbol;
  /**
   * Whether regular (recurring) saving/investment is supported for this
   * symbol.
   */
  bool support_regular_saving;
} lb_dca_support_info_t;

/**
 * List of DCA support information entries.
 */
typedef struct lb_dca_support_list_t {
  /**
   * Pointer to the array of support info entries.
   */
  const struct lb_dca_support_info_t *infos;
  /**
   * Number of entries in the array.
   */
  uintptr_t num_infos;
} lb_dca_support_list_t;

/**
 * Result returned by DCA create and update operations.
 */
typedef struct lb_dca_create_result_t {
  /**
   * The plan ID of the created or updated DCA plan.
   */
  const char *plan_id;
} lb_dca_create_result_t;

/**
 * Result returned by DCA calc_date operation.
 */
typedef struct lb_dca_calc_date_result_t {
  /**
   * Next projected trade date (unix timestamp string).
   */
  const char *trade_date;
} lb_dca_calc_date_result_t;

/**
 * One DCA execution history record.
 */
typedef struct lb_dca_history_record_t {
  /**
   * Execution timestamp (ISO 8601 string).
   */
  const char *created_at;
  /**
   * Associated order ID.
   */
  const char *order_id;
  /**
   * Execution status string.
   */
  const char *status;
  /**
   * Action type string.
   */
  const char *action;
  /**
   * Order type string.
   */
  const char *order_type;
  /**
   * Executed quantity (decimal string, may be empty).
   */
  const char *executed_qty;
  /**
   * Executed price (decimal string, may be empty).
   */
  const char *executed_price;
  /**
   * Executed amount (decimal string, may be empty).
   */
  const char *executed_amount;
  /**
   * Rejection reason (empty string if not rejected).
   */
  const char *rejected_reason;
  /**
   * Security symbol.
   */
  const char *symbol;
} lb_dca_history_record_t;

/**
 * Paginated DCA execution history response.
 */
typedef struct lb_dca_history_response_t {
  /**
   * Pointer to the array of history records.
   */
  const struct lb_dca_history_record_t *records;
  /**
   * Number of records in the array.
   */
  uintptr_t num_records;
  /**
   * Whether more records exist.
   */
  bool has_more;
} lb_dca_history_response_t;

/**
 * P&L summary for one asset category.
 */
typedef struct lb_profit_summary_info_t {
  /**
   * Asset type.
   */
  enum lb_asset_type_t asset_type;
  /**
   * Security with the maximum profit.
   */
  const char *profit_max;
  /**
   * Name of the max-profit security.
   */
  const char *profit_max_name;
  /**
   * Security with the maximum loss.
   */
  const char *loss_max;
  /**
   * Name of the max-loss security.
   */
  const char *loss_max_name;
} lb_profit_summary_info_t;

/**
 * P&L breakdown by asset type.
 */
typedef struct lb_profit_summary_breakdown_t {
  /**
   * Stock P&L.
   */
  const char *stock;
  /**
   * Fund P&L.
   */
  const char *fund;
  /**
   * Crypto P&L.
   */
  const char *crypto;
  /**
   * Money market fund P&L.
   */
  const char *mmf;
  /**
   * Other P&L.
   */
  const char *other;
  /**
   * Cumulative transaction amount.
   */
  const char *cumulative_transaction_amount;
  /**
   * Total number of orders.
   */
  const char *trade_order_num;
  /**
   * Total number of traded securities.
   */
  const char *trade_stock_num;
  /**
   * IPO P&L.
   */
  const char *ipo;
  /**
   * IPO hits.
   */
  int32_t ipo_hit;
  /**
   * IPO subscriptions.
   */
  int32_t ipo_subscription;
  /**
   * Pointer to array of per-category summary info.
   */
  const struct lb_profit_summary_info_t *summary_info;
  /**
   * Number of items in `summary_info`.
   */
  uintptr_t num_summary_info;
} lb_profit_summary_breakdown_t;

/**
 * Account-level P&L summary.
 */
typedef struct lb_profit_analysis_summary_t {
  /**
   * Account currency.
   */
  const char *currency;
  /**
   * Current total asset value.
   */
  const char *current_total_asset;
  /**
   * Query start date string.
   */
  const char *start_date;
  /**
   * Query end date string.
   */
  const char *end_date;
  /**
   * Start time (unix timestamp string).
   */
  const char *start_time;
  /**
   * End time (unix timestamp string).
   */
  const char *end_time;
  /**
   * Ending asset value.
   */
  const char *ending_asset_value;
  /**
   * Initial asset value.
   */
  const char *initial_asset_value;
  /**
   * Total invested amount.
   */
  const char *invest_amount;
  /**
   * Whether any trades occurred.
   */
  bool is_traded;
  /**
   * Total profit/loss.
   */
  const char *sum_profit;
  /**
   * Total profit/loss rate.
   */
  const char *sum_profit_rate;
  /**
   * Per-asset-type breakdown (inline).
   */
  struct lb_profit_summary_breakdown_t profits;
} lb_profit_analysis_summary_t;

/**
 * P&L for one security.
 */
typedef struct lb_profit_analysis_item_t {
  /**
   * Security name.
   */
  const char *name;
  /**
   * Market.
   */
  const char *market;
  /**
   * Whether still holding.
   */
  bool is_holding;
  /**
   * Profit/loss amount.
   */
  const char *profit;
  /**
   * Profit/loss rate.
   */
  const char *profit_rate;
  /**
   * Number of completed trades.
   */
  int64_t clearance_times;
  /**
   * Asset type.
   */
  enum lb_asset_type_t item_type;
  /**
   * Currency.
   */
  const char *currency;
  /**
   * Security symbol.
   */
  const char *symbol;
  /**
   * Holding period display string.
   */
  const char *holding_period;
  /**
   * Ticker code.
   */
  const char *security_code;
  /**
   * ISIN (for funds).
   */
  const char *isin;
  /**
   * Underlying stock P&L.
   */
  const char *underlying_profit;
  /**
   * Derivatives P&L.
   */
  const char *derivatives_profit;
  /**
   * P&L in order currency.
   */
  const char *order_profit;
} lb_profit_analysis_item_t;

/**
 * Per-security P&L breakdown.
 */
typedef struct lb_profit_analysis_sublist_t {
  /**
   * Start time (unix timestamp string).
   */
  const char *start;
  /**
   * End time (unix timestamp string).
   */
  const char *end;
  /**
   * Start date string.
   */
  const char *start_date;
  /**
   * End date string.
   */
  const char *end_date;
  /**
   * Last updated time (unix timestamp string).
   */
  const char *updated_at;
  /**
   * Last updated date string.
   */
  const char *updated_date;
  /**
   * Pointer to array of per-security items.
   */
  const struct lb_profit_analysis_item_t *items;
  /**
   * Number of items.
   */
  uintptr_t num_items;
} lb_profit_analysis_sublist_t;

/**
 * Combined portfolio P&L analysis response.
 */
typedef struct lb_profit_analysis_t {
  /**
   * Account-level summary (inline).
   */
  struct lb_profit_analysis_summary_t summary;
  /**
   * Per-security breakdown (inline).
   */
  struct lb_profit_analysis_sublist_t sublist;
} lb_profit_analysis_t;

/**
 * One security entry in a by-market P&L response.
 */
typedef struct lb_profit_analysis_by_market_item_t {
  /**
   * Security symbol (ticker code).
   */
  const char *code;
  /**
   * Security name.
   */
  const char *name;
  /**
   * Market, e.g. "HK", "US".
   */
  const char *market;
  /**
   * Profit/loss amount.
   */
  const char *profit;
} lb_profit_analysis_by_market_item_t;

/**
 * P&L grouped by market response.
 */
typedef struct lb_profit_analysis_by_market_t {
  /**
   * Total P&L across all returned items.
   */
  const char *profit;
  /**
   * Whether more pages are available.
   */
  bool has_more;
  /**
   * Pointer to array of per-security items.
   */
  const struct lb_profit_analysis_by_market_item_t *stock_items;
  /**
   * Number of items in `stock_items`.
   */
  uintptr_t num_stock_items;
} lb_profit_analysis_by_market_t;

/**
 * One profit-analysis flow record.
 */
typedef struct lb_flow_item_t {
  /**
   * Execution date string, e.g. "2024-01-15".
   */
  const char *executed_date;
  /**
   * Execution timestamp (serialised as JSON string).
   */
  const char *executed_timestamp;
  /**
   * Security code / ticker.
   */
  const char *code;
  /**
   * Direction of the flow.
   */
  enum lb_flow_direction_t direction;
  /**
   * Executed quantity.
   */
  const char *executed_quantity;
  /**
   * Executed price.
   */
  const char *executed_price;
  /**
   * Executed cost.
   */
  const char *executed_cost;
  /**
   * Human-readable description.
   */
  const char *describe;
} lb_flow_item_t;

/**
 * Paginated list of profit-analysis flow records.
 */
typedef struct lb_profit_analysis_flows_t {
  /**
   * Pointer to array of flow items.
   */
  const struct lb_flow_item_t *flows_list;
  /**
   * Number of items in `flows_list`.
   */
  uintptr_t num_flows_list;
  /**
   * Whether there are more pages.
   */
  bool has_more;
} lb_profit_analysis_flows_t;

/**
 * One P&L detail line item (credit, debit, or fee).
 */
typedef struct lb_profit_detail_entry_t {
  /**
   * Description.
   */
  const char *describe;
  /**
   * Amount.
   */
  const char *amount;
} lb_profit_detail_entry_t;

/**
 * Detailed P&L breakdown for one asset class.
 */
typedef struct lb_profit_details_t {
  /**
   * Current holding market value.
   */
  const char *holding_value;
  /**
   * Total profit/loss.
   */
  const char *profit;
  /**
   * Cumulative credited amount.
   */
  const char *cumulative_credited_amount;
  /**
   * Pointer to array of credit detail entries.
   */
  const struct lb_profit_detail_entry_t *credited_details;
  /**
   * Number of items in `credited_details`.
   */
  uintptr_t num_credited_details;
  /**
   * Cumulative debited amount.
   */
  const char *cumulative_debited_amount;
  /**
   * Pointer to array of debit detail entries.
   */
  const struct lb_profit_detail_entry_t *debited_details;
  /**
   * Number of items in `debited_details`.
   */
  uintptr_t num_debited_details;
  /**
   * Cumulative fee amount.
   */
  const char *cumulative_fee_amount;
  /**
   * Pointer to array of fee detail entries.
   */
  const struct lb_profit_detail_entry_t *fee_details;
  /**
   * Number of items in `fee_details`.
   */
  uintptr_t num_fee_details;
  /**
   * Short position holding value.
   */
  const char *short_holding_value;
  /**
   * Long position holding value.
   */
  const char *long_holding_value;
  /**
   * Opening position market value at period start.
   */
  const char *holding_value_at_beginning;
  /**
   * Closing position market value at period end.
   */
  const char *holding_value_at_ending;
} lb_profit_details_t;

/**
 * Detailed P&L for one security.
 */
typedef struct lb_profit_analysis_detail_t {
  /**
   * Total profit/loss.
   */
  const char *profit;
  /**
   * Underlying stock P&L details (inline).
   */
  struct lb_profit_details_t underlying_details;
  /**
   * Derivative P&L details (inline).
   */
  struct lb_profit_details_t derivative_pnl_details;
  /**
   * Security name.
   */
  const char *name;
  /**
   * Last updated time (unix timestamp string).
   */
  const char *updated_at;
  /**
   * Last updated date string.
   */
  const char *updated_date;
  /**
   * Currency.
   */
  const char *currency;
  /**
   * Default detail tab: 0=underlying, 1=derivative.
   */
  int32_t default_tag;
  /**
   * Query start time (unix timestamp string).
   */
  const char *start;
  /**
   * Query end time (unix timestamp string).
   */
  const char *end;
  /**
   * Query start date string.
   */
  const char *start_date;
  /**
   * Query end date string.
   */
  const char *end_date;
} lb_profit_analysis_detail_t;

/**
 * A stock entry within a sharelist.
 */
typedef struct lb_sharelist_stock_t {
  /**
   * Stock symbol (e.g. "AAPL.US").
   */
  const char *symbol;
  /**
   * Display name of the stock.
   */
  const char *name;
  /**
   * Market code (e.g. "US", "HK").
   */
  const char *market;
  /**
   * Stock code (ticker without market suffix).
   */
  const char *code;
  /**
   * Short introduction or description of the stock.
   */
  const char *intro;
  /**
   * Category of unread change log entries for this stock.
   */
  const char *unread_change_log_category;
  /**
   * Price change amount (decimal string); null if not available.
   */
  const char *change;
  /**
   * Last traded price (decimal string); null if not available.
   */
  const char *last_done;
  /**
   * Trade status code; valid only when `has_trade_status` is true.
   */
  int32_t trade_status;
  /**
   * Whether `trade_status` contains a valid value.
   */
  bool has_trade_status;
} lb_sharelist_stock_t;

/**
 * Access/permission scopes associated with a sharelist.
 */
typedef struct lb_sharelist_scopes_t {
  /**
   * Whether the current user is subscribed to this sharelist.
   */
  bool subscription;
  /**
   * Whether this sharelist was created by the current authenticated user.
   */
  bool is_self;
} lb_sharelist_scopes_t;

/**
 * Summary information about a sharelist.
 */
typedef struct lb_sharelist_info_t {
  /**
   * Unique sharelist identifier.
   */
  int64_t id;
  /**
   * Display name of the sharelist.
   */
  const char *name;
  /**
   * Human-readable description of the sharelist.
   */
  const char *description;
  /**
   * URL of the cover image for the sharelist.
   */
  const char *cover;
  /**
   * Total number of subscribers.
   */
  int64_t subscribers_count;
  /**
   * Creation timestamp (Unix seconds).
   */
  int64_t created_at;
  /**
   * Last-edited timestamp (Unix seconds).
   */
  int64_t edited_at;
  /**
   * Year-to-date price change percentage (decimal string).
   */
  const char *this_year_chg;
  /**
   * Creator information serialised as a JSON string.
   */
  const char *creator;
  /**
   * Pointer to the array of stocks in this sharelist.
   */
  const struct lb_sharelist_stock_t *stocks;
  /**
   * Number of stocks in the array.
   */
  uintptr_t num_stocks;
  /**
   * Whether the current user has subscribed to this sharelist.
   */
  bool subscribed;
  /**
   * Overall price change percentage of the sharelist (decimal string).
   */
  const char *chg;
  /**
   * Type code of the sharelist (e.g. 0 = normal, 1 = industry, …).
   */
  int32_t sharelist_type;
  /**
   * Industry code associated with the sharelist (if applicable).
   */
  const char *industry_code;
} lb_sharelist_info_t;

/**
 * Paginated list of sharelists with subscription information.
 */
typedef struct lb_sharelist_list_t {
  /**
   * Pointer to the array of all sharelists.
   */
  const struct lb_sharelist_info_t *sharelists;
  /**
   * Number of sharelists in the array.
   */
  uintptr_t num_sharelists;
  /**
   * Pointer to the array of sharelists the current user has subscribed to.
   */
  const struct lb_sharelist_info_t *subscribed_sharelists;
  /**
   * Number of subscribed sharelists in the array.
   */
  uintptr_t num_subscribed_sharelists;
  /**
   * Pagination cursor for fetching the next page of results.
   */
  const char *tail_mark;
} lb_sharelist_list_t;

/**
 * Full detail of a sharelist including access scopes.
 */
typedef struct lb_sharelist_detail_t {
  /**
   * Sharelist summary information.
   */
  struct lb_sharelist_info_t sharelist;
  /**
   * Access/permission scopes for the current user relative to this
   * sharelist.
   */
  struct lb_sharelist_scopes_t scopes;
} lb_sharelist_detail_t;

/**
 * One short-position record, unified for US and HK markets.
 */
typedef struct lb_short_positions_item_t {
  /**
   * Trading date in RFC 3339 format
   */
  const char *timestamp;
  /**
   * Short ratio
   */
  const char *rate;
  /**
   * Closing price
   */
  const char *close;
  /**
   * [US] Number of short shares outstanding
   */
  const char *current_shares_short;
  /**
   * [US] Average daily share volume
   */
  const char *avg_daily_share_volume;
  /**
   * [US] Days-to-cover ratio
   */
  const char *days_to_cover;
  /**
   * [HK] Short sale amount (HKD)
   */
  const char *amount;
  /**
   * [HK] Short position balance
   */
  const char *balance;
  /**
   * [HK] Closing price (HK naming)
   */
  const char *cost;
} lb_short_positions_item_t;

/**
 * Short positions / interest response (HK or US).
 */
typedef struct lb_short_positions_response_t {
  /**
   * Pointer to the array of short position items
   */
  const struct lb_short_positions_item_t *data;
  /**
   * Number of items in `data`
   */
  uintptr_t num_data;
} lb_short_positions_response_t;

/**
 * One short-trade record, unified for US and HK markets.
 */
typedef struct lb_short_trades_item_t {
  /**
   * Trading date in RFC 3339 format
   */
  const char *timestamp;
  /**
   * Short ratio
   */
  const char *rate;
  /**
   * Closing price
   */
  const char *close;
  /**
   * [US] NASDAQ short sale volume
   */
  const char *nus_amount;
  /**
   * [US] NYSE short sale volume
   */
  const char *ny_amount;
  /**
   * [US] Total short amount
   */
  const char *total_amount;
  /**
   * [HK] Short sale turnover amount (HKD)
   */
  const char *amount;
  /**
   * [HK] Short position balance
   */
  const char *balance;
} lb_short_trades_item_t;

/**
 * Short trade records response (HK or US).
 */
typedef struct lb_short_trades_response_t {
  /**
   * Pointer to the array of short trade items
   */
  const struct lb_short_trades_item_t *data;
  /**
   * Number of items in `data`
   */
  uintptr_t num_data;
} lb_short_trades_response_t;

/**
 * Option volume statistics
 */
typedef struct lb_option_volume_stats_t {
  /**
   * Underlying security symbol
   */
  const char *symbol;
  /**
   * Total call volume
   */
  int64_t call_volume;
  /**
   * Total put volume
   */
  int64_t put_volume;
} lb_option_volume_stats_t;

/**
 * One day's option volume statistics
 */
typedef struct lb_option_volume_daily_stat_t {
  /**
   * Underlying security symbol
   */
  const char *symbol;
  /**
   * Trading date
   */
  struct lb_date_t date;
  /**
   * Call volume
   */
  int64_t call_volume;
  /**
   * Put volume
   */
  int64_t put_volume;
  /**
   * Call open interest
   */
  int64_t call_open_interest;
  /**
   * Put open interest
   */
  int64_t put_open_interest;
  /**
   * Total options volume (calls + puts)
   */
  int64_t total_volume;
  /**
   * Total open interest (calls + puts)
   */
  int64_t total_open_interest;
  /**
   * Put/call volume ratio
   */
  double pc_vol;
  /**
   * Put/call open interest ratio
   */
  double pc_oi;
} lb_option_volume_daily_stat_t;

/**
 * Daily option volume response
 */
typedef struct lb_option_volume_daily_t {
  /**
   * Underlying security symbol
   */
  const char *symbol;
  /**
   * Pointer to array of daily option volume stat records
   */
  const struct lb_option_volume_daily_stat_t *stats;
  /**
   * Number of elements in the array
   */
  uintptr_t num_stats;
} lb_option_volume_daily_t;

/**
 * Localized name entry (locale → name)
 */
typedef struct lb_locale_name_t {
  /**
   * Locale (e.g. `zh-CN`)
   */
  const char *locale;
  /**
   * Localized name
   */
  const char *name;
} lb_locale_name_t;

/**
 * Holding detail of an ETF asset allocation element (holdings only)
 */
typedef struct lb_holding_detail_t {
  /**
   * Industry ID
   */
  const char *industry_id;
  /**
   * Industry name
   */
  const char *industry_name;
  /**
   * Index counter ID (e.g. `BK/US/CP99000`)
   */
  const char *index;
  /**
   * Index name
   */
  const char *index_name;
  /**
   * Holding type (e.g. `E` for stock)
   */
  const char *holding_type;
  /**
   * Holding type name
   */
  const char *holding_type_name;
} lb_holding_detail_t;

/**
 * One element of an ETF asset allocation group
 */
typedef struct lb_asset_allocation_item_t {
  /**
   * Element name
   */
  const char *name;
  /**
   * Security code (holdings only, e.g. `NVDA`)
   */
  const char *code;
  /**
   * Position ratio (e.g. `0.0861114`)
   */
  const char *position_ratio;
  /**
   * Security symbol (holdings only, e.g. `NVDA.US`)
   */
  const char *symbol;
  /**
   * Pointer to array of localized name entries
   */
  const struct lb_locale_name_t *name_locales;
  /**
   * Number of elements in the localized name array
   */
  uintptr_t num_name_locales;
  /**
   * Holding detail (holdings only, maybe null)
   */
  const struct lb_holding_detail_t *holding_detail;
} lb_asset_allocation_item_t;

/**
 * One ETF asset allocation group (grouped by element type)
 */
typedef struct lb_asset_allocation_group_t {
  /**
   * Report date (e.g. `20260601`)
   */
  const char *report_date;
  /**
   * Element type of this group
   */
  enum lb_element_type_t asset_type;
  /**
   * Pointer to array of elements
   */
  const struct lb_asset_allocation_item_t *lists;
  /**
   * Number of elements in the array
   */
  uintptr_t num_lists;
} lb_asset_allocation_group_t;

/**
 * ETF asset allocation response
 */
typedef struct lb_asset_allocation_response_t {
  /**
   * Pointer to array of asset allocation groups
   */
  const struct lb_asset_allocation_group_t *info;
  /**
   * Number of elements in the array
   */
  uintptr_t num_info;
} lb_asset_allocation_response_t;

/**
 * Top-shareholder list response. `data` is a NUL-terminated JSON string.
 */
typedef struct lb_shareholder_top_response_t {
  /**
   * Raw top-shareholder data as a JSON string
   */
  const char *data;
} lb_shareholder_top_response_t;

/**
 * Shareholder detail response. `data` is a NUL-terminated JSON string.
 */
typedef struct lb_shareholder_detail_response_t {
  /**
   * Raw shareholder detail data as a JSON string
   */
  const char *data;
} lb_shareholder_detail_response_t;

/**
 * One historical valuation data point.
 */
typedef struct lb_valuation_history_point_t {
  /**
   * Date in RFC 3339 format
   */
  const char *date;
  /**
   * P/E ratio
   */
  const char *pe;
  /**
   * P/B ratio
   */
  const char *pb;
  /**
   * P/S ratio
   */
  const char *ps;
} lb_valuation_history_point_t;

/**
 * One security's valuation comparison item.
 */
typedef struct lb_valuation_comparison_item_t {
  /**
   * Symbol, e.g. "AAPL.US"
   */
  const char *symbol;
  /**
   * Security name
   */
  const char *name;
  /**
   * Currency
   */
  const char *currency;
  /**
   * Market capitalisation
   */
  const char *market_value;
  /**
   * Latest closing price
   */
  const char *price_close;
  /**
   * P/E ratio
   */
  const char *pe;
  /**
   * P/B ratio
   */
  const char *pb;
  /**
   * P/S ratio
   */
  const char *ps;
  /**
   * Return on equity
   */
  const char *roe;
  /**
   * Earnings per share
   */
  const char *eps;
  /**
   * Book value per share
   */
  const char *bps;
  /**
   * Dividends per share
   */
  const char *dps;
  /**
   * Dividend yield
   */
  const char *div_yld;
  /**
   * Total assets
   */
  const char *assets;
  /**
   * Pointer to the array of historical valuation points
   */
  const struct lb_valuation_history_point_t *history;
  /**
   * Number of items in `history`
   */
  uintptr_t num_history;
} lb_valuation_comparison_item_t;

/**
 * Valuation comparison response.
 */
typedef struct lb_valuation_comparison_response_t {
  /**
   * Pointer to the array of valuation comparison items
   */
  const struct lb_valuation_comparison_item_t *list;
  /**
   * Number of items in `list`
   */
  uintptr_t num_list;
} lb_valuation_comparison_response_t;

/**
 * Stock information within a top-movers event.
 */
typedef struct lb_top_movers_stock_t {
  /**
   * Symbol, e.g. "TSLA.US"
   */
  const char *symbol;
  /**
   * Ticker code
   */
  const char *code;
  /**
   * Security name
   */
  const char *name;
  /**
   * Full name
   */
  const char *full_name;
  /**
   * Price change (decimal ratio)
   */
  const char *change;
  /**
   * Latest price
   */
  const char *last_done;
  /**
   * Market code
   */
  const char *market;
  /**
   * Logo URL
   */
  const char *logo;
  /**
   * Labels / tags
   */
  const char *const *labels;
  /**
   * Number of items in `labels`
   */
  uintptr_t num_labels;
} lb_top_movers_stock_t;

/**
 * One top-movers event entry.
 */
typedef struct lb_top_movers_event_t {
  /**
   * Event time (RFC 3339)
   */
  const char *timestamp;
  /**
   * Alert reason description
   */
  const char *alert_reason;
  /**
   * Alert type code
   */
  int64_t alert_type;
  /**
   * Stock information
   */
  struct lb_top_movers_stock_t stock;
  /**
   * Associated news post as a JSON string (may be null)
   */
  const char *post;
} lb_top_movers_event_t;

/**
 * Top movers response.
 */
typedef struct lb_top_movers_response_t {
  /**
   * Pointer to the array of top-mover events
   */
  const struct lb_top_movers_event_t *events;
  /**
   * Number of items in `events`
   */
  uintptr_t num_events;
  /**
   * Pagination cursor (empty string means no more pages)
   */
  const char *next_params;
} lb_top_movers_response_t;

/**
 * One leaf rank sub-category.
 */
typedef struct lb_rank_sub_category_t {
  /**
   * Sub-category key (e.g. `"hot_all-us"`). Pass to
   * `lb_market_context_rank_list`.
   */
  const char *key;
  /**
   * Display name
   */
  const char *name;
  /**
   * Market code (e.g. `"US"`, `"HK"`)
   */
  const char *market;
} lb_rank_sub_category_t;

/**
 * A top-level rank category.
 */
typedef struct lb_rank_category_t {
  /**
   * Top-level key (e.g. `"hot"`)
   */
  const char *key;
  /**
   * Display name
   */
  const char *name;
  /**
   * Sub-categories pointer
   */
  const struct lb_rank_sub_category_t *sub_categories;
  /**
   * Number of sub-categories
   */
  uintptr_t num_sub_categories;
} lb_rank_category_t;

/**
 * Rank categories response.
 */
typedef struct lb_rank_categories_response_t {
  /**
   * Top-level categories pointer
   */
  const struct lb_rank_category_t *categories;
  /**
   * Number of categories
   */
  uintptr_t num_categories;
} lb_rank_categories_response_t;

/**
 * One ranked security item.
 */
typedef struct lb_rank_list_item_t {
  /**
   * Symbol, e.g. "MU.US"
   */
  const char *symbol;
  /**
   * Ticker code
   */
  const char *code;
  /**
   * Security name
   */
  const char *name;
  /**
   * Latest price
   */
  const char *last_done;
  /**
   * Price change ratio (decimal)
   */
  const char *chg;
  /**
   * Absolute price change
   */
  const char *change;
  /**
   * Net inflow
   */
  const char *inflow;
  /**
   * Market cap
   */
  const char *market_cap;
  /**
   * Industry name
   */
  const char *industry;
  /**
   * Pre/post market price
   */
  const char *pre_post_price;
  /**
   * Pre/post market change
   */
  const char *pre_post_chg;
  /**
   * Amplitude
   */
  const char *amplitude;
  /**
   * 5-day change
   */
  const char *five_day_chg;
  /**
   * Turnover rate
   */
  const char *turnover_rate;
  /**
   * Volume ratio
   */
  const char *volume_rate;
  /**
   * P/B ratio (TTM)
   */
  const char *pb_ttm;
} lb_rank_list_item_t;

/**
 * Rank list response.
 */
typedef struct lb_rank_list_response_t {
  /**
   * Whether the response is delayed / BMP data
   */
  bool bmp;
  /**
   * Pointer to the array of ranked security items
   */
  const struct lb_rank_list_item_t *lists;
  /**
   * Number of items in `lists`
   */
  uintptr_t num_lists;
} lb_rank_list_response_t;

/**
 * Recommended screener strategies response. `data` is a JSON string.
 */
typedef struct lb_screener_recommend_strategies_response_t {
  const char *data;
} lb_screener_recommend_strategies_response_t;

/**
 * User screener strategies response. `data` is a JSON string.
 */
typedef struct lb_screener_user_strategies_response_t {
  const char *data;
} lb_screener_user_strategies_response_t;

/**
 * Single screener strategy response. `data` is a JSON string.
 */
typedef struct lb_screener_strategy_response_t {
  const char *data;
} lb_screener_strategy_response_t;

/**
 * Screener search results response. `data` is a JSON string.
 */
typedef struct lb_screener_search_response_t {
  const char *data;
} lb_screener_search_response_t;

/**
 * Screener indicator definitions response. `data` is a JSON string.
 */
typedef struct lb_screener_indicators_response_t {
  const char *data;
} lb_screener_indicators_response_t;

/**
 * A Workspace the current account belongs to
 */
typedef struct lb_workspace_t {
  /**
   * Workspace ID
   */
  const char *id;
  /**
   * Workspace name
   */
  const char *name;
  /**
   * Creation time, Unix timestamp in seconds
   */
  int64_t created_at;
  /**
   * Last updated time, Unix timestamp in seconds
   */
  int64_t updated_at;
} lb_workspace_t;

/**
 * Response for `lb_agent_context_workspaces`
 */
typedef struct lb_workspaces_response_t {
  /**
   * Workspaces the current account belongs to
   */
  const struct lb_workspace_t *workspaces;
  /**
   * Number of workspaces
   */
  uintptr_t num_workspaces;
} lb_workspaces_response_t;

/**
 * An Agent in a Workspace
 */
typedef struct lb_agent_t {
  /**
   * Agent UID, used as the path parameter of
   * `lb_agent_context_conversation`
   */
  const char *uid;
  /**
   * Agent name
   */
  const char *name;
  /**
   * Agent description
   */
  const char *description;
  /**
   * Agent mode, e.g. `chat`
   */
  const char *mode;
  /**
   * Icon URL
   */
  const char *icon;
  /**
   * Whether published; only published Agents can start conversations
   */
  bool is_published;
  /**
   * Publish time, Unix timestamp in seconds; 0 if unpublished
   */
  int64_t published_at;
  /**
   * Creation time, Unix timestamp in seconds
   */
  int64_t created_at;
  /**
   * Last updated time, Unix timestamp in seconds
   */
  int64_t updated_at;
} lb_agent_t;

/**
 * Response for `lb_agent_context_agents`
 */
typedef struct lb_agents_response_t {
  /**
   * Agent list
   */
  const struct lb_agent_t *agents;
  /**
   * Number of agents in the array
   */
  uintptr_t num_agents;
  /**
   * Total number of matching Agents
   */
  int32_t total;
} lb_agents_response_t;

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

const struct lb_agent_context_t *lb_agent_context_new(const struct lb_config_t *config);

void lb_agent_context_retain(const struct lb_agent_context_t *ctx);

void lb_agent_context_release(const struct lb_agent_context_t *ctx);

uintptr_t lb_agent_context_ref_count(const struct lb_agent_context_t *ctx);

/**
 * List the Workspaces the current account belongs to. Returns
 * `CWorkspacesResponse`.
 */
void lb_agent_context_workspaces(const struct lb_agent_context_t *ctx,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * List the Agents in the specified Workspace. Returns `CAgentsResponse`.
 *
 * @param[in] opts Options for get agents request (can be null)
 */
void lb_agent_context_agents(const struct lb_agent_context_t *ctx,
                             const char *workspace_id,
                             const struct lb_get_agents_options_t *opts,
                             lb_async_callback_t callback,
                             void *userdata);

/**
 * List all publicly available Agents on the platform (the Explore catalog).
 * Not scoped to a Workspace. Returns `CAgentsResponse`.
 *
 * @param[in] opts Options for the request (can be null)
 */
void lb_agent_context_public_agents(const struct lb_agent_context_t *ctx,
                                    const struct lb_get_agents_options_t *opts,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Start a conversation with the specified Agent, blocking until the run
 * succeeds, is interrupted, or fails. Returns `CConversationResponse`.
 *
 * @param[in] chat_uid          Existing conversation identifier to continue
 *                              within (can be null to start a brand-new
 *                              conversation)
 * @param[in] parent_message_id `message_id` from a previous response. Pass it
 *                              when asking a follow-up in an existing
 *                              conversation to attach the new message after
 *                              the specified one, keeping the message stream
 *                              in order. Only valid together with `chat_uid`,
 *                              the parent message must belong to that
 *                              conversation, and it must be null for a new
 *                              conversation (can be null)
 */
void lb_agent_context_conversation(const struct lb_agent_context_t *ctx,
                                   const char *agent_id,
                                   const char *query,
                                   const char *chat_uid,
                                   const char *parent_message_id,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Resume an interrupted conversation, blocking until the run succeeds, is
 * interrupted again, or fails. Returns `CConversationResponse`.
 *
 * @param[in] answers      Answers keyed by `tool_call_id`, see
 *                         `CAnswersByToolCallEntry` (can be null if
 *                         `num_answers` is 0)
 * @param[in] num_answers  Number of entries in `answers`
 */
void lb_agent_context_continue_conversation(const struct lb_agent_context_t *ctx,
                                            const char *agent_id,
                                            const char *chat_uid,
                                            const char *message_id,
                                            const struct lb_answers_by_tool_call_entry_t *answers,
                                            uintptr_t num_answers,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Start a conversation with the specified Agent, calling `event_callback`
 * for every run-progress event observed over SSE. A `WorkflowFinished`
 * event carries the run's outcome, but isn't necessarily the last one seen —
 * the server may still emit a few more housekeeping events (e.g. a
 * `ChatTitleUpdated`) before actually closing the connection. Once the
 * stream truly ends, `callback` is invoked with the final
 * `CConversationResponse` — same as `lb_agent_context_conversation`, just
 * arrived at via the streamed path.
 *
 * @param[in] chat_uid            Existing conversation identifier to
 *                                continue within (can be null to start a
 *                                brand-new conversation)
 * @param[in] parent_message_id   `message_id` from a previous response, to
 *                                attach a follow-up after that message. Only
 *                                valid together with `chat_uid` and must be
 *                                null for a new conversation (can be null)
 * @param[in] event_callback      Called once per stream event, on an
 *                                internal worker thread
 * @param[in] event_userdata      Opaque pointer forwarded to
 *                                `event_callback`
 * @param[in] event_free_userdata Called exactly once, after the stream ends
 *                                (successfully or not), to free
 *                                `event_userdata` (can be null)
 */
void lb_agent_context_conversation_streamed(const struct lb_agent_context_t *ctx,
                                            const char *agent_id,
                                            const char *query,
                                            const char *chat_uid,
                                            const char *parent_message_id,
                                            lb_conversation_event_callback_t event_callback,
                                            void *event_userdata,
                                            lb_free_userdata_func_t event_free_userdata,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Resume an interrupted conversation, calling `event_callback` for every
 * run-progress event observed over SSE, then `callback` with the final
 * `CConversationResponse` once the stream ends — same shape as
 * `lb_agent_context_conversation_streamed`.
 *
 * @param[in] answers             Answers keyed by `tool_call_id`, see
 *                                `CAnswersByToolCallEntry` (can be null if
 *                                `num_answers` is 0)
 * @param[in] num_answers         Number of entries in `answers`
 * @param[in] event_callback      Called once per stream event, on an
 *                                internal worker thread
 * @param[in] event_userdata      Opaque pointer forwarded to
 *                                `event_callback`
 * @param[in] event_free_userdata Called exactly once, after the stream ends
 *                                (successfully or not), to free
 *                                `event_userdata` (can be null)
 */
void lb_agent_context_continue_conversation_streamed(const struct lb_agent_context_t *ctx,
                                                     const char *agent_id,
                                                     const char *chat_uid,
                                                     const char *message_id,
                                                     const struct lb_answers_by_tool_call_entry_t *answers,
                                                     uintptr_t num_answers,
                                                     lb_conversation_event_callback_t event_callback,
                                                     void *event_userdata,
                                                     lb_free_userdata_func_t event_free_userdata,
                                                     lb_async_callback_t callback,
                                                     void *userdata);

const struct lb_alert_context_t *lb_alert_context_new(const struct lb_config_t *config);

void lb_alert_context_retain(const struct lb_alert_context_t *ctx);

void lb_alert_context_release(const struct lb_alert_context_t *ctx);

/**
 * List all price alerts. Returns `CAlertList`.
 */
void lb_alert_context_list(const struct lb_alert_context_t *ctx,
                           lb_async_callback_t callback,
                           void *userdata);

/**
 * Add a price alert.
 */
void lb_alert_context_add(const struct lb_alert_context_t *ctx,
                          const char *symbol,
                          enum lb_alert_condition_t condition,
                          const char *trigger_value,
                          enum lb_alert_frequency_t frequency,
                          lb_async_callback_t callback,
                          void *userdata);

/**
 * Update (enable or disable) a price alert.
 *
 * `item` must point to a valid [`CAlertItem`] obtained from
 * [`lb_alert_context_list`]. Set `enabled` to `true` to re-enable or
 * `false` to disable. All fields of `item` are read before the function
 * returns, so the pointer only needs to be valid for the duration of
 * the call.
 */
void lb_alert_context_update(const struct lb_alert_context_t *ctx,
                             const struct lb_alert_item_t *item,
                             lb_async_callback_t callback,
                             void *userdata);

/**
 * Delete price alerts. alert_ids: array of alert ID strings, num_ids: count.
 */
void lb_alert_context_delete(const struct lb_alert_context_t *ctx,
                             const char *const *alert_ids,
                             uintptr_t num_ids,
                             lb_async_callback_t callback,
                             void *userdata);

/**
 * Create a new `AssetContext`
 *
 * @param config  Config object
 * @return A new asset context
 */
const struct lb_asset_context_t *lb_asset_context_new(const struct lb_config_t *config);

/**
 * Retain the asset context (increment reference count)
 */
void lb_asset_context_retain(const struct lb_asset_context_t *ctx);

/**
 * Release the asset context (decrement reference count)
 */
void lb_asset_context_release(const struct lb_asset_context_t *ctx);

/**
 * Get statement data list
 *
 * @param ctx             Asset context
 * @param statement_type  1 = daily, 2 = monthly
 * @param start_date      Start date for pagination (0 = default)
 * @param limit           Number of results (0 = default 20)
 * @param callback        Async callback
 * @param userdata        User data passed to the callback
 */
void lb_asset_context_statements(const struct lb_asset_context_t *ctx,
                                 int32_t statement_type,
                                 int32_t start_date,
                                 int32_t limit,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Get statement data download URL
 *
 * @param ctx       Asset context
 * @param file_key  File key from the list response
 * @param callback  Async callback
 * @param userdata  User data passed to the callback
 */
void lb_asset_context_download_url(const struct lb_asset_context_t *ctx,
                                   const char *file_key,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get the linked bank cards, with their verification, binding and
 * authorization (eDDA, bank securities account, FPS) status
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is an array of `lb_bank_card_t`.
 */
void lb_asset_context_bank_cards(const struct lb_asset_context_t *ctx,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Get the eDDA authorization applications of a bank card in one currency
 *
 * The card id must be all digits; any other value fails with an error before
 * anything is sent.
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is an array of `lb_edda_application_t`.
 *
 * @param card_id   Bank card ID (`lb_bank_card_t.id`)
 * @param currency  Currency, e.g. `HKD` or `USD`
 */
void lb_asset_context_edda_applications(const struct lb_asset_context_t *ctx,
                                        const char *card_id,
                                        const char *currency,
                                        lb_async_callback_t callback,
                                        void *userdata);

/**
 * Get stock transfer-in applications (another broker → this account)
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is a `lb_stock_transfer_in_response_t`.
 *
 * @param[in] opts Options (can be null)
 */
void lb_asset_context_stock_transfers_in(const struct lb_asset_context_t *ctx,
                                         const struct lb_get_stock_transfers_in_options_t *opts,
                                         lb_async_callback_t callback,
                                         void *userdata);

/**
 * Get stock transfer-out applications (this account → another broker)
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is an array of `lb_stock_transfer_out_t`.
 *
 * @param[in] opts Options (can be null)
 */
void lb_asset_context_stock_transfers_out(const struct lb_asset_context_t *ctx,
                                          const struct lb_get_stock_transfers_out_options_t *opts,
                                          lb_async_callback_t callback,
                                          void *userdata);

/**
 * Get reward records from the reward center
 *
 * The route has no date filter: to find rewards in a time range, page
 * through the records and filter on their times.
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is a `lb_reward_records_response_t`.
 *
 * @param[in] opts Options (can be null)
 */
void lb_asset_context_reward_records(const struct lb_asset_context_t *ctx,
                                     const struct lb_get_reward_records_options_t *opts,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get coupons (reward cards)
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is a `lb_coupons_response_t`.
 *
 * @param[in] opts Options (can be null: coupons that have not expired)
 */
void lb_asset_context_coupons(const struct lb_asset_context_t *ctx,
                              const struct lb_get_coupons_options_t *opts,
                              lb_async_callback_t callback,
                              void *userdata);

/**
 * Get the orders a coupon was applied to
 *
 * The card id must be 32 hex characters; any other value fails with an error
 * before anything is sent.
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is an array of `lb_coupon_order_t`.
 *
 * @param card_id     Coupon ID (`lb_coupon_t.card_id`, 32 hex characters)
 * @param order_type  Locked (in progress) or settled orders
 */
void lb_asset_context_coupon_orders(const struct lb_asset_context_t *ctx,
                                    const char *card_id,
                                    enum lb_coupon_order_type_t order_type,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Get one page of deposit records
 *
 * The server's total follows the page size rather than the record count, so
 * it is not returned; `has_more` reports a full page instead. The page size
 * is always sent: at most 20, default 20.
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is a `lb_deposits_response_t`.
 *
 * @param[in] opts Options (can be null)
 */
void lb_asset_context_deposits(const struct lb_asset_context_t *ctx,
                               const struct lb_get_deposits_options_t *opts,
                               lb_async_callback_t callback,
                               void *userdata);

/**
 * Get withdrawal records
 *
 * The response's `has_more` reports a full page of the size sent (default 20,
 * at most 50).
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is a `lb_withdrawals_response_t`.
 *
 * @param[in] opts Options (can be null)
 */
void lb_asset_context_withdrawals(const struct lb_asset_context_t *ctx,
                                  const struct lb_get_withdrawals_options_t *opts,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Get the details of one deposit record
 *
 * `id` is a deposit record's `id` (from `lb_asset_context_deposits`). Unlike
 * the list, the details carry the reviewer's note as the app shows it to the
 * customer (`remark`, NULL when there is none; notes meant for staff are
 * dropped), the receiving and paying banks and the fee.
 *
 * An empty `id` fails before any request with an OpenAPI error whose
 * `lb_error_code` is -400001. An `id` the account has no record of usually
 * fails with the server's own code 203501 (whose message reads like a server
 * error), which a real server error can also return, so it is not proof that
 * the record does not exist; an empty record from the server fails with code
 * -404001.
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is a `lb_deposit_detail_t`.
 *
 * @param[in] id Deposit record ID
 */
void lb_asset_context_deposit_detail(const struct lb_asset_context_t *ctx,
                                     const char *id,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get the details of one withdrawal record
 *
 * `id` is a withdrawal record's `id` (from `lb_asset_context_withdrawals`).
 * Unlike the list, the details carry the notes shown to the customer
 * (`admin_remark`, `statement_remark`), the receiving bank and the progress
 * steps.
 *
 * An empty `id` fails before any request with an OpenAPI error whose
 * `lb_error_code` is -400001. An `id` the account has no record of usually
 * fails with the server's own code 2031000 (whose message reads "system
 * busy"), which a real server error can also return, so it is not proof that
 * the record does not exist; an empty record from the server fails with code
 * -404001.
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * The callback data is a `lb_withdrawal_detail_t`.
 *
 * @param[in] id Withdrawal record ID
 */
void lb_asset_context_withdrawal_detail(const struct lb_asset_context_t *ctx,
                                        const char *id,
                                        lb_async_callback_t callback,
                                        void *userdata);

const struct lb_calendar_context_t *lb_calendar_context_new(const struct lb_config_t *config);

void lb_calendar_context_retain(const struct lb_calendar_context_t *ctx);

void lb_calendar_context_release(const struct lb_calendar_context_t *ctx);

/**
 * Get financial calendar events.
 *
 * `count`, `offset` and `next` are optional pagination controls; pass `NULL`
 * to omit any of them and use the server default.
 *
 * Events come back grouped by date. `count` caps the events returned for
 * *each date* (server default when omitted), and a group's `count` field is
 * that date's total, so a group holding fewer events than its `count` was
 * truncated: fetch the rest by calling again with `start` = `end` = that
 * date and `offset` set to the number of events already received. The
 * `next_date` cursor points at the next date group and moves past truncated
 * dates. `end` is not a hard bound: the server may return later dates, so
 * filter by date on the client.
 */
void lb_calendar_context_finance_calendar(const struct lb_calendar_context_t *ctx,
                                          enum lb_calendar_category_t category,
                                          const char *start,
                                          const char *end,
                                          const char *market,
                                          const int32_t *count,
                                          const int32_t *offset,
                                          const enum lb_calendar_page_direction_t *next,
                                          lb_async_callback_t callback,
                                          void *userdata);

/**
 * Create a new `Config` using API Key authentication
 *
 * Optional environment variables are read automatically:
 * `LONGBRIDGE_HTTP_URL`, `LONGBRIDGE_LANGUAGE`, `LONGBRIDGE_QUOTE_WS_URL`,
 * `LONGBRIDGE_TRADE_WS_URL`, `LONGBRIDGE_ENABLE_OVERNIGHT`,
 * `LONGBRIDGE_PUSH_CANDLESTICK_MODE`, `LONGBRIDGE_QUOTE_TRANSPORT`,
 * `LONGBRIDGE_PRINT_QUOTE_PACKAGES`, `LONGBRIDGE_LOG_PATH`.  Use the
 * corresponding `lb_config_set_*` functions to override any of these values
 * after construction.
 *
 * @param app_key       App key
 * @param app_secret    App secret
 * @param access_token  Access token
 */
struct lb_config_t *lb_config_from_apikey(const char *app_key,
                                          const char *app_secret,
                                          const char *access_token);

/**
 * Create a new `Config` from environment variables (API Key mode)
 *
 * It first reads the `.env` file in the current directory.
 *
 * Variables: `LONGBRIDGE_APP_KEY`, `LONGBRIDGE_APP_SECRET`,
 * `LONGBRIDGE_ACCESS_TOKEN`, `LONGBRIDGE_HTTP_URL`, `LONGBRIDGE_QUOTE_WS_URL`,
 * `LONGBRIDGE_TRADE_WS_URL`, `LONGBRIDGE_LANGUAGE`,
 * `LONGBRIDGE_ENABLE_OVERNIGHT`, `LONGBRIDGE_PUSH_CANDLESTICK_MODE`,
 * `LONGBRIDGE_QUOTE_TRANSPORT`, `LONGBRIDGE_PRINT_QUOTE_PACKAGES`,
 * `LONGBRIDGE_LOG_PATH`
 */
struct lb_config_t *lb_config_from_apikey_env(struct lb_error_t **error);

/**
 * Create a new `Config` for OAuth 2.0 authentication
 *
 * Optional environment variables are read automatically:
 * `LONGBRIDGE_HTTP_URL`, `LONGBRIDGE_LANGUAGE`, `LONGBRIDGE_QUOTE_WS_URL`,
 * `LONGBRIDGE_TRADE_WS_URL`, `LONGBRIDGE_ENABLE_OVERNIGHT`,
 * `LONGBRIDGE_PUSH_CANDLESTICK_MODE`, `LONGBRIDGE_QUOTE_TRANSPORT`,
 * `LONGBRIDGE_PRINT_QUOTE_PACKAGES`, `LONGBRIDGE_LOG_PATH`.  Use the
 * corresponding `lb_config_set_*` functions to override any of these values
 * after construction.
 *
 * Does **not** take ownership of `oauth`. The caller must free `oauth` with
 * `lb_oauth_free` after this call returns.
 *
 * @param oauth  OAuth 2.0 client obtained from `lb_oauth_new`
 */
struct lb_config_t *lb_config_from_oauth(const struct lb_oauth_t *oauth);

/**
 * Set the HTTP endpoint URL
 *
 * @param config   Config object
 * @param http_url HTTP endpoint URL (e.g. `https://openapi.longbridge.com`)
 */
void lb_config_set_http_url(struct lb_config_t *config, const char *http_url);

/**
 * Set the Quote WebSocket endpoint URL
 *
 * @param config        Config object
 * @param quote_ws_url  Quote WebSocket URL
 */
void lb_config_set_quote_ws_url(struct lb_config_t *config, const char *quote_ws_url);

/**
 * Set the Trade WebSocket endpoint URL
 *
 * @param config        Config object
 * @param trade_ws_url  Trade WebSocket URL
 */
void lb_config_set_trade_ws_url(struct lb_config_t *config, const char *trade_ws_url);

/**
 * Set the language identifier
 *
 * @param config    Config object
 * @param language  Language identifier
 */
void lb_config_set_language(struct lb_config_t *config, enum lb_language_t language);

/**
 * Enable overnight quote
 *
 * @param config  Config object
 */
void lb_config_enable_overnight(struct lb_config_t *config);

/**
 * Set the push candlestick mode
 *
 * @param config  Config object
 * @param mode    Push candlestick mode
 */
void lb_config_set_push_candlestick_mode(struct lb_config_t *config,
                                         enum lb_push_candlestick_mode_t mode);

/**
 * Set the transport used by the quote pull APIs
 *
 * Default: `QuoteTransport_WebSocket` (or `LONGBRIDGE_QUOTE_TRANSPORT` =
 * `ws` / `http`)
 *
 * @param config     Config object
 * @param transport  Quote transport
 */
void lb_config_set_quote_transport(struct lb_config_t *config, enum lb_quote_transport_t transport);

/**
 * Disable printing of quote packages on connection
 *
 * @param config  Config object
 */
void lb_config_disable_print_quote_packages(struct lb_config_t *config);

/**
 * Enable paper trading mode.
 *
 * When enabled, all API calls target the paper trading (simulation)
 * environment.  The server validates the token: if it belongs to a real-money
 * account the server returns an error.
 *
 * When disabled (the default) the server imposes no restrictions — both
 * paper trading and real-money accounts are accepted.
 *
 * Paper trading users should call this function as a safety guard.
 *
 * @param config  Config object
 */
void lb_config_enable_papertrading(struct lb_config_t *config);

/**
 * Set the log file path
 *
 * @param config    Config object
 * @param log_path  Path for log files
 */
void lb_config_set_log_path(struct lb_config_t *config, const char *log_path);

/**
 * Gets a new `access_token`
 *
 * This function is only available when using **Legacy API Key**
 * authentication (i.e. `lb_config_from_apikey`). It is not supported for
 * OAuth 2.0 mode.
 *
 * @param config      Config object
 * @param expired_at  Unix timestamp for token expiry. Pass `0` to use the
 *                    default (90 days from now).
 * @param callback    Callback function; on success `res->data` is a
 *                    `const char*` access token (valid only within the
 *                    callback body).
 * @param userdata    Opaque pointer forwarded to the callback
 */
void lb_config_refresh_access_token(struct lb_config_t *config,
                                    int64_t expired_at,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Free the config object
 */
void lb_config_free(struct lb_config_t *config);

/**
 * Create a new `ContentContext`
 *
 * @param config  Config object
 * @return A new content context
 */
const struct lb_content_context_t *lb_content_context_new(const struct lb_config_t *config);

/**
 * Retain the content context (increment reference count)
 */
void lb_content_context_retain(const struct lb_content_context_t *ctx);

/**
 * Release the content context (decrement reference count)
 */
void lb_content_context_release(const struct lb_content_context_t *ctx);

/**
 * Get topics created by the current authenticated user
 *
 * @param ctx         Content context
 * @param page        Page number (0 = default 1)
 * @param size        Records per page, range 1~500 (0 = default 50)
 * @param topic_type  Filter by content type: "article" or "post" (NULL = all)
 * @param callback    Async callback
 * @param userdata    User data passed to the callback
 */
void lb_content_context_my_topics(const struct lb_content_context_t *ctx,
                                  int32_t page,
                                  int32_t size,
                                  const char *topic_type,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Create a new topic
 *
 * @param ctx          Content context
 * @param title        Topic title (required)
 * @param body         Topic body in Markdown format (required)
 * @param topic_type   Type: "article" or "post" (NULL = "post")
 * @param tickers      Related stock tickers array (NULL = none)
 * @param num_tickers  Number of tickers
 * @param hashtags     Hashtag names array (NULL = none)
 * @param num_hashtags Number of hashtags
 * @param callback     Async callback
 * @param userdata     User data passed to the callback
 */
void lb_content_context_create_topic(const struct lb_content_context_t *ctx,
                                     const char *title,
                                     const char *body,
                                     const char *topic_type,
                                     const char *const *tickers,
                                     uintptr_t num_tickers,
                                     const char *const *hashtags,
                                     uintptr_t num_hashtags,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get discussion topics list for a symbol
 *
 * @param ctx       Content context
 * @param symbol    Security symbol (e.g. "700.HK")
 * @param callback  Async callback
 * @param userdata  User data passed to the callback
 */
void lb_content_context_topics(const struct lb_content_context_t *ctx,
                               const char *symbol,
                               lb_async_callback_t callback,
                               void *userdata);

/**
 * Get news list for a symbol
 *
 * @param ctx       Content context
 * @param symbol    Security symbol (e.g. "700.HK")
 * @param callback  Async callback
 * @param userdata  User data passed to the callback
 */
void lb_content_context_news(const struct lb_content_context_t *ctx,
                             const char *symbol,
                             lb_async_callback_t callback,
                             void *userdata);

const struct lb_dca_context_t *lb_dca_context_new(const struct lb_config_t *config);

void lb_dca_context_retain(const struct lb_dca_context_t *ctx);

void lb_dca_context_release(const struct lb_dca_context_t *ctx);

/**
 * List DCA plans (status: 0=Active,1=Suspended,2=Finished,-1=all).
 * Returns `CDcaList`.
 */
void lb_dca_context_list(const struct lb_dca_context_t *ctx,
                         int32_t status,
                         lb_async_callback_t callback,
                         void *userdata);

/**
 * Get DCA stats. Returns `CDcaStats`.
 */
void lb_dca_context_stats(const struct lb_dca_context_t *ctx,
                          lb_async_callback_t callback,
                          void *userdata);

/**
 * Check which symbols support DCA. Returns `CDcaSupportList`.
 */
void lb_dca_context_check_support(const struct lb_dca_context_t *ctx,
                                  const char *const *symbols,
                                  uintptr_t num_symbols,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Pause a DCA plan. Returns no data (empty response).
 */
void lb_dca_context_pause(const struct lb_dca_context_t *ctx,
                          const char *plan_id,
                          lb_async_callback_t callback,
                          void *userdata);

/**
 * Resume a DCA plan. Returns no data (empty response).
 */
void lb_dca_context_resume(const struct lb_dca_context_t *ctx,
                           const char *plan_id,
                           lb_async_callback_t callback,
                           void *userdata);

/**
 * Stop a DCA plan. Returns no data (empty response).
 */
void lb_dca_context_stop(const struct lb_dca_context_t *ctx,
                         const char *plan_id,
                         lb_async_callback_t callback,
                         void *userdata);

/**
 * Calculate next projected trade date. Returns `CDcaCalcDateResult`.
 * day_of_month: 0 = not set; 1–28 = day of month for monthly plans.
 */
void lb_dca_context_calc_date(const struct lb_dca_context_t *ctx,
                              const char *symbol,
                              enum lb_dca_frequency_t frequency,
                              const char *day_of_week,
                              uint32_t day_of_month,
                              lb_async_callback_t callback,
                              void *userdata);

/**
 * Get DCA execution history for a plan. Returns `CDcaHistoryResponse`.
 */
void lb_dca_context_history(const struct lb_dca_context_t *ctx,
                            const char *plan_id,
                            int32_t page,
                            int32_t limit,
                            lb_async_callback_t callback,
                            void *userdata);

/**
 * Update advance reminder hours. `hours` must be `"1"`, `"6"`, or `"12"`.
 */
void lb_dca_context_set_reminder(const struct lb_dca_context_t *ctx,
                                 const char *hours,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Create a new DCA plan. Returns `CDcaCreateResult`.
 * day_of_week: optional (e.g. "Mon"), pass NULL if not applicable
 * day_of_month: 0 = not set
 */
void lb_dca_context_create(const struct lb_dca_context_t *ctx,
                           const char *symbol,
                           const char *amount,
                           enum lb_dca_frequency_t frequency,
                           const char *day_of_week,
                           uint32_t day_of_month,
                           bool allow_margin,
                           lb_async_callback_t callback,
                           void *userdata);

/**
 * Update an existing DCA plan. Returns `CDcaCreateResult`.
 * Pass -1 for frequency to leave unchanged; pass NULL for optional string
 * fields.
 */
void lb_dca_context_update(const struct lb_dca_context_t *ctx,
                           const char *plan_id,
                           const char *amount,
                           int32_t frequency,
                           const char *day_of_week,
                           const char *day_of_month,
                           int32_t allow_margin,
                           lb_async_callback_t callback,
                           void *userdata);

/**
 * Free the error object
 */
void lb_error_free(struct lb_error_t *error);

const char *lb_error_message(const struct lb_error_t *error);

/**
 * Returns the error code.
 *
 * For `ErrorKindHttp` it is the HTTP status, for
 * `ErrorKindOpenApi` the OpenAPI error code. For `ErrorKindOAuth`
 * it is a stable code identifying the failure:
 *
 * | Code | Meaning |
 * |------|---------|
 * | 0 | other (e.g. NULL OAuth handle) |
 * | 1 | no token available |
 * | 2 | no refresh token |
 * | 3 | token refresh failed |
 * | 4 | token revocation failed |
 * | 5 | authorization failed |
 * | 6 | authorization timeout |
 * | 7 | authorization code exchange failed |
 * | 8 | CSRF token mismatch (no longer returned) |
 * | 9 | failed to bind the callback server |
 * | 10 | failed to get the local address |
 * | 11 | callback channel closed |
 * | 12 | cannot determine the home directory |
 * | 13 | failed to read the token file |
 * | 14 | failed to parse the token file |
 * | 15 | failed to write the token file |
 * | 16 | failed to delete the token file |
 * | 17 | failed to create the token directory |
 * | 18 | failed to serialize the token |
 *
 * It is 0 when the error carries no code; check `lb_error_kind` first.
 */
int64_t lb_error_code(const struct lb_error_t *error);

enum lb_error_kind_t lb_error_kind(const struct lb_error_t *error);

const struct lb_fund_context_t *lb_fund_context_new(const struct lb_config_t *config);

void lb_fund_context_retain(const struct lb_fund_context_t *ctx);

void lb_fund_context_release(const struct lb_fund_context_t *ctx);

/**
 * Get the hot-selling fund list
 */
void lb_fund_context_hot_funds(const struct lb_fund_context_t *ctx,
                               lb_async_callback_t callback,
                               void *userdata);

/**
 * Get the fund list
 *
 * @param[in] opts Options for get funds request (can be null)
 */
void lb_fund_context_funds(const struct lb_fund_context_t *ctx,
                           const struct lb_get_funds_options_t *opts,
                           lb_async_callback_t callback,
                           void *userdata);

/**
 * Get the fund list filter options
 */
void lb_fund_context_filters(const struct lb_fund_context_t *ctx,
                             lb_async_callback_t callback,
                             void *userdata);

/**
 * Get fund detail
 */
void lb_fund_context_detail(const struct lb_fund_context_t *ctx,
                            const char *counter_id,
                            lb_async_callback_t callback,
                            void *userdata);

/**
 * Get fund analysis (level 1)
 *
 * @param[in] opts Options for the analysis request (can be null)
 */
void lb_fund_context_analysis(const struct lb_fund_context_t *ctx,
                              const char *counter_id,
                              const struct lb_get_fund_analysis_options_t *opts,
                              lb_async_callback_t callback,
                              void *userdata);

/**
 * Get fund analysis detail (level 2)
 *
 * @param[in] opts Options for the analysis request (can be null)
 */
void lb_fund_context_analysis_detail(const struct lb_fund_context_t *ctx,
                                     const char *counter_id,
                                     const struct lb_get_fund_analysis_options_t *opts,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get fund trend chart
 *
 * @param[in] opts Options for the trend request (can be null)
 */
void lb_fund_context_trend(const struct lb_fund_context_t *ctx,
                           const char *counter_id,
                           const struct lb_get_fund_analysis_options_t *opts,
                           lb_async_callback_t callback,
                           void *userdata);

/**
 * Get fund annual returns
 *
 * @param[in] opts Paging options (can be null)
 */
void lb_fund_context_annual_returns(const struct lb_fund_context_t *ctx,
                                    const char *counter_id,
                                    const struct lb_fund_page_options_t *opts,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Get fund quarterly returns
 *
 * @param[in] opts Paging options (can be null)
 */
void lb_fund_context_quarterly_returns(const struct lb_fund_context_t *ctx,
                                       const char *counter_id,
                                       const struct lb_fund_page_options_t *opts,
                                       lb_async_callback_t callback,
                                       void *userdata);

/**
 * Get fund performance figures
 */
void lb_fund_context_performance(const struct lb_fund_context_t *ctx,
                                 const char *counter_id,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Get fund performance comparison
 *
 * @param[in] opts Options for the comparison request (can be null)
 */
void lb_fund_context_performance_comparison(const struct lb_fund_context_t *ctx,
                                            const char *counter_id,
                                            const struct lb_get_fund_analysis_options_t *opts,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Get fund latest net value
 */
void lb_fund_context_nav(const struct lb_fund_context_t *ctx,
                         const char *counter_id,
                         lb_async_callback_t callback,
                         void *userdata);

/**
 * Get fund historical net value (paged)
 *
 * @param[in] opts Paging options (can be null)
 */
void lb_fund_context_nav_history(const struct lb_fund_context_t *ctx,
                                 const char *counter_id,
                                 const struct lb_fund_page_options_t *opts,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Get fund historical net value by relative time range
 *
 * @param[in] opts Net-value range options (can be null)
 */
void lb_fund_context_nav_range(const struct lb_fund_context_t *ctx,
                               const char *counter_id,
                               const struct lb_fund_nav_range_options_t *opts,
                               lb_async_callback_t callback,
                               void *userdata);

/**
 * Get a fund's top-10 holdings
 *
 * @param[in] opts Options for the holdings request (can be null)
 */
void lb_fund_context_holdings(const struct lb_fund_context_t *ctx,
                              const char *counter_id,
                              const struct lb_get_fund_holdings_options_t *opts,
                              lb_async_callback_t callback,
                              void *userdata);

/**
 * Get the stocks held by a fund (reverse lookup)
 *
 * @param[in] opts Options for the stock-holdings request (can be null)
 */
void lb_fund_context_stock_holdings(const struct lb_fund_context_t *ctx,
                                    const char *counter_id,
                                    const struct lb_get_fund_stock_holdings_options_t *opts,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Get the user's fund positions overview
 *
 * @param[in] opts Options for the positions request (can be null)
 */
void lb_fund_context_positions(const struct lb_fund_context_t *ctx,
                               const struct lb_fund_positions_options_t *opts,
                               lb_async_callback_t callback,
                               void *userdata);

/**
 * Get the user's single fund position detail
 *
 * @param[in] opts Options for the position request (can be null)
 */
void lb_fund_context_position(const struct lb_fund_context_t *ctx,
                              const char *counter_id,
                              const struct lb_get_fund_position_options_t *opts,
                              lb_async_callback_t callback,
                              void *userdata);

/**
 * Get the performance figures of a held fund
 */
void lb_fund_context_position_performance(const struct lb_fund_context_t *ctx,
                                          const char *counter_id,
                                          lb_async_callback_t callback,
                                          void *userdata);

/**
 * Get the cumulative-profit series of a held fund
 *
 * @param[in] opts Options for the profits request (can be null)
 */
void lb_fund_context_position_profits(const struct lb_fund_context_t *ctx,
                                      const char *counter_id,
                                      const struct lb_get_fund_position_profits_options_t *opts,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get the net-value history of a held fund
 *
 * @param[in] opts Net-value range options (can be null)
 */
void lb_fund_context_position_nav(const struct lb_fund_context_t *ctx,
                                  const char *counter_id,
                                  const struct lb_fund_nav_range_options_t *opts,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Get the dividend records of a held fund
 *
 * @param[in] opts Options for the dividends request (can be null)
 */
void lb_fund_context_position_dividends(const struct lb_fund_context_t *ctx,
                                        const char *counter_id,
                                        const struct lb_get_fund_position_dividends_options_t *opts,
                                        lb_async_callback_t callback,
                                        void *userdata);

/**
 * Get the user's fund orders
 *
 * @param[in] opts Options for the orders request (can be null)
 */
void lb_fund_context_orders(const struct lb_fund_context_t *ctx,
                            const struct lb_get_fund_orders_options_t *opts,
                            lb_async_callback_t callback,
                            void *userdata);

/**
 * Get a fund order detail
 */
void lb_fund_context_order(const struct lb_fund_context_t *ctx,
                           int64_t order_id,
                           lb_async_callback_t callback,
                           void *userdata);

/**
 * Get the user's fund transactions (cash-flow records)
 *
 * @param[in] opts Options for the transactions request (can be null)
 */
void lb_fund_context_transactions(const struct lb_fund_context_t *ctx,
                                  const struct lb_get_fund_transactions_options_t *opts,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Validate a fund order before submitting
 *
 * @param[in] opts Options for the validate request
 */
void lb_fund_context_validate_order(const struct lb_fund_context_t *ctx,
                                    const struct lb_validate_fund_order_options_t *opts,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Submit a fund order (buy / sell)
 *
 * @param[in] opts Options for the submit request
 */
void lb_fund_context_submit_order(const struct lb_fund_context_t *ctx,
                                  const struct lb_submit_fund_order_options_t *opts,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Cancel (withdraw) a fund order
 */
void lb_fund_context_cancel_order(const struct lb_fund_context_t *ctx,
                                  int64_t order_id,
                                  lb_async_callback_t callback,
                                  void *userdata);

const struct lb_fundamental_context_t *lb_fundamental_context_new(const struct lb_config_t *config);

void lb_fundamental_context_retain(const struct lb_fundamental_context_t *ctx);

void lb_fundamental_context_release(const struct lb_fundamental_context_t *ctx);

/**
 * Get financial reports — returns `CFinancialReports` (list_json is JSON
 * string)
 *
 * @param kind   report kind enum value
 * @param period 0=af, 1=saf, 2=q1, 3=q2, 4=q3, 5=qf, -1=none
 */
void lb_fundamental_context_financial_report(const struct lb_fundamental_context_t *ctx,
                                             const char *symbol,
                                             enum lb_financial_report_kind_t kind,
                                             int32_t period,
                                             lb_async_callback_t callback,
                                             void *userdata);

/**
 * Get analyst ratings. Returns `CInstitutionRating`.
 */
void lb_fundamental_context_institution_rating(const struct lb_fundamental_context_t *ctx,
                                               const char *symbol,
                                               lb_async_callback_t callback,
                                               void *userdata);

/**
 * Get analyst rating detail. Returns `CInstitutionRatingDetail`.
 */
void lb_fundamental_context_institution_rating_detail(const struct lb_fundamental_context_t *ctx,
                                                      const char *symbol,
                                                      lb_async_callback_t callback,
                                                      void *userdata);

/**
 * Get dividend history. Returns `CDividendList`.
 */
void lb_fundamental_context_dividend(const struct lb_fundamental_context_t *ctx,
                                     const char *symbol,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get detailed dividend information. Returns `CDividendList`.
 */
void lb_fundamental_context_dividend_detail(const struct lb_fundamental_context_t *ctx,
                                            const char *symbol,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Get EPS forecasts. Returns `CForecastEps`.
 */
void lb_fundamental_context_forecast_eps(const struct lb_fundamental_context_t *ctx,
                                         const char *symbol,
                                         lb_async_callback_t callback,
                                         void *userdata);

/**
 * Get valuation metrics. Returns `CValuationData`.
 */
void lb_fundamental_context_valuation(const struct lb_fundamental_context_t *ctx,
                                      const char *symbol,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get historical valuation data. Returns `CValuationHistoryResponse`.
 */
void lb_fundamental_context_valuation_history(const struct lb_fundamental_context_t *ctx,
                                              const char *symbol,
                                              lb_async_callback_t callback,
                                              void *userdata);

/**
 * Get company overview. Returns `CCompanyOverview`.
 */
void lb_fundamental_context_company(const struct lb_fundamental_context_t *ctx,
                                    const char *symbol,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Get major shareholders. Returns `CShareholderList`.
 */
void lb_fundamental_context_shareholder(const struct lb_fundamental_context_t *ctx,
                                        const char *symbol,
                                        lb_async_callback_t callback,
                                        void *userdata);

/**
 * Get fund and ETF holders. Returns `CFundHolders`.
 */
void lb_fundamental_context_fund_holder(const struct lb_fundamental_context_t *ctx,
                                        const char *symbol,
                                        lb_async_callback_t callback,
                                        void *userdata);

/**
 * Get corporate actions. Returns `CCorpActions`.
 */
void lb_fundamental_context_corp_action(const struct lb_fundamental_context_t *ctx,
                                        const char *symbol,
                                        lb_async_callback_t callback,
                                        void *userdata);

/**
 * Get investor relations data. Returns `CInvestRelations`.
 */
void lb_fundamental_context_invest_relation(const struct lb_fundamental_context_t *ctx,
                                            const char *symbol,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Get operating metrics. Returns `COperatingList`.
 */
void lb_fundamental_context_operating(const struct lb_fundamental_context_t *ctx,
                                      const char *symbol,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get consensus estimates. Returns `CFinancialConsensus`.
 */
void lb_fundamental_context_consensus(const struct lb_fundamental_context_t *ctx,
                                      const char *symbol,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get industry valuation. Returns `CIndustryValuationList`.
 */
void lb_fundamental_context_industry_valuation(const struct lb_fundamental_context_t *ctx,
                                               const char *symbol,
                                               lb_async_callback_t callback,
                                               void *userdata);

/**
 * Get industry valuation distribution. Returns `CIndustryValuationDist`.
 *
 * @deprecated the industry valuation distribution API is being taken offline;
 * this will be removed in the next major version.
 */
void lb_fundamental_context_industry_valuation_dist(const struct lb_fundamental_context_t *ctx,
                                                    const char *symbol,
                                                    lb_async_callback_t callback,
                                                    void *userdata);

/**
 * Get executive info. Returns `CExecutiveList`.
 */
void lb_fundamental_context_executive(const struct lb_fundamental_context_t *ctx,
                                      const char *symbol,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get buyback data. Returns `CBuybackData`.
 */
void lb_fundamental_context_buyback(const struct lb_fundamental_context_t *ctx,
                                    const char *symbol,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Get ranked list of top shareholders. Returns `CShareholderTopResponse`.
 */
void lb_fundamental_context_shareholder_top(const struct lb_fundamental_context_t *ctx,
                                            const char *symbol,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Get holding history and detail for one shareholder. Returns
 * `CShareholderDetailResponse`.
 */
void lb_fundamental_context_shareholder_detail(const struct lb_fundamental_context_t *ctx,
                                               const char *symbol,
                                               int64_t object_id,
                                               lb_async_callback_t callback,
                                               void *userdata);

/**
 * Get current business segment breakdown for a security.
 * Returns `CBusinessSegments`.
 */
void lb_fundamental_context_business_segments(const struct lb_fundamental_context_t *ctx,
                                              const char *symbol,
                                              lb_async_callback_t callback,
                                              void *userdata);

/**
 * Get historical business segment breakdowns for a security.
 * Returns `CBusinessSegmentsHistory`.
 * Pass NULL for `report` and/or `cate` to omit those filters.
 */
void lb_fundamental_context_business_segments_history(const struct lb_fundamental_context_t *ctx,
                                                      const char *symbol,
                                                      const char *report,
                                                      const char *cate,
                                                      lb_async_callback_t callback,
                                                      void *userdata);

/**
 * Get historical institutional rating views for a security.
 * Returns `CInstitutionRatingViews`.
 */
void lb_fundamental_context_institution_rating_views(const struct lb_fundamental_context_t *ctx,
                                                     const char *symbol,
                                                     lb_async_callback_t callback,
                                                     void *userdata);

/**
 * Get industry rank for a market.
 * Returns `CIndustryRankResponse`.
 */
void lb_fundamental_context_industry_rank(const struct lb_fundamental_context_t *ctx,
                                          enum lb_market_t market,
                                          enum lb_industry_rank_indicator_t indicator,
                                          enum lb_industry_rank_sort_type_t sort_type,
                                          uint32_t limit,
                                          lb_async_callback_t callback,
                                          void *userdata);

/**
 * Get the industry peer chain for a security or industry.
 * Returns `CIndustryPeersResponse`.
 * Pass NULL for `industry_id` to omit it.
 */
void lb_fundamental_context_industry_peers(const struct lb_fundamental_context_t *ctx,
                                           const char *symbol,
                                           const char *market,
                                           const char *industry_id,
                                           lb_async_callback_t callback,
                                           void *userdata);

/**
 * Get a financial report snapshot for a security.
 * Returns `CFinancialReportSnapshot`.
 * Pass NULL for `report`, `fiscal_year_str`, and/or `fiscal_period` to omit
 * them. `fiscal_year_str` should be a decimal integer string (e.g. `"2024"`).
 */
void lb_fundamental_context_financial_report_snapshot(const struct lb_fundamental_context_t *ctx,
                                                      const char *symbol,
                                                      const char *report,
                                                      const char *fiscal_year_str,
                                                      const char *fiscal_period,
                                                      lb_async_callback_t callback,
                                                      void *userdata);

/**
 * Get valuation comparison between a security and optional peers.
 * Returns `CValuationComparisonResponse`.
 * Pass NULL for `comparison_symbols` to skip peer comparison.
 */
void lb_fundamental_context_valuation_comparison(const struct lb_fundamental_context_t *ctx,
                                                 const char *symbol,
                                                 const char *currency,
                                                 const char *const *comparison_symbols,
                                                 uintptr_t num_comparison_symbols,
                                                 lb_async_callback_t callback,
                                                 void *userdata);

/**
 * Get ETF asset allocation (holdings / regional / asset class / industry).
 * Returns `CAssetAllocationResponse`.
 */
void lb_fundamental_context_etf_asset_allocation(const struct lb_fundamental_context_t *ctx,
                                                 const char *symbol,
                                                 lb_async_callback_t callback,
                                                 void *userdata);

const struct lb_grid_context_t *lb_grid_context_new(const struct lb_config_t *config);

void lb_grid_context_retain(const struct lb_grid_context_t *ctx);

void lb_grid_context_release(const struct lb_grid_context_t *ctx);

/**
 * Submit a grid trading order
 *
 * @param[in] opts Options for submit grid order request
 */
void lb_grid_context_submit(const struct lb_grid_context_t *ctx,
                            const struct lb_submit_grid_order_options_t *opts,
                            lb_async_callback_t callback,
                            void *userdata);

/**
 * Replace (modify) a grid trading order
 *
 * @param[in] opts Options for replace grid order request
 */
void lb_grid_context_replace(const struct lb_grid_context_t *ctx,
                             const struct lb_replace_grid_order_options_t *opts,
                             lb_async_callback_t callback,
                             void *userdata);

/**
 * Get grid trading orders (paged list)
 *
 * @param[in] opts Options for get grid orders request (can be null)
 */
void lb_grid_context_list(const struct lb_grid_context_t *ctx,
                          const struct lb_get_grid_orders_options_t *opts,
                          lb_async_callback_t callback,
                          void *userdata);

/**
 * Query grid trading orders by IDs
 *
 * @param[in] opts Options for get grid orders by ids request
 */
void lb_grid_context_list_by_ids(const struct lb_grid_context_t *ctx,
                                 const struct lb_get_grid_orders_by_ids_options_t *opts,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Get grid trading order detail (and paged history)
 *
 * @param[in] opts Options for get grid order detail request
 */
void lb_grid_context_detail(const struct lb_grid_context_t *ctx,
                            const struct lb_get_grid_order_detail_options_t *opts,
                            lb_async_callback_t callback,
                            void *userdata);

/**
 * Get grid trading trigger history
 *
 * @param[in] opts Options for get grid trigger history request
 */
void lb_grid_context_trigger_history(const struct lb_grid_context_t *ctx,
                                     const struct lb_get_grid_trigger_history_options_t *opts,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Cancel a grid trading order
 */
void lb_grid_context_cancel(const struct lb_grid_context_t *ctx,
                            const char *order_id,
                            lb_async_callback_t callback,
                            void *userdata);

/**
 * Suspend a grid trading order
 */
void lb_grid_context_suspend(const struct lb_grid_context_t *ctx,
                             const char *order_id,
                             lb_async_callback_t callback,
                             void *userdata);

/**
 * Restart a grid trading order
 */
void lb_grid_context_restart(const struct lb_grid_context_t *ctx,
                             const char *order_id,
                             lb_async_callback_t callback,
                             void *userdata);

/**
 * Get the security (symbol) info used to build a grid order (lot size,
 * authorization flag, settlement currency, etc.).
 */
void lb_grid_context_symbol_info(const struct lb_grid_context_t *ctx,
                                 const char *symbol,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Create a HTTP client using API Key authentication
 *
 * @param http_url     HTTP endpoint URL, or NULL to use the default
 * @param app_key      App key
 * @param app_secret   App secret
 * @param access_token Access token
 */
struct lb_http_client_t *lb_http_client_from_apikey(const char *http_url,
                                                    const char *app_key,
                                                    const char *app_secret,
                                                    const char *access_token);

/**
 * Free the http client
 */
void lb_http_client_free(struct lb_http_client_t *http_client);

/**
 * Create a new `HttpClient` from environment variables (API Key mode)
 *
 * It first reads the `.env` file in the current directory.
 *
 * # Variables
 *
 * - `LONGBRIDGE_HTTP_URL` - HTTP endpoint url
 * - `LONGBRIDGE_APP_KEY` - App key
 * - `LONGBRIDGE_APP_SECRET` - App secret
 * - `LONGBRIDGE_ACCESS_TOKEN` - Access token
 */
struct lb_http_client_t *lb_http_client_from_apikey_env(struct lb_error_t **error);

/**
 * Create a new `HttpClient` from an OAuth 2.0 client
 *
 * @param oauth     OAuth 2.0 client obtained from `lb_oauth_new`
 * @param http_url  HTTP endpoint URL, or NULL to use the default
 */
struct lb_http_client_t *lb_http_client_from_oauth(const struct lb_oauth_t *oauth,
                                                   const char *http_url);

/**
 * Performs a HTTP request
 */
void lb_http_client_request(struct lb_http_client_t *http_client,
                            const char *method,
                            const char *path,
                            const struct lb_http_header_t *headers,
                            const char *request_body,
                            lb_async_callback_t callback,
                            void *userdata);

/**
 * Free the HTTP result
 */
void lb_http_result_free(struct lb_http_result_t *http_result);

const char *lb_http_result_response_body(const struct lb_http_result_t *http_result);

/**
 * Create a new `MarketContext`
 */
const struct lb_market_context_t *lb_market_context_new(const struct lb_config_t *config);

/**
 * Retain the market context
 */
void lb_market_context_retain(const struct lb_market_context_t *ctx);

/**
 * Release the market context
 */
void lb_market_context_release(const struct lb_market_context_t *ctx);

/**
 * Get market trading status
 *
 * Returns `CMarketStatusResponse`
 */
void lb_market_context_market_status(const struct lb_market_context_t *ctx,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get top broker holdings
 *
 * Returns `CBrokerHoldingTop`
 */
void lb_market_context_broker_holding(const struct lb_market_context_t *ctx,
                                      const char *symbol,
                                      enum lb_broker_holding_period_t period,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get full broker holding details
 * Returns `CBrokerHoldingDetail`
 */
void lb_market_context_broker_holding_detail(const struct lb_market_context_t *ctx,
                                             const char *symbol,
                                             lb_async_callback_t callback,
                                             void *userdata);

/**
 * Get daily broker holding history
 * Returns `CBrokerHoldingDailyHistory`
 */
void lb_market_context_broker_holding_daily(const struct lb_market_context_t *ctx,
                                            const char *symbol,
                                            const char *broker_id,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Get A/H premium K-lines
 *
 * @param count   Number of K-lines
 * Returns `CAhPremiumKlines`
 */
void lb_market_context_ah_premium(const struct lb_market_context_t *ctx,
                                  const char *symbol,
                                  enum lb_ah_premium_period_t period,
                                  uint32_t count,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Get A/H premium intraday data
 * Returns `CAhPremiumIntraday`
 */
void lb_market_context_ah_premium_intraday(const struct lb_market_context_t *ctx,
                                           const char *symbol,
                                           lb_async_callback_t callback,
                                           void *userdata);

/**
 * Get trade statistics
 * Returns `CTradeStatsResponse`
 */
void lb_market_context_trade_stats(const struct lb_market_context_t *ctx,
                                   const char *symbol,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get market anomaly alerts
 * Returns `CAnomalyResponse`
 */
void lb_market_context_anomaly(const struct lb_market_context_t *ctx,
                               const char *market,
                               lb_async_callback_t callback,
                               void *userdata);

/**
 * Get index constituent stocks
 * Returns `CIndexConstituents`
 */
void lb_market_context_constituent(const struct lb_market_context_t *ctx,
                                   const char *symbol,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get top movers (stocks with unusual price movements) across one or more
 * markets. Pass markets as a NULL-terminated array of C strings.
 * Returns `CTopMoversResponse`.
 */
void lb_market_context_top_movers(const struct lb_market_context_t *ctx,
                                  const char *const *markets,
                                  uintptr_t num_markets,
                                  uint32_t sort,
                                  const char *date,
                                  uint32_t limit,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Get all available rank category keys and labels.
 * Returns `CRankCategoriesResponse`.
 */
void lb_market_context_rank_categories(const struct lb_market_context_t *ctx,
                                       lb_async_callback_t callback,
                                       void *userdata);

/**
 * Get a ranked list of securities for the given category key.
 * Returns `CRankListResponse`.
 */
void lb_market_context_rank_list(const struct lb_market_context_t *ctx,
                                 const char *key,
                                 bool need_article,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Asynchronously build an OAuth 2.0 client.
 *
 * Tries to load an existing token from
 * `~/.longbridge/openapi/tokens/<client_id>`. If the token is missing or
 * expired, starts a local callback server and calls `open_url_callback` so
 * the caller can open the authorization URL in a browser.
 *
 * @param client_id          NUL-terminated OAuth 2.0 client ID
 * @param callback_port      Local callback server port; pass 0 to use the
 *                           default (60355)
 * @param open_url_callback  Called with the authorization URL and
 *                           `open_url_userdata` during the auth flow
 * @param open_url_userdata  Opaque pointer forwarded to `open_url_callback`
 * @param callback           Async completion callback; `data` is
 *                           `*mut LbOAuth` on success (free with
 *                           `lb_oauth_free`)
 * @param userdata           Opaque pointer forwarded to `callback`
 */
void lb_oauth_new(const char *client_id,
                  uint16_t callback_port,
                  void (*open_url_callback)(const char*, void*),
                  void *open_url_userdata,
                  lb_async_callback_t callback,
                  void *userdata);

/**
 * Clone an OAuth 2.0 client object
 *
 * Increments the internal Arc reference count; the returned pointer must be
 * freed independently with `lb_oauth_free`.
 */
struct lb_oauth_t *lb_oauth_clone(const struct lb_oauth_t *oauth);

/**
 * Free an OAuth 2.0 client object
 */
void lb_oauth_free(struct lb_oauth_t *oauth);

/**
 * Asynchronously revoke the current token on the server (RFC 7009)
 *
 * The refresh token is revoked when present, otherwise the access token.
 * Only the server is contacted; the cached token on disk is left untouched
 * (use `lb_oauth_clear` to remove it).
 *
 * @param oauth     OAuth 2.0 client; if NULL, `callback` receives an error
 * @param callback  Async completion callback; `error` is set on failure
 * @param userdata  Opaque pointer forwarded to `callback`
 */
void lb_oauth_revoke(const struct lb_oauth_t *oauth, lb_async_callback_t callback, void *userdata);

/**
 * Asynchronously clear the token locally
 *
 * Drops the in-memory token and deletes the cached token file
 * (`~/.longbridge/openapi/tokens/<client_id>`). The server is not contacted
 * (use `lb_oauth_revoke` for that).
 *
 * @param oauth     OAuth 2.0 client; if NULL, `callback` receives an error
 * @param callback  Async completion callback; `error` is set on failure
 * @param userdata  Opaque pointer forwarded to `callback`
 */
void lb_oauth_clear(const struct lb_oauth_t *oauth, lb_async_callback_t callback, void *userdata);

const struct lb_portfolio_context_t *lb_portfolio_context_new(const struct lb_config_t *config);

void lb_portfolio_context_retain(const struct lb_portfolio_context_t *ctx);

void lb_portfolio_context_release(const struct lb_portfolio_context_t *ctx);

/**
 * Get exchange rates. Returns CExchangeRates.
 *
 * AP accounts only: US data-center accounts get a region error.
 */
void lb_portfolio_context_exchange_rate(const struct lb_portfolio_context_t *ctx,
                                        lb_async_callback_t callback,
                                        void *userdata);

/**
 * Get portfolio P&L analysis. Returns `CProfitAnalysis`.
 */
void lb_portfolio_context_profit_analysis(const struct lb_portfolio_context_t *ctx,
                                          const char *start,
                                          const char *end,
                                          lb_async_callback_t callback,
                                          void *userdata);

/**
 * Get P&L by market. Returns `CProfitAnalysisByMarket`.
 */
void lb_portfolio_context_profit_analysis_by_market(const struct lb_portfolio_context_t *ctx,
                                                    const char *market,
                                                    const char *start,
                                                    const char *end,
                                                    const char *currency,
                                                    int32_t page,
                                                    int32_t size,
                                                    lb_async_callback_t callback,
                                                    void *userdata);

/**
 * Get P&L flow records for a security. Returns `CProfitAnalysisFlows`.
 */
void lb_portfolio_context_profit_analysis_flows(const struct lb_portfolio_context_t *ctx,
                                                const char *symbol,
                                                int32_t page,
                                                int32_t size,
                                                bool derivative,
                                                const char *start,
                                                const char *end,
                                                lb_async_callback_t callback,
                                                void *userdata);

/**
 * Get P&L detail for a security. Returns `CProfitAnalysisDetail`.
 */
void lb_portfolio_context_profit_analysis_detail(const struct lb_portfolio_context_t *ctx,
                                                 const char *symbol,
                                                 const char *start,
                                                 const char *end,
                                                 lb_async_callback_t callback,
                                                 void *userdata);

const struct lb_quote_context_t *lb_quote_context_new(const struct lb_config_t *config);

void lb_quote_context_retain(const struct lb_quote_context_t *ctx);

void lb_quote_context_release(const struct lb_quote_context_t *ctx);

uintptr_t lb_quote_context_ref_count(const struct lb_quote_context_t *ctx);

void lb_quote_context_set_userdata(const struct lb_quote_context_t *ctx, void *userdata);

void *lb_quote_context_userdata(const struct lb_quote_context_t *ctx);

void lb_quote_context_set_free_userdata_func(const struct lb_quote_context_t *ctx,
                                             lb_free_userdata_func_t f);

void lb_quote_context_member_id(const struct lb_quote_context_t *ctx,
                                lb_async_callback_t callback,
                                void *userdata);

void lb_quote_context_quote_level(const struct lb_quote_context_t *ctx,
                                  lb_async_callback_t callback,
                                  void *userdata);

void lb_quote_context_quote_package_details(const struct lb_quote_context_t *ctx,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Set quote callback, after receiving the quote data push, it will call back
 * to this function.
 */
void lb_quote_context_set_on_quote(const struct lb_quote_context_t *ctx,
                                   lb_quote_callback_t callback,
                                   void *userdata,
                                   lb_free_userdata_func_t free_userdata);

/**
 * Set depth callback, after receiving the depth data push, it will call
 * back to this function.
 */
void lb_quote_context_set_on_depth(const struct lb_quote_context_t *ctx,
                                   lb_depth_callback_t callback,
                                   void *userdata,
                                   lb_free_userdata_func_t free_userdata);

/**
 * Set brokers callback, after receiving the brokers data push, it will
 * call back to this function.
 */
void lb_quote_context_set_on_brokers(const struct lb_quote_context_t *ctx,
                                     lb_brokers_callback_t callback,
                                     void *userdata,
                                     lb_free_userdata_func_t free_userdata);

/**
 * Set trades callback, after receiving the trades data push, it will call
 * back to this function.
 */
void lb_quote_context_set_on_trades(const struct lb_quote_context_t *ctx,
                                    lb_trades_callback_t callback,
                                    void *userdata,
                                    lb_free_userdata_func_t free_userdata);

/**
 * Set candlestick callback, after receiving the trades data push, it will
 * call back to this function.
 */
void lb_quote_context_set_on_candlestick(const struct lb_quote_context_t *ctx,
                                         lb_candlestick_callback_t callback,
                                         void *userdata,
                                         lb_free_userdata_func_t free_userdata);

void lb_quote_context_subscribe(const struct lb_quote_context_t *ctx,
                                const char *const *symbols,
                                uintptr_t num_symbols,
                                uint8_t sub_types,
                                lb_async_callback_t callback,
                                void *userdata);

/**
 * Unsubscribe
 */
void lb_quote_context_unsubscribe(const struct lb_quote_context_t *ctx,
                                  const char *const *symbols,
                                  uintptr_t num_symbols,
                                  uint8_t sub_types,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Subscribe security candlesticks
 */
void lb_quote_context_subscribe_candlesticks(const struct lb_quote_context_t *ctx,
                                             const char *symbol,
                                             enum lb_period_t period,
                                             enum lb_trade_sessions_t trade_sessions,
                                             lb_async_callback_t callback,
                                             void *userdata);

/**
 * Unsubscribe security candlesticks
 */
void lb_quote_context_unsubscribe_candlesticks(const struct lb_quote_context_t *ctx,
                                               const char *symbol,
                                               enum lb_period_t period,
                                               lb_async_callback_t callback,
                                               void *userdata);

/**
 * Get subscription information
 */
void lb_quote_context_subscriptions(const struct lb_quote_context_t *ctx,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Get basic information of securities
 */
void lb_quote_context_static_info(const struct lb_quote_context_t *ctx,
                                  const char *const *symbols,
                                  uintptr_t num_symbols,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Get quote of securities
 */
void lb_quote_context_quote(const struct lb_quote_context_t *ctx,
                            const char *const *symbols,
                            uintptr_t num_symbols,
                            lb_async_callback_t callback,
                            void *userdata);

/**
 * Get quote of option securities
 */
void lb_quote_context_option_quote(const struct lb_quote_context_t *ctx,
                                   const char *const *symbols,
                                   uintptr_t num_symbols,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get quote of warrant securities
 */
void lb_quote_context_warrant_quote(const struct lb_quote_context_t *ctx,
                                    const char *const *symbols,
                                    uintptr_t num_symbols,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Get security depth
 */
void lb_quote_context_depth(const struct lb_quote_context_t *ctx,
                            const char *symbol,
                            lb_async_callback_t callback,
                            void *userdata);

/**
 * Get security brokers
 */
void lb_quote_context_brokers(const struct lb_quote_context_t *ctx,
                              const char *symbol,
                              lb_async_callback_t callback,
                              void *userdata);

/**
 * Get participants
 */
void lb_quote_context_participants(const struct lb_quote_context_t *ctx,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get security trades
 */
void lb_quote_context_trades(const struct lb_quote_context_t *ctx,
                             const char *symbol,
                             uintptr_t count,
                             lb_async_callback_t callback,
                             void *userdata);

/**
 * Get security intraday lines
 */
void lb_quote_context_intraday(const struct lb_quote_context_t *ctx,
                               const char *symbol,
                               enum lb_trade_sessions_t trade_sessions,
                               lb_async_callback_t callback,
                               void *userdata);

/**
 * Get security candlesticks
 */
void lb_quote_context_candlesticks(const struct lb_quote_context_t *ctx,
                                   const char *symbol,
                                   enum lb_period_t period,
                                   uintptr_t count,
                                   enum lb_adjust_type_t adjust_type,
                                   enum lb_trade_sessions_t trade_sessions,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get security history candlesticks by offset
 */
void lb_quote_context_history_candlesticks_by_offset(const struct lb_quote_context_t *ctx,
                                                     const char *symbol,
                                                     enum lb_period_t period,
                                                     enum lb_adjust_type_t adjust_type,
                                                     bool forward,
                                                     const struct lb_datetime_t *time,
                                                     uintptr_t count,
                                                     enum lb_trade_sessions_t trade_sessions,
                                                     lb_async_callback_t callback,
                                                     void *userdata);

/**
 * Get security history candlesticks by date
 */
void lb_quote_context_history_candlesticks_by_date(const struct lb_quote_context_t *ctx,
                                                   const char *symbol,
                                                   enum lb_period_t period,
                                                   enum lb_adjust_type_t adjust_type,
                                                   const struct lb_date_t *start,
                                                   const struct lb_date_t *end,
                                                   enum lb_trade_sessions_t trade_sessions,
                                                   lb_async_callback_t callback,
                                                   void *userdata);

/**
 * Get option chain expiry date list
 */
void lb_quote_context_option_chain_expiry_date_list(const struct lb_quote_context_t *ctx,
                                                    const char *symbol,
                                                    lb_async_callback_t callback,
                                                    void *userdata);

/**
 * Get the option contract list of an underlying security for a given expiry
 * date
 *
 * Every contract is an independent entry: calls and puts are not paired, so a
 * strike price that is listed on one side only yields a single entry.
 *
 * `standard_only` filters out the legacy contracts produced by corporate
 * actions. `true` returns standard contracts only; `false` returns everything,
 * including the contracts carrying `OptionStandardAttrOld`.
 */
void lb_quote_context_option_chain_info_by_date(const struct lb_quote_context_t *ctx,
                                                const char *symbol,
                                                const struct lb_date_t *expiry_date,
                                                bool standard_only,
                                                lb_async_callback_t callback,
                                                void *userdata);

/**
 * Get warrant issuers
 */
void lb_quote_context_warrant_issuers(const struct lb_quote_context_t *ctx,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Query warrant list
 */
void lb_quote_context_warrant_list(const struct lb_quote_context_t *ctx,
                                   const char *symbol,
                                   enum lb_warrant_sort_by_t sort_by,
                                   enum lb_sort_order_type_t sort_order,
                                   const enum lb_warrant_type_t *warrant_type,
                                   uintptr_t num_warrant_type,
                                   const int32_t *issuer,
                                   uintptr_t num_issuer,
                                   const enum lb_filter_warrant_expiry_date_t *expiry_date,
                                   uintptr_t num_expiry_date,
                                   const enum lb_filter_warrant_in_out_bounds_type_t *price_type,
                                   uintptr_t num_price_type,
                                   const enum lb_warrant_status_t *status,
                                   uintptr_t num_status,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get trading session of the day
 */
void lb_quote_context_trading_session(const struct lb_quote_context_t *ctx,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get market trading days
 */
void lb_quote_context_trading_days(const struct lb_quote_context_t *ctx,
                                   enum lb_market_t market,
                                   const struct lb_date_t *begin,
                                   const struct lb_date_t *end,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get capital flow intraday
 */
void lb_quote_context_capital_flow(const struct lb_quote_context_t *ctx,
                                   const char *symbol,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get capital distribution
 */
void lb_quote_context_capital_distribution(const struct lb_quote_context_t *ctx,
                                           const char *symbol,
                                           lb_async_callback_t callback,
                                           void *userdata);

/**
 * Get calc indexes
 */
void lb_quote_context_calc_indexes(const struct lb_quote_context_t *ctx,
                                   const char *const *symbols,
                                   uintptr_t num_symbols,
                                   const enum lb_calc_index_t *indexes,
                                   uintptr_t num_indexes,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get watchlist
 */
void lb_quote_context_watchlist(const struct lb_quote_context_t *ctx,
                                lb_async_callback_t callback,
                                void *userdata);

/**
 * Create watchlist group
 */
void lb_quote_context_create_watchlist_group(const struct lb_quote_context_t *ctx,
                                             const struct lb_create_watchlist_group_t *req,
                                             lb_async_callback_t callback,
                                             void *userdata);

/**
 * Delete watchlist group
 */
void lb_quote_context_delete_watchlist_group(const struct lb_quote_context_t *ctx,
                                             int64_t id,
                                             bool purge,
                                             lb_async_callback_t callback,
                                             void *userdata);

/**
 * Update pinned watchlist securities (mode: 0=add, 1=remove)
 */
void lb_quote_context_update_pinned(const struct lb_quote_context_t *ctx,
                                    int32_t mode,
                                    const char *const *securities,
                                    uintptr_t num_securities,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Create watchlist group
 */
void lb_quote_context_update_watchlist_group(const struct lb_quote_context_t *ctx,
                                             const struct lb_update_watchlist_group_t *req,
                                             lb_async_callback_t callback,
                                             void *userdata);

/**
 * Get quote of securities
 *
 * Get real-time quotes of the subscribed symbols, it always returns the data
 * in the local storage.
 */
void lb_quote_context_realtime_quote(const struct lb_quote_context_t *ctx,
                                     const char *const *symbols,
                                     uintptr_t num_symbols,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get real-time depth
 *
 * Get real-time depth of the subscribed symbols, it always returns the data in
 * the local storage.
 */
void lb_quote_context_realtime_depth(const struct lb_quote_context_t *ctx,
                                     const char *symbol,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get real-time trades
 *
 * Get real-time trades of the subscribed symbols, it always returns the data
 * in the local storage.
 */
void lb_quote_context_realtime_trades(const struct lb_quote_context_t *ctx,
                                      const char *symbol,
                                      uintptr_t count,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get real-time broker queue
 *
 * Get real-time broker queue of the subscribed symbols, it always returns the
 * data in the local storage.
 */
void lb_quote_context_realtime_brokers(const struct lb_quote_context_t *ctx,
                                       const char *symbol,
                                       lb_async_callback_t callback,
                                       void *userdata);

/**
 * Get real-time candlesticks
 *
 * Get real-time candlesticks of the subscribed symbols, it always returns the
 * data in the local storage.
 */
void lb_quote_context_realtime_candlesticks(const struct lb_quote_context_t *ctx,
                                            const char *symbol,
                                            enum lb_period_t period,
                                            uintptr_t count,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Get filings
 */
void lb_quote_context_filings(const struct lb_quote_context_t *ctx,
                              const char *symbol,
                              lb_async_callback_t callback,
                              void *userdata);

/**
 * Get security list
 */
void lb_quote_context_security_list(const struct lb_quote_context_t *ctx,
                                    enum lb_market_t market,
                                    const enum lb_security_list_category_t *category,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Get current market temperature
 */
void lb_quote_context_market_temperature(const struct lb_quote_context_t *ctx,
                                         enum lb_market_t market,
                                         lb_async_callback_t callback,
                                         void *userdata);

/**
 * Get historical market temperature
 */
void lb_quote_context_history_market_temperature(const struct lb_quote_context_t *ctx,
                                                 enum lb_market_t market,
                                                 const struct lb_date_t *start,
                                                 const struct lb_date_t *end,
                                                 lb_async_callback_t callback,
                                                 void *userdata);

/**
 * Get short interest data for a US or HK security. Returns
 * `CShortPositionsResponse`. Market is inferred from symbol suffix.
 */
void lb_quote_context_short_positions(const struct lb_quote_context_t *ctx,
                                      const char *symbol,
                                      uint32_t count,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get short trade records for a HK or US security. Returns
 * `CShortTradesResponse`. Market is inferred from symbol suffix.
 */
void lb_quote_context_short_trades(const struct lb_quote_context_t *ctx,
                                   const char *symbol,
                                   uint32_t count,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get real-time option call/put volume. Returns `COptionVolumeStats`.
 */
void lb_quote_context_option_volume(const struct lb_quote_context_t *ctx,
                                    const char *symbol,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Get daily historical option volume. Returns `COptionVolumeDaily`.
 */
void lb_quote_context_option_volume_daily(const struct lb_quote_context_t *ctx,
                                          const char *symbol,
                                          int64_t timestamp,
                                          uint32_t count,
                                          lb_async_callback_t callback,
                                          void *userdata);

const struct lb_screener_context_t *lb_screener_context_new(const struct lb_config_t *config);

void lb_screener_context_retain(const struct lb_screener_context_t *ctx);

void lb_screener_context_release(const struct lb_screener_context_t *ctx);

/**
 * Get recommended built-in screener strategies.
 * Returns `CScreenerRecommendStrategiesResponse`.
 */
void lb_screener_context_recommend_strategies(const struct lb_screener_context_t *ctx,
                                              const char *market,
                                              lb_async_callback_t callback,
                                              void *userdata);

/**
 * Get the current user's saved screener strategies.
 * Returns `CScreenerUserStrategiesResponse`.
 */
void lb_screener_context_user_strategies(const struct lb_screener_context_t *ctx,
                                         const char *market,
                                         lb_async_callback_t callback,
                                         void *userdata);

/**
 * Get detail for one screener strategy by ID.
 * Returns `CScreenerStrategyResponse`.
 */
void lb_screener_context_strategy(const struct lb_screener_context_t *ctx,
                                  int64_t id,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Search / screen securities using a strategy.
 * Returns `CScreenerSearchResponse`.
 */
void lb_screener_context_search(const struct lb_screener_context_t *ctx,
                                const char *market,
                                int64_t strategy_id,
                                bool has_strategy_id,
                                uint32_t page,
                                uint32_t size,
                                lb_async_callback_t callback,
                                void *userdata);

/**
 * Get all available screener indicator definitions.
 * Returns `CScreenerIndicatorsResponse`.
 */
void lb_screener_context_indicators(const struct lb_screener_context_t *ctx,
                                    lb_async_callback_t callback,
                                    void *userdata);

const struct lb_sharelist_context_t *lb_sharelist_context_new(const struct lb_config_t *config);

void lb_sharelist_context_retain(const struct lb_sharelist_context_t *ctx);

void lb_sharelist_context_release(const struct lb_sharelist_context_t *ctx);

/**
 * List user's sharelists. Returns `CSharelistList`.
 */
void lb_sharelist_context_list(const struct lb_sharelist_context_t *ctx,
                               uint32_t count,
                               lb_async_callback_t callback,
                               void *userdata);

/**
 * Get sharelist detail. Returns `CSharelistDetail`.
 */
void lb_sharelist_context_detail(const struct lb_sharelist_context_t *ctx,
                                 int64_t id,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Get popular sharelists. Returns `CSharelistList`.
 */
void lb_sharelist_context_popular(const struct lb_sharelist_context_t *ctx,
                                  uint32_t count,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Add securities to a sharelist.
 */
void lb_sharelist_context_add_securities(const struct lb_sharelist_context_t *ctx,
                                         int64_t id,
                                         const char *const *symbols,
                                         uintptr_t num_symbols,
                                         lb_async_callback_t callback,
                                         void *userdata);

/**
 * Remove securities from a sharelist.
 */
void lb_sharelist_context_remove_securities(const struct lb_sharelist_context_t *ctx,
                                            int64_t id,
                                            const char *const *symbols,
                                            uintptr_t num_symbols,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Create a new sharelist. Returns no data (empty response).
 */
void lb_sharelist_context_create(const struct lb_sharelist_context_t *ctx,
                                 const char *name,
                                 const char *description,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Delete a sharelist.
 */
void lb_sharelist_context_delete(const struct lb_sharelist_context_t *ctx,
                                 int64_t id,
                                 lb_async_callback_t callback,
                                 void *userdata);

/**
 * Reorder securities in a sharelist.
 */
void lb_sharelist_context_sort_securities(const struct lb_sharelist_context_t *ctx,
                                          int64_t id,
                                          const char *const *symbols,
                                          uintptr_t num_symbols,
                                          lb_async_callback_t callback,
                                          void *userdata);

const struct lb_trade_context_t *lb_trade_context_new(const struct lb_config_t *config);

void lb_trade_context_retain(const struct lb_trade_context_t *ctx);

void lb_trade_context_release(const struct lb_trade_context_t *ctx);

uintptr_t lb_trade_context_ref_count(const struct lb_trade_context_t *ctx);

void lb_trade_context_set_userdata(const struct lb_trade_context_t *ctx, void *userdata);

void *lb_trade_context_userdata(const struct lb_trade_context_t *ctx);

void lb_trade_context_set_free_userdata_func(const struct lb_trade_context_t *ctx,
                                             lb_free_userdata_func_t f);

/**
 * Set order changed callback, after receiving the order changed event, it will
 * call back to this function.
 */
void lb_trade_context_set_on_order_changed(const struct lb_trade_context_t *ctx,
                                           lb_order_changed_callback_t callback,
                                           void *userdata,
                                           lb_free_userdata_func_t free_userdata);

/**
 * Set grid order changed callback, after receiving the grid order changed
 * event, it will call back to this function.
 */
void lb_trade_context_set_on_grid_order_changed(const struct lb_trade_context_t *ctx,
                                                COnGridOrderChangedCallback callback,
                                                void *userdata,
                                                lb_free_userdata_func_t free_userdata);

void lb_trade_context_subscribe(const struct lb_trade_context_t *ctx,
                                const enum lb_topic_type_t *topics,
                                uintptr_t num_topics,
                                lb_async_callback_t callback,
                                void *userdata);

void lb_trade_context_unsubscribe(const struct lb_trade_context_t *ctx,
                                  const enum lb_topic_type_t *topics,
                                  uintptr_t num_topics,
                                  lb_async_callback_t callback,
                                  void *userdata);

/**
 * Get history executions
 *
 * `side` may be `Unknown` on Longbridge US accounts.
 *
 * @param[in] opts Options for get history executions request (can be null)
 */
void lb_trade_context_history_executions(const struct lb_trade_context_t *ctx,
                                         const struct lb_get_history_executions_options_t *opts,
                                         lb_async_callback_t callback,
                                         void *userdata);

/**
 * Get today executions
 *
 * @param[in] opts Options for get today executions request (can be null)
 */
void lb_trade_context_today_executions(const struct lb_trade_context_t *ctx,
                                       const struct lb_get_today_executions_options_t *opts,
                                       lb_async_callback_t callback,
                                       void *userdata);

/**
 * Get all executions
 *
 * AP accounts only: US data-center accounts get a region error; use
 * `lb_trade_context_history_executions` instead.
 *
 * @param[in] opts Options for get all executions request (can be null)
 */
void lb_trade_context_all_executions(const struct lb_trade_context_t *ctx,
                                     const struct lb_get_all_executions_options_t *opts,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get history orders
 *
 * @param[in] opts Options for get history orders request (can be null)
 */
void lb_trade_context_history_orders(const struct lb_trade_context_t *ctx,
                                     const struct lb_get_history_orders_options_t *opts,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get today orders
 *
 * @param[in] opts Options for get today orders request (can be null)
 */
void lb_trade_context_today_orders(const struct lb_trade_context_t *ctx,
                                   const struct lb_get_today_orders_options_t *opts,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Replace order
 *
 * @param[in] opts Options for replace order request
 */
void lb_trade_context_replace_order(const struct lb_trade_context_t *ctx,
                                    const struct lb_replace_order_options_t *opts,
                                    lb_async_callback_t callback,
                                    void *userdata);

/**
 * Submit order
 *
 * @param[in] opts Options for submit order request
 */
void lb_trade_context_submit_order(const struct lb_trade_context_t *ctx,
                                   const struct lb_submit_order_options_t *opts,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Submit a multi-leg option combination order (such as vertical spreads,
 * straddles, strangles, collars, etc.). All legs are submitted together as a
 * single strategy order.
 *
 * @param[in] opts Options for submit multi-leg order request
 */
void lb_trade_context_submit_multileg(const struct lb_trade_context_t *ctx,
                                      const struct CSubmitMultiLegOrderOptions *opts,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Cancel order
 */
void lb_trade_context_cancel_order(const struct lb_trade_context_t *ctx,
                                   const char *order_id,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Cancel attached order
 */
void lb_trade_context_cancel_order_attached(const struct lb_trade_context_t *ctx,
                                            const char *order_id,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Get account balance
 *
 * AP accounts only: US data-center accounts get a region error.
 */
void lb_trade_context_account_balance(const struct lb_trade_context_t *ctx,
                                      const char *currency,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get cash flow
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * @param[in] opts Options for get cash flow request
 */
void lb_trade_context_cash_flow(const struct lb_trade_context_t *ctx,
                                const struct lb_get_cash_flow_options_t *opts,
                                lb_async_callback_t callback,
                                void *userdata);

/**
 * Get fund positions
 *
 * AP accounts only: US data-center accounts have no fund holdings and get a
 * region error. No US equivalent.
 *
 * @param[in] opts Options for get fund positions request
 */
void lb_trade_context_fund_positions(const struct lb_trade_context_t *ctx,
                                     const struct lb_get_fund_positions_options_t *opts,
                                     lb_async_callback_t callback,
                                     void *userdata);

/**
 * Get stock positions
 *
 * AP accounts only: US data-center accounts get a region error.
 *
 * @param[in] opts Options for get stock positions request
 */
void lb_trade_context_stock_positions(const struct lb_trade_context_t *ctx,
                                      const struct lb_get_stock_positions_options_t *opts,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get margin ratio
 *
 * AP accounts only: US data-center accounts get a region error. No US
 * equivalent.
 */
void lb_trade_context_margin_ratio(const struct lb_trade_context_t *ctx,
                                   const char *symbol,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get the risk assessment (suitability questionnaire) result of the current
 * member
 */
void lb_trade_context_risk_assessment(const struct lb_trade_context_t *ctx,
                                      lb_async_callback_t callback,
                                      void *userdata);

/**
 * Get order detail
 *
 * AP accounts only: US data-center accounts get a region error.
 */
void lb_trade_context_order_detail(const struct lb_trade_context_t *ctx,
                                   const char *order_id,
                                   lb_async_callback_t callback,
                                   void *userdata);

/**
 * Get order detail for attached order
 */
void lb_trade_context_order_detail_attached(const struct lb_trade_context_t *ctx,
                                            const char *order_id,
                                            lb_async_callback_t callback,
                                            void *userdata);

/**
 * Get order detail
 */
void lb_trade_context_estimate_max_purchase_quantity(const struct lb_trade_context_t *ctx,
                                                     const struct lb_estimate_max_purchase_quantity_options_t *opts,
                                                     lb_async_callback_t callback,
                                                     void *userdata);

/**
 * Estimate a multi-leg option combination's maximum tradable quantity and
 * margin impact before submitting the order.
 *
 * @param[in] opts Options for the multi-leg estimate request
 */
void lb_trade_context_estimate_multileg_available_quantity(const struct lb_trade_context_t *ctx,
                                                           const struct lb_estimate_multileg_available_quantity_options_t *opts,
                                                           lb_async_callback_t callback,
                                                           void *userdata);

/**
 * Create a decimal value with a 64 bit `m` representation and corresponding
 * `e` scale.
 */
struct lb_decimal_t *lb_decimal_new(int64_t num, uint32_t scale);

/**
 * Clone the decimal value
 */
struct lb_decimal_t *lb_decimal_clone(const struct lb_decimal_t *value);

/**
 * Create a decimal value from string
 */
struct lb_decimal_t *lb_decimal_from_str(const char *value);

/**
 * Create a decimal value from double
 */
struct lb_decimal_t *lb_decimal_from_double(double value);

/**
 * Free the decimal value
 */
void lb_decimal_free(struct lb_decimal_t *value);

double lb_decimal_to_double(const struct lb_decimal_t *value);

/**
 * Computes the absolute value.
 */
void lb_decimal_abs(struct lb_decimal_t *value);

/**
 * Returns the smallest integer greater than or equal to a number.
 */
void lb_decimal_ceil(struct lb_decimal_t *value);

/**
 * Returns the largest integer less than or equal to a number.
 */
void lb_decimal_floor(struct lb_decimal_t *value);

/**
 * Returns a new Decimal representing the fractional portion of the number.
 */
void lb_decimal_fract(struct lb_decimal_t *value);

/**
 * Returns `true` if the decimal is negative.
 */
bool lb_decimal_is_negative(const struct lb_decimal_t *value);

/**
 * Returns `true` if the decimal is positive.
 */
bool lb_decimal_is_positive(const struct lb_decimal_t *value);

/**
 * Returns `true` if this Decimal number is equivalent to zero.
 */
bool lb_decimal_is_zero(const struct lb_decimal_t *value);

/**
 * Returns the maximum of the two numbers.
 */
const struct lb_decimal_t *lb_decimal_max(const struct lb_decimal_t *a,
                                          const struct lb_decimal_t *b);

/**
 * Returns the minimum of the two numbers.
 */
const struct lb_decimal_t *lb_decimal_min(const struct lb_decimal_t *a,
                                          const struct lb_decimal_t *b);

/**
 * Strips any trailing zero’s from a Decimal and converts `-0` to `0`.
 */
void lb_decimal_normalize(struct lb_decimal_t *value);

/**
 * Returns a new Decimal number with no fractional portion (i.e. an
 * integer). Rounding currently follows “Bankers Rounding” rules. e.g.
 * `6.5` -> `6`, `7.5` -> `8`
 */
void lb_decimal_round(struct lb_decimal_t *value);

/**
 * Returns a new Decimal number with the specified number of decimal points for
 * fractional portion. Rounding currently follows “Bankers Rounding” rules.
 * e.g. 6.5 -> 6, 7.5 -> 8
 */
void lb_decimal_round_dp(struct lb_decimal_t *value, uint32_t dp);

/**
 * Returns a new Decimal integral with no fractional portion. This is a
 * true truncation whereby no rounding is performed.
 */
void lb_decimal_trunc(struct lb_decimal_t *value);

/**
 * Performs the `+` operation.
 */
void lb_decimal_add(struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Performs the `-` operation.
 */
void lb_decimal_sub(struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Performs the `*` operation.
 */
void lb_decimal_mul(struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Performs the `/` operation.
 */
void lb_decimal_div(struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Performs the `%` operation.
 */
void lb_decimal_rem(struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Performs the unary `-` operation.
 */
void lb_decimal_neg(struct lb_decimal_t *value);

/**
 * Returns `true` if the value of this Decimal is greater than the value of
 * `x`, otherwise returns `false`.
 */
bool lb_decimal_gt(const struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Returns `true` if the value of this Decimal is greater than or equal to
 * the value of `x`, otherwise returns `false`.
 */
bool lb_decimal_gte(const struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Returns `true` if the value of this Decimal equals the value of `x`,
 * otherwise returns `false`.
 */
bool lb_decimal_eq(const struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Returns `true` if the value of this Decimal is less than the value of
 * `x`, otherwise returns `false`.
 */
bool lb_decimal_lt(const struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Returns `true` if the value of this Decimal is less than or equal to the
 * value of `x`, otherwise returns `false`.
 */
bool lb_decimal_lte(const struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Compares the values of two Decimals.
 *
 * Returns `-1` if the value of this Decimal is less than the value of
 * `x`.
 *
 * Returns `1` if the value of this Decimal is greater than the value of
 * `x`.
 *
 * Returns `0` if the value of this Decimal equals the value of `x`.
 */
int32_t lb_decimal_cmp(const struct lb_decimal_t *a, const struct lb_decimal_t *b);

/**
 * Computes the sine of a number (in radians)
 */
void lb_decimal_sin(struct lb_decimal_t *value);

/**
 * Computes the cosine of a number (in radians)
 */
void lb_decimal_cos(struct lb_decimal_t *value);

/**
 * Computes the tangent of a number (in radians). Panics upon overflow or
 * upon approaching a limit.
 */
void lb_decimal_tan(struct lb_decimal_t *value);

/**
 * The square root of a Decimal. Uses a standard Babylonian method.
 */
void lb_decimal_sqrt(struct lb_decimal_t *value);

/**
 * Raise self to the given Decimal exponent: x<sup>y</sup>. If `exp` is not
 * whole then the approximation e<sup>y*ln(x)</sup> is used.
 */
void lb_decimal_pow(struct lb_decimal_t *value, const struct lb_decimal_t *exp);

/**
 * Calculates the natural logarithm for a Decimal calculated using Taylor’s
 * series.
 */
void lb_decimal_ln(struct lb_decimal_t *value);

/**
 * Calculates the base 10 logarithm of a specified Decimal number.
 */
void lb_decimal_log10(struct lb_decimal_t *value);

/**
 * The estimated exponential function, ex. Stops calculating when it is
 * within tolerance of roughly `0.0000002`.
 */
void lb_decimal_exp(struct lb_decimal_t *value);

/**
 * The estimated exponential function, e<sup>x</sup> using the `tolerance`
 * provided as a hint as to when to stop calculating. A larger
 * tolerance will cause the number to stop calculating sooner at the
 * potential cost of a slightly less accurate result.
 */
void lb_decimal_exp_with_tolerance(struct lb_decimal_t *value,
                                   const struct lb_decimal_t *tolerance);

/**
 * Abramowitz Approximation of Error Function from [wikipedia](https://en.wikipedia.org/wiki/Error_function#Numerical_approximations)
 */
void lb_decimal_erf(struct lb_decimal_t *value);

/**
 * The Cumulative distribution function for a Normal distribution
 */
void lb_decimal_normal_cdf(struct lb_decimal_t *value);

/**
 * The Probability density function for a Normal distribution.
 */
void lb_decimal_norm_pdf(struct lb_decimal_t *value);

/**
 * The Probability density function for a Normal distribution.
 */
const char *lb_decimal_to_string(const struct lb_decimal_t *value);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus

#endif  /* _LONGBRIDGE_H_ */
