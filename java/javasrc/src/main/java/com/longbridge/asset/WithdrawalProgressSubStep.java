package com.longbridge.asset;

import java.time.OffsetDateTime;

/**
 * One sub-step of a withdrawal progress step.
 */
public class WithdrawalProgressSubStep {
    private String node;
    private String title;
    private OffsetDateTime time;

    /**
     * Returns the node key, as returned by the server.
     *
     * @return the node key, as returned by the server
     */
    public String getNode() {
        return node;
    }

    /**
     * Returns the title.
     *
     * @return the title
     */
    public String getTitle() {
        return title;
    }

    /**
     * Returns the time the sub-step happened.
     *
     * @return the time the sub-step happened
     */
    public OffsetDateTime getTime() {
        return time;
    }

    @Override
    public String toString() {
        return "WithdrawalProgressSubStep [" + "node=" + node + ", " + "title=" + title + ", " + "time=" + time + "]";
    }
}
