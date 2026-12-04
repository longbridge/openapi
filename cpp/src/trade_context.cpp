#include "trade_context.hpp"
#include "convert.hpp"
#include "utils.hpp"
#include <algorithm>
#include <iterator>

namespace longbridge {
namespace trade {

using longbridge::convert::convert;
using longbridge::convert::convert_submit_attached;
using longbridge::convert::convert_replace_attached;

TradeContext::TradeContext()
  : ctx_(nullptr)
{
}

TradeContext::TradeContext(const lb_trade_context_t* ctx)
{

  ctx_ = ctx;
  if (ctx_) {
    lb_trade_context_retain(ctx_);
  }
}

TradeContext::TradeContext(const TradeContext& ctx)
{
  ctx_ = ctx.ctx_;
  if (ctx_) {
    lb_trade_context_retain(ctx_);
  }
}

TradeContext::TradeContext(TradeContext&& ctx)
{
  ctx_ = ctx.ctx_;
  ctx.ctx_ = nullptr;
}

TradeContext::~TradeContext()
{
  if (ctx_) {
    lb_trade_context_release(ctx_);
  }
}

TradeContext&
TradeContext::operator=(const TradeContext& ctx)
{
  ctx_ = ctx.ctx_;
  if (ctx_) {
    lb_trade_context_retain(ctx_);
  }
  return *this;
}

size_t
TradeContext::ref_count() const
{
  return ctx_ ? lb_trade_context_ref_count(ctx_) : 0;
}

TradeContext
TradeContext::create(const Config& config)
{
  auto* ctx_ptr = lb_trade_context_new(config);
  TradeContext ctx(ctx_ptr);
  if (ctx_ptr) {
    lb_trade_context_release(ctx_ptr);
  }
  return ctx;
}

void
TradeContext::subscribe(const std::vector<TopicType>& topics,
                        AsyncCallback<TradeContext, void> callback) const
{
  std::vector<lb_topic_type_t> topics2;
  std::transform(topics.cbegin(),
                 topics.cend(),
                 std::back_inserter(topics2),
                 [](auto topic) { return convert(topic); });

  lb_trade_context_subscribe(
    ctx_,
    topics2.data(),
    topics2.size(),
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, void>(res->userdata);
      (*callback_ptr)(AsyncResult<TradeContext, void>(
        TradeContext((const lb_trade_context_t*)res->ctx),
        Status(res->error),
        nullptr));
    },
    new AsyncCallback<TradeContext, void>(callback));
}

void
TradeContext::unsubscribe(const std::vector<TopicType>& topics,
                          AsyncCallback<TradeContext, void> callback) const
{
  std::vector<lb_topic_type_t> topics2;
  std::transform(topics.cbegin(),
                 topics.cend(),
                 std::back_inserter(topics2),
                 [](auto topic) { return convert(topic); });

  lb_trade_context_unsubscribe(
    ctx_,
    topics2.data(),
    topics2.size(),
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, void>(res->userdata);
      (*callback_ptr)(AsyncResult<TradeContext, void>(
        TradeContext((const lb_trade_context_t*)res->ctx),
        Status(res->error),
        nullptr));
    },
    new AsyncCallback<TradeContext, void>(callback));
}

void
TradeContext::set_on_order_changed(
  PushCallback<TradeContext, PushOrderChanged> callback) const
{
  lb_trade_context_set_on_order_changed(
    ctx_,
    [](auto ctx, auto event, auto userdata) {
      auto callback_ptr =
        callback::get_push_callback<TradeContext, PushOrderChanged>(userdata);
      PushOrderChanged event2 = convert(event);
      (*callback_ptr)(
        PushEvent<TradeContext, PushOrderChanged>(TradeContext(ctx), &event2));
    },
    new PushCallback<TradeContext, PushOrderChanged>(callback),
    [](auto p) { delete (PushCallback<TradeContext, PushOrderChanged>*)p; });
}

