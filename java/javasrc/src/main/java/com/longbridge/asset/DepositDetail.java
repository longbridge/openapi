package com.longbridge.asset;

import java.math.BigDecimal;
import java.time.OffsetDateTime;
import java.util.Arrays;

/**
 * A deposit record's details, returned by
 * {@link AssetContext#getDepositDetail(String)}. Like {@link Deposit}, the
 * receipt images uploaded with the deposit are not modelled; only their
 * number is ({@link #getVoucherCount()}).
 * <p>
 * {@link #getRemark()} is the reviewer's note (for example why a deposit was
 * rejected). The Longbridge app shows it to the customer only when
 * {@link #isClientToSeeRemark()} is set and the deposit was not credited;
 * {@link #getCustomerVisibleRemark()} applies that rule.
 */
public class DepositDetail {
    private String id;
    private String orderId;
    private String billId;
    private OffsetDateTime createdAt;
    private OffsetDateTime updatedAt;
    private OffsetDateTime accountAt;
    private String currency;
    private BigDecimal amount;
    private BigDecimal receivableAmount;
    private BigDecimal fee;
    private String state;
    private DepositState stateCode;
    private Integer stateCodeRaw;
    private int subStateCode;
    private String remark;
    private boolean clientToSeeRemark;
    private String customerVisibleRemark;
    private String bankOperationTypeId;
    private String bankOperationTypeName;
    private String referenceNo;
    private String channelSerialNo;
    private boolean canCancel;
    private boolean canReminder;
    private String accountChannel;
    private String accountNo;
    private String lbBankName;
    private String lbBankAccount;
    private String lbBankCode;
    private String lbBankAddr;
    private String lbBankUserName;
    private String fpsAccount;
    private String toBankId;
    private String toBankName;
    private String userBankName;
    private String userBankAccount;
    private String userBankSwiftCode;
    private String userCardId;
    private String antUserBankName;
    private String[] modifyFields;
    private String modifyTemplate;
    private int needModifyFieldType;
    private long voucherCount;

    /**
     * Returns the record ID.
     *
     * @return the record ID
     */
    public String getId() {
        return id;
    }

    /**
     * Returns the order ID.
     *
     * @return the order ID
     */
    public String getOrderId() {
        return orderId;
    }

    /**
     * Returns the bill ID.
     *
     * @return the bill ID
     */
    public String getBillId() {
        return billId;
    }

    /**
     * Returns the created time.
     *
     * @return the created time
     */
    public OffsetDateTime getCreatedAt() {
        return createdAt;
    }

    /**
     * Returns the updated time.
     *
     * @return the updated time
     */
    public OffsetDateTime getUpdatedAt() {
        return updatedAt;
    }

    /**
     * Returns the time the deposit was credited to the account.
     *
     * @return the time the deposit was credited to the account
     */
    public OffsetDateTime getAccountAt() {
        return accountAt;
    }

    /**
     * Returns the currency.
     *
     * @return the currency
     */
    public String getCurrency() {
        return currency;
    }

    /**
     * Returns the notified (applied) amount.
     *
     * @return the notified (applied) amount
     */
    public BigDecimal getAmount() {
        return amount;
    }

    /**
     * Returns the received amount ({@code 0} = not received yet).
     *
     * @return the received amount ({@code 0} = not received yet)
     */
    public BigDecimal getReceivableAmount() {
        return receivableAmount;
    }

    /**
     * Returns the fee.
     *
     * @return the fee
     */
    public BigDecimal getFee() {
        return fee;
    }

    /**
     * Returns the state text, as returned by the server.
     *
     * @return the state text, as returned by the server
     */
    public String getState() {
        return state;
    }

    /**
     * Returns the state code.
     *
     * @return the state code
     */
    public DepositState getStateCode() {
        return stateCode;
    }

    /**
     * The server's numeric code of stateCode, also when it is a code
     * this SDK does not know (stateCode is then Unknown); null when the
     * value is missing or is not a code
     *
     * @return the raw code
     */
    public Integer getStateCodeRaw() {
        return stateCodeRaw;
    }

