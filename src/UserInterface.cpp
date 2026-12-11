#include "UserInterface.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <cctype>

void UserInterface::clearScreen() {
    // In cross-platform terminal, print fresh spacing
    std::cout << "\n================================================================================\n";
}

void UserInterface::displayBanner() {
    std::cout << R"(
  ====================================================================
  *                 BANK ACCOUNT MANAGEMENT SYSTEM                   *
  *                 MCA Academic Capstone Project                    *
  *               C++17  |  Object-Oriented Design                   *
  ====================================================================
)" << std::endl;
}

void UserInterface::displayHeader(const std::string& title) {
    std::cout << "\n--------------------------------------------------------------------\n";
    std::cout << "  >>> " << title << "\n";
    std::cout << "--------------------------------------------------------------------\n";
}

void UserInterface::pause() {
    std::cout << "\n[Press Enter to continue...]";
    std::string dummy;
    std::getline(std::cin, dummy);
}

void UserInterface::showSuccess(const std::string& message) {
    std::cout << "\n[SUCCESS] " << message << "\n";
}

void UserInterface::showError(const std::string& message) {
    std::cout << "\n[ERROR] " << message << "\n";
}

void UserInterface::showWarning(const std::string& message) {
    std::cout << "\n[WARNING] " << message << "\n";
}

void UserInterface::showInfo(const std::string& message) {
    std::cout << "\n[INFO] " << message << "\n";
}

void UserInterface::displayMainMenu() {
    std::cout << "\n============== MAIN APPLICATION MENU ==============\n";
    std::cout << "  1. Create New Bank Account\n";
    std::cout << "  2. Customer Login\n";
    std::cout << "  3. Administrator Login\n";
    std::cout << "  4. Exit Application\n";
    std::cout << "====================================================\n";
}

void UserInterface::displayCustomerMenu(const std::string& customerName, const std::string& accountNumber) {
    std::cout << "\n=========== CUSTOMER PORTAL : " << accountNumber << " ===========\n";
    std::cout << "  Logged in as: " << customerName << "\n";
    std::cout << "----------------------------------------------------\n";
    std::cout << "  1. View Account Details\n";
    std::cout << "  2. Check Account Balance\n";
    std::cout << "  3. Deposit Money\n";
    std::cout << "  4. Withdraw Money\n";
    std::cout << "  5. Transfer Money\n";
    std::cout << "  6. View Transaction History\n";
    std::cout << "  7. Change PIN\n";
    std::cout << "  8. Logout\n";
    std::cout << "====================================================\n";
}

void UserInterface::displayAdminMenu() {
    std::cout << "\n============== ADMINISTRATOR PORTAL ================\n";
    std::cout << "  Authorized Role: System Administrator\n";
    std::cout << "----------------------------------------------------\n";
    std::cout << "  1. View All Accounts\n";
    std::cout << "  2. Search Account by Account Number\n";
    std::cout << "  3. View Account Details\n";
    std::cout << "  4. View Banking Statistics\n";
    std::cout << "  5. Close Bank Account\n";
    std::cout << "  6. View Recent Transactions\n";
    std::cout << "  7. Logout\n";
    std::cout << "====================================================\n";
}

int UserInterface::readInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string input;
        if (!std::getline(std::cin, input)) {
            std::cin.clear();
            continue;
        }

        // Trim
        size_t first = input.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            std::cout << "  Invalid input: Cannot be empty. Please enter a number.\n";
            continue;
        }
        size_t last = input.find_last_not_of(" \t\r\n");
        std::string trimmed = input.substr(first, (last - first + 1));

        try {
            size_t idx = 0;
            long long val = std::stoll(trimmed, &idx);
            if (idx != trimmed.length()) {
                std::cout << "  Invalid input: Non-numeric characters detected.\n";
                continue;
            }
            if (val < minVal || val > maxVal) {
                std::cout << "  Value out of range. Expected between " << minVal << " and " << maxVal << ".\n";
                continue;
            }
            return static_cast<int>(val);
        } catch (...) {
            std::cout << "  Invalid numerical format. Please retry.\n";
        }
    }
}

