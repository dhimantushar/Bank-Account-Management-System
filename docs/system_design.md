# System Design & Architecture Document

**Project:** Bank Account Management System  
**Document Version:** 1.0.0 (Academic Specification)  
**Standard:** C++17 Modular Object-Oriented Architecture  

---

## 1. System Overview

The **Bank Account Management System** is architected according to the **Layered Architectural Pattern** with strict separation between Presentation, Application Domain, Security Services, and Persistence layers.

```mermaid
graph TD
    UI[Presentation Layer: UserInterface] --> Bank[Domain Layer: Bank Controller]
    Bank --> Auth[Security Subsystem: AuthenticationService]
    Bank --> FM[Data Access Layer: FileManager]
    Bank --> Models[Entities: Account & Transaction]
    FM --> Disk[(Physical Storage: data/*.txt)]
```

---

## 2. Class Responsibilities & Collaborations

```mermaid
classDiagram
    class Account {
        -string m_accountNumber
        -string m_customerId
        -string m_customerName
        -int64_t m_balancePaise
        -string m_pinHash
        -string m_salt
        -string m_openingDate
        -AccountStatus m_status
        +deposit(amountPaise)
        +withdraw(amountPaise, minBalancePaise)
        +changePin(newHash, newSalt)
        +closeAccount()
        +serialize() string
        +deserialize(line) Account$
    }

    class Transaction {
        -string m_transactionId
        -TransactionType m_type
        -int64_t m_amountPaise
        -string m_timestamp
        -TransactionStatus m_status
        -string m_senderAccount
        -string m_recipientAccount
        -string m_referenceId
        -string m_description
        +serialize() string
        +deserialize(line) Transaction$
    }

    class AuthenticationService {
        -map failedAttempts
        -string m_adminUsername
        -string m_adminPasswordHash
        -string m_adminSalt
        +generateSalt(length) string$
        +hashPin(pin, salt) string$
        +constantTimeCompare(a, b) bool$
        +verifyCustomerCredentials(...) bool
        +verifyAdminCredentials(...) bool
        +isAccountLocked(...) bool
    }

    class FileManager {
        -string m_dataDirectory
        +initializeStorage()
        +loadAccounts(...) bool
        +saveAccounts(...) bool
        +loadTransactions(...) bool
        +appendTransaction(...) bool
        +loadAdminConfig(...) bool
        +saveAdminConfig(...) bool
    }

    class Bank {
        -map~string, Account~ m_accounts
        -vector~Transaction~ m_transactions
        -FileManager m_fileManager
        -AuthenticationService m_authService
        +createAccount(...) Account
        +depositMoney(...) bool
        +withdrawMoney(...) bool
        +transferMoney(...) bool
        +changeCustomerPin(...) bool
        +closeAccount(...) bool
        +getStatistics() BankingStatistics
    }

    class UserInterface {
        +displayMainMenu()$
        +displayCustomerMenu()$
        +displayAdminMenu()$
        +readRupeeAmount(prompt)$ int64_t
        +readPin(prompt)$ string
        +displayAccountsTable(accounts)$
        +displayStatistics(stats)$
    }

    Bank *-- FileManager
    Bank *-- AuthenticationService
    Bank o-- Account
    Bank o-- Transaction
    UserInterface ..> Bank
```

---

## 3. Core Workflows & Sequence Diagrams

### 3.1 Account Creation Workflow
```mermaid
sequenceDiagram
    actor Customer
    participant UI as UserInterface
    participant Bank as Bank
    participant Auth as AuthenticationService
    participant FM as FileManager

    Customer->>UI: Enter Name, PIN, Initial Deposit
    UI->>UI: Validate format & minimum deposit (₹500.00)
    UI->>Bank: createAccount(name, pin, depositPaise)
    Bank->>Auth: generateSalt(16)
    Auth-->>Bank: salt
    Bank->>Auth: hashPin(pin, salt)
    Auth-->>Bank: pinHash
    Bank->>Bank: Instantiate Account & Opening Deposit Txn
    Bank->>FM: saveAccounts(m_accounts)
    FM-->>Bank: success
    Bank->>FM: appendTransaction(openingTxn)
    FM-->>Bank: success
    Bank-->>UI: Account Created (ACC1000X)
    UI-->>Customer: Display Welcome Card & Receipt
```

