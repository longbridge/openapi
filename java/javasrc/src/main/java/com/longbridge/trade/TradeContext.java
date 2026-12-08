package com.longbridge.trade;

import java.util.concurrent.CompletableFuture;

import com.longbridge.*;

/**
 * Trade context
 */
public class TradeContext implements AutoCloseable {
    private long raw;

    private long raw() {
        long r = this.raw;
        if (r == 0) {
            throw new IllegalStateException(
                    getClass().getSimpleName() + " has already been closed");
        }
        return r;
    }

    /**
     * Create a TradeContext object
     *
     * @param config Config object
     * @return A TradeContext object
     */
    public static TradeContext create(Config config) {
        TradeContext ctx = new TradeContext();
        synchronized (config) { ctx.raw = SdkNative.newTradeContext(config.getRaw()); }
        return ctx;
    }

    @Override
    public synchronized void close() throws Exception {
        long h = this.raw;
        if (h != 0) {
            this.raw = 0;
            SdkNative.freeTradeContext(h);
        }
    }

    /**
     * Set order changed event callback, after receiving the order changed event, it
     * will call back to this handler.
     * 
     * @param handler A order changed handler
     */
    public synchronized void setOnOrderChange(OrderChangedHandler handler) {
        SdkNative.tradeContextSetOnOrderChanged(raw(), handler);
    }

