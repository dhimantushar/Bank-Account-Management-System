#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <cstdint>
#include <stdexcept>

/**
 * @brief Represents the lifecycle status of a Bank Account.
 */
enum class AccountStatus {
    Active,
    Closed
};

/**
 * @brief Converts AccountStatus enum to human-readable string.
 */
std::string accountStatusToString(AccountStatus status);

/**
 * @brief Parses AccountStatus from string representation.
 */
AccountStatus stringToAccountStatus(const std::string& str);

/**
 * @class Account
 * @brief Core entity representing a customer's bank account.
 * 
 * Key Design Principles:
 * - Encapsulation: All state is private; operations are guarded by domain invariants.
 * - Integer Currency: Balance is stored in integer paise (1 Rupee = 100 paise) to prevent
 *   IEEE 754 floating-point rounding errors.
 * - Credential Security: PIN is never stored in plaintext; only salted hash and salt are kept.
 */
class Account {
private:
    std::string m_accountNumber;
    std::string m_customerId;
    std::string m_customerName;
    int64_t m_balancePaise;      // Internal representation in paise
    std::string m_pinHash;       // Salted cryptographic hash
    std::string m_salt;          // Account-specific cryptographic salt
    std::string m_openingDate;   // ISO-style timestamp
    AccountStatus m_status;      // Active or Closed

public:
    // Default constructor
    Account();

    // Constructor for new account creation
    Account(const std::string& accountNumber,
            const std::string& customerId,
            const std::string& customerName,
            int64_t initialDepositPaise,
            const std::string& pinHash,
            const std::string& salt,
            const std::string& openingDate);

    // Full constructor for reconstituting account from persistent storage
    Account(const std::string& accountNumber,
            const std::string& customerId,
            const std::string& customerName,
            int64_t balancePaise,
            const std::string& pinHash,
            const std::string& salt,
            const std::string& openingDate,
            AccountStatus status);

    // Destructor
    ~Account() = default;

    // Getters
    std::string getAccountNumber() const { return m_accountNumber; }
    std::string getCustomerId() const { return m_customerId; }
    std::string getCustomerName() const { return m_customerName; }
    int64_t getBalancePaise() const { return m_balancePaise; }
    double getBalanceRupees() const { return static_cast<double>(m_balancePaise) / 100.0; }
    std::string getPinHash() const { return m_pinHash; }
    std::string getSalt() const { return m_salt; }
    std::string getOpeningDate() const { return m_openingDate; }
    AccountStatus getStatus() const { return m_status; }
    bool isActive() const { return m_status == AccountStatus::Active; }

    // Formatted monetary display
    std::string getFormattedBalance() const;

    // Financial Operations (Guard invariants and check integer overflow)
    void deposit(int64_t amountPaise);
    void withdraw(int64_t amountPaise, int64_t minBalancePaise = 0);

    // Administrative & Security Operations
    void changePin(const std::string& newPinHash, const std::string& newSalt);
    void closeAccount();

    // Serialization helper
    std::string serialize() const;
    static Account deserialize(const std::string& line);
};

#endif // ACCOUNT_H
