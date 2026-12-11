#ifndef BANK_H
#define BANK_H

#include <string>
#include <map>
#include <vector>
#include <memory>
#include "Account.h"
#include "Transaction.h"
#include "FileManager.h"
#include "AuthenticationService.h"

/**
 * @struct BankingStatistics
 * @brief Aggregate operational analytics for administrator reporting.
 */
struct BankingStatistics {
    size_t totalAccounts = 0;
    size_t activeAccounts = 0;
    size_t closedAccounts = 0;
    int64_t totalActiveBalancePaise = 0;
    size_t totalTransactions = 0;
    int64_t totalVolumePaise = 0;
};

/**
 * @class Bank
 * @brief Primary business domain controller coordinating accounts, transactions,
 *        persistence, rules, and statistics.
 * 
 * Key Design Principles:
 * - Single Source of Truth: In-memory state kept synchronised with disk via atomic operations.
 * - Invariant Enforcement: Minimum balance, zero-balance closure, and overflow protections.
 * - Two-Phase Transfer Consistency: Transfers update balances atomically; file failure triggers rollback.
 */
class Bank {
private:
    std::string m_bankName;
    FileManager m_fileManager;
    AuthenticationService m_authService;
    std::map<std::string, Account> m_accounts;
    std::vector<Transaction> m_transactions;

    // Configurable business constraints (in paise: 1 Rupee = 100 paise)
    static constexpr int64_t MIN_INITIAL_DEPOSIT_PAISE = 50000;    // ₹500.00
    static constexpr int64_t MIN_BALANCE_PAISE = 50000;            // ₹500.00
    static constexpr int64_t MAX_TRANSACTION_AMOUNT_PAISE = 10000000000LL; // ₹10,00,00,000.00 (10 Cr)

    // ID generators
    std::string generateNextAccountNumber();
    std::string generateNextCustomerId();
    std::string generateNextTransactionId();
    std::string generateNextReferenceId();
    std::string getCurrentTimestamp() const;

public:
    explicit Bank(const std::string& bankName = "State Reserve Bank of India (Academic Demo)",
                  const std::string& dataDir = "data");
    ~Bank() = default;

    // Lifecycle
    bool initialize(std::string& outSummaryMessage);

    // Business Constraints Getters
    static int64_t getMinInitialDepositPaise() { return MIN_INITIAL_DEPOSIT_PAISE; }
    static int64_t getMinBalancePaise() { return MIN_BALANCE_PAISE; }
    static int64_t getMaxTransactionAmountPaise() { return MAX_TRANSACTION_AMOUNT_PAISE; }
    std::string getBankName() const { return m_bankName; }

    // Subsystems
    AuthenticationService& getAuthService() { return m_authService; }
    FileManager& getFileManager() { return m_fileManager; }

    // Account Creation
    Account createAccount(const std::string& customerName,
                          const std::string& pin,
                          int64_t initialDepositPaise,
                          Transaction& outOpeningTxn);

    // Customer Operations
    Account* getAccount(const std::string& accountNumber);
    const Account* getAccount(const std::string& accountNumber) const;

    bool depositMoney(const std::string& accountNumber,
                      int64_t amountPaise,
                      Transaction& outTransaction);

    bool withdrawMoney(const std::string& accountNumber,
                       int64_t amountPaise,
                       Transaction& outTransaction);

    bool transferMoney(const std::string& senderAccount,
                       const std::string& recipientAccount,
                       int64_t amountPaise,
                       Transaction& outSenderTxn,
                       Transaction& outRecipientTxn);

    bool changeCustomerPin(const std::string& accountNumber,
                           const std::string& currentPin,
                           const std::string& newPin);

    std::vector<Transaction> getCustomerTransactions(const std::string& accountNumber) const;

    // Administrator Operations
    std::vector<Account> getAllAccounts() const;
    BankingStatistics getStatistics() const;
    bool closeAccount(const std::string& accountNumber, std::string& outErrorMessage);
    std::vector<Transaction> getRecentTransactions(size_t limit = 20) const;

    // Input Validation Helpers
    static bool isValidName(const std::string& name, std::string& outError);
    static bool isValidPin(const std::string& pin);
};

#endif // BANK_H
