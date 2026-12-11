#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <vector>
#include <map>
#include "Account.h"
#include "Transaction.h"

/**
 * @class FileManager
 * @brief Responsible for persistence, atomic file operations, data directory management,
 *        and corrupted record isolation.
 * 
 * Key Design Principles:
 * - Atomic Writes: Writes critical files to .tmp first and renames to prevent partial write corruption.
 * - Append Integrity: Transaction logs are appended immediately and flushed.
 * - Fault Tolerance: Missing files are created automatically; corrupted lines are logged without
 *   destroying valid data.
 */
class FileManager {
private:
    std::string m_dataDirectory;
    std::string m_accountsFilePath;
    std::string m_transactionsFilePath;
    std::string m_adminConfigFilePath;

    void ensureDirectoryExists();

public:
    explicit FileManager(const std::string& dataDir = "data");
    ~FileManager() = default;

    // Directory & Initial Setup
    void initializeStorage();

    // Accounts Persistence
    bool loadAccounts(std::map<std::string, Account>& outAccounts, int& outCorruptedCount, std::string& outErrorMessage);
    bool saveAccounts(const std::map<std::string, Account>& accounts, std::string& outErrorMessage);

    // Transactions Persistence
    bool loadTransactions(std::vector<Transaction>& outTransactions, int& outCorruptedCount, std::string& outErrorMessage);
    bool appendTransaction(const Transaction& transaction, std::string& outErrorMessage);
    bool saveAllTransactions(const std::vector<Transaction>& transactions, std::string& outErrorMessage);

    // Admin Config Persistence
    bool loadAdminConfig(std::string& outUsername, std::string& outHash, std::string& outSalt);
    bool saveAdminConfig(const std::string& username, const std::string& hash, const std::string& salt, std::string& outErrorMessage);

    // Utility Getters
    std::string getDataDirectory() const { return m_dataDirectory; }
    std::string getAccountsFilePath() const { return m_accountsFilePath; }
    std::string getTransactionsFilePath() const { return m_transactionsFilePath; }
    std::string getAdminConfigFilePath() const { return m_adminConfigFilePath; }
};

#endif // FILE_MANAGER_H