std::string UserInterface::readString(const std::string& prompt, bool allowEmpty) {
    while (true) {
        std::cout << prompt;
        std::string input;
        if (!std::getline(std::cin, input)) {
            std::cin.clear();
            continue;
        }

        size_t first = input.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            if (allowEmpty) return "";
            std::cout << "  Input cannot be empty. Please enter a valid value.\n";
            continue;
        }
        size_t last = input.find_last_not_of(" \t\r\n");
        std::string trimmed = input.substr(first, (last - first + 1));

        if (trimmed.find('|') != std::string::npos) {
            std::cout << "  Security check: Character '|' is reserved as a storage delimiter. Please omit it.\n";
            continue;
        }
        return trimmed;
    }
}

std::string UserInterface::readPin(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string input;
        if (!std::getline(std::cin, input)) {
            std::cin.clear();
            continue;
        }

        size_t first = input.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            std::cout << "  PIN cannot be empty. Please enter a 4-digit numeric PIN.\n";
            continue;
        }
        size_t last = input.find_last_not_of(" \t\r\n");
        std::string trimmed = input.substr(first, (last - first + 1));

        if (Bank::isValidPin(trimmed)) {
            return trimmed;
        }
        std::cout << "  Invalid PIN: Must consist of exactly four digits (0000 - 9999).\n";
    }
}

int64_t UserInterface::readRupeeAmount(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string input;
        if (!std::getline(std::cin, input)) {
            std::cin.clear();
            continue;
        }

        size_t first = input.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            std::cout << "  Amount cannot be empty.\n";
            continue;
        }
        size_t last = input.find_last_not_of(" \t\r\n");
        std::string trimmed = input.substr(first, (last - first + 1));

        // Strip leading Rs. or Rs or INR if user typed it
        if (trimmed.rfind("Rs.", 0) == 0) trimmed = trimmed.substr(3);
        else if (trimmed.rfind("Rs", 0) == 0) trimmed = trimmed.substr(2);
        else if (trimmed.rfind("INR", 0) == 0) trimmed = trimmed.substr(3);

        first = trimmed.find_first_not_of(" \t");
        if (first != std::string::npos) trimmed = trimmed.substr(first);

        // Disallow negative sign
        if (!trimmed.empty() && trimmed[0] == '-') {
            std::cout << "  Amount must be positive. Negative values are not permitted.\n";
            continue;
        }

        // Parse integer rupees and decimal paise without float arithmetic
        size_t dotPos = trimmed.find('.');
        std::string rupeesPart = (dotPos == std::string::npos) ? trimmed : trimmed.substr(0, dotPos);
        std::string paisePart = (dotPos == std::string::npos) ? "00" : trimmed.substr(dotPos + 1);

        if (rupeesPart.empty() && dotPos != std::string::npos) {
            rupeesPart = "0";
        }

        bool valid = true;
        for (char c : rupeesPart) {
            if (!std::isdigit(static_cast<unsigned char>(c))) {
                valid = false;
                break;
            }
        }
        for (char c : paisePart) {
            if (!std::isdigit(static_cast<unsigned char>(c))) {
                valid = false;
                break;
            }
        }

        if (!valid || rupeesPart.empty()) {
            std::cout << "  Invalid monetary amount. Format as e.g. 1500 or 1500.50\n";
            continue;
        }

        // Normalize paise part to 2 decimal places
        if (paisePart.length() == 0) paisePart = "00";
        else if (paisePart.length() == 1) paisePart += "0";
        else if (paisePart.length() > 2) paisePart = paisePart.substr(0, 2);

        try {
            int64_t rupees = std::stoll(rupeesPart);
            int64_t paise = std::stoll(paisePart);

            if (rupees > 100000000LL) { // 10 Crore limit
                std::cout << "  Amount exceeds maximum transaction threshold of Rs. 10,00,00,000.00\n";
                continue;
            }

            int64_t totalPaise = (rupees * 100) + paise;
            if (totalPaise <= 0) {
                std::cout << "  Amount must be strictly greater than Rs. 0.00.\n";
                continue;
            }
            return totalPaise;
        } catch (...) {
            std::cout << "  Numerical overflow. Please enter a smaller amount.\n";
        }
    }
}

