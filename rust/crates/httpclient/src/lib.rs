//! Longbridge OpenAPI HTTP client

#![forbid(unsafe_code)]
#![deny(unreachable_pub)]
#![cfg_attr(docsrs, feature(doc_cfg))]
#![warn(missing_docs)]

pub mod account;
mod client;
mod config;
mod error;
mod qs;
mod request;
mod signature;
mod timestamp;

pub use client::HttpClient;
pub use config::{AuthConfig, HttpClientConfig};
pub use error::{
    HttpClientError, HttpClientResult, HttpError, INVALID_ARGUMENT_CODE, RECORD_NOT_FOUND_CODE,
    SIGNALS_NOT_AVAILABLE_CODE, SIGNALS_NOT_AVAILABLE_MESSAGE,
};
pub use eventsource_stream::Event as SseEvent;
pub use longbridge_geo::{DC_REGION_HEADER, DcRegion, is_cn};
pub use qs::QsError;
pub use request::{FromPayload, Json, RequestBuilder, ToPayload};
pub use reqwest::Method;
