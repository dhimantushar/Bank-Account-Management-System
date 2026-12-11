#include "Bank.h"
#include <iostream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cctype>

Bank::Bank(const std::string& bankName, const std::string& dataDir)
    : m_bankName(bankName),
      m_fileManager(dataDir),
      m_authService() {}

std::string Bank::getCurrentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    std::time_t in_time_t = std::chrono::system_clock::to_time_t(now);
    std::tm buf{};
#if defined(_WIN32) || defined(_WIN64)
    localtime_s(&buf, &in_time_t);
#else
    localtime_r(&in_time_t, &buf);
#endif
    std::ostringstream ss;
    ss << std::put_time(&buf, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

bool Bank::initialize(std::string& outSummaryMessage) {
    m_fileManager.initializeStorage();

    // 1. Admin config
    std::string adminUser, adminHash, adminSalt;
    if (m_fileManager.loadAdminConfig(adminUser, adminHash, adminSalt)) {
        m_authService.setAdminCredentials(adminUser, adminHash, adminSalt);
    }

    // 2. Accounts
    int accCorrupted = 0;
    std::string accErr;
    if (!m_fileManager.loadAccounts(m_accounts, accCorrupted, accErr)) {
        outSummaryMessage = "Warning: Error loading accounts (" + accErr + ")";
    }

    // 3. Transactions
    int txnCorrupted = 0;
    std::string txnErr;
    if (!m_fileManager.loadTransactions(m_transactions, txnCorrupted, txnErr)) {
        outSummaryMessage = "Warning: Error loading transactions (" + txnErr + ")";
    }

    std::ostringstream oss;
    oss << "Bank initialized. Loaded " << m_accounts.size() << " account(s) and "
        << m_transactions.size() << " transaction log(s).";
    if (accCorrupted > 0 || txnCorrupted > 0) {
        oss << " (Detected " << accCorrupted << " corrupted account record(s), "
            << txnCorrupted << " corrupted transaction record(s)).";
    }
    outSummaryMessage = oss.str();
    return true;
}

std::string Bank::generateNextAccountNumber() {
    uint64_t maxId = 10000;
    for (const auto& pair : m_accounts) {
        const std::string& acc = pair.first;
        if (acc.rfind("ACC", 0) == 0) {
            try {
                uint64_t num = std::stoull(acc.substr(3));
                if (num > maxId) maxId = num;
            } catch (...) {}
        }
    }
    std::ostringstream oss;
    oss << "ACC" << (maxId + 1);
    return oss.str();
}

std::string Bank::generateNextCustomerId() {
    uint64_t maxId = 10000;
    for (const auto& pair : m_accounts) {
        const std::string& cid = pair.second.getCustomerId();
        if (cid.rfind("CUST", 0) == 0) {
            try {
                uint64_t num = std::stoull(cid.substr(4));
                if (num > maxId) maxId = num;
            } catch (...) {}
        }
    }
    std::ostringstream oss;
    oss << "CUST" << (maxId + 1);
    return oss.str();
}

std::string Bank::generateNextTransactionId() {
    uint64_t maxId = 100000;
    for (const auto& txn : m_transactions) {
        const std::string& id = txn.getTransactionId();
        if (id.rfind("TXN", 0) == 0) {
            try {
                uint64_t num = std::stoull(id.substr(3));
                if (num > maxId) maxId = num;
            } catch (...) {}
        }
    }
    std::ostringstream oss;
    oss << "TXN" << (maxId + 1);
    return oss.str();
}

std::string Bank::generateNextReferenceId() {
    auto now = std::chrono::system_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
    std::ostringstream oss;
    oss << "REF" << ms;
    return oss.str();
}

bool Bank::isValidName(const std::string& name, std::string& outError) {
    if (name.empty()) {
        outError = "Customer name cannot be empty.";
        return false;
    }
    if (name.length() < 2 || name.length() > 60) {
        outError = "Customer name must be between 2 and 60 characters.";
        return false;
    }
    bool hasLetter = false;
    for (char c : name) {
        if (std::isalpha(static_cast<unsigned char>(c))) {
            hasLetter = true;
        } else if (c != ' ' && c != '.' && c != '\'') {
            outError = "Customer name contains invalid characters. Only letters, spaces, and periods allowed.";
            return false;
        }
    }
    if (!hasLetter) {
        outError = "Customer name must contain at least one alphabetic character.";
        return false;
    }
    return true;
}

bool Bank::isValidPin(const std::string& pin) {
    if (pin.length() != 4) return false;
    for (char c : pin) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

Account Bank::createAccount(const std::string& customerName,
                           const std::string& pin,
                           int64_t initialDepositPaise,
                           Transaction& outOpeningTxn) {
    std::string err;
    if (!isValidName(customerName, err)) {
        throw std::invalid_argument(err);
    }
    if (!isValidPin(pin)) {
        throw std::invalid_argument("PIN must consist of exactly four numeric digits (0000 - 9999).");
    }
    if (initialDepositPaise < MIN_INITIAL_DEPOSIT_PAISE) {
        std::ostringstream oss;
        oss << "Initial deposit violates policy: Minimum required is Rs. "
            << (static_cast<double>(MIN_INITIAL_DEPOSIT_PAISE) / 100.0);
        throw std::invalid_argument(oss.str());
    }
    if (initialDepositPaise > MAX_TRANSACTION_AMOUNT_PAISE) {
        throw std::overflow_error("Initial deposit exceeds system transaction threshold.");
    }

    std::string salt = AuthenticationService::generateSalt(16);
    std::string pinHash = AuthenticationService::hashPin(pin, salt);
    std::string accNo = generateNextAccountNumber();
    std::string custId = generateNextCustomerId();
    std::string timestamp = getCurrentTimestamp();

    Account newAcc(accNo, custId, customerName, initialDepositPaise, pinHash, salt, timestamp);
    m_accounts[accNo] = newAcc;

    // Create opening deposit transaction
    std::string txnId = generateNextTransactionId();
    outOpeningTxn = Transaction(
        txnId,
        TransactionType::OpeningDeposit,
        initialDepositPaise,
        timestamp,
        TransactionStatus::Success,
        "",
        accNo,
        generateNextReferenceId(),
        "Account opening initial deposit"
    );
    m_transactions.push_back(outOpeningTxn);

    // Persist
    std::string saveErr;
    if (!m_fileManager.saveAccounts(m_accounts, saveErr)) {
        // Rollback in-memory
        m_accounts.erase(accNo);
        m_transactions.pop_back();
        throw std::runtime_error("Persistence error while saving new account: " + saveErr);
    }

    m_fileManager.appendTransaction(outOpeningTxn, saveErr);
    return newAcc;
}

Account* Bank::getAccount(const std::string& accountNumber) {
    auto it = m_accounts.find(accountNumber);
    if (it != m_accounts.end()) {
        return &(it->second);
    }
    return nullptr;
}

const Account* Bank::getAccount(const std::string& accountNumber) const {
    auto it = m_accounts.find(accountNumber);
    if (it != m_accounts.end()) {
        return &(it->second);
    }
    return nullptr;
}

bool Bank::depositMoney(const std::string& accountNumber,
                        int64_t amountPaise,
                        Transaction& outTransaction) {
    Account* acc = getAccount(accountNumber);
    if (!acc) {
        throw std::invalid_argument("Account " + accountNumber + " does not exist.");
    }
    if (!acc->isActive()) {
        throw std::runtime_error("Account " + accountNumber + " is closed. Transactions prohibited.");
    }
    if (amountPaise <= 0) {
        throw std::invalid_argument("Deposit amount must be strictly greater than zero.");
    }
    if (amountPaise > MAX_TRANSACTION_AMOUNT_PAISE) {
        throw std::overflow_error("Deposit amount exceeds maximum allowable transaction limit.");
    }

    // Apply deposit in memory
    acc->deposit(amountPaise);

    // Persist update
    std::string saveErr;
    if (!m_fileManager.saveAccounts(m_accounts, saveErr)) {
        // Rollback balance on disk failure
        acc->withdraw(amountPaise, 0);
        throw std::runtime_error("Disk write failure during deposit. Operation rolled back: " + saveErr);
    }

    std::string timestamp = getCurrentTimestamp();
    std::string txnId = generateNextTransactionId();
    outTransaction = Transaction(
        txnId,
        TransactionType::Deposit,
        amountPaise,
        timestamp,
        TransactionStatus::Success,
        "",
        accountNumber,
        generateNextReferenceId(),
        "Self cash deposit"
    );
    m_transactions.push_back(outTransaction);
    m_fileManager.appendTransaction(outTransaction, saveErr);

    return true;
}

bool Bank::withdrawMoney(const std::string& accountNumber,
                         int64_t amountPaise,
                         Transaction& outTransaction) {
    Account* acc = getAccount(accountNumber);
    if (!acc) {
        throw std::invalid_argument("Account " + accountNumber + " does not exist.");
    }
    if (!acc->isActive()) {
        throw std::runtime_error("Account " + accountNumber + " is closed. Transactions prohibited.");
    }
    if (amountPaise <= 0) {
        throw std::invalid_argument("Withdrawal amount must be strictly positive.");
    }
    if (amountPaise > MAX_TRANSACTION_AMOUNT_PAISE) {
        throw std::overflow_error("Withdrawal amount exceeds maximum allowable transaction limit.");
    }

    // Performs minimum balance validation internally and deducts
    acc->withdraw(amountPaise, MIN_BALANCE_PAISE);

    // Persist update
    std::string saveErr;
    if (!m_fileManager.saveAccounts(m_accounts, saveErr)) {
        // Rollback on failure
        acc->deposit(amountPaise);
        throw std::runtime_error("Disk write failure during withdrawal. Operation rolled back: " + saveErr);
    }

    std::string timestamp = getCurrentTimestamp();
    std::string txnId = generateNextTransactionId();
    outTransaction = Transaction(
        txnId,
        TransactionType::Withdrawal,
        amountPaise,
        timestamp,
        TransactionStatus::Success,
        accountNumber,
        "",
        generateNextReferenceId(),
        "Self ATM / Counter cash withdrawal"
    );
    m_transactions.push_back(outTransaction);
    m_fileManager.appendTransaction(outTransaction, saveErr);

    return true;
}

bool Bank::transferMoney(const std::string& senderAccount,
                         const std::string& recipientAccount,
                         int64_t amountPaise,
                         Transaction& outSenderTxn,
                         Transaction& outRecipientTxn) {
    if (senderAccount == recipientAccount) {
        throw std::invalid_argument("Self-transfers are not permitted. Recipient must be a distinct account.");
    }
    Account* sender = getAccount(senderAccount);
    if (!sender) {
        throw std::invalid_argument("Sender account " + senderAccount + " not found.");
    }
    if (!sender->isActive()) {
        throw std::runtime_error("Sender account " + senderAccount + " is closed.");
    }

    Account* recipient = getAccount(recipientAccount);
    if (!recipient) {
        throw std::invalid_argument("Recipient account " + recipientAccount + " not found.");
    }
    if (!recipient->isActive()) {
        throw std::runtime_error("Recipient account " + recipientAccount + " is closed and cannot receive funds.");
    }

    if (amountPaise <= 0) {
        throw std::invalid_argument("Transfer amount must be strictly greater than zero.");
    }
    if (amountPaise > MAX_TRANSACTION_AMOUNT_PAISE) {
        throw std::overflow_error("Transfer amount exceeds maximum limit.");
    }

    // Check sender minimum balance rule
    if (sender->getBalancePaise() - amountPaise < MIN_BALANCE_PAISE) {
        std::ostringstream oss;
        oss << "Transfer rejected: Available balance is insufficient to maintain mandatory minimum balance of Rs. "
            << (static_cast<double>(MIN_BALANCE_PAISE) / 100.0)
            << ". Current balance: " << sender->getFormattedBalance();
        throw std::runtime_error(oss.str());
    }

    // Snapshot balances for rollback safety
    int64_t prevSenderBal = sender->getBalancePaise();
    int64_t prevRecipientBal = recipient->getBalancePaise();

    // Two-Phase Step 1: In-memory mutation
    sender->withdraw(amountPaise, MIN_BALANCE_PAISE);
    recipient->deposit(amountPaise);

    // Two-Phase Step 2: Atomic Disk persistence
    std::string saveErr;
    if (!m_fileManager.saveAccounts(m_accounts, saveErr)) {
        // Disk write failed: Rollback both accounts!
        sender->deposit(amountPaise);
        recipient->withdraw(amountPaise, 0);
        throw std::runtime_error("Disk write failure during fund transfer. Both account balances have been safely restored. No funds were lost: " + saveErr);
    }

    // Step 3: Record audit transactions for both parties
    std::string timestamp = getCurrentTimestamp();
    std::string refId = generateNextReferenceId();

    std::string senderTxnId = generateNextTransactionId();
    outSenderTxn = Transaction(
        senderTxnId,
        TransactionType::TransferOut,
        amountPaise,
        timestamp,
        TransactionStatus::Success,
        senderAccount,
        recipientAccount,
        refId,
        "Fund transfer to " + recipientAccount + " (" + recipient->getCustomerName() + ")"
    );
    m_transactions.push_back(outSenderTxn);
    m_fileManager.appendTransaction(outSenderTxn, saveErr);

    std::string recipientTxnId = generateNextTransactionId();
    outRecipientTxn = Transaction(
        recipientTxnId,
        TransactionType::TransferIn,
        amountPaise,
        timestamp,
        TransactionStatus::Success,
        senderAccount,
        recipientAccount,
        refId,
        "Fund transfer from " + senderAccount + " (" + sender->getCustomerName() + ")"
    );
    m_transactions.push_back(outRecipientTxn);
    m_fileManager.appendTransaction(outRecipientTxn, saveErr);

    return true;
}

bool Bank::changeCustomerPin(const std::string& accountNumber,
                             const std::string& currentPin,
                             const std::string& newPin) {
    Account* acc = getAccount(accountNumber);
    if (!acc) {
        throw std::invalid_argument("Account " + accountNumber + " does not exist.");
    }
    if (!acc->isActive()) {
        throw std::runtime_error("Account is closed. PIN changes not allowed.");
    }
    if (!isValidPin(newPin)) {
        throw std::invalid_argument("New PIN must be exactly 4 numeric digits.");
    }
    if (currentPin == newPin) {
        throw std::invalid_argument("New PIN must be different from current PIN.");
    }

    std::string authErr;
    if (!m_authService.verifyCustomerCredentials(accountNumber, currentPin, acc->getPinHash(), acc->getSalt(), authErr)) {
        throw std::runtime_error("Authentication failed: " + authErr);
    }

    // Generate new salt and hash
    std::string newSalt = AuthenticationService::generateSalt(16);
    std::string newHash = AuthenticationService::hashPin(newPin, newSalt);

    acc->changePin(newHash, newSalt);

    std::string saveErr;
    if (!m_fileManager.saveAccounts(m_accounts, saveErr)) {
        throw std::runtime_error("Failed to save updated credential: " + saveErr);
    }

    // Log security event
    Transaction pinTxn(
        generateNextTransactionId(),
        TransactionType::PinChange,
        0,
        getCurrentTimestamp(),
        TransactionStatus::Success,
        accountNumber,
        "",
        generateNextReferenceId(),
        "Customer credential PIN updated"
    );
    m_transactions.push_back(pinTxn);
    m_fileManager.appendTransaction(pinTxn, saveErr);

    return true;
}

std::vector<Transaction> Bank::getCustomerTransactions(const std::string& accountNumber) const {
    std::vector<Transaction> result;
    for (const auto& txn : m_transactions) {
        if (txn.getSenderAccount() == accountNumber || txn.getRecipientAccount() == accountNumber) {
            result.push_back(txn);
        }
    }
    return result;
}

std::vector<Account> Bank::getAllAccounts() const {
    std::vector<Account> list;
    list.reserve(m_accounts.size());
    for (const auto& pair : m_accounts) {
        list.push_back(pair.second);
    }
    return list;
}

BankingStatistics Bank::getStatistics() const {
    BankingStatistics stats;
    stats.totalAccounts = m_accounts.size();
    for (const auto& pair : m_accounts) {
        const Account& acc = pair.second;
        if (acc.isActive()) {
            stats.activeAccounts++;
            stats.totalActiveBalancePaise += acc.getBalancePaise();
        } else {
            stats.closedAccounts++;
        }
    }

    stats.totalTransactions = m_transactions.size();
    for (const auto& txn : m_transactions) {
        stats.totalVolumePaise += txn.getAmountPaise();
    }
    return stats;
}

bool Bank::closeAccount(const std::string& accountNumber, std::string& outErrorMessage) {
    Account* acc = getAccount(accountNumber);
    if (!acc) {
        outErrorMessage = "Account " + accountNumber + " not found.";
        return false;
    }
    if (!acc->isActive()) {
        outErrorMessage = "Account " + accountNumber + " is already closed.";
        return false;
    }
    if (acc->getBalancePaise() != 0) {
        outErrorMessage = "Closure rejected: Account balance must be exactly Rs. 0.00. Current balance is " +
                          acc->getFormattedBalance() + ". Please withdraw or transfer remaining balance first.";
        return false;
    }

    acc->closeAccount();

    std::string saveErr;
    if (!m_fileManager.saveAccounts(m_accounts, saveErr)) {
        outErrorMessage = "Persistence failure during account closure: " + saveErr;
        return false;
    }

    Transaction txn(
        generateNextTransactionId(),
        TransactionType::AccountClosure,
        0,
        getCurrentTimestamp(),
        TransactionStatus::Success,
        accountNumber,
        "",
        generateNextReferenceId(),
        "Account formally closed by administrator"
    );
    m_transactions.push_back(txn);
    m_fileManager.appendTransaction(txn, saveErr);

    return true;
}

std::vector<Transaction> Bank::getRecentTransactions(size_t limit) const {
    std::vector<Transaction> result = m_transactions;
    std::reverse(result.begin(), result.end());
    if (result.size() > limit) {
        result.resize(limit);
    }
    return result;
}
