#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <filesystem>
#include <system_error>

namespace fs = std::filesystem;

FileManager::FileManager(const std::string& dataDir)
    : m_dataDirectory(dataDir),
      m_accountsFilePath(dataDir + "/accounts.txt"),
      m_transactionsFilePath(dataDir + "/transactions.txt"),
      m_adminConfigFilePath(dataDir + "/admin_config.txt") {}

void FileManager::ensureDirectoryExists() {
    std::error_code ec;
    if (!fs::exists(m_dataDirectory, ec)) {
        fs::create_directories(m_dataDirectory, ec);
    }
}

void FileManager::initializeStorage() {
    ensureDirectoryExists();

    // Ensure accounts.txt exists with header comment
    std::error_code ec;
    if (!fs::exists(m_accountsFilePath, ec)) {
        std::ofstream out(m_accountsFilePath);
        if (out.is_open()) {
            out << "# Bank Account Management System - Accounts Database\n";
            out << "# Format: AccountNumber|CustomerId|CustomerName|BalancePaise|PinHash|Salt|OpeningDate|Status\n";
            out.close();
        }
    }

    // Ensure transactions.txt exists with header comment
    if (!fs::exists(m_transactionsFilePath, ec)) {
        std::ofstream out(m_transactionsFilePath);
        if (out.is_open()) {
            out << "# Bank Account Management System - Audit Transactions Log\n";
            out << "# Format: TxnId|Type|AmountPaise|Timestamp|Status|SenderAcc|RecipientAcc|RefId|Description\n";
            out.close();
        }
    }
}

bool FileManager::loadAccounts(std::map<std::string, Account>& outAccounts,
                               int& outCorruptedCount,
                               std::string& outErrorMessage) {
    ensureDirectoryExists();
    outCorruptedCount = 0;
    outAccounts.clear();

    std::error_code ec;
    if (!fs::exists(m_accountsFilePath, ec)) {
        initializeStorage();
        return true; // Clean initial state
    }

    std::ifstream inFile(m_accountsFilePath);
    if (!inFile.is_open()) {
        outErrorMessage = "Failed to open accounts file for reading: " + m_accountsFilePath;
        return false;
    }

    std::string line;
    int lineNumber = 0;
    while (std::getline(inFile, line)) {
        lineNumber++;
        // Trim leading and trailing whitespace
        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) continue; // Empty line
        if (line[first] == '#') continue;        // Comment line

        try {
            Account acc = Account::deserialize(line);
            if (outAccounts.find(acc.getAccountNumber()) != outAccounts.end()) {
                // Duplicate account number in file!
                outCorruptedCount++;
                continue;
            }
            outAccounts[acc.getAccountNumber()] = acc;
        } catch (const std::exception& e) {
            outCorruptedCount++;
            // Note corruption without terminating valid reads
        }
    }
    inFile.close();
    return true;
}

bool FileManager::saveAccounts(const std::map<std::string, Account>& accounts, std::string& outErrorMessage) {
    ensureDirectoryExists();

    std::string tempFilePath = m_accountsFilePath + ".tmp";
    std::ofstream outFile(tempFilePath, std::ios::trunc);
    if (!outFile.is_open()) {
        outErrorMessage = "Unable to create atomic temporary accounts file: " + tempFilePath;
        return false;
    }

    outFile << "# Bank Account Management System - Accounts Database\n";
    outFile << "# Format: AccountNumber|CustomerId|CustomerName|BalancePaise|PinHash|Salt|OpeningDate|Status\n";

    for (const auto& pair : accounts) {
        outFile << pair.second.serialize() << "\n";
    }

    outFile.flush();
    if (outFile.fail()) {
        outFile.close();
        outErrorMessage = "Write failure detected while flushing accounts data.";
        return false;
    }
    outFile.close();

    // Atomic replacement (standard C++17 filesystem replace)
    std::error_code ec;
    fs::rename(tempFilePath, m_accountsFilePath, ec);
    if (ec) {
        // Fallback for systems where rename onto existing file requires remove first
        fs::remove(m_accountsFilePath, ec);
        fs::rename(tempFilePath, m_accountsFilePath, ec);
        if (ec) {
            outErrorMessage = "Atomic file replacement error: " + ec.message();
            return false;
        }
    }

    return true;
}

