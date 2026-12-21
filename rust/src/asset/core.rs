use percent_encoding::{AsciiSet, NON_ALPHANUMERIC, utf8_percent_encode};

pub(crate) const GET_STATEMENT_DATA_LIST_PATH: &str = "/v1/statement/list";
pub(crate) const GET_STATEMENT_DATA_DOWNLOAD_URL_PATH: &str = "/v1/statement/download";
pub(crate) const BANK_CARDS_PATH: &str = "/v2/account/bank-cards";
pub(crate) const EDDA_STATUS_PATH: &str = "/v1/account/edda-status";
pub(crate) const STOCK_TRANSFERS_IN_PATH: &str = "/v1/account/stock-transfers/in";
pub(crate) const STOCK_TRANSFERS_OUT_PATH: &str = "/v1/account/stock-transfers/out";
pub(crate) const REWARDS_PATH: &str = "/v1/account/rewards";
pub(crate) const COUPONS_PATH: &str = "/v1/account/cards";
pub(crate) const COUPON_ORDERS_PATH: &str = "/v1/account/card-orders";
pub(crate) const DEPOSITS_PATH: &str = "/v1/account/deposits";
pub(crate) const WITHDRAWALS_PATH: &str = "/v1/account/withdrawals";

/// Characters left as they are in a record ID path segment; everything else
/// (`/`, `.`, `%`, `?`, …) is percent-encoded, so an ID always stays one
/// segment of the path it is put in.
const RECORD_ID: &AsciiSet = &NON_ALPHANUMERIC.remove(b'-').remove(b'_');

/// `GET /v1/account/deposits/{id}`
pub(crate) fn deposit_detail_path(id: &str) -> String {
    format!("{DEPOSITS_PATH}/{}", utf8_percent_encode(id, RECORD_ID))
}

/// `GET /v1/account/withdrawals/{id}`
pub(crate) fn withdrawal_detail_path(id: &str) -> String {
    format!("{WITHDRAWALS_PATH}/{}", utf8_percent_encode(id, RECORD_ID))
}
