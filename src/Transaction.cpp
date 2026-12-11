#include "Transaction.h"
#include <sstream>
#include <iomanip>
#include <vector>
#include <stdexcept>

std::string transactionTypeToString(TransactionType type) {
    switch (type) {
        case TransactionType::OpeningDeposit: return "OPENING_DEPOSIT";
        case TransactionType::Deposit:        return "DEPOSIT";
        case TransactionType::Withdrawal:     return "WITHDRAWAL";
        case TransactionType::TransferOut:    return "TRANSFER_OUT";
        case TransactionType::TransferIn:     return "TRANSFER_IN";
        case TransactionType::PinChange:      return "PIN_CHANGE";
        case TransactionType::AccountClosure: return "ACCOUNT_CLOSURE";
        default:                              return "UNKNOWN";
    }
}

TransactionType stringToTransactionType(const std::string& str) {
    if (str == "OPENING_DEPOSIT") return TransactionType::OpeningDeposit;
    if (str == "DEPOSIT")         return TransactionType::Deposit;
    if (str == "WITHDRAWAL")      return TransactionType::Withdrawal;
    if (str == "TRANSFER_OUT")    return TransactionType::TransferOut;
    if (str == "TRANSFER_IN")     return TransactionType::TransferIn;
    if (str == "PIN_CHANGE")      return TransactionType::PinChange;
    if (str == "ACCOUNT_CLOSURE") return TransactionType::AccountClosure;
    return TransactionType::Deposit;
}

std::string transactionStatusToString(TransactionStatus status) {
    switch (status) {
        case TransactionStatus::Success: return "SUCCESS";
        case TransactionStatus::Failed:  return "FAILED";
        default:                         return "UNKNOWN";
    }
}

TransactionStatus stringToTransactionStatus(const std::string& str) {
    if (str == "SUCCESS" || str == "Success") return TransactionStatus::Success;
    return TransactionStatus::Failed;
}

Transaction::Transaction()
    : m_transactionId(""),
      m_type(TransactionType::Deposit),
      m_amountPaise(0),
      m_timestamp(""),
      m_status(TransactionStatus::Success),
      m_senderAccount(""),
      m_recipientAccount(""),
      m_referenceId(""),
      m_description("") {}

Transaction::Transaction(const std::string& transactionId,
                         TransactionType type,
                         int64_t amountPaise,
                         const std::string& timestamp,
                         TransactionStatus status,
                         const std::string& senderAccount,
                         const std::string& recipientAccount,
                         const std::string& referenceId,
                         const std::string& description)
    : m_transactionId(transactionId),
      m_type(type),
      m_amountPaise(amountPaise),
      m_timestamp(timestamp),
      m_status(status),
      m_senderAccount(senderAccount),
      m_recipientAccount(recipientAccount),
      m_referenceId(referenceId),
      m_description(description) {}

std::string Transaction::getFormattedAmount() const {
    int64_t absAmount = m_amountPaise < 0 ? -m_amountPaise : m_amountPaise;
    int64_t wholeRupees = absAmount / 100;
    int64_t remainderPaise = absAmount % 100;

    std::ostringstream oss;
    oss << "Rs. " << wholeRupees << "." << std::setfill('0') << std::setw(2) << remainderPaise;
    return oss.str();
}

std::string Transaction::serialize() const {
    // Format: id|type|amountPaise|timestamp|status|senderAccount|recipientAccount|referenceId|description
    std::ostringstream oss;
    oss << m_transactionId << "|"
        << transactionTypeToString(m_type) << "|"
        << m_amountPaise << "|"
        << m_timestamp << "|"
        << transactionStatusToString(m_status) << "|"
        << (m_senderAccount.empty() ? "-" : m_senderAccount) << "|"
        << (m_recipientAccount.empty() ? "-" : m_recipientAccount) << "|"
        << (m_referenceId.empty() ? "-" : m_referenceId) << "|"
        << (m_description.empty() ? "None" : m_description);
    return oss.str();
}

Transaction Transaction::deserialize(const std::string& line) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(line);
    while (std::getline(tokenStream, token, '|')) {
        tokens.push_back(token);
    }

    if (tokens.size() < 9) {
        throw std::runtime_error("Corrupted transaction log line: insufficient fields.");
    }

    std::string txnId = tokens[0];
    TransactionType type = stringToTransactionType(tokens[1]);
    int64_t amount = 0;
    try {
        amount = std::stoll(tokens[2]);
    } catch (...) {
        throw std::runtime_error("Corrupted transaction amount in record " + txnId);
    }
    std::string timestamp = tokens[3];
    TransactionStatus status = stringToTransactionStatus(tokens[4]);
    std::string sender = (tokens[5] == "-" ? "" : tokens[5]);
    std::string recipient = (tokens[6] == "-" ? "" : tokens[6]);
    std::string refId = (tokens[7] == "-" ? "" : tokens[7]);
    std::string desc = (tokens[8] == "None" ? "" : tokens[8]);

    return Transaction(txnId, type, amount, timestamp, status, sender, recipient, refId, desc);
}
