# Changelog
All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [5.9.0] - 2026-12-29

### Added

- **Trade: estimate multi-leg option trading info** — new `TradeContext.estimate_multileg_available_quantity` (`POST /v1/trade/estimate/multileg`) estimating a US option combination strategy's maximum tradable quantity and margin impact before submitting. Takes `side`, `order_type` (`LO` or `MO` only), `submitted_quantity`, `strategy` (`MultiLegStrategy`), the combination `legs` (each an `EstimateMultiLegOrderLeg` — symbol plus a reserved `side`), and an optional `submitted_price`; returns `max_open_qty`, `unit_margin`, `initial_margin_change` and `maintenance_margin_change`. Unlike the single-leg `estimate_max_purchase_quantity` (a `GET` with scalar query params), the multi-leg estimate carries a `legs` array so it is a `POST` with a JSON body, matching the multi-leg submit endpoint. Added across the Rust core (async + blocking) and mirrored to the C, C++, Java, Node.js and Python layers; the separate Go SDK is tracked separately.
- **All SDKs:** `OutsideRTH` gains `PreMarketAndOvernight` (`PRE_MARKET_AND_OVERNIGHT`), option pre-market plus overnight: accepted by `submit_order` (`outside_rth`, and `activate_rth` of an attached order) and returned by the order queries (today orders, history orders, order detail). C: `OutsideRTHPreMarketAndOvernight`, appended after `OutsideRTHOptionPreMarket` so existing values keep their numbers. C++: `OutsideRTH::PreMarketAndOvernight`. Java / Node.js / Python: `OutsideRTH.PreMarketAndOvernight`. SDKs older than this release decode the value as `OutsideRTH::Unknown`.
- **Rust:** `longbridge_httpcli::account::app_id(token)` — the app a token was issued for (`app_id` inside the `sub` claim, else a top-level `app_id`; trimmed, empty values skipped), used by the Hong Kong paper-trading check below.

### Changed

- **All SDKs:** the doc of `OutsideRTH::OptionPreMarket` now reads "Option pre-market" instead of "Overnight option", matching the API docs; the value is unchanged.

### Fixed

- **Node.js:** HTTPS and quote connections work again on Linux arm64 (glibc). Since 5.7.0 the `linux-arm64-gnu` addon loaded but failed every TLS handshake with `client error (Connect)`: the GCC 4.8.5 cross-toolchain at `-O3` miscompiles ring's P-384 key computation, which rustls prefers. That target's C code is now built at `-O2` (Rust is unchanged, and the glibc baseline stays 2.17), and the release now makes a TLS 1.3 request with the freshly built addon before publishing it.
- **All SDKs:** the signal APIs (`GET /v1/signals` and `GET /v1/signals/{id}`) are now also refused for Longbridge Hong Kong members using a paper-trading token. Such a token names the account channel `lb_papertrading`, which 5.7.0 left unaffected, so Hong Kong members still got signals through it. A paper-trading channel does not say which region the account belongs to, so it now takes the region from the app the token was issued to: an account counts as Hong Kong when its channel contains `papertrading` (ignoring case and surrounding whitespace) and the token's app id is `longbridge` (the Hong Kong app, ignoring case and surrounding whitespace). The app id is read from `app_id` inside the `sub` claim (a JSON string, as in OAuth tokens), else a top-level `app_id` claim, with empty values skipped; it is exposed as `longbridge_httpcli::account::app_id`. Paper-trading tokens of another app (e.g. `longbridge_sg`) and API-key tokens, which carry no app id, are unaffected, and so is every other channel (`lb_sg`, `lbus`, ...) whatever the app. The rules for `lb` / `lb_hk` and for tokens that name no channel or do not decode are unchanged, as are the error (`-403001`, `longbridge_httpcli::SIGNALS_NOT_AVAILABLE_CODE`) and the paths covered.

## [5.8.0] - 2026-12-21

### Added