    /**
     * Subscribe
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * import java.math.BigDecimal;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             ctx.setOnOrderChange((order_changed) -> {
     *                 System.out.println(order_changed);
     *             });
     *             ctx.subscribe(new TopicType[] { TopicType.Private }).get();
     * 
     *             SubmitOrderOptions opts = new SubmitOrderOptions("700.HK",
     *                     OrderType.LO,
     *                     OrderSide.Buy,
     *                     new BigDecimal(200),
     *                     TimeInForceType.Day).setSubmittedPrice(new BigDecimal(50));
     *             SubmitOrderResponse resp = ctx.submitOrder(opts).get();
     *             System.out.println(resp);
     *             Thread.sleep(3000);
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param topics Topics
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<Void> subscribe(TopicType[] topics) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextSubscribe(raw(), topics, callback);
        });
    }

    /**
     * Unsubscribe
     * 
     * @param topics Topics
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<Void> unsubscribe(TopicType[] topics) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextUnsubscribe(raw(), topics, callback);
        });
    }

    /**
     * Get history executions
     * <p>
     * {@code side} may be {@code Unknown} on Longbridge US accounts.
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * import java.time.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             GetHistoryExecutionsOptions opts = new GetHistoryExecutionsOptions().setSymbol("700.HK")
     *                     .setStartAt(OffsetDateTime.of(2022, 5, 9, 0, 0, 0, 0, ZoneOffset.UTC))
     *                     .setEndAt(OffsetDateTime.of(2022, 5, 12, 0, 0, 0, 0, ZoneOffset.UTC));
     *             Execution[] resp = ctx.getHistoryExecutions(opts).get();
     *             for (Execution obj : resp) {
     *                 System.out.println(obj);
     *             }
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param opts Options for this request
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<Execution[]> getHistoryExecutions(GetHistoryExecutionsOptions opts)
            throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextHistoryExecutions(raw(), opts, callback);
        });
    }

    /**
     * Get today executions
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             GetTodayExecutionsOptions opts = new GetTodayExecutionsOptions().setSymbol("700.HK");
     *             Execution[] resp = ctx.getTodayExecutions(opts).get();
     *             for (Execution obj : resp) {
     *                 System.out.println(obj);
     *             }
     *         }
     *     }
     * }
     * 
     * }
     * </pre>
     * 
     * @param opts Options for this request
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<Execution[]> getTodayExecutions(GetTodayExecutionsOptions opts) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextTodayExecutions(raw(), opts, callback);
        });
    }

    /**
     * Get all executions
     * <p>
     * AP accounts only: US data-center accounts get a region error; use
     * {@link #getHistoryExecutions} instead.
     *
     * @param opts Options for this request
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<AllExecutionsResponse> getAllExecutions(GetAllExecutionsOptions opts)
            throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextAllExecutions(raw(), opts, callback);
        });
    }

    /**
     * Get history orders
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * import java.time.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             GetHistoryOrdersOptions opts = new GetHistoryOrdersOptions().setSymbol("700.HK")
     *                     .setStatus(new OrderStatus[] { OrderStatus.Filled, OrderStatus.New })
     *                     .setSide(OrderSide.Buy)
     *                     .setMarket(Market.HK)
     *                     .setStartAt(OffsetDateTime.of(2022, 5, 9, 0, 0, 0, 0, ZoneOffset.UTC))
     *                     .setStartAt(OffsetDateTime.of(2022, 5, 12, 0, 0, 0, 0, ZoneOffset.UTC));
     *             Order[] resp = ctx.getHistoryOrders(opts).get();
     *             for (Order obj : resp) {
     *                 System.out.println(obj);
     *             }
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param opts Options for this request
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<Order[]> getHistoryOrders(GetHistoryOrdersOptions opts) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextHistoryOrders(raw(), opts, callback);
        });
    }

    /**
     * Get today orders
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             GetTodayOrdersOptions opts = new GetTodayOrdersOptions().setSymbol("700.HK")
     *                     .setStatus(new OrderStatus[] { OrderStatus.Filled, OrderStatus.New })
     *                     .setSide(OrderSide.Buy)
     *                     .setMarket(Market.HK);
     *             Order[] resp = ctx.getTodayOrders(opts).get();
     *             for (Order obj : resp) {
     *                 System.out.println(obj);
     *             }
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param opts Options for this request
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<Order[]> getTodayOrders(GetTodayOrdersOptions opts) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextTodayOrders(raw(), opts, callback);
        });
    }

    /**
     * Replace order
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * import java.math.BigDecimal;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             ReplaceOrderOptions opts = new ReplaceOrderOptions("709043056541253632", new BigDecimal(100))
     *                     .setPrice(new BigDecimal(300));
     *             ctx.replaceOrder(opts).get();
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param opts Options for this request, not null
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<Void> replaceOrder(ReplaceOrderOptions opts) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextReplaceOrder(raw(), opts, callback);
        });
    }

    /**
     * Submit order
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * import java.math.BigDecimal;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             SubmitOrderOptions opts = new SubmitOrderOptions(
     *                     "700.HK",
     *                     OrderType.LO,
     *                     OrderSide.Buy,
     *                     new BigDecimal(200),
     *                     TimeInForceType.Day).setSubmittedPrice(new BigDecimal(50));
     *             SubmitOrderResponse resp = ctx.submitOrder(opts).get();
     *             System.out.println(resp);
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param opts Options for this request, not null
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<SubmitOrderResponse> submitOrder(SubmitOrderOptions opts) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextSubmitOrder(raw(), opts, callback);
        });
    }

    /**
     * Submit a multi-leg option combination order (such as vertical spreads,
     * straddles, strangles, collars, etc.). All legs are submitted together as
     * a single strategy order.
     *
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * import java.math.BigDecimal;
     *
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             SubmitMultiLegOrderOptions opts = new SubmitMultiLegOrderOptions(
     *                     OrderSide.Buy,
     *                     OrderType.LO,
     *                     new BigDecimal(1),
     *                     MultiLegStrategy.VerticalCallSpread,
     *                     new SubmitMultiLegOrderLeg[] {
     *                             new SubmitMultiLegOrderLeg("QQQ260731C764000.US", new BigDecimal(1)),
     *                             new SubmitMultiLegOrderLeg("QQQ260731C767000.US", new BigDecimal(1)),
     *                     }).setSubmittedPrice(new BigDecimal("1.5"));
     *             SubmitOrderResponse resp = ctx.submitMultileg(opts).get();
     *             System.out.println(resp);
     *         }
     *     }
     * }
     * }
     * </pre>
     *
     * @param opts Options for this request, not null
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<SubmitOrderResponse> submitMultileg(SubmitMultiLegOrderOptions opts) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextSubmitMultileg(raw(), opts, callback);
        });
    }

    /**
     * Cancel order
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             ctx.cancelOrder("709043056541253632").get();
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param orderId Order ID
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<Void> cancelOrder(String orderId) throws OpenApiException {
        return cancelOrder(orderId, false);
    }

    /**
     * Cancel order
     *
     * @param orderId    Order ID
     * @param isAttached When set together with orderId, indicates that orderId is
     *                   an attached sub-order ID. The server will look up using
     *                   the attached order ID instead of treating it as a regular
     *                   order ID.
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<Void> cancelOrder(String orderId, boolean isAttached) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            if (isAttached) {
                SdkNative.tradeContextCancelOrderAttached(raw(), orderId, callback);
            } else {
                SdkNative.tradeContextCancelOrder(raw(), orderId, callback);
            }
        });
    }

    /**
     * Get account balance with currency
     * <p>
     * AP accounts only: US data-center accounts get a region error.
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             AccountBalance[] resp = ctx.getAccountBalance("HKD").get();
     *             for (AccountBalance obj : resp) {
     *                 System.out.println(obj);
     *             }
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param currency Currency
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<AccountBalance[]> getAccountBalance(String currency) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextAccountBalance(raw(), currency, callback);
        });
    }

    /**
     * Get account balance
     * <p>
     * AP accounts only: US data-center accounts get a region error.
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             AccountBalance[] resp = ctx.getAccountBalance().get();
     *             for (AccountBalance obj : resp) {
     *                 System.out.println(obj);
     *             }
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<AccountBalance[]> getAccountBalance() throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextAccountBalance(raw(), null, callback);
        });
    }

    /**
     * Get cash flow
     * <p>
     * AP accounts only: US data-center accounts get a region error.
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * import java.time.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             GetCashFlowOptions opts = new GetCashFlowOptions(
     *                     OffsetDateTime.of(2022, 5, 9, 0, 0, 0, 0, ZoneOffset.UTC),
     *                     OffsetDateTime.of(2022, 5, 12, 0, 0, 0, 0, ZoneOffset.UTC));
     *             CashFlow[] resp = ctx.getCashFlow(opts).get();
     *             for (CashFlow obj : resp) {
     *                 System.out.println(obj);
     *             }
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param opts Options for this request, not null
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<CashFlow[]> getCashFlow(GetCashFlowOptions opts) throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextCashFlow(raw(), opts, callback);
        });
    }

    /**
     * Get fund positions
     * <p>
     * AP accounts only: US data-center accounts have no fund holdings and get a region error. No US equivalent.
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             FundPositionsResponse resp = ctx.getFundPositions(null).get();
     *             System.out.println(resp);
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param opts Options for this request
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<FundPositionsResponse> getFundPositions(GetFundPositionsOptions opts)
            throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextFundPositions(raw(), opts, callback);
        });
    }

    /**
     * Get stock positions
     * <p>
     * AP accounts only: US data-center accounts get a region error.
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             StockPositionsResponse resp = ctx.getStockPositions(null).get();
     *             System.out.println(resp);
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param opts Options for this request
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<StockPositionsResponse> getStockPositions(GetStockPositionsOptions opts)
            throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextStockPositions(raw(), opts, callback);
        });
    }

    /**
     * Get margin ratio
     * <p>
     * AP accounts only: US data-center accounts get a region error. No US equivalent.
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             StockPositionsResponse resp = ctx.getMarginRatio("700.HK").get();
     *             System.out.println(resp);
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param symbol Security symbol
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<MarginRatio> getMarginRatio(String symbol)
            throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextMarginRatio(raw(), symbol, callback);
        });
    }

    /**
     * Get the risk assessment (suitability questionnaire) result of the current
     * member
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             RiskAssessment resp = ctx.getRiskAssessment().get();
     *             System.out.println(resp);
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<RiskAssessment> getRiskAssessment()
            throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextRiskAssessment(raw(), callback);
        });
    }

    /**
     * Get order detail
     * <p>
     * AP accounts only: US data-center accounts get a region error.
     * 
     * <pre>
     * {@code
     * import com.longbridge.*;
     * import com.longbridge.trade.*;
     * 
     * class Main {
     *     public static void main(String[] args) throws Exception {
     *         OAuth oauth = new OAuthBuilder("your-client-id")
     *             .build(url -> System.out.println("Visit: " + url)).get();
     *         try (Config config = Config.fromOAuth(oauth); TradeContext ctx = TradeContext.create(config)) {
     *             OrderDetail detail = ctx.getOrderDetail("701276261045858304").get();
     *             System.out.println(resp);
     *         }
     *     }
     * }
     * }
     * </pre>
     * 
     * @param orderId Order id
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<OrderDetail> getOrderDetail(String orderId)
            throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextOrderDetail(raw(), orderId, callback);
        });
    }

    /**
     * Get order detail for an attached order
     *
     * @param orderId Attached order ID
     * @return A Future representing the result
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<OrderDetail> getOrderDetailAttached(String orderId)
            throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextOrderDetailAttached(raw(), orderId, callback);
        });
    }

    /**
     * Estimating the maximum purchase quantity for Hong Kong and US stocks,
     * warrants, and options
     * 
     * @param opts Options for this request
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<EstimateMaxPurchaseQuantityResponse> getEstimateMaxPurchaseQuantity(
            EstimateMaxPurchaseQuantityOptions opts)
            throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextEstimateMaxPurchaseQuantity(raw(), opts, callback);
        });
    }

    /**
     * Estimate a multi-leg option combination's maximum tradable quantity and
     * margin impact before submitting the order (US market only).
     *
     * @param opts Options for this request
     * @return A Future representing the result of the operation
     * @throws OpenApiException If an error occurs
     */
    public synchronized CompletableFuture<EstimateMultiLegAvailableQuantityResponse> estimateMultilegAvailableQuantity(
            EstimateMultiLegAvailableQuantityOptions opts)
            throws OpenApiException {
        return AsyncCallback.executeTask((callback) -> {
            SdkNative.tradeContextEstimateMultilegAvailableQuantity(raw(), opts, callback);
        });
    }

    /**
     * Set grid trading order changed event callback. After receiving a grid order
     * changed event, it will call back to this handler.
     *
     * @param handler A grid order changed handler
     */
    public void setOnGridOrderChange(GridOrderChangedHandler handler) {
        SdkNative.tradeContextSetOnGridOrderChanged(raw(), handler);
    }
}
