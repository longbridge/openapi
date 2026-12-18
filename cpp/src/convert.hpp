#pragma once

#include "longbridge.h"
#include "fund_ffi.hpp"
#include "types.hpp"
#include "portfolio_context.hpp"
#include "asset_context.hpp"
#include <algorithm>
#include <iterator>
#include <stdexcept>


namespace longbridge {
namespace convert {

using longbridge::ErrorKind;
using longbridge::quote::AdjustType;
using longbridge::quote::Brokers;
using longbridge::quote::CalcIndex;
using longbridge::quote::Candlestick;
using longbridge::quote::CapitalDistribution;
using longbridge::quote::CapitalDistributionResponse;
using longbridge::quote::CapitalFlowLine;
using longbridge::quote::Depth;
using longbridge::quote::DerivativeType;
using longbridge::quote::FilterWarrantExpiryDate;
using longbridge::quote::FilterWarrantInOutBoundsType;
using longbridge::quote::Granularity;
using longbridge::quote::HistoryMarketTemperatureResponse;
using longbridge::quote::IntradayLine;
using longbridge::quote::IssuerInfo;
using longbridge::quote::MarketTemperature;
using longbridge::quote::MarketTradingDays;
using longbridge::quote::MarketTradingSession;
using longbridge::quote::OptionChainContract;
using longbridge::quote::OptionDirection;
using longbridge::quote::OptionExpiryCycleType;
using longbridge::quote::OptionQuote;
using longbridge::quote::OptionStandardAttr;
using longbridge::quote::OptionType;
using longbridge::quote::ParticipantInfo;
using longbridge::quote::Period;
using longbridge::quote::PrePostQuote;
using longbridge::quote::PushBrokers;
using longbridge::quote::PushCandlestick;
using longbridge::quote::PushDepth;
using longbridge::quote::PushQuote;
using longbridge::quote::PushTrades;
using longbridge::quote::QuotePackageDetail;
using longbridge::quote::RealtimeQuote;
using longbridge::quote::SecuritiesUpdateMode;
using longbridge::quote::Security;
using longbridge::quote::SecurityBoard;
using longbridge::quote::SecurityBrokers;
using longbridge::quote::SecurityCalcIndex;
using longbridge::quote::SecurityDepth;
using longbridge::quote::SecurityListCategory;
using longbridge::quote::SecurityQuote;
using longbridge::quote::SecurityStaticInfo;
using longbridge::quote::SortOrderType;
using longbridge::quote::SubFlags;
using longbridge::quote::Subscription;
using longbridge::quote::Trade;
using longbridge::quote::TradeDirection;
using longbridge::quote::TradeSession;
using longbridge::quote::TradeSessions;
using longbridge::quote::TradeStatus;
using longbridge::quote::TradingSessionInfo;
using longbridge::quote::WarrantInfo;
using longbridge::quote::WarrantQuote;
using longbridge::quote::WarrantSortBy;
using longbridge::quote::WarrantStatus;
using longbridge::quote::WarrantType;
using longbridge::quote::WatchlistGroup;
using longbridge::quote::WatchlistSecurity;
using longbridge::trade::AccountBalance;
using longbridge::trade::AttachedOrderDetail;
using longbridge::trade::AttachedOrderType;
using longbridge::trade::BalanceType;
using longbridge::trade::CashFlow;
using longbridge::trade::CashFlowDirection;
using longbridge::trade::CashInfo;
using longbridge::trade::ChargeCategoryCode;
using longbridge::trade::CommissionFreeStatus;
using longbridge::trade::DeductionStatus;
using longbridge::trade::AllExecutionsResponse;
using longbridge::trade::Execution;
using longbridge::trade::FrozenTransactionFee;
using longbridge::trade::FundPosition;
using longbridge::trade::FundPositionChannel;
using longbridge::trade::FundPositionsResponse;
using longbridge::trade::GetHistoryExecutionsOptions;
using longbridge::trade::GetHistoryOrdersOptions;
using longbridge::trade::GetTodayExecutionsOptions;
using longbridge::trade::ContractDirection;
using longbridge::trade::MarginRatio;
using longbridge::trade::RiskAssessment;
using longbridge::trade::MultiLegInfo;
using longbridge::trade::MultiLegOrderLeg;
using longbridge::trade::MultiLegPosition;
using longbridge::trade::MultiLegStrategy;
using longbridge::trade::Order;
using longbridge::trade::OrderChargeDetail;
using longbridge::trade::OrderChargeFee;
using longbridge::trade::OrderChargeItem;
using longbridge::trade::OrderDetail;
using longbridge::trade::OrderHistoryDetail;
using longbridge::trade::OrderSide;
using longbridge::trade::OrderStatus;
using longbridge::trade::OrderTag;
using longbridge::trade::OrderType;
using longbridge::trade::OutsideRTH;
using longbridge::trade::PushOrderChanged;
using longbridge::trade::ReplaceAttachedParams;
using longbridge::trade::StockPosition;
using longbridge::trade::StockPositionChannel;
using longbridge::trade::StockPositionsResponse;
using longbridge::trade::SubmitAttachedParams;
using longbridge::trade::SubmitMultiLegOrderLeg;
using longbridge::trade::SubmitMultiLegOrderOptions;
using longbridge::trade::SubmitOrderResponse;
using longbridge::trade::TimeInForceType;
using longbridge::trade::TopicType;
using longbridge::trade::TriggerStatus;
using longbridge::grid::GridBidSize;
using longbridge::grid::GridChannelInfo;
using longbridge::grid::GridLimitEvent;
using longbridge::grid::GridTimeInForce;
using longbridge::grid::TriggerPriceType;
using longbridge::grid::GridOrder;
using longbridge::grid::GridOrderDetail;
using longbridge::grid::GridOrderHistory;
using longbridge::grid::GridSymbolInfo;
using longbridge::grid::GridOrdersResponse;
using longbridge::grid::GridOrderSubOrder;
using longbridge::grid::GridTradeRule;
using longbridge::grid::GridTriggerHistoryResponse;
using longbridge::trade::PushGridOrderChanged;
using longbridge::grid::SubmitGridOrderResponse;
using longbridge::grid::TriggerOrder;
using longbridge::fund::FundAnalysis;
using longbridge::fund::FundAnalysisDetail;
using longbridge::fund::FundAnnualReturn;
using longbridge::fund::FundAssetAllocation;
using longbridge::fund::FundAssetAllocationItem;
using longbridge::fund::FundBrief;
using longbridge::fund::FundDatedValue;
using longbridge::fund::FundDetail;
using longbridge::fund::FundDividend;
using longbridge::fund::FundDividends;
using longbridge::fund::FundFilters;
using longbridge::fund::FundHolding;
using longbridge::fund::FundHoldings;
using longbridge::fund::FundNamedContrast;
using longbridge::fund::FundNavValue;
using longbridge::fund::FundOrder;
using longbridge::fund::FundOrderDetail;
using longbridge::fund::FundOrderInfo;
using longbridge::fund::FundOrderKeyword;
using longbridge::fund::FundOrderStage;
using longbridge::fund::FundOrderSubmitResponse;
using longbridge::fund::FundOrderValidation;
using longbridge::fund::FundPerformance;
using longbridge::fund::FundPerformanceComparison;
using longbridge::fund::FundPerformancePoint;
// NB: `FundPosition` is intentionally NOT imported here — it collides with
// `longbridge::trade::FundPosition`. The fund converters qualify it as
// `fund::FundPosition`.
using longbridge::fund::FundPositionDetail;
using longbridge::fund::FundPositionDetailValues;
using longbridge::fund::FundPositionNav;
using longbridge::fund::FundPositionPerformance;
using longbridge::fund::FundPositionProfits;
using longbridge::fund::FundPositions;
using longbridge::fund::FundQuarterlyReturn;
using longbridge::fund::FundStockHolding;
using longbridge::fund::FundTransaction;
using longbridge::fund::FundTrend;
using longbridge::fund::FundTrendContrast;
using longbridge::fund::FundUnitValue;
using longbridge::fund::HotFund;
using longbridge::quote::FilingItem;
using longbridge::content::OwnedTopic;
using longbridge::content::NewsItem;
using longbridge::content::TopicAuthor;
using longbridge::content::TopicImage;
using longbridge::content::TopicItem;

inline lb_language_t
convert(Language language)
{
  switch (language) {
    case Language::ZH_CN:
      return Language_ZH_CN;
    case Language::ZH_HK:
      return Language_ZH_HK;
    case Language::EN:
      return Language_EN;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline ErrorKind
convert(lb_error_kind_t kind)
{
  switch (kind) {
    case ErrorKindHttp:
      return ErrorKind::Http;
    case ErrorKindOpenApi:
      return ErrorKind::OpenApi;
    case ErrorKindOther:
      return ErrorKind::Other;
    case ErrorKindOAuth:
      return ErrorKind::OAuth;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_push_candlestick_mode_t
convert(PushCandlestickMode mode)
{
  switch (mode) {
    case PushCandlestickMode::Realtime:
      return PushCandlestickMode_Realtime;
    case PushCandlestickMode::Confirmed:
      return PushCandlestickMode_Confirmed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_quote_transport_t
convert(QuoteTransport transport)
{
  switch (transport) {
    case QuoteTransport::WebSocket:
      return QuoteTransport_WebSocket;
    case QuoteTransport::Http:
      return QuoteTransport_Http;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline Market
convert(lb_market_t market)
{
  switch (market) {
    case MarketUnknown:
      return Market::Unknown;
    case MarketUS:
      return Market::US;
    case MarketHK:
      return Market::HK;
    case MarketCN:
      return Market::CN;
    case MarketSG:
      return Market::SG;
    case MarketCrypto:
      return Market::Crypto;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_market_t
convert(Market market)
{
  switch (market) {
    case Market::Unknown:
      return MarketUnknown;
    case Market::US:
      return MarketUS;
    case Market::HK:
      return MarketHK;
    case Market::CN:
      return MarketCN;
    case Market::SG:
      return MarketSG;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_period_t
convert(Period period)
{
  switch (period) {
    case Period::Unknown:
      return PeriodUnknown;
    case Period::Min1:
      return PeriodMin1;
    case Period::Min2:
      return PeriodMin2;
    case Period::Min3:
      return PeriodMin3;
    case Period::Min5:
      return PeriodMin5;
    case Period::Min10:
      return PeriodMin10;
    case Period::Min15:
      return PeriodMin15;
    case Period::Min20:
      return PeriodMin20;
    case Period::Min30:
      return PeriodMin30;
    case Period::Min45:
      return PeriodMin45;
    case Period::Min60:
      return PeriodMin60;
    case Period::Min120:
      return PeriodMin120;
    case Period::Min180:
      return PeriodMin180;
    case Period::Min240:
      return PeriodMin240;
    case Period::Day:
      return PeriodDay;
    case Period::Week:
      return PeriodWeek;
    case Period::Month:
      return PeriodMonth;
    case Period::Quarter:
      return PeriodQuarter;
    case Period::Year:
      return PeriodYear;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline Period
convert(lb_period_t period)
{
  switch (period) {
    case PeriodUnknown:
      return Period::Unknown;
    case PeriodMin1:
      return Period::Min1;
    case PeriodMin2:
      return Period::Min2;
    case PeriodMin3:
      return Period::Min3;
    case PeriodMin5:
      return Period::Min5;
    case PeriodMin15:
      return Period::Min15;
    case PeriodMin20:
      return Period::Min20;
    case PeriodMin30:
      return Period::Min30;
    case PeriodMin45:
      return Period::Min45;
    case PeriodMin60:
      return Period::Min60;
    case PeriodMin120:
      return Period::Min120;
    case PeriodMin180:
      return Period::Min180;
    case PeriodMin240:
      return Period::Min240;
    case PeriodDay:
      return Period::Day;
    case PeriodWeek:
      return Period::Week;
    case PeriodMonth:
      return Period::Month;
    case PeriodQuarter:
      return Period::Quarter;
    case PeriodYear:
      return Period::Year;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline SecurityBoard
convert(lb_security_board_t ty)
{
  switch (ty) {
    case SecurityBoardUnknown:
      return SecurityBoard::Unknown;
    case SecurityBoardUSMain:
      return SecurityBoard::USMain;
    case SecurityBoardUSPink:
      return SecurityBoard::USPink;
    case SecurityBoardUSDJI:
      return SecurityBoard::USDJI;
    case SecurityBoardUSNSDQ:
      return SecurityBoard::USNSDQ;
    case SecurityBoardUSSector:
      return SecurityBoard::USSector;
    case SecurityBoardUSOption:
      return SecurityBoard::USOption;
    case SecurityBoardUSOptionS:
      return SecurityBoard::USOptionS;
    case SecurityBoardHKEquity:
      return SecurityBoard::HKEquity;
    case SecurityBoardHKPreIPO:
      return SecurityBoard::HKPreIPO;
    case SecurityBoardHKWarrant:
      return SecurityBoard::HKWarrant;
    case SecurityBoardHKHS:
      return SecurityBoard::HKHS;
    case SecurityBoardHKSector:
      return SecurityBoard::HKSector;
    case SecurityBoardSHMainConnect:
      return SecurityBoard::SHMainConnect;
    case SecurityBoardSHMainNonConnect:
      return SecurityBoard::SHMainNonConnect;
    case SecurityBoardSHSTAR:
      return SecurityBoard::SHSTAR;
    case SecurityBoardCNIX:
      return SecurityBoard::CNIX;
    case SecurityBoardCNSector:
      return SecurityBoard::CNSector;
    case SecurityBoardSZMainConnect:
      return SecurityBoard::SZMainConnect;
    case SecurityBoardSZMainNonConnect:
      return SecurityBoard::SZMainNonConnect;
    case SecurityBoardSZGEMConnect:
      return SecurityBoard::SZGEMConnect;
    case SecurityBoardSZGEMNonConnect:
      return SecurityBoard::SZGEMNonConnect;
    case SecurityBoardSGMain:
      return SecurityBoard::SGMain;
    case SecurityBoardSTI:
      return SecurityBoard::STI;
    case SecurityBoardSGSector:
      return SecurityBoard::SGSector;
    case SecurityBoardSPXIndex:
      return SecurityBoard::SPXIndex;
    case SecurityBoardVIXIndex:
      return SecurityBoard::VIXIndex;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline SecurityStaticInfo
convert(const lb_security_static_info_t* info)
{
  return SecurityStaticInfo{ info->symbol,
                             info->name_cn,
                             info->name_en,
                             info->name_hk,
                             info->exchange,
                             info->currency,
                             info->lot_size,
                             info->total_shares,
                             info->circulating_shares,
                             info->hk_shares,
                             Decimal(info->eps),
                             Decimal(info->eps_ttm),
                             Decimal(info->bps),
                             Decimal(info->dividend_yield),
                             DerivativeType{ info->stock_derivatives },
                             convert(info->board) };
}

inline Subscription
convert(const lb_subscription_t* info)
{
  std::vector<Period> candlesticks;
  std::transform(info->candlesticks,
                 info->candlesticks + info->num_candlesticks,
                 std::back_inserter(candlesticks),
                 [](auto period) { return convert(period); });
  return Subscription{ info->symbol, SubFlags(info->sub_types), candlesticks };
};

inline TradeStatus
convert(lb_trade_status_t status)
{
  switch (status) {
    case TradeStatusNormal:
      return TradeStatus::Normal;
    case TradeStatusHalted:
      return TradeStatus::Halted;
    case TradeStatusDelisted:
      return TradeStatus::Delisted;
    case TradeStatusFuse:
      return TradeStatus::Fuse;
    case TradeStatusPrepareList:
      return TradeStatus::PrepareList;
    case TradeStatusCodeMoved:
      return TradeStatus::CodeMoved;
    case TradeStatusToBeOpened:
      return TradeStatus::ToBeOpened;
    case TradeStatusSplitStockHalts:
      return TradeStatus::SplitStockHalts;
    case TradeStatusExpired:
      return TradeStatus::Expired;
    case TradeStatusWarrantPrepareList:
      return TradeStatus::WarrantPrepareList;
    case TradeStatusSuspendTrade:
      return TradeStatus::SuspendTrade;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline std::optional<PrePostQuote>
convert(const lb_prepost_quote_t* info)
{
  if (info) {
    return std::optional<PrePostQuote>{ PrePostQuote{
      Decimal(info->last_done),
      info->timestamp,
      info->volume,
      Decimal(info->turnover),
      Decimal(info->high),
      Decimal(info->low),
      Decimal(info->prev_close),
    } };
  } else {
    return std::optional<PrePostQuote>();
  }
}

inline SecurityQuote
convert(const lb_security_quote_t* info)
{
  return SecurityQuote{
    info->symbol,
    Decimal(info->last_done),
    Decimal(info->prev_close),
    Decimal(info->open),
    Decimal(info->high),
    Decimal(info->low),
    info->timestamp,
    info->volume,
    Decimal(info->turnover),
    convert(info->trade_status),
    convert(info->pre_market_quote),
    convert(info->post_market_quote),
    convert(info->overnight_quote),
  };
}

inline OptionType
convert(lb_option_type_t ty)
{
  switch (ty) {
    case OptionTypeUnknown:
      return OptionType::Unknown;
    case OptionTypeAmerican:
      return OptionType::American;
    case OptionTypeEurope:
      return OptionType::Europe;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline OptionDirection
convert(lb_option_direction_t ty)
{
  switch (ty) {
    case OptionDirectionUnknown:
      return OptionDirection::Unknown;
    case OptionDirectionCall:
      return OptionDirection::Call;
    case OptionDirectionPut:
      return OptionDirection::Put;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline OptionExpiryCycleType
convert(lb_option_expiry_cycle_type_t ty)
{
  switch (ty) {
    case OptionExpiryCycleTypeUnknown:
      return OptionExpiryCycleType::Unknown;
    case OptionExpiryCycleTypeMonthly:
      return OptionExpiryCycleType::Monthly;
    case OptionExpiryCycleTypeWeekly:
      return OptionExpiryCycleType::Weekly;
    case OptionExpiryCycleTypeQuarterly:
      return OptionExpiryCycleType::Quarterly;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline OptionStandardAttr
convert(lb_option_standard_attr_t ty)
{
  switch (ty) {
    case OptionStandardAttrUnknown:
      return OptionStandardAttr::Unknown;
    case OptionStandardAttrNormal:
      return OptionStandardAttr::Normal;
    case OptionStandardAttrOld:
      return OptionStandardAttr::Old;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline Date
convert(const lb_date_t* date)
{
  return Date{
    date->year,
    date->month,
    date->day,
  };
}

inline lb_date_t
convert(const Date* date)
{
  return lb_date_t{
    date->year,
    date->month,
    date->day,
  };
}

inline lb_time_t
convert(const Time* time)
{
  return lb_time_t{ time->hour, time->minute, time->second };
}

inline Time
convert(const lb_time_t* time)
{
  return Time{
    time->hour,
    time->minute,
    time->second,
  };
}

inline lb_datetime_t
convert(const DateTime* datetime)
{
  return lb_datetime_t{
    convert(&datetime->date),
    convert(&datetime->time),
  };
}

inline OptionQuote
convert(const lb_option_quote_t* info)
{
  return OptionQuote{
    info->symbol,
    Decimal(info->last_done),
    Decimal(info->prev_close),
    Decimal(info->open),
    Decimal(info->high),
    Decimal(info->low),
    info->timestamp,
    info->volume,
    Decimal(info->turnover),
    convert(info->trade_status),
    Decimal(info->implied_volatility),
    info->open_interest,
    convert(&info->expiry_date),
    Decimal(info->strike_price),
    Decimal(info->contract_multiplier),
    convert(info->contract_type),
    Decimal(info->contract_size),
    convert(info->direction),
    Decimal(info->historical_volatility),
    info->underlying_symbol,
  };
}

inline TradeSession
convert(lb_trade_session_t ty)
{
  switch (ty) {
    case TradeSessionIntraday:
      return TradeSession::Intraday;
    case TradeSessionPre:
      return TradeSession::Pre;
    case TradeSessionPost:
      return TradeSession::Post;
    case TradeSessionOvernight:
      return TradeSession::Overnight;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline PushQuote
convert(const lb_push_quote_t* info)
{
  return PushQuote{
    info->symbol,
    Decimal(info->last_done),
    Decimal(info->open),
    Decimal(info->high),
    Decimal(info->low),
    info->timestamp,
    info->volume,
    Decimal(info->turnover),
    convert(info->trade_status),
    convert(info->trade_session),
    info->current_volume,
    Decimal(info->current_turnover),
  };
}

inline Depth
convert(const lb_depth_t* depth)
{
  return Depth{
    depth->position,
    depth->price ? std::optional{ Decimal(depth->price) } : std::nullopt,
    depth->volume,
    depth->order_num,
  };
}

inline PushDepth
convert(const lb_push_depth_t* info)
{
  std::vector<Depth> asks;
  std::vector<Depth> bids;

  std::transform(info->asks,
                 info->asks + info->num_asks,
                 std::back_inserter(asks),
                 [](auto depth) { return convert(&depth); });
  std::transform(info->bids,
                 info->bids + info->num_bids,
                 std::back_inserter(bids),
                 [](auto depth) { return convert(&depth); });
  return PushDepth{ info->symbol, asks, bids };
}

inline Brokers
convert(const lb_brokers_t* brokers)
{
  std::vector<int32_t> broker_ids;
  std::transform(brokers->broker_ids,
                 brokers->broker_ids + brokers->num_broker_ids,
                 std::back_inserter(broker_ids),
                 [](auto id) { return id; });
  return Brokers{ brokers->position, broker_ids };
}

inline PushBrokers
convert(const lb_push_brokers_t* info)
{
  std::vector<Brokers> ask_brokers;
  std::vector<Brokers> bid_brokers;

  std::transform(info->ask_brokers,
                 info->ask_brokers + info->num_ask_brokers,
                 std::back_inserter(ask_brokers),
                 [](auto brokers) { return convert(&brokers); });
  std::transform(info->bid_brokers,
                 info->bid_brokers + info->num_bid_brokers,
                 std::back_inserter(bid_brokers),
                 [](auto brokers) { return convert(&brokers); });
  return PushBrokers{ info->symbol, ask_brokers, bid_brokers };
}

inline TradeDirection
convert(lb_trade_direction_t direction)
{
  switch (direction) {
    case TradeDirectionNeutral:
      return TradeDirection::Neutral;
    case TradeDirectionDown:
      return TradeDirection::Down;
    case TradeDirectionUp:
      return TradeDirection::Up;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline Trade
convert(const lb_trade_t* trade)
{
  return Trade{
    Decimal(trade->price),     trade->volume,
    trade->timestamp,          trade->trade_type,
    convert(trade->direction), convert(trade->trade_session),
  };
}

inline PushTrades
convert(const lb_push_trades_t* trades)
{
  std::vector<Trade> trades2;
  std::transform(trades->trades,
                 trades->trades + trades->num_trades,
                 std::back_inserter(trades2),
                 [](auto trade) { return convert(&trade); });
  return PushTrades{ trades->symbol, trades2 };
}

inline Candlestick
convert(const lb_candlestick_t* candlestick)
{
  return Candlestick{
    Decimal(candlestick->close), Decimal(candlestick->open),
    Decimal(candlestick->low),   Decimal(candlestick->high),
    candlestick->volume,         Decimal(candlestick->turnover),
    candlestick->timestamp,      convert(candlestick->trade_session)
  };
}

inline PushCandlestick
convert(const lb_push_candlestick_t* info)
{
  return PushCandlestick{
    info->symbol,
    convert(info->period),
    convert(&info->candlestick),
    info->is_confirmed,
  };
}

inline WarrantType
convert(lb_warrant_type_t ty)
{
  switch (ty) {
    case WarrantTypeUnknown:
      return WarrantType::Unknown;
    case WarrantTypePut:
      return WarrantType::Put;
    case WarrantTypeCall:
      return WarrantType::Call;
    case WarrantTypeBull:
      return WarrantType::Bull;
    case WarrantTypeBear:
      return WarrantType::Bear;
    case WarrantTypeInline:
      return WarrantType::Inline;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_warrant_type_t
convert(WarrantType ty)
{
  switch (ty) {
    case WarrantType::Unknown:
      return WarrantTypeUnknown;
    case WarrantType::Put:
      return WarrantTypePut;
    case WarrantType::Call:
      return WarrantTypeCall;
    case WarrantType::Bull:
      return WarrantTypeBull;
    case WarrantType::Bear:
      return WarrantTypeBear;
    case WarrantType::Inline:
      return WarrantTypeInline;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline WarrantQuote
convert(const lb_warrant_quote_t* quote)
{
  return WarrantQuote{
    quote->symbol,
    Decimal(quote->last_done),
    Decimal(quote->prev_close),
    Decimal(quote->open),
    Decimal(quote->high),
    Decimal(quote->low),
    quote->timestamp,
    quote->volume,
    Decimal(quote->turnover),
    convert(quote->trade_status),
    Decimal(quote->implied_volatility),
    convert(&quote->expiry_date),
    convert(&quote->last_trade_date),
    Decimal(quote->outstanding_ratio),
    quote->outstanding_quantity,
    Decimal(quote->conversion_ratio),
    convert(quote->category),
    Decimal(quote->strike_price),
    Decimal(quote->upper_strike_price),
    Decimal(quote->lower_strike_price),
    Decimal(quote->call_price),
    quote->underlying_symbol,
  };
}

inline SecurityDepth
convert(const lb_security_depth_t* info)
{
  std::vector<Depth> asks;
  std::vector<Depth> bids;

  std::transform(info->asks,
                 info->asks + info->num_asks,
                 std::back_inserter(asks),
                 [](auto depth) { return convert(&depth); });
  std::transform(info->bids,
                 info->bids + info->num_bids,
                 std::back_inserter(bids),
                 [](auto depth) { return convert(&depth); });
  return SecurityDepth{ asks, bids };
}

inline SecurityBrokers
convert(const lb_security_brokers_t* info)
{
  std::vector<Brokers> ask_brokers;
  std::vector<Brokers> bid_brokers;

  std::transform(info->ask_brokers,
                 info->ask_brokers + info->num_ask_brokers,
                 std::back_inserter(ask_brokers),
                 [](auto brokers) { return convert(&brokers); });
  std::transform(info->bid_brokers,
                 info->bid_brokers + info->num_bid_brokers,
                 std::back_inserter(bid_brokers),
                 [](auto brokers) { return convert(&brokers); });
  return SecurityBrokers{ ask_brokers, bid_brokers };
}

inline ParticipantInfo
convert(const lb_participant_info_t* info)
{
  std::vector<int32_t> broker_ids(info->broker_ids,
                                  info->broker_ids + info->num_broker_ids);
  return ParticipantInfo{
    broker_ids,
    info->name_cn,
    info->name_en,
    info->name_hk,
  };
}

inline IntradayLine
convert(const lb_intraday_line_t* info)
{
  return IntradayLine{
    Decimal(info->price),    info->timestamp,          info->volume,
    Decimal(info->turnover), Decimal(info->avg_price),
  };
}

inline lb_adjust_type_t
convert(AdjustType ty)
{
  switch (ty) {
    case AdjustType::NoAdjust:
      return AdjustTypeNoAdjust;
    case AdjustType::ForwardAdjust:
      return AdjustTypeForward;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline OptionChainContract
convert(const lb_option_chain_contract_t* info)
{
  return OptionChainContract{
    info->symbol,
    convert(&info->expiry_date),
    Decimal(info->strike_price),
    convert(info->direction),
    convert(info->option_type),
    convert(info->standard_attr),
    info->days_to_expiry,
  };
}

inline IssuerInfo
convert(const lb_issuer_info_t* info)
{
  return IssuerInfo{
    info->issuer_id,
    info->name_cn,
    info->name_en,
    info->name_hk,
  };
}

inline TradingSessionInfo
convert(const lb_trading_session_info_t* info)
{
  return TradingSessionInfo{
    convert(&info->begin_time),
    convert(&info->end_time),
    convert(info->trade_session),
  };
}

inline MarketTradingSession
convert(const lb_market_trading_session_t* info)
{
  std::vector<TradingSessionInfo> sessions;
  std::transform(info->trade_sessions,
                 info->trade_sessions + info->num_trade_sessions,
                 std::back_inserter(sessions),
                 [](auto item) { return convert(&item); });
  return MarketTradingSession{
    convert(info->market),
    sessions,
  };
}

inline MarketTradingDays
convert(const lb_market_trading_days_t* info)
{
  std::vector<Date> trading_days;
  std::vector<Date> half_trading_days;

  std::transform(info->trading_days,
                 info->trading_days + info->num_trading_days,
                 std::back_inserter(trading_days),
                 [](auto item) { return convert(&item); });
  std::transform(info->half_trading_days,
                 info->half_trading_days + info->num_half_trading_days,
                 std::back_inserter(half_trading_days),
                 [](auto item) { return convert(&item); });
  return MarketTradingDays{ trading_days, half_trading_days };
}

inline CapitalFlowLine
convert(const lb_capital_flow_line_t* info)
{
  return CapitalFlowLine{
    Decimal(info->inflow),
    info->timestamp,
  };
}

inline CapitalDistribution
convert(const lb_capital_distribution_t* info)
{
  return CapitalDistribution{
    Decimal(info->large),
    Decimal(info->medium),
    Decimal(info->small),
  };
}

inline CapitalDistributionResponse
convert(const lb_capital_distribution_response_t* resp)
{
  return CapitalDistributionResponse{
    resp->timestamp,
    convert(&resp->capital_in),
    convert(&resp->capital_out),
  };
}

inline RealtimeQuote
convert(const lb_realtime_quote_t* info)
{
  return RealtimeQuote{
    info->symbol,        Decimal(info->last_done), Decimal(info->open),
    Decimal(info->high), Decimal(info->low),       info->timestamp,
    info->volume,        Decimal(info->turnover),  convert(info->trade_status),
  };
}

inline lb_topic_type_t
convert(TopicType ty)
{
  switch (ty) {
    case TopicType::Private:
      return TopicPrivate;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline OrderSide
convert(lb_order_side_t side);

inline Execution
convert(const lb_execution_t* info)
{
  return Execution{
    info->order_id,      info->trade_id, info->symbol,
    info->trade_done_at, info->quantity, Decimal(info->price),
    convert(info->side),
  };
}

inline AllExecutionsResponse
convert(const lb_all_executions_response_t* resp)
{
  AllExecutionsResponse result;
  result.has_more = resp->has_more;
  std::transform(resp->trades,
                 resp->trades + resp->num_trades,
                 std::back_inserter(result.trades),
                 [](auto row) { return convert(&row); });
  return result;
}

inline OrderStatus
convert(lb_order_status_t status)
{
  switch (status) {
    case OrderStatusUnknown:
      return OrderStatus::Unknown;
    case OrderStatusNotReported:
      return OrderStatus::NotReported;
    case OrderStatusReplacedNotReported:
      return OrderStatus::ReplacedNotReported;
    case OrderStatusProtectedNotReported:
      return OrderStatus::ProtectedNotReported;
    case OrderStatusVarietiesNotReported:
      return OrderStatus::VarietiesNotReported;
    case OrderStatusFilled:
      return OrderStatus::Filled;
    case OrderStatusWaitToNew:
      return OrderStatus::WaitToNew;
    case OrderStatusNew:
      return OrderStatus::New;
    case OrderStatusWaitToReplace:
      return OrderStatus::WaitToReplace;
    case OrderStatusPendingReplace:
      return OrderStatus::PendingReplace;
    case OrderStatusReplaced:
      return OrderStatus::Replaced;
    case OrderStatusPartialFilled:
      return OrderStatus::PartialFilled;
    case OrderStatusWaitToCancel:
      return OrderStatus::WaitToCancel;
    case OrderStatusPendingCancel:
      return OrderStatus::PendingCancel;
    case OrderStatusRejected:
      return OrderStatus::Rejected;
    case OrderStatusCanceled:
      return OrderStatus::Canceled;
    case OrderStatusExpired:
      return OrderStatus::Expired;
    case OrderStatusPartialWithdrawal:
      return OrderStatus::PartialWithdrawal;
    case OrderStatusDelayedNotReported:
      return OrderStatus::DelayedNotReported;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_order_status_t
convert(OrderStatus status)
{
  switch (status) {
    case OrderStatus::Unknown:
      return OrderStatusUnknown;
    case OrderStatus::NotReported:
      return OrderStatusNotReported;
    case OrderStatus::ReplacedNotReported:
      return OrderStatusReplacedNotReported;
    case OrderStatus::ProtectedNotReported:
      return OrderStatusProtectedNotReported;
    case OrderStatus::VarietiesNotReported:
      return OrderStatusVarietiesNotReported;
    case OrderStatus::Filled:
      return OrderStatusFilled;
    case OrderStatus::WaitToNew:
      return OrderStatusWaitToNew;
    case OrderStatus::New:
      return OrderStatusNew;
    case OrderStatus::WaitToReplace:
      return OrderStatusWaitToReplace;
    case OrderStatus::PendingReplace:
      return OrderStatusPendingReplace;
    case OrderStatus::Replaced:
      return OrderStatusReplaced;
    case OrderStatus::PartialFilled:
      return OrderStatusPartialFilled;
    case OrderStatus::WaitToCancel:
      return OrderStatusWaitToCancel;
    case OrderStatus::PendingCancel:
      return OrderStatusPendingCancel;
    case OrderStatus::Rejected:
      return OrderStatusRejected;
    case OrderStatus::Canceled:
      return OrderStatusCanceled;
    case OrderStatus::Expired:
      return OrderStatusExpired;
    case OrderStatus::PartialWithdrawal:
      return OrderStatusPartialWithdrawal;
    case OrderStatus::DelayedNotReported:
      return OrderStatusDelayedNotReported;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline OrderSide
convert(lb_order_side_t side)
{
  switch (side) {
    case OrderSideUnknown:
      return OrderSide::Unknown;
    case OrderSideBuy:
      return OrderSide::Buy;
    case OrderSideSell:
      return OrderSide::Sell;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_order_side_t
convert(OrderSide side)
{
  switch (side) {
    case OrderSide::Unknown:
      return OrderSideUnknown;
    case OrderSide::Buy:
      return OrderSideBuy;
    case OrderSide::Sell:
      return OrderSideSell;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline OrderType
convert(lb_order_type_t ty)
{
  switch (ty) {
    case OrderTypeUnknown:
      return OrderType::Unknown;
    case OrderTypeLO:
      return OrderType::LO;
    case OrderTypeELO:
      return OrderType::ELO;
    case OrderTypeMO:
      return OrderType::MO;
    case OrderTypeAO:
      return OrderType::AO;
    case OrderTypeALO:
      return OrderType::ALO;
    case OrderTypeODD:
      return OrderType::ODD;
    case OrderTypeLIT:
      return OrderType::LIT;
    case OrderTypeMIT:
      return OrderType::MIT;
    case OrderTypeTSLPAMT:
      return OrderType::TSLPAMT;
    case OrderTypeTSLPPCT:
      return OrderType::TSLPPCT;
    case OrderTypeTSMAMT:
      return OrderType::TSMAMT;
    case OrderTypeTSMPCT:
      return OrderType::TSMPCT;
    case OrderTypeSLO:
      return OrderType::SLO;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_order_type_t
convert(OrderType ty)
{
  switch (ty) {
    case OrderType::Unknown:
      return OrderTypeUnknown;
    case OrderType::LO:
      return OrderTypeLO;
    case OrderType::ELO:
      return OrderTypeELO;
    case OrderType::MO:
      return OrderTypeMO;
    case OrderType::AO:
      return OrderTypeAO;
    case OrderType::ALO:
      return OrderTypeALO;
    case OrderType::ODD:
      return OrderTypeODD;
    case OrderType::LIT:
      return OrderTypeLIT;
    case OrderType::MIT:
      return OrderTypeMIT;
    case OrderType::TSLPAMT:
      return OrderTypeTSLPAMT;
    case OrderType::TSLPPCT:
      return OrderTypeTSLPPCT;
    case OrderType::TSMAMT:
      return OrderTypeTSMAMT;
    case OrderType::TSMPCT:
      return OrderTypeTSMPCT;
    case OrderType::SLO:
      return OrderTypeSLO;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline OrderTag
convert(lb_order_tag_t tag)
{
  switch (tag) {
    case OrderTagUnknown:
      return OrderTag::Unknown;
    case OrderTagNormal:
      return OrderTag::Normal;
    case OrderTagLongTerm:
      return OrderTag::LongTerm;
    case OrderTagGrey:
      return OrderTag::Grey;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline TimeInForceType
convert(lb_time_in_force_type_t ty)
{
  switch (ty) {
    case TimeInForceUnknown:
      return TimeInForceType::Unknown;
    case TimeInForceDay:
      return TimeInForceType::Day;
    case TimeInForceGoodTilCanceled:
      return TimeInForceType::GoodTilCanceled;
    case TimeInForceGoodTilDate:
      return TimeInForceType::GoodTilDate;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_time_in_force_type_t
convert(TimeInForceType ty)
{
  switch (ty) {
    case TimeInForceType::Unknown:
      return TimeInForceUnknown;
    case TimeInForceType::Day:
      return TimeInForceDay;
    case TimeInForceType::GoodTilCanceled:
      return TimeInForceGoodTilCanceled;
    case TimeInForceType::GoodTilDate:
      return TimeInForceGoodTilDate;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline TriggerStatus
convert(lb_trigger_status_t status)
{
  switch (status) {
    case TriggerStatusUnknown:
      return TriggerStatus::Unknown;
    case TriggerStatusDeactive:
      return TriggerStatus::Deactive;
    case TriggerStatusActive:
      return TriggerStatus::Active;
    case TriggerStatusReleased:
      return TriggerStatus::Released;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline OutsideRTH
convert(lb_outside_rth_t status)
{
  switch (status) {
    case OutsideRTHUnknown:
      return OutsideRTH::Unknown;
    case OutsideRTHOnly:
      return OutsideRTH::RTHOnly;
    case OutsideRTHAnyTime:
      return OutsideRTH::AnyTime;
    case OutsideRTHOvernight:
      return OutsideRTH::Overnight;
    case OutsideRTHOptionPreMarket:
      return OutsideRTH::OptionPreMarket;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_outside_rth_t
convert(OutsideRTH status)
{
  switch (status) {
    case OutsideRTH::Unknown:
      return OutsideRTHUnknown;
    case OutsideRTH::RTHOnly:
      return OutsideRTHOnly;
    case OutsideRTH::AnyTime:
      return OutsideRTHAnyTime;
    case OutsideRTH::Overnight:
      return OutsideRTHOvernight;
    case OutsideRTH::OptionPreMarket:
      return OutsideRTHOptionPreMarket;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline AttachedOrderType
convert(CAttachedOrderType ty)
{
  switch (ty) {
    case AttachedOrderTypeUnknown:
      return AttachedOrderType::Unknown;
    case AttachedOrderTypeProfitTaker:
      return AttachedOrderType::ProfitTaker;
    case AttachedOrderTypeStopLoss:
      return AttachedOrderType::StopLoss;
    case AttachedOrderTypeBracket:
      return AttachedOrderType::Bracket;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline CAttachedOrderType
convert(AttachedOrderType ty)
{
  switch (ty) {
    case AttachedOrderType::Unknown:
      return AttachedOrderTypeUnknown;
    case AttachedOrderType::ProfitTaker:
      return AttachedOrderTypeProfitTaker;
    case AttachedOrderType::StopLoss:
      return AttachedOrderTypeStopLoss;
    case AttachedOrderType::Bracket:
      return AttachedOrderTypeBracket;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline AttachedOrderDetail
convert(const CAttachedOrderDetail* detail)
{
  return AttachedOrderDetail{
    detail->order_id,
    convert(detail->attached_type_display),
    detail->trigger_price ? std::optional{ Decimal(detail->trigger_price) }
                          : std::nullopt,
    Decimal(detail->quantity),
    Decimal(detail->executed_qty),
    convert(detail->status),
    detail->updated_at,
    detail->withdrawn,
    detail->gtd ? std::optional{ convert(detail->gtd) } : std::nullopt,
    convert(detail->time_in_force),
    detail->counter_id,
    detail->trigger_status ? std::optional{ convert(*detail->trigger_status) } : std::nullopt,
    Decimal(detail->executed_amount),
    convert(detail->tag),
    detail->submitted_at,
    detail->executed_price ? std::optional{ Decimal(detail->executed_price) } : std::nullopt,
    detail->force_only_rth ? std::optional{ convert(*detail->force_only_rth) }
                           : std::nullopt,
    detail->reviewed,
    convert(detail->activate_order_type),
    detail->activate_rth ? std::optional{ convert(*detail->activate_rth) }
                         : std::nullopt,
    detail->submit_price ? std::optional{ Decimal(detail->submit_price) }
                         : std::nullopt,
    detail->limit_depth_level ? std::optional{ *detail->limit_depth_level }
                              : std::nullopt,
  };
}

struct CSubmitAttachedParamsStorage
{
  lb_time_in_force_type_t time_in_force;
  lb_order_type_t activate_order_type;
  lb_outside_rth_t activate_rth;
  CSubmitAttachedParams params;
};

inline CSubmitAttachedParamsStorage
convert_submit_attached(const SubmitAttachedParams& src)
{
  CSubmitAttachedParamsStorage s{};
  s.params.attached_order_type = convert(src.attached_order_type);
  s.params.profit_taker_price =
    src.profit_taker_price
      ? (const lb_decimal_t*)src.profit_taker_price.value()
      : nullptr;
  s.params.stop_loss_price =
    src.stop_loss_price ? (const lb_decimal_t*)src.stop_loss_price.value()
                        : nullptr;
  if (src.time_in_force) {
    s.time_in_force = convert(*src.time_in_force);
    s.params.time_in_force = &s.time_in_force;
  }
  s.params.expire_time = src.expire_time ? &*src.expire_time : nullptr;
  if (src.activate_order_type) {
    s.activate_order_type = convert(*src.activate_order_type);
    s.params.activate_order_type = &s.activate_order_type;
  }
  s.params.profit_taker_submit_price =
    src.profit_taker_submit_price
      ? (const lb_decimal_t*)src.profit_taker_submit_price.value()
      : nullptr;
  s.params.stop_loss_submit_price =
    src.stop_loss_submit_price
      ? (const lb_decimal_t*)src.stop_loss_submit_price.value()
      : nullptr;
  if (src.activate_rth) {
    s.activate_rth = convert(*src.activate_rth);
    s.params.activate_rth = &s.activate_rth;
  }
  s.params.profit_taker_depth_level =
    src.profit_taker_depth_level ? &*src.profit_taker_depth_level : nullptr;
  s.params.stop_loss_depth_level =
    src.stop_loss_depth_level ? &*src.stop_loss_depth_level : nullptr;
  return s;
}

struct CReplaceAttachedParamsStorage
{
  lb_time_in_force_type_t time_in_force;
  lb_order_type_t activate_order_type;
  lb_outside_rth_t activate_rth;
  CReplaceAttachedParams params;
};

inline CReplaceAttachedParamsStorage
convert_replace_attached(const ReplaceAttachedParams& src)
{
  CReplaceAttachedParamsStorage s{};
  s.params.attached_order_type = convert(src.attached_order_type);
  s.params.profit_taker_price =
    src.profit_taker_price
      ? (const lb_decimal_t*)src.profit_taker_price.value()
      : nullptr;
  s.params.stop_loss_price =
    src.stop_loss_price ? (const lb_decimal_t*)src.stop_loss_price.value()
                        : nullptr;
  if (src.time_in_force) {
    s.time_in_force = convert(*src.time_in_force);
    s.params.time_in_force = &s.time_in_force;
  }
  s.params.expire_time = src.expire_time ? &*src.expire_time : nullptr;
  if (src.activate_order_type) {
    s.activate_order_type = convert(*src.activate_order_type);
    s.params.activate_order_type = &s.activate_order_type;
  }
  s.params.profit_taker_submit_price =
    src.profit_taker_submit_price
      ? (const lb_decimal_t*)src.profit_taker_submit_price.value()
      : nullptr;
  s.params.stop_loss_submit_price =
    src.stop_loss_submit_price
      ? (const lb_decimal_t*)src.stop_loss_submit_price.value()
      : nullptr;
  if (src.activate_rth) {
    s.activate_rth = convert(*src.activate_rth);
    s.params.activate_rth = &s.activate_rth;
  }
  s.params.profit_taker_id =
    src.profit_taker_id ? &*src.profit_taker_id : nullptr;
  s.params.stop_loss_id = src.stop_loss_id ? &*src.stop_loss_id : nullptr;
  s.params.cancel_all_attached =
    src.cancel_all_attached ? &*src.cancel_all_attached : nullptr;
  s.params.main_id = src.main_id ? &*src.main_id : nullptr;
  s.params.quantity =
    src.quantity ? (const lb_decimal_t*)src.quantity.value() : nullptr;
  s.params.market_price =
    src.market_price ? (const lb_decimal_t*)src.market_price.value() : nullptr;
  s.params.profit_taker_depth_level =
    src.profit_taker_depth_level ? &*src.profit_taker_depth_level : nullptr;
  s.params.stop_loss_depth_level =
    src.stop_loss_depth_level ? &*src.stop_loss_depth_level : nullptr;
  return s;
}

inline MultiLegStrategy
convert(CMultiLegStrategy strategy)
{
  switch (strategy) {
    case MultiLegStrategyUnknown:
      return MultiLegStrategy::Unknown;
    case MultiLegStrategyCoveredCall:
      return MultiLegStrategy::CoveredCall;
    case MultiLegStrategyCoveredPut:
      return MultiLegStrategy::CoveredPut;
    case MultiLegStrategyVerticalCallSpread:
      return MultiLegStrategy::VerticalCallSpread;
    case MultiLegStrategyVerticalPutSpread:
      return MultiLegStrategy::VerticalPutSpread;
    case MultiLegStrategyCollar:
      return MultiLegStrategy::Collar;
    case MultiLegStrategyStraddle:
      return MultiLegStrategy::Straddle;
    case MultiLegStrategyStrangle:
      return MultiLegStrategy::Strangle;
    case MultiLegStrategyCalendarCallSpread:
      return MultiLegStrategy::CalendarCallSpread;
    case MultiLegStrategyCalendarPutSpread:
      return MultiLegStrategy::CalendarPutSpread;
    default:
      return MultiLegStrategy::Unknown;
  }
}

inline CMultiLegStrategy
convert(MultiLegStrategy strategy)
{
  switch (strategy) {
    case MultiLegStrategy::Unknown:
      return MultiLegStrategyUnknown;
    case MultiLegStrategy::CoveredCall:
      return MultiLegStrategyCoveredCall;
    case MultiLegStrategy::CoveredPut:
      return MultiLegStrategyCoveredPut;
    case MultiLegStrategy::VerticalCallSpread:
      return MultiLegStrategyVerticalCallSpread;
    case MultiLegStrategy::VerticalPutSpread:
      return MultiLegStrategyVerticalPutSpread;
    case MultiLegStrategy::Collar:
      return MultiLegStrategyCollar;
    case MultiLegStrategy::Straddle:
      return MultiLegStrategyStraddle;
    case MultiLegStrategy::Strangle:
      return MultiLegStrategyStrangle;
    case MultiLegStrategy::CalendarCallSpread:
      return MultiLegStrategyCalendarCallSpread;
    case MultiLegStrategy::CalendarPutSpread:
      return MultiLegStrategyCalendarPutSpread;
    default:
      return MultiLegStrategyUnknown;
  }
}

inline MultiLegPosition
convert(CMultiLegPosition position)
{
  switch (position) {
    case MultiLegPositionUnknown:
      return MultiLegPosition::Unknown;
    case MultiLegPositionLong:
      return MultiLegPosition::Long;
    case MultiLegPositionShort:
      return MultiLegPosition::Short;
    default:
      return MultiLegPosition::Unknown;
  }
}

inline ContractDirection
convert(CContractDirection direction)
{
  switch (direction) {
    case ContractDirectionUnknown:
      return ContractDirection::Unknown;
    case ContractDirectionCall:
      return ContractDirection::Call;
    case ContractDirectionPut:
      return ContractDirection::Put;
    default:
      return ContractDirection::Unknown;
  }
}

inline MultiLegOrderLeg
convert(const CMultiLegOrderLeg* leg)
{
  return MultiLegOrderLeg{
    leg->symbol,
    convert(leg->side),
    convert(leg->position),
    Decimal(leg->ratio_quantity),
    leg->strike_price ? std::optional{ Decimal(leg->strike_price) }
                      : std::nullopt,
    leg->expire_date ? std::optional{ convert(leg->expire_date) } : std::nullopt,
    convert(leg->contract_direction),
  };
}

inline MultiLegInfo
convert(const CMultiLegInfo* info)
{
  std::vector<MultiLegOrderLeg> legs;
  std::transform(info->legs,
                 info->legs + info->num_legs,
                 std::back_inserter(legs),
                 [](auto& item) { return convert(&item); });
  return MultiLegInfo{
    convert(info->strategy), info->strategy_name, info->multileg_id,
    info->code,              legs,
  };
}

inline Order
convert(const lb_order_t* order)
{
  std::vector<AttachedOrderDetail> attached_orders;
  std::transform(order->attached_orders,
                 order->attached_orders + order->num_attached_orders,
                 std::back_inserter(attached_orders),
                 [](auto& item) { return convert(&item); });
  return Order{
    order->order_id,
    convert(order->status),
    order->stock_name,
    order->quantity,
    order->executed_quantity,
    order->price ? std::optional{ Decimal(order->price) } : std::nullopt,
    order->executed_price ? std::optional{ Decimal(order->executed_price) }
                          : std::nullopt,
    order->submitted_at,
    convert(order->side),
    order->symbol,
    convert(order->order_type),
    order->last_done ? std::optional{ Decimal(order->last_done) }
                     : std::nullopt,
    order->trigger_price ? std::optional{ Decimal(order->trigger_price) }
                         : std::nullopt,
    order->msg,
    convert(order->tag),
    convert(order->time_in_force),
    order->expire_date ? std::optional{ convert(order->expire_date) }
                       : std::nullopt,
    order->updated_at ? std::optional{ *order->updated_at } : std::nullopt,
    order->trigger_at ? std::optional{ *order->trigger_at } : std::nullopt,
    order->trailing_amount ? std::optional{ Decimal(order->trailing_amount) }
                           : std::nullopt,
    order->trailing_percent ? std::optional{ Decimal(order->trailing_percent) }
                            : std::nullopt,
    order->limit_offset ? std::optional{ Decimal(order->limit_offset) }
                        : std::nullopt,
    order->trigger_status ? std::optional{ convert(*order->trigger_status) }
                          : std::nullopt,
    order->currency,
    order->outside_rth ? std::optional{ convert(*order->outside_rth) }
                       : std::nullopt,
    order->limit_depth_level ? std::optional{ *order->limit_depth_level }
                             : std::nullopt,
    order->trigger_count ? std::optional{ *order->trigger_count }
                         : std::nullopt,
    order->monitor_price ? std::optional{ Decimal(order->monitor_price) }
                         : std::nullopt,
    order->remark,
    order->delayed_until ? std::optional{ *order->delayed_until }
                         : std::nullopt,
    attached_orders,
    order->has_multi_leg ? std::optional{ convert(&order->multi_leg) }
                         : std::nullopt,
  };
}

inline SubmitOrderResponse
convert(const lb_submit_order_response_t* info)
{
  return SubmitOrderResponse{ info->order_id };
}

inline CashInfo
convert(const lb_cash_info_t* info)
{
  return CashInfo{
    Decimal(info->withdraw_cash),
    Decimal(info->available_cash),
    Decimal(info->frozen_cash),
    Decimal(info->settling_cash),
    info->currency,
    Decimal(info->redemption_cash),
  };
}

inline FrozenTransactionFee
convert(const lb_frozen_transaction_fee_t* info)
{
  return FrozenTransactionFee{
    info->currency,
    Decimal(info->frozen_transaction_fee),
  };
}

inline AccountBalance
convert(const lb_account_balance_t* info)
{
  std::vector<CashInfo> cash_infos;
  std::transform(info->cash_infos,
                 info->cash_infos + info->num_cash_infos,
                 std::back_inserter(cash_infos),
                 [](auto item) { return convert(&item); });

  std::vector<FrozenTransactionFee> frozen_transaction_fees;
  std::transform(info->frozen_transaction_fees,
                 info->frozen_transaction_fees +
                   info->num_frozen_transaction_fees,
                 std::back_inserter(frozen_transaction_fees),
                 [](auto item) { return convert(&item); });

  return AccountBalance{
    Decimal(info->total_cash),
    Decimal(info->max_finance_amount),
    Decimal(info->remaining_finance_amount),
    info->risk_level,
    Decimal(info->margin_call),
    info->currency,
    cash_infos,
    Decimal(info->net_assets),
    Decimal(info->init_margin),
    Decimal(info->maintenance_margin),
    Decimal(info->buy_power),
    frozen_transaction_fees,
  };
}

inline CashFlowDirection
convert(lb_cash_flow_direction_t ty)
{
  switch (ty) {
    case CashFlowDirectionUnknown:
      return CashFlowDirection::Unknown;
    case CashFlowDirectionOut:
      return CashFlowDirection::Out;
    case CashFlowDirectionIn:
      return CashFlowDirection::In;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline BalanceType
convert(lb_balance_type_t ty)
{
  switch (ty) {
    case BalanceTypeUnknown:
      return BalanceType::Unknown;
    case BalanceTypeCash:
      return BalanceType::Cash;
    case BalanceTypeStock:
      return BalanceType::Stock;
    case BalanceTypeFund:
      return BalanceType::Fund;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_balance_type_t
convert(BalanceType ty)
{
  switch (ty) {
    case BalanceType::Unknown:
      return BalanceTypeUnknown;
    case BalanceType::Cash:
      return BalanceTypeCash;
    case BalanceType::Stock:
      return BalanceTypeStock;
    case BalanceType::Fund:
      return BalanceTypeFund;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline CashFlow
convert(const lb_cash_flow_t* flow)
{
  return CashFlow{
    flow->transaction_flow_name,
    convert(flow->direction),
    convert(flow->business_type),
    Decimal(flow->balance),
    flow->currency,
    flow->business_time,
    flow->symbol ? std::optional{ flow->symbol } : std::nullopt,
    flow->description,
  };
}

inline FundPosition
convert(const lb_fund_position_t* position)
{
  return FundPosition{
    position->counter_id,
    Decimal(position->current_net_asset_value),
    position->net_asset_value_day,
    position->symbol_name,
    position->currency,
    Decimal(position->cost_net_asset_value),
    Decimal(position->holding_units),
  };
}

inline FundPositionChannel
convert(const lb_fund_position_channel_t* channel)
{
  std::vector<FundPosition> positions;
  std::transform(channel->positions,
                 channel->positions + channel->num_positions,
                 std::back_inserter(positions),
                 [](auto position) { return convert(&position); });
  return FundPositionChannel{ channel->account_channel, positions };
}

inline FundPositionsResponse
convert(const lb_fund_position_response_t* resp)
{
  std::vector<FundPositionChannel> channels;
  std::transform(resp->channels,
                 resp->channels + resp->num_channels,
                 std::back_inserter(channels),
                 [](auto channel) { return convert(&channel); });
  return FundPositionsResponse{ channels };
}

inline StockPosition
convert(const lb_stock_position_t* position)
{
  return StockPosition{
    position->symbol,
    position->symbol_name,
    position->quantity,
    position->available_quantity,
    position->currency,
    Decimal(position->cost_price),
    convert(position->market),
    position->init_quantity ? std::optional{ position->init_quantity }
                            : std::nullopt,
  };
}

inline StockPositionChannel
convert(const lb_stock_position_channel_t* channel)
{
  std::vector<StockPosition> positions;
  std::transform(channel->positions,
                 channel->positions + channel->num_positions,
                 std::back_inserter(positions),
                 [](auto position) { return convert(&position); });
  return StockPositionChannel{ channel->account_channel, positions };
}

inline StockPositionsResponse
convert(const lb_stock_position_response_t* resp)
{
  std::vector<StockPositionChannel> channels;
  std::transform(resp->channels,
                 resp->channels + resp->num_channels,
                 std::back_inserter(channels),
                 [](auto channel) { return convert(&channel); });
  return StockPositionsResponse{ channels };
}

inline PushOrderChanged
convert(const lb_push_order_changed_t* info)
{
  return PushOrderChanged{
    convert(info->side),
    info->stock_name,
    info->submitted_quantity,
    info->symbol,
    convert(info->order_type),
    Decimal(info->submitted_price),
    info->executed_quantity,
    info->executed_price ? std::optional{ Decimal(info->executed_price) }
                         : std::nullopt,
    info->order_id,
    info->currency,
    convert(info->status),
    info->submitted_at,
    info->updated_at,
    info->trigger_price ? std::optional{ Decimal(info->trigger_price) }
                        : std::nullopt,
    info->msg,
    convert(info->tag),
    info->trigger_status ? std::optional{ convert(*info->trigger_status) }
                         : std::nullopt,
    info->trigger_at ? std::optional{ *info->trigger_at } : std::nullopt,
    info->trailing_amount ? std::optional{ Decimal(info->trailing_amount) }
                          : std::nullopt,
    info->trailing_percent ? std::optional{ Decimal(info->trailing_percent) }
                           : std::nullopt,
    info->limit_offset ? std::optional{ Decimal(info->limit_offset) }
                       : std::nullopt,
    info->account_no,
    info->last_share ? std::optional{ Decimal(info->last_share) }
                     : std::nullopt,
    info->last_price ? std::optional{ Decimal(info->last_price) }
                     : std::nullopt,
    info->remark,
    info->has_multi_leg ? std::optional{ convert(&info->multi_leg) }
                        : std::nullopt,
  };
}

inline WatchlistSecurity
convert(const lb_watchlist_security_t* info)
{
  return WatchlistSecurity{
    info->symbol,
    convert(info->market),
    info->name,
    info->watched_price ? std::optional{ Decimal(info->watched_price) }
                        : std::nullopt,
    info->watched_at,
  };
}

inline WatchlistGroup
convert(const lb_watchlist_group_t* info)
{
  std::vector<WatchlistSecurity> securities;
  std::transform(info->securities,
                 info->securities + info->num_securities,
                 std::back_inserter(securities),
                 [](auto item) { return convert(&item); });
  return WatchlistGroup{ info->id, info->name, securities };
}

inline MarginRatio
convert(const lb_margin_ratio_t* info)
{
  return MarginRatio{ Decimal(info->im_factor),
                      Decimal(info->mm_factor),
                      Decimal(info->fm_factor) };
}

inline RiskAssessment
convert(const lb_risk_assessment_t* info)
{
  std::map<std::string, std::string> approvals;
  for (size_t i = 0; i < info->num_approvals; ++i) {
    const auto& entry = info->approvals[i];
    approvals.emplace(entry.key ? entry.key : "",
                      entry.value ? entry.value : "");
  }
  std::map<std::string, int64_t> deadlines;
  for (size_t i = 0; i < info->num_deadlines; ++i) {
    const auto& entry = info->deadlines[i];
    deadlines.emplace(entry.key ? entry.key : "", entry.value);
  }
  std::vector<std::string> strategy_risk_levels(
    info->strategy_risk_levels,
    info->strategy_risk_levels + info->num_strategy_risk_levels);
  return RiskAssessment{ info->risk,
                         info->pi,
                         std::move(approvals),
                         info->re_authentication,
                         info->pi_end_at,
                         std::move(deadlines),
                         info->risk_assessment_at,
                         info->score,
                         std::move(strategy_risk_levels) };
}

inline OrderHistoryDetail
convert(const lb_order_history_detail_t* history)
{
  return OrderHistoryDetail{
    Decimal(history->price),   history->quantity, convert(history->status),
    std::string(history->msg), history->time,
  };
}

inline OrderChargeFee
convert(const lb_order_charge_fee_t* item)
{
  return OrderChargeFee{
    std::string(item->code),
    std::string(item->name),
    Decimal(item->amount),
    std::string(item->currency),
  };
}

inline ChargeCategoryCode
convert(lb_charge_category_code_t code)
{
  switch (code) {
    case ChargeCategoryCodeBroker:
      return ChargeCategoryCode::Broker;
    case ChargeCategoryCodeThird:
      return ChargeCategoryCode::Third;
    default:
      return ChargeCategoryCode::Unknown;
  }
}

inline CommissionFreeStatus
convert(lb_commission_free_status_t status)
{
  switch (status) {
    case CommissionFreeStatusNone:
      return CommissionFreeStatus::None;
    case CommissionFreeStatusCalculated:
      return CommissionFreeStatus::Calculated;
    case CommissionFreeStatusPending:
      return CommissionFreeStatus::Pending;
    case CommissionFreeStatusReady:
      return CommissionFreeStatus::Ready;
    default:
      return CommissionFreeStatus::Unknown;
  }
}

inline DeductionStatus
convert(lb_deduction_status_t status)
{
  switch (status) {
    case DeductionStatusNone:
      return DeductionStatus::None;
    case DeductionStatusNoData:
      return DeductionStatus::NoData;
    case DeductionStatusPending:
      return DeductionStatus::Pending;
    case DeductionStatusDone:
      return DeductionStatus::Done;
    default:
      return DeductionStatus::Unknown;
  }
}

inline OrderChargeItem
convert(const lb_order_charge_item_t* item)
{
  std::vector<OrderChargeFee> fees;
  std::transform(item->fees,
                 item->fees + item->num_fees,
                 std::back_inserter(fees),
                 [](auto item) { return convert(&item); });

  return OrderChargeItem{
    convert(item->code),
    std::string(item->name),
    fees,
  };
}

inline OrderChargeDetail
convert(const lb_order_charge_detail_t* detail)
{
  std::vector<OrderChargeItem> items;
  std::transform(detail->items,
                 detail->items + detail->num_items,
                 std::back_inserter(items),
                 [](auto item) { return convert(&item); });

  return OrderChargeDetail{
    Decimal(detail->total_amount),
    std::string(detail->currency),
    items,
  };
}

inline OrderDetail
convert(const lb_order_detail_t* order)
{
  std::vector<OrderHistoryDetail> history;
  std::transform(order->history,
                 order->history + order->num_history,
                 std::back_inserter(history),
                 [](auto item) { return convert(&item); });

  std::vector<AttachedOrderDetail> attached_orders;
  std::transform(order->attached_orders,
                 order->attached_orders + order->num_attached_orders,
                 std::back_inserter(attached_orders),
                 [](auto& item) { return convert(&item); });

  return OrderDetail{
    order->order_id,
    convert(order->status),
    order->stock_name,
    order->quantity,
    order->executed_quantity,
    order->price ? std::optional{ Decimal(order->price) } : std::nullopt,
    order->executed_price ? std::optional{ Decimal(order->executed_price) }
                          : std::nullopt,
    order->submitted_at,
    convert(order->side),
    order->symbol,
    convert(order->order_type),
    order->last_done ? std::optional{ Decimal(order->last_done) }
                     : std::nullopt,
    order->trigger_price ? std::optional{ Decimal(order->trigger_price) }
                         : std::nullopt,
    order->msg,
    convert(order->tag),
    convert(order->time_in_force),
    order->expire_date ? std::optional{ convert(order->expire_date) }
                       : std::nullopt,
    order->updated_at ? std::optional{ *order->updated_at } : std::nullopt,
    order->trigger_at ? std::optional{ *order->trigger_at } : std::nullopt,
    order->trailing_amount ? std::optional{ Decimal(order->trailing_amount) }
                           : std::nullopt,
    order->trailing_percent ? std::optional{ Decimal(order->trailing_percent) }
                            : std::nullopt,
    order->limit_offset ? std::optional{ Decimal(order->limit_offset) }
                        : std::nullopt,
    order->trigger_status ? std::optional{ convert(*order->trigger_status) }
                          : std::nullopt,
    order->currency,
    order->outside_rth ? std::optional{ convert(*order->outside_rth) }
                       : std::nullopt,
    order->limit_depth_level ? std::optional{ *order->limit_depth_level }
                             : std::nullopt,
    order->trigger_count ? std::optional{ *order->trigger_count }
                         : std::nullopt,
    order->monitor_price ? std::optional{ Decimal(order->monitor_price) }
                         : std::nullopt,
    order->remark,
    order->delayed_until ? std::optional{ *order->delayed_until }
                         : std::nullopt,
    convert(order->free_status),
    order->free_amount ? std::optional{ Decimal(order->free_amount) }
                       : std::nullopt,
    order->free_currency ? std::optional{ std::string(order->free_currency) }
                         : std::nullopt,
    convert(order->deductions_status),
    order->deductions_amount
      ? std::optional{ Decimal(order->deductions_amount) }
      : std::nullopt,
    order->deductions_currency
      ? std::optional{ std::string(order->deductions_currency) }
      : std::nullopt,
    convert(order->platform_deducted_status),
    order->platform_deducted_amount
      ? std::optional{ Decimal(order->platform_deducted_amount) }
      : std::nullopt,
    order->platform_deducted_currency
      ? std::optional{ std::string(order->platform_deducted_currency) }
      : std::nullopt,
    history,
    order->has_charge_detail ? std::optional{ convert(&order->charge_detail) } : std::nullopt,
    attached_orders,
    order->has_multi_leg ? std::optional{ convert(&order->multi_leg) }
                         : std::nullopt,
  };
}

/// Convert a nullable grid response numeric field (a null pointer means "no
/// value") to an optional decimal.
inline std::optional<Decimal>
convert_grid_opt_decimal(const lb_decimal_t* d)
{
  if (d == nullptr) {
    return std::nullopt;
  }
  return std::optional<Decimal>(Decimal(d));
}

inline SubmitGridOrderResponse
convert(const lb_submit_grid_order_response_t* info)
{
  return SubmitGridOrderResponse{ info->order_id };
}

inline GridOrder
convert(const lb_grid_order_t* o)
{
  return GridOrder{
    o->order_id,
    o->symbol,
    o->stock_name,
    o->market,
    o->status,
    o->grid_status,
    convert_grid_opt_decimal(o->submitted_base_price),
    convert_grid_opt_decimal(o->current_base_price),
    convert_grid_opt_decimal(o->pre_trigger_base_price),
    convert_grid_opt_decimal(o->post_trigger_base_price),
    convert_grid_opt_decimal(o->upper_limit_price),
    convert_grid_opt_decimal(o->lower_limit_price),
    static_cast<TriggerPriceType>(o->trigger_price_type),
    convert_grid_opt_decimal(o->trigger_spread_up),
    convert_grid_opt_decimal(o->trigger_spread_down),
    convert_grid_opt_decimal(o->trigger_percent_up),
    convert_grid_opt_decimal(o->trigger_percent_down),
    convert_grid_opt_decimal(o->pullback_percent),
    convert_grid_opt_decimal(o->pullback_spread),
    convert_grid_opt_decimal(o->rebound_percent),
    convert_grid_opt_decimal(o->rebound_spread),
    o->trigger_sell_order_type,
    o->trigger_buy_order_type,
    o->trigger_sell_depth,
    o->trigger_buy_depth,
    convert_grid_opt_decimal(o->trigger_quantity),
    convert_grid_opt_decimal(o->trigger_sell_quantity),
    convert_grid_opt_decimal(o->trigger_buy_quantity),
    convert_grid_opt_decimal(o->upper_limit_quantity),
    convert_grid_opt_decimal(o->lower_limit_quantity),
    static_cast<GridLimitEvent>(o->upper_limit_event),
    static_cast<GridLimitEvent>(o->lower_limit_event),
    o->multiple_trigger,
    o->trigger_times,
    convert_grid_opt_decimal(o->total_buy_quantity),
    convert_grid_opt_decimal(o->total_sell_quantity),
    convert_grid_opt_decimal(o->total_profit_balance),
    o->settlement_currency,
    static_cast<GridTimeInForce>(o->time_in_force),
    o->gtd,
    o->created_at ? std::optional{ *o->created_at } : std::nullopt,
    o->rth,
    o->support_shortsell,
    o->grid_order_type_up,
    o->grid_order_type_down,
  };
}

inline GridOrderSubOrder
convert(const lb_grid_order_sub_order_t* s)
{
  return GridOrderSubOrder{
    s->id,
    convert_grid_opt_decimal(s->price),
    s->order_type,
    convert_grid_opt_decimal(s->quantity),
    convert_grid_opt_decimal(s->executed_qty),
    s->action,
    s->status,
    s->submitted_at ? std::optional{ *s->submitted_at } : std::nullopt,
    s->rth,
  };
}

inline GridOrderHistory
convert(const lb_grid_order_history_t* h)
{
  return GridOrderHistory{
    h->history_id,
    h->created_at ? std::optional{ *h->created_at } : std::nullopt,
    h->status,
    h->suspend_reason,
    h->reason,
  };
}

inline GridOrderDetail
convert(const lb_grid_order_detail_t* d)
{
  std::vector<GridOrderSubOrder> grid_sub_orders;
  std::transform(d->grid_sub_orders,
                 d->grid_sub_orders + d->num_grid_sub_orders,
                 std::back_inserter(grid_sub_orders),
                 [](auto& item) { return convert(&item); });

  std::vector<GridOrderHistory> grid_order_history;
  std::transform(d->grid_order_history,
                 d->grid_order_history + d->num_grid_order_history,
                 std::back_inserter(grid_order_history),
                 [](auto& item) { return convert(&item); });

  return GridOrderDetail{
    d->order_id,
    d->symbol,
    d->stock_name,
    d->status,
    d->grid_status,
    d->suspend_reason,
    d->sleeping_reason,
    convert_grid_opt_decimal(d->submitted_base_price),
    convert_grid_opt_decimal(d->current_base_price),
    convert_grid_opt_decimal(d->upper_limit_price),
    convert_grid_opt_decimal(d->lower_limit_price),
    static_cast<TriggerPriceType>(d->trigger_price_type),
    convert_grid_opt_decimal(d->trigger_spread_up),
    convert_grid_opt_decimal(d->trigger_spread_down),
    convert_grid_opt_decimal(d->trigger_percent_up),
    convert_grid_opt_decimal(d->trigger_percent_down),
    convert_grid_opt_decimal(d->pullback_percent),
    convert_grid_opt_decimal(d->pullback_spread),
    convert_grid_opt_decimal(d->rebound_percent),
    convert_grid_opt_decimal(d->rebound_spread),
    d->multiple_trigger,
    static_cast<GridTimeInForce>(d->time_in_force),
    convert_grid_opt_decimal(d->trigger_quantity),
    convert_grid_opt_decimal(d->trigger_sell_quantity),
    convert_grid_opt_decimal(d->trigger_buy_quantity),
    convert_grid_opt_decimal(d->upper_limit_quantity),
    convert_grid_opt_decimal(d->lower_limit_quantity),
    static_cast<GridLimitEvent>(d->upper_limit_event),
    static_cast<GridLimitEvent>(d->lower_limit_event),
    d->trigger_sell_depth,
    d->trigger_buy_depth,
    d->created_at ? std::optional{ *d->created_at } : std::nullopt,
    d->updated_at ? std::optional{ *d->updated_at } : std::nullopt,
    d->settlement_currency,
    d->expire_time ? std::optional{ *d->expire_time } : std::nullopt,
    d->gtd,
    grid_sub_orders,
    d->sub_has_more,
    grid_order_history,
    d->history_has_more,
    d->support_shortsell,
    d->rth,
    d->grid_order_type_up,
    d->grid_order_type_down,
  };
}

inline TriggerOrder
convert(const lb_trigger_order_t* t)
{
  return TriggerOrder{
    t->id,
    t->status,
    t->name,
    t->symbol,
    convert_grid_opt_decimal(t->price),
    convert_grid_opt_decimal(t->quantity),
    convert_grid_opt_decimal(t->executed_price),
    convert_grid_opt_decimal(t->executed_qty),
    t->submitted_at ? std::optional{ *t->submitted_at } : std::nullopt,
    t->action,
    t->order_type,
    convert_grid_opt_decimal(t->trigger_price),
    t->msg,
    t->currency,
    convert_grid_opt_decimal(t->last_done),
    t->updated_at ? std::optional{ *t->updated_at } : std::nullopt,
    static_cast<GridTimeInForce>(t->time_in_force),
    t->gtd,
    t->trigger_at ? std::optional{ *t->trigger_at } : std::nullopt,
    t->trigger_status,
  };
}

inline GridBidSize
convert(const lb_grid_bid_size_t* b)
{
  return GridBidSize{
    convert_grid_opt_decimal(b->str_proceed),
    convert_grid_opt_decimal(b->end_proceed),
    convert_grid_opt_decimal(b->bid_size),
  };
}

inline GridChannelInfo
convert(const lb_grid_channel_info_t* c)
{
  std::vector<std::string> settlement_currency;
  std::transform(c->settlement_currency,
                 c->settlement_currency + c->num_settlement_currency,
                 std::back_inserter(settlement_currency),
                 [](auto item) { return std::string(item); });

  return GridChannelInfo{
    c->strategy_granted,
    c->support_rth,
    c->currency,
    settlement_currency,
  };
}

inline GridSymbolInfo
convert(const lb_grid_symbol_info_t* info)
{
  std::vector<GridBidSize> bid_sizes;
  std::transform(info->bid_sizes,
                 info->bid_sizes + info->num_bid_sizes,
                 std::back_inserter(bid_sizes),
                 [](auto& item) { return convert(&item); });

  return GridSymbolInfo{
    info->name,
    convert_grid_opt_decimal(info->last_done),
    convert_grid_opt_decimal(info->lot_size),
    convert_grid_opt_decimal(info->buy_lot_size),
    convert_grid_opt_decimal(info->sell_lot_size),
    bid_sizes,
    convert(&info->channel_info),
  };
}

inline GridOrdersResponse
convert(const lb_grid_orders_response_t* resp)
{
  std::vector<GridOrder> grid_order;
  std::transform(resp->grid_order,
                 resp->grid_order + resp->num_grid_order,
                 std::back_inserter(grid_order),
                 [](auto& item) { return convert(&item); });

  return GridOrdersResponse{
    grid_order,
    resp->has_more,
  };
}

inline GridTriggerHistoryResponse
convert(const lb_grid_trigger_history_response_t* resp)
{
  std::vector<TriggerOrder> trigger_orders;
  std::transform(resp->trigger_orders,
                 resp->trigger_orders + resp->num_trigger_orders,
                 std::back_inserter(trigger_orders),
                 [](auto& item) { return convert(&item); });

  return GridTriggerHistoryResponse{
    trigger_orders,
    resp->has_more,
  };
}

inline PushGridOrderChanged
convert(const lb_push_grid_order_changed_t* p)
{
  return PushGridOrderChanged{
    p->order_id,
    p->status,
    p->symbol,
    p->suspend_reason,
    p->submitted_base_price,
    p->current_base_price,
    p->upper_limit_price,
    p->lower_limit_price,
    p->trigger_price_type,
    p->trigger_quantity,
    p->settlement_currency,
    p->time_in_force,
    p->rth,
    p->grid_order_type_up,
    p->grid_order_type_down,
  };
}

inline lb_grid_trade_rule_t
convert_grid_trade_rule(const GridTradeRule& src)
{
  lb_grid_trade_rule_t r = {
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
  };
  r.submitted_base_price =
    src.submitted_base_price
      ? (const lb_decimal_t*)src.submitted_base_price.value()
      : nullptr;
  r.upper_limit_price = src.upper_limit_price
                          ? (const lb_decimal_t*)src.upper_limit_price.value()
                          : nullptr;
  r.lower_limit_price = src.lower_limit_price
                          ? (const lb_decimal_t*)src.lower_limit_price.value()
                          : nullptr;
  r.trigger_price_type =
    src.trigger_price_type
      ? reinterpret_cast<const int32_t*>(&*src.trigger_price_type)
      : nullptr;
  r.trigger_spread_up = src.trigger_spread_up
                          ? (const lb_decimal_t*)src.trigger_spread_up.value()
                          : nullptr;
  r.trigger_spread_down =
    src.trigger_spread_down
      ? (const lb_decimal_t*)src.trigger_spread_down.value()
      : nullptr;
  r.trigger_percent_up =
    src.trigger_percent_up
      ? (const lb_decimal_t*)src.trigger_percent_up.value()
      : nullptr;
  r.trigger_percent_down =
    src.trigger_percent_down
      ? (const lb_decimal_t*)src.trigger_percent_down.value()
      : nullptr;
  r.multiple_trigger = src.multiple_trigger ? &*src.multiple_trigger : nullptr;
  r.time_in_force =
    src.time_in_force
      ? reinterpret_cast<const int32_t*>(&*src.time_in_force)
      : nullptr;
  r.upper_limit_quantity =
    src.upper_limit_quantity
      ? (const lb_decimal_t*)src.upper_limit_quantity.value()
      : nullptr;
  r.lower_limit_quantity =
    src.lower_limit_quantity
      ? (const lb_decimal_t*)src.lower_limit_quantity.value()
      : nullptr;
  r.expire_time = src.expire_time ? &*src.expire_time : nullptr;
  r.upper_limit_event =
    src.upper_limit_event
      ? reinterpret_cast<const int32_t*>(&*src.upper_limit_event)
      : nullptr;
  r.lower_limit_event =
    src.lower_limit_event
      ? reinterpret_cast<const int32_t*>(&*src.lower_limit_event)
      : nullptr;
  r.trigger_sell_depth =
    src.trigger_sell_depth ? &*src.trigger_sell_depth : nullptr;
  r.trigger_buy_depth =
    src.trigger_buy_depth ? &*src.trigger_buy_depth : nullptr;
  r.trigger_quantity = src.trigger_quantity
                         ? (const lb_decimal_t*)src.trigger_quantity.value()
                         : nullptr;
  r.support_shortsell =
    src.support_shortsell ? &*src.support_shortsell : nullptr;
  r.rth = src.rth ? &*src.rth : nullptr;
  r.grid_order_type_up =
    src.grid_order_type_up ? src.grid_order_type_up->c_str() : nullptr;
  r.grid_order_type_down =
    src.grid_order_type_down ? src.grid_order_type_down->c_str() : nullptr;
  return r;
}

inline lb_securities_update_mode_t
convert(SecuritiesUpdateMode mode)
{
  switch (mode) {
    case SecuritiesUpdateMode::Add:
      return SecuritiesUpdateModeAdd;
    case SecuritiesUpdateMode::Remove:
      return SecuritiesUpdateModeRemove;
    case SecuritiesUpdateMode::Replace:
      return SecuritiesUpdateModeReplace;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_calc_index_t
convert(CalcIndex index)
{
  switch (index) {
    case CalcIndex::LastDone:
      return CalcIndexLastDone;
    case CalcIndex::ChangeValue:
      return CalcIndexChangeValue;
    case CalcIndex::ChangeRate:
      return CalcIndexChangeRate;
    case CalcIndex::Volume:
      return CalcIndexVolume;
    case CalcIndex::Turnover:
      return CalcIndexTurnover;
    case CalcIndex::YtdChangeRate:
      return CalcIndexYtdChangeRate;
    case CalcIndex::TurnoverRate:
      return CalcIndexTurnoverRate;
    case CalcIndex::TotalMarketValue:
      return CalcIndexTotalMarketValue;
    case CalcIndex::CapitalFlow:
      return CalcIndexCapitalFlow;
    case CalcIndex::Amplitude:
      return CalcIndexAmplitude;
    case CalcIndex::VolumeRatio:
      return CalcIndexVolumeRatio;
    case CalcIndex::PeTtmRatio:
      return CalcIndexPeTtmRatio;
    case CalcIndex::PbRatio:
      return CalcIndexPbRatio;
    case CalcIndex::DividendRatioTtm:
      return CalcIndexDividendRatioTtm;
    case CalcIndex::FiveDayChangeRate:
      return CalcIndexFiveDayChangeRate;
    case CalcIndex::TenDayChangeRate:
      return CalcIndexTenDayChangeRate;
    case CalcIndex::HalfYearChangeRate:
      return CalcIndexHalfYearChangeRate;
    case CalcIndex::FiveMinutesChangeRate:
      return CalcIndexFiveMinutesChangeRate;
    case CalcIndex::ExpiryDate:
      return CalcIndexExpiryDate;
    case CalcIndex::StrikePrice:
      return CalcIndexStrikePrice;
    case CalcIndex::UpperStrikePrice:
      return CalcIndexUpperStrikePrice;
    case CalcIndex::LowerStrikePrice:
      return CalcIndexLowerStrikePrice;
    case CalcIndex::OutstandingQty:
      return CalcIndexOutstandingQty;
    case CalcIndex::OutstandingRatio:
      return CalcIndexOutstandingRatio;
    case CalcIndex::Premium:
      return CalcIndexPremium;
    case CalcIndex::ItmOtm:
      return CalcIndexItmOtm;
    case CalcIndex::ImpliedVolatility:
      return CalcIndexImpliedVolatility;
    case CalcIndex::WarrantDelta:
      return CalcIndexWarrantDelta;
    case CalcIndex::CallPrice:
      return CalcIndexCallPrice;
    case CalcIndex::ToCallPrice:
      return CalcIndexToCallPrice;
    case CalcIndex::EffectiveLeverage:
      return CalcIndexEffectiveLeverage;
    case CalcIndex::LeverageRatio:
      return CalcIndexLeverageRatio;
    case CalcIndex::ConversionRatio:
      return CalcIndexConversionRatio;
    case CalcIndex::BalancePoint:
      return CalcIndexBalancePoint;
    case CalcIndex::OpenInterest:
      return CalcIndexOpenInterest;
    case CalcIndex::Delta:
      return CalcIndexDelta;
    case CalcIndex::Gamma:
      return CalcIndexGamma;
    case CalcIndex::Theta:
      return CalcIndexTheta;
    case CalcIndex::Vega:
      return CalcIndexVega;
    case CalcIndex::Rho:
      return CalcIndexRho;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline SecurityCalcIndex
convert(const lb_security_calc_index_t* resp)
{
  return SecurityCalcIndex{
    resp->symbol,
    resp->last_done ? std::optional{ Decimal(resp->last_done) } : std::nullopt,
    resp->change_value ? std::optional{ Decimal(resp->change_value) }
                       : std::nullopt,
    resp->change_rate ? std::optional{ Decimal(resp->change_rate) }
                      : std::nullopt,
    resp->volume ? std::optional{ *resp->volume } : std::nullopt,
    resp->turnover ? std::optional{ Decimal(resp->turnover) } : std::nullopt,
    resp->ytd_change_rate ? std::optional{ Decimal(resp->ytd_change_rate) }
                          : std::nullopt,
    resp->turnover_rate ? std::optional{ Decimal(resp->turnover_rate) }
                        : std::nullopt,
    resp->total_market_value
      ? std::optional{ Decimal(resp->total_market_value) }
      : std::nullopt,
    resp->capital_flow ? std::optional{ Decimal(resp->capital_flow) }
                       : std::nullopt,
    resp->amplitude ? std::optional{ Decimal(resp->amplitude) } : std::nullopt,
    resp->volume_ratio ? std::optional{ Decimal(resp->volume_ratio) }
                       : std::nullopt,
    resp->pe_ttm_ratio ? std::optional{ Decimal(resp->pe_ttm_ratio) }
                       : std::nullopt,
    resp->pb_ratio ? std::optional{ Decimal(resp->pb_ratio) } : std::nullopt,
    resp->dividend_ratio_ttm
      ? std::optional{ Decimal(resp->dividend_ratio_ttm) }
      : std::nullopt,
    resp->five_day_change_rate
      ? std::optional{ Decimal(resp->five_day_change_rate) }
      : std::nullopt,
    resp->ten_day_change_rate
      ? std::optional{ Decimal(resp->ten_day_change_rate) }
      : std::nullopt,
    resp->half_year_change_rate
      ? std::optional{ Decimal(resp->half_year_change_rate) }
      : std::nullopt,
    resp->five_minutes_change_rate
      ? std::optional{ Decimal(resp->five_minutes_change_rate) }
      : std::nullopt,
    resp->expiry_date ? std::optional{ convert(resp->expiry_date) }
                      : std::nullopt,
    resp->strike_price ? std::optional{ Decimal(resp->strike_price) }
                       : std::nullopt,
    resp->upper_strike_price
      ? std::optional{ Decimal(resp->upper_strike_price) }
      : std::nullopt,
    resp->lower_strike_price
      ? std::optional{ Decimal(resp->lower_strike_price) }
      : std::nullopt,
    resp->outstanding_qty ? std::optional{ *resp->outstanding_qty }
                          : std::nullopt,
    resp->outstanding_ratio ? std::optional{ Decimal(resp->outstanding_ratio) }
                            : std::nullopt,
    resp->premium ? std::optional{ Decimal(resp->premium) } : std::nullopt,
    resp->itm_otm ? std::optional{ Decimal(resp->itm_otm) } : std::nullopt,
    resp->implied_volatility
      ? std::optional{ Decimal(resp->implied_volatility) }
      : std::nullopt,
    resp->warrant_delta ? std::optional{ Decimal(resp->warrant_delta) }
                        : std::nullopt,
    resp->call_price ? std::optional{ Decimal(resp->call_price) }
                     : std::nullopt,
    resp->to_call_price ? std::optional{ Decimal(resp->to_call_price) }
                        : std::nullopt,
    resp->effective_leverage
      ? std::optional{ Decimal(resp->effective_leverage) }
      : std::nullopt,
    resp->leverage_ratio ? std::optional{ Decimal(resp->leverage_ratio) }
                         : std::nullopt,
    resp->conversion_ratio ? std::optional{ Decimal(resp->conversion_ratio) }
                           : std::nullopt,
    resp->balance_point ? std::optional{ Decimal(resp->balance_point) }
                        : std::nullopt,
    resp->open_interest ? std::optional{ *resp->open_interest } : std::nullopt,
    resp->delta ? std::optional{ Decimal(resp->delta) } : std::nullopt,
    resp->gamma ? std::optional{ Decimal(resp->gamma) } : std::nullopt,
    resp->theta ? std::optional{ Decimal(resp->theta) } : std::nullopt,
    resp->vega ? std::optional{ Decimal(resp->vega) } : std::nullopt,
    resp->rho ? std::optional{ Decimal(resp->rho) } : std::nullopt,
  };
}

inline lb_sort_order_type_t
convert(SortOrderType ty)
{
  switch (ty) {
    case SortOrderType::Ascending:
      return SortOrderAscending;
    case SortOrderType::Descending:
      return SortOrderDescending;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_warrant_sort_by_t
convert(WarrantSortBy ty)
{
  switch (ty) {
    case WarrantSortBy::LastDone:
      return WarrantSortByLastDone;
    case WarrantSortBy::ChangeRate:
      return WarrantSortByChangeRate;
    case WarrantSortBy::ChangeValue:
      return WarrantSortByChangeValue;
    case WarrantSortBy::Volume:
      return WarrantSortByVolume;
    case WarrantSortBy::Turnover:
      return WarrantSortByTurnover;
    case WarrantSortBy::ExpiryDate:
      return WarrantSortByExpiryDate;
    case WarrantSortBy::StrikePrice:
      return WarrantSortByStrikePrice;
    case WarrantSortBy::UpperStrikePrice:
      return WarrantSortByUpperStrikePrice;
    case WarrantSortBy::LowerStrikePrice:
      return WarrantSortByLowerStrikePrice;
    case WarrantSortBy::OutstandingQuantity:
      return WarrantSortByOutstandingQuantity;
    case WarrantSortBy::OutstandingRatio:
      return WarrantSortByOutstandingRatio;
    case WarrantSortBy::Premium:
      return WarrantSortByPremium;
    case WarrantSortBy::ItmOtm:
      return WarrantSortByItmOtm;
    case WarrantSortBy::ImpliedVolatility:
      return WarrantSortByImpliedVolatility;
    case WarrantSortBy::Delta:
      return WarrantSortByDelta;
    case WarrantSortBy::CallPrice:
      return WarrantSortByCallPrice;
    case WarrantSortBy::ToCallPrice:
      return WarrantSortByToCallPrice;
    case WarrantSortBy::EffectiveLeverage:
      return WarrantSortByEffectiveLeverage;
    case WarrantSortBy::LeverageRatio:
      return WarrantSortByLeverageRatio;
    case WarrantSortBy::ConversionRatio:
      return WarrantSortByConversionRatio;
    case WarrantSortBy::BalancePoint:
      return WarrantSortByBalancePoint;
    case WarrantSortBy::Status:
      return WarrantSortByStatus;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_filter_warrant_expiry_date_t
convert(FilterWarrantExpiryDate ty)
{
  switch (ty) {
    case FilterWarrantExpiryDate::LT_3:
      return WarrantExpiryDate_LT_3;
    case FilterWarrantExpiryDate::Between_3_6:
      return WarrantExpiryDate_Between_3_6;
    case FilterWarrantExpiryDate::Between_6_12:
      return WarrantExpiryDate_Between_6_12;
    case FilterWarrantExpiryDate::GT_12:
      return WarrantExpiryDate_GT_12;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_filter_warrant_in_out_bounds_type_t
convert(FilterWarrantInOutBoundsType ty)
{
  switch (ty) {
    case FilterWarrantInOutBoundsType::In:
      return WarrantInOutBoundsType_In;
    case FilterWarrantInOutBoundsType::Out:
      return WarrantInOutBoundsType_Out;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_warrant_status_t
convert(WarrantStatus ty)
{
  switch (ty) {
    case WarrantStatus::Unknown:
      return WarrantStatusUnknown;
    case WarrantStatus::Suspend:
      return WarrantStatusSuspend;
    case WarrantStatus::PrepareList:
      return WarrantStatusPrepareList;
    case WarrantStatus::Normal:
      return WarrantStatusNormal;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline WarrantStatus
convert(lb_warrant_status_t ty)
{
  switch (ty) {
    case WarrantStatusUnknown:
      return WarrantStatus::Unknown;
    case WarrantStatusSuspend:
      return WarrantStatus::Suspend;
    case WarrantStatusPrepareList:
      return WarrantStatus::PrepareList;
    case WarrantStatusNormal:
      return WarrantStatus::Normal;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline WarrantInfo
convert(lb_warrant_info_t info)
{
  return WarrantInfo{
    info.symbol,
    convert(info.warrant_type),
    info.name,
    Decimal(info.last_done),
    Decimal(info.change_rate),
    Decimal(info.change_value),
    info.volume,
    Decimal(info.turnover),
    info.expiry_date ? std::optional{ convert(info.expiry_date) }
                     : std::nullopt,
    info.strike_price ? std::optional{ Decimal(info.strike_price) }
                      : std::nullopt,
    info.upper_strike_price ? std::optional{ Decimal(info.upper_strike_price) }
                            : std::nullopt,
    info.lower_strike_price ? std::optional{ Decimal(info.lower_strike_price) }
                            : std::nullopt,
    info.outstanding_qty,
    Decimal(info.outstanding_ratio),
    Decimal(info.premium),
    info.itm_otm ? std::optional{ Decimal(info.itm_otm) } : std::nullopt,
    info.implied_volatility ? std::optional{ Decimal(info.implied_volatility) }
                            : std::nullopt,
    info.delta ? std::optional{ Decimal(info.delta) } : std::nullopt,
    info.call_price ? std::optional{ Decimal(info.call_price) } : std::nullopt,
    info.to_call_price ? std::optional{ Decimal(info.to_call_price) }
                       : std::nullopt,
    info.effective_leverage ? std::optional{ Decimal(info.effective_leverage) }
                            : std::nullopt,
    Decimal(info.leverage_ratio),
    info.conversion_ratio ? std::optional{ Decimal(info.conversion_ratio) }
                          : std::nullopt,
    info.balance_point ? std::optional{ Decimal(info.balance_point) }
                       : std::nullopt,
    convert(info.status),
  };
}

inline lb_security_list_category_t
convert(SecurityListCategory category)
{
  switch (category) {
    case SecurityListCategory::Overnight:
      return SecurityListCategoryOvernight;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline Security
convert(const lb_security_t* info)
{
  return Security{
    info->symbol,
    info->name_cn,
    info->name_en,
    info->name_hk,
  };
}

inline QuotePackageDetail
convert(const lb_quote_package_detail_t* detail)
{
  return QuotePackageDetail{
    detail->key,      detail->name,   detail->description,
    detail->start_at, detail->end_at,
  };
}

inline lb_trade_sessions_t
convert(TradeSessions ts)
{
  switch (ts) {
    case TradeSessions::Intraday:
      return TradeSessionsIntraday;
    case TradeSessions::All:
      return TradeSessionsAll;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline MarketTemperature
convert(const lb_market_temperature_t* mt)
{
  return MarketTemperature{ mt->temperature,
                            mt->description,
                            mt->valuation,
                            mt->sentiment,
                            mt->timestamp };
}

inline Granularity
convert(lb_granularity_t granularity)
{
  switch (granularity) {
    case GranularityUnknown:
      return Granularity::Unknown;
    case GranularityDaily:
      return Granularity::Daily;
    case GranularityWeekly:
      return Granularity::Weekly;
    case GranularityMonthly:
      return Granularity::Monthly;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline HistoryMarketTemperatureResponse
convert(const lb_history_market_temperature_response_t* resp)
{
  std::vector<MarketTemperature> records;
  std::transform(resp->records,
                 resp->records + resp->num_records,
                 std::back_inserter(records),
                 [](auto item) { return convert(&item); });
  return HistoryMarketTemperatureResponse{ convert(resp->granularity),
                                           records };
}

inline FilingItem
convert(const lb_filing_item_t* item)
{
  std::vector<std::string> file_urls;
  std::transform(item->file_urls,
                 item->file_urls + item->num_file_urls,
                 std::back_inserter(file_urls),
                 [](auto url) { return std::string(url); });
  return FilingItem{ item->id,
                     item->title,
                     item->description,
                     item->file_name,
                     file_urls,
                     item->published_at };
}

inline TopicItem
convert(const lb_topic_item_t* item)
{
  return TopicItem{ item->id,
                    item->title,
                    item->description,
                    item->url,
                    item->published_at,
                    item->comments_count,
                    item->likes_count,
                    item->shares_count };
}

inline NewsItem
convert(const lb_news_item_t* item)
{
  return NewsItem{ item->id,
                   item->title,
                   item->description,
                   item->url,
                   item->published_at,
                   item->comments_count,
                   item->likes_count,
                   item->shares_count };
}

inline TopicAuthor
convert(const lb_topic_author_t* a)
{
  return TopicAuthor{ a->member_id, a->name, a->avatar };
}

inline TopicImage
convert(const lb_topic_image_t* img)
{
  return TopicImage{ img->url, img->sm, img->lg };
}

inline OwnedTopic
convert(const lb_owned_topic_t* item)
{
  std::vector<std::string> tickers(item->tickers,
                                   item->tickers + item->num_tickers);
  std::vector<std::string> hashtags(item->hashtags,
                                    item->hashtags + item->num_hashtags);
  std::vector<TopicImage> images;
  std::transform(item->images,
                 item->images + item->num_images,
                 std::back_inserter(images),
                 [](const lb_topic_image_t& img) { return convert(&img); });
  return OwnedTopic{ item->id,
                      item->title,
                      item->description,
                      item->body,
                      convert(&item->author),
                      std::move(tickers),
                      std::move(hashtags),
                      std::move(images),
                      item->likes_count,
                      item->comments_count,
                      item->views_count,
                      item->shares_count,
                      item->topic_type,
                      item->detail_url,
                      item->created_at,
                      item->updated_at };
}

// ── QuoteContext extension types ──────────────────────────────────

inline quote::ShortPositionsItem convert(const lb_short_positions_item_t* item) {
  return { item->timestamp ? item->timestamp : "",
           item->rate ? item->rate : "",
           item->close ? item->close : "",
           item->current_shares_short ? item->current_shares_short : "",
           item->avg_daily_share_volume ? item->avg_daily_share_volume : "",
           item->days_to_cover ? item->days_to_cover : "",
           item->amount ? item->amount : "",
           item->balance ? item->balance : "",
           item->cost ? item->cost : "" };
}
inline quote::ShortPositionsResponse convert(const lb_short_positions_response_t* r) {
  std::vector<quote::ShortPositionsItem> items;
  for (size_t i = 0; i < r->num_data; ++i) items.push_back(convert(&r->data[i]));
  return { std::move(items) };
}
inline quote::ShortTradesItem convert(const lb_short_trades_item_t* item) {
  return { item->timestamp ? item->timestamp : "",
           item->rate ? item->rate : "",
           item->close ? item->close : "",
           item->nus_amount ? item->nus_amount : "",
           item->ny_amount ? item->ny_amount : "",
           item->total_amount ? item->total_amount : "",
           item->amount ? item->amount : "",
           item->balance ? item->balance : "" };
}
inline quote::ShortTradesResponse convert(const lb_short_trades_response_t* r) {
  std::vector<quote::ShortTradesItem> items;
  for (size_t i = 0; i < r->num_data; ++i) items.push_back(convert(&r->data[i]));
  return { std::move(items) };
}
inline quote::OptionVolumeStats convert(const lb_option_volume_stats_t* s) {
  return { s->symbol, s->call_volume, s->put_volume };
}
inline quote::OptionVolumeDailyStat convert(const lb_option_volume_daily_stat_t* s) {
  return { s->symbol,      convert(&s->date), s->call_volume,   s->put_volume,
           s->call_open_interest, s->put_open_interest, s->total_volume, s->total_open_interest,
           s->pc_vol,      s->pc_oi };
}
inline quote::OptionVolumeDaily convert(const lb_option_volume_daily_t* r) {
  std::vector<quote::OptionVolumeDailyStat> stats;
  for (size_t i = 0; i < r->num_stats; ++i) stats.push_back(convert(&r->stats[i]));
  return { r->symbol, std::move(stats) };
}
inline fundamental::ElementType convert(lb_element_type_t ty) {
  switch (ty) {
    case ElementTypeUnknown:
      return fundamental::ElementType::Unknown;
    case ElementTypeHoldings:
      return fundamental::ElementType::Holdings;
    case ElementTypeRegional:
      return fundamental::ElementType::Regional;
    case ElementTypeAssetClass:
      return fundamental::ElementType::AssetClass;
    case ElementTypeIndustry:
      return fundamental::ElementType::Industry;
    default:
      throw std::invalid_argument("unreachable");
  }
}
inline fundamental::HoldingDetail convert(const lb_holding_detail_t* d) {
  return { d->industry_id ? d->industry_id : "",
           d->industry_name ? d->industry_name : "",
           d->index ? d->index : "",
           d->index_name ? d->index_name : "",
           d->holding_type ? d->holding_type : "",
           d->holding_type_name ? d->holding_type_name : "" };
}
inline fundamental::AssetAllocationItem convert(const lb_asset_allocation_item_t* item) {
  std::map<std::string, std::string> name_locales;
  for (size_t i = 0; i < item->num_name_locales; ++i) {
    const auto& entry = item->name_locales[i];
    name_locales.emplace(entry.locale ? entry.locale : "", entry.name ? entry.name : "");
  }
  return { item->name ? item->name : "",
           item->code ? item->code : "",
           item->position_ratio ? item->position_ratio : "",
           item->symbol ? item->symbol : "",
           std::move(name_locales),
           item->holding_detail ? std::make_optional(convert(item->holding_detail))
                                : std::nullopt };
}
inline fundamental::AssetAllocationGroup convert(const lb_asset_allocation_group_t* g) {
  std::vector<fundamental::AssetAllocationItem> lists;
  for (size_t i = 0; i < g->num_lists; ++i) lists.push_back(convert(&g->lists[i]));
  return { g->report_date ? g->report_date : "", convert(g->asset_type), std::move(lists) };
}
inline fundamental::AssetAllocationResponse convert(const lb_asset_allocation_response_t* r) {
  std::vector<fundamental::AssetAllocationGroup> info;
  for (size_t i = 0; i < r->num_info; ++i) info.push_back(convert(&r->info[i]));
  return { std::move(info) };
}

// ── MarketContext conversions ─────────────────────────────────────

inline market::MarketTimeItem convert(const lb_market_time_item_t* item) {
  return { convert(item->market), item->trade_status, item->timestamp, item->delay_trade_status, item->delay_timestamp, item->sub_status, item->delay_sub_status };
}
inline market::MarketStatusResponse convert(const lb_market_status_response_t* r) {
  std::vector<market::MarketTimeItem> v;
  for (size_t i = 0; i < r->num_market_time; ++i) v.push_back(convert(&r->market_time[i]));
  return { std::move(v) };
}
inline market::BrokerHoldingEntry convert(const lb_broker_holding_entry_t* e) { return { e->name, e->parti_number, e->chg, e->strong }; }
inline market::BrokerHoldingTop convert(const lb_broker_holding_top_t* t) {
  std::vector<market::BrokerHoldingEntry> buy, sell;
  for (size_t i = 0; i < t->num_buy; ++i) buy.push_back(convert(&t->buy[i]));
  for (size_t i = 0; i < t->num_sell; ++i) sell.push_back(convert(&t->sell[i]));
  return { std::move(buy), std::move(sell), t->updated_at };
}
inline market::BrokerHoldingChanges convert(const lb_broker_holding_changes_t& c) { return { c.value, c.chg_1, c.chg_5, c.chg_20, c.chg_60 }; }
inline market::BrokerHoldingDetailItem convert(const lb_broker_holding_detail_item_t* item) { return { item->name, item->parti_number, convert(item->ratio), convert(item->shares), item->strong }; }
inline market::BrokerHoldingDetail convert(const lb_broker_holding_detail_t* d) {
  std::vector<market::BrokerHoldingDetailItem> list;
  for (size_t i = 0; i < d->num_list; ++i) list.push_back(convert(&d->list[i]));
  return { std::move(list), d->updated_at };
}
inline market::BrokerHoldingDailyItem convert(const lb_broker_holding_daily_item_t* item) { return { item->date, item->holding, item->ratio, item->chg }; }
inline market::BrokerHoldingDailyHistory convert(const lb_broker_holding_daily_history_t* h) {
  std::vector<market::BrokerHoldingDailyItem> list;
  for (size_t i = 0; i < h->num_list; ++i) list.push_back(convert(&h->list[i]));
  return { std::move(list) };
}
inline market::AhPremiumKline convert(const lb_ah_premium_kline_t* k) { return { k->aprice, k->apreclose, k->hprice, k->hpreclose, k->currency_rate, k->ahpremium_rate, k->price_spread, k->timestamp }; }
inline market::AhPremiumKlines convert(const lb_ah_premium_klines_t* r) {
  std::vector<market::AhPremiumKline> klines;
  for (size_t i = 0; i < r->num_klines; ++i) klines.push_back(convert(&r->klines[i]));
  return { std::move(klines) };
}
inline market::AhPremiumIntraday convert(const lb_ah_premium_intraday_t* r) {
  std::vector<market::AhPremiumKline> klines;
  for (size_t i = 0; i < r->num_klines; ++i) klines.push_back(convert(&r->klines[i]));
  return { std::move(klines) };
}
inline market::TradePriceLevel convert(const lb_trade_price_level_t* p) { return { p->buy_amount, p->neutral_amount, p->price, p->sell_amount }; }
inline market::TradeStatistics convert(const lb_trade_statistics_t* s) {
  std::vector<std::string> td;
  for (size_t i = 0; i < s->num_trade_date; ++i) td.push_back(s->trade_date[i]);
  return { s->avgprice, s->buy, s->neutral, s->preclose, s->sell, s->timestamp, s->total_amount, std::move(td), s->trades_count };
}
inline market::TradeStatsResponse convert(const lb_trade_stats_response_t* r) {
  std::vector<market::TradePriceLevel> trades;
  for (size_t i = 0; i < r->num_trades; ++i) trades.push_back(convert(&r->trades[i]));
  return { convert(&r->statistics), std::move(trades) };
}
inline market::AnomalyItem convert(const lb_anomaly_item_t* item) {
  std::vector<std::string> cv;
  for (size_t i = 0; i < item->num_change_values; ++i) cv.push_back(item->change_values[i]);
  return { item->symbol, item->name, item->alert_name, item->alert_time, std::move(cv), item->emotion };
}
inline market::AnomalyResponse convert(const lb_anomaly_response_t* r) {
  std::vector<market::AnomalyItem> changes;
  for (size_t i = 0; i < r->num_changes; ++i) changes.push_back(convert(&r->changes[i]));
  return { r->all_off, std::move(changes) };
}
inline market::ConstituentStock convert(const lb_constituent_stock_t* s) {
  std::vector<std::string> tags;
  for (size_t i = 0; i < s->num_tags; ++i) tags.push_back(s->tags[i]);
  return { s->symbol, s->name, s->last_done, s->prev_close, s->inflow, s->balance, s->amount, s->total_shares, std::move(tags), s->intro, s->market, s->circulating_shares, s->delay, s->chg, s->trade_status };
}
inline market::IndexConstituents convert(const lb_index_constituents_t* r) {
  std::vector<market::ConstituentStock> stocks;
  for (size_t i = 0; i < r->num_stocks; ++i) stocks.push_back(convert(&r->stocks[i]));
  return { r->fall_num, r->flat_num, r->rise_num, std::move(stocks) };
}
inline market::TopMoversStock convert(const lb_top_movers_stock_t* s) {
  std::vector<std::string> labels;
  for (size_t i = 0; i < s->num_labels; ++i) labels.push_back(s->labels[i] ? s->labels[i] : "");
  return { s->symbol ? s->symbol : "", s->code ? s->code : "", s->name ? s->name : "",
           s->full_name ? s->full_name : "", s->change ? s->change : "",
           s->last_done ? s->last_done : "", s->market ? s->market : "",
           s->logo ? s->logo : "", std::move(labels) };
}
inline market::TopMoversEvent convert(const lb_top_movers_event_t* e) {
  return { e->timestamp ? e->timestamp : "", e->alert_reason ? e->alert_reason : "",
           e->alert_type, convert(&e->stock), e->post ? e->post : "" };
}
inline market::TopMoversResponse convert(const lb_top_movers_response_t* r) {
  std::vector<market::TopMoversEvent> events;
  for (size_t i = 0; i < r->num_events; ++i) events.push_back(convert(&r->events[i]));
  return { std::move(events), r->next_params ? r->next_params : "" };
}
inline market::RankListItem convert(const lb_rank_list_item_t* item) {
  return { item->symbol ? item->symbol : "", item->code ? item->code : "",
           item->name ? item->name : "", item->last_done ? item->last_done : "",
           item->chg ? item->chg : "", item->change ? item->change : "",
           item->inflow ? item->inflow : "", item->market_cap ? item->market_cap : "",
           item->industry ? item->industry : "",
           item->pre_post_price ? item->pre_post_price : "",
           item->pre_post_chg ? item->pre_post_chg : "",
           item->amplitude ? item->amplitude : "",
           item->five_day_chg ? item->five_day_chg : "",
           item->turnover_rate ? item->turnover_rate : "",
           item->volume_rate ? item->volume_rate : "",
           item->pb_ttm ? item->pb_ttm : "" };
}
inline market::RankListResponse convert(const lb_rank_list_response_t* r) {
  std::vector<market::RankListItem> lists;
  for (size_t i = 0; i < r->num_lists; ++i) lists.push_back(convert(&r->lists[i]));
  return { r->bmp, std::move(lists) };
}
inline market::RankSubCategory convert(const lb_rank_sub_category_t* s) {
  return { s->key ? s->key : "", s->name ? s->name : "", s->market ? s->market : "" };
}
inline market::RankCategory convert(const lb_rank_category_t* c) {
  std::vector<market::RankSubCategory> subs;
  for (size_t i = 0; i < c->num_sub_categories; ++i) subs.push_back(convert(&c->sub_categories[i]));
  return { c->key ? c->key : "", c->name ? c->name : "", std::move(subs) };
}
inline market::RankCategoriesResponse convert(const lb_rank_categories_response_t* r) {
  std::vector<market::RankCategory> cats;
  for (size_t i = 0; i < r->num_categories; ++i) cats.push_back(convert(&r->categories[i]));
  return { std::move(cats) };
}

// ── FundamentalContext conversions ────────────────────────────────

inline fundamental::InstitutionRatingDetailEvaluateItem convert(const lb_institution_rating_detail_evaluate_item_t* e) {
  return { e->buy, e->date, e->hold, e->sell, e->strong_buy, e->under };
}
inline fundamental::InstitutionRatingDetailTargetItem convert(const lb_institution_rating_detail_target_item_t* t) {
  return { t->avg_target, t->date, t->max_target, t->min_target, t->meet, t->price, t->timestamp };
}
inline fundamental::InstitutionRatingDetail convert(const lb_institution_rating_detail_t* r) {
  std::vector<fundamental::InstitutionRatingDetailEvaluateItem> ev;
  for (size_t i = 0; i < r->num_evaluate_list; ++i) ev.push_back(convert(&r->evaluate_list[i]));
  std::vector<fundamental::InstitutionRatingDetailTargetItem> tg;
  for (size_t i = 0; i < r->num_target_list; ++i) tg.push_back(convert(&r->target_list[i]));
  return { r->ccy_symbol, std::move(ev), r->data_percent ? r->data_percent : "", r->prediction_accuracy, r->updated_at, std::move(tg) };
}
inline fundamental::ForecastEpsItem convert(const lb_forecast_eps_item_t* item) {
  return { item->forecast_eps_median, item->forecast_eps_mean, item->forecast_eps_lowest,
           item->forecast_eps_highest, item->institution_total, item->institution_up,
           item->institution_down, item->forecast_start_date, item->forecast_end_date };
}
inline fundamental::ForecastEps convert(const lb_forecast_eps_t* r) {
  std::vector<fundamental::ForecastEpsItem> items;
  for (size_t i = 0; i < r->num_items; ++i) items.push_back(convert(&r->items[i]));
  return { std::move(items) };
}
// ValuationData and ValuationHistoryResponse defined after convert_opt_metric below

inline fundamental::DividendItem convert(const lb_dividend_item_t* item) { return { item->symbol, item->id, item->desc, item->record_date, item->ex_date, item->payment_date }; }
inline fundamental::DividendList convert(const lb_dividend_list_t* r) {
  std::vector<fundamental::DividendItem> list;
  for (size_t i = 0; i < r->num_list; ++i) list.push_back(convert(&r->list[i]));
  return { std::move(list) };
}
inline fundamental::RatingEvaluate convert(const lb_rating_evaluate_t& e) { return { e.buy, e.over, e.hold, e.under, e.sell, e.no_opinion, e.total, e.start_date, e.end_date }; }
inline fundamental::RatingTarget convert(const lb_rating_target_t& t) { return { t.highest_price, t.lowest_price, t.prev_close, t.start_date, t.end_date }; }
inline fundamental::RatingSummaryEvaluate convert(const lb_rating_summary_evaluate_t& e) { return { e.buy, e.date, e.hold, e.sell, e.strong_buy, e.under }; }
inline fundamental::InstitutionRating convert(const lb_institution_rating_t* r) {
  fundamental::InstitutionRatingLatest latest { convert(r->latest.evaluate), convert(r->latest.target), r->latest.industry_id, r->latest.industry_name, r->latest.industry_rank, r->latest.industry_total, r->latest.industry_mean, r->latest.industry_median };
  fundamental::InstitutionRatingSummary summary { r->summary.ccy_symbol, r->summary.change, convert(r->summary.evaluate), static_cast<fundamental::InstitutionRecommend>(r->summary.recommend), r->summary.target, r->summary.updated_at };
  return { std::move(latest), std::move(summary) };
}
inline fundamental::ValuationPoint convert(const lb_valuation_point_t* p) { return { p->timestamp, p->value }; }
inline fundamental::ValuationMetricData convert(const lb_valuation_metric_data_t* m) {
  std::vector<fundamental::ValuationPoint> list;
  for (size_t i = 0; i < m->num_list; ++i) list.push_back(convert(&m->list[i]));
  return { m->desc, m->high, m->low, m->median, std::move(list) };
}
inline std::optional<fundamental::ValuationMetricData> convert_opt_metric(const lb_valuation_metric_data_t* m) {
  if (!m) return std::nullopt;
  return convert(m);
}
inline fundamental::ValuationData convert(const lb_valuation_data_t* r) {
  fundamental::ValuationMetricsData metrics {
    convert_opt_metric(r->metrics.pe), convert_opt_metric(r->metrics.pb),
    convert_opt_metric(r->metrics.ps), convert_opt_metric(r->metrics.dvd_yld)
  };
  return { std::move(metrics) };
}
inline fundamental::ValuationHistoryResponse convert(const lb_valuation_history_response_t* r) {
  return { convert_opt_metric(r->pe), convert_opt_metric(r->pb), convert_opt_metric(r->ps) };
}
inline fundamental::CompanyOverview convert(const lb_company_overview_t* c) { return { c->name, c->company_name, c->founded, c->listing_date, c->market, c->region, c->address, c->office_address, c->website, c->issue_price, c->shares_offered, c->chairman, c->secretary, c->audit_inst, c->category, c->year_end, c->employees, c->phone, c->fax, c->email, c->legal_repr, c->manager, c->ticker, c->profile, c->sector }; }
inline fundamental::ShareholderStock convert(const lb_shareholder_stock_t* s) { return { s->symbol, s->code, s->market, s->chg }; }
inline fundamental::Shareholder convert(const lb_shareholder_t* s) {
  std::vector<fundamental::ShareholderStock> stocks;
  for (size_t i = 0; i < s->num_stocks; ++i) stocks.push_back(convert(&s->stocks[i]));
  return { s->shareholder_id, s->shareholder_name, s->institution_type, s->percent_of_shares, s->shares_changed, s->report_date, std::move(stocks) };
}
inline fundamental::ShareholderList convert(const lb_shareholder_list_t* r) {
  std::vector<fundamental::Shareholder> list;
  for (size_t i = 0; i < r->num_shareholder_list; ++i) list.push_back(convert(&r->shareholder_list[i]));
  return { std::move(list), r->forward_url, r->total };
}
inline fundamental::FundHolder convert(const lb_fund_holder_t* h) { return { h->code, h->symbol, h->currency, h->name, h->position_ratio, h->report_date }; }
inline fundamental::FundHolders convert(const lb_fund_holders_t* r) {
  std::vector<fundamental::FundHolder> lists;
  for (size_t i = 0; i < r->num_lists; ++i) lists.push_back(convert(&r->lists[i]));
  return { std::move(lists) };
}
inline fundamental::CorpActionItem convert(const lb_corp_action_item_t* item) { return { item->id, item->date, item->date_str, item->date_type, item->date_zone, item->act_type, item->act_desc, item->action, item->recent, item->is_delay, item->delay_content }; }
inline fundamental::CorpActions convert(const lb_corp_actions_t* r) {
  std::vector<fundamental::CorpActionItem> items;
  for (size_t i = 0; i < r->num_items; ++i) items.push_back(convert(&r->items[i]));
  return { std::move(items) };
}
inline fundamental::InvestSecurity convert(const lb_invest_security_t* s) { return { s->company_id, s->company_name, s->company_name_en, s->company_name_zhcn, s->symbol, s->currency, s->percent_of_shares, s->shares_rank, s->shares_value }; }
inline fundamental::InvestRelations convert(const lb_invest_relations_t* r) {
  std::vector<fundamental::InvestSecurity> secs;
  for (size_t i = 0; i < r->num_invest_securities; ++i) secs.push_back(convert(&r->invest_securities[i]));
  return { r->forward_url, std::move(secs) };
}
inline fundamental::OperatingIndicator convert(const lb_operating_indicator_t* ind) { return { ind->field_name, ind->indicator_name, ind->indicator_value, ind->yoy }; }
inline fundamental::OperatingItem convert(const lb_operating_item_t* item) {
  std::vector<fundamental::OperatingIndicator> inds;
  for (size_t i = 0; i < item->num_indicators; ++i) inds.push_back(convert(&item->indicators[i]));
  return { item->id, item->report, item->title, item->txt, item->latest, item->web_url, item->financial_currency, item->financial_name, item->financial_region, item->financial_report, std::move(inds) };
}
inline fundamental::OperatingList convert(const lb_operating_list_t* r) {
  std::vector<fundamental::OperatingItem> list;
  for (size_t i = 0; i < r->num_list; ++i) list.push_back(convert(&r->list[i]));
  return { std::move(list) };
}

// New fundamental conversions

inline fundamental::ConsensusDetail convert(const lb_consensus_detail_t* d) {
  return { d->key, d->name, d->description, d->actual, d->estimate, d->comp_value, d->comp_desc, d->comp, d->is_released };
}
inline fundamental::ConsensusReport convert(const lb_consensus_report_t* r) {
  std::vector<fundamental::ConsensusDetail> details;
  for (size_t i = 0; i < r->num_details; ++i) details.push_back(convert(&r->details[i]));
  return { r->fiscal_year, r->fiscal_period, r->period_text, std::move(details) };
}
inline fundamental::FinancialConsensus convert(const lb_financial_consensus_t* r) {
  std::vector<fundamental::ConsensusReport> list;
  for (size_t i = 0; i < r->num_list; ++i) list.push_back(convert(&r->list[i]));
  std::vector<std::string> opt_periods;
  for (size_t i = 0; i < r->num_opt_periods; ++i) opt_periods.push_back(r->opt_periods[i]);
  return { std::move(list), r->current_index, r->currency, std::move(opt_periods), r->current_period };
}
inline fundamental::IndustryValuationHistory convert(const lb_industry_valuation_history_t* h) {
  return { h->date, h->pe, h->pb, h->ps };
}
inline fundamental::IndustryValuationItem convert(const lb_industry_valuation_item_t* item) {
  std::vector<fundamental::IndustryValuationHistory> hist;
  for (size_t i = 0; i < item->num_history; ++i) hist.push_back(convert(&item->history[i]));
  return { item->symbol, item->name, item->currency, item->assets, item->bps, item->eps,
           item->dps, item->div_yld, item->div_payout_ratio, item->five_y_avg_dps, item->pe, std::move(hist) };
}
inline fundamental::IndustryValuationList convert(const lb_industry_valuation_list_t* r) {
  std::vector<fundamental::IndustryValuationItem> list;
  for (size_t i = 0; i < r->num_list; ++i) list.push_back(convert(&r->list[i]));
  return { std::move(list) };
}
inline fundamental::ValuationDist convert_valuation_dist(const lb_valuation_dist_t* d) {
  return { d->low, d->high, d->median, d->value, d->ranking, d->rank_index, d->rank_total };
}
inline fundamental::IndustryValuationDist convert(const lb_industry_valuation_dist_t* r) {
  std::optional<fundamental::ValuationDist> pe, pb, ps;
  if (r->pe) pe = convert_valuation_dist(r->pe);
  if (r->pb) pb = convert_valuation_dist(r->pb);
  if (r->ps) ps = convert_valuation_dist(r->ps);
  return { std::move(pe), std::move(pb), std::move(ps) };
}
inline fundamental::Professional convert(const lb_professional_t* p) {
  return { p->id, p->name, p->name_zhcn, p->name_en, p->title, p->biography, p->photo, p->wiki_url };
}
inline fundamental::ExecutiveGroup convert(const lb_executive_group_t* g) {
  std::vector<fundamental::Professional> profs;
  for (size_t i = 0; i < g->num_professionals; ++i) profs.push_back(convert(&g->professionals[i]));
  return { g->symbol, g->forward_url, g->total, std::move(profs) };
}
inline fundamental::ExecutiveList convert(const lb_executive_list_t* r) {
  std::vector<fundamental::ExecutiveGroup> list;
  for (size_t i = 0; i < r->num_professional_list; ++i) list.push_back(convert(&r->professional_list[i]));
  return { std::move(list) };
}
inline fundamental::BuybackHistoryItem convert(const lb_buyback_history_item_t* item) {
  return { item->fiscal_year, item->fiscal_year_range, item->net_buyback, item->net_buyback_yield, item->net_buyback_growth_rate, item->currency };
}
inline fundamental::BuybackRatios convert(const lb_buyback_ratios_t* r) {
  return { r->net_buyback_payout_ratio, r->net_buyback_to_cashflow_ratio };
}
inline fundamental::BuybackData convert(const lb_buyback_data_t* r) {
  std::optional<fundamental::RecentBuybacks> recent;
  if (r->recent_buybacks) {
    recent = fundamental::RecentBuybacks{ r->recent_buybacks->currency, r->recent_buybacks->net_buyback_ttm, r->recent_buybacks->net_buyback_yield_ttm };
  }
  std::vector<fundamental::BuybackHistoryItem> hist;
  for (size_t i = 0; i < r->num_buyback_history; ++i) hist.push_back(convert(&r->buyback_history[i]));
  std::vector<fundamental::BuybackRatios> ratios;
  for (size_t i = 0; i < r->num_buyback_ratios; ++i) ratios.push_back(convert(&r->buyback_ratios[i]));
  return { std::move(recent), std::move(hist), std::move(ratios) };
}
inline fundamental::RatingLeafIndicator convert(const lb_rating_leaf_indicator_t* leaf) {
  return { leaf->name, leaf->value, leaf->value_type, leaf->score, leaf->letter };
}
inline fundamental::RatingIndicator convert(const lb_rating_indicator_t* ind) {
  return { ind->name, ind->score, ind->letter };
}
inline fundamental::RatingSubIndicatorGroup convert(const lb_rating_sub_indicator_group_t* g) {
  std::vector<fundamental::RatingLeafIndicator> subs;
  for (size_t i = 0; i < g->num_sub_indicators; ++i) subs.push_back(convert(&g->sub_indicators[i]));
  return { convert(&g->indicator), std::move(subs) };
}
inline fundamental::RatingCategory convert(const lb_rating_category_t* cat) {
  std::vector<fundamental::RatingSubIndicatorGroup> subs;
  for (size_t i = 0; i < cat->num_sub_indicators; ++i) subs.push_back(convert(&cat->sub_indicators[i]));
  return { cat->kind, std::move(subs) };
}
inline fundamental::StockRatings convert(const lb_stock_ratings_t* r) {
  std::vector<fundamental::RatingCategory> ratings;
  for (size_t i = 0; i < r->num_ratings; ++i) ratings.push_back(convert(&r->ratings[i]));
  return { r->style_txt_name, r->scale_txt_name, r->report_period_txt, r->multi_score, r->multi_letter,
           r->multi_score_change, r->industry_name, r->industry_rank, r->industry_total,
           r->industry_mean_score, r->industry_median_score, std::move(ratings) };
}

// ── business_segments conversions ────────────────────────────────
inline fundamental::BusinessSegmentItem convert(const lb_business_segment_item_t* item) {
  return { item->name, item->percent, item->value, item->id, item->yoy };
}
inline fundamental::BusinessSegments convert(const lb_business_segments_t* r) {
  std::vector<fundamental::BusinessSegmentItem> business, regionals;
  for (size_t i = 0; i < r->num_business; ++i) business.push_back(convert(&r->business[i]));
  for (size_t i = 0; i < r->num_regionals; ++i) regionals.push_back(convert(&r->regionals[i]));
  return { r->date,     r->total,  r->currency,       r->report_txt,
           r->fp_start, r->fp_end, r->yoy,
           std::move(business), std::move(regionals) };
}
inline fundamental::BusinessSegmentHistoryItem convert(const lb_business_segment_history_item_t* item) {
  return { item->name, item->percent, item->value };
}
inline fundamental::BusinessSegmentsHistoricalItem convert(const lb_business_segments_historical_item_t* item) {
  std::vector<fundamental::BusinessSegmentHistoryItem> business, regionals;
  for (size_t i = 0; i < item->num_business; ++i) business.push_back(convert(&item->business[i]));
  for (size_t i = 0; i < item->num_regionals; ++i) regionals.push_back(convert(&item->regionals[i]));
  return { item->date, item->total, item->currency, std::move(business), std::move(regionals) };
}
inline fundamental::BusinessSegmentsHistory convert(const lb_business_segments_history_t* r) {
  std::vector<fundamental::BusinessSegmentsHistoricalItem> hist;
  for (size_t i = 0; i < r->num_historical; ++i) hist.push_back(convert(&r->historical[i]));
  return { std::move(hist) };
}

// ── institution_rating_views conversion ──────────────────────────
inline fundamental::InstitutionRatingViewItem convert(const lb_institution_rating_view_item_t* item) {
  return { item->date, item->buy, item->over, item->hold, item->under, item->sell, item->total };
}
inline fundamental::InstitutionRatingViews convert(const lb_institution_rating_views_t* r) {
  std::vector<fundamental::InstitutionRatingViewItem> elist;
  for (size_t i = 0; i < r->num_elist; ++i) elist.push_back(convert(&r->elist[i]));
  return { std::move(elist) };
}

// ── industry_rank conversions ─────────────────────────────────────
inline fundamental::IndustryRankItem convert(const lb_industry_rank_item_t* item) {
  return { item->name, item->symbol, item->chg, item->leading_name, item->leading_ticker,
           item->leading_chg, item->value_name, item->value_data };
}
inline fundamental::IndustryRankGroup convert(const lb_industry_rank_group_t* g) {
  std::vector<fundamental::IndustryRankItem> lists;
  for (size_t i = 0; i < g->num_lists; ++i) lists.push_back(convert(&g->lists[i]));
  return { std::move(lists) };
}
inline fundamental::IndustryRankResponse convert(const lb_industry_rank_response_t* r) {
  std::vector<fundamental::IndustryRankGroup> items;
  for (size_t i = 0; i < r->num_items; ++i) items.push_back(convert(&r->items[i]));
  return { std::move(items) };
}

// ── industry_peers conversions ────────────────────────────────────
inline fundamental::IndustryPeerNode convert(const lb_industry_peer_node_t* node) {
  return { node->name, node->symbol, node->stock_num, node->chg, node->ytd_chg,
           node->next_json ? node->next_json : "" };
}
inline fundamental::IndustryPeersResponse convert(const lb_industry_peers_response_t* r) {
  std::optional<fundamental::IndustryPeersTop> top;
  if (r->top) top = fundamental::IndustryPeersTop{ r->top->name, r->top->market };
  std::optional<fundamental::IndustryPeerNode> chain;
  if (r->chain) chain = convert(r->chain);
  return { std::move(top), std::move(chain) };
}

// ── financial_report_snapshot conversions ────────────────────────
inline fundamental::SnapshotForecastMetric convert(const lb_snapshot_forecast_metric_t* m) {
  return { m->value, m->yoy, m->cmp_desc, m->est_value };
}
inline fundamental::SnapshotReportedMetric convert(const lb_snapshot_reported_metric_t* m) {
  return { m->value, m->yoy };
}
inline fundamental::FinancialReportSnapshot convert(const lb_financial_report_snapshot_t* r) {
  std::optional<fundamental::SnapshotForecastMetric> fo_revenue, fo_ebit, fo_eps;
  if (r->fo_revenue) fo_revenue = convert(r->fo_revenue);
  if (r->fo_ebit) fo_ebit = convert(r->fo_ebit);
  if (r->fo_eps) fo_eps = convert(r->fo_eps);
  std::optional<fundamental::SnapshotReportedMetric> fr_revenue, fr_profit, fr_operate_cash,
      fr_invest_cash, fr_finance_cash, fr_total_assets, fr_total_liability;
  if (r->fr_revenue) fr_revenue = convert(r->fr_revenue);
  if (r->fr_profit) fr_profit = convert(r->fr_profit);
  if (r->fr_operate_cash) fr_operate_cash = convert(r->fr_operate_cash);
  if (r->fr_invest_cash) fr_invest_cash = convert(r->fr_invest_cash);
  if (r->fr_finance_cash) fr_finance_cash = convert(r->fr_finance_cash);
  if (r->fr_total_assets) fr_total_assets = convert(r->fr_total_assets);
  if (r->fr_total_liability) fr_total_liability = convert(r->fr_total_liability);
  return { r->name, r->ticker, r->fp_start, r->fp_end, r->currency, r->report_desc,
           std::move(fo_revenue), std::move(fo_ebit), std::move(fo_eps),
           std::move(fr_revenue), std::move(fr_profit), std::move(fr_operate_cash),
           std::move(fr_invest_cash), std::move(fr_finance_cash),
           std::move(fr_total_assets), std::move(fr_total_liability),
           r->fr_roe_ttm, r->fr_profit_margin, r->fr_profit_margin_ttm,
           r->fr_asset_turn_ttm, r->fr_leverage_ttm, r->fr_debt_assets_ratio };
}
inline fundamental::ValuationHistoryPoint convert(const lb_valuation_history_point_t* p) {
  return { p->date ? p->date : "", p->pe ? p->pe : "", p->pb ? p->pb : "", p->ps ? p->ps : "" };
}
inline fundamental::ValuationComparisonItem convert(const lb_valuation_comparison_item_t* item) {
  std::vector<fundamental::ValuationHistoryPoint> history;
  for (size_t i = 0; i < item->num_history; ++i) history.push_back(convert(&item->history[i]));
  return { item->symbol ? item->symbol : "", item->name ? item->name : "",
           item->currency ? item->currency : "", item->market_value ? item->market_value : "",
           item->price_close ? item->price_close : "", item->pe ? item->pe : "",
           item->pb ? item->pb : "", item->ps ? item->ps : "",
           item->roe ? item->roe : "", item->eps ? item->eps : "",
           item->bps ? item->bps : "", item->dps ? item->dps : "",
           item->div_yld ? item->div_yld : "", item->assets ? item->assets : "",
           std::move(history) };
}
inline fundamental::ValuationComparisonResponse convert(const lb_valuation_comparison_response_t* r) {
  std::vector<fundamental::ValuationComparisonItem> list;
  for (size_t i = 0; i < r->num_list; ++i) list.push_back(convert(&r->list[i]));
  return { std::move(list) };
}

// ── Portfolio conversions ─────────────────────────────────────────

inline portfolio::ProfitSummaryInfo convert(const lb_profit_summary_info_t* item) {
  return { static_cast<portfolio::AssetType>(item->asset_type), item->profit_max, item->profit_max_name, item->loss_max, item->loss_max_name };
}
inline portfolio::ProfitSummaryBreakdown convert(const lb_profit_summary_breakdown_t& b) {
  std::vector<portfolio::ProfitSummaryInfo> info;
  for (size_t i = 0; i < b.num_summary_info; ++i) info.push_back(convert(&b.summary_info[i]));
  return { b.stock, b.fund, b.crypto, b.mmf, b.other, b.cumulative_transaction_amount,
           b.trade_order_num, b.trade_stock_num, b.ipo_hit, b.ipo_subscription, std::move(info) };
}
inline portfolio::ProfitAnalysisSummary convert(const lb_profit_analysis_summary_t& s) {
  return { s.currency, s.current_total_asset, s.start_date, s.end_date, s.start_time, s.end_time,
           s.ending_asset_value, s.initial_asset_value, s.invest_amount, s.is_traded,
           s.sum_profit, s.sum_profit_rate, convert(s.profits) };
}
inline portfolio::ProfitAnalysisItem convert(const lb_profit_analysis_item_t* item) {
  return { item->name, item->market, item->is_holding, item->profit, item->profit_rate,
           item->clearance_times, static_cast<portfolio::AssetType>(item->item_type), item->currency, item->symbol,
           item->holding_period, item->security_code, item->isin,
           item->underlying_profit, item->derivatives_profit, item->order_profit };
}
inline portfolio::ProfitAnalysisSublist convert(const lb_profit_analysis_sublist_t& sl) {
  std::vector<portfolio::ProfitAnalysisItem> items;
  for (size_t i = 0; i < sl.num_items; ++i) items.push_back(convert(&sl.items[i]));
  return { sl.start, sl.end, sl.start_date, sl.end_date, sl.updated_at, sl.updated_date, std::move(items) };
}
inline portfolio::ProfitAnalysis convert(const lb_profit_analysis_t* r) {
  return { convert(r->summary), convert(r->sublist) };
}
inline portfolio::ProfitAnalysisByMarketItem convert(const lb_profit_analysis_by_market_item_t* item) {
  return { item->code, item->name, item->market, item->profit };
}
inline portfolio::ProfitAnalysisByMarket convert(const lb_profit_analysis_by_market_t* r) {
  std::vector<portfolio::ProfitAnalysisByMarketItem> items;
  for (size_t i = 0; i < r->num_stock_items; ++i) items.push_back(convert(&r->stock_items[i]));
  return { r->profit, r->has_more, std::move(items) };
}
inline portfolio::FlowItem convert(const lb_flow_item_t* item) {
  return { item->executed_date, item->executed_timestamp, item->code, static_cast<portfolio::FlowDirection>(item->direction),
           item->executed_quantity, item->executed_price, item->executed_cost, item->describe };
}
inline portfolio::ProfitAnalysisFlows convert(const lb_profit_analysis_flows_t* r) {
  std::vector<portfolio::FlowItem> flows;
  for (size_t i = 0; i < r->num_flows_list; ++i) flows.push_back(convert(&r->flows_list[i]));
  return { std::move(flows), r->has_more };
}
inline portfolio::ProfitDetailEntry convert(const lb_profit_detail_entry_t* e) {
  return { e->describe, e->amount };
}
inline portfolio::ProfitDetails convert_profit_details(const lb_profit_details_t& d) {
  std::vector<portfolio::ProfitDetailEntry> credited, debited, fee;
  for (size_t i = 0; i < d.num_credited_details; ++i) credited.push_back(convert(&d.credited_details[i]));
  for (size_t i = 0; i < d.num_debited_details; ++i) debited.push_back(convert(&d.debited_details[i]));
  for (size_t i = 0; i < d.num_fee_details; ++i) fee.push_back(convert(&d.fee_details[i]));
  return { d.holding_value, d.profit, d.cumulative_credited_amount, std::move(credited),
           d.cumulative_debited_amount, std::move(debited), d.cumulative_fee_amount, std::move(fee),
           d.short_holding_value, d.long_holding_value, d.holding_value_at_beginning, d.holding_value_at_ending };
}
inline portfolio::ProfitAnalysisDetail convert(const lb_profit_analysis_detail_t* r) {
  return { r->profit, convert_profit_details(r->underlying_details), convert_profit_details(r->derivative_pnl_details),
           r->name, r->updated_at, r->updated_date, r->currency, r->default_tag,
           r->start, r->end, r->start_date, r->end_date };
}

// ── AlertContext ──────────────────────────────────────────────────

inline alert::AlertItem convert(const lb_alert_item_t* item) {
  std::vector<int32_t> state(item->state, item->state + item->num_state);
  alert::AlertValueMap value_map{
    item->value_map.price ? item->value_map.price : "",
    item->value_map.chg ? std::optional<double>(*item->value_map.chg) : std::nullopt
  };
  return { item->id, item->indicator_id, item->enabled, item->frequency, item->scope,
           item->text, std::move(state), std::move(value_map) };
}
inline alert::AlertSymbolGroup convert(const lb_alert_symbol_group_t* g) {
  std::vector<alert::AlertItem> inds;
  for (size_t i = 0; i < g->num_indicators; ++i) inds.push_back(convert(&g->indicators[i]));
  return { g->symbol, g->code, g->market, g->name, g->price, g->chg, g->p_chg, g->product,
           std::move(inds) };
}
inline alert::AlertList convert(const lb_alert_list_t* r) {
  std::vector<alert::AlertSymbolGroup> lists;
  for (size_t i = 0; i < r->num_lists; ++i) lists.push_back(convert(&r->lists[i]));
  return { std::move(lists) };
}

// ── DCAContext ────────────────────────────────────────────────────

inline dca::DcaPlan convert(const lb_dca_plan_t* p) {
  return { p->plan_id, static_cast<dca::DCAStatus>(p->status), p->symbol, p->member_id, p->aaid, p->account_channel,
           p->display_account, convert(p->market), p->per_invest_amount, static_cast<dca::DCAFrequency>(p->invest_frequency),
           p->invest_day_of_week, p->invest_day_of_month, p->allow_margin_finance,
           p->alter_hours, p->created_at, p->updated_at, p->next_trd_date, p->stock_name,
           p->cum_amount, p->issue_number, p->average_cost, p->cum_profit };
}
inline dca::DcaList convert(const lb_dca_list_t* r) {
  std::vector<dca::DcaPlan> plans;
  for (size_t i = 0; i < r->num_plans; ++i) plans.push_back(convert(&r->plans[i]));
  return { std::move(plans) };
}
inline dca::DcaStats convert(const lb_dca_stats_t* r) {
  std::vector<dca::DcaPlan> np;
  for (size_t i = 0; i < r->num_nearest_plans; ++i) np.push_back(convert(&r->nearest_plans[i]));
  return { r->active_count, r->finished_count, r->suspended_count, std::move(np),
           r->rest_days, r->total_amount, r->total_profit };
}
inline dca::DcaSupportInfo convert(const lb_dca_support_info_t* s) {
  return { s->symbol, s->support_regular_saving };
}
inline dca::DcaSupportList convert(const lb_dca_support_list_t* r) {
  std::vector<dca::DcaSupportInfo> infos;
  for (size_t i = 0; i < r->num_infos; ++i) infos.push_back(convert(&r->infos[i]));
  return { std::move(infos) };
}
inline dca::DcaCalcDateResult convert(const lb_dca_calc_date_result_t* r) {
  return { r->trade_date };
}
inline dca::DcaCreateResult convert(const lb_dca_create_result_t* r) {
  return { r->plan_id };
}
inline dca::DcaHistoryRecord convert(const lb_dca_history_record_t* r) {
  return {
    r->created_at ? r->created_at : "",
    r->order_id ? r->order_id : "",
    r->status ? r->status : "",
    r->action ? r->action : "",
    r->order_type ? r->order_type : "",
    r->executed_qty ? r->executed_qty : "",
    r->executed_price ? r->executed_price : "",
    r->executed_amount ? r->executed_amount : "",
    r->rejected_reason ? r->rejected_reason : "",
    r->symbol ? r->symbol : ""
  };
}
inline dca::DcaHistoryResponse convert(const lb_dca_history_response_t* r) {
  std::vector<dca::DcaHistoryRecord> records;
  for (size_t i = 0; i < r->num_records; i++) records.push_back(convert(&r->records[i]));
  return { std::move(records), r->has_more };
}

// ── SharelistContext ──────────────────────────────────────────────

inline sharelist::SharelistStock convert(const lb_sharelist_stock_t* s) {
  std::optional<std::string> change = s->change ? std::optional<std::string>(s->change) : std::nullopt;
  std::optional<std::string> last_done = s->last_done ? std::optional<std::string>(s->last_done) : std::nullopt;
  std::optional<int32_t> trade_status = s->has_trade_status ? std::optional<int32_t>(s->trade_status) : std::nullopt;
  return { s->symbol, s->name, s->market, s->code, s->intro, s->unread_change_log_category,
           std::move(change), std::move(last_done), std::move(trade_status) };
}
inline sharelist::SharelistScopes convert(const lb_sharelist_scopes_t* s) {
  return { s->subscription, s->is_self };
}
inline sharelist::SharelistInfo convert(const lb_sharelist_info_t* info) {
  std::vector<sharelist::SharelistStock> stocks;
  for (size_t i = 0; i < info->num_stocks; ++i) stocks.push_back(convert(&info->stocks[i]));
  return { info->id, info->name, info->description, info->cover, info->subscribers_count,
           info->created_at, info->edited_at, info->this_year_chg, info->creator,
           std::move(stocks), info->subscribed, info->chg, info->sharelist_type,
           info->industry_code };
}
inline sharelist::SharelistList convert(const lb_sharelist_list_t* r) {
  std::vector<sharelist::SharelistInfo> sl, ssl;
  for (size_t i = 0; i < r->num_sharelists; ++i) sl.push_back(convert(&r->sharelists[i]));
  for (size_t i = 0; i < r->num_subscribed_sharelists; ++i)
    ssl.push_back(convert(&r->subscribed_sharelists[i]));
  return { std::move(sl), std::move(ssl), r->tail_mark };
}
inline sharelist::SharelistDetail convert(const lb_sharelist_detail_t* r) {
  return { convert(&r->sharelist), convert(&r->scopes) };
}

// ── AgentContext ──────────────────────────────────────────────────

inline agent::Workspace convert(const lb_workspace_t* w) {
  return { w->id, w->name, w->created_at, w->updated_at };
}
inline agent::WorkspacesResponse convert(const lb_workspaces_response_t* r) {
  std::vector<agent::Workspace> workspaces;
  for (size_t i = 0; i < r->num_workspaces; ++i) workspaces.push_back(convert(&r->workspaces[i]));
  return { std::move(workspaces) };
}
inline agent::Agent convert(const lb_agent_t* a) {
  return { a->uid, a->name, a->description, a->mode, a->icon, a->is_published,
           a->published_at, a->created_at, a->updated_at };
}
inline agent::AgentsResponse convert(const lb_agents_response_t* r) {
  std::vector<agent::Agent> agents;
  for (size_t i = 0; i < r->num_agents; ++i) agents.push_back(convert(&r->agents[i]));
  return { std::move(agents), r->total };
}
inline agent::ConversationStatus convert(lb_conversation_status_t status) {
  switch (status) {
    case ConversationStatusSucceeded:
      return agent::ConversationStatus::Succeeded;
    case ConversationStatusInterrupted:
      return agent::ConversationStatus::Interrupted;
    case ConversationStatusFailed:
      return agent::ConversationStatus::Failed;
    case ConversationStatusStopped:
      return agent::ConversationStatus::Stopped;
    default:
      throw std::invalid_argument("unreachable");
  }
}
inline agent::Reference convert(const lb_reference_t* r) {
  return { r->index, r->original_index, r->ref_type, r->id, r->title, r->url, r->content_json };
}
inline agent::QuestionOption convert(const lb_question_option_t* o) {
  return { o->label, o->description };
}
inline agent::Question convert(const lb_question_t* q) {
  std::vector<agent::QuestionOption> options;
  for (size_t i = 0; i < q->num_options; ++i) options.push_back(convert(&q->options[i]));
  return { q->question, std::move(options), q->multi_select };
}
inline agent::HumanInteraction convert(const lb_human_interaction_t* h) {
  std::vector<agent::Question> questions;
  for (size_t j = 0; j < h->num_questions; ++j) questions.push_back(convert(&h->questions[j]));
  return { h->tool_call_id, h->interrupt_id, h->interaction_type, h->tool_name,
           std::move(questions), h->tool_args_json };
}
inline agent::Interrupt convert(const lb_interrupt_t* i) {
  std::vector<agent::Question> questions;
  for (size_t j = 0; j < i->num_questions; ++j) questions.push_back(convert(&i->questions[j]));
  std::vector<agent::HumanInteraction> interactions;
  for (size_t j = 0; j < i->num_interactions; ++j) interactions.push_back(convert(&i->interactions[j]));
  return { i->node_id, i->tool_call_id, std::move(questions), std::move(interactions),
           i->message_id, i->chat_id };
}
inline agent::AgentError convert(const lb_agent_error_t* e) {
  return { e->code, e->message };
}
inline agent::ConversationResponse convert(const lb_conversation_response_t* r) {
  std::vector<agent::Reference> references;
  for (size_t i = 0; i < r->num_references; ++i) references.push_back(convert(&r->references[i]));
  std::vector<std::string> further_questions(r->further_questions,
                                             r->further_questions + r->num_further_questions);
  return {
    r->chat_uid,
    r->message_id,
    convert(r->status),
    r->answer,
    std::move(references),
    std::move(further_questions),
    r->elapsed_time,
    r->interrupt ? std::optional<agent::Interrupt>(convert(r->interrupt)) : std::nullopt,
    r->error ? std::optional<agent::AgentError>(convert(r->error)) : std::nullopt,
  };
}
inline agent::ChatStartedPayload convert(const lb_chat_started_payload_t* p) {
  return { p->chat_uid, p->chat_id, p->message_id, p->error, p->error_message };
}
inline agent::MessagePayload convert(const lb_message_payload_t* p) {
  return { p->text, p->message_type, p->key, p->started_at, p->stage, p->stage_title,
           p->stage_finished_title, p->outputs_json };
}
inline agent::WorkflowStartedInputs convert(const lb_workflow_started_inputs_t* i) {
  return { i->chat_id, i->chat_uid, i->message_id, i->query };
}
inline agent::WorkflowStartedPayload convert(const lb_workflow_started_payload_t* p) {
  return { p->hit_cache, convert(p->inputs), p->started_at, p->workflow_id };
}
inline agent::ThinkingStartedPayload convert(const lb_thinking_started_payload_t* p) {
  return { p->started_at };
}
inline agent::ThinkingFinishedPayload convert(const lb_thinking_finished_payload_t* p) {
  return { p->finished_at, p->elapsed_time };
}
inline agent::NodeToolUseStartedPayload convert(const lb_node_tool_use_started_payload_t* p) {
  std::vector<std::string> tip_chips(p->tip_chips, p->tip_chips + p->num_tip_chips);
  return { p->tool_use_id, p->tool_name, p->tool_func_name, p->tool_args, p->tips,
           std::move(tip_chips), p->iteration, p->started_at };
}
inline agent::NodeToolUseOutputs convert(const lb_node_tool_use_outputs_t* o) {
  std::vector<agent::Reference> references;
  for (size_t i = 0; i < o->num_references; ++i) references.push_back(convert(&o->references[i]));
  std::vector<std::string> reference_domains(o->reference_domains,
                                              o->reference_domains + o->num_reference_domains);
  return { std::move(references), std::move(reference_domains), o->query, o->text,
           o->tool_args_json, o->data_json };
}
inline agent::NodeToolUseFinishedPayload convert(const lb_node_tool_use_finished_payload_t* p) {
  std::vector<std::string> tip_chips(p->tip_chips, p->tip_chips + p->num_tip_chips);
  return { p->tool_use_id, p->status, p->error, p->elapsed_time, p->started_at, p->tool_name,
           p->tool_func_name, p->tool_args, p->tool_type, p->tips, std::move(tip_chips),
           p->iteration, p->is_thinking, convert(p->outputs) };
}
inline agent::SubagentStartedPayload convert(const lb_subagent_started_payload_t* p) {
  return { p->node_id, p->tool_use_id, p->started_at, p->goal, p->prompt, p->subagent_id,
           p->tools_json };
}
inline agent::SubagentProgressPayload convert(const lb_subagent_progress_payload_t* p) {
  return { p->node_id, p->parent_tool_call_id, p->subagent_tool_name, p->subagent_tool_args,
           p->subagent_status, p->subagent_duration_ms, p->subagent_iteration, p->started_at };
}
inline agent::SubagentOutputs convert(const lb_subagent_outputs_t* o) {
  return { o->goal, o->result, o->subagent_tools_json };
}
inline agent::SubagentFinishedPayload convert(const lb_subagent_finished_payload_t* p) {
  return { p->node_id, p->tool_use_id, p->status, p->started_at, p->elapsed_time, p->error,
           convert(p->outputs) };
}
inline agent::AgentToolStartedPayload convert(const lb_agent_tool_started_payload_t* p) {
  std::vector<std::string> tip_chips(p->tip_chips, p->tip_chips + p->num_tip_chips);
  return { p->node_id, p->tool_use_id, p->agent_tool_name, p->title, p->started_at, p->tool_args,
           p->tool_name, p->tips, std::move(tip_chips), p->is_thinking };
}
inline agent::AgentToolProgressPayload convert(const lb_agent_tool_progress_payload_t* p) {
  return { p->node_id, p->parent_tool_call_id, p->agent_tool_name, p->inner_tool_name,
           p->inner_tool_args, p->status, p->duration_ms, p->started_at, p->is_thinking };
}
inline agent::AgentToolFinishedPayload convert(const lb_agent_tool_finished_payload_t* p) {
  std::vector<std::string> tip_chips(p->tip_chips, p->tip_chips + p->num_tip_chips);
  return { p->node_id, p->tool_use_id, p->agent_tool_name, p->status, p->started_at,
           p->elapsed_time, p->error, p->tool_args, p->outputs_json, p->tool_type, p->tips,
           std::move(tip_chips), p->is_thinking };
}
inline agent::QueryMaskedPayload convert(const lb_query_masked_payload_t* p) {
  return { p->raw_query, p->masked_query };
}
inline agent::PlanChangedPayload convert(const lb_plan_changed_payload_t* p) {
  return { p->node_id, p->started_at, p->outputs_json, p->tool_name };
}
inline agent::ContextCompressStartedPayload convert(const lb_context_compress_started_payload_t* p) {
  return { p->started_at, p->inputs_json };
}
inline agent::ContextCompressFinishedPayload convert(
  const lb_context_compress_finished_payload_t* p) {
  return { p->created_at, p->inputs_json, p->outputs_json };
}
inline agent::ChatFinishedPayload convert(const lb_chat_finished_payload_t* p) {
  return { p->chat_id, p->chat_uid, p->message_id, p->error, p->error_message };
}
inline agent::ChatTitleUpdatedPayload convert(const lb_chat_title_updated_payload_t* p) {
  return { p->chat_id, p->chat_uid, p->source, p->title, p->updated_at };
}
inline agent::ConversationStreamEvent convert(const lb_conversation_stream_event_t* e) {
  agent::ConversationStreamEvent event{};
  switch (e->kind) {
    case ChatStarted:
      event.kind = agent::ConversationStreamEventKind::ChatStarted;
      event.chat_started = convert(e->chat_started);
      break;
    case WorkflowStarted:
      event.kind = agent::ConversationStreamEventKind::WorkflowStarted;
      event.workflow_started = convert(e->workflow_started);
      break;
    case Message:
      event.kind = agent::ConversationStreamEventKind::Message;
      event.message = convert(e->message);
      break;
    case Ping:
      event.kind = agent::ConversationStreamEventKind::Ping;
      break;
    case ThinkingStarted:
      event.kind = agent::ConversationStreamEventKind::ThinkingStarted;
      event.thinking_started = convert(e->thinking_started);
      break;
    case ThinkingFinished:
      event.kind = agent::ConversationStreamEventKind::ThinkingFinished;
      event.thinking_finished = convert(e->thinking_finished);
      break;
    case NodeToolUseStarted:
      event.kind = agent::ConversationStreamEventKind::NodeToolUseStarted;
      event.node_tool_use_started = convert(e->node_tool_use_started);
      break;
    case NodeToolUseFinished:
      event.kind = agent::ConversationStreamEventKind::NodeToolUseFinished;
      event.node_tool_use_finished = convert(e->node_tool_use_finished);
      break;
    case SubagentStarted:
      event.kind = agent::ConversationStreamEventKind::SubagentStarted;
      event.subagent_started = convert(e->subagent_started);
      break;
    case SubagentProgress:
      event.kind = agent::ConversationStreamEventKind::SubagentProgress;
      event.subagent_progress = convert(e->subagent_progress);
      break;
    case SubagentFinished:
      event.kind = agent::ConversationStreamEventKind::SubagentFinished;
      event.subagent_finished = convert(e->subagent_finished);
      break;
    case AgentToolStarted:
      event.kind = agent::ConversationStreamEventKind::AgentToolStarted;
      event.agent_tool_started = convert(e->agent_tool_started);
      break;
    case AgentToolProgress:
      event.kind = agent::ConversationStreamEventKind::AgentToolProgress;
      event.agent_tool_progress = convert(e->agent_tool_progress);
      break;
    case AgentToolFinished:
      event.kind = agent::ConversationStreamEventKind::AgentToolFinished;
      event.agent_tool_finished = convert(e->agent_tool_finished);
      break;
    case HumanInteractionRequired:
      event.kind = agent::ConversationStreamEventKind::HumanInteractionRequired;
      event.human_interaction_required = convert(e->human_interaction_required);
      break;
    case QueryMasked:
      event.kind = agent::ConversationStreamEventKind::QueryMasked;
      event.query_masked = convert(e->query_masked);
      break;
    case PlanChanged:
      event.kind = agent::ConversationStreamEventKind::PlanChanged;
      event.plan_changed = convert(e->plan_changed);
      break;
    case ContextCompressStarted:
      event.kind = agent::ConversationStreamEventKind::ContextCompressStarted;
      event.context_compress_started = convert(e->context_compress_started);
      break;
    case ContextCompressFinished:
      event.kind = agent::ConversationStreamEventKind::ContextCompressFinished;
      event.context_compress_finished = convert(e->context_compress_finished);
      break;
    case ChatFinished:
      event.kind = agent::ConversationStreamEventKind::ChatFinished;
      event.chat_finished = convert(e->chat_finished);
      break;
    case WorkflowFinished:
      event.kind = agent::ConversationStreamEventKind::WorkflowFinished;
      event.workflow_finished = convert(e->workflow_finished);
      break;
    case ChatTitleUpdated:
      event.kind = agent::ConversationStreamEventKind::ChatTitleUpdated;
      event.chat_title_updated = convert(e->chat_title_updated);
      break;
    case Other:
      event.kind = agent::ConversationStreamEventKind::Other;
      event.other_event = std::string(e->other_event);
      event.other_json = std::string(e->other_json);
      break;
    default:
      throw std::invalid_argument("unreachable");
  }
  return event;
}

// ── fund converters ──────────────────────────────────────────────────────────

/// Convert a C array of JSON-encoded C strings to a vector of raw JSON strings.
inline std::vector<std::string>
convert_fund_json_list(const char* const* items, uintptr_t count)
{
  std::vector<std::string> out;
  out.reserve(count);
  for (uintptr_t i = 0; i < count; i++) {
    out.emplace_back(items[i]);
  }
  return out;
}

inline FundPerformancePoint
convert(const fund::ffi::CFundPerformancePoint* p)
{
  return FundPerformancePoint{
    p->date,
    p->last_done,
  };
}

inline FundNavValue
convert(const fund::ffi::CFundNavValue* v)
{
  return FundNavValue{
    v->change,
    v->change_percent,
    v->change_percent_format,
    v->counter_id,
    v->counter_name,
    v->currency,
    v->date_format,
    v->isin,
    v->last_update_time,
    v->value,
    v->value_format,
  };
}

inline HotFund
convert(const fund::ffi::CHotFund* f)
{
  std::vector<FundPerformancePoint> fund_performances;
  std::transform(f->fund_performances,
                 f->fund_performances + f->num_fund_performances,
                 std::back_inserter(fund_performances),
                 [](auto& item) { return convert(&item); });

  return HotFund{
    f->asset_class,
    f->asset_class_name,
    f->counter_id,
    f->currency,
    f->earning_rate,
    fund_performances,
    f->name,
    f->purchase_amount,
    f->recommendation_text,
    f->risk_level,
    f->risk_level_name,
    f->time_interval,
  };
}

inline FundBrief
convert(const fund::ffi::CFundBrief* f)
{
  return FundBrief{
    f->asset_class,
    f->asset_class_name,
    f->code,
    f->counter_id,
    f->currency,
    f->description,
    f->earning_rate,
    f->holding,
    f->isin,
    f->name,
    f->product,
    f->purchase_amount,
    f->recommendation_text,
    f->risk_level,
    f->risk_level_name,
    f->time_interval,
    f->unit_value,
  };
}

inline FundFilters
convert(const fund::ffi::CFundFilters* f)
{
  return FundFilters{
    convert_fund_json_list(f->asset_class, f->num_asset_class),
    convert_fund_json_list(f->company, f->num_company),
    convert_fund_json_list(f->currency, f->num_currency),
    convert_fund_json_list(f->industry_category_name,
                           f->num_industry_category_name),
    convert_fund_json_list(f->risk_level, f->num_risk_level),
  };
}

inline FundAssetAllocationItem
convert(const fund::ffi::CFundAssetAllocationItem* i)
{
  return FundAssetAllocationItem{
    i->code,
    i->counter_id,
    i->name,
    i->position_ratio,
  };
}

inline FundAssetAllocation
convert(const fund::ffi::CFundAssetAllocation* a)
{
  std::vector<FundAssetAllocationItem> lists;
  std::transform(a->lists,
                 a->lists + a->num_lists,
                 std::back_inserter(lists),
                 [](auto& item) { return convert(&item); });

  return FundAssetAllocation{
    a->asset_type,
    lists,
    a->report_date,
  };
}

inline FundDetail
convert(const fund::ffi::CFundDetail* d)
{
  return FundDetail{
    d->additional_purchase_amount,
    d->affirm_day,
    d->amount_affirm_day,
    d->asset_allocation ? std::optional{ convert(d->asset_allocation) }
                        : std::nullopt,
    d->asset_class,
    d->asset_class_name,
    d->bill_purchase_rate,
    d->channel,
    d->close_period,
    d->code,
    d->currency,
    d->cut_off_time,
    d->derivatives,
    d->done_day,
    d->excess_return_fee,
    d->gst_rate,
    d->introduce,
    d->is_cash_plus,
    d->is_complex,
    d->is_new_cash_plus,
    d->is_yinghebao,
    d->isin,
    d->manage_rate,
    d->manager,
    d->min_hold_cash,
    d->min_hold_share,
    d->min_sell_share,
    d->month_raise_day,
    d->name,
    d->nav_deadline,
    d->no_load,
    d->open_date,
    d->open_period,
    d->product,
    d->product_information_locals,
    d->profile,
    d->purchasable,
    d->purchase_affirm_day,
    d->purchase_amount,
    d->purchase_rate,
    d->rating,
    d->redeemable,
    d->redemption_advance_day,
    d->redemption_amount,
    d->redemption_close_period_shows,
    d->redemption_done_day,
    d->redemption_open_day_shows,
    d->risk_level,
    d->risk_level_name,
    d->verify_status,
    d->virtual_currency,
    d->year_to_date_yield,
    d->ytd_yield_type,
  };
}

inline FundAnalysis
convert(const fund::ffi::CFundAnalysis* a)
{
  return FundAnalysis{
    a->actual_period,
    a->cost_level,
    a->return_ability,
    a->risk_ability,
    a->updated_at,
    a->value_for_money,
    a->visible,
  };
}

inline FundAnalysisDetail
convert(const fund::ffi::CFundAnalysisDetail* a)
{
  std::vector<int32_t> available_periods(
    a->available_periods, a->available_periods + a->num_available_periods);

  return FundAnalysisDetail{
    a->actual_period,
    available_periods,
    a->cost_level,
    a->return_ability,
    a->risk_ability,
    a->updated_at,
    a->value_for_money,
    a->visible,
  };
}

inline FundTrendContrast
convert(const fund::ffi::CFundTrendContrast* c)
{
  return FundTrendContrast{
    c->benchmark_name,
    convert_fund_json_list(c->performances, c->num_performances),
  };
}

inline FundTrend
convert(const fund::ffi::CFundTrend* t)
{
  std::vector<int32_t> available_periods(
    t->available_periods, t->available_periods + t->num_available_periods);

  return FundTrend{
    t->actual_period,
    available_periods,
    convert_fund_json_list(t->category_average_performances,
                           t->num_category_average_performances),
    t->contrast_performances ? std::optional{ convert(t->contrast_performances) }
                             : std::nullopt,
    convert_fund_json_list(t->fund_performances, t->num_fund_performances),
  };
}

inline FundNamedContrast
convert(const fund::ffi::CFundNamedContrast* c)
{
  return FundNamedContrast{
    c->name,
    convert_fund_json_list(c->performances, c->num_performances),
  };
}

inline FundPerformanceComparison
convert(const fund::ffi::CFundPerformanceComparison* c)
{
  std::vector<FundNamedContrast> contrast_performances;
  std::transform(c->contrast_performances,
                 c->contrast_performances + c->num_contrast_performances,
                 std::back_inserter(contrast_performances),
                 [](auto& item) { return convert(&item); });

  return FundPerformanceComparison{
    contrast_performances,
    convert_fund_json_list(c->fund_performances, c->num_fund_performances),
  };
}

inline FundAnnualReturn
convert(const fund::ffi::CFundAnnualReturn* r)
{
  return FundAnnualReturn{
    r->change_percent,
    r->year,
  };
}

inline FundQuarterlyReturn
convert(const fund::ffi::CFundQuarterlyReturn* r)
{
  return FundQuarterlyReturn{
    r->change_percent,
    r->quarter,
    r->year,
  };
}

inline FundPerformance
convert(const fund::ffi::CFundPerformance* p)
{
  return FundPerformance{
    p->annualized_return_five,
    p->annualized_return_one,
    p->annualized_return_ten,
    p->annualized_return_three,
    p->annualized_return_two,
    p->counter_id,
    p->fund_name,
    p->performance_rank_five_years,
    p->performance_rank_one_day,
    p->performance_rank_one_month,
    p->performance_rank_one_week,
    p->performance_rank_one_year,
    p->performance_rank_six_months,
    p->performance_rank_ten_years,
    p->performance_rank_three_months,
    p->performance_rank_three_years,
    p->performance_rank_two_years,
    p->performance_rank_ytd,
    p->performance_return_five_years,
    p->performance_return_one_day,
    p->performance_return_one_month,
    p->performance_return_one_week,
    p->performance_return_one_year,
    p->performance_return_six_months,
    p->performance_return_ten_years,
    p->performance_return_three_months,
    p->performance_return_three_years,
    p->performance_return_two_years,
    p->performance_return_ytd,
    p->performance_total_five_years,
    p->performance_total_one_day,
    p->performance_total_one_month,
    p->performance_total_one_week,
    p->performance_total_one_year,
    p->performance_total_six_months,
    p->performance_total_ten_years,
    p->performance_total_three_months,
    p->performance_total_three_years,
    p->performance_total_two_years,
    p->performance_total_ytd,
    p->seven_days_annualized,
    p->ten_thousand_price,
    p->update_time,
  };
}

inline FundHolding
convert(const fund::ffi::CFundHolding* h)
{
  return FundHolding{
    h->bond_type,
    h->bond_type_name,
    h->country_name,
    h->holding_type,
    h->industry_name,
    h->market_value,
    h->maturity_date,
    h->name,
    h->share_change,
    h->share_change_percent,
    h->shares,
    h->weighting,
  };
}

inline FundHoldings
convert(const fund::ffi::CFundHoldings* h)
{
  std::vector<FundHolding> holdings;
  std::transform(h->holdings,
                 h->holdings + h->num_holdings,
                 std::back_inserter(holdings),
                 [](auto& item) { return convert(&item); });

  return FundHoldings{
    holdings,
    h->report_date,
    h->weighting,
  };
}

inline FundStockHolding
convert(const fund::ffi::CFundStockHolding* h)
{
  return FundStockHolding{
    h->code,
    h->counter_id,
    h->currency,
    h->name,
    h->position_ratio,
    h->report_date,
  };
}

inline fund::FundPosition
convert(const fund::ffi::CFundPosition* p)
{
  return fund::FundPosition{
    p->amount,
    p->counter_id,
    p->currency,
    p->freeze_units,
    p->holding_profit,
    p->holding_units,
    p->name,
    p->recent_profit,
    p->recent_trading_day,
    p->sum_recent_profit,
  };
}

inline FundPositions
convert(const fund::ffi::CFundPositions* p)
{
  std::vector<fund::FundPosition> list;
  std::transform(p->list,
                 p->list + p->num_list,
                 std::back_inserter(list),
                 [](auto& item) { return convert(&item); });

  return FundPositions{
    p->account_channel,
    list,
    p->pending_buy_orders,
    p->recent_trading_day,
    p->sold_pending_credit_orders,
  };
}

inline FundDatedValue
convert(const fund::ffi::CFundDatedValue* v)
{
  return FundDatedValue{
    v->date,
    v->value,
  };
}

inline FundUnitValue
convert(const fund::ffi::CFundUnitValue* v)
{
  return FundUnitValue{
    v->date,
    v->day_increase_rate,
    v->total_value,
    v->unit_value,
  };
}

inline FundPositionDetailValues
convert(const fund::ffi::CFundPositionDetailValues* v)
{
  return FundPositionDetailValues{
    v->amount,
    v->currency,
    v->holding_cost,
    v->holding_profit,
    v->holding_profit_rate,
    v->holding_units,
    v->holding_value,
    v->pending_buy_value,
    v->pending_sell_value,
    v->profit_amount_accum_td,
    v->profit_amount_accum_td_rate,
    v->recent_profit,
    v->recent_tradingday,
    v->recent_unit_value,
    v->sold_pending_confirm_units,
  };
}

inline FundPositionDetail
convert(const fund::ffi::CFundPositionDetail* d)
{
  std::vector<FundDatedValue> sum_profit;
  std::transform(d->sum_profit,
                 d->sum_profit + d->num_sum_profit,
                 std::back_inserter(sum_profit),
                 [](auto& item) { return convert(&item); });

  std::vector<FundUnitValue> ut_value;
  std::transform(d->ut_value,
                 d->ut_value + d->num_ut_value,
                 std::back_inserter(ut_value),
                 [](auto& item) { return convert(&item); });

  return FundPositionDetail{
    d->detail_values ? std::optional{ convert(d->detail_values) }
                     : std::nullopt,
    sum_profit,
    ut_value,
  };
}

inline FundPositionPerformance
convert(const fund::ffi::CFundPositionPerformance* p)
{
  return FundPositionPerformance{
    p->annualized_return_five,
    p->annualized_return_one,
    p->annualized_return_ten,
    p->annualized_return_three,
    p->annualized_return_two,
    p->counter_id,
    p->fund_name,
    p->performance_return_five_years,
    p->performance_return_one_day,
    p->performance_return_one_month,
    p->performance_return_one_week,
    p->performance_return_one_year,
    p->performance_return_six_months,
    p->performance_return_ten_years,
    p->performance_return_three_months,
    p->performance_return_three_years,
    p->performance_return_two_years,
    p->performance_return_ytd,
    p->update_time,
  };
}

inline FundPositionProfits
convert(const fund::ffi::CFundPositionProfits* p)
{
  std::vector<FundDatedValue> history_value;
  std::transform(p->history_value,
                 p->history_value + p->num_history_value,
                 std::back_inserter(history_value),
                 [](auto& item) { return convert(&item); });

  return FundPositionProfits{
    p->currency,
    history_value,
    p->last_update_time,
    p->sum_profit,
  };
}

inline FundPositionNav
convert(const fund::ffi::CFundPositionNav* v)
{
  return FundPositionNav{
    v->change,
    v->change_percent,
    v->counter_id,
    v->counter_name,
    v->last_update_time,
    v->value,
  };
}

inline FundDividend
convert(const fund::ffi::CFundDividend* d)
{
  return FundDividend{
    d->amount,
    d->counter_id,
    d->currency,
    d->date,
    d->div_method,
    d->name,
  };
}

inline FundDividends
convert(const fund::ffi::CFundDividends* d)
{
  std::vector<FundDividend> div_cash_infos;
  std::transform(d->div_cash_infos,
                 d->div_cash_infos + d->num_div_cash_infos,
                 std::back_inserter(div_cash_infos),
                 [](auto& item) { return convert(&item); });

  return FundDividends{
    d->currency,
    div_cash_infos,
    d->lastest_date,
    d->total_div_cash,
  };
}

inline FundOrder
convert(const fund::ffi::CFundOrder* o)
{
  return FundOrder{
    o->action,
    o->amount,
    o->counter_id,
    o->created_at,
    o->currency,
    o->fund_name,
    o->id,
    o->is_auto,
    o->net_worth,
    o->product_type,
    o->state,
    o->state_desc,
    o->units,
  };
}

inline FundOrderKeyword
convert(const fund::ffi::CFundOrderKeyword* k)
{
  return FundOrderKeyword{
    k->content,
    k->group,
    k->key,
    k->line_strategy,
    k->title,
  };
}

inline FundOrderStage
convert(const fund::ffi::CFundOrderStage* s)
{
  return FundOrderStage{
    s->desc,
    s->key,
    s->link,
    s->link_text,
    s->progress,
    s->stage,
  };
}

inline FundOrderInfo
convert(const fund::ffi::CFundOrderInfo* o)
{
  return FundOrderInfo{
    o->aaid,
    o->account_channel,
    o->action,
    o->amount,
    o->channel,
    o->counter_id,
    o->created_at,
    o->currency,
    o->dividend_option,
    o->eq_at,
    o->fee,
    o->fund_name,
    o->fund_source,
    o->histories,
    o->id,
    o->message,
    o->net_worth,
    o->price_at,
    o->processed_at,
    o->product_type,
    o->repurchaseable,
    o->sale_proceeds,
    o->sales_charge,
    o->sales_price,
    o->sales_unit,
    o->state,
    o->state_desc,
    o->status,
    o->status_ex,
    o->t_description,
    o->time_partition,
    o->total_amount,
    o->transaction_at,
    o->units,
    o->withdraw_at,
    o->withdrawable,
  };
}

inline FundOrderDetail
convert(const fund::ffi::CFundOrderDetail* d)
{
  std::vector<FundOrderKeyword> keywords;
  std::transform(d->keywords,
                 d->keywords + d->num_keywords,
                 std::back_inserter(keywords),
                 [](auto& item) { return convert(&item); });

  std::vector<FundOrderStage> stages;
  std::transform(d->stages,
                 d->stages + d->num_stages,
                 std::back_inserter(stages),
                 [](auto& item) { return convert(&item); });

  return FundOrderDetail{
    keywords,
    d->order ? std::optional{ convert(d->order) } : std::nullopt,
    stages,
  };
}

inline FundTransaction
convert(const fund::ffi::CFundTransaction* t)
{
  return FundTransaction{
    t->amount,
    t->category,
    t->created_at,
    t->currency,
    t->description,
    t->detail_created_at,
    t->detail_type,
    t->done_at,
    t->quantity_description,
    t->redirect_page,
    t->redirect_page_v2,
    t->ref_no,
    t->stock_quantity,
    t->tx_type,
    t->type_name,
  };
}

inline FundOrderValidation
convert(const fund::ffi::CFundOrderValidation* v)
{
  return FundOrderValidation{
    v->auth_token,
    v->eval_address,
    v->fund_risk_level,
    v->msg,
    v->user_pi,
    v->user_risk_level,
  };
}

inline FundOrderSubmitResponse
convert(const fund::ffi::CFundOrderSubmitResponse* r)
{
  return FundOrderSubmitResponse{
    r->action,
    r->amount,
    r->counter_id,
    r->created_at,
    r->fund_name,
    r->id,
    r->msg,
    r->status,
    r->units,
  };
}


inline asset::BankCardStatus
convert(lb_bank_card_status_t ty)
{
  switch (ty) {
    case BankCardStatusUnknown:
      return asset::BankCardStatus::Unknown;
    case BankCardStatusUnverified:
      return asset::BankCardStatus::Unverified;
    case BankCardStatusUnderReview:
      return asset::BankCardStatus::UnderReview;
    case BankCardStatusVerified:
      return asset::BankCardStatus::Verified;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_bank_card_status_t
convert(asset::BankCardStatus ty)
{
  switch (ty) {
    case asset::BankCardStatus::Unknown:
      return BankCardStatusUnknown;
    case asset::BankCardStatus::Unverified:
      return BankCardStatusUnverified;
    case asset::BankCardStatus::UnderReview:
      return BankCardStatusUnderReview;
    case asset::BankCardStatus::Verified:
      return BankCardStatusVerified;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::BankCardWitnessState
convert(lb_bank_card_witness_state_t ty)
{
  switch (ty) {
    case BankCardWitnessStateUnknown:
      return asset::BankCardWitnessState::Unknown;
    case BankCardWitnessStateNotRequired:
      return asset::BankCardWitnessState::NotRequired;
    case BankCardWitnessStatePending:
      return asset::BankCardWitnessState::Pending;
    case BankCardWitnessStateWitnessed:
      return asset::BankCardWitnessState::Witnessed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_bank_card_witness_state_t
convert(asset::BankCardWitnessState ty)
{
  switch (ty) {
    case asset::BankCardWitnessState::Unknown:
      return BankCardWitnessStateUnknown;
    case asset::BankCardWitnessState::NotRequired:
      return BankCardWitnessStateNotRequired;
    case asset::BankCardWitnessState::Pending:
      return BankCardWitnessStatePending;
    case asset::BankCardWitnessState::Witnessed:
      return BankCardWitnessStateWitnessed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::BankCardBindState
convert(lb_bank_card_bind_state_t ty)
{
  switch (ty) {
    case BankCardBindStateUnknown:
      return asset::BankCardBindState::Unknown;
    case BankCardBindStateBinding:
      return asset::BankCardBindState::Binding;
    case BankCardBindStateBound:
      return asset::BankCardBindState::Bound;
    case BankCardBindStateFailed:
      return asset::BankCardBindState::Failed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_bank_card_bind_state_t
convert(asset::BankCardBindState ty)
{
  switch (ty) {
    case asset::BankCardBindState::Unknown:
      return BankCardBindStateUnknown;
    case asset::BankCardBindState::Binding:
      return BankCardBindStateBinding;
    case asset::BankCardBindState::Bound:
      return BankCardBindStateBound;
    case asset::BankCardBindState::Failed:
      return BankCardBindStateFailed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::AuthorizationStatus
convert(lb_authorization_status_t ty)
{
  switch (ty) {
    case AuthorizationStatusUnknown:
      return asset::AuthorizationStatus::Unknown;
    case AuthorizationStatusUnauthorized:
      return asset::AuthorizationStatus::Unauthorized;
    case AuthorizationStatusAuthorized:
      return asset::AuthorizationStatus::Authorized;
    case AuthorizationStatusAuthorizing:
      return asset::AuthorizationStatus::Authorizing;
    case AuthorizationStatusFailed:
      return asset::AuthorizationStatus::Failed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_authorization_status_t
convert(asset::AuthorizationStatus ty)
{
  switch (ty) {
    case asset::AuthorizationStatus::Unknown:
      return AuthorizationStatusUnknown;
    case asset::AuthorizationStatus::Unauthorized:
      return AuthorizationStatusUnauthorized;
    case asset::AuthorizationStatus::Authorized:
      return AuthorizationStatusAuthorized;
    case asset::AuthorizationStatus::Authorizing:
      return AuthorizationStatusAuthorizing;
    case asset::AuthorizationStatus::Failed:
      return AuthorizationStatusFailed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::StockTransferInState
convert(lb_stock_transfer_in_state_t ty)
{
  switch (ty) {
    case StockTransferInStateUnknown:
      return asset::StockTransferInState::Unknown;
    case StockTransferInStateSubmitted:
      return asset::StockTransferInState::Submitted;
    case StockTransferInStateCancelled:
      return asset::StockTransferInState::Cancelled;
    case StockTransferInStateCompleted:
      return asset::StockTransferInState::Completed;
    case StockTransferInStateProcessing:
      return asset::StockTransferInState::Processing;
    case StockTransferInStatePartiallyCompleted:
      return asset::StockTransferInState::PartiallyCompleted;
    case StockTransferInStateFailed:
      return asset::StockTransferInState::Failed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_stock_transfer_in_state_t
convert(asset::StockTransferInState ty)
{
  switch (ty) {
    case asset::StockTransferInState::Unknown:
      return StockTransferInStateUnknown;
    case asset::StockTransferInState::Submitted:
      return StockTransferInStateSubmitted;
    case asset::StockTransferInState::Cancelled:
      return StockTransferInStateCancelled;
    case asset::StockTransferInState::Completed:
      return StockTransferInStateCompleted;
    case asset::StockTransferInState::Processing:
      return StockTransferInStateProcessing;
    case asset::StockTransferInState::PartiallyCompleted:
      return StockTransferInStatePartiallyCompleted;
    case asset::StockTransferInState::Failed:
      return StockTransferInStateFailed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::StockTransferOutState
convert(lb_stock_transfer_out_state_t ty)
{
  switch (ty) {
    case StockTransferOutStateUnknown:
      return asset::StockTransferOutState::Unknown;
    case StockTransferOutStateSubmitted:
      return asset::StockTransferOutState::Submitted;
    case StockTransferOutStateProcessing:
      return asset::StockTransferOutState::Processing;
    case StockTransferOutStateExecuting:
      return asset::StockTransferOutState::Executing;
    case StockTransferOutStateCompleted:
      return asset::StockTransferOutState::Completed;
    case StockTransferOutStateCancelled:
      return asset::StockTransferOutState::Cancelled;
    case StockTransferOutStatePartiallyCompleted:
      return asset::StockTransferOutState::PartiallyCompleted;
    case StockTransferOutStateFailed:
      return asset::StockTransferOutState::Failed;
    case StockTransferOutStateRejected:
      return asset::StockTransferOutState::Rejected;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_stock_transfer_out_state_t
convert(asset::StockTransferOutState ty)
{
  switch (ty) {
    case asset::StockTransferOutState::Unknown:
      return StockTransferOutStateUnknown;
    case asset::StockTransferOutState::Submitted:
      return StockTransferOutStateSubmitted;
    case asset::StockTransferOutState::Processing:
      return StockTransferOutStateProcessing;
    case asset::StockTransferOutState::Executing:
      return StockTransferOutStateExecuting;
    case asset::StockTransferOutState::Completed:
      return StockTransferOutStateCompleted;
    case asset::StockTransferOutState::Cancelled:
      return StockTransferOutStateCancelled;
    case asset::StockTransferOutState::PartiallyCompleted:
      return StockTransferOutStatePartiallyCompleted;
    case asset::StockTransferOutState::Failed:
      return StockTransferOutStateFailed;
    case asset::StockTransferOutState::Rejected:
      return StockTransferOutStateRejected;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::TransferStockState
convert(lb_transfer_stock_state_t ty)
{
  switch (ty) {
    case TransferStockStateUnknown:
      return asset::TransferStockState::Unknown;
    case TransferStockStateProcessing:
      return asset::TransferStockState::Processing;
    case TransferStockStateSucceeded:
      return asset::TransferStockState::Succeeded;
    case TransferStockStateFailed:
      return asset::TransferStockState::Failed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_transfer_stock_state_t
convert(asset::TransferStockState ty)
{
  switch (ty) {
    case asset::TransferStockState::Unknown:
      return TransferStockStateUnknown;
    case asset::TransferStockState::Processing:
      return TransferStockStateProcessing;
    case asset::TransferStockState::Succeeded:
      return TransferStockStateSucceeded;
    case asset::TransferStockState::Failed:
      return TransferStockStateFailed;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::RewardDetailKind
convert(lb_reward_detail_kind_t ty)
{
  switch (ty) {
    case RewardDetailKindNone:
      return asset::RewardDetailKind::None;
    case RewardDetailKindCash:
      return asset::RewardDetailKind::Cash;
    case RewardDetailKindCard:
      return asset::RewardDetailKind::Card;
    case RewardDetailKindPrize:
      return asset::RewardDetailKind::Prize;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::RewardType
convert(lb_reward_type_t ty)
{
  switch (ty) {
    case RewardTypeUnknown:
      return asset::RewardType::Unknown;
    case RewardTypeCash:
      return asset::RewardType::Cash;
    case RewardTypeGift:
      return asset::RewardType::Gift;
    case RewardTypeCoupon:
      return asset::RewardType::Coupon;
    case RewardTypeTask:
      return asset::RewardType::Task;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_reward_type_t
convert(asset::RewardType ty)
{
  switch (ty) {
    case asset::RewardType::Unknown:
      return RewardTypeUnknown;
    case asset::RewardType::Cash:
      return RewardTypeCash;
    case asset::RewardType::Gift:
      return RewardTypeGift;
    case asset::RewardType::Coupon:
      return RewardTypeCoupon;
    case asset::RewardType::Task:
      return RewardTypeTask;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::RewardStatus
convert(lb_reward_status_t ty)
{
  switch (ty) {
    case RewardStatusUnknown:
      return asset::RewardStatus::Unknown;
    case RewardStatusUpcoming:
      return asset::RewardStatus::Upcoming;
    case RewardStatusCancelled:
      return asset::RewardStatus::Cancelled;
    case RewardStatusExitedActivity:
      return asset::RewardStatus::ExitedActivity;
    case RewardStatusUnclaimed:
      return asset::RewardStatus::Unclaimed;
    case RewardStatusIssuing:
      return asset::RewardStatus::Issuing;
    case RewardStatusIssued:
      return asset::RewardStatus::Issued;
    case RewardStatusFailed:
      return asset::RewardStatus::Failed;
    case RewardStatusExchanged:
      return asset::RewardStatus::Exchanged;
    case RewardStatusExpired:
      return asset::RewardStatus::Expired;
    case RewardStatusRefunded:
      return asset::RewardStatus::Refunded;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_reward_status_t
convert(asset::RewardStatus ty)
{
  switch (ty) {
    case asset::RewardStatus::Unknown:
      return RewardStatusUnknown;
    case asset::RewardStatus::Upcoming:
      return RewardStatusUpcoming;
    case asset::RewardStatus::Cancelled:
      return RewardStatusCancelled;
    case asset::RewardStatus::ExitedActivity:
      return RewardStatusExitedActivity;
    case asset::RewardStatus::Unclaimed:
      return RewardStatusUnclaimed;
    case asset::RewardStatus::Issuing:
      return RewardStatusIssuing;
    case asset::RewardStatus::Issued:
      return RewardStatusIssued;
    case asset::RewardStatus::Failed:
      return RewardStatusFailed;
    case asset::RewardStatus::Exchanged:
      return RewardStatusExchanged;
    case asset::RewardStatus::Expired:
      return RewardStatusExpired;
    case asset::RewardStatus::Refunded:
      return RewardStatusRefunded;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::RewardDeliverStatus
convert(lb_reward_deliver_status_t ty)
{
  switch (ty) {
    case RewardDeliverStatusUnknown:
      return asset::RewardDeliverStatus::Unknown;
    case RewardDeliverStatusNotActivated:
      return asset::RewardDeliverStatus::NotActivated;
    case RewardDeliverStatusActivatedOrShipping:
      return asset::RewardDeliverStatus::ActivatedOrShipping;
    case RewardDeliverStatusConsumed:
      return asset::RewardDeliverStatus::Consumed;
    case RewardDeliverStatusEVoucherActivating:
      return asset::RewardDeliverStatus::EVoucherActivating;
    case RewardDeliverStatusEVoucherExpired:
      return asset::RewardDeliverStatus::EVoucherExpired;
    case RewardDeliverStatusEVoucherInvalid:
      return asset::RewardDeliverStatus::EVoucherInvalid;
    case RewardDeliverStatusAddressMissing:
      return asset::RewardDeliverStatus::AddressMissing;
    case RewardDeliverStatusAddressFilled:
      return asset::RewardDeliverStatus::AddressFilled;
    case RewardDeliverStatusShipping:
      return asset::RewardDeliverStatus::Shipping;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_reward_deliver_status_t
convert(asset::RewardDeliverStatus ty)
{
  switch (ty) {
    case asset::RewardDeliverStatus::Unknown:
      return RewardDeliverStatusUnknown;
    case asset::RewardDeliverStatus::NotActivated:
      return RewardDeliverStatusNotActivated;
    case asset::RewardDeliverStatus::ActivatedOrShipping:
      return RewardDeliverStatusActivatedOrShipping;
    case asset::RewardDeliverStatus::Consumed:
      return RewardDeliverStatusConsumed;
    case asset::RewardDeliverStatus::EVoucherActivating:
      return RewardDeliverStatusEVoucherActivating;
    case asset::RewardDeliverStatus::EVoucherExpired:
      return RewardDeliverStatusEVoucherExpired;
    case asset::RewardDeliverStatus::EVoucherInvalid:
      return RewardDeliverStatusEVoucherInvalid;
    case asset::RewardDeliverStatus::AddressMissing:
      return RewardDeliverStatusAddressMissing;
    case asset::RewardDeliverStatus::AddressFilled:
      return RewardDeliverStatusAddressFilled;
    case asset::RewardDeliverStatus::Shipping:
      return RewardDeliverStatusShipping;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::CouponTargetType
convert(lb_coupon_target_type_t ty)
{
  switch (ty) {
    case CouponTargetTypeUnknown:
      return asset::CouponTargetType::Unknown;
    case CouponTargetTypeStock:
      return asset::CouponTargetType::Stock;
    case CouponTargetTypeUsOption:
      return asset::CouponTargetType::UsOption;
    case CouponTargetTypeHkWarrant:
      return asset::CouponTargetType::HkWarrant;
    case CouponTargetTypeEtf:
      return asset::CouponTargetType::Etf;
    case CouponTargetTypeLof:
      return asset::CouponTargetType::Lof;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_coupon_target_type_t
convert(asset::CouponTargetType ty)
{
  switch (ty) {
    case asset::CouponTargetType::Unknown:
      return CouponTargetTypeUnknown;
    case asset::CouponTargetType::Stock:
      return CouponTargetTypeStock;
    case asset::CouponTargetType::UsOption:
      return CouponTargetTypeUsOption;
    case asset::CouponTargetType::HkWarrant:
      return CouponTargetTypeHkWarrant;
    case asset::CouponTargetType::Etf:
      return CouponTargetTypeEtf;
    case asset::CouponTargetType::Lof:
      return CouponTargetTypeLof;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::IpoCouponTargetType
convert(lb_ipo_coupon_target_type_t ty)
{
  switch (ty) {
    case IpoCouponTargetTypeUnknown:
      return asset::IpoCouponTargetType::Unknown;
    case IpoCouponTargetTypeFinancing:
      return asset::IpoCouponTargetType::Financing;
    case IpoCouponTargetTypeCash:
      return asset::IpoCouponTargetType::Cash;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_ipo_coupon_target_type_t
convert(asset::IpoCouponTargetType ty)
{
  switch (ty) {
    case asset::IpoCouponTargetType::Unknown:
      return IpoCouponTargetTypeUnknown;
    case asset::IpoCouponTargetType::Financing:
      return IpoCouponTargetTypeFinancing;
    case asset::IpoCouponTargetType::Cash:
      return IpoCouponTargetTypeCash;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::CommissionUnlimitedType
convert(lb_commission_unlimited_type_t ty)
{
  switch (ty) {
    case CommissionUnlimitedTypeUnknown:
      return asset::CommissionUnlimitedType::Unknown;
    case CommissionUnlimitedTypeProportionate:
      return asset::CommissionUnlimitedType::Proportionate;
    case CommissionUnlimitedTypeFull:
      return asset::CommissionUnlimitedType::Full;
    case CommissionUnlimitedTypeLifetime:
      return asset::CommissionUnlimitedType::Lifetime;
    case CommissionUnlimitedTypeByAmountPer:
      return asset::CommissionUnlimitedType::ByAmountPer;
    case CommissionUnlimitedTypeByRatePer:
      return asset::CommissionUnlimitedType::ByRatePer;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_commission_unlimited_type_t
convert(asset::CommissionUnlimitedType ty)
{
  switch (ty) {
    case asset::CommissionUnlimitedType::Unknown:
      return CommissionUnlimitedTypeUnknown;
    case asset::CommissionUnlimitedType::Proportionate:
      return CommissionUnlimitedTypeProportionate;
    case asset::CommissionUnlimitedType::Full:
      return CommissionUnlimitedTypeFull;
    case asset::CommissionUnlimitedType::Lifetime:
      return CommissionUnlimitedTypeLifetime;
    case asset::CommissionUnlimitedType::ByAmountPer:
      return CommissionUnlimitedTypeByAmountPer;
    case asset::CommissionUnlimitedType::ByRatePer:
      return CommissionUnlimitedTypeByRatePer;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::QuoteInvestorType
convert(lb_quote_investor_type_t ty)
{
  switch (ty) {
    case QuoteInvestorTypeUnknown:
      return asset::QuoteInvestorType::Unknown;
    case QuoteInvestorTypeAny:
      return asset::QuoteInvestorType::Any;
    case QuoteInvestorTypeNonProfessional:
      return asset::QuoteInvestorType::NonProfessional;
    case QuoteInvestorTypeProfessional:
      return asset::QuoteInvestorType::Professional;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_quote_investor_type_t
convert(asset::QuoteInvestorType ty)
{
  switch (ty) {
    case asset::QuoteInvestorType::Unknown:
      return QuoteInvestorTypeUnknown;
    case asset::QuoteInvestorType::Any:
      return QuoteInvestorTypeAny;
    case asset::QuoteInvestorType::NonProfessional:
      return QuoteInvestorTypeNonProfessional;
    case asset::QuoteInvestorType::Professional:
      return QuoteInvestorTypeProfessional;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::CouponStatus
convert(lb_coupon_status_t ty)
{
  switch (ty) {
    case CouponStatusUnknown:
      return asset::CouponStatus::Unknown;
    case CouponStatusUnused:
      return asset::CouponStatus::Unused;
    case CouponStatusUsed:
      return asset::CouponStatus::Used;
    case CouponStatusExpired:
      return asset::CouponStatus::Expired;
    case CouponStatusRedeeming:
      return asset::CouponStatus::Redeeming;
    case CouponStatusInUse:
      return asset::CouponStatus::InUse;
    case CouponStatusProcessing:
      return asset::CouponStatus::Processing;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_coupon_status_t
convert(asset::CouponStatus ty)
{
  switch (ty) {
    case asset::CouponStatus::Unknown:
      return CouponStatusUnknown;
    case asset::CouponStatus::Unused:
      return CouponStatusUnused;
    case asset::CouponStatus::Used:
      return CouponStatusUsed;
    case asset::CouponStatus::Expired:
      return CouponStatusExpired;
    case asset::CouponStatus::Redeeming:
      return CouponStatusRedeeming;
    case asset::CouponStatus::InUse:
      return CouponStatusInUse;
    case asset::CouponStatus::Processing:
      return CouponStatusProcessing;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::DepositState
convert(lb_deposit_state_t ty)
{
  switch (ty) {
    case DepositStateUnknown:
      return asset::DepositState::Unknown;
    case DepositStateProcessing:
      return asset::DepositState::Processing;
    case DepositStateCredited:
      return asset::DepositState::Credited;
    case DepositStateFailed:
      return asset::DepositState::Failed;
    case DepositStateCancelled:
      return asset::DepositState::Cancelled;
    case DepositStateInvalidated:
      return asset::DepositState::Invalidated;
    case DepositStateRejected:
      return asset::DepositState::Rejected;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_deposit_state_t
convert(asset::DepositState ty)
{
  switch (ty) {
    case asset::DepositState::Unknown:
      return DepositStateUnknown;
    case asset::DepositState::Processing:
      return DepositStateProcessing;
    case asset::DepositState::Credited:
      return DepositStateCredited;
    case asset::DepositState::Failed:
      return DepositStateFailed;
    case asset::DepositState::Cancelled:
      return DepositStateCancelled;
    case asset::DepositState::Invalidated:
      return DepositStateInvalidated;
    case asset::DepositState::Rejected:
      return DepositStateRejected;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::WithdrawalState
convert(lb_withdrawal_state_t ty)
{
  switch (ty) {
    case WithdrawalStateUnknown:
      return asset::WithdrawalState::Unknown;
    case WithdrawalStateSubmitted:
      return asset::WithdrawalState::Submitted;
    case WithdrawalStateProcessing:
      return asset::WithdrawalState::Processing;
    case WithdrawalStateRejected:
      return asset::WithdrawalState::Rejected;
    case WithdrawalStateCancelled:
      return asset::WithdrawalState::Cancelled;
    case WithdrawalStateRemitted:
      return asset::WithdrawalState::Remitted;
    case WithdrawalStateFailed:
      return asset::WithdrawalState::Failed;
    case WithdrawalStateRefunded:
      return asset::WithdrawalState::Refunded;
    case WithdrawalStateApprovedAwaitingPayout:
      return asset::WithdrawalState::ApprovedAwaitingPayout;
    case WithdrawalStateLargeAmountReview:
      return asset::WithdrawalState::LargeAmountReview;
    case WithdrawalStateChangePendingApproval:
      return asset::WithdrawalState::ChangePendingApproval;
    case WithdrawalStateDeletionPendingApproval:
      return asset::WithdrawalState::DeletionPendingApproval;
    case WithdrawalStateDeleted:
      return asset::WithdrawalState::Deleted;
    case WithdrawalStateRejectionPendingApproval:
      return asset::WithdrawalState::RejectionPendingApproval;
    case WithdrawalStateAwaitingConfirmation:
      return asset::WithdrawalState::AwaitingConfirmation;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_withdrawal_state_t
convert(asset::WithdrawalState ty)
{
  switch (ty) {
    case asset::WithdrawalState::Unknown:
      return WithdrawalStateUnknown;
    case asset::WithdrawalState::Submitted:
      return WithdrawalStateSubmitted;
    case asset::WithdrawalState::Processing:
      return WithdrawalStateProcessing;
    case asset::WithdrawalState::Rejected:
      return WithdrawalStateRejected;
    case asset::WithdrawalState::Cancelled:
      return WithdrawalStateCancelled;
    case asset::WithdrawalState::Remitted:
      return WithdrawalStateRemitted;
    case asset::WithdrawalState::Failed:
      return WithdrawalStateFailed;
    case asset::WithdrawalState::Refunded:
      return WithdrawalStateRefunded;
    case asset::WithdrawalState::ApprovedAwaitingPayout:
      return WithdrawalStateApprovedAwaitingPayout;
    case asset::WithdrawalState::LargeAmountReview:
      return WithdrawalStateLargeAmountReview;
    case asset::WithdrawalState::ChangePendingApproval:
      return WithdrawalStateChangePendingApproval;
    case asset::WithdrawalState::DeletionPendingApproval:
      return WithdrawalStateDeletionPendingApproval;
    case asset::WithdrawalState::Deleted:
      return WithdrawalStateDeleted;
    case asset::WithdrawalState::RejectionPendingApproval:
      return WithdrawalStateRejectionPendingApproval;
    case asset::WithdrawalState::AwaitingConfirmation:
      return WithdrawalStateAwaitingConfirmation;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::CouponOrderType
convert(lb_coupon_order_type_t ty)
{
  switch (ty) {
    case CouponOrderTypeLocked:
      return asset::CouponOrderType::Locked;
    case CouponOrderTypeSettled:
      return asset::CouponOrderType::Settled;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline lb_coupon_order_type_t
convert(asset::CouponOrderType ty)
{
  switch (ty) {
    case asset::CouponOrderType::Locked:
      return CouponOrderTypeLocked;
    case asset::CouponOrderType::Settled:
      return CouponOrderTypeSettled;
    default:
      throw std::invalid_argument("unreachable");
  }
}

inline asset::BankCardAuthorization
convert(const lb_bank_card_authorization_t* info);

inline asset::BankCard
convert(const lb_bank_card_t* info);

inline asset::EddaApplication
convert(const lb_edda_application_t* info);

inline asset::TransferStock
convert(const lb_transfer_stock_t* info);

inline asset::StockTransferIn
convert(const lb_stock_transfer_in_t* info);

inline asset::StockTransferInResponse
convert(const lb_stock_transfer_in_response_t* info);

inline asset::StockTransferOut
convert(const lb_stock_transfer_out_t* info);

inline asset::RewardRecord
convert(const lb_reward_record_t* info);

inline asset::RewardRecordsResponse
convert(const lb_reward_records_response_t* info);

inline asset::CouponCommission
convert(const lb_coupon_commission_t* info);

inline asset::CouponAiBenefit
convert(const lb_coupon_ai_benefit_t* info);

inline asset::CouponCash
convert(const lb_coupon_cash_t* info);

inline asset::CouponCoffeeStore
convert(const lb_coupon_coffee_store_t* info);

inline asset::CouponCoffee
convert(const lb_coupon_coffee_t* info);

inline asset::CouponCryptoCounter
convert(const lb_coupon_crypto_counter_t* info);

inline asset::CouponCryptoFallback
convert(const lb_coupon_crypto_fallback_t* info);

inline asset::CouponCrypto
convert(const lb_coupon_crypto_t* info);

inline asset::CouponFinanceInterest
convert(const lb_coupon_finance_interest_t* info);

inline asset::CouponFundDeduct
convert(const lb_coupon_fund_deduct_t* info);

inline asset::CouponQuote
convert(const lb_coupon_quote_t* info);

inline asset::CouponIpo
convert(const lb_coupon_ipo_t* info);

inline asset::CouponIpoCommission
convert(const lb_coupon_ipo_commission_t* info);

inline asset::CouponIpoInterest
convert(const lb_coupon_ipo_interest_t* info);

inline asset::CouponPlatformFeeDeduct
convert(const lb_coupon_platform_fee_deduct_t* info);

inline asset::CouponStockCounter
convert(const lb_coupon_stock_counter_t* info);

inline asset::CouponStockFallback
convert(const lb_coupon_stock_fallback_t* info);

inline asset::CouponStock
convert(const lb_coupon_stock_t* info);

inline asset::CouponStockFragment
convert(const lb_coupon_stock_fragment_t* info);

inline asset::Coupon
convert(const lb_coupon_t* info);

inline asset::CouponsResponse
convert(const lb_coupons_response_t* info);

inline asset::CouponOrder
convert(const lb_coupon_order_t* info);

inline asset::Deposit
convert(const lb_deposit_t* info);

inline asset::Withdrawal
convert(const lb_withdrawal_t* info);

inline asset::DepositsResponse
convert(const lb_deposits_response_t* info);

inline asset::WithdrawalsResponse
convert(const lb_withdrawals_response_t* info);

inline asset::DepositDetail
convert(const lb_deposit_detail_t* info);

inline asset::WithdrawalPayeeAddress
convert(const lb_withdrawal_payee_address_t* info);

inline asset::WithdrawalProgressSubStep
convert(const lb_withdrawal_progress_sub_step_t* info);

inline asset::WithdrawalProgressStep
convert(const lb_withdrawal_progress_step_t* info);

inline asset::WithdrawalDetail
convert(const lb_withdrawal_detail_t* info);

template<typename T, typename C>
inline std::vector<T>
convert_asset_list(const C* items, size_t len)
{
  std::vector<T> out;
  out.reserve(len);
  for (size_t i = 0; i < len; ++i) {
    out.push_back(convert(&items[i]));
  }
  return out;
}

inline asset::BankCardAuthorization
convert(const lb_bank_card_authorization_t* info)
{
  asset::BankCardAuthorization out;
  out.flow_id = std::string(info->flow_id ? info->flow_id : "");
  out.name = std::string(info->name ? info->name : "");
  out.currency = std::string(info->currency ? info->currency : "");
  out.status = convert(info->status);
  out.status_raw = info->status_raw ? std::optional<int32_t>(*info->status_raw) : std::nullopt;
  out.message = std::string(info->message ? info->message : "");
  out.is_support = info->is_support;
  out.max_amount = info->max_amount ? std::optional<Decimal>(Decimal(info->max_amount)) : std::nullopt;
  out.max_amount_unlimited = info->max_amount_unlimited;
  out.daily_max_count = info->daily_max_count ? std::optional<int64_t>(*info->daily_max_count) : std::nullopt;
  out.daily_max_count_unlimited = info->daily_max_count_unlimited;
  out.expiry_date = info->expiry_date ? std::optional<int64_t>(*info->expiry_date) : std::nullopt;
  out.long_term_valid = info->long_term_valid;
  out.doc_reviewing = info->doc_reviewing;
  out.no_prior_deposit_reviewing = info->no_prior_deposit_reviewing;
  return out;
}

inline asset::BankCard
convert(const lb_bank_card_t* info)
{
  asset::BankCard out;
  out.id = std::string(info->id ? info->id : "");
  out.bank_id = std::string(info->bank_id ? info->bank_id : "");
  out.bank = std::string(info->bank ? info->bank : "");
  out.bank_en = std::string(info->bank_en ? info->bank_en : "");
  out.bank_code = std::string(info->bank_code ? info->bank_code : "");
  out.account = std::string(info->account ? info->account : "");
  out.account_type = std::string(info->account_type ? info->account_type : "");
  out.country = std::string(info->country ? info->country : "");
  out.country_display = std::string(info->country_display ? info->country_display : "");
  out.region = std::string(info->region ? info->region : "");
  out.region_name = std::string(info->region_name ? info->region_name : "");
  out.swift_code = std::string(info->swift_code ? info->swift_code : "");
  out.remark = std::string(info->remark ? info->remark : "");
  out.status = convert(info->status);
  out.status_raw = info->status_raw ? std::optional<int32_t>(*info->status_raw) : std::nullopt;
  out.witness_state = convert(info->witness_state);
  out.witness_state_raw = info->witness_state_raw ? std::optional<int32_t>(*info->witness_state_raw) : std::nullopt;
  out.support_witness = info->support_witness;
  out.bind_state = convert(info->bind_state);
  out.bind_state_raw = info->bind_state_raw ? std::optional<int32_t>(*info->bind_state_raw) : std::nullopt;
  out.bind_tip = std::string(info->bind_tip ? info->bind_tip : "");
  out.bind_fail_reason = std::string(info->bind_fail_reason ? info->bind_fail_reason : "");
  out.withdraw_fee = std::string(info->withdraw_fee ? info->withdraw_fee : "");
  out.created_at = info->created_at ? std::optional<int64_t>(*info->created_at) : std::nullopt;
  out.auth_list = convert_asset_list<asset::BankCardAuthorization>(info->auth_list, info->num_auth_list);
  return out;
}

inline asset::EddaApplication
convert(const lb_edda_application_t* info)
{
  asset::EddaApplication out;
  out.id = std::string(info->id ? info->id : "");
  out.flow_id = std::string(info->flow_id ? info->flow_id : "");
  out.name = std::string(info->name ? info->name : "");
  out.currency = std::string(info->currency ? info->currency : "");
  out.status = convert(info->status);
  out.status_raw = info->status_raw ? std::optional<int32_t>(*info->status_raw) : std::nullopt;
  out.message = std::string(info->message ? info->message : "");
  out.created_at = info->created_at ? std::optional<int64_t>(*info->created_at) : std::nullopt;
  out.updated_at = info->updated_at ? std::optional<int64_t>(*info->updated_at) : std::nullopt;
  return out;
}

inline asset::TransferStock
convert(const lb_transfer_stock_t* info)
{
  asset::TransferStock out;
  out.code = std::string(info->code ? info->code : "");
  out.name = std::string(info->name ? info->name : "");
  out.name_en = std::string(info->name_en ? info->name_en : "");
  out.market = std::string(info->market ? info->market : "");
  out.counter_id = std::string(info->counter_id ? info->counter_id : "");
  out.amount = info->amount ? std::optional<Decimal>(Decimal(info->amount)) : std::nullopt;
  out.currency = std::string(info->currency ? info->currency : "");
  out.cost = info->cost ? std::optional<Decimal>(Decimal(info->cost)) : std::nullopt;
  out.state_code = convert(info->state_code);
  out.state_code_raw = info->state_code_raw ? std::optional<int32_t>(*info->state_code_raw) : std::nullopt;
  out.street_amount = info->street_amount ? std::optional<Decimal>(Decimal(info->street_amount)) : std::nullopt;
  out.nominee_amount = info->nominee_amount ? std::optional<Decimal>(Decimal(info->nominee_amount)) : std::nullopt;
  out.own_amount = info->own_amount ? std::optional<Decimal>(Decimal(info->own_amount)) : std::nullopt;
  out.certificate_count = info->certificate_count;
  out.position_side = std::string(info->position_side ? info->position_side : "");
  return out;
}

inline asset::StockTransferIn
convert(const lb_stock_transfer_in_t* info)
{
  asset::StockTransferIn out;
  out.id = std::string(info->id ? info->id : "");
  out.order_id = std::string(info->order_id ? info->order_id : "");
  out.market = std::string(info->market ? info->market : "");
  out.broker = std::string(info->broker ? info->broker : "");
  out.broker_id = std::string(info->broker_id ? info->broker_id : "");
  out.broker_en = std::string(info->broker_en ? info->broker_en : "");
  out.broker_code = std::string(info->broker_code ? info->broker_code : "");
  out.account = std::string(info->account ? info->account : "");
  out.state = std::string(info->state ? info->state : "");
  out.state_code = convert(info->state_code);
  out.state_code_raw = info->state_code_raw ? std::optional<int32_t>(*info->state_code_raw) : std::nullopt;
  out.app_state = std::string(info->app_state ? info->app_state : "");
  out.can_modify = info->can_modify;
  out.created_at = info->created_at ? std::optional<int64_t>(*info->created_at) : std::nullopt;
  out.updated_at = info->updated_at ? std::optional<int64_t>(*info->updated_at) : std::nullopt;
  out.process_at = info->process_at ? std::optional<int64_t>(*info->process_at) : std::nullopt;
  out.exec_at = info->exec_at ? std::optional<int64_t>(*info->exec_at) : std::nullopt;
  out.agree_at = info->agree_at ? std::optional<int64_t>(*info->agree_at) : std::nullopt;
  out.refuse_at = info->refuse_at ? std::optional<int64_t>(*info->refuse_at) : std::nullopt;
  out.cancel_at = info->cancel_at ? std::optional<int64_t>(*info->cancel_at) : std::nullopt;
  out.remark = std::string(info->remark ? info->remark : "");
  out.reason = std::string(info->reason ? info->reason : "");
  out.stocks = convert_asset_list<asset::TransferStock>(info->stocks, info->num_stocks);
  return out;
}

inline asset::StockTransferInResponse
convert(const lb_stock_transfer_in_response_t* info)
{
  asset::StockTransferInResponse out;
  out.records = convert_asset_list<asset::StockTransferIn>(info->records, info->num_records);
  out.total = info->total;
  return out;
}

inline asset::StockTransferOut
convert(const lb_stock_transfer_out_t* info)
{
  asset::StockTransferOut out;
  out.id = std::string(info->id ? info->id : "");
  out.order_id = std::string(info->order_id ? info->order_id : "");
  out.market = std::string(info->market ? info->market : "");
  out.broker = std::string(info->broker ? info->broker : "");
  out.broker_id = std::string(info->broker_id ? info->broker_id : "");
  out.broker_en = std::string(info->broker_en ? info->broker_en : "");
  out.broker_code = std::string(info->broker_code ? info->broker_code : "");
  out.account = std::string(info->account ? info->account : "");
  out.state = std::string(info->state ? info->state : "");
  out.state_code = convert(info->state_code);
  out.state_code_raw = info->state_code_raw ? std::optional<int32_t>(*info->state_code_raw) : std::nullopt;
  out.app_state = std::string(info->app_state ? info->app_state : "");
  out.created_at = info->created_at ? std::optional<int64_t>(*info->created_at) : std::nullopt;
  out.updated_at = info->updated_at ? std::optional<int64_t>(*info->updated_at) : std::nullopt;
  out.process_at = info->process_at ? std::optional<int64_t>(*info->process_at) : std::nullopt;
  out.exec_at = info->exec_at ? std::optional<int64_t>(*info->exec_at) : std::nullopt;
  out.agree_at = info->agree_at ? std::optional<int64_t>(*info->agree_at) : std::nullopt;
  out.refuse_at = info->refuse_at ? std::optional<int64_t>(*info->refuse_at) : std::nullopt;
  out.cancel_at = info->cancel_at ? std::optional<int64_t>(*info->cancel_at) : std::nullopt;
  out.remark = std::string(info->remark ? info->remark : "");
  out.reason = std::string(info->reason ? info->reason : "");
  out.stocks = convert_asset_list<asset::TransferStock>(info->stocks, info->num_stocks);
  return out;
}

inline asset::RewardRecord
convert(const lb_reward_record_t* info)
{
  asset::RewardRecord out;
  out.reward_type = convert(info->reward_type);
  out.reward_type_raw = info->reward_type_raw ? std::optional<int32_t>(*info->reward_type_raw) : std::nullopt;
  out.detail_kind = convert(info->detail_kind);
  out.record_id = std::string(info->record_id ? info->record_id : "");
  out.activity_title = std::string(info->activity_title ? info->activity_title : "");
  out.title = std::string(info->title ? info->title : "");
  out.description = std::string(info->description ? info->description : "");
  out.card_type = std::string(info->card_type ? info->card_type : "");
  out.card_status = convert(info->card_status);
  out.card_status_raw = info->card_status_raw ? std::optional<int32_t>(*info->card_status_raw) : std::nullopt;
  out.prize_type = info->prize_type ? std::optional<int32_t>(*info->prize_type) : std::nullopt;
  out.amount = info->amount ? std::optional<Decimal>(Decimal(info->amount)) : std::nullopt;
  out.currency = std::string(info->currency ? info->currency : "");
  out.status = convert(info->status);
  out.status_raw = info->status_raw ? std::optional<int32_t>(*info->status_raw) : std::nullopt;
  out.deliver_status = convert(info->deliver_status);
  out.deliver_status_raw = info->deliver_status_raw ? std::optional<int32_t>(*info->deliver_status_raw) : std::nullopt;
  out.exit_status = info->exit_status;
  out.send_time = info->send_time ? std::optional<int64_t>(*info->send_time) : std::nullopt;
  out.start_time = info->start_time ? std::optional<int64_t>(*info->start_time) : std::nullopt;
  out.end_time = info->end_time ? std::optional<int64_t>(*info->end_time) : std::nullopt;
  out.effective_time = info->effective_time ? std::optional<int64_t>(*info->effective_time) : std::nullopt;
  out.receive_deadline = info->receive_deadline ? std::optional<int64_t>(*info->receive_deadline) : std::nullopt;
  return out;
}

inline asset::RewardRecordsResponse
convert(const lb_reward_records_response_t* info)
{
  asset::RewardRecordsResponse out;
  out.list = convert_asset_list<asset::RewardRecord>(info->list, info->num_list);
  out.total = info->total;
  return out;
}

inline asset::CouponCommission
convert(const lb_coupon_commission_t* info)
{
  asset::CouponCommission out;
  out.markets = std::vector<std::string>(info->markets, info->markets + info->num_markets);
  out.rebate_rate = std::string(info->rebate_rate ? info->rebate_rate : "");
  for (size_t i = 0; i < info->num_bz_types; ++i) {
    out.bz_types.push_back(convert(info->bz_types[i]));
  }
  out.bz_types_raw = std::vector<int32_t>(info->bz_types_raw, info->bz_types_raw + info->num_bz_types_raw);
  out.commission_balance = info->commission_balance ? std::optional<Decimal>(Decimal(info->commission_balance)) : std::nullopt;
  out.commission_duration = info->commission_duration;
  out.unlimited = convert(info->unlimited);
  out.unlimited_raw = info->unlimited_raw ? std::optional<int32_t>(*info->unlimited_raw) : std::nullopt;
  out.commission_expired_time = info->commission_expired_time ? std::optional<int64_t>(*info->commission_expired_time) : std::nullopt;
  out.usage_count = info->usage_count;
  out.lave_usage_count = info->lave_usage_count;
  out.settlement_model = std::string(info->settlement_model ? info->settlement_model : "");
  out.amount_limit = info->amount_limit;
  out.superposition = info->superposition;
  return out;
}

inline asset::CouponAiBenefit
convert(const lb_coupon_ai_benefit_t* info)
{
  asset::CouponAiBenefit out;
  out.benefit_days = info->benefit_days;
  out.benefit_start = info->benefit_start ? std::optional<int64_t>(*info->benefit_start) : std::nullopt;
  out.benefit_end = info->benefit_end ? std::optional<int64_t>(*info->benefit_end) : std::nullopt;
  out.benefit_tag = std::string(info->benefit_tag ? info->benefit_tag : "");
  return out;
}

inline asset::CouponCash
convert(const lb_coupon_cash_t* info)
{
  asset::CouponCash out;
  out.receive_duration = info->receive_duration;
  return out;
}

inline asset::CouponCoffeeStore
convert(const lb_coupon_coffee_store_t* info)
{
  asset::CouponCoffeeStore out;
  out.store_id = info->store_id;
  out.store_name = std::string(info->store_name ? info->store_name : "");
  return out;
}

inline asset::CouponCoffee
convert(const lb_coupon_coffee_t* info)
{
  asset::CouponCoffee out;
  out.coupon_channel = std::string(info->coupon_channel ? info->coupon_channel : "");
  out.coupon_id = std::string(info->coupon_id ? info->coupon_id : "");
  out.coupon_no = std::string(info->coupon_no ? info->coupon_no : "");
  out.is_available_all_store = info->is_available_all_store;
  out.period_type = std::string(info->period_type ? info->period_type : "");
  out.settled_store_id = info->settled_store_id;
  out.store_id_list = std::vector<int64_t>(info->store_id_list, info->store_id_list + info->num_store_id_list);
  for (size_t i = 0; i < info->num_store_list; ++i) {
    out.store_list.push_back(convert(&info->store_list[i]));
  }
  out.threshold = info->threshold;
  out.use_limit = std::string(info->use_limit ? info->use_limit : "");
  return out;
}

inline asset::CouponCryptoCounter
convert(const lb_coupon_crypto_counter_t* info)
{
  asset::CouponCryptoCounter out;
  out.counter_id = std::string(info->counter_id ? info->counter_id : "");
  return out;
}

inline asset::CouponCryptoFallback
convert(const lb_coupon_crypto_fallback_t* info)
{
  asset::CouponCryptoFallback out;
  out.enabled = info->enabled;
  out.counter_id = std::string(info->counter_id ? info->counter_id : "");
  return out;
}

inline asset::CouponCrypto
convert(const lb_coupon_crypto_t* info)
{
  asset::CouponCrypto out;
  out.fallback = convert(&info->fallback);
  for (size_t i = 0; i < info->num_optional_counters; ++i) {
    out.optional_counters.push_back(convert(&info->optional_counters[i]));
  }
  return out;
}

inline asset::CouponFinanceInterest
convert(const lb_coupon_finance_interest_t* info)
{
  asset::CouponFinanceInterest out;
  out.discount_mode = info->discount_mode;
  out.discount_rate = info->discount_rate ? std::optional<Decimal>(Decimal(info->discount_rate)) : std::nullopt;
  out.superposition = info->superposition;
  return out;
}

inline asset::CouponFundDeduct
convert(const lb_coupon_fund_deduct_t* info)
{
  asset::CouponFundDeduct out;
  out.max_risk_level = info->max_risk_level;
  out.min_order_amount = std::string(info->min_order_amount ? info->min_order_amount : "");
  out.order_types = std::vector<std::string>(info->order_types, info->order_types + info->num_order_types);
  out.underlying_type = std::string(info->underlying_type ? info->underlying_type : "");
  out.underlying_values = std::vector<std::string>(info->underlying_values, info->underlying_values + info->num_underlying_values);
  out.underlying_names = std::vector<std::string>(info->underlying_names, info->underlying_names + info->num_underlying_names);
  return out;
}

inline asset::CouponQuote
convert(const lb_coupon_quote_t* info)
{
  asset::CouponQuote out;
  out.current_end_time = info->current_end_time ? std::optional<int64_t>(*info->current_end_time) : std::nullopt;
  out.inapplicable = info->inapplicable;
  out.investor_type = convert(info->investor_type);
  out.investor_type_raw = info->investor_type_raw ? std::optional<int32_t>(*info->investor_type_raw) : std::nullopt;
  out.manual_activate = info->manual_activate;
  out.markets = std::vector<std::string>(info->markets, info->markets + info->num_markets);
  out.member_investor_type = info->member_investor_type;
  out.pair_spu_no = std::string(info->pair_spu_no ? info->pair_spu_no : "");
  out.quote_duration = info->quote_duration;
  out.quote_market = std::string(info->quote_market ? info->quote_market : "");
  out.quote_tags = std::vector<std::string>(info->quote_tags, info->quote_tags + info->num_quote_tags);
  out.superposition = info->superposition;
  return out;
}

inline asset::CouponIpo
convert(const lb_coupon_ipo_t* info)
{
  asset::CouponIpo out;
  out.subscription_id = std::string(info->subscription_id ? info->subscription_id : "");
  return out;
}

inline asset::CouponIpoCommission
convert(const lb_coupon_ipo_commission_t* info)
{
  asset::CouponIpoCommission out;
  for (size_t i = 0; i < info->num_bz_types; ++i) {
    out.bz_types.push_back(convert(info->bz_types[i]));
  }
  out.bz_types_raw = std::vector<int32_t>(info->bz_types_raw, info->bz_types_raw + info->num_bz_types_raw);
  out.counter_id = std::string(info->counter_id ? info->counter_id : "");
  out.counter_name = std::string(info->counter_name ? info->counter_name : "");
  out.financing_limit = std::string(info->financing_limit ? info->financing_limit : "");
  return out;
}

inline asset::CouponIpoInterest
convert(const lb_coupon_ipo_interest_t* info)
{
  asset::CouponIpoInterest out;
  out.discount_rate = std::string(info->discount_rate ? info->discount_rate : "");
  return out;
}

inline asset::CouponPlatformFeeDeduct
convert(const lb_coupon_platform_fee_deduct_t* info)
{
  asset::CouponPlatformFeeDeduct out;
  for (size_t i = 0; i < info->num_bz_types; ++i) {
    out.bz_types.push_back(convert(info->bz_types[i]));
  }
  out.bz_types_raw = std::vector<int32_t>(info->bz_types_raw, info->bz_types_raw + info->num_bz_types_raw);
  out.counter_id = std::string(info->counter_id ? info->counter_id : "");
  out.counter_name = std::string(info->counter_name ? info->counter_name : "");
  out.markets = std::vector<std::string>(info->markets, info->markets + info->num_markets);
  out.usage_count = info->usage_count;
  out.lave_usage_count = info->lave_usage_count;
  out.superposition = info->superposition;
  return out;
}

inline asset::CouponStockCounter
convert(const lb_coupon_stock_counter_t* info)
{
  asset::CouponStockCounter out;
  out.counter_id = std::string(info->counter_id ? info->counter_id : "");
  out.shares = std::string(info->shares ? info->shares : "");
  return out;
}

inline asset::CouponStockFallback
convert(const lb_coupon_stock_fallback_t* info)
{
  asset::CouponStockFallback out;
  out.enabled = info->enabled;
  out.fallback_type = std::string(info->fallback_type ? info->fallback_type : "");
  out.counter_id = std::string(info->counter_id ? info->counter_id : "");
  out.shares = std::string(info->shares ? info->shares : "");
  return out;
}

inline asset::CouponStock
convert(const lb_coupon_stock_t* info)
{
  asset::CouponStock out;
  out.counter_id = std::string(info->counter_id ? info->counter_id : "");
  out.counter_name = std::string(info->counter_name ? info->counter_name : "");
  out.amount = info->amount ? std::optional<Decimal>(Decimal(info->amount)) : std::nullopt;
  out.redemption_type = std::string(info->redemption_type ? info->redemption_type : "");
  out.send_way = std::string(info->send_way ? info->send_way : "");
  for (size_t i = 0; i < info->num_optional_counters; ++i) {
    out.optional_counters.push_back(convert(&info->optional_counters[i]));
  }
  out.fallback = convert(&info->fallback);
  return out;
}

inline asset::CouponStockFragment
convert(const lb_coupon_stock_fragment_t* info)
{
  asset::CouponStockFragment out;
  out.counter_id = std::string(info->counter_id ? info->counter_id : "");
  out.counter_name = std::string(info->counter_name ? info->counter_name : "");
  out.market = std::string(info->market ? info->market : "");
  out.markets = std::vector<std::string>(info->markets, info->markets + info->num_markets);
  out.underlying_type = convert(info->underlying_type);
  out.underlying_type_raw = info->underlying_type_raw ? std::optional<int32_t>(*info->underlying_type_raw) : std::nullopt;
  for (size_t i = 0; i < info->num_amounts; ++i) {
    const auto& entry = info->amounts[i];
    out.amounts.emplace(entry.key ? entry.key : "", entry.value ? entry.value : "");
  }
  return out;
}

inline asset::Coupon
convert(const lb_coupon_t* info)
{
  asset::Coupon out;
  out.card_id = std::string(info->card_id ? info->card_id : "");
  out.card_type = std::string(info->card_type ? info->card_type : "");
  out.title = std::string(info->title ? info->title : "");
  out.title_sec = std::string(info->title_sec ? info->title_sec : "");
  out.description = std::string(info->description ? info->description : "");
  out.detail = std::string(info->detail ? info->detail : "");
  out.card_status = convert(info->card_status);
  out.card_status_raw = info->card_status_raw ? std::optional<int32_t>(*info->card_status_raw) : std::nullopt;
  out.start_time = info->start_time ? std::optional<int64_t>(*info->start_time) : std::nullopt;
  out.end_time = info->end_time ? std::optional<int64_t>(*info->end_time) : std::nullopt;
  out.no_expiry = info->no_expiry;
  out.activate_time = info->activate_time ? std::optional<int64_t>(*info->activate_time) : std::nullopt;
  out.amount = info->amount ? std::optional<Decimal>(Decimal(info->amount)) : std::nullopt;
  out.currency = std::string(info->currency ? info->currency : "");
  out.available_trade_session = std::string(info->available_trade_session ? info->available_trade_session : "");
  out.trade_sessions = std::vector<std::string>(info->trade_sessions, info->trade_sessions + info->num_trade_sessions);
  out.subscription_id = std::string(info->subscription_id ? info->subscription_id : "");
  out.ai_benefit = info->ai_benefit ? std::optional<asset::CouponAiBenefit>(convert(info->ai_benefit)) : std::nullopt;
  out.cash = info->cash ? std::optional<asset::CouponCash>(convert(info->cash)) : std::nullopt;
  out.coffee_coupon = info->coffee_coupon ? std::optional<asset::CouponCoffee>(convert(info->coffee_coupon)) : std::nullopt;
  out.commission = info->commission ? std::optional<asset::CouponCommission>(convert(info->commission)) : std::nullopt;
  out.crypto = info->crypto ? std::optional<asset::CouponCrypto>(convert(info->crypto)) : std::nullopt;
  out.finance_interest = info->finance_interest ? std::optional<asset::CouponFinanceInterest>(convert(info->finance_interest)) : std::nullopt;
  out.fund_deduct = info->fund_deduct ? std::optional<asset::CouponFundDeduct>(convert(info->fund_deduct)) : std::nullopt;
  out.fundamental = info->fundamental ? std::optional<asset::CouponQuote>(convert(info->fundamental)) : std::nullopt;
  out.ipo = info->ipo ? std::optional<asset::CouponIpo>(convert(info->ipo)) : std::nullopt;
  out.ipo_commission = info->ipo_commission ? std::optional<asset::CouponIpoCommission>(convert(info->ipo_commission)) : std::nullopt;
  out.ipo_interest = info->ipo_interest ? std::optional<asset::CouponIpoInterest>(convert(info->ipo_interest)) : std::nullopt;
  out.platform_fee_deduct = info->platform_fee_deduct ? std::optional<asset::CouponPlatformFeeDeduct>(convert(info->platform_fee_deduct)) : std::nullopt;
  out.quote = info->quote ? std::optional<asset::CouponQuote>(convert(info->quote)) : std::nullopt;
  out.stock = info->stock ? std::optional<asset::CouponStock>(convert(info->stock)) : std::nullopt;
  out.stock_fragment = info->stock_fragment ? std::optional<asset::CouponStockFragment>(convert(info->stock_fragment)) : std::nullopt;
  return out;
}

inline asset::CouponsResponse
convert(const lb_coupons_response_t* info)
{
  asset::CouponsResponse out;
  out.top_list = convert_asset_list<asset::Coupon>(info->top_list, info->num_top_list);
  out.list = convert_asset_list<asset::Coupon>(info->list, info->num_list);
  out.bottom_list = convert_asset_list<asset::Coupon>(info->bottom_list, info->num_bottom_list);
  out.total = info->total;
  out.expired_count = info->expired_count;
  return out;
}

inline asset::CouponOrder
convert(const lb_coupon_order_t* info)
{
  asset::CouponOrder out;
  out.order_id = std::string(info->order_id ? info->order_id : "");
  out.state = std::string(info->state ? info->state : "");
  out.state_val = std::string(info->state_val ? info->state_val : "");
  out.executed_price = info->executed_price ? std::optional<Decimal>(Decimal(info->executed_price)) : std::nullopt;
  out.executed_quantity = info->executed_quantity ? std::optional<Decimal>(Decimal(info->executed_quantity)) : std::nullopt;
  out.currency = std::string(info->currency ? info->currency : "");
  out.settlement_currency = std::string(info->settlement_currency ? info->settlement_currency : "");
  out.rebate = info->rebate ? std::optional<Decimal>(Decimal(info->rebate)) : std::nullopt;
  out.rebate_dt = std::string(info->rebate_dt ? info->rebate_dt : "");
  return out;
}

inline asset::Deposit
convert(const lb_deposit_t* info)
{
  asset::Deposit out;
  out.id = std::string(info->id ? info->id : "");
  out.created_at = info->created_at ? std::optional<int64_t>(*info->created_at) : std::nullopt;
  out.updated_at = info->updated_at ? std::optional<int64_t>(*info->updated_at) : std::nullopt;
  out.currency = std::string(info->currency ? info->currency : "");
  out.amount = info->amount ? std::optional<Decimal>(Decimal(info->amount)) : std::nullopt;
  out.receivable_amount = info->receivable_amount ? std::optional<Decimal>(Decimal(info->receivable_amount)) : std::nullopt;
  out.state = std::string(info->state ? info->state : "");
  out.state_code = convert(info->state_code);
  out.state_code_raw = info->state_code_raw ? std::optional<int32_t>(*info->state_code_raw) : std::nullopt;
  out.sub_state_code = info->sub_state_code;
  out.bank_operation_type_id = std::string(info->bank_operation_type_id ? info->bank_operation_type_id : "");
  out.bank_operation_type_name = std::string(info->bank_operation_type_name ? info->bank_operation_type_name : "");
  out.reference_no = std::string(info->reference_no ? info->reference_no : "");
  out.can_cancel = info->can_cancel;
  out.user_bank_swift_code = std::string(info->user_bank_swift_code ? info->user_bank_swift_code : "");
  out.voucher_count = info->voucher_count;
  return out;
}

inline asset::Withdrawal
convert(const lb_withdrawal_t* info)
{
  asset::Withdrawal out;
  out.id = std::string(info->id ? info->id : "");
  out.order_id = std::string(info->order_id ? info->order_id : "");
  out.created_at = info->created_at ? std::optional<int64_t>(*info->created_at) : std::nullopt;
  out.currency = std::string(info->currency ? info->currency : "");
  out.amount = info->amount ? std::optional<Decimal>(Decimal(info->amount)) : std::nullopt;
  out.fee = info->fee ? std::optional<Decimal>(Decimal(info->fee)) : std::nullopt;
  out.settlement_amount = info->settlement_amount ? std::optional<Decimal>(Decimal(info->settlement_amount)) : std::nullopt;
  out.state_code = convert(info->state_code);
  out.state_code_raw = info->state_code_raw ? std::optional<int32_t>(*info->state_code_raw) : std::nullopt;
  out.raw_state = std::string(info->raw_state ? info->raw_state : "");
  out.state_description = std::string(info->state_description ? info->state_description : "");
  out.bank_account = std::string(info->bank_account ? info->bank_account : "");
  out.display_bank_account = std::string(info->display_bank_account ? info->display_bank_account : "");
  out.user_bank_swift_code = std::string(info->user_bank_swift_code ? info->user_bank_swift_code : "");
  out.account_channel = std::string(info->account_channel ? info->account_channel : "");
  return out;
}

inline asset::DepositsResponse
convert(const lb_deposits_response_t* info)
{
  asset::DepositsResponse out;
  out.items = convert_asset_list<asset::Deposit>(info->items, info->num_items);
  out.has_more = info->has_more;
  return out;
}

inline asset::WithdrawalsResponse
convert(const lb_withdrawals_response_t* info)
{
  asset::WithdrawalsResponse out;
  out.list = convert_asset_list<asset::Withdrawal>(info->list, info->num_list);
  out.total = info->total;
  out.has_more = info->has_more;
  return out;
}

inline asset::DepositDetail
convert(const lb_deposit_detail_t* info)
{
  asset::DepositDetail out;
  out.id = std::string(info->id ? info->id : "");
  out.order_id = std::string(info->order_id ? info->order_id : "");
  out.bill_id = std::string(info->bill_id ? info->bill_id : "");
  out.created_at = info->created_at ? std::optional<int64_t>(*info->created_at) : std::nullopt;
  out.updated_at = info->updated_at ? std::optional<int64_t>(*info->updated_at) : std::nullopt;
  out.account_at = info->account_at ? std::optional<int64_t>(*info->account_at) : std::nullopt;
  out.currency = std::string(info->currency ? info->currency : "");
  out.amount = info->amount ? std::optional<Decimal>(Decimal(info->amount)) : std::nullopt;
  out.receivable_amount = info->receivable_amount ? std::optional<Decimal>(Decimal(info->receivable_amount)) : std::nullopt;
  out.fee = info->fee ? std::optional<Decimal>(Decimal(info->fee)) : std::nullopt;
  out.state = std::string(info->state ? info->state : "");
  out.state_code = convert(info->state_code);
  out.state_code_raw = info->state_code_raw ? std::optional<int32_t>(*info->state_code_raw) : std::nullopt;
  out.sub_state_code = info->sub_state_code;
  out.remark = std::string(info->remark ? info->remark : "");
  out.client_to_see_remark = info->client_to_see_remark;
  out.bank_operation_type_id = std::string(info->bank_operation_type_id ? info->bank_operation_type_id : "");
  out.bank_operation_type_name = std::string(info->bank_operation_type_name ? info->bank_operation_type_name : "");
  out.reference_no = std::string(info->reference_no ? info->reference_no : "");
  out.channel_serial_no = std::string(info->channel_serial_no ? info->channel_serial_no : "");
  out.can_cancel = info->can_cancel;
  out.can_reminder = info->can_reminder;
  out.account_channel = std::string(info->account_channel ? info->account_channel : "");
  out.account_no = std::string(info->account_no ? info->account_no : "");
  out.lb_bank_name = std::string(info->lb_bank_name ? info->lb_bank_name : "");
  out.lb_bank_account = std::string(info->lb_bank_account ? info->lb_bank_account : "");
  out.lb_bank_code = std::string(info->lb_bank_code ? info->lb_bank_code : "");
  out.lb_bank_addr = std::string(info->lb_bank_addr ? info->lb_bank_addr : "");
  out.lb_bank_user_name = std::string(info->lb_bank_user_name ? info->lb_bank_user_name : "");
  out.fps_account = std::string(info->fps_account ? info->fps_account : "");
  out.to_bank_id = std::string(info->to_bank_id ? info->to_bank_id : "");
  out.to_bank_name = std::string(info->to_bank_name ? info->to_bank_name : "");
  out.user_bank_name = std::string(info->user_bank_name ? info->user_bank_name : "");
  out.user_bank_account = std::string(info->user_bank_account ? info->user_bank_account : "");
  out.user_bank_swift_code = std::string(info->user_bank_swift_code ? info->user_bank_swift_code : "");
  out.user_card_id = std::string(info->user_card_id ? info->user_card_id : "");
  out.ant_user_bank_name = std::string(info->ant_user_bank_name ? info->ant_user_bank_name : "");
  out.modify_fields = std::vector<std::string>(info->modify_fields, info->modify_fields + info->num_modify_fields);
  out.modify_template = std::string(info->modify_template ? info->modify_template : "");
  out.need_modify_field_type = info->need_modify_field_type;
  out.voucher_count = info->voucher_count;
  return out;
}

inline asset::WithdrawalPayeeAddress
convert(const lb_withdrawal_payee_address_t* info)
{
  asset::WithdrawalPayeeAddress out;
  out.address = std::string(info->address ? info->address : "");
  out.building = std::string(info->building ? info->building : "");
  out.street = std::string(info->street ? info->street : "");
  out.city = std::string(info->city ? info->city : "");
  out.state = std::string(info->state ? info->state : "");
  out.country = std::string(info->country ? info->country : "");
  out.postcode = std::string(info->postcode ? info->postcode : "");
  return out;
}

inline asset::WithdrawalProgressSubStep
convert(const lb_withdrawal_progress_sub_step_t* info)
{
  asset::WithdrawalProgressSubStep out;
  out.node = std::string(info->node ? info->node : "");
  out.title = std::string(info->title ? info->title : "");
  out.time = info->time ? std::optional<int64_t>(*info->time) : std::nullopt;
  return out;
}

inline asset::WithdrawalProgressStep
convert(const lb_withdrawal_progress_step_t* info)
{
  asset::WithdrawalProgressStep out;
  out.node = std::string(info->node ? info->node : "");
  out.phase = std::string(info->phase ? info->phase : "");
  out.title = std::string(info->title ? info->title : "");
  out.desc = std::string(info->desc ? info->desc : "");
  out.state = info->state;
  out.time = info->time ? std::optional<int64_t>(*info->time) : std::nullopt;
  out.estimate_time = info->estimate_time ? std::optional<int64_t>(*info->estimate_time) : std::nullopt;
  out.estimate_desc = std::string(info->estimate_desc ? info->estimate_desc : "");
  out.sub_items = convert_asset_list<asset::WithdrawalProgressSubStep>(info->sub_items, info->num_sub_items);
  return out;
}

inline asset::WithdrawalDetail
convert(const lb_withdrawal_detail_t* info)
{
  asset::WithdrawalDetail out;
  out.id = std::string(info->id ? info->id : "");
  out.order_id = std::string(info->order_id ? info->order_id : "");
  out.external_order_no = std::string(info->external_order_no ? info->external_order_no : "");
  out.created_at = info->created_at ? std::optional<int64_t>(*info->created_at) : std::nullopt;
  out.updated_at = info->updated_at ? std::optional<int64_t>(*info->updated_at) : std::nullopt;
  out.currency = std::string(info->currency ? info->currency : "");
  out.amount = info->amount ? std::optional<Decimal>(Decimal(info->amount)) : std::nullopt;
  out.fee = info->fee ? std::optional<Decimal>(Decimal(info->fee)) : std::nullopt;
  out.mmf_fee = info->mmf_fee ? std::optional<Decimal>(Decimal(info->mmf_fee)) : std::nullopt;
  out.settlement = std::string(info->settlement ? info->settlement : "");
  out.state_code = convert(info->state_code);
  out.state_code_raw = info->state_code_raw ? std::optional<int32_t>(*info->state_code_raw) : std::nullopt;
  out.state_description = std::string(info->state_description ? info->state_description : "");
  out.admin_remark = std::string(info->admin_remark ? info->admin_remark : "");
  out.statement_remark = std::string(info->statement_remark ? info->statement_remark : "");
  out.apply_type = info->apply_type;
  out.payment_method = std::string(info->payment_method ? info->payment_method : "");
  out.account_channel = std::string(info->account_channel ? info->account_channel : "");
  out.securities_account = std::string(info->securities_account ? info->securities_account : "");
  out.card_id = std::string(info->card_id ? info->card_id : "");
  out.bank = std::string(info->bank ? info->bank : "");
  out.bank_en = std::string(info->bank_en ? info->bank_en : "");
  out.account = std::string(info->account ? info->account : "");
  out.bank_account_name = std::string(info->bank_account_name ? info->bank_account_name : "");
  out.name = std::string(info->name ? info->name : "");
  out.swift_code = std::string(info->swift_code ? info->swift_code : "");
  out.payee_address = info->payee_address ? std::optional<asset::WithdrawalPayeeAddress>(convert(info->payee_address)) : std::nullopt;
  out.can_edit_address = info->can_edit_address;
  out.can_edit_card = info->can_edit_card;
  out.progress = convert_asset_list<asset::WithdrawalProgressStep>(info->progress, info->num_progress);
  return out;
}


} // namespace convert

} // namespace longbridge
