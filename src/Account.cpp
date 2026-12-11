#include "Account.h"
#include <sstream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <vector>

std::string accountStatusToString(AccountStatus status) {
    switch (status) {
        case AccountStatus::Active: return "Active";
        case AccountStatus::Closed: return "Closed";
        default: return "Unknown";
    }
}

AccountStatus stringToAccountStatus(const std::string& str) {
    if (str == "Active" || str == "ACTIVE" || str == "active") {
        return AccountStatus::Active;
    }
    return AccountStatus::Closed;
}

Account::Account()
    : m_accountNumber(""),
      m_customerId(""),
      m_customerName(""),
      m_balancePaise(0),
      m_pinHash(""),
      m_salt(""),
      m_openingDate(""),
      m_status(AccountStatus::Active) {}

Account::Account(const std::string& accountNumber,
                 const std::string& customerId,
                 const std::string& customerName,
                 int64_t initialDepositPaise,
                 const std::string& pinHash,
                 const std::string& salt,
                 const std::string& openingDate)
    : m_accountNumber(accountNumber),
      m_customerId(customerId),
      m_customerName(customerName),
      m_balancePaise(initialDepositPaise),
      m_pinHash(pinHash),
      m_salt(salt),
      m_openingDate(openingDate),
      m_status(AccountStatus::Active) {
    if (initialDepositPaise < 0) {
        throw std::invalid_argument("Initial deposit cannot be negative.");
    }
}

Account::Account(const std::string& accountNumber,
                 const std::string& customerId,
                 const std::string& customerName,
                 int64_t balancePaise,
                 const std::string& pinHash,
                 const std::string& salt,
                 const std::string& openingDate,
                 AccountStatus status)
    : m_accountNumber(accountNumber),
      m_customerId(customerId),
      m_customerName(customerName),
      m_balancePaise(balancePaise),
      m_pinHash(pinHash),
      m_salt(salt),
      m_openingDate(openingDate),
      m_status(status) {}

std::string Account::getFormattedBalance() const {
    int64_t absBalance = m_balancePaise < 0 ? -m_balancePaise : m_balancePaise;
    int64_t wholeRupees = absBalance / 100;
    int64_t remainderPaise = absBalance % 100;

    std::ostringstream oss;
    if (m_balancePaise < 0) {
        oss << "-";
    }
    oss << "Rs. " << wholeRupees << "." << std::setfill('0') << std::setw(2) << remainderPaise;
    return oss.str();
}

void Account::deposit(int64_t amountPaise) {
    if (m_status != AccountStatus::Active) {
        throw std::runtime_error("Transaction rejected: Account is closed.");
    }
    if (amountPaise <= 0) {
        throw std::invalid_argument("Deposit amount must be strictly positive.");
    }
    // Prevent 64-bit integer overflow
    if (std::numeric_limits<int64_t>::max() - m_balancePaise < amountPaise) {
        throw std::overflow_error("Monetary overflow detected: Deposit exceeds maximum allowable balance.");
    }
    m_balancePaise += amountPaise;
}

void Account::withdraw(int64_t amountPaise, int64_t minBalancePaise) {
    if (m_status != AccountStatus::Active) {
        throw std::runtime_error("Transaction rejected: Account is closed.");
    }
    if (amountPaise <= 0) {
        throw std::invalid_argument("Withdrawal amount must be strictly positive.");
    }
    if (m_balancePaise - amountPaise < minBalancePaise) {
        std::ostringstream oss;
        oss << "Insufficient funds: Withdrawal of Rs. " << (static_cast<double>(amountPaise) / 100.0)
            << " violates mandatory minimum balance requirement of Rs. "
            << (static_cast<double>(minBalancePaise) / 100.0)
            << ". Available balance: Rs. " << getBalanceRupees();
        throw std::runtime_error(oss.str());
    }
    m_balancePaise -= amountPaise;
}

void Account::changePin(const std::string& newPinHash, const std::string& newSalt) {
    if (newPinHash.empty() || newSalt.empty()) {
        throw std::invalid_argument("New PIN hash and salt cannot be empty.");
    }
    m_pinHash = newPinHash;
    m_salt = newSalt;
}

void Account::closeAccount() {
    if (m_balancePaise != 0) {
        std::ostringstream oss;
        oss << "Cannot close account with non-zero balance (" << getFormattedBalance()
            << "). Please withdraw or transfer all funds to reach Rs. 0.00 before closing.";
        throw std::runtime_error(oss.str());
    }
    m_status = AccountStatus::Closed;
}

std::string Account::serialize() const {
    // Format: accountNumber|customerId|customerName|balancePaise|pinHash|salt|openingDate|status
    std::ostringstream oss;
    oss << m_accountNumber << "|"
        << m_customerId << "|"
        << m_customerName << "|"
        << m_balancePaise << "|"
        << m_pinHash << "|"
        << m_salt << "|"
        << m_openingDate << "|"
        << accountStatusToString(m_status);
    return oss.str();
}

Account Account::deserialize(const std::string& line) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(line);
    while (std::getline(tokenStream, token, '|')) {
        tokens.push_back(token);
    }

    if (tokens.size() < 8) {
        throw std::runtime_error("Corrupted account record: insufficient fields (found " +
                                 std::to_string(tokens.size()) + ", expected 8).");
    }

    std::string accNo = tokens[0];
    std::string custId = tokens[1];
    std::string name = tokens[2];
    int64_t balance = 0;
    try {
        balance = std::stoll(tokens[3]);
    } catch (...) {
        throw std::runtime_error("Corrupted account balance field in record for " + accNo);
    }
    std::string pinHash = tokens[4];
    std::string salt = tokens[5];
    std::string openingDate = tokens[6];
    AccountStatus status = stringToAccountStatus(tokens[7]);

    return Account(accNo, custId, name, balance, pinHash, salt, openingDate, status);
}
