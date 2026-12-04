#pragma once

#include "async_result.hpp"
#include "callback.hpp"
#include "config.hpp"
#include "types.hpp"
#include <optional>
#include <string>
#include <vector>

typedef struct lb_fundamental_context_t lb_fundamental_context_t;

namespace longbridge {
namespace fundamental {

enum class FinancialReportKind
{
  IncomeStatement = 0,
  BalanceSheet    = 1,
  CashFlow        = 2,
  All             = 3,
};
enum class FinancialReportPeriod
{
  Annual        = 0,
  SemiAnnual    = 1,
  Q1            = 2,
  Q2            = 3,
  Q3            = 4,
  QuarterlyFull = 5,
};
/// Ranking indicator for FundamentalContext::industry_rank.
enum class IndustryRankIndicator
{
  LeadingGainer   = 0,
  TodayTrend      = 1,
  Popularity      = 2,
  MarketCap       = 3,
  Revenue         = 4,
  RevenueGrowth   = 5,
  NetProfit       = 6,
  NetProfitGrowth = 7,
};
/// Sort mode for FundamentalContext::industry_rank.
enum class IndustryRankSortType
{
  /// Rank by the single selected indicator
  Single = 0,
  /// Rank by a composite of several indicators
  Multi  = 1,
};

/// Fundamental data context.
class FundamentalContext
{
private:
  const lb_fundamental_context_t* ctx_;

public:
  FundamentalContext();
  FundamentalContext(const lb_fundamental_context_t* ctx);
  FundamentalContext(const FundamentalContext& ctx);
  FundamentalContext(FundamentalContext&& ctx);
  ~FundamentalContext();
  FundamentalContext& operator=(const FundamentalContext& ctx);

  static FundamentalContext create(const Config& config);

  /// Get financial reports — list_json is a JSON string
  void financial_report(const std::string& symbol, FinancialReportKind kind, std::optional<FinancialReportPeriod> period,
                        AsyncCallback<FundamentalContext, FinancialReports> callback) const;

  /// Get analyst ratings
  void institution_rating(const std::string& symbol,
                          AsyncCallback<FundamentalContext, InstitutionRating> callback) const;

  /// Get historical analyst rating details
  void institution_rating_detail(const std::string& symbol,
                                 AsyncCallback<FundamentalContext, InstitutionRatingDetail> callback) const;

  /// Get dividend history
  void dividend(const std::string& symbol,
                AsyncCallback<FundamentalContext, DividendList> callback) const;

  /// Get detailed dividend information
  void dividend_detail(const std::string& symbol,
                       AsyncCallback<FundamentalContext, DividendList> callback) const;

  /// Get EPS forecasts
  void forecast_eps(const std::string& symbol,
                    AsyncCallback<FundamentalContext, ForecastEps> callback) const;

  /// Get valuation metrics
  void valuation(const std::string& symbol,
                 AsyncCallback<FundamentalContext, ValuationData> callback) const;

  /// Get historical valuation
  void valuation_history(const std::string& symbol,
                         AsyncCallback<FundamentalContext, ValuationHistoryResponse> callback) const;

  /// Get company overview
  void company(const std::string& symbol,
               AsyncCallback<FundamentalContext, CompanyOverview> callback) const;

  /// Get major shareholders
  void shareholder(const std::string& symbol,
                   AsyncCallback<FundamentalContext, ShareholderList> callback) const;

  /// Get fund and ETF holders
  void fund_holder(const std::string& symbol,
                   AsyncCallback<FundamentalContext, FundHolders> callback) const;

  /// Get corporate actions
  void corp_action(const std::string& symbol,
                   AsyncCallback<FundamentalContext, CorpActions> callback) const;

  /// Get investor relations data
  void invest_relation(const std::string& symbol,
                       AsyncCallback<FundamentalContext, InvestRelations> callback) const;

  /// Get operating metrics
  void operating(const std::string& symbol,
                 AsyncCallback<FundamentalContext, OperatingList> callback) const;

  /// Get consensus estimates
  void consensus(const std::string& symbol,
                 AsyncCallback<FundamentalContext, FinancialConsensus> callback) const;

  /// Get industry valuation
  void industry_valuation(const std::string& symbol,
                          AsyncCallback<FundamentalContext, IndustryValuationList> callback) const;

  /// Get industry valuation distribution
  ///
  /// @deprecated the industry valuation distribution API is being taken offline; this will be removed in the next major version.
  [[deprecated("the industry valuation distribution API is being taken offline; this will be removed in the next major version")]]
  void industry_valuation_dist(const std::string& symbol,
                               AsyncCallback<FundamentalContext, IndustryValuationDist> callback) const;

  /// Get executive info
  void executive(const std::string& symbol,
                 AsyncCallback<FundamentalContext, ExecutiveList> callback) const;

  /// Get buyback data
  void buyback(const std::string& symbol,
               AsyncCallback<FundamentalContext, BuybackData> callback) const;

  // TODO: temporarily disabled — endpoint not yet open (/v1/quote/ratings)
  // /// Get stock ratings
  // void ratings(const std::string& symbol,
  //              AsyncCallback<FundamentalContext, StockRatings> callback) const;

  /// Get latest business segment breakdown
  void business_segments(const std::string& symbol,
                          AsyncCallback<FundamentalContext, BusinessSegments> callback) const;

  /// Get historical business segment breakdowns (pass nullptr for report/cate to omit)
  void business_segments_history(const std::string& symbol,
                                  const char* report,
                                  const char* cate,
                                  AsyncCallback<FundamentalContext, BusinessSegmentsHistory> callback) const;

  /// Get historical institutional rating view time-series
  void institution_rating_views(const std::string& symbol,
                                 AsyncCallback<FundamentalContext, InstitutionRatingViews> callback) const;

  /// Get industry rank list for a market (`limit` 0 → server default of 20)
  void industry_rank(Market market,
                     IndustryRankIndicator indicator,
                     IndustryRankSortType sort_type,
                     uint32_t limit,
                     AsyncCallback<FundamentalContext, IndustryRankResponse> callback) const;

  /// Get industry peer chain (pass nullptr for industry_id to omit)
  void industry_peers(const std::string& symbol,
                      const std::string& market,
                      const char* industry_id,
                      AsyncCallback<FundamentalContext, IndustryPeersResponse> callback) const;

  /// Get financial report snapshot (pass nullptr/0 for optional params)
  void financial_report_snapshot(const std::string& symbol,
                                  const char* report,
                                  int32_t fiscal_year,
                                  const char* fiscal_period,
                                  AsyncCallback<FundamentalContext, FinancialReportSnapshot> callback) const;

  /// Get ranked list of top shareholders (raw JSON string)
  void shareholder_top(const std::string& symbol,
                       AsyncCallback<FundamentalContext, std::string> callback) const;

  /// Get holding history and detail for one shareholder (raw JSON string)
  void shareholder_detail(const std::string& symbol,
                          int64_t object_id,
                          AsyncCallback<FundamentalContext, std::string> callback) const;

  /// Get valuation comparison.
  /// Pass nullptr for comparison_symbols to skip peer comparison.
  void valuation_comparison(const std::string& symbol,
                            const std::string& currency,
                            const std::vector<std::string>* comparison_symbols,
                            AsyncCallback<FundamentalContext, ValuationComparisonResponse> callback) const;

  /// Get ETF asset allocation (holdings / regional / asset class / industry)
  void etf_asset_allocation(
    const std::string& symbol,
    AsyncCallback<FundamentalContext, AssetAllocationResponse> callback) const;
};

} // namespace fundamental
} // namespace longbridge