void
TradeContext::history_executions(
  const std::optional<GetHistoryExecutionsOptions>& opts,
  AsyncCallback<TradeContext, std::vector<Execution>> callback) const
{
  lb_get_history_executions_options_t opts2 = { nullptr, nullptr, nullptr };

  if (opts) {
    opts2.start_at = opts->start_at ? &opts->start_at.value() : nullptr;
    opts2.end_at = opts->end_at ? &opts->end_at.value() : nullptr;
    opts2.symbol = opts->symbol ? opts->symbol->c_str() : nullptr;
  }

  lb_trade_context_history_executions(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, std::vector<Execution>>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        auto rows = (const lb_execution_t*)res->data;
        std::vector<Execution> rows2;
        std::transform(rows,
                       rows + res->length,
                       std::back_inserter(rows2),
                       [](auto row) { return convert(&row); });

        (*callback_ptr)(AsyncResult<TradeContext, std::vector<Execution>>(
          ctx, std::move(status), &rows2));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, std::vector<Execution>>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, std::vector<Execution>>(callback));
}

void
TradeContext::today_executions(
  const std::optional<GetTodayExecutionsOptions>& opts,
  AsyncCallback<TradeContext, std::vector<Execution>> callback) const
{
  lb_get_today_executions_options_t opts2 = { nullptr, nullptr };

  if (opts) {
    opts2.symbol = opts->symbol ? opts->symbol->c_str() : nullptr;
    opts2.order_id = opts->order_id ? opts->order_id->c_str() : nullptr;
  }

  lb_trade_context_today_executions(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, std::vector<Execution>>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        auto rows = (const lb_execution_t*)res->data;
        std::vector<Execution> rows2;
        std::transform(rows,
                       rows + res->length,
                       std::back_inserter(rows2),
                       [](auto row) { return convert(&row); });

        (*callback_ptr)(AsyncResult<TradeContext, std::vector<Execution>>(
          ctx, std::move(status), &rows2));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, std::vector<Execution>>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, std::vector<Execution>>(callback));
}

