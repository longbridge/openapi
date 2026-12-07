package com.longbridge.fundamental;

/**
 * Valuation ratio distributions for an industry, used for percentile ranking.
 *
 * @deprecated the industry valuation distribution API is being taken offline; this will be removed in the next major version.
 */
@Deprecated
public class IndustryValuationDist {
    /** PE ratio distribution within the industry. */
    public ValuationDist pe;
    /** PB ratio distribution within the industry. */
    public ValuationDist pb;
    /** PS ratio distribution within the industry. */
    public ValuationDist ps;
}