    /**
     * Returns the sub-state code, as returned by the server.
     *
     * @return the sub-state code, as returned by the server
     */
    public int getSubStateCode() {
        return subStateCode;
    }

    /**
     * Returns the reviewer's note on the deposit (for example the reason it was
     * rejected), as returned by the server, whether or not the customer may
     * see it; see {@link #getCustomerVisibleRemark()}.
     *
     * @return the reviewer's note on the deposit
     */
    public String getRemark() {
        return remark;
    }

    /**
     * Returns whether {@link #getRemark()} may be shown to the customer (the
     * app also hides it once the deposit is credited; see
     * {@link #getCustomerVisibleRemark()}).
     *
     * @return whether {@link #getRemark()} may be shown to the customer
     */
    public boolean isClientToSeeRemark() {
        return clientToSeeRemark;
    }

    /**
     * Returns the reviewer's note as the Longbridge app shows it to the
     * customer: {@link #getRemark()}, trimmed, when
     * {@link #isClientToSeeRemark()} is set, the deposit was not credited and
     * the note is not blank.
     *
     * @return the customer-visible note, or null when the app shows none
     */
    public String getCustomerVisibleRemark() {
        return customerVisibleRemark;
    }

    /**
     * Returns the deposit method ID.
     *
     * @return the deposit method ID
     */
    public String getBankOperationTypeId() {
        return bankOperationTypeId;
    }

    /**
     * Returns the deposit method name.
     *
     * @return the deposit method name
     */
    public String getBankOperationTypeName() {
        return bankOperationTypeName;
    }

    /**
     * Returns the reference number.
     *
     * @return the reference number
     */
    public String getReferenceNo() {
        return referenceNo;
    }

    /**
     * Returns the serial number of the payment channel.
     *
     * @return the serial number of the payment channel
     */
    public String getChannelSerialNo() {
        return channelSerialNo;
    }

    /**
     * Returns whether the deposit can still be cancelled.
     *
     * @return whether the deposit can still be cancelled
     */
    public boolean isCanCancel() {
        return canCancel;
    }

    /**
     * Returns whether a reminder can be sent for the deposit.
     *
     * @return whether a reminder can be sent for the deposit
     */
    public boolean isCanReminder() {
        return canReminder;
    }

    /**
     * Returns the account channel.
     *
     * @return the account channel
     */
    public String getAccountChannel() {
        return accountChannel;
    }

    /**
     * Returns the securities account number.
     *
     * @return the securities account number
     */
    public String getAccountNo() {
        return accountNo;
    }

    /**
     * Returns the name of the receiving (Longbridge) bank.
     *
     * @return the name of the receiving (Longbridge) bank
     */
    public String getLbBankName() {
        return lbBankName;
    }

    /**
     * Returns the account number at the receiving (Longbridge) bank.
     *
     * @return the account number at the receiving (Longbridge) bank
     */
    public String getLbBankAccount() {
        return lbBankAccount;
    }

    /**
     * Returns the code of the receiving (Longbridge) bank.
     *
     * @return the code of the receiving (Longbridge) bank
     */
    public String getLbBankCode() {
        return lbBankCode;
    }

    /**
     * Returns the address of the receiving (Longbridge) bank.
     *
     * @return the address of the receiving (Longbridge) bank
     */
    public String getLbBankAddr() {
        return lbBankAddr;
    }

    /**
     * Returns the account holder name at the receiving (Longbridge) bank.
     *
     * @return the account holder name at the receiving (Longbridge) bank
     */
    public String getLbBankUserName() {
        return lbBankUserName;
    }

    /**
     * Returns the FPS account.
     *
     * @return the FPS account
     */
    public String getFpsAccount() {
        return fpsAccount;
    }

    /**
     * Returns the ID of the receiving bank.
     *
     * @return the ID of the receiving bank
     */
    public String getToBankId() {
        return toBankId;
    }