### 3.2 Customer Authentication with Lockout Workflow
```mermaid
sequenceDiagram
    actor Customer
    participant UI as UserInterface
    participant Bank as Bank
    participant Auth as AuthenticationService

    Customer->>UI: Provide Account Number & 4-Digit PIN
    UI->>Bank: getAccount(accNo)
    Bank-->>UI: Account Entity
    UI->>Auth: isAccountLocked(accNo)
    alt Account is Locked
        Auth-->>UI: Locked (remainingSeconds)
        UI-->>Customer: Lockout Alert (Wait X seconds)
    else Account is Active
        UI->>Auth: verifyCustomerCredentials(accNo, pin, storedHash, salt)
        alt Password Match
            Auth->>Auth: recordSuccessfulLogin(accNo)
            Auth-->>UI: Success
            UI-->>Customer: Enter Customer Portal
        else Password Mismatch
            Auth->>Auth: recordFailedLogin(accNo)
            alt Attempts >= 3
                Auth->>Auth: Set isLocked = true (+30s expiry)
                Auth-->>UI: Lockout Triggered
            else Attempts < 3
                Auth-->>UI: Failure (Attempts Remaining)
            end
            UI-->>Customer: Display Error Message
        end
    end
```

### 3.3 Two-Phase Inter-Account Transfer Workflow
```mermaid
sequenceDiagram
    actor Sender
    participant UI as UserInterface
    participant Bank as Bank
    participant SenderAcc as Sender Account
    participant RecipientAcc as Recipient Account
    participant FM as FileManager

    Sender->>UI: Transfer ₹1,500.00 to ACC10002
    UI->>Bank: transferMoney(ACC10001, ACC10002, 150000)
    Bank->>Bank: Validate sender & recipient active status
    Bank->>SenderAcc: Verify (balance - amount >= MIN_BALANCE)
    Note over Bank: Phase 1: In-Memory Balance Mutation
    Bank->>SenderAcc: withdraw(amount)
    Bank->>RecipientAcc: deposit(amount)
    Note over Bank: Phase 2: Atomic Disk Persistence
    Bank->>FM: saveAccounts(m_accounts)
    alt Disk Write Succeeded
        FM-->>Bank: Write OK
        Bank->>FM: appendTransaction(transferOutTxn)
        Bank->>FM: appendTransaction(transferInTxn)
        Bank-->>UI: Transfer Successful
        UI-->>Sender: Display Dual Linked Receipts
    else Disk Write Failed
        FM-->>Bank: Disk Failure!
        Note over Bank: Rollback Handler Triggered
        Bank->>SenderAcc: deposit(amount) [Rollback]
        Bank->>RecipientAcc: withdraw(amount) [Rollback]
        Bank-->>UI: Exception: Transaction Aborted, State Restored
        UI-->>Sender: Error: System Fault, No Funds Debited
    end
```

### 3.4 Regulatory Account Closure Workflow
```mermaid
sequenceDiagram
    actor Admin
    participant UI as UserInterface
    participant Bank as Bank
    participant Acc as Target Account
    participant FM as FileManager

    Admin->>UI: Close Account ACC10001
    UI->>Bank: closeAccount("ACC10001")
    Bank->>Acc: Check balance == 0 paise
    alt Balance > 0
        Bank-->>UI: Reject: Must liquidate balance to ₹0.00 first
        UI-->>Admin: Show Current Balance & Rejection Message
    else Balance == 0
        Bank->>Acc: setStatus(AccountStatus::Closed)
        Bank->>FM: saveAccounts(m_accounts)
        Bank->>FM: appendTransaction(closureTxn)
        Bank-->>UI: Closure Confirmed
        UI-->>Admin: Display Success Card
    end
```

---

## 4. File-Storage Design & Schema

Storage files reside in `data/` and use standard single-line delimited formatting:

### `accounts.txt`
```text
# Format: AccountNumber|CustomerId|CustomerName|BalancePaise|PinHash|Salt|OpeningDate|Status
ACC10001|CUST10001|Rohan Sharma|1500000|c67f3edab39c60998edc23c49f8fd2b1|9f8e7d6c5b4a3120|2026-10-15 09:30:00|Active
```

### `transactions.txt`
```text
# Format: TxnId|Type|AmountPaise|Timestamp|Status|SenderAcc|RecipientAcc|RefId|Description
TXN100001|OPENING_DEPOSIT|1000000|2026-10-15 09:30:00|SUCCESS|-|ACC10001|REF1729000101|Initial opening deposit
TXN100007|TRANSFER_OUT|150000|2026-10-22 10:14:02|SUCCESS|ACC10001|ACC10002|REF1729001010|Transfer to ACC10002
TXN100008|TRANSFER_IN|150000|2026-10-22 10:14:02|SUCCESS|ACC10001|ACC10002|REF1729001010|Transfer from ACC10001
```

### `admin_config.txt`
```text
# Format: Username|PasswordHash|Salt
admin|ed0dc3a293f78fd8046962ca75f16d7e|a1b2c3d4e5f60718
```

---

## 5. Error Handling & Exception Management

The system follows a strict hierarchical exception handling model:
- `std::invalid_argument`: Thrown for semantic user errors (negative numbers, illegal characters in customer names, self-transfers).
- `std::runtime_error`: Thrown for state rule violations (attempting operations on closed accounts, insufficient balance).
- `std::overflow_error`: Thrown when amounts breach integer limits.
- `std::ios_base::failure`: Captured and translated into understandable operational warnings by `FileManager`.
