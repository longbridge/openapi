package com.longbridge.asset;

import java.math.BigDecimal;
import java.time.OffsetDateTime;
import java.util.Arrays;

/**
 * A withdrawal record's details, returned by
 * {@link AssetContext#getWithdrawalDetail(String)}. The history of
 * payee-card changes (the server's {@code records} and
 * {@code to_be_changed_card}) is not modelled.
 * <p>
 * {@link #getAdminRemark()} and {@link #getStatementRemark()} are the notes
 * the Longbridge app shows the customer on the withdrawal's detail page.
 */
public class WithdrawalDetail {
    private String id;
    private String orderId;
    private String externalOrderNo;
    private OffsetDateTime createdAt;
    private OffsetDateTime updatedAt;
    private String currency;
    private BigDecimal amount;
    private BigDecimal fee;
    private BigDecimal mmfFee;
    private String settlement;
    private WithdrawalState stateCode;
    private Integer stateCodeRaw;
    private String stateDescription;
    private String adminRemark;
    private String statementRemark;
    private int applyType;
    private String paymentMethod;
    private String accountChannel;
    private String securitiesAccount;
    private String cardId;
    private String bank;
    private String bankEn;
    private String account;
    private String bankAccountName;
    private String name;
    private String swiftCode;
    private WithdrawalPayeeAddress payeeAddress;
    private boolean canEditAddress;
    private boolean canEditCard;
    private WithdrawalProgressStep[] progress;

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
     * Returns the external order number.
     *
     * @return the external order number
     */
    public String getExternalOrderNo() {
        return externalOrderNo;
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
     * Returns the currency.
     *
     * @return the currency
     */
    public String getCurrency() {
        return currency;
    }

    /**
     * Returns the applied amount.
     *
     * @return the applied amount
     */
    public BigDecimal getAmount() {
        return amount;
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
     * Returns the money-market fund fee.
     *
     * @return the money-market fund fee
     */
    public BigDecimal getMmfFee() {
        return mmfFee;
    }

    /**
     * Returns the settlement, as returned by the server.
     *
     * @return the settlement, as returned by the server
     */
    public String getSettlement() {
        return settlement;
    }

    /**
     * Returns the state code.
     *
     * @return the state code
     */
    public WithdrawalState getStateCode() {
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
     * Returns the state display text, as returned by the server.
     *
     * @return the state display text, as returned by the server
     */
    public String getStateDescription() {
        return stateDescription;
    }

    /**
     * Returns the note on the withdrawal from Longbridge, shown to the customer in the app.
     *
     * @return the note on the withdrawal from Longbridge, shown to the customer in the app
     */
    public String getAdminRemark() {
        return adminRemark;
    }

    /**
     * Returns the note on the withdrawal's statement, shown to the customer in the app.
     *
     * @return the note on the withdrawal's statement, shown to the customer in the app
     */
    public String getStatementRemark() {
        return statementRemark;
    }

    /**
     * Returns the application type, as returned by the server.
     *
     * @return the application type, as returned by the server
     */
    public int getApplyType() {
        return applyType;
    }

    /**
     * Returns the payment method, as returned by the server.
     *
     * @return the payment method, as returned by the server
     */
    public String getPaymentMethod() {
        return paymentMethod;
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
    public String getSecuritiesAccount() {
        return securitiesAccount;
    }

    /**
     * Returns the ID of the receiving bank card.
     *
     * @return the ID of the receiving bank card
     */
    public String getCardId() {
        return cardId;
    }

    /**
     * Returns the name of the receiving bank.
     *
     * @return the name of the receiving bank
     */
    public String getBank() {
        return bank;
    }

    /**
     * Returns the English name of the receiving bank.
     *
     * @return the English name of the receiving bank
     */
    public String getBankEn() {
        return bankEn;
    }

    /**
     * Returns the receiving bank account number, as returned by the server.
     *
     * @return the receiving bank account number, as returned by the server
     */
    public String getAccount() {
        return account;
    }

    /**
     * Returns the account holder name at the receiving bank.
     *
     * @return the account holder name at the receiving bank
     */
    public String getBankAccountName() {
        return bankAccountName;
    }

    /**
     * Returns the payee name.
     *
     * @return the payee name
     */
    public String getName() {
        return name;
    }

    /**
     * Returns the SWIFT code of the receiving bank.
     *
     * @return the SWIFT code of the receiving bank
     */
    public String getSwiftCode() {
        return swiftCode;
    }

    /**
     * Returns the structured address of the payee; null when the server returns none.
     *
     * @return the structured address of the payee
     */
    public WithdrawalPayeeAddress getPayeeAddress() {
        return payeeAddress;
    }

    /**
     * Returns whether the payee address can still be edited.
     *
     * @return whether the payee address can still be edited
     */
    public boolean isCanEditAddress() {
        return canEditAddress;
    }

    /**
     * Returns whether the receiving card can still be changed.
     *
     * @return whether the receiving card can still be changed
     */
    public boolean isCanEditCard() {
        return canEditCard;
    }

    /**
     * Returns the progress steps, in order.
     *
     * @return the progress steps, in order
     */
    public WithdrawalProgressStep[] getProgress() {
        return progress;
    }

    @Override
    public String toString() {
        return "WithdrawalDetail [" + "id=" + id + ", " + "orderId=" + orderId + ", " + "externalOrderNo=" + externalOrderNo + ", " + "createdAt=" + createdAt + ", " + "updatedAt=" + updatedAt + ", " + "currency=" + currency + ", " + "amount=" + amount + ", " + "fee=" + fee + ", " + "mmfFee=" + mmfFee + ", " + "settlement=" + settlement + ", " + "stateCode=" + stateCode + ", " + "stateCodeRaw=" + stateCodeRaw + ", " + "stateDescription=" + stateDescription + ", " + "adminRemark=" + adminRemark + ", " + "statementRemark=" + statementRemark + ", " + "applyType=" + applyType + ", " + "paymentMethod=" + paymentMethod + ", " + "accountChannel=" + accountChannel + ", " + "securitiesAccount=" + securitiesAccount + ", " + "cardId=" + cardId + ", " + "bank=" + bank + ", " + "bankEn=" + bankEn + ", " + "account=" + account + ", " + "bankAccountName=" + bankAccountName + ", " + "name=" + name + ", " + "swiftCode=" + swiftCode + ", " + "payeeAddress=" + payeeAddress + ", " + "canEditAddress=" + canEditAddress + ", " + "canEditCard=" + canEditCard + ", " + "progress=" + Arrays.toString(progress) + "]";
    }
}
