#include <iostream>
#include <string>
#include <memory>
#include "Bank.h"
#include "UserInterface.h"

void handleCustomerSession(Bank& bank, const std::string& accountNumber) {
    while (true) {
        Account* acc = bank.getAccount(accountNumber);
        if (!acc) {
            UserInterface::showError("Account session invalidated.");
            break;
        }

        UserInterface::displayCustomerMenu(acc->getCustomerName(), acc->getAccountNumber());
        int choice = UserInterface::readInt("Enter your choice (1-8): ", 1, 8);

        if (choice == 1) {
            // View Account Details
            UserInterface::displayAccountDetails(*acc);
            UserInterface::pause();
        } else if (choice == 2) {
            // Check Balance
            UserInterface::displayAccountBalance(*acc);
            UserInterface::pause();
        } else if (choice == 3) {
            // Deposit Money
            UserInterface::displayHeader("DEPOSIT MONEY");
            std::cout << "  Current Balance: " << acc->getFormattedBalance() << "\n";
            int64_t amountPaise = UserInterface::readRupeeAmount("  Enter deposit amount (in Rs.): ");
            try {
                Transaction txn;
                if (bank.depositMoney(accountNumber, amountPaise, txn)) {
                    UserInterface::showSuccess("Deposit completed successfully!");
                    UserInterface::displayTransactionReceipt(txn, "DEPOSIT RECEIPT");
                }
            } catch (const std::exception& e) {
                UserInterface::showError(e.what());
            }
            UserInterface::pause();
        } else if (choice == 4) {
            // Withdraw Money
            UserInterface::displayHeader("WITHDRAW MONEY");
            std::cout << "  Current Balance       : " << acc->getFormattedBalance() << "\n";
            std::cout << "  Mandatory Min Balance : Rs. " << (static_cast<double>(Bank::getMinBalancePaise()) / 100.0) << "\n";
            int64_t amountPaise = UserInterface::readRupeeAmount("  Enter withdrawal amount (in Rs.): ");
            try {
                Transaction txn;
                if (bank.withdrawMoney(accountNumber, amountPaise, txn)) {
                    UserInterface::showSuccess("Withdrawal completed successfully!");
                    UserInterface::displayTransactionReceipt(txn, "WITHDRAWAL RECEIPT");
                }
            } catch (const std::exception& e) {
                UserInterface::showError(e.what());
            }
            UserInterface::pause();
        } else if (choice == 5) {
            // Transfer Money
            UserInterface::displayHeader("TRANSFER MONEY");
            std::cout << "  Your Account   : " << acc->getAccountNumber() << " (" << acc->getCustomerName() << ")\n";
            std::cout << "  Current Balance: " << acc->getFormattedBalance() << "\n";
            std::string recipientAcc = UserInterface::readString("  Enter recipient account number (e.g. ACC10002): ");
            int64_t amountPaise = UserInterface::readRupeeAmount("  Enter transfer amount (in Rs.): ");

            if (UserInterface::confirmAction("  Are you sure you want to proceed with this transfer?")) {
                try {
                    Transaction senderTxn, recipientTxn;
                    if (bank.transferMoney(accountNumber, recipientAcc, amountPaise, senderTxn, recipientTxn)) {
                        UserInterface::showSuccess("Transfer processed and reconciled successfully!");
                        UserInterface::displayTransferReceipt(senderTxn, recipientTxn);
                    }
                } catch (const std::exception& e) {
                    UserInterface::showError(e.what());
                }
            } else {
                UserInterface::showInfo("Transfer cancelled by user.");
            }
            UserInterface::pause();
        } else if (choice == 6) {
            // View Transaction History
            UserInterface::displayHeader("ACCOUNT TRANSACTION HISTORY");
            auto txns = bank.getCustomerTransactions(accountNumber);
            UserInterface::displayTransactionHistory(txns);
            UserInterface::pause();
        } else if (choice == 7) {
            // Change PIN
            UserInterface::displayHeader("CHANGE ACCOUNT PIN");
            std::string currentPin = UserInterface::readPin("  Enter current 4-digit PIN: ");
            std::string newPin = UserInterface::readPin("  Enter new 4-digit PIN: ");
            std::string confirmPin = UserInterface::readPin("  Confirm new 4-digit PIN: ");

            if (newPin != confirmPin) {
                UserInterface::showError("New PIN and confirmation PIN do not match.");
            } else {
                try {
                    if (bank.changeCustomerPin(accountNumber, currentPin, newPin)) {
                        UserInterface::showSuccess("PIN changed successfully. Please remember your new PIN.");
                    }
                } catch (const std::exception& e) {
                    UserInterface::showError(e.what());
                }
            }
            UserInterface::pause();
        } else if (choice == 8) {
            // Logout
            UserInterface::showSuccess("Customer logged out successfully.");
            break;
        }
    }
}

void handleAdminSession(Bank& bank) {
    while (true) {
        UserInterface::displayAdminMenu();
        int choice = UserInterface::readInt("Enter administrator choice (1-7): ", 1, 7);

        if (choice == 1) {
            // View All Accounts
            UserInterface::displayHeader("ALL REGISTERED BANK ACCOUNTS");
            auto accounts = bank.getAllAccounts();
            UserInterface::displayAccountsTable(accounts);
            UserInterface::pause();
        } else if (choice == 2) {
            // Search Account by Account Number
            UserInterface::displayHeader("SEARCH ACCOUNT");
            std::string accNo = UserInterface::readString("  Enter Account Number to lookup: ");
            const Account* acc = bank.getAccount(accNo);
            if (acc) {
                UserInterface::showSuccess("Account located!");
                UserInterface::displayAccountDetails(*acc);
            } else {
                UserInterface::showError("No account found matching account number " + accNo);
            }
            UserInterface::pause();
        } else if (choice == 3) {
            // View Account Details & Audit Trail
            UserInterface::displayHeader("VIEW ACCOUNT AUDIT PROFILE");
            std::string accNo = UserInterface::readString("  Enter Account Number: ");
            const Account* acc = bank.getAccount(accNo);
            if (acc) {
                UserInterface::displayAccountDetails(*acc);
                std::cout << "\n  Transactions associated with " << accNo << ":\n";
                auto txns = bank.getCustomerTransactions(accNo);
                UserInterface::displayTransactionHistory(txns);
            } else {
                UserInterface::showError("Account not found.");
            }
            UserInterface::pause();
        } else if (choice == 4) {
            // View Banking Statistics
            UserInterface::displayHeader("EXECUTIVE BANKING STATISTICS");
            auto stats = bank.getStatistics();
            UserInterface::displayStatistics(stats);
            UserInterface::pause();
        } else if (choice == 5) {
            // Close Bank Account
            UserInterface::displayHeader("CLOSE BANK ACCOUNT");
            std::string accNo = UserInterface::readString("  Enter Account Number to close: ");
            const Account* acc = bank.getAccount(accNo);
            if (!acc) {
                UserInterface::showError("Account " + accNo + " does not exist.");
            } else {
                UserInterface::displayAccountDetails(*acc);
                if (acc->getBalancePaise() != 0) {
                    UserInterface::showWarning("Account balance is not Rs. 0.00. Banking regulations require zero balance before account closure.");
                }

                if (UserInterface::confirmAction("  Are you sure you want to permanently close account " + accNo + "?")) {
                    std::string err;
                    if (bank.closeAccount(accNo, err)) {
                        UserInterface::showSuccess("Account " + accNo + " has been successfully closed.");
                    } else {
                        UserInterface::showError(err);
                    }
                } else {
                    UserInterface::showInfo("Account closure cancelled.");
                }
            }
            UserInterface::pause();
        } else if (choice == 6) {
            // View Recent Transactions
            UserInterface::displayHeader("RECENT SYSTEM TRANSACTIONS (AUDIT TRAIL)");
            auto recentTxns = bank.getRecentTransactions(25);
            UserInterface::displayTransactionHistory(recentTxns);
            UserInterface::pause();
        } else if (choice == 7) {
            // Logout
            UserInterface::showSuccess("Administrator signed out successfully.");
            break;
        }
    }
}