bool UserInterface::confirmAction(const std::string& prompt) {
    while (true) {
        std::cout << prompt << " (y/n): ";
        std::string input;
        if (!std::getline(std::cin, input)) {
            std::cin.clear();
            continue;
        }
        size_t first = input.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) continue;
        char c = std::tolower(static_cast<unsigned char>(input[first]));
        if (c == 'y') return true;
        if (c == 'n') return false;
        std::cout << "  Please enter 'y' for yes or 'n' for no.\n";
    }
}

void UserInterface::displayAccountDetails(const Account& account) {
    std::cout << "\n================ ACCOUNT INFORMATION ================\n";
    std::cout << "  Account Number      : " << account.getAccountNumber() << "\n";
    std::cout << "  Customer Identifier : " << account.getCustomerId() << "\n";
    std::cout << "  Full Legal Name     : " << account.getCustomerName() << "\n";
    std::cout << "  Opening Date/Time   : " << account.getOpeningDate() << "\n";
    std::cout << "  Account Status      : " << accountStatusToString(account.getStatus()) << "\n";
    std::cout << "  Current Balance     : " << account.getFormattedBalance() << "\n";
    std::cout << "====================================================\n";
}

void UserInterface::displayAccountBalance(const Account& account) {
    std::cout << "\n================= BALANCE INQUIRY ==================\n";
    std::cout << "  Account Holder      : " << account.getCustomerName() << "\n";
    std::cout << "  Account Number      : " << account.getAccountNumber() << "\n";
    std::cout << "  Account Status      : " << accountStatusToString(account.getStatus()) << "\n";
    std::cout << "  Available Balance   : " << account.getFormattedBalance() << "\n";
    std::cout << "====================================================\n";
}

void UserInterface::displayTransactionReceipt(const Transaction& txn, const std::string& title) {
    std::cout << "\n================ " << title << " ================\n";
    std::cout << "  Transaction ID      : " << txn.getTransactionId() << "\n";
    std::cout << "  Operation Type      : " << transactionTypeToString(txn.getType()) << "\n";
    std::cout << "  Amount              : " << txn.getFormattedAmount() << "\n";
    std::cout << "  Timestamp           : " << txn.getTimestamp() << "\n";
    std::cout << "  Outcome Status      : " << transactionStatusToString(txn.getStatus()) << "\n";
    if (!txn.getSenderAccount().empty()) {
        std::cout << "  Sender Account      : " << txn.getSenderAccount() << "\n";
    }
    if (!txn.getRecipientAccount().empty()) {
        std::cout << "  Recipient Account   : " << txn.getRecipientAccount() << "\n";
    }
    if (!txn.getReferenceId().empty()) {
        std::cout << "  Reference Reference : " << txn.getReferenceId() << "\n";
    }
    if (!txn.getDescription().empty()) {
        std::cout << "  Description         : " << txn.getDescription() << "\n";
    }
    std::cout << "====================================================\n";
}

void UserInterface::displayTransferReceipt(const Transaction& senderTxn, const Transaction& recipientTxn) {
    std::cout << "\n============== INTER-ACCOUNT TRANSFER RECEIPT ==============\n";
    std::cout << "  Transfer Reference  : " << senderTxn.getReferenceId() << "\n";
    std::cout << "  Amount Transferred  : " << senderTxn.getFormattedAmount() << "\n";
    std::cout << "  Timestamp           : " << senderTxn.getTimestamp() << "\n";
    std::cout << "  Sender Account      : " << senderTxn.getSenderAccount() << " (Debited)\n";
    std::cout << "  Recipient Account   : " << recipientTxn.getRecipientAccount() << " (Credited)\n";
    std::cout << "  Sender Txn ID       : " << senderTxn.getTransactionId() << "\n";
    std::cout << "  Recipient Txn ID    : " << recipientTxn.getTransactionId() << "\n";
    std::cout << "  Transfer Status     : SUCCESSFUL (Atomic Two-Phase Commit)\n";
    std::cout << "============================================================\n";
}

