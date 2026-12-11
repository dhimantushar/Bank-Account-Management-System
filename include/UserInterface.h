#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H

#include <string>
#include <vector>
#include "Account.h"
#include "Transaction.h"
#include "Bank.h"

/**
 * @class UserInterface
 * @brief Manages console input, validation, formatted rendering, menus, receipts, and tables.
 * 
 * Key Design Principles:
 * - Robust Input Sanitation: Stream state is checked and cleared after every read; prevents infinite loops.
 * - Exact Currency Input: Parses floating string into integer paise without float round-off.
 * - Separation of Concerns: UI only displays and gathers input; business decisions delegated to Bank.
 */
class UserInterface {
public:
    UserInterface() = default;
    ~UserInterface() = default;

    // Visual Headers & Dividers
    static void displayHeader(const std::string& title);
    static void displayBanner();
    static void pause();
    static void clearScreen();

    // Feedback Alerts
    static void showSuccess(const std::string& message);
    static void showError(const std::string& message);
    static void showWarning(const std::string& message);
    static void showInfo(const std::string& message);

    // Menu Displays
    static void displayMainMenu();
    static void displayCustomerMenu(const std::string& customerName, const std::string& accountNumber);
    static void displayAdminMenu();

    // Input Reading with Bulletproof Validation
    static int readInt(const std::string& prompt, int minVal, int maxVal);
    static std::string readString(const std::string& prompt, bool allowEmpty = false);
    static std::string readPin(const std::string& prompt);
    static int64_t readRupeeAmount(const std::string& prompt);
    static bool confirmAction(const std::string& prompt);

    // Presentation Views
    static void displayAccountDetails(const Account& account);
    static void displayAccountBalance(const Account& account);
    static void displayTransactionReceipt(const Transaction& txn, const std::string& title = "TRANSACTION RECEIPT");
    static void displayTransactionHistory(const std::vector<Transaction>& transactions);
    static void displayAccountsTable(const std::vector<Account>& accounts);
    static void displayStatistics(const BankingStatistics& stats);
    static void displayTransferReceipt(const Transaction& senderTxn, const Transaction& recipientTxn);
};

#endif // USER_INTERFACE_H