int main() {
    UserInterface::displayBanner();

    // Instantiate core bank subsystem
    Bank bank("Reserve Bank Simulator", "data");
    std::string initSummary;
    bank.initialize(initSummary);
    UserInterface::showInfo(initSummary);

    // Check first-time administrator configuration
    if (!bank.getAuthService().isAdminConfigured()) {
        std::cout << "\n================ FIRST-TIME ADMINISTRATOR SETUP ================\n";
        std::cout << "  No administrator credentials detected.\n";
        std::cout << "  Please initialize system administrator credentials now.\n";
        std::cout << "----------------------------------------------------------------\n";

        std::string adminUser = UserInterface::readString("  Set Admin Username: ");
        std::string adminPass = UserInterface::readString("  Set Admin Password (min 4 characters): ");
        while (adminPass.length() < 4) {
            std::cout << "  Password too short. Minimum 4 characters required.\n";
            adminPass = UserInterface::readString("  Set Admin Password: ");
        }

        bank.getAuthService().configureInitialAdmin(adminUser, adminPass);
        std::string saveErr;
        if (bank.getFileManager().saveAdminConfig(bank.getAuthService().getAdminUsername(),
                                                 bank.getAuthService().getAdminPasswordHash(),
                                                 bank.getAuthService().getAdminSalt(),
                                                 saveErr)) {
            UserInterface::showSuccess("Administrator account configured and encrypted successfully!");
        } else {
            UserInterface::showError("Failed to persist admin config: " + saveErr);
        }
        UserInterface::pause();
    }

    // Main interaction loop
    bool running = true;
    while (running) {
        UserInterface::displayMainMenu();
        int mainChoice = UserInterface::readInt("Select an option (1-4): ", 1, 4);

        switch (mainChoice) {
            case 1: {
                // Create New Bank Account
                UserInterface::displayHeader("CREATE NEW BANK ACCOUNT");
                std::cout << "  Minimum required initial deposit: Rs. "
                          << (static_cast<double>(Bank::getMinInitialDepositPaise()) / 100.0) << "\n\n";

                std::string fullName = UserInterface::readString("  Enter customer full name: ");
                std::string err;
                while (!Bank::isValidName(fullName, err)) {
                    std::cout << "  " << err << "\n";
                    fullName = UserInterface::readString("  Enter customer full name: ");
                }

                std::string pin = UserInterface::readPin("  Set a 4-digit security PIN: ");
                std::string confirmPin = UserInterface::readPin("  Confirm 4-digit security PIN: ");
                if (pin != confirmPin) {
                    UserInterface::showError("PIN confirmation mismatch. Account creation cancelled.");
                    UserInterface::pause();
                    break;
                }

                int64_t initialDepositPaise = UserInterface::readRupeeAmount("  Enter initial deposit amount (in Rs.): ");
                while (initialDepositPaise < Bank::getMinInitialDepositPaise()) {
                    std::cout << "  Initial deposit must be at least Rs. "
                              << (static_cast<double>(Bank::getMinInitialDepositPaise()) / 100.0) << "\n";
                    initialDepositPaise = UserInterface::readRupeeAmount("  Enter initial deposit amount (in Rs.): ");
                }

                try {
                    Transaction openingTxn;
                    Account createdAcc = bank.createAccount(fullName, pin, initialDepositPaise, openingTxn);
                    UserInterface::showSuccess("Bank account created successfully!");
                    UserInterface::displayAccountDetails(createdAcc);
                    UserInterface::displayTransactionReceipt(openingTxn, "OPENING DEPOSIT RECEIPT");
                } catch (const std::exception& e) {
                    UserInterface::showError(e.what());
                }
                UserInterface::pause();
                break;
            }

            case 2: {
                // Customer Login
                UserInterface::displayHeader("CUSTOMER LOGIN");
                std::string accNo = UserInterface::readString("  Enter Account Number (e.g. ACC10001): ");

                Account* acc = bank.getAccount(accNo);
                if (!acc) {
                    UserInterface::showError("Authentication failed: Account number not found.");
                    UserInterface::pause();
                    break;
                }

                if (!acc->isActive()) {
                    UserInterface::showError("Access denied: Account " + accNo + " is closed.");
                    UserInterface::pause();
                    break;
                }

                int remSeconds = 0;
                if (bank.getAuthService().isAccountLocked(accNo, remSeconds)) {
                    UserInterface::showError("Account is temporarily locked. Please retry in " +
                                             std::to_string(remSeconds) + " second(s).");
                    UserInterface::pause();
                    break;
                }

                std::string enteredPin = UserInterface::readPin("  Enter 4-digit PIN: ");
                std::string authErr;
                if (bank.getAuthService().verifyCustomerCredentials(accNo, enteredPin, acc->getPinHash(), acc->getSalt(), authErr)) {
                    UserInterface::showSuccess("Authentication successful! Welcome, " + acc->getCustomerName() + ".");
                    handleCustomerSession(bank, accNo);
                } else {
                    UserInterface::showError(authErr);
                    UserInterface::pause();
                }
                break;
            }

            case 3: {
                // Administrator Login
                UserInterface::displayHeader("ADMINISTRATOR LOGIN");
                std::string adminUser = UserInterface::readString("  Enter Admin Username: ");
                std::string adminPass = UserInterface::readString("  Enter Admin Password: ");

                if (bank.getAuthService().verifyAdminCredentials(adminUser, adminPass)) {
                    UserInterface::showSuccess("Administrator privileges granted.");
                    handleAdminSession(bank);
                } else {
                    UserInterface::showError("Invalid administrator credentials. Access denied.");
                    UserInterface::pause();
                }
                break;
            }

            case 4: {
                // Exit Application
                UserInterface::showSuccess("All account records and audit logs are securely persisted.");
                std::cout << "  Thank you for using the Bank Account Management System.\n";
                running = false;
                break;
            }
        }
    }

    return 0;
}
