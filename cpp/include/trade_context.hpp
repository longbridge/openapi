#pragma once

#include "async_result.hpp"
#include "callback.hpp"
#include "config.hpp"
#include "push.hpp"
#include "types.hpp"

typedef struct lb_trade_context_t lb_trade_context_t;

namespace longbridge {
namespace trade {

/// Trade context
class TradeContext
{
private:
  const lb_trade_context_t* ctx_;

public:
  TradeContext();
  TradeContext(const lb_trade_context_t* ctx);
  TradeContext(const TradeContext& ctx);
  TradeContext(TradeContext&& ctx);
  ~TradeContext();

  TradeContext& operator=(const TradeContext& ctx);

  size_t ref_count() const;

  static TradeContext create(const Config& config);

  /// Subscribe
  void subscribe(const std::vector<TopicType>& topics,
                 AsyncCallback<TradeContext, void> callback) const;

  /// Unsubscribe
  void unsubscribe(const std::vector<TopicType>& topics,
                   AsyncCallback<TradeContext, void> callback) const;

  /// Set order changed callback, after receiving the order changed event, it
  /// will call back to this function.
  void set_on_order_changed(
    PushCallback<TradeContext, PushOrderChanged> callback) const;

  /// Get history executions
  ///
  /// `side` may be `Unknown` on Longbridge US accounts.
  void history_executions(
    const std::optional<GetHistoryExecutionsOptions>& opts,
    AsyncCallback<TradeContext, std::vector<Execution>> callback) const;

  /// Get today executions
  void today_executions(
    const std::optional<GetTodayExecutionsOptions>& opts,
    AsyncCallback<TradeContext, std::vector<Execution>> callback) const;

  /// Get all executions
  ///
  /// AP accounts only: US data-center accounts get a region error; use
  /// `history_executions` instead.
  void all_executions(
    const std::optional<GetAllExecutionsOptions>& opts,
    AsyncCallback<TradeContext, AllExecutionsResponse> callback) const;

  /// Get history orders
  void history_orders(
    const std::optional<GetHistoryOrdersOptions>& opts,
    AsyncCallback<TradeContext, std::vector<Order>> callback) const;

  /// Get history orders
  void today_orders(
    const std::optional<GetTodayOrdersOptions>& opts,
    AsyncCallback<TradeContext, std::vector<Order>> callback) const;

  /// Replace order
  void replace_order(const ReplaceOrderOptions& opts,
                     AsyncCallback<TradeContext, void> callback) const;

  /// Submit order
  void submit_order(
    const SubmitOrderOptions& opts,
    AsyncCallback<TradeContext, SubmitOrderResponse> callback) const;

  /// Submit a multi-leg option combination order (such as vertical spreads,
  /// straddles, strangles, collars, etc.). All legs are submitted together as
  /// a single strategy order.
  void submit_multileg(
    const SubmitMultiLegOrderOptions& opts,
    AsyncCallback<TradeContext, SubmitOrderResponse> callback) const;

  /// Cancel order
  void cancel_order(const std::string& order_id,
                    AsyncCallback<TradeContext, void> callback,
                    bool is_attached = false) const;

  /// Get account balance with currency
  ///
  /// AP accounts only: US data-center accounts get a region error.
  void account_balance(
    const std::string& currency,
    AsyncCallback<TradeContext, std::vector<AccountBalance>> callback) const;

  /// Get account balance
  ///
  /// AP accounts only: US data-center accounts get a region error.
  void account_balance(
    AsyncCallback<TradeContext, std::vector<AccountBalance>> callback) const;

  /// Get cash flow
  ///
  /// AP accounts only: US data-center accounts get a region error.
  void account_balance(
    const GetCashFlowOptions& opts,
    AsyncCallback<TradeContext, std::vector<CashFlow>> callback) const;

  /// Get fund positions
  ///
  /// AP accounts only: US data-center accounts have no fund holdings and get a region error. No US equivalent.
  void fund_positions(
    const std::optional<GetFundPositionsOptions>& opts,
    AsyncCallback<TradeContext, FundPositionsResponse> callback) const;

  /// Get stock positions
  ///
  /// AP accounts only: US data-center accounts get a region error.
  void stock_positions(
    const std::optional<GetStockPositionsOptions>& opts,
    AsyncCallback<TradeContext, StockPositionsResponse> callback) const;

  /// Get margin ratio
  ///
  /// AP accounts only: US data-center accounts get a region error. No US equivalent.
  void margin_ratio(const std::string& symbol,
                    AsyncCallback<TradeContext, MarginRatio> callback) const;

  /// Get the risk assessment (suitability questionnaire) result of the current
  /// member
  void risk_assessment(
    AsyncCallback<TradeContext, RiskAssessment> callback) const;

  /// Get order detail
  ///
  /// AP accounts only: US data-center accounts get a region error.
  void order_detail(const std::string& order_id,
                    AsyncCallback<TradeContext, OrderDetail> callback) const;

  /// Get order detail with attached orders
  void order_detail_attached(
    const std::string& order_id,
    AsyncCallback<TradeContext, OrderDetail> callback) const;

  /// Estimating the maximum purchase quantity for Hong Kong and US stocks,
  /// warrants, and options
  void estimate_max_purchase_quantity(
    const EstimateMaxPurchaseQuantityOptions& opts,
    AsyncCallback<TradeContext, EstimateMaxPurchaseQuantityResponse> callback)
    const;

  /// Estimate a multi-leg option combination's maximum tradable quantity and
  /// margin impact before submitting the order
  void estimate_multileg_available_quantity(
    const EstimateMultiLegAvailableQuantityOptions& opts,
    AsyncCallback<TradeContext, EstimateMultiLegAvailableQuantityResponse>
      callback) const;

  /// Set grid order changed callback, after receiving the grid order changed
  /// event, it will call back to this function.
  void set_on_grid_order_changed(
    PushCallback<TradeContext, PushGridOrderChanged> callback) const;
};

} // namespace trade
} // namespace longbridge