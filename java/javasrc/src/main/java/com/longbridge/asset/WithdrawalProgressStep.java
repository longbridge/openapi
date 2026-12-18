package com.longbridge.asset;

import java.time.OffsetDateTime;
import java.util.Arrays;

/**
 * One step of a withdrawal's progress (applied, reviewed, remitted, ...).
 */
public class WithdrawalProgressStep {
    private String node;
    private String phase;
    private String title;
    private String desc;
    private int state;
    private OffsetDateTime time;
    private OffsetDateTime estimateTime;
    private String estimateDesc;
    private WithdrawalProgressSubStep[] subItems;

    /**
     * Returns the node key, as returned by the server.
     *
     * @return the node key, as returned by the server
     */
    public String getNode() {
        return node;
    }

    /**
     * Returns the phase, as returned by the server.
     *
     * @return the phase, as returned by the server
     */
    public String getPhase() {
        return phase;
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
     * Returns the description.
     *
     * @return the description
     */
    public String getDesc() {
        return desc;
    }

    /**
     * Returns the state code of the step, as returned by the server.
     *
     * @return the state code of the step, as returned by the server
     */
    public int getState() {
        return state;
    }

    /**
     * Returns the time the step happened.
     *
     * @return the time the step happened
     */
    public OffsetDateTime getTime() {
        return time;
    }

    /**
     * Returns the estimated time of the step, when it has not happened yet.
     *
     * @return the estimated time of the step, when it has not happened yet
     */
    public OffsetDateTime getEstimateTime() {
        return estimateTime;
    }

    /**
     * Returns the description of the estimate.
     *
     * @return the description of the estimate
     */
    public String getEstimateDesc() {
        return estimateDesc;
    }

    /**
     * Returns the sub-steps.
     *
     * @return the sub-steps
     */
    public WithdrawalProgressSubStep[] getSubItems() {
        return subItems;
    }

    @Override
    public String toString() {
        return "WithdrawalProgressStep [" + "node=" + node + ", " + "phase=" + phase + ", " + "title=" + title + ", " + "desc=" + desc + ", " + "state=" + state + ", " + "time=" + time + ", " + "estimateTime=" + estimateTime + ", " + "estimateDesc=" + estimateDesc + ", " + "subItems=" + Arrays.toString(subItems) + "]";
    }
}