void UserInterface::displayTransactionHistory(const std::vector<Transaction>& transactions) {
    if (transactions.empty()) {
        showInfo("No transaction records found for this account.");
        return;
    }

    std::cout << "\n----------------------------------------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(12) << "Txn ID"
              << std::setw(18) << "Type"
              << std::setw(16) << "Amount"
              << std::setw(21) << "Date & Time"
              << std::setw(10) << "Status"
              << std::setw(25) << "Counterparty / Description" << "\n";
    std::cout << "----------------------------------------------------------------------------------------------------\n";

    for (const auto& txn : transactions) {
        std::string counterparty = "-";
        if (txn.getType() == TransactionType::TransferOut) {
            counterparty = "To: " + txn.getRecipientAccount();
        } else if (txn.getType() == TransactionType::TransferIn) {
            counterparty = "From: " + txn.getSenderAccount();
        } else if (!txn.getDescription().empty()) {
            counterparty = txn.getDescription();
        }

        std::cout << std::left << std::setw(12) << txn.getTransactionId()
                  << std::setw(18) << transactionTypeToString(txn.getType())
                  << std::setw(16) << txn.getFormattedAmount()
                  << std::setw(21) << txn.getTimestamp()
                  << std::setw(10) << transactionStatusToString(txn.getStatus())
                  << std::setw(25) << counterparty.substr(0, 24) << "\n";
    }
    std::cout << "----------------------------------------------------------------------------------------------------\n";
    std::cout << "  Total Records: " << transactions.size() << "\n";
}

void UserInterface::displayAccountsTable(const std::vector<Account>& accounts) {
    if (accounts.empty()) {
        showInfo("No accounts currently registered in the banking system.");
        return;
    }

    std::cout << "\n---------------------------------------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(12) << "Acc No."
              << std::setw(12) << "Cust ID"
              << std::setw(24) << "Account Holder"
              << std::setw(16) << "Balance"
              << std::setw(10) << "Status"
              << std::setw(20) << "Opening Date" << "\n";
    std::cout << "---------------------------------------------------------------------------------------------------\n";

    for (const auto& acc : accounts) {
        std::cout << std::left << std::setw(12) << acc.getAccountNumber()
                  << std::setw(12) << acc.getCustomerId()
                  << std::setw(24) << acc.getCustomerName().substr(0, 23)
                  << std::setw(16) << acc.getFormattedBalance()
                  << std::setw(10) << accountStatusToString(acc.getStatus())
                  << std::setw(20) << acc.getOpeningDate() << "\n";
    }
    std::cout << "---------------------------------------------------------------------------------------------------\n";
    std::cout << "  Total Accounts Listed: " << accounts.size() << "\n";
}

void UserInterface::displayStatistics(const BankingStatistics& stats) {
    int64_t wholeRupees = stats.totalActiveBalancePaise / 100;
    int64_t remainderPaise = stats.totalActiveBalancePaise % 100;

    int64_t volRupees = stats.totalVolumePaise / 100;
    int64_t volPaise = stats.totalVolumePaise % 100;

    std::cout << "\n================= BANKING SYSTEM STATISTICS =================\n";
    std::cout << "  Total Accounts Registered     : " << stats.totalAccounts << "\n";
    std::cout << "  Active Bank Accounts          : " << stats.activeAccounts << "\n";
    std::cout << "  Closed Bank Accounts          : " << stats.closedAccounts << "\n";
    std::cout << "  Total Active Vault Deposits   : Rs. " << wholeRupees << "."
              << std::setfill('0') << std::setw(2) << remainderPaise << "\n";
    std::cout << "  Total Transactions Executed   : " << stats.totalTransactions << "\n";
    std::cout << "  Aggregate Transaction Volume  : Rs. " << volRupees << "."
              << std::setfill('0') << std::setw(2) << volPaise << "\n";
    std::cout << "=============================================================\n";
}