    /**
     * Returns the name of the receiving bank.
     *
     * @return the name of the receiving bank
     */
    public String getToBankName() {
        return toBankName;
    }

    /**
     * Returns the name of the paying bank.
     *
     * @return the name of the paying bank
     */
    public String getUserBankName() {
        return userBankName;
    }

    /**
     * Returns the account number at the paying bank, as returned by the server.
     *
     * @return the account number at the paying bank, as returned by the server
     */
    public String getUserBankAccount() {
        return userBankAccount;
    }

    /**
     * Returns the SWIFT code of the paying bank.
     *
     * @return the SWIFT code of the paying bank
     */
    public String getUserBankSwiftCode() {
        return userBankSwiftCode;
    }

    /**
     * Returns the ID of the paying bank card.
     *
     * @return the ID of the paying bank card
     */
    public String getUserCardId() {
        return userCardId;
    }

    /**
     * Returns the name of the paying bank (Ant Bank deposits).
     *
     * @return the name of the paying bank (Ant Bank deposits)
     */
    public String getAntUserBankName() {
        return antUserBankName;
    }

    /**
     * Returns the fields the customer is asked to correct, as returned by the server.
     *
     * @return the fields the customer is asked to correct, as returned by the server
     */
    public String[] getModifyFields() {
        return modifyFields;
    }

    /**
     * Returns the message template for the correction request.
     *
     * @return the message template for the correction request
     */
    public String getModifyTemplate() {
        return modifyTemplate;
    }

    /**
     * Returns the kind of correction requested, as returned by the server.
     *
     * @return the kind of correction requested, as returned by the server
     */
    public int getNeedModifyFieldType() {
        return needModifyFieldType;
    }

    /**
     * Returns the number of receipts uploaded with the deposit.
     *
     * @return the number of receipts uploaded with the deposit
     */
    public long getVoucherCount() {
        return voucherCount;
    }

    @Override
    public String toString() {
        return "DepositDetail [" + "id=" + id + ", " + "orderId=" + orderId + ", " + "billId=" + billId + ", " + "createdAt=" + createdAt + ", " + "updatedAt=" + updatedAt + ", " + "accountAt=" + accountAt + ", " + "currency=" + currency + ", " + "amount=" + amount + ", " + "receivableAmount=" + receivableAmount + ", " + "fee=" + fee + ", " + "state=" + state + ", " + "stateCode=" + stateCode + ", " + "stateCodeRaw=" + stateCodeRaw + ", " + "subStateCode=" + subStateCode + ", " + "remark=" + remark + ", " + "clientToSeeRemark=" + clientToSeeRemark + ", " + "customerVisibleRemark=" + customerVisibleRemark + ", " + "bankOperationTypeId=" + bankOperationTypeId + ", " + "bankOperationTypeName=" + bankOperationTypeName + ", " + "referenceNo=" + referenceNo + ", " + "channelSerialNo=" + channelSerialNo + ", " + "canCancel=" + canCancel + ", " + "canReminder=" + canReminder + ", " + "accountChannel=" + accountChannel + ", " + "accountNo=" + accountNo + ", " + "lbBankName=" + lbBankName + ", " + "lbBankAccount=" + lbBankAccount + ", " + "lbBankCode=" + lbBankCode + ", " + "lbBankAddr=" + lbBankAddr + ", " + "lbBankUserName=" + lbBankUserName + ", " + "fpsAccount=" + fpsAccount + ", " + "toBankId=" + toBankId + ", " + "toBankName=" + toBankName + ", " + "userBankName=" + userBankName + ", " + "userBankAccount=" + userBankAccount + ", " + "userBankSwiftCode=" + userBankSwiftCode + ", " + "userCardId=" + userCardId + ", " + "antUserBankName=" + antUserBankName + ", " + "modifyFields=" + Arrays.toString(modifyFields) + ", " + "modifyTemplate=" + modifyTemplate + ", " + "needModifyFieldType=" + needModifyFieldType + ", " + "voucherCount=" + voucherCount + "]";
    }
}