- **All SDKs:** deposit and withdrawal details. `AssetContext::deposit_detail(id)` (`GET /v1/account/deposits/{id}`) and `AssetContext::withdrawal_detail(id)` (`GET /v1/account/withdrawals/{id}`), plus their blocking equivalents, AP accounts only (US data-center accounts get the region error the lists give). New types `DepositDetail`, `WithdrawalDetail`, `WithdrawalProgressStep` and `WithdrawalProgressSubStep`. Unlike the lists, the details carry the notes as the Longbridge app shows them to the customer: a deposit's `remark` (the reviewer's note) and a withdrawal's `admin_remark` / `statement_remark`, plus the receiving and paying banks, the fee and the withdrawal's progress steps (the server's `items`, as `progress`; their `sub_items` as `sub_steps`). The server also returns deposit notes meant for staff; they are dropped while decoding, so `DepositDetail` never carries them, and serializing it cannot leak them: `remark` is the trimmed note only when the server marks it customer-visible (`client_to_see_remark`), the deposit is not credited (a missing `state_code` is protobuf's zero value, processing), and the note is not blank. An empty ID fails before any request with the SDK-local OpenAPI code `-400001` (`longbridge_httpcli::INVALID_ARGUMENT_CODE`). An ID the account has no record of usually fails with the server's own error (`203501` for a deposit, `2031000` for a withdrawal), which read like server errors and which a real server error can also return, so do not treat them as proof that the record does not exist; an empty record from the server (no `id`, or `0`) fails with the SDK-local `-404001` (`RECORD_NOT_FOUND_CODE`). Like the other account APIs, the payee's name and postal address are not modelled, nor is the deposit's correction-request template (`modify_template`, which may carry the holder's name), nor are receipt images (only `voucher_count`, read from the server's misspelt `vochers`) or the history of payee-card changes. The ID is percent-encoded as one path segment (every byte but ASCII letters, digits, `-` and `_`), so an ID such as `../x` cannot reach another route. Python, Node.js, Java, C and C++ expose the same methods and types.

## [5.7.0] - 2026-12-04

### Added

- **All SDKs:** `BankCard` gains `bind_fail_reason`, why binding the card failed (empty unless it failed), and `StockTransferIn` gains `agree_at`, `refuse_at` and `cancel_at`, which `StockTransferOut` already had. `GET /v2/account/bank-cards` and `GET /v1/account/stock-transfers/in` return them, but the SDK dropped them. The times decode like the other transfer times (placeholders such as `0`, 1970 or negative values are `None`). C: `lb_bank_card_t.bind_fail_reason` and `lb_stock_transfer_in_t.agree_at` / `refuse_at` / `cancel_at`, appended as the last members so the existing members keep their offsets. C++ / Java (`getBindFailReason()`, `getAgreeAt()` etc.) / Node.js (`bindFailReason`, `agreeAt` etc.) / Python (stub updated): the same fields.

### Changed

- **All SDKs:** the signal APIs (`GET /v1/signals` and `GET /v1/signals/{id}`) are no longer available for Longbridge Hong Kong accounts. They are refused in the HTTP client before any request is sent, so this covers Rust `SignalContext::signals()` / `SignalContext::signal()` and their blocking `SignalContextSync` equivalents as well as the raw `HttpClient` request of every binding (Python `HttpClient.request` / `request_async`, Node.js, Java, C and C++). The error is the existing OpenAPI error kind with the SDK-local code `-403001` (`longbridge_httpcli::SIGNALS_NOT_AVAILABLE_CODE`; OpenAPI business codes are positive, so negative codes cannot collide with a server code) and the message `signals are not available for this account. There is no alternative; do not retry.`: Rust `Error::HttpClient(HttpClientError::OpenApi { code: -403001, .. })` (`openapi_error_code()` returns it), Python `OpenApiException` with kind `OpenApi` and `code` `-403001`, Java `OpenApiException` with `ErrorKind.OpenApi` and `getCode()` `-403001`, C `ErrorKindOpenApi` with `lb_error_code` `-403001` (C++ `Status::code()` the same), and Node.js an `Error` whose message is `openapi error: code=-403001: signals are not available for this account. There is no alternative; do not retry.`. An account counts as Hong Kong when the account channel of the access token is `lb` or `lb_hk` (ignoring case and surrounding whitespace), and also when the token names no channel or is not a decodable JWT; the channel is read as for the account routes (the `ac` claim, else `account_channel` inside `sub`, else a top-level `account_channel`), and the token payload may now be base64url or standard base64, with or without padding. Other channels (`lb_sg`, `lbsg`, `lbus`, `lb_us`, `us_lb_apex`, `lb_papertrading`, ...) are unaffected, as is `security_facts()` and every other path. The check looks at the URL actually requested: the base URL joined with the path and parsed, whose path is refused when it, or any percent-decoded form of it, is `/v1/signals` or starts with `/v1/signals/` (ignoring case), so a segment the URL parser keeps as is (`/v1/signals/..;/x`, `/v1/signals/%20../x`) is refused. In addition the path given is refused when its raw form or any percent-decoded form (decoded repeatedly until it no longer changes, at most five times) addresses `/v1/signals`, each form normalized the way a server might treat a path: tabs, line feeds and carriage returns removed, `\` read as `/`, query string and fragment dropped, repeated and trailing slashes ignored, `.` / `..` segments resolved (`%2e` counts as a dot), `;` parameters ignored, case ignored. So `/v1/./signals`, `//v1/signals`, `/v1/signals/`, `/v1/%73ignals`, `/v1%2Fsignals`, `/v1/signals/x%2F..%2F..`, `/v1\signals`, `/v1%5Csignals`, a tab inside `signals` or `/v1/signals;x=1` are refused too. `SignalContext::signals()` / `signal()` additionally refuse a Hong Kong account before looking at the path, so e.g. `signal("x/../..")` is refused as well. The message is `longbridge_httpcli::SIGNALS_NOT_AVAILABLE_MESSAGE`, and `HttpClientError::signals_not_available()` builds the error. The token parsing moved to the HTTP client crate as `longbridge_httpcli::account` (`account_channel`, `is_hong_kong_account`, `is_signals_request`, `is_signals_url_path`, `is_signals_path`).
- **All SDKs:** the HTTP client now refuses, for every account and before anything is sent, a request path that does not start with `/` or that, joined to the base URL, addresses another scheme, host, port or user than the base URL (e.g. `:443/v1/signals` or `@openapi.longbridge.com/v1/signals`), with the new `HttpClientError::InvalidRequestPath { path, base_url }` (bindings surface it as error kind `Other`). Such a path used to be appended to the base URL as is; a base URL or joined URL that does not parse is now this error instead of a panic.

### Deprecated

- **All SDKs:** `FundamentalContext.industry_valuation_dist()` (industry valuation distribution, `GET /v1/quote/industry-valuation-distribution`) and its response types `IndustryValuationDist` and `ValuationDist` are deprecated: the API is being taken offline, and they will be removed in the next major version. `industry_valuation()` (industry peer valuation comparison) and its types are unaffected. Rust: `#[deprecated]` on the async and blocking methods and the two types. C: `@deprecated` on `lb_fundamental_context_industry_valuation_dist`, `lb_industry_valuation_dist_t` and `lb_valuation_dist_t` (ABI unchanged). C++: `[[deprecated]]` on `FundamentalContext::industry_valuation_dist`, `@deprecated` on the types. Java: `@Deprecated` on `getIndustryValuationDist()`, `IndustryValuationDist` and `ValuationDist`. Node.js: `@deprecated` on `industryValuationDist` and the two interfaces. Python: the sync and async `industry_valuation_dist` emit a `DeprecationWarning`; stub updated.

### Fixed

- **All SDKs:** an OAuth client built from a bare access token (no client ID) no longer sends an empty `X-Api-Key` header. The gateway treats any `X-Api-Key`, even an empty one, as API-key auth, so partner (jwt-bearer) tokens were rejected with `403308 partner token is not allowed on this entry`. API-key mode is unchanged.
- **All SDKs:** `stock_transfers_in` / `stock_transfers_out` without a state filter now list every state. The server reads `state` as a plain int32, so leaving it out meant 0 — "submitted" — and completed, cancelled and failed applications were never returned. The SDK now sends `state=-1` (all states), as the Longbridge app's "All" filter does.

## [5.6.1] - 2026-11-28

Republishes 5.6.0 with no code changes, because 5.6.0 did not reach every registry:

- **Python:** the 5.6.0 upload hit PyPI's project size limit after 35 of 49 wheels (no Python 3.8 / 3.9 wheels). The partial 5.6.0 was then deleted to free space, and PyPI never accepts a filename again once it has been used, so 5.6.0 cannot be uploaded and PyPI's latest stayed 5.5.0. 5.6.1 carries the full wheel set.
- **Java:** Maven Central rejected the 5.6.0 deployment, so Maven Central's latest stayed 5.5.0.

Rust (crates.io), Node.js (npm) and C / C++ published 5.6.0 normally; 5.6.1 is identical for them. See 5.6.0 below for the changes.

## [5.6.0] - 2026-11-27

### Added

- **All SDKs:** `CashInfo` (one entry of `AccountBalance.cash_infos`) gains `redemption_cash`, which `GET /v1/asset/account` returns for every currency and the OpenAPI reference documents as redeemable cash, but which the SDK dropped. It decodes as `0` when a response omits it or sends an empty string. C: `lb_cash_info_t.redemption_cash`, appended as the last member so the existing members keep their offsets. C++ / Java (`getRedemptionCash()`) / Node.js (`redemptionCash`) / Python (`redemption_cash`, stub updated): the same field.

- **All SDKs:** `AssetContext` gains the account (ATM / reward-center) read APIs, all AP-only (a US-account session gets a region error before any request is sent): `bank_cards()` (`GET /v2/account/bank-cards`, with each card's verification / witness / binding status and its eDDA, bank-securities and FPS authorizations), `edda_applications(card_id, currency)` (`GET /v1/account/edda-status`; accepts both the `{list}` reply and the older single-object one; each application carries `flow_id`, `name`, `currency`, `created_at` and `updated_at`), `stock_transfers_in(GetStockTransfersInOptions)` / `stock_transfers_out(GetStockTransfersOutOptions)` (market, state, start/end time, page, size; the state filter takes the list's own enum — `StockTransferInState` or `StockTransferOutState` — and is sent as its server code, so a code of the other list cannot be passed; each record carries `broker_id` and `app_state`, where `noticed` means the user tapped "I have notified the broker" in the app), `reward_records(options)` (page, page size, reward type; no date filter on this route; the server's `cash` / `card` / `prize` detail is flattened into one `RewardRecord`, whose `card_status` is a `CouponStatus`), `coupons(options)` (not-expired by default or `expired`, coupon type; `top_list` / `bottom_list` repeat on every page; `no_expiry` marks a coupon that never expires; `trade_sessions` lists the trading sessions it applies to; the type-specific terms are typed per coupon type — `commission` (`CouponCommission`, now optional, with `amount_limit`, `superposition`, `bz_types` as `CouponTargetType` and `unlimited` as `CommissionUnlimitedType`), `ai_benefit` (`CouponAiBenefit`), `cash` (`CouponCash`), `coffee_coupon` (`CouponCoffee`, `CouponCoffeeStore`), `crypto` (`CouponCrypto`), `finance_interest` (`CouponFinanceInterest`), `fund_deduct` (`CouponFundDeduct`), `quote` and `fundamental` (`CouponQuote`, `QuoteInvestorType`), `ipo` (`CouponIpo`), `ipo_commission` (`CouponIpoCommission`, `IpoCouponTargetType`), `ipo_interest` (`CouponIpoInterest`), `platform_fee_deduct` (`CouponPlatformFeeDeduct`), `stock` (`CouponStock`) and `stock_fragment` (`CouponStockFragment`, whose `amounts` is a key-ordered string map); each is `None` unless the coupon is of that type, and enums accept the server's name or number. The server's `fund_interest` object has no documented fields and is not modelled), `coupon_orders(card_id, CouponOrderType::Locked | Settled)`, `deposits(options)` (page, size, states as numeric codes, currencies, start/end → `from_date` / `to_date`; each deposit carries `voucher_count`, the number of receipts uploaded, but not the receipts) and `withdrawals(options)` (page, size, start/end → `begin` / `end`; the response carries `has_more`, a full page of the size actually sent, which is always sent, defaults to 20 and is capped at 50). `deposits()` returns a `DepositsResponse` with `items` and `has_more` (a full page came back) instead of the server's `total`, which follows the page size rather than the record count. The deposit page size is always sent, defaults to 20 (also for 0 or a negative size) and is clamped to 20: the deposit list honours at most 20 and silently returns a 10-record page for a larger size, which would look like the last page; `has_more` is computed from the size actually sent. Documented codes are enums with an `Unknown` fallback (`BankCardStatus`, `BankCardWitnessState`, `BankCardBindState`, `AuthorizationStatus`, `StockTransferInState`, `StockTransferOutState`, `TransferStockState`, `RewardType`, `RewardStatus`, `RewardDeliverStatus`, `CouponStatus`, `DepositState`, `WithdrawalState`). Decoding is lenient (numbers or numeric strings, numeric booleans), and placeholder times — `0`, `"0"`, 1970, negative values, anything before 2000 — and "never expires" markers — the 9999-12-31 sentinel or anything in or after 2100 — are `None`; millisecond values are converted. On every record `state_code` is the typed state and `state` (or `state_description` for withdrawals) the display text. An `Unknown` state or reward type passed as a filter is not sent. Binding enum values (C / C++ / Java ordinals, Node.js and Python enum values) are not the server codes: each member documents its code, Java enums have `code()` / `fromCode(int)` and Python enums a `code` property. Python date filters honour an aware `datetime`'s offset (a naive one is read as UTC). Account numbers are returned as the server sends them (not masked), but holder names, postal addresses, broker contact details, ID / proof-document storage keys, deposit receipt images and prize redemption secrets / shipping contacts are deliberately not modelled. Every typed status or code also comes with the server's raw numeric code in a `*_raw` companion field (`status_raw`, `state_code_raw`, `card_status_raw`, `deliver_status_raw`, `reward_type_raw`, `witness_state_raw`, `bind_state_raw`, `unlimited_raw`, `investor_type_raw`, `underlying_type_raw`; `bz_types_raw` lists), so a code this SDK does not know (typed as `Unknown`) is not lost and `deliver_status` 11 stays distinguishable from 9; it is `None` when the value is missing or is not a code. A `bz_types` list and its `bz_types_raw` always have the same length and order: elements that are neither a code nor a known name are left out of both. Integer fields of the account records also accept an integral float (`4.0`, `"4.0"`); a fractional one is not a code. `RewardRecord.reward_type` is named after the first detail object present (`cash`, `card`, `prize`) and falls back to the server's code. The account routes except coupon orders (`/v1/account/card-orders`, which the app calls without it) send the account channel of the session (`account_channel`, read from the access token's `ac` claim, else the `account_channel` in its `sub` claim, else a top-level `account_channel` claim, trimmed and skipping empty values; `lb` when the token names none; left out when the token is not a decodable JWT), as the Longbridge app does. Malformed elements of nested coupon lists (`store_list`, `optional_counters`) and a malformed `fallback` are skipped instead of failing the call. The coupon terms document the app's meaning of the codes: `CommissionUnlimitedType` 0 time-limited free commission, 1 rebate, 2 deduction, 6 per-use card with a fixed amount per use, 7 per-use discount capped at `amount_limit`; `commission_duration` and `quote_duration` are seconds; `benefit_days` is days; `ipo_interest.discount_rate` is an annual rate; `coffee_coupon.coupon_no` is a voucher template code, not a personal redemption code. `BankCard` carries `country_display`; each `TransferStock` carries the share breakdown `street_amount`, `nominee_amount`, `own_amount` (decimals, as returned) and `certificate_count`; `RewardRecord.detail_kind` (`RewardDetailKind`: `None`, `Cash`, `Card`, `Prize`) names the detail object the record came from. `edda_applications` rejects a card id that is not all digits and `coupon_orders` one that is not 32 hex characters (hinting when a numeric id looks like a bank card id) with `Error::ParseField` before anything is sent. Bound in C (`lb_asset_context_bank_cards` etc.), C++, Java (`getBankCards` etc.), Node.js (`bankCards` etc.) and Python (sync and async; `openapi.pyi` updated).

- **All SDKs:** `FundamentalContext.business_segments()` now returns what the BusinessV4 gateway actually sends, instead of only a name and a percentage per segment. New on the response: `report_txt` (fiscal period label such as `2026.Q2`, which follows the issuer's own fiscal calendar and so does not always match the calendar year of `fp_end`), `fp_start` and `fp_end` (the reported period), `yoy` (year-on-year change of `total`), and `regionals` — the regional breakdown, in the same shape as `business`, which was previously unreachable from the SDK even though the gateway returns it and the history variant already exposed it. New on each segment item: `value` (the absolute amount, so a caller no longer has to multiply a percentage back out against `total`), `id` (a stable identifier for aligning the same segment across periods) and `yoy`. Every new field is `#[serde(default)]`, so a response that omits them — an issuer with no coverage returns every field empty — still decodes. C: `lb_business_segments_t` and `lb_business_segment_item_t` gain the matching members plus `num_regionals`. C++ / Java: the same fields on `BusinessSegments` and `BusinessSegmentItem`. Node.js and Python do not expose this API and are unaffected.

  `rpt_date` is deliberately **not** exposed. The gateway returns it on this endpoint, but measured against the `business-segments/history` endpoint for the same symbol and the same fiscal period it disagrees — history reports `2026.08.12` for Tencent's 2026.Q2 where this endpoint reports `2025.08.13` — so it is left out rather than surfaced as a field callers would reasonably trust.

### Fixed

- **All SDKs (docs only):** `CalendarContext.finance_calendar` docs now describe how the endpoint actually pages. `count` caps the events returned for each date, not per response; a date group holding fewer events than its `count` was truncated, and the rest is fetched with `start` = `end` = that date and `offset` = events already received. `next_date` moves past truncated dates, and `end` is not a hard bound (the server may return later dates). The previous text described `count` as a page size and `offset` as a skip from the start of the window. Reported as longbridge/developers#1339
- **All SDKs:** the grid-trading and multi-leg builders now canonicalize zero-padded HK symbols too. 5.5.0 canonicalized `00700.HK` → `700.HK` in the trade and asset builders but not in `SubmitGridOrderOptions`, `GetGridOrdersOptions.symbol`, `GridContext.symbol_info` or `SubmitMultiLegOrderLeg`, so those passed the padded form to the gateway unchanged. Other markets are still sent verbatim.
- **C / C++ / Java:** `FundContext.funds` no longer ignores a `filter` that is not valid JSON. The C and Java layers dropped an unparsable filter and sent the request without it, so the call returned the whole unfiltered fund catalogue as if the filter had been applied. It now fails instead — C / C++ with a JSON decode error (`invalid filter JSON: …`) through the callback, Java by completing the returned future exceptionally with an `OpenApiException` (`invalid filter JSON: …`) — matching Node.js and Python, which already rejected it.

## [5.5.0] - 2026-11-20

### Added

- **All SDKs:** `TradeContext.risk_assessment()` returns the current member's risk assessment (suitability questionnaire) result from `GET /v1/members/me/risk-assessment`, mirroring the server response field-for-field: `risk` (risk level, e.g. `A5`), `pi` (professional investor status code), `approvals` (approval states keyed by item, e.g. `car` / `cka` / `risk_audit` → `pass`), `re_authentication`, `pi_end_at`, `deadlines` (item → int64), `risk_assessment_at` (the server's date string as-is, e.g. `2026-10-14`), `score` and `strategy_risk_levels`. Decoding is lenient so a change in how the gateway encodes a value cannot fail the call: integers are accepted as JSON integers or integer strings (the gateway sends int64 as strings) and anything else — null, floats, out-of-range values — becomes `0`; string fields, approval values and strategy risk levels keep strings as-is, turn null into an empty string and render any other value as its JSON text; a map or list field holding anything other than an object / array (e.g. null, or `[]` for a map) becomes empty. The maps are key-ordered (`BTreeMap` in Rust) in every language. New type `RiskAssessment`. C: `lb_trade_context_risk_assessment` / `lb_risk_assessment_t`, with the maps as key-sorted `lb_risk_assessment_approval_t` / `lb_risk_assessment_deadline_t` arrays. C++: `TradeContext::risk_assessment`, maps as `std::map`. Java: `TradeContext.getRiskAssessment()`, maps as read-only `Map<String, String>` / `Map<String, Long>`. Node.js: `ctx.riskAssessment()` resolving to a plain object (maps as `Record`). Python: `TradeContext.risk_assessment()` / `AsyncTradeContext.risk_assessment()`, maps as `dict`; the `openapi.pyi` stub is updated. `pi`, `pi_end_at` and `deadlines` are not interpreted or unit-converted: the PI code values and the time unit (seconds or milliseconds) are undocumented, `risk` has no documented scale (do not infer an ordering between levels), and `approvals` values are strings (`is_corporate_client` arrives as `"true"`/`"false"`), not booleans.

### Fixed

- **All SDKs:** `TradeContext.history_orders()` returned at most one page. The endpoint caps a response at 1000 records and reports the overflow in `has_more`, which the SDK dropped, so a caller whose window held more than 1000 orders silently got a truncated list with no way to tell. It now walks the `page` parameter until `has_more` is false, dedupes by `order_id` and stops when a page adds nothing new, exactly like `history_executions()`. The return type is unchanged (`Vec<Order>` and its per-language equivalents), so no code needs updating — but the call now issues one request per page instead of always one, so a wide window can take noticeably longer than before and will show up as several requests against your rate limit. Narrow `start_at`/`end_at` if that matters; with neither set the server still defaults to a 90-day window.
- **All SDKs:** trade and asset calls now accept the zero-padded HK symbols the Longbridge apps display (`00700.HK`), canonicalizing them to the form the gateway expects (`700.HK`). Previously `/v1/asset/stock?symbol=00700.HK` answered `200` with **no** positions instead of an error, so a padded symbol looked like an empty account rather than a mistake; the quote subscription calls already normalized the symbol, which is the inconsistency reported in longbridge/developers#789. This covers `stock_positions`, `history_orders`, `today_orders`, `history_executions`, `today_executions`, `all_executions`, `cash_flow`, `margin_ratio`, `estimate_max_purchase_quantity` and `submit_order`. Symbols of every other market, including A-share codes such as `000001.SZ`, are sent unchanged, and an all-zero HK code is left alone rather than trimmed away to a bare `.HK`.
- **All SDKs:** TLS now trusts the operating system's certificate store in addition to the bundled webpki roots, instead of the bundled roots alone. Behind a corporate TLS-inspecting proxy (Zscaler and the like) the proxy's root CA is installed in the OS store but was not in the bundle, so every HTTPS call failed with `invalid peer certificate: UnknownIssuer` even though other clients on the same machine worked (longbridge/developers#1153). The two root sets are unioned, so a machine with an empty or unreadable OS store keeps working exactly as before. This covers the HTTP client, the geo lookup and the quote/trade WebSocket connections. **This widens what the SDK trusts:** previously only the roots compiled into the binary were accepted, so a certificate authority installed on the machine could not intercept SDK traffic; now one can. That is what makes an inspecting proxy work, and it is the same trust the rest of the software on that host already relies on, but if you ran the SDK specifically because it ignored the local trust store, this changes that.

- **All SDKs:** an OAuth authorization error redirected back by the server now includes its `error_description`, e.g. `OAuth authorization failed: internal_server_error: validate client err:oauth client not found`, instead of only the bare error code. The same text is shown on the browser callback page. This makes an unknown or placeholder `client_id` (such as `your-client-id` from the examples) easy to spot. Control characters, line/paragraph separators, zero-width characters and bidirectional overrides in this text are replaced with spaces, which also defuses an ANSI escape sequence (only its leading ESC is a control character; the rest stays as literal text). `error` and `error_description` are each capped at 512 characters, with `…` appended when a value was truncated.
- **All SDKs (security):** the local OAuth callback page HTML-escapes the error text taken from the redirect. Previously it was inserted as raw HTML, so any web page could redirect the browser to `http://localhost:<port>/callback?error=<script>…` and run script on the `localhost` origin while an authorization was pending.
- **All SDKs (security):** the OAuth callback checks `state` for error redirects too, and a callback whose `state` does not match the pending authorization is answered with an error page and ignored; the flow keeps waiting for the real redirect. Previously any web page could end a pending authorization with an error text of its choosing, and a mismatched successful redirect ended it with `CsrfTokenMismatch`. The flow no longer returns `CsrfTokenMismatch` (error code 8): a redirect with a wrong or missing `state` now leaves it waiting, so if no valid redirect follows it ends with `AuthorizationTimeout` after 5 minutes. Rust code matching `CsrfTokenMismatch` from the authorization flow should handle `AuthorizationTimeout` instead.


## [5.4.0] - 2026-11-06

### Added

- **All SDKs:** OAuth errors carry a stable numeric code (`OAuthError::code()` in Rust), exposed wherever the error kind is `OAuth`: `lb_error_code` (C), `Status::code()` (C++), `OpenApiException.getCode()` (Java) and `OpenApiException.code` (Python). Callers can tell failures apart without parsing messages, e.g. `1` = no token available, `3` = refresh failed, `4` = revoke failed, `16` = token file delete failed (full table on `OAuthError::code`). A request that fails because the access token cannot be obtained is reported the same way (kind `OAuth` with the code) instead of kind `Other`. The Node.js binding still reports errors as plain messages.
- **All SDKs:** `OAuth.revoke()` revokes the current token on the server through the existing RFC 7009 endpoint (`POST /oauth2/revoke`): the refresh token when present, otherwise the access token. It only contacts the server; the in-memory and cached tokens are left untouched. On a client created with `from_token` (no client ID) it fails with a `RevokeFailed` error instead of calling the server. The token lock is held for the whole request, so a concurrent token refresh cannot rotate the refresh token in between (which would revoke the stale token and leave the new one valid). While it runs, `access_token()` and every request that needs a token wait for it; the request is bounded by a 30-second timeout (`RevokeFailed` on expiry).
- **All SDKs:** `OAuth.clear()` drops the token locally: it clears the in-memory copy and deletes the cached token file (`~/.longbridge/openapi/tokens/<client_id>`; a missing file is not an error). It does not contact the server, so call `revoke()` first to disconnect the application completely. After `clear()`, `access_token()` fails with `NoTokenAvailable`. The persisted token is deleted first and the in-memory token is cleared only when that succeeds, so a failed delete leaves the handle usable and the error is returned.
  - Rust: `OAuth::revoke` / `OAuth::clear` (async), `OAuthError::RevokeFailed`, `OAuthError::TokenFileDelete`. C: `lb_oauth_revoke` / `lb_oauth_clear`. C++: `OAuth::revoke` / `OAuth::clear`. Java: `OAuth.revoke()` / `OAuth.clear()` returning `CompletableFuture<Void>`, which fails with `OpenApiException` like other SDK calls; both are `synchronized` with `close()`, so a concurrent `close()` cannot free the native handle while it is in use (a closed handle throws `IllegalStateException`). Node.js: `oauth.revoke()` / `oauth.clear()` returning promises. Python: `OAuth.revoke()` / `OAuth.clear()` plus `revoke_async()` / `clear_async()`; the `openapi.pyi` stub is updated. The blocking Python calls release the GIL while waiting. In C/C++, a NULL handle (e.g. a moved-from C++ `OAuth`) is reported through the callback as an error instead of crashing.
- **Rust:** `TokenStorage::delete(client_id)` removes a persisted token. It has a default implementation that returns an error, so existing custom storage backends keep compiling but `OAuth::clear` fails loudly (and keeps the in-memory token) instead of reporting success without wiping anything; override it to support `clear`. `FileTokenStorage` deletes the token file.

### Changed

- **Rust:** the internal OAuth dependency is upgraded from `oauth2` 4.4 to 5, which uses the workspace's `reqwest` 0.12 stack instead of a separate `reqwest` 0.11 / `hyper` 0.14 / `rustls` 0.21 chain. The public OAuth API, token persistence and redirect protection (token requests do not follow redirects) are unchanged; error text coming from the HTTP layer may differ.

### Breaking changes

- **Rust:** `Error::OAuth` now holds the typed `longbridge::oauth::OAuthError` instead of a `String` (it is also `From<OAuthError>`), `SimpleError::OAuth` becomes `SimpleError::OAuth { code, message }`, and `HttpClientError::OAuth` holds an `OAuthError`. Code that constructs or destructures these variants needs updating; `Display` output is unchanged.
- **Java:** the future returned by `OAuthBuilder.build()` now completes exceptionally with `OpenApiException` (kind `OAuth`, with the code above) instead of a bare `RuntimeException`, like `revoke()` / `clear()` and other SDK calls. `build().join()` / `get()` still throw `CompletionException` / `ExecutionException`; only code that inspects the cause (`getCause() instanceof RuntimeException`, a cast in `exceptionally`) needs updating.
- **Bindings:** because OAuth errors now carry a code, the exception text of the bindings changes where it includes the code: Python `str(OpenApiException)` shows `(kind=..., code=N, ...)` and Java `OpenApiException.toString()` shows `code=N` instead of `null`. A request that fails because the token cannot be obtained now reports kind `OAuth` with the bare OAuth message (e.g. `no token available`) instead of kind `Other` with `oauth error: no token available`.
- **Rust:** `OAuthError` is now `#[non_exhaustive]` and gains `RevokeFailed` and `TokenFileDelete`. Exhaustive `match`es on `OAuthError` outside this crate need a wildcard arm; adding variants will no longer be a breaking change.

### Fixed

- **Node.js:** the published native bindings are release builds again, not debug builds, so they are optimised and no longer carry debug info.
- **All SDKs:** an OAuth token refresh is bounded by a 30-second timeout (`RefreshTokenFailed: timed out after 30s`). It runs under the token lock, so a hung refresh previously blocked every request needing a token, and `revoke()` / `clear()`, indefinitely; a hung refresh while building the client now falls back to the browser authorization after 30 s instead of never returning. Trade-off: if the server rotated the refresh token but its response arrives after the timeout, the new token is lost and the next refresh fails with `invalid_grant`, requiring a new authorization. The authorization code exchange is bounded too (10 s to connect, 35 s in total).
- **All SDKs:** OAuth transport failures report their cause (e.g. `Request failed: client error: error sending request ...: tcp connect error: ...`) instead of a bare `Request failed`. Server rejections of the code exchange, refresh and revoke read `Server returned error response: <error>[: <error_description>][ (see <error_uri>)]`; 5.3.0 showed only `Server returned error response`, without the server's `error` (e.g. `invalid_grant`).
- **Python:** the `openapi.pyi` stub for `OpenApiException` matches the runtime class: `__init__(kind, code, trace_id, message)`, a `trace_id` attribute, `code: Optional[int]`, and `ErrorKind.OAuth`.
- **Java:** `GridContext.create` / `FundContext.create` read the `Config` native handle inside `synchronized (config)`, like every other context, so a concurrent `Config.close()` can no longer free it while it is being used.
- **All SDKs:** the OAuth browser authorization flow now uses PKCE (RFC 7636, `S256`): the authorization request carries a `code_challenge` and the token exchange sends the matching `code_verifier`. The server requires PKCE for `public` clients, so previously such clients (e.g. those created through dynamic client registration) could not authorize through the SDK and failed with `OAuth authorization failed: server_error`. Clients that don't require PKCE are unaffected.

## [5.3.0] - 2026-10-23

### Added

- **Rust core (async + blocking), Node.js, Python:** four US-account asset methods on `TradeContext`, all restricted to US data-center tokens (`dc_restrict(DcRegion::Us)`, so a non-US token gets `HttpClientError::DcRegionRestricted` without a request):
  - `us_cash_and_buy_power(currency)` — `GET /v1/us/assets/cash-and-buy-power`: buying power (`USBuyLimitInfo`), cash per currency (`USCashDetail`) and margin status (`USMarginStatus`) as `USCashAndBuyPower`.
  - `us_available_holding(opts)` — `GET /v1/us/assets/available-holding`: quantity of a stock / option / crypto holding available to trade (`USAvailableHolding`); `equity_type` defaults to `STOCK`, `position_side` to `LONG`.
  - `us_transaction_history(opts)` — `POST /v1/us/assets/transaction-history`: one page of account transactions (`USTransactionHistory` / `USTransaction`) between two times, with optional transaction-type and currency filters (`page` defaults to 1, `size` to 20).
  - `us_exchange_rates()` — `GET /v1/us/assets/exchange-rates`: the upstream two-level map is flattened into `USExchangeRates.exchanges` (`USExchangeRate`), sorted by the two upstream map keys, which are kept on each entry as `universal_key` / `spec_key`; rates accept a JSON number or string and read as an empty string when absent.
  - Node.js takes the transaction-history request as a `GetUSTransactionHistoryOptions` object; Python as `start_at` / `end_at` `datetime` plus keyword arguments; the `openapi.pyi` stub is updated.
- **Java:** JNI entry points for the four methods (`tradeContextUsCashAndBuyPower`, `tradeContextUsAvailableHolding`, `tradeContextUsTransactionHistory`, `tradeContextUsExchangeRates`), returning the response as JSON like the existing US JNI stubs; no Java-side `TradeContext` wrappers yet, matching the other US methods.

### Changed

- **All SDKs:** `fund_positions` and `margin_ratio` are AP-only (`dc_restrict(DcRegion::Ap)`): US data-center accounts have no fund holdings or margin-ratio data, so they now get a region error (`HttpClientError::DcRegionRestricted`) instead of an opaque server error. The method docs in every layer say so.
- **All SDKs:** `all_executions` (`GET /v3/trade/execution/all`) is AP-only (`dc_restrict(DcRegion::Ap)`). For a US data-center account the gateway answered HTTP 500 with code 12; it now gets a region error without sending the request. US accounts should use `history_executions` (`GET /v1/trade/execution/history`), which works in both regions. The method docs in every layer say so.
- **All SDKs:** `order_detail` is AP-only (`dc_restrict(DcRegion::Ap)`). For a US data-center account, `GET /v1/trade/order` returned HTTP 500 because the order gateway panics on US orders. It now gets a region error without sending the request. US accounts should use `us_order_detail` (`GET /v1/us/orders/{order_id}`).
- **All SDKs:** `TradeContext.account_balance` (`GET /v1/asset/account`), `TradeContext.cash_flow` (`GET /v1/asset/cashflow`), `TradeContext.stock_positions` (`GET /v1/asset/stock`) and `PortfolioContext.exchange_rate` (`GET /v1/asset/exchange_rates`) are AP-only (`dc_restrict(DcRegion::Ap)`). For a US data-center account the gateway rejected them with an opaque code 12; they now get a region error (`HttpClientError::DcRegionRestricted`) without sending the request. US accounts should use `us_cash_and_buy_power` / `us_asset_overview` (balance), `us_transaction_history` (cash flow), `us_asset_overview` `stock_list` (positions) and `us_exchange_rates`. The `fund_positions` and `margin_ratio` docs now state there is no US equivalent (for US margin info see `us_cash_and_buy_power` `margin_status`).
- **All SDKs:** the `HttpClientError::DcRegionRestricted` message (its `Display` text) gained a suffix naming the alternative by HTTP endpoint, so a caller (or an LLM agent) can recover without a lookup. The existing text is kept unchanged as a prefix and `; <hint>` is appended; code that matches the message by exact equality must be updated (prefix matching keeps working). The hint names endpoints rather than methods because the text is shared by every binding (Rust/Python snake_case, Node.js camelCase, Java/C/C++ without the US methods) and by MCP servers. US-region accounts calling an AP-only path: `/v1/asset/account` → `GET /v1/us/assets/cash-and-buy-power` or `GET /v1/us/assets/overview`; `/v1/asset/cashflow` → `POST /v1/us/assets/transaction-history`; `/v1/asset/stock` → `GET /v1/us/assets/overview`; `/v1/asset/exchange_rates` → `GET /v1/us/assets/exchange-rates` (TradeContext US methods); `/v1/trade/order` → `GET /v1/us/orders/{order_id}`; `/v3/trade/execution/all` → `GET /v1/trade/execution/history`; `/v1/risk/margin-ratio` → no US equivalent (account-level margin: `GET /v1/us/assets/cash-and-buy-power` `margin_status`); `/v1/asset/fund`, quote `brokers`, `/v1/quote/operatings`, `/v1/quote/broker-holding*` and DCA `/v1/dailycoins/*` → no US equivalent. AP-region accounts calling a US-only path: `/v1/us/orders/{id}` → `GET /v1/trade/order`; `/v1/us/orders/query` → `GET /v1/trade/order/today` or `/v1/trade/order/history`; `/v1/us/assets/overview` → `GET /v1/asset/account` + `GET /v1/asset/stock`; `/v1/us/assets/transaction-history` → `GET /v1/asset/cashflow`; `/v1/us/assets/exchange-rates` → `GET /v1/asset/exchange_rates`; `/v1/us/assets/cash-and-buy-power` → `GET /v1/asset/account`; `/v1/us/assets/available-holding` → `GET /v1/asset/stock` (`available_quantity`); US fundamentals → the AP fundamentals endpoints: `/v1/us/stock-info/company-overview` → `GET /v1/quote/comp-overview`, `/v1/us/stock-info/valuation-overview` → `GET /v1/quote/valuation`, `/v1/us/stock-info/finn-overview` and `/v1/us/quote/financials/statements` → `GET /v1/quote/financial-reports`, `/v1/us/stock-info/fin-keyfactor` → `GET /v1/quote/financials/earnings-snapshot`, `/v1/us/stock-info/fin-consensus` → `GET /v1/quote/financial-consensus-detail`, `/v1/us/stock-info/etf-dividend-info` and `/v1/us/stock-info/company-dividends` → `GET /v1/quote/dividends`; other US paths (realized P&L `/v1/us/assets/pl/realized`, crypto overview, ETF files) → no AP equivalent. The variant's fields are unchanged, and bindings still surface it as error kind `Other`.
- **Rust blocking, Python:** the AP-only methods on `TradeContextSync` / `PortfolioContextSync` now document the region restriction and the US alternative, and the `AsyncPortfolioContext.exchange_rate` docstring in `openapi.pyi` points to `AsyncTradeContext.us_exchange_rates` (not the sync `TradeContext`).

### Fixed

- **All SDKs:** `Execution.side` now defaults to `Unknown` when the response omits it. `/v1/trade/execution/history` returns trades without `side` for Longbridge US accounts, which made `history_executions` fail to deserialize.
- **Rust core, Node.js, Python:** `USAssetOverview.crypto_list` entries (`USCryptoEntry`) now carry the holding `quantity`, `market`, `name`, prices (`last_done`, `market_price`, `prev_close`, ...), `today_pl`, `position_side` and the other fields `GET /v1/us/assets/overview` returns for crypto, which were previously dropped, so a crypto holding could not be sized. `symbol` is the bare pair code (e.g. `BTCUSD`); the user-facing symbol is `<symbol>.<market>` (e.g. `BTCUSD.BKKT`).
- **All SDKs:** `QuoteContext.option_chain_info_by_date` now calls `POST /v1/quote/options/strikes` with a JSON body. The `GET /v1/gemini/option/option_chain_list` endpoint it used since 5.1.0 was renamed on the gateway and returned `404000 api not found` in every region, so the method failed on every call. The signature and the returned `OptionChainContract` are unchanged.

## [5.2.2] - 2026-10-16

### Added

- **All SDKs:** attached (take-profit / stop-loss) orders gain bid/ask depth levels (longbridge/developers#1189). `SubmitAttachedParams` and `ReplaceAttachedParams` gain `profit_taker_depth_level` / `stop_loss_depth_level` (int32): the depth level used for the take-profit / stop-loss limit order's submitted price, valid when `activate_order_type` is `LIT`. `AttachedOrderDetail` gains `limit_depth_level`, returned on the `attached_orders` of `today_orders` / `history_orders` / `order_detail` (unset when the server returns `0`, `null`, a non-numeric value, or omits it). Per layer: Rust `profit_taker_depth_level(i32)` / `stop_loss_depth_level(i32)` builders and `Option<i32>`; C `const int32_t *` fields appended at the end of `CSubmitAttachedParams` / `CReplaceAttachedParams` / `CAttachedOrderDetail` (the option structs grow, so rebuild against the new header and zero-initialize them); C++ `std::optional<int32_t>`; Java `setProfitTakerDepthLevel(Integer)` / `setStopLossDepthLevel(Integer)` / `getLimitDepthLevel()`; Node.js `profitTakerDepthLevel?` / `stopLossDepthLevel?` / `limitDepthLevel`; Python keyword arguments and `AttachedOrderDetail.limit_depth_level`

## [5.2.1] - 2026-10-14

### Added

- **Rust core:** `QuoteTransport` config option (`Config::quote_transport` / `Config::set_quote_transport`, env `LONGBRIDGE_QUOTE_TRANSPORT=ws|http`, default `WebSocket`). With `QuoteTransport::Http`, the 20 `QuoteContext` pull methods backed by the 19 WebSocket commands that have a REST equivalent (`static_info`, `quote`, `option_quote`, `warrant_quote`, `depth`, `brokers`, `participants`, `trades`, `intraday`, `candlesticks`, `history_candlesticks_by_offset`, `history_candlesticks_by_date`, `option_chain_expiry_date_list`, `warrant_issuers`, `warrant_list`, `trading_session`, `trading_days`, `capital_flow`, `capital_distribution`, `calc_indexes`) are served over `POST /quote/*` instead of the quote WebSocket, so a process that only pulls data never opens a WebSocket connection. Public method signatures and return types are unchanged: the gateway proto-JSON is decoded into the same protobuf messages as the WebSocket path (tolerating int64-as-string, omitted/`null` fields and camelCase keys) and the existing conversions are reused. Subscriptions, push events, `realtime_*`, `member_id` / `quote_level` / `quote_package_details` still use the WebSocket.
  - **US overnight alignment:** the WebSocket only returns US overnight data when `Config::enable_overnight` is set, while REST always does. On the HTTP path (and only there) the SDK applies the WebSocket's rule for US equities: `quote().overnight_quote` is cleared, overnight `intraday` lines are dropped, and for `TradeSessions::All` candlestick queries overnight bars are dropped and count/range-capped windows are topped up with `POST /quote/history-candlesticks` offset queries (≤1000 bars per request, ≤8 extra requests; a failure in a top-up request fails the call). `trades` and `calc_indexes` are passed through unchanged.
  - **Known differences:** HTTP errors are `Error::HttpClient(OpenApi { .. })` rather than `Error::WsClient(ResponseError { .. })` (`Error::openapi_error_code()` / `into_simple_error()` cover both, but a non-JSON gateway error surfaces as `HttpClientError::UnexpectedHttpResponse` with no code); the REST gateway currently reports business errors (e.g. `301600`, `301607`) as `500`; the per-command rate limits the WebSocket applies from the quote profile are not applied on the HTTP path (the HTTP client retries `429` with back-off instead), and a candlestick top-up turns one call into up to 9 requests against `/quote/history-candlesticks`; during the US overnight session (20:00–04:00 New York) the REST gateway has already rolled over to the next trading day, so `intraday` for a US equity can be empty over HTTP (its lines are all overnight and dropped) and snapshot values of `quote`, `depth`, `calc_indexes` and `capital_flow` may reflect overnight trading that the WebSocket (without `enable_overnight`) does not report; `trades` may include overnight ticks during and shortly after the overnight session. The HTTP path has no client-side rate limiting.
- **C / C++ / Java / Node.js / Python:** the `QuoteTransport` enum and the corresponding config option are exposed in every binding layer.
- **All SDKs:** `OrderStatus` gains a `DelayedNotReported` variant (wire value `DelayedNotReported`) — "monitoring", the state a time-conditional order sits in before it is reported to the exchange. Previously this status deserialized to `OrderStatus::Unknown`, so time-conditional orders being monitored were indistinguishable from a genuinely unrecognized status in `today_orders` / `history_orders` / `order_detail` and the order-changed push. The variant is appended **after** `PartialWithdrawal` rather than inserted next to the other `*NotReported` values on purpose: the C/C++/Node.js enums use implicit discriminants, and inserting mid-list would renumber every following value (an ABI break for the C/C++ bindings, and a silent mismatch for TypeScript code that inlined the old `const enum` values)
- **All SDKs:** time-condition orders (longbridge/developers#1289). `SubmitOrderOptions` and `SubmitMultiLegOrderOptions` gain `delayed_until`: the order is held in `DelayedNotReported` status and sent automatically at that time (later than now, at most 90 days ahead; multi-leg orders support only `LO` / `MO`). `ReplaceOrderOptions` gains `delayed_until` to move the time and `clear_delayed_until` to turn the order back into a regular one; leaving both unset keeps the current time condition. A time at or before `1970-01-01T00:00:01Z` would collide with the wire sentinels (`0` = no time condition, `1` = clear) and is sent as `2` instead, so the server rejects it as a past time rather than silently placing a regular order or clearing the condition; an out-of-range C timestamp is reported through the callback instead of aborting. `Order` and `OrderDetail` gain `delayed_until` (unset when the order is not a time-condition order), read from `today_orders` / `history_orders` / `order_detail`; the new field also accepts a JSON integer as well as a string, and a malformed or out-of-range value (non-numeric string, float, negative, beyond year 9999) reads as unset instead of failing the whole response. Rust: as with earlier additions, the new `OrderStatus` variant and `Order` / `OrderDetail` fields affect exhaustive `match`es and struct literals. Per layer: Rust `delayed_until(OffsetDateTime)` / `clear_delayed_until()` builder methods and `Option<OffsetDateTime>` fields; C `const int64_t *delayed_until` (Unix seconds) on `lb_submit_order_options_t` / `CSubmitMultiLegOrderOptions` / `lb_replace_order_options_t` (plus `bool clear_delayed_until`) and on `lb_order_t` / `lb_order_detail_t`, every new field appended at the end of its struct so existing field offsets are unchanged — the option structs grow, so C/C++ code must be rebuilt against the new header and should zero-initialize option structs (`= {0}`) so the new pointers are null; C++ `std::optional<int64_t> delayed_until` (+ `bool clear_delayed_until` on `ReplaceOrderOptions`); Java `setDelayedUntil(OffsetDateTime)` / `ReplaceOrderOptions.clearDelayedUntil()` and `getDelayedUntil()`; Node.js `delayedUntil?: Date` / `clearDelayedUntil?: boolean` and `get delayedUntil(): Date | null`; Python `delayed_until: Optional[datetime]` / `clear_delayed_until: bool = False` keyword arguments (a timezone-aware `datetime` is converted by its actual offset, a naive one is read as UTC) and `Order.delayed_until` / `OrderDetail.delayed_until`

## [5.2.0] - 2026-09-30

### Added

- **Rust core (async + blocking):** new `FundContext` / `FundContextSync` for the mutual-fund channel, covering 28 endpoints across fund catalog & market data (hot funds, fund list, filters, detail, analysis/trend, annual/quarterly returns, performance & comparison, latest/historical NAV, top-10 holdings, reverse stock holdings), the user's fund positions (overview, single position, performance, profits, NAV history, dividends), and fund orders/trading (order list & detail, transactions/cash-flow, order validate/submit/cancel). The fund identifier is exposed as `counter_id` (e.g. `UT/FD/HK0000384492`); because it contains `/` it cannot sit in the URL path, so single-fund endpoints take it as a `counter_id` query parameter (fixed sub-paths like `/v1/fund/funds/detail`, `/v1/fund/funds/nav`) rather than a path segment. Three batch-backed endpoints — latest NAV (`nav`), daily performance (`performance`) and held-fund performance (`position_performance`) — instead send the identifier as a one-element JSON array in a `counter_ids` query parameter, matching their backend contract. Nested response objects the backend may return as `null` — `FundDetail.asset_allocation`, `FundTrend.contrast_performances`, `FundPositionDetail.detail_values` and `FundOrderDetail.order` — are modeled as optional/nullable (`Option` / `std::optional` / nullable pointer / `T | null` / `Optional[T]`) so those responses deserialize instead of erroring on `null`. Numeric `int64` fields tolerate the backend sending them as either a JSON number or a quoted string, so a numeric value never fails the whole response. Mirrored across the C, C++, Java, Node.js and Python layers; the separate Go SDK is pending.
- **C:** `lb_fund_context_*` FFI (all 28 methods via `c/src/fund_context`) with the request-option structs (`lb_get_funds_options_t`, `lb_submit_fund_order_options_t`, …) and all 39 fund response structs (`lb_fund_detail_t`, `lb_hot_fund_t`, `lb_fund_order_t`, …) emitted into `c/csrc/include/longbridge.h`. The fund context and its option structs are added to the cbindgen `[export.rename]` map so they follow the `lb_*_t` naming convention like every other channel (rather than emitting raw `C…` names).
- **Node.js:** `FundContext` (napi) binding mirroring the Rust `FundContext` (all 28 methods) plus the fund response/option types, regenerated into `nodejs/index.d.ts`. The fund-channel position entry is exposed to JS as `FundHoldingPosition` to avoid colliding with the existing trade `FundPosition`. Server-defined "any" JSON fields are surfaced as raw JSON `string` (or `Array<string>`), unix-second timestamps as `number`, and numeric-string fields as `string`.
- **Java:** `com.longbridge.fund.FundContext` JNI binding mirroring the Rust `FundContext` (all 28 methods), plus the fund response and option types under `com.longbridge.fund`. Server-defined "any" JSON fields are surfaced as raw JSON `String` (or `String[]`), unix-second timestamps as `long`, and numeric-string fields as `String`.
- **Python:** `longbridge.openapi.FundContext` (PyO3) binding mirroring the Rust `FundContext` (all 28 methods), plus all fund response types (`HotFund`, `FundBrief`, `FundFilters`, `FundDetail`, `FundAnalysis`/`FundAnalysisDetail`, `FundTrend`, `FundPerformanceComparison`, `FundHoldings`, `FundPositions`, `FundPositionDetail`, `FundOrderDetail`, `FundDividends`, `FundOrderValidation`, `FundOrderSubmitResponse`, and their nested types). The fund-channel position entry is exposed as `FundHoldingPosition` to avoid colliding with the existing trade `FundPosition`. Server-defined "any" JSON fields are surfaced as raw JSON `str` (or `list[str]`), unix-second timestamps as `int`, and numeric-string fields as `str`. The `openapi.pyi` type stub is updated to match.
- **C++:** `longbridge::fund::FundContext` binding wrapping the C FFI layer (all 28 methods), plus the fund request-option and response types under `longbridge::fund` in `types.hpp`. Server-defined "any" JSON fields are surfaced as raw JSON `std::string` (or `std::vector<std::string>`), unix-second timestamps as `int64_t`, and numeric-string fields as `std::string`.

### Fixed

- **C / C++:** resolved a cbindgen name collision introduced with the fund C FFI layer: the fund module's `CFundPosition` and `CGetFundPositionsOptions` shared their names with the existing portfolio types, so the regenerated `longbridge.h` overwrote `lb_fund_position_t` and `lb_get_fund_positions_options_t` with the fund field layouts, breaking the C++ trade/portfolio converters. The fund structs were renamed to `CFundPositionItem` (emitted as `lb_fund_position_item_t`, reachable via `lb_fund_positions_t.list`) and `CFundPositionsOptions` (`lb_fund_positions_options_t`, a `lb_fund_context_positions` parameter) so both modules coexist with distinct names.

### Changed

- **All SDKs (breaking):** `TradeContext.fund_positions` — the `FundPosition` identifier field is renamed from `symbol` (which carried the fund's ISIN) to `counter_id`, aligning it with the rest of the fund tooling. The value is now the full fund `counter_id` (e.g. `UT/FD/HK0000384492`); the ISIN remains recoverable as the last `/`-separated segment. Renamed across every layer: Rust core (`counter_id`, deserializes the legacy `symbol` key via a serde alias for transition), C (`lb_fund_position_t.counter_id`), C++ (`FundPosition::counter_id`), Java (`FundPosition.getCounterId()`), Node.js (`FundPosition.counterId`), Python (`FundPosition.counter_id`). Note the request-side filter (`GetFundPositionsOptions.symbols`) is unchanged — you still filter holdings by user symbol, but the response now returns the fund `counter_id`.
- **All SDKs:** `CalendarContext.finance_calendar` now exposes the endpoint's pagination controls so callers can page through results themselves. Previously the method issued a single request with no page-size control, so the server's default page cap (historically ~10 events) made even a one-day query look truncated at 10 results. Three optional parameters were added — `count` (max events per page), `offset` (events to skip), and `next` (a new `CalendarPageDirection` enum: `Later` / `Earlier`) — and the response's `next_date` cursor is returned as-is. To retrieve a full window, request a larger `count`, or re-call with the returned `next_date` as `start` until it comes back empty. This is a signature change across every layer (Rust core + blocking, C, C++, Java, Node.js, Python); the new arguments are optional in the languages that support defaults. Reported as longbridge/developers#1265

### Fixed

- **Node.js & Python SDKs:** the Linux `x86_64`/`aarch64` **gnu** native binaries were built directly on the `ubuntu-24.04` CI runner (glibc 2.39), so they required glibc ≥ 2.39 at load time and failed with `ERR_DLOPEN_FAILED` / `GLIBC_2.39 not found` on glibc-2.34 platforms (Amazon Linux 2023, AWS Lambda, Vercel, RHEL 9, Ubuntu 22.04). The gnu builds now target an older glibc baseline — Python wheels build in the `manylinux_2_28` container (glibc 2.28) and the Node.js bindings cross-compile with `@napi-rs/cross-toolchain` (`--use-napi-cross`) — restoring compatibility with current serverless/older-glibc environments. The musl builds and the Java JNI (cross-built) artifacts were already unaffected. Reported as longbridge/developers#811

## [5.1.0] - 2026-09-20

### Breaking changes

- **All SDKs:** `QuoteContext.option_chain_info_by_date` moves off quote socket business command `21` onto the plain HTTP endpoint `GET /v1/gemini/option/option_chain_list` (longbridge/developers#1244), and its return type changes shape. The paired `StrikePriceInfo` (`price` + `call_symbol` + `put_symbol` + `standard`) is **removed** in favour of a flat, one-entry-per-contract `OptionChainContract` (`symbol`, `expiry_date`, `strike_price`, `direction`, `option_type`, `standard_attr`, `days_to_expiry`). Calls and puts are no longer paired by strike, so a strike listed on one side only now yields a single entry instead of an entry with an empty `call_symbol`/`put_symbol`, and callers must filter on `direction` where they used to read the two symbol fields. Two new enums come with it: `OptionExpiryCycleType` (`Unknown` / `Monthly` / `Weekly` / `Quarterly`) for the special expiration cycle — the server's empty `option_type` means a standard monthly option — and `OptionStandardAttr` (`Unknown` / `Normal` / `Old`) marking the legacy contracts left over from a corporate action (e.g. `BABA2261218C10000.US`); both fall back to `Unknown` for an unrecognized server value. The method also gains a `standard_only` parameter that filters those legacy contracts out server-side (positional `bool` in Rust incl. blocking, C, C++ and Java; optional `standardOnly?: boolean` in Node.js; `standard_only: bool = False` in Python) — it is omitted from the query string when false, which the endpoint treats as "return everything". The 30-minute client-side cache of the chain is gone, matching the other HTTP quote endpoints. New types per layer: C `lb_option_chain_contract_t` / `lb_option_expiry_cycle_type_t` / `lb_option_standard_attr_t` (`lb_strike_price_info_t` removed, and `lb_quote_context_option_chain_info_by_date` gains a `bool standard_only` argument before the callback), C++ `quote::OptionChainContract` / `OptionExpiryCycleType` / `OptionStandardAttr`, Java `com.longbridge.quote.OptionChainContract` / `OptionExpiryCycleType` / `OptionStandardAttr` (`StrikePriceInfo` deleted, and `getOptionChainInfoByDate` becomes `getOptionChainInfoByDate(String, LocalDate, boolean)`), Node.js `OptionChainContract` / `OptionExpiryCycleType` / `OptionStandardAttr`, and Python the same three (incl. the `openapi.pyi` stub). `QuoteContext.option_chain_expiry_date_list` is **unchanged** and still uses socket command `20`: the new endpoint requires `expiry_date`, so it cannot enumerate expiry dates, and the gateway path for the replacement expiry-date-list endpoint is not settled upstream yet

### Added

- **All languages:** `MultiLegStrategy` gains `CalendarCallSpread` (`7`) and `CalendarPutSpread` (`8`) — calendar (horizontal) spreads, accepted by `TradeContext.submit_multileg` and reported back on the `multi_leg` field of order queries and the order-changed push. Both are appended after `Strangle`, so the discriminants of the existing variants are unchanged. Added across Rust, C, C++, Java, Node.js, and Python. Documented in longbridge/developers#1251

### Changed

- **All SDKs:** refreshed the option Greek field descriptions on `SecurityCalcIndex` (`calc_indexes`) — `delta` / `gamma` / `theta` / `vega` / `rho` — to match the Calc Index interface documentation. Notably, `theta` is now documented as a per-day value: the server divides the raw annualized value by 365, so the returned `theta` is already daily (previously the doc said the raw value was annualized by 252 and had to be divided by 252). Doc comments only — no field or behaviour changes

## [5.0.0] - 2026-09-14

### Breaking changes

- **All SDKs:** removed `GridContext.submit_strategy_questionnaire` (`POST /v1/record/questionnaire`) and its `SubmitStrategyQuestionnaireOptions` type. The endpoint has been retired; the strategy risk-disclosure record is no longer submitted through the OpenAPI SDK. Removed across Rust (incl. blocking), C, C++, Java, Node.js, and Python bindings
- **All SDKs:** `WarrantStatus` gains an `Unknown` variant (first variant, matching `WarrantType`), and `QuoteContext.warrant_list` now maps an unrecognized status discriminant to it instead of failing. The same placeholder rows that carry an empty `expiry_date` also carry `status: 0`, which no `WarrantStatus` variant matched (`Suspend = 2` / `PrepareList = 3` / `Normal = 4`), so they failed the whole list with `parse field: state: No discriminant in enum WarrantStatus matches the value 0`. Adding a variant shifts the ordinal of the existing ones in the C/C++/Java/Node.js/Python bindings
- **All SDKs:** `WarrantInfo.expiry_date` (`QuoteContext.warrant_list`) is now optional. The server returns an empty `expiry_date` for some warrants, and the strict `[year][month][day]` parse turned that single bad row into a `parse field: expiry_date: the 'year' component could not be parsed` error that failed the **entire** list — observed live on `700.HK`, where one warrant out of 126 (`68463.HK`) discarded the other 125. An unparseable date now yields an absent value instead (Rust `Option<Date>`, Python `Optional[date]`, Node.js `NaiveDate | null`, Java nullable `LocalDate`, C `const lb_date_t*` NULL-when-absent, C++ `std::optional<Date>`)
- **All SDKs:** `FundamentalContext.industry_rank` now takes typed parameters instead of three free-form strings: `market` is the existing `Market` enum, `indicator` is a new `IndustryRankIndicator` (`LeadingGainer` / `TodayTrend` / `Popularity` / `MarketCap` / `Revenue` / `RevenueGrowth` / `NetProfit` / `NetProfitGrowth`) and `sort_type` a new `IndustryRankSortType` (`Single` / `Multi`). The previous string signature accepted anything, and the values it suggested (`"pe_ttm"`, `"desc"`) are not the ones the endpoint defines. `limit` is now omitted from the query when `0` so the server applies its default of 20. New enums in Rust (`longbridge::IndustryRankIndicator` / `IndustryRankSortType`), Java (`com.longbridge.fundamental.IndustryRankIndicator` / `IndustryRankSortType`, and `IndustryRankOptions.market` / `.indicator` / `.sortType` change type), C (`lb_industry_rank_indicator_t` / `lb_industry_rank_sort_type_t`, and `lb_fundamental_context_industry_rank` now takes `lb_market_t` plus the two new enums instead of three `const char*`), and C++ (`fundamental::IndustryRankIndicator` / `IndustryRankSortType`); Python and Node.js do not expose this method
- **All SDKs:** `FundamentalContext.us_financial_statement` now takes a typed `FinancialStatementKind` (`IncomeStatement` / `BalanceSheet` / `CashFlow`) instead of a free-form `kind` string. The endpoint has no "all statements" mode — `kind=ALL`, `kind=all`, and a missing `kind` all come back as an empty `list` — so the type deliberately has no `All` variant and no default, making the unsupported value unrepresentable instead of silently returning nothing. `FinancialReportKind` (used by `financial_report`, whose endpoint does support `ALL`) is unchanged. New enum in Rust (`longbridge::FinancialStatementKind`), Python (`FinancialStatementKind`, incl. `openapi.pyi`), Node.js (`FinancialStatementKind`), and Java (`com.longbridge.fundamental.FinancialStatementKind`); C/C++ do not expose this method
- **All SDKs:** the write methods on `AlertContext` (`add`, `update`, `delete`) and `SharelistContext` (`delete`, `add_securities`, `remove_securities`, `sort_securities`) no longer return the raw server JSON. They now return `()` / `void` / `Promise<void>` — the server response body carried no useful information
- **All SDKs:** `FundamentalContext.ratings` (`GET /v1/quote/ratings`) is temporarily unavailable — the endpoint has been designated 暂不开放 (not yet open) on the server side, so the method has been commented out across every language binding (Rust incl. blocking, Python sync/async + `openapi.pyi` stub, Node.js, Java incl. JNI, C, C++) pending release. The `StockRatings` types remain in place for when it reopens

### Added

- **Rust:** `Signal.status` is now a `SignalStatus` enum (pending / active / deleted / ai-failed / filtered-by-manual / ai-submit-failed), `SignalsResponse.total` is `i32` to match the wire contract, and the `risk_level` / `display_control` fields were dropped — neither is part of the API contract nor served in production
- **Rust:** `SignalContext.security_facts` now returns a typed `SecurityFact` instead of raw JSON — fact id / type / direction, the securities it is about, the factors behind it (with their anomaly test and groups), the data sources, and the natural-language `nl_info`. Adds the `FactType` and `FactDirection` enums, and `FactNlInfo::summary_tags()` / `invest_anal_tags()` / `eli_explain_tags()` for the `{tag, value}` entries the API carries as JSON inside a string
- **Rust:** add `SignalContext` — strategy signals and the catalyst facts behind them. `signals` (`GET /v1/signals`) queries signals with symbol / strategy / catalyst / time-range filters and paging; `signal` (`GET /v1/signals/{signal_id}`) returns one signal including the full strategy analysis in `json_data`; `security_facts` (`GET /v1/facts/security_facts`) lists a security's fact (catalyst) events. Bindings for the other languages are not wired up yet
- **All languages:** add `TradeContext.submit_multileg` (`POST /v1/trade/order/multileg`) — submit a multi-leg option combination order (vertical spreads, straddles, strangles, collars, etc.) whose legs are placed together as a single strategy order. Takes `side`, `order_type` (`LO` or `MO` only), `submitted_quantity`, `strategy` (`MultiLegStrategy`), a list of legs (`symbol` + `ratio_quantity`), and optional `submitted_price` / `remark` / `client_request_id`; returns the existing `SubmitOrderResponse`
- **All languages:** order queries and the order push now expose multi-leg strategy information. `Order` (from `today_orders` / `history_orders`), `OrderDetail` (from `order_detail`), and the `PushOrderChanged` order-changed event gain an optional `multi_leg` field (`MultiLegInfo`) — present only for multi-leg option combination orders — carrying the `strategy`, `strategy_name`, `multileg_id`, `code`, and the combination `legs` (each with `symbol`, `side`, `position`, `ratio_quantity`, `strike_price`, `expire_date`, and `contract_direction`). Adds the `MultiLegStrategy`, `MultiLegPosition`, and `ContractDirection` enums
- **All languages:** add grid-trading support via a standalone `GridContext` — submit / replace / cancel / suspend / restart grid orders, list orders (paged and by IDs), fetch order detail and trigger history, submit the strategy risk-disclosure questionnaire, and query the security (symbol) info (`symbol_info` → `GridSymbolInfo`: name, last price, lot sizes, price-step rules, channel/authorization) needed to build a grid order. Available in the Rust, Python, Node.js, Java, and C/C++ bindings
- **All languages:** `Execution` gains a `side` field (`OrderSide`) — the buy/sell direction of the fill, now returned by the `today_executions`, `history_executions`, and `all_executions` responses

### Changed

- **Rust SDK:** `AlertContext.delete` and `SharelistContext.delete` / `remove_securities` no longer send a request body with their `DELETE` requests. Parameters that previously went in the JSON body now travel as query-string parameters (`AlertContext.delete` → `ids`, `SharelistContext.remove_securities` → `symbols`), and `SharelistContext.delete` (id in the path) sends no body at all — matching the existing `QuoteContext.delete_watchlist_group` convention
- **All SDKs:** `AlertItem.value_map` (`AlertContext.list` / `update`) is now a typed `AlertValueMap` struct instead of a raw JSON value. Exactly one field is populated depending on the alert condition: `price` (an absolute-price threshold) for price alerts, `chg` (a percentage-change threshold) for percentage alerts. `price` is a decimal (Rust `Option<Decimal>`, Python `Optional[Decimal]`, Java nullable `BigDecimal`, Node.js/C/C++ decimal string) and `chg` is a float (Rust `Option<f64>`, Python `Optional[float]`, Java nullable `Double`, Node.js `number`, C `const double*` NULL-when-absent, C++ `std::optional<double>`). Java exposes a new `AlertValueMap` class (`AlertItem.valueMap` is now `AlertValueMap` instead of a JSON string), C a nested `lb_alert_value_map_t` struct, and C++ a nested `AlertValueMap` struct. Previously exposed as an untyped JSON value / JSON string
- **All SDKs:** `CorpActionLive.status` (`FundamentalContext.corp_action`) is now a plain string instead of a raw JSON value. The server may send it as either an integer or a string; it is now normalized to a string (e.g. `"2"`). Previously the JSON-value form produced an inconsistent, quoted string (e.g. `"\"2\""`) in the Python/Node.js/Java/C bindings
- **All SDKs:** rename the `industry_peers` request parameter from `counter_id` to `symbol` for naming consistency (Rust blocking wrapper, Java `IndustryPeersOptions.counterId` → `symbol`, C/C++ parameter name) and the US-series fundamental request parameters likewise. The value has always been the user-facing symbol; only the name changes. Also refreshed doc comments that still said "converted from counter_id" — the SDK no longer performs any symbol↔counter_id conversion
- **All SDKs:** rename the `counter_id` field to `symbol` on `IndustryRankItem` (`FundamentalContext.industry_rank`) and `IndustryPeerNode` (`FundamentalContext.industry_peers`). These now expose the server's `symbol` value directly, matching every other security identifier in the SDK (Java `IndustryRankItem.symbol` / `IndustryPeerNode.symbol`, C `lb_industry_rank_item_t.symbol` / `lb_industry_peer_node_t.symbol`, C++ struct fields)
- **All SDKs:** `IndustryPeersResponse.top` (`FundamentalContext.industry_peers`) is now optional — the server may return `null` when there is no data (Rust `Option<IndustryPeersTop>`, Java nullable `IndustryPeersTop`, C `lb_industry_peers_top_t*` NULL-when-absent, C++ `std::optional<IndustryPeersTop>`). Previously a `null` here caused a deserialization error
- **All SDKs:** `ExecutiveGroup.symbol` (`FundamentalContext.executive`) is now optional — the server may return an empty/absent symbol at the group level (Rust/Python/Node.js `Option<String>` / `Optional[str]`, Java nullable `String`, C empty-string-when-absent, C++ `std::string`)
- **All SDKs:** `TopMoversResponse.next_params` is now a plain pagination-cursor string instead of a raw JSON value/object (Rust `String`, Python `str`, Node.js/Java `string`/`String`, C `const char*`, C++ `std::string`). An empty string means there are no more pages
- **All SDKs:** `FlowItem.executed_timestamp` (portfolio profit-analysis flows) is now a nullable Unix-seconds string instead of a raw JSON value (Rust/Python/Node.js `Option<String>` / `Optional[str]`, Java nullable `String`, C empty-string-when-absent). Previously it was exposed as an untyped JSON value that could be either an integer or a string
- **All SDKs:** `MarketContext.rank_categories` / `lb_market_context_rank_categories` now returns a typed response instead of a raw JSON string. The response contains a list of `RankCategory` (top-level, with `key`/`name`/`sub_categories`) where each `RankSubCategory` carries `key`, `name`, and `market`. The `key` values have the `ib_` prefix stripped so they can be passed directly to `rank_list`. Affects Rust (`RankCategoriesResponse { categories: Vec<RankCategory> }`), Python (`RankCategoriesResponse.categories: List[RankCategory]`), Node.js (`RankCategoriesResponse.categories: RankCategory[]`), Java (`RankCategoriesResponse.categories: RankCategory[]`), C (`lb_rank_categories_response_t` with `lb_rank_category_t*`/`lb_rank_sub_category_t*`), and C++ (`RankCategoriesResponse` struct)
- **Rust SDK:** removed internal `symbol_to_counter_id` / `index_symbol_to_counter_id` conversions from request parameters across `FundamentalContext` (financial\_report, institution\_rating, dividend, forecast\_eps, consensus, valuation, company, shareholder, fund\_holder, corp\_action, invest\_relation, operating, buyback, ratings, business\_segments, etf\_asset\_allocation, and US-series endpoints), `MarketContext` (broker\_holding, broker\_holding\_detail, broker\_holding\_daily, ah\_premium, ah\_premium\_intraday, trade\_stats, constituent), `DCAContext` (list, create, stats, calc\_date), and `AlertContext` (add). These endpoints now send the user-supplied symbol (e.g. `AAPL.US`, `HSI.HK`) directly instead of converting to internal counter-id format (e.g. `ST/US/AAPL`, `IX/HK/HSI`)
- **Rust SDK:** removed remaining `symbol_to_counter_id` conversions from `QuoteContext` (`short_positions`, `option_volume`, `option_volume_daily`, `short_trades`, `us_crypto_overview`), `TradeContext` (`us_query_orders`), `FundamentalContext` (`executive`, `industry_peers`, `valuation_comparison`), `DCAContext` (`check_support`), `SharelistContext` (`add_securities`, `remove_securities`, `sort_securities`), and `PortfolioContext` (`profit_analysis_detail`, `profit_analysis_flows`). All outbound query/body parameters now use the user-supplied symbol string directly
- **Rust SDK:** removed all `counter_id → symbol` response-deserialization conversions. All affected structs (`ExecutiveGroup`, `ShareholderStock`, `FundHolder`, `OperatingFinancial`, `EtfAllocationItem`, `CryptoStaticInfo`, `USOrder`, `USOrderDetail`, `USCryptoEntry`, `USStockEntry`) now read the `symbol` field directly from the server response instead of converting from `counter_id`. The `deserialize_counter_id_as_symbol` helper has been removed from `utils/counter.rs`
- **All SDKs:** `FundamentalContext.valuation_comparison` now sends its peer list as a `comparison_symbols` query array (repeated-key HTTP array) instead of the legacy `comparison_counter_ids`, completing the symbol↔counter_id removal for this endpoint. The client-side `symbol_to_counter_id` stopgap has been removed; the public API is unchanged (it has always taken user symbols). Verified live against production (#581)

### Fixed

- **Rust SDK:** `TradeContext::history_executions` now pages through all results internally via the `page` parameter (the endpoint caps each response at 1000 records) until `has_more` is false, so callers get the complete execution set instead of a silently-truncated first page. Applies to the blocking wrapper and every binding that delegates to it.
- **Python SDK:** reconciled the hand-maintained type stub `python/pysrc/longbridge/openapi.pyi` with the actual PyO3 implementation. Removed phantom methods that did not exist and would raise `AttributeError` when called (`AlertContext.enable`/`disable`, `AsyncQuoteContext.option_volume`/`option_volume_daily`); fixed wrong signatures/return types (`FundamentalContext.macroeconomic_indicators` had dropped its `country`/`keyword` params and had the wrong return type, `macroeconomic` was missing `offset`, `DCAContext.create`/`update` return `DcaCreateResult` not `DcaList`, `DCAContext.pause`/`resume`/`stop` and `SharelistContext.create` return `None`); added missing methods (`QuoteContext.filings` + async, `AlertContext.update`, `DCAContext.update`, `TradeContext.set_on_grid_order_changed` + async); added the three entirely-missing async context classes (`AsyncMarketContext`, `AsyncCalendarContext`, `AsyncPortfolioContext`) plus the missing method surfaces of `AsyncFundamentalContext` and `AsyncContentContext`; and added the missing referenced types (`FilingItem`, `DcaCreateResult`, `MacroeconomicCountry`, `MacroeconomicIndicatorListResponse`, `PushGridOrderChanged`). Type hints only — no runtime/behaviour change to the native module
- **Java SDK:** fixed six JNI methods whose Rust `extern "system"` signature no longer matched the Java `native` declaration, so every call aborted with `java.lang.RuntimeException: JNI call failed` (or read misaligned stack arguments). The Java layer had been migrated to options objects / trimmed argument lists but the Rust JNI side was left in the old positional form. `MarketContext.getRankList` (`RankListOptions`), `QuoteContext.getShortTrades` (`ShortTradesOptions`), `ScreenerContext.getStrategy` (`ScreenerStrategyOptions`), `FundamentalContext.shareholderDetail` (`ShareholderDetailOptions`) and `FundamentalContext.valuationComparison` (`ValuationComparisonOptions`) now read their fields off the options object. Separately, `QuoteContext.getShortPositions` was missing the `count` parameter that the Rust core, Node.js and Python bindings all require — the Rust JNI still expected it, so the call crashed — so `getShortPositions(String symbol)` becomes `getShortPositions(String symbol, int count)`. Reported as longbridge/developers#1249 (`getRankList`)
- **C/C++ SDKs:** every list argument that crosses the FFI boundary now tolerates a null pointer with a zero length. `std::vector::data()` is allowed to return `nullptr` for an empty vector, which is exactly what the C++ binding passes for an omitted list argument, but the C layer fed it straight to `std::slice::from_raw_parts` — undefined behaviour that **aborts the process** under the debug UB checks. Hit live by `QuoteContext::warrant_list` with no filters (`c/src/quote_context/context.rs:784`); all 17 call sites across `quote_context`, `trade_context`, `agent_context`, `alert_context`, and `types` now go through a null-tolerant `slice_from_raw_parts` helper
- **C++ SDK:** `asset::AssetContext` (`statements` / `statement_download_url`) is now actually built and usable. `longbridge.hpp` has always included `asset_context.hpp`, but `cpp/src/asset_context.cpp` was never listed in `cpp/CMakeLists.txt`, so the class was declared to users and then failed to link. It had also never compiled: it included neither `longbridge.h` nor the C declarations, and `statement_download_url` read `res->data` as a `lb_statement_download_url_response_t*` — a type that does not exist anywhere in the C layer, which delivers the URL as a bare `const char*` (the same convention as `QuoteContext::quote_level`). Fixed the include and the callback, and added the file to the build
- **C SDK:** export `lb_statement_item_t` from `longbridge.h`. `CStatementItem` is only reachable through the `void*` async-result pointer, so cbindgen did not emit it and no C or C++ caller could read what `lb_asset_context_statements` returns. Also added the missing `CAssetContext` → `lb_asset_context_t` entry to the cbindgen rename map: every other context type was mapped, so the header exposed the raw Rust name (`const struct CAssetContext *lb_asset_context_new(...)`) while the C++ side forward-declared `lb_asset_context_t`
- **All SDKs:** document that `SubmitMultiLegOrderLeg.ratio_quantity` must be a positive number. A leg's direction comes from the `strategy` plus the order `side`, not from the sign of the ratio; the server rejects a negative or zero ratio with `602001` (`value does not match regex pattern "^([1-9]\\d*(\\.\\d+)?)$"`). Doc comments only — no behaviour or type changes
- **All SDKs:** `FundamentalContext.executive` (`GET /v1/quote/company-professionals`) sent its security in a `symbol` query parameter, but the endpoint expects the plural `symbols` (it takes a comma-separated list). The server silently ignored the unknown parameter and answered with an empty group (`total: 0`, no `symbol`, a `forward_url` missing the security id), so the call appeared to succeed while returning nothing. Verified live against `700.HK` and `AAPL.US`
- **All SDKs:** every optional response field now tolerates an explicit JSON `null`. `#[serde(default)]` alone only covers a *missing* key, so a server that sent `null` for any of ~700 optional fields aborted the whole response with `deserialize response body error: invalid type: null`. All `#[serde(default)]` response fields across every module (quote, trade, fundamental, market, dca, alert, sharelist, portfolio, calendar, content, screener, agent) now map `null` to the field's default value. First observed live as `institution_rating_detail` `"target"/"evaluate": null` (symbols without analyst coverage) and `us_company_dividends` `"recent_dividends": null` (no trailing dividends). No field types changed, so the language bindings are unaffected
- **All languages:** the AI Agent streamed conversation no longer errors mid-run when the server sends an explicit `"outputs": null`. `WorkflowFinishedPayload.outputs`, `NodeToolUseFinishedPayload.outputs`, and `SubagentFinishedPayload.outputs` were annotated `#[serde(default)]`, which only covers a *missing* key, not an explicit `null` — so a `workflow_finished` / `node_tool_use_finished` / `subagent_finished` event carrying `null` outputs failed to deserialize and aborted the whole event stream (`invalid type: null, expected struct WorkflowOutputs`). These fields now map `null` to the type's default
- **All languages:** likewise, list-typed fields on the streamed AI Agent event payloads no longer error on an explicit `null` (`invalid type: null, expected a sequence`). `tip_chips` (on the node / subagent / agent-tool `*_started` payloads), `WorkflowFinishedPayload.process_data`, and `SubagentStartedPayload.tools` were `#[serde(default)]`, which does not accept an explicit `null`; they now deserialize `null` to an empty list
- **All languages:** clarified that `CompanyOverview.employees` is typed as a **string** (not an integer) across all SDK languages — the Longbridge API returns this field as a JSON string (e.g. `"10000"`). Doc comments have been updated to make this explicit and prevent downstream tools from incorrectly treating the value as an integer

## [4.5.0] - 2026-08-14

### Added

- **All languages:** add `AgentContext.public_agents` (`GET /v1/ai/agents`) — list all publicly available Agents on the platform (the Explore catalog). Unlike `agents`, it is not scoped to a Workspace and returns every published, publicly-shared Agent. Takes the same optional `page` / `limit` / `name` parameters and returns the existing `AgentsResponse`
- **All languages:** add optional `parent_message_id` parameter to the AI Agent `conversation` and `conversation_streamed` methods — pass the `message_id` from a previous response to attach a follow-up message after the specified one, keeping the message stream in order. Only valid together with `chat_uid`; must not be set for a new conversation
- **All languages:** the AI Agent SDK now surfaces several response fields it previously dropped or modeled incompletely (Rust, Python, Node.js, Java, and C/C++ bindings):
  - `ConversationResponse.further_questions` — the "you might also ask" follow-up suggestions carried in the `workflow_finished` event's `outputs`
  - `Reference` now captures the full source payload the server sends — `original_index`, `ref_type` (wire `type`), `id`, and the nested `content` (raw JSON; JSON string in C/C++/Java). Previously only a flat `{index, title, url}` was modeled, so `title`/`url` came back empty for real references and `source`/`description`/`published_at`/… were lost entirely. Applies wherever references appear (`ConversationResponse.references`, `message` / `node_tool_use_finished` / `workflow_finished` outputs)
  - `ChatStartedPayload` now carries `chat_id`, `error`, and `error_message` (present on the wire, mirroring `ChatFinishedPayload`)
  - `Interrupt` now exposes `interactions` — a list of `HumanInteraction` (tool call id, interrupt id, interaction type, tool name, questions, and the raw tool arguments) — and `QuestionOption` now exposes `label`. A `null` `questions` / `interactions` list is accepted and deserialized as an empty list instead of erroring

### Changed

- **All languages:** every `HttpClient` now shares a single process-wide `reqwest::Client` (connection pool, DNS cache and TLS state) instead of creating its own. Each SDK context previously built two independent connection pools, so a process that churns thousands of short-lived contexts spun up thousands of pools; they now all share one. `reqwest::Client` is internally reference-counted, all requests target the same OpenAPI host, and auth is applied per-request, so sharing is both correct and far cheaper

### Fixed

- **All SDKs:** the background reconnect loop in `TradeContext` / `QuoteContext` now stops when the context is dropped. Previously the reconnect loop never observed the shutdown signal, so a context dropped (e.g. evicted from a connection cache) while its server was unreachable would keep reconnecting forever, leaking the task, its HTTP client and connection pool, and the WebSocket state. Under long-running, high-churn workloads (many short-lived contexts) these zombie tasks accumulated and slowly exhausted memory. The reconnect loop now races each attempt against a shutdown channel that closes as soon as the owning context is dropped, so teardown is immediate even mid-reconnect
- **Java SDK:** `AlertContext` now exposes `update(AlertItem)` — matching the other language SDKs — instead of the never-implemented `enable(String)` / `disable(String)` convenience methods (whose native functions had no JNI implementation and threw `UnsatisfiedLinkError`). Enable/disable an alert by fetching it from `list()`, setting `item.enabled`, and calling `update(item)`. The orphaned `alertContextUpdate` native binding is now wired up
- **Java SDK:** six `FundamentalContext` methods now work — `getIndustryRank`, `getIndustryPeers`, `getBusinessSegments`, `getBusinessSegmentsHistory`, `getFinancialReportSnapshot`, and `getInstitutionRatingViews`. Their native methods were declared and called but had no JNI implementation (calling them threw `UnsatisfiedLinkError`), and their result types were not registered for class-ref init. Added the missing JNI functions and registered the corresponding result classes
- **Java SDK:** `FundamentalContext.getIndustryRank` and `getIndustryPeers` now work. The native methods were declared and called but had no JNI implementation (calling them threw `UnsatisfiedLinkError`), and their result types were not registered for class-ref init. Added the missing `fundamentalContextGetIndustryRank` / `fundamentalContextGetIndustryPeers` JNI functions and registered the `IndustryRank*` / `IndustryPeers*` classes
- **All languages:** the background reconnect loop in `TradeContext` / `QuoteContext` now stops when the context is dropped. Previously the reconnect loop never observed the shutdown signal, so a context dropped (e.g. evicted from a connection cache) while its server was unreachable would keep reconnecting forever, leaking the task, its HTTP client and connection pool, and the WebSocket state. Under long-running, high-churn workloads (many short-lived contexts) these zombie tasks accumulated and slowly exhausted memory. The reconnect loop now races each attempt against a shutdown channel that closes as soon as the owning context is dropped, so teardown is immediate even mid-reconnect
- **Java SDK:** invalid arguments passed across the JNI boundary no longer crash the JVM (process abort / core dump). Previously a Rust `panic!`/`unwrap`/`expect` in the value conversions unwound across the `extern "system"` boundary and aborted the whole process. These cases now throw a catchable `java.lang.IllegalArgumentException` instead:
  - a `null` or unrecognized constant passed for any enum argument (e.g. `Language`, `OrderSide`, `OrderType`, `Period`, `Market`, `AdjustType`, …)
  - a `null` `BigDecimal` / `LocalDate` / `LocalTime` / `OffsetDateTime` / `String` argument, or an out-of-range date/time, an out-of-range/non-representable decimal, or a non-UTF-8 string
  - `jni_result` now preserves an already-pending Java exception instead of throwing a second one
- **Java SDK:** background callback threads (async request completions and quote/trade push events) no longer abort the JVM on failure. Previously a failed `unwrap` while attaching the tokio worker thread to the JVM, or while converting a result/push payload to a Java object, would panic and crash the whole process; these paths now fail gracefully (the affected callback/event is skipped or delivered as an error). `JniError::throw` no longer calls `FatalError` (which aborts the JVM) as a fallback, and `into_error_object` no longer panics if the error object cannot be built
- **Java SDK:** native-handle-backed objects (`Config`, `HttpClient`, `OAuth`, and every `*Context`, including `AgentContext`) are now memory-safe under concurrent use and close. Previously `close()` freed the handle unconditionally and instance methods dereferenced it without synchronization, so a second/concurrent `close()` (double `Box::from_raw` — a double-free) or a method call racing `close()` (use-after-free) could corrupt the heap and crash the JVM (native `SIGSEGV`) — a race easily hit when handles are pooled and evicted on a background thread (e.g. a Caffeine cache) while worker threads still use them. Now `close()` is idempotent and, together with every instance method that passes a handle across the JNI boundary, `synchronized`, so the two are mutually exclusive; async methods clone the (`Arc`-backed) handle before spawning so an in-flight request keeps it alive, and the cross-object factories (`TradeContext.create(config)`, `Config.fromOAuth(oauth)`, `HttpClient.fromOAuth(oauth)`, …) hold the source handle's monitor while reading it. Any call made after — or losing the race with — `close()` now throws a catchable `IllegalStateException` instead of dereferencing freed memory

## [4.4.3] - 2026-07-30

### Fixed

- **All languages:** fix `option_volume` and `option_volume_daily` response deserialization — actual API fields (`c`/`p` for real-time; `underlying_counter_id`, `total_*` for daily) now correctly mapped; `underlying_counter_id` converted to user-facing symbol; `OptionVolumeStats` simplified to `symbol`, `call_volume`, `put_volume`; `OptionVolumeDailyStat` gains `symbol`, `total_volume`, `total_open_interest` and removes fields not returned by the API

### Changed

- **Node.js SDK:** remove musl (x86_64-unknown-linux-musl) target support

## [4.4.2] - 2026-07-30

### Added

- **All languages:** corrected `OptionVolumeStats` and `OptionVolumeDailyStat` to match the actual API response — fields now are `symbol`, `call_volume`, `put_volume`, `call_open_interest`, `put_open_interest`, `pc_vol` (f32/float), `pc_oi` (f32/float); `OptionVolumeDaily` gains a top-level `symbol` field; `OptionVolumeDailyStat` date field renamed from `timestamp` to `date` (YYYY-MM-DD string)
- **Python SDK:** added missing `option_volume` and `option_volume_daily` stub definitions to `openapi.pyi` — `QuoteContext` and `AsyncQuoteContext` now expose correct signatures and docstrings for these methods
- **All languages:** attached order (take-profit / stop-loss) support for `submit_order` and `replace_order`
  - New types: `AttachedOrderType` (`ProfitTaker` / `StopLoss` / `Bracket`), `AttachedOrderDetail`, `SubmitAttachedParams`, `ReplaceAttachedParams`
  - `SubmitOrderOptions` / `ReplaceOrderOptions`: new `attached_params` field
  - `GetTodayOrdersOptions`: new `is_attached` flag — when combined with `order_id`, treats `order_id` as an attached sub-order ID for lookup (has no effect without `order_id`)
  - `Order` / `OrderDetail`: new `attached_orders: Vec<AttachedOrderDetail>` field
  - New method `order_detail_attached(order_id)` — queries detail for an attached order by its own ID
  - `order_detail` now accepts `GetOrderDetailOptions` (with optional `is_attached` flag) in addition to a plain order ID string
  - `cancel_order` gains an `is_attached` flag to cancel an attached sub-order by its own order ID (Rust: `CancelOrderOptions`; Python: `is_attached` keyword arg; Node.js: optional `isAttached` param; C++/Java: `is_attached` overload/default parameter; C: new `lb_trade_context_cancel_order_attached`)

### Breaking changes

- **All languages:** `OrderDetail.charge_detail` is now `Option<OrderChargeDetail>` (previously non-optional). Attached orders return `null` for this field; callers must handle the absent case.
- **C SDK:** `lb_order_detail_t` gains a new `has_charge_detail: bool` field before `charge_detail`. Existing binaries must be recompiled; code that reads `charge_detail` directly should check `has_charge_detail` first.

## [4.4.1] - 2026-07-22

### Added

- **All languages:** paper trading mode support via `Config`.

### Changed

- **All languages:** `all_executions` temporarily disabled pending API availability.

### Fixed

- **Rust:** preserve the status, trace ID, headers, and raw body of non-OpenAPI HTTP error responses instead of reducing them to a status code.

## [4.4.0] - 2026-07-20

### Added

- **All languages:** **US market APIs** — 14 new interfaces for US-region accounts (requires `us_` token):
  - Fundamental: `us_company_overview`, `us_valuation_overview`, `us_financial_overview`, `us_financial_statement`, `us_key_financial_metrics`, `us_analyst_consensus`, `us_etf_dividend_info`, `us_company_dividends`, `us_etf_files`
  - Quote: `us_crypto_overview` (e.g. `BTCUSD.BKKT`)
  - Trade: `us_asset_overview`, `us_realized_pl`, `us_query_orders`, `us_order_detail`
- **All languages:** **DC-region routing** — `x-dc-region` header auto-derived from token prefix (`us_` → US, others → AP)
- **All languages:** `submit_order` gains optional `client_request_id` for idempotency control.
- **All languages:** new `all_executions` (`GET /v3/trade/execution/all`) with pagination.
- **All languages:** `OutsideRTH` enum gains `OptionPreMarket` for overnight option orders.

### Changed

- **All languages:** `OrderTag` enum: `GTC` renamed to `Gtc`; undocumented variants removed.

## [4.3.3] - 2026-06-26

### Added

- **Rust:** `market::TradeStatus` models `/v1/quote/market-status` trade status codes, including engine-compatible normalization and display helpers.

### Fixed

- **All languages:** corrected market trade status documentation and aligned `market::TradeStatus` with the status definition table, including code `2001` and the `123`/`1009`/`1010` display names.
- **All languages:** `macroeconomic` detail endpoint now populates `info.periodicity` and `info.importance` (`frequence`/`importance` fields added to `V2MacroIndicatorDetail`).

## [4.3.2] - 2026-06-13

### Added

- **All languages:** `macroeconomic_indicators` gains `keyword` parameter for fuzzy name filtering
- **All languages:** `macroeconomic` switches to `GET /v2/quote/macrodata/{id}`, defaults to `sort=desc`

### Changed

- `MacroeconomicIndicator.name` / `.describe`: `MultiLanguageText` → `string`
- `Macroeconomic.unit` / `.unit_prefix`: `MultiLanguageText` → `string`

## [4.3.1] - 2026-06-12

### Added

- **All languages:** `FundamentalContext` gains `macroeconomic_indicators(country, offset, limit)` — list macroeconomic indicators via `GET /v1/quote/macrodata`; filter by country (`MacroeconomicCountry::HongKong / China / UnitedStates / EuroZone / Japan / Singapore`); response includes `count` (total matching)
- **All languages:** `FundamentalContext` gains `macroeconomic(indicator_code, start_date, end_date, offset, limit)` — historical data for a specific indicator via `GET /v1/quote/macrodata/{indicator_code}`; `start_date` / `end_date` accept `"YYYY-MM-DD"` strings; response includes `count` (total data points)
- New types: `MultiLanguageText`, `MacroeconomicCountry`, `MacroeconomicImportance`, `MacroeconomicIndicator`, `MacroeconomicIndicatorListResponse`, `Macroeconomic`, `MacroeconomicResponse`

### Fixed

- `MacroeconomicIndicator.describe` / `name` / `MacroeconomicResponse.info`: handle `null` responses from API without deserializing error

## [4.3.0]

### Added

- **All languages:** `FundamentalContext` gains `etf_asset_allocation(symbol)` — queries `GET /v1/quote/etf-asset-allocation` for ETF asset allocation grouped by element type (`Holdings` / `Regional` / `AssetClass` / `Industry`); returns `AssetAllocationResponse` with report date, position ratios, localized names, and per-holding detail
- **Rust:** new public `longbridge::counter` module — `symbol_to_counter_id`, `index_symbol_to_counter_id`, `counter_id_to_symbol`, and `is_etf`, backed by the embedded ETF + index + warrant directory, so downstream consumers (CLI / MCP) no longer need their own copies
- **Rust:** `QuoteContext` gains `symbol_to_counter_ids(symbols)` (batch conversion via `POST /v1/quote/symbol-to-counter-ids`) and `resolve_counter_ids(symbols)` (local-first resolution with remote fallback) — remotely resolved entries are persisted to `~/.longbridge/cache/counter-ids.csv` (one counter_id per line, override the directory with `LONGBRIDGE_CACHE_DIR`) and consulted by subsequent `counter` lookups, so symbols missing from the embedded directory (e.g. newly listed ETFs) resolve correctly after the first query

### Changed

- `symbol_to_counter_id` now also consults the embedded index and warrant directories — e.g. `HSI.HK` → `IX/HK/HSI`, `10005.HK` → `WT/HK/10005`; leading zeros are stripped from numeric `.HK` codes (`00700.HK` → `ST/HK/700`, A-share codes are kept verbatim)

### Fixed

- Refreshed the embedded US ETF list (4574 → 7250 entries, from the instrument-management export) and added index (648) + warrant (17693) directories — newer ETFs (e.g. `DRAM.US`) were resolved to `ST/...` instead of `ETF/...` counter IDs, breaking ETF-specific APIs such as `etf_asset_allocation`

## [4.2.2]

### Fixed

- **All languages:** `CalendarEventsResponse` now exposes `next_date` cursor — callers can pass it as `start` (with the same `end`) to fetch the next page of `/v1/quote/finance_calendar` results
- **All languages:** `CalendarEventInfo.symbol` now returns standard symbol format (e.g. `CRM.US`) instead of raw `counter_id` format (e.g. `ST/US/CRM`)

## [4.2.1]

### Changed

- `ScreenerContext`: screener endpoints migrated to `/v1/quote/ai/screener/*`; `screener_recommend_strategies` / `screener_user_strategies` now accept a `market` parameter; `screener_search` accepts typed `ScreenerCondition` objects (Mode B) instead of raw strings

### Fixed

- `OperatingFinancial`: renamed `counter_id` → `symbol` (converts `ST/US/AAPL` → `AAPL.US`)

## [4.2.0]

### Added

- 19 new APIs: `FundamentalContext` +9, `QuoteContext` +1 (`short_trades`), `MarketContext` +3, new `ScreenerContext` +5 — see PR [#526](https://github.com/longbridge/openapi/pull/526), [#527](https://github.com/longbridge/openapi/pull/527)
- **Rust:** `OAuthBuilder` gains `TokenStorage` trait for custom token persistence

### Changed

- `short_positions` unified for HK+US; typed structs with RFC 3339 timestamps
- `top_movers`, `rank_list`, `valuation_comparison`: typed structs, `counter_id` → symbol, RFC 3339 timestamps

### Breaking changes

- `stock_events` → `top_movers`; `StockEventsResponse` → `TopMoversResponse`
- `hk_short_positions` removed; use `short_positions(symbol, count)`
- `ShortPositionsResponse`, `ShortTradesResponse`, `TopMoversResponse`, `RankListResponse`, `ValuationComparisonResponse` changed from raw JSON to typed structs

# [4.1.0]

## Breaking changes

- **All languages (Rust, Python, Node.js, Java, C, C++):** `AlertContext::enable()` and `AlertContext::disable()` have been replaced by a single `AlertContext::update(item, enabled)` method. Pass the `AlertItem` from `list()` directly — `enabled = true` enables, `enabled = false` disables. This fixes `invalid frequency` / `invalid indicator id` API errors caused by the old methods sending incomplete fields.

# [4.0.6]

## Added

- **All languages (Rust, Python, Node.js, Java, C, C++):** Seven new context types covering all major data APIs:
  - `FundamentalContext` — financial reports, analyst ratings, dividends, EPS forecasts, consensus estimates, valuation (PE/PB/PS), industry valuation, company overview, executives, shareholders, fund holders, corporate actions, investor relations, operating reports, buyback data, stock ratings.
  - `MarketContext` — market status, broker holding (top/detail/daily), A/H premium (klines/intraday), trade statistics, market anomalies, index constituents.
  - `CalendarContext` — finance calendar (earnings, dividends, splits, IPOs, macro data, market closures, meetings, mergers).
  - `PortfolioContext` — exchange rates, P&L analysis (summary/detail/by-market/flows).
  - `AlertContext` — price alert management (list/add/delete/enable/disable).
  - `DCAContext` — dollar-cost-averaging plan management (list/create/update/pause/resume/stop/history/stats/check-support/calc-date/set-reminder).
  - `SharelistContext` — community sharelist management (list/detail/popular/create/delete/add-securities/remove-securities/sort-securities).
- **All languages:** `QuoteContext` gains `short_positions`, `option_volume`, `option_volume_daily`, and `update_pinned`.
- **All languages:** `ContentContext` gains `topic_detail`, `list_topic_replies`, and `create_topic_reply`.
- **Rust:** `Config::header(key, value)` builder method for injecting custom HTTP/WebSocket headers.
- **All languages (Rust, Python, Node.js, Java, C, C++):** Restore `Config::refresh_access_token` (and `refresh_access_token_blocking` in Rust). Refreshes the access token via the Longbridge token-refresh API. Only available with **Legacy API Key** authentication (`Config::from_apikey`); not supported in OAuth 2.0 mode.

## Changed

- **All languages:** Method parameters now use typed enums instead of raw integers: `DCAFrequency`, `DCAStatus`, `AlertCondition`, `AlertFrequency`, `CalendarCategory`, `FinancialReportKind`, `FinancialReportPeriod`, `BrokerHoldingPeriod`, `AhPremiumPeriod`.
- **All languages:** Response struct fields are typed enums where applicable: `DcaPlan.status` / `invest_frequency` / `market`, `MarketTimeItem.market`, `FlowItem.direction`, `ProfitSummaryInfo.asset_type`, `InstitutionRatingSummary.recommend`.
- **All languages:** All SDK responses are fully typed structs — no method returns a raw JSON string.
- **All languages:** Monetary/numeric fields use `Decimal`/`Option<Decimal>` (Rust) or `BigDecimal` (Java). Non-parseable values such as `""` or `"--"` deserialize as `None`/`null`.

## Fixed

- **Rust:** Fix incorrect cache expiry checks in `QuoteContext`.

# [4.0.6]

## Added

- **All bindings:** `ContentContext` adds two new methods (Rust, Go, C, C++, Java, Python, Node.js):
  - `my_topics(opts)` — get topics created by the current authenticated user, with optional page/size/topic_type filtering.
  - `create_topic(opts)` — create a new topic; returns the topic ID (`String`) on success.
- **All bindings:** New types `OwnedTopic`, `MyTopicsOptions`, and `CreateTopicOptions` to support the above methods.
- **Python:** Added type stubs (`openapi.pyi`) for `ContentContext`, `AsyncContentContext`, `OwnedTopic`, `TopicReply`, `TopicAuthor`, and `TopicImage`.

## Fixed

- **C++:** `create_topic` callback now correctly yields `std::string` (topic ID) instead of `OwnedTopic`.

# [4.0.5]

## Changed

- **All bindings:** `QuoteContext::new` / `TradeContext::new` / `ContentContext::new` are now synchronous and infallible — no more `await`, `.get()`, or callback at construction time. The WebSocket connection is established lazily on first use.
- **All bindings:** `member_id`, `quote_level`, and `quote_package_details` are now async methods (were previously sync fields/properties).
- **Rust:** A single global Tokio runtime is shared across all SDK components; per-binding runtimes removed.

## Performance

- Reduced connection latency by ~1.3 s by fixing a geo-probe cache issue and a WebSocket rate-limiter initialisation bug.
- Quote: trading days are now loaded lazily on first use instead of eagerly at connect time.

## Fixed

- OAuth token refresh now triggers at 5 minutes before expiry instead of only after expiry, preventing a blocking refresh on the first API call.
- CN region detection updated to use a new probe endpoint.

# [4.0.4]

## Fixed

- **Rust:** Fix copy-paste field mapping bugs in `TryFrom<quote::FilterWarrant> for WarrantInfo` where `strike_price`, `itm_otm`, `implied_volatility`, `delta`, `effective_leverage`, `conversion_ratio`, and `balance_point` were incorrectly mapped to `last_done`. ([#485](https://github.com/longbridge/openapi/pull/485))

# [4.0.3]

## Changed

- Migrate OAuth base URL from `openapi.longbridgeapp.com` to `openapi.longbridge.com`.
- Migrate CN endpoint URLs from `longportapp.cn` to `longbridge.cn`.
- Change OAuth token storage path from `~/.longbridge-openapi/` to `~/.longbridge/openapi/`.
- Update all README docs to use `openapi.longbridge.com` for OAuth registration endpoints.
- Update proto submodule with latest upstream changes (URL migration in proto comments).

# [4.0.2]

## Added

- **All bindings:** New `ContentContext` (Rust, C, C++, Java, Python, Node.js) with two methods:
  - `topics(symbol)` — get discussion topics for a security.
  - `news(symbol)` — get news list for a security.
- **Quote API:** `QuoteContext.filings(symbol)` — get regulatory filings for a security. Available in all bindings (Rust, C, C++, Java, Python, Node.js).
- **MCP server:** Expose `news`, `topics`, and `filings` as MCP tools.

# [4.0.1]

## Fixed

- **Python:** Fix `str()` on enum fields (e.g. `CashFlow.direction`, `Subscription`, `OptionDirection`) causing a hang/deadlock by registering previously missing types in the quote and trade modules. ([#476](https://github.com/longbridge/openapi/issues/476))

# [4.0.0]

## Added

- **OAuth 2.0** authentication for all language bindings (Rust, C, C++, Java, Python, Node.js). Use `OAuthBuilder` to run the browser flow; pass the resulting `OAuth` handle to `Config::from_oauth()`. Tokens are persisted under `~/.longbridge/openapi/tokens/<client_id>` and reused; the browser is only opened when no valid token exists.

- **Python — async callbacks:** `AsyncQuoteContext` and `AsyncTradeContext` accept async callbacks for `set_on_quote`, `set_on_depth`, `set_on_brokers`, `set_on_trades`, `set_on_candlestick`, and `set_on_order_changed`. If a callback returns a coroutine, the SDK schedules it on the asyncio loop. Sync callbacks still work as before.
- **Python — `loop_` parameter:** `AsyncQuoteContext.create()` and `AsyncTradeContext.create()` take an optional `loop_` argument. When using async callbacks, pass `loop_=asyncio.get_running_loop()` so the SDK can schedule coroutines with `asyncio.run_coroutine_threadsafe`. Omit `loop_` when using only sync callbacks.

## Breaking changes

- **Rust:** `Config::new` → `Config::from_apikey`, `Config::from_env` → `Config::from_apikey_env`; removed `Config::refresh_access_token` and `Config::refresh_access_token_blocking`.
- **C/C++:** `lb_config_new` → `lb_config_from_apikey`, `lb_config_from_env` → `lb_config_from_apikey_env`, removed `lb_config_refresh_access_token`; `lb_http_client_new` → `lb_http_client_from_apikey`, `lb_http_client_from_env` → `lb_http_client_from_apikey_env`.
- **Java:** `Config.fromEnv()` → `Config.fromApikeyEnv()`, removed `Config.refreshAccessToken()`.
- **Python:** `Config.from_env()` → `Config.from_apikey_env()`, removed `Config.refresh_access_token()`; `HttpClient.from_env()` → `HttpClient.from_apikey_env()`.
- **Node.js:** `Config.fromEnv()` → `Config.fromApikeyEnv()`.

# [3.0.22]

- python: add asyncio support for quote, trade, and HTTP client; existing sync API unchanged.
- rust: fix incorrect field mapping in `WarrantInfo` for warrant filter API.

# [3.0.21]

- java-sdk: fix `limit_depth_level` and `trigger_count` being correctly passed and read as `Integer` in submit/replace order options and order detail.

# [3.0.20]

- add `limit_depth_level`, `trigger_count`, `monitor_price` to `OrderDetail`, 'Order' types.
- add support specify `limit_depth_level`, `trigger_count`, `monitor_price` when placing order.

# [3.0.18] 2025-11-13

- add `US_VIX` market definition.
- python: add support Python `3.14`.

# [3.0.17] 2025-10-22

- fix candlesticks (K-line) might be generated incorrectly in certain situations.
- fix parsing `OrderDetail` may fail in certain situations.

# [3.0.16] 2025-10-20

- add `SecurityBoard.SPXIndex` and `SecurityBoard.VIXIndex`.

# [3.0.15] 2025-10-13

- add `ErrorKind` enum to represent error kinds.

# [3.0.14] 2025-09-05

- fix candlesticks (K-line) might be generated incorrectly in certain situations.

# [3.0.13] 2025-08-22

- fix [#298](https://github.com/longbridge/openapi/issues/298)

# [3.0.12] 2025-08-08

- add `trade_session` for query all session intraday.
- add `Market.Crypto`.
- fix subscription index K-line.

# [3.0.10] 2025-07-27

- python: fix unable to import SecurityBoard

# [3.0.9] 2025-07-24

- A connection limit exceeded error occurred while creating an OTP.

# [3.0.8] 2025-07-15

- fix: subscribe candlesticks with `Period::Day`.

# [3.0.7] 2025-06-09

- add `AccountBalance.frozen_transaction_fees`
- fix(nodejs): correct condition for disabling quote package printing [#230](https://github.com/longbridge/openapi/pull/230)

# [3.0.6] 2025-06-02

- fix: Add missing types register [#226](https://github.com/longbridge/openapi/pull/226)

# [3.0.4] 2025-05-15

- java-sdk: rename `QuoteContext.securityList` to `QuoteContext.getSecurityList`
- java-sdk: add `QuoteContext.getMarketTemperature` and `QuoteContext.getHistoryMarketTemperature` methods

# [3.0.3] 2025-05-14

- fix [#213](https://github.com/longbridge/openapi/issues/213)

# [3.0.1] 2025-05-13

- fix [#212](https://github.com/longbridge/openapi/issues/212)

# [3.0.0] 2025-05-13

- add support extended hours candlesticks
- add market temperature api
- add support use environment variable `LONGBRIDGE_LANGUAGE` to set the response language
- java-sdk: add `QuoteContext.getCapitalDistribution` method
- fix [#208](https://github.com/longbridge/openapi/issues/208)

# [2.1.8] 2025-01-27

- add `log_path` field to `Config`

# [2.1.6] 2025-01-10

- add support for more candlesticks periods
- add PushQuote.current_volume, PushQuote.current_turnover

# [2.1.5] 2024-12-21

- Add `PushCandlestick.is_confirmed` field.

# [2.1.0] 2024-11-14

- Update candlesticks rule.

# [2.0.5] 2024-11-16

- Add Serialize/Deserialize to response types.

# [2.0.4] 2024-11-15

- Add `LONGBRIDGE_PRINT_QUOTE_PACKAGES` environment variable to enable printing the opened quote packages when connected to the server, default is `true`.

# [2.0.3] 2024-11-14

- Changed the `time` parameter of `Quote.history_candlesticks_by_offset` method to be optional.

# [2.0.2] 2024-10-31

- [python] Change `TradeStatus.SuspendTrade` to `TradeStatus.Suspend` in pyi.

# [2.0.1] 2024-10-22

- Returns the most recent historical candlesticks after subscribing to the candlesticks.

# [2.0.0] 2024-10-09

### Added

- Print the opened quote packages when connected to the server.
- Add `EstimateMaxPurchaseQuantityOptions.fractional_shares` field, sets to `true` to get the maximum fractional share buying power.
- The quantity type in the trading API has changed from `int` to `Decimal`.

# [1.0.32] 2024-08-28

- make Depth.price to optional type