/// Get all executions
void
TradeContext::all_executions(
  const std::optional<GetAllExecutionsOptions>& opts,
  AsyncCallback<TradeContext, AllExecutionsResponse> callback) const
{
  lb_get_all_executions_options_t opts2 = { nullptr, nullptr, nullptr, nullptr, nullptr };

  if (opts) {
    opts2.symbol = opts->symbol ? opts->symbol->c_str() : nullptr;
    opts2.order_id = opts->order_id ? opts->order_id->c_str() : nullptr;
    opts2.start_at = opts->start_at ? (const int64_t*)&opts->start_at.value() : nullptr;
    opts2.end_at = opts->end_at ? (const int64_t*)&opts->end_at.value() : nullptr;
    opts2.page = opts->page ? &opts->page.value() : nullptr;
  }

  lb_trade_context_all_executions(
    ctx_,
    (const lb_get_all_executions_options_t*)&opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, AllExecutionsResponse>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        AllExecutionsResponse resp =
          convert((const lb_all_executions_response_t*)res->data);
        (*callback_ptr)(AsyncResult<TradeContext, AllExecutionsResponse>(
          ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, AllExecutionsResponse>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, AllExecutionsResponse>(callback));
}

/// Get history orders
void
TradeContext::history_orders(
  const std::optional<GetHistoryOrdersOptions>& opts,
  AsyncCallback<TradeContext, std::vector<Order>> callback) const
{
  lb_get_history_orders_options_t opts2 = {
    nullptr, nullptr, 0, nullptr, nullptr, nullptr, nullptr,
  };
  std::vector<lb_order_status_t> order_status;
  lb_order_side_t side;
  lb_market_t market;

  if (opts) {
    opts2.symbol = opts->symbol ? opts->symbol->c_str() : nullptr;

    if (opts->status) {
      std::transform(opts->status->cbegin(),
                     opts->status->cend(),
                     std::back_inserter(order_status),
                     [](auto status) { return convert(status); });
      if (order_status.size() > 0) {
        opts2.status = order_status.data();
        opts2.num_status = order_status.size();
      }
    }

    if (opts->side) {
      side = convert(*(opts->side));
      opts2.side = &side;
    }

    if (opts->market) {
      market = convert(*(opts->market));
      opts2.market = &market;
    }

    opts2.start_at = opts->start_at ? &opts->start_at.value() : nullptr;
    opts2.end_at = opts->end_at ? &opts->end_at.value() : nullptr;
  }

  lb_trade_context_history_orders(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, std::vector<Order>>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        auto rows = (const lb_order_t*)res->data;
        std::vector<Order> rows2;
        std::transform(rows,
                       rows + res->length,
                       std::back_inserter(rows2),
                       [](auto row) { return convert(&row); });

        (*callback_ptr)(AsyncResult<TradeContext, std::vector<Order>>(
          ctx, std::move(status), &rows2));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, std::vector<Order>>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, std::vector<Order>>(callback));
}

void
TradeContext::today_orders(
  const std::optional<GetTodayOrdersOptions>& opts,
  AsyncCallback<TradeContext, std::vector<Order>> callback) const
{
  lb_get_today_orders_options_t opts2 = {
    nullptr, nullptr, 0, nullptr, nullptr, nullptr, nullptr,
  };
  std::vector<lb_order_status_t> order_status;
  lb_order_side_t side;
  lb_market_t market;

  if (opts) {
    opts2.symbol = opts->symbol ? opts->symbol->c_str() : nullptr;

    if (opts->status) {
      std::transform(opts->status->cbegin(),
                     opts->status->cend(),
                     std::back_inserter(order_status),
                     [](auto status) { return convert(status); });
      if (order_status.size() > 0) {
        opts2.status = order_status.data();
        opts2.num_status = order_status.size();
      }
    }

    if (opts->side) {
      side = convert(*(opts->side));
      opts2.side = &side;
    }

    if (opts->market) {
      market = convert(*(opts->market));
      opts2.market = &market;
    }

    opts2.order_id = opts->order_id ? opts->order_id->c_str() : nullptr;
    opts2.is_attached = opts->is_attached ? &opts->is_attached.value() : nullptr;
  }

  lb_trade_context_today_orders(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, std::vector<Order>>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        auto rows = (const lb_order_t*)res->data;
        std::vector<Order> rows2;
        std::transform(rows,
                       rows + res->length,
                       std::back_inserter(rows2),
                       [](auto row) { return convert(&row); });

        (*callback_ptr)(AsyncResult<TradeContext, std::vector<Order>>(
          ctx, std::move(status), &rows2));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, std::vector<Order>>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, std::vector<Order>>(callback));
}

void
TradeContext::replace_order(const ReplaceOrderOptions& opts,
                            AsyncCallback<TradeContext, void> callback) const
{
  lb_replace_order_options_t opts2 = {
    opts.order_id.c_str(),
    opts.quantity,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    false,
  };
  longbridge::convert::CReplaceAttachedParamsStorage attached_params_storage;

  opts2.price = opts.price ? (const lb_decimal_t*)opts.price.value() : nullptr;
  opts2.trigger_price = opts.trigger_price
                          ? (const lb_decimal_t*)opts.trigger_price.value()
                          : nullptr;
  opts2.limit_offset = opts.limit_offset
                         ? (const lb_decimal_t*)opts.limit_offset.value()
                         : nullptr;
  opts2.trailing_amount = opts.trailing_amount
                            ? (const lb_decimal_t*)opts.trailing_amount.value()
                            : nullptr;
  opts2.trailing_percent =
    opts.trailing_percent ? (const lb_decimal_t*)opts.trailing_percent.value()
                          : nullptr;
  opts2.limit_depth_level =
    opts.limit_depth_level ? &opts.limit_depth_level.value() : nullptr;
  opts2.trigger_count =
    opts.trigger_count ? &opts.trigger_count.value() : nullptr;
  opts2.monitor_price = opts.monitor_price
                          ? (const lb_decimal_t*)opts.monitor_price.value()
                          : nullptr;
  opts2.remark = opts.remark ? opts.remark->c_str() : nullptr;
  if (opts.attached_params) {
    attached_params_storage = convert_replace_attached(*opts.attached_params);
    opts2.attached_params = &attached_params_storage.params;
  }
  opts2.delayed_until =
    opts.delayed_until ? &opts.delayed_until.value() : nullptr;
  opts2.clear_delayed_until = opts.clear_delayed_until;

  lb_trade_context_replace_order(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, void>(res->userdata);
      (*callback_ptr)(AsyncResult<TradeContext, void>(
        TradeContext((const lb_trade_context_t*)res->ctx),
        Status(res->error),
        nullptr));
    },
    new AsyncCallback<TradeContext, void>(callback));
}

void
TradeContext::submit_order(
  const SubmitOrderOptions& opts,
  AsyncCallback<TradeContext, SubmitOrderResponse> callback) const
{
  lb_submit_order_options_t opts2 = {
    opts.symbol.c_str(),
    convert(opts.order_type),
    convert(opts.side),
    opts.submitted_quantity,
    convert(opts.time_in_force),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    opts.remark ? opts.remark->c_str() : nullptr,
    nullptr,
    nullptr,
    nullptr,
  };
  lb_date_t expire_date;
  lb_outside_rth_t outside_rth;
  longbridge::convert::CSubmitAttachedParamsStorage attached_params_storage;

  if (opts.submitted_price) {
    opts2.submitted_price = (const lb_decimal_t*)opts.submitted_price.value();
  }
  if (opts.trigger_price) {
    opts2.trigger_price = (const lb_decimal_t*)opts.trigger_price.value();
  }
  if (opts.limit_offset) {
    opts2.limit_offset = (const lb_decimal_t*)opts.limit_offset.value();
  }
  if (opts.trailing_amount) {
    opts2.trailing_amount = (const lb_decimal_t*)opts.trailing_amount.value();
  }
  if (opts.trailing_percent) {
    opts2.trailing_percent = (const lb_decimal_t*)opts.trailing_percent.value();
  }
  if (opts.expire_date) {
    expire_date = convert(&opts.expire_date.value());
    opts2.expire_date = &expire_date;
  }
  if (opts.limit_depth_level) {
    opts2.limit_depth_level = &opts.limit_depth_level.value();
  }
  if (opts.trigger_count) {
    opts2.trigger_count = &opts.trigger_count.value();
  }
  if (opts.monitor_price) {
    opts2.monitor_price = (const lb_decimal_t*)opts.monitor_price.value();
  }
  if (opts.outside_rth) {
    outside_rth = convert(*opts.outside_rth);
    opts2.outside_rth = &outside_rth;
  }
  if (opts.client_request_id) {
    opts2.client_request_id = opts.client_request_id->c_str();
  }
  if (opts.attached_params) {
    attached_params_storage = convert_submit_attached(*opts.attached_params);
    opts2.attached_params = &attached_params_storage.params;
  }
  if (opts.delayed_until) {
    opts2.delayed_until = &opts.delayed_until.value();
  }

  lb_trade_context_submit_order(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, SubmitOrderResponse>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        SubmitOrderResponse resp =
          convert((const lb_submit_order_response_t*)res->data);
        (*callback_ptr)(AsyncResult<TradeContext, SubmitOrderResponse>(
          ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, SubmitOrderResponse>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, SubmitOrderResponse>(callback));
}

void
TradeContext::submit_multileg(
  const SubmitMultiLegOrderOptions& opts,
  AsyncCallback<TradeContext, SubmitOrderResponse> callback) const
{
  std::vector<CSubmitMultiLegOrderLeg> legs;
  legs.reserve(opts.legs.size());
  for (const auto& leg : opts.legs) {
    legs.push_back(CSubmitMultiLegOrderLeg{
      leg.symbol.c_str(),
      (const lb_decimal_t*)leg.ratio_quantity,
    });
  }

  CSubmitMultiLegOrderOptions opts2 = {
    convert(opts.side),
    convert(opts.order_type),
    (const lb_decimal_t*)opts.submitted_quantity,
    convert(opts.strategy),
    legs.data(),
    legs.size(),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
  };

  if (opts.submitted_price) {
    opts2.submitted_price = (const lb_decimal_t*)opts.submitted_price.value();
  }
  if (opts.remark) {
    opts2.remark = opts.remark->c_str();
  }
  if (opts.client_request_id) {
    opts2.client_request_id = opts.client_request_id->c_str();
  }
  if (opts.delayed_until) {
    opts2.delayed_until = &opts.delayed_until.value();
  }

  lb_trade_context_submit_multileg(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, SubmitOrderResponse>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        SubmitOrderResponse resp =
          convert((const lb_submit_order_response_t*)res->data);
        (*callback_ptr)(AsyncResult<TradeContext, SubmitOrderResponse>(
          ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, SubmitOrderResponse>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, SubmitOrderResponse>(callback));
}

void
TradeContext::cancel_order(const std::string& order_id,
                           AsyncCallback<TradeContext, void> callback,
                           bool is_attached) const
{
  auto trampoline = [](auto res) {
    auto callback_ptr =
      callback::get_async_callback<TradeContext, void>(res->userdata);
    (*callback_ptr)(AsyncResult<TradeContext, void>(
      TradeContext((const lb_trade_context_t*)res->ctx),
      Status(res->error),
      nullptr));
  };
  auto* userdata = new AsyncCallback<TradeContext, void>(callback);
  if (is_attached) {
    lb_trade_context_cancel_order_attached(
      ctx_, order_id.c_str(), trampoline, userdata);
  } else {
    lb_trade_context_cancel_order(ctx_, order_id.c_str(), trampoline, userdata);
  }
}

void
TradeContext::account_balance(
  const std::string& currency,
  AsyncCallback<TradeContext, std::vector<AccountBalance>> callback) const
{
  lb_trade_context_account_balance(
    ctx_,
    currency.c_str(),
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, std::vector<AccountBalance>>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        auto rows = (const lb_account_balance_t*)res->data;
        std::vector<AccountBalance> rows2;
        std::transform(rows,
                       rows + res->length,
                       std::back_inserter(rows2),
                       [](auto row) { return convert(&row); });

        (*callback_ptr)(AsyncResult<TradeContext, std::vector<AccountBalance>>(
          ctx, std::move(status), &rows2));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, std::vector<AccountBalance>>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, std::vector<AccountBalance>>(callback));
}

void
TradeContext::account_balance(
  AsyncCallback<TradeContext, std::vector<AccountBalance>> callback) const
{
  lb_trade_context_account_balance(
    ctx_,
    nullptr,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, std::vector<AccountBalance>>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        auto rows = (const lb_account_balance_t*)res->data;
        std::vector<AccountBalance> rows2;
        std::transform(rows,
                       rows + res->length,
                       std::back_inserter(rows2),
                       [](auto row) { return convert(&row); });

        (*callback_ptr)(AsyncResult<TradeContext, std::vector<AccountBalance>>(
          ctx, std::move(status), &rows2));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, std::vector<AccountBalance>>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, std::vector<AccountBalance>>(callback));
}

void
TradeContext::account_balance(
  const GetCashFlowOptions& opts,
  AsyncCallback<TradeContext, std::vector<CashFlow>> callback) const
{
  lb_get_cash_flow_options_t opts2 = {
    opts.start_at, opts.end_at, nullptr, nullptr, nullptr, nullptr,
  };
  lb_balance_type_t balance_type;

  if (opts.business_type) {
    balance_type = convert(*opts.business_type);
    opts2.business_type = &balance_type;
  }
  if (opts.symbol) {
    opts2.symbol = opts.symbol->c_str();
  }
  if (opts.page) {
    opts2.page = &opts.page.value();
  }
  if (opts.size) {
    opts2.size = &opts.size.value();
  }

  lb_trade_context_cash_flow(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, std::vector<CashFlow>>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        auto rows = (const lb_cash_flow_t*)res->data;
        std::vector<CashFlow> rows2;
        std::transform(rows,
                       rows + res->length,
                       std::back_inserter(rows2),
                       [](auto row) { return convert(&row); });

        (*callback_ptr)(AsyncResult<TradeContext, std::vector<CashFlow>>(
          ctx, std::move(status), &rows2));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, std::vector<CashFlow>>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, std::vector<CashFlow>>(callback));
}

void
TradeContext::fund_positions(
  const std::optional<GetFundPositionsOptions>& opts,
  AsyncCallback<TradeContext, FundPositionsResponse> callback) const
{
  lb_get_fund_positions_options_t opts2 = { nullptr, 0 };
  std::vector<const char*> symbols;

  if (opts) {
    if (opts->symbols) {
      symbols = utils::get_cstring_vector(opts->symbols.value());
      opts2.symbols = symbols.data();
      opts2.num_symbols = symbols.size();
    }
  }

  lb_trade_context_fund_positions(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, FundPositionsResponse>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        FundPositionsResponse resp =
          convert((const lb_fund_position_response_t*)res->data);
        (*callback_ptr)(AsyncResult<TradeContext, FundPositionsResponse>(
          ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, FundPositionsResponse>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, FundPositionsResponse>(callback));
}

void
TradeContext::stock_positions(
  const std::optional<GetStockPositionsOptions>& opts,
  AsyncCallback<TradeContext, StockPositionsResponse> callback) const
{
  lb_get_stock_positions_options_t opts2 = { nullptr, 0 };
  std::vector<const char*> symbols;

  if (opts) {
    if (opts->symbols) {
      symbols = utils::get_cstring_vector(opts->symbols.value());
      opts2.symbols = symbols.data();
      opts2.num_symbols = symbols.size();
    }
  }

  lb_trade_context_stock_positions(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, StockPositionsResponse>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        StockPositionsResponse resp =
          convert((const lb_stock_position_response_t*)res->data);
        (*callback_ptr)(AsyncResult<TradeContext, StockPositionsResponse>(
          ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, StockPositionsResponse>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, StockPositionsResponse>(callback));
}

void
TradeContext::margin_ratio(
  const std::string& symbol,
  AsyncCallback<TradeContext, MarginRatio> callback) const
{
  lb_trade_context_margin_ratio(
    ctx_,
    symbol.c_str(),
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, MarginRatio>(res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        MarginRatio resp = convert((const lb_margin_ratio_t*)res->data);
        (*callback_ptr)(AsyncResult<TradeContext, MarginRatio>(
          ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, MarginRatio>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, MarginRatio>(callback));
}

void
TradeContext::risk_assessment(
  AsyncCallback<TradeContext, RiskAssessment> callback) const
{
  lb_trade_context_risk_assessment(
    ctx_,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, RiskAssessment>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        RiskAssessment resp = convert((const lb_risk_assessment_t*)res->data);
        (*callback_ptr)(AsyncResult<TradeContext, RiskAssessment>(
          ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, RiskAssessment>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, RiskAssessment>(callback));
}

void
TradeContext::order_detail(
  const std::string& order_id,
  AsyncCallback<TradeContext, OrderDetail> callback) const
{
  lb_trade_context_order_detail(
    ctx_,
    order_id.c_str(),
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, OrderDetail>(res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        OrderDetail resp = convert((const lb_order_detail_t*)res->data);
        (*callback_ptr)(AsyncResult<TradeContext, OrderDetail>(
          ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, OrderDetail>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, OrderDetail>(callback));
}

void
TradeContext::order_detail_attached(
  const std::string& order_id,
  AsyncCallback<TradeContext, OrderDetail> callback) const
{
  lb_trade_context_order_detail_attached(
    ctx_,
    order_id.c_str(),
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext, OrderDetail>(res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        OrderDetail resp = convert((const lb_order_detail_t*)res->data);
        (*callback_ptr)(AsyncResult<TradeContext, OrderDetail>(
          ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(AsyncResult<TradeContext, OrderDetail>(
          ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, OrderDetail>(callback));
}

void
TradeContext::estimate_max_purchase_quantity(
  const EstimateMaxPurchaseQuantityOptions& opts,
  AsyncCallback<TradeContext, EstimateMaxPurchaseQuantityResponse> callback)
  const
{
  lb_estimate_max_purchase_quantity_options_t opts2 = {
    opts.symbol.c_str(),
    convert(opts.order_type),
    opts.price ? (const lb_decimal_t*)opts.price.value() : nullptr,
    convert(opts.side),
    opts.currency ? opts.currency->c_str() : nullptr,
    opts.order_id ? opts.order_id->c_str() : nullptr,
    opts.fractional_shares,
  };

  lb_trade_context_estimate_max_purchase_quantity(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr =
        callback::get_async_callback<TradeContext,
                                     EstimateMaxPurchaseQuantityResponse>(
          res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        auto res_data =
          (const lb_estimate_max_purchase_quantity_response_t*)res->data;
        EstimateMaxPurchaseQuantityResponse resp = {
          res_data->cash_max_qty,
          res_data->margin_max_qty,
        };
        (*callback_ptr)(
          AsyncResult<TradeContext, EstimateMaxPurchaseQuantityResponse>(
            ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(
          AsyncResult<TradeContext, EstimateMaxPurchaseQuantityResponse>(
            ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, EstimateMaxPurchaseQuantityResponse>(
      callback));
}

void
TradeContext::estimate_multileg_available_quantity(
  const EstimateMultiLegAvailableQuantityOptions& opts,
  AsyncCallback<TradeContext, EstimateMultiLegAvailableQuantityResponse>
    callback) const
{
  // `leg_sides` holds the converted optional leg sides so each leg's `side`
  // pointer stays valid for the duration of the call; reserve to the final
  // size up front so no push_back reallocates and invalidates a pointer.
  std::vector<lb_order_side_t> leg_sides;
  leg_sides.reserve(opts.legs.size());
  std::vector<lb_estimate_multileg_order_leg_t> legs;
  legs.reserve(opts.legs.size());
  for (const auto& leg : opts.legs) {
    const lb_order_side_t* side_ptr = nullptr;
    if (leg.side) {
      leg_sides.push_back(convert(leg.side.value()));
      side_ptr = &leg_sides.back();
    }
    legs.push_back(
      lb_estimate_multileg_order_leg_t{ leg.symbol.c_str(), side_ptr });
  }

  lb_estimate_multileg_available_quantity_options_t opts2 = {
    convert(opts.side),
    convert(opts.order_type),
    (const lb_decimal_t*)opts.submitted_quantity,
    convert(opts.strategy),
    legs.data(),
    legs.size(),
    opts.submitted_price ? (const lb_decimal_t*)opts.submitted_price.value()
                         : nullptr,
  };

  lb_trade_context_estimate_multileg_available_quantity(
    ctx_,
    &opts2,
    [](auto res) {
      auto callback_ptr = callback::get_async_callback<
        TradeContext,
        EstimateMultiLegAvailableQuantityResponse>(res->userdata);
      TradeContext ctx((const lb_trade_context_t*)res->ctx);
      Status status(res->error);

      if (status) {
        auto res_data =
          (const lb_estimate_multileg_available_quantity_response_t*)res->data;
        EstimateMultiLegAvailableQuantityResponse resp = {
          res_data->max_open_qty,
          res_data->unit_margin,
          res_data->initial_margin_change,
          res_data->maintenance_margin_change,
        };
        (*callback_ptr)(
          AsyncResult<TradeContext, EstimateMultiLegAvailableQuantityResponse>(
            ctx, std::move(status), &resp));
      } else {
        (*callback_ptr)(
          AsyncResult<TradeContext, EstimateMultiLegAvailableQuantityResponse>(
            ctx, std::move(status), nullptr));
      }
    },
    new AsyncCallback<TradeContext, EstimateMultiLegAvailableQuantityResponse>(
      callback));
}

void
TradeContext::set_on_grid_order_changed(
  PushCallback<TradeContext, PushGridOrderChanged> callback) const
{
  lb_trade_context_set_on_grid_order_changed(
    ctx_,
    [](auto ctx, auto event, auto userdata) {
      auto callback_ptr =
        callback::get_push_callback<TradeContext, PushGridOrderChanged>(
          userdata);
      PushGridOrderChanged event2 = convert(event);
      (*callback_ptr)(PushEvent<TradeContext, PushGridOrderChanged>(
        TradeContext(ctx), &event2));
    },
    new PushCallback<TradeContext, PushGridOrderChanged>(callback),
    [](auto p) {
      delete (PushCallback<TradeContext, PushGridOrderChanged>*)p;
    });
}

} // namespace trade
} // namespace longbridge
