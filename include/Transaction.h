#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <cstdint>

/**
 * @brief Categorization of banking transactions.
 */
enum class TransactionType {
    OpeningDeposit,
    Deposit,
    Withdrawal,
    TransferOut,
    TransferIn,
    PinChange,
    AccountClosure
};

/**
 * @brief Transaction outcome status.
 */
enum class TransactionStatus {
    Success,
    Failed
};

std::string transactionTypeToString(TransactionType type);
TransactionType stringToTransactionType(const std::string& str);

std::string transactionStatusToString(TransactionStatus status);
TransactionStatus stringToTransactionStatus(const std::string& str);

/**
 * @class Transaction
 * @brief Represents an immutable financial or administrative transaction log record.
 * 
 * Key Design Principles:
 * - Audit Trail: Records every balance-altering event with timestamp and unique ID.
 * - Paired Transfers: Outgoing and incoming records share a common referenceId for reconciliation.
 * - Precision: Amount is recorded in exact paise without floating point issues.
 */
class Transaction {
private:
    std::string m_transactionId;
    TransactionType m_type;
    int64_t m_amountPaise;
    std::string m_timestamp;
    TransactionStatus m_status;
    std::string m_senderAccount;
    std::string m_recipientAccount;
    std::string m_referenceId;
    std::string m_description;

public:
    // Default constructor
    Transaction();

    // Full constructor
    Transaction(const std::string& transactionId,
                TransactionType type,
                int64_t amountPaise,
                const std::string& timestamp,
                TransactionStatus status,
                const std::string& senderAccount,
                const std::string& recipientAccount,
                const std::string& referenceId,
                const std::string& description);

    ~Transaction() = default;

    // Getters
    std::string getTransactionId() const { return m_transactionId; }
    TransactionType getType() const { return m_type; }
    int64_t getAmountPaise() const { return m_amountPaise; }
    double getAmountRupees() const { return static_cast<double>(m_amountPaise) / 100.0; }
    std::string getTimestamp() const { return m_timestamp; }
    TransactionStatus getStatus() const { return m_status; }
    std::string getSenderAccount() const { return m_senderAccount; }
    std::string getRecipientAccount() const { return m_recipientAccount; }
    std::string getReferenceId() const { return m_referenceId; }
    std::string getDescription() const { return m_description; }

    // Helpers
    std::string getFormattedAmount() const;
    std::string serialize() const;
    static Transaction deserialize(const std::string& line);
};

#endif // TRANSACTION_H