bool FileManager::loadTransactions(std::vector<Transaction>& outTransactions,
                                   int& outCorruptedCount,
                                   std::string& outErrorMessage) {
    ensureDirectoryExists();
    outCorruptedCount = 0;
    outTransactions.clear();

    std::error_code ec;
    if (!fs::exists(m_transactionsFilePath, ec)) {
        initializeStorage();
        return true;
    }

    std::ifstream inFile(m_transactionsFilePath);
    if (!inFile.is_open()) {
        outErrorMessage = "Failed to open transactions log file: " + m_transactionsFilePath;
        return false;
    }

    std::string line;
    int lineNumber = 0;
    while (std::getline(inFile, line)) {
        lineNumber++;
        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) continue;
        if (line[first] == '#') continue;

        try {
            Transaction txn = Transaction::deserialize(line);
            outTransactions.push_back(txn);
        } catch (const std::exception& e) {
            outCorruptedCount++;
        }
    }
    inFile.close();
    return true;
}

bool FileManager::appendTransaction(const Transaction& transaction, std::string& outErrorMessage) {
    ensureDirectoryExists();

    std::ofstream outFile(m_transactionsFilePath, std::ios::app);
    if (!outFile.is_open()) {
        outErrorMessage = "Failed to open transactions file in append mode: " + m_transactionsFilePath;
        return false;
    }

    outFile << transaction.serialize() << "\n";
    outFile.flush();

    if (outFile.fail()) {
        outFile.close();
        outErrorMessage = "Write error while appending transaction record " + transaction.getTransactionId();
        return false;
    }
    outFile.close();
    return true;
}

bool FileManager::saveAllTransactions(const std::vector<Transaction>& transactions, std::string& outErrorMessage) {
    ensureDirectoryExists();

    std::string tempFilePath = m_transactionsFilePath + ".tmp";
    std::ofstream outFile(tempFilePath, std::ios::trunc);
    if (!outFile.is_open()) {
        outErrorMessage = "Unable to create atomic temp transaction file.";
        return false;
    }

    outFile << "# Bank Account Management System - Audit Transactions Log\n";
    outFile << "# Format: TxnId|Type|AmountPaise|Timestamp|Status|SenderAcc|RecipientAcc|RefId|Description\n";

    for (const auto& txn : transactions) {
        outFile << txn.serialize() << "\n";
    }

    outFile.flush();
    if (outFile.fail()) {
        outFile.close();
        outErrorMessage = "Write failure during transaction list synchronization.";
        return false;
    }
    outFile.close();

    std::error_code ec;
    fs::rename(tempFilePath, m_transactionsFilePath, ec);
    if (ec) {
        fs::remove(m_transactionsFilePath, ec);
        fs::rename(tempFilePath, m_transactionsFilePath, ec);
        if (ec) {
            outErrorMessage = "Atomic replacement failed for transactions: " + ec.message();
            return false;
        }
    }
    return true;
}

bool FileManager::loadAdminConfig(std::string& outUsername, std::string& outHash, std::string& outSalt) {
    ensureDirectoryExists();

    std::error_code ec;
    if (!fs::exists(m_adminConfigFilePath, ec)) {
        return false; // Not yet configured
    }

    std::ifstream inFile(m_adminConfigFilePath);
    if (!inFile.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) continue;
        if (line[first] == '#') continue;

        std::vector<std::string> tokens;
        std::string token;
        std::istringstream iss(line);
        while (std::getline(iss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 3) {
            outUsername = tokens[0];
            outHash = tokens[1];
            outSalt = tokens[2];
            inFile.close();
            return true;
        }
    }
    inFile.close();
    return false;
}

bool FileManager::saveAdminConfig(const std::string& username,
                                  const std::string& hash,
                                  const std::string& salt,
                                  std::string& outErrorMessage) {
    ensureDirectoryExists();

    std::string tempPath = m_adminConfigFilePath + ".tmp";
    std::ofstream outFile(tempPath, std::ios::trunc);
    if (!outFile.is_open()) {
        outErrorMessage = "Could not open admin config temp file for writing.";
        return false;
    }

    outFile << "# Administrator Credentials Configuration (Salted Hash)\n";
    outFile << username << "|" << hash << "|" << salt << "\n";
    outFile.flush();

    if (outFile.fail()) {
        outFile.close();
        outErrorMessage = "Failed writing admin config data.";
        return false;
    }
    outFile.close();

    std::error_code ec;
    fs::rename(tempPath, m_adminConfigFilePath, ec);
    if (ec) {
        fs::remove(m_adminConfigFilePath, ec);
        fs::rename(tempPath, m_adminConfigFilePath, ec);
        if (ec) {
            outErrorMessage = "Failed to atomically save admin config: " + ec.message();
            return false;
        }
    }
    return true;
}
