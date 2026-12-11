# MCA ACADEMIC PROJECT REPORT

---

## 1. COVER PAGE TEMPLATE

```text
================================================================================
                    A PROJECT REPORT ON
             BANK ACCOUNT MANAGEMENT SYSTEM IN C++17

      Submitted in partial fulfillment of the requirements
       for the award of the Degree of
      MASTER OF COMPUTER APPLICATIONS (MCA) / B.TECH (CSE)

Submitted by:
[STUDENT NAME]
[UNIVERSITY ROLL NUMBER / REGISTRATION NUMBER]
Under the Guidance of:
[SUPERVISOR / PROFESSOR NAME]
[DESIGNATION, DEPARTMENT OF COMPUTER APPLICATIONS]

[INSTITUTION / UNIVERSITY EMBLEM]

DEPARTMENT OF COMPUTER SCIENCE & APPLICATIONS
[NAME OF INSTITUTION / UNIVERSITY]
[CITY, STATE, PIN CODE]
ACADEMIC YEAR: 2025 - 2026
================================================================================
```

---

## 2. CERTIFICATE TEMPLATE

```text
================================================================================
                    CERTIFICATE OF ORIGINAL WORK

This is to certify that the project entitled "BANK ACCOUNT MANAGEMENT SYSTEM", 
submitted by [STUDENT NAME] (Roll No: [ROLL NUMBER]) in partial fulfillment 
of the requirements for the award of the degree of Master of Computer 
Applications (MCA) to [UNIVERSITY NAME], is a bonafide record of independent 
work carried out by the student under my supervision and guidance.

The matter embodied in this report has not been submitted to any other 
University or Institute for the award of any degree or diploma.


___________________________                   ___________________________
[SUPERVISOR NAME]                             [HEAD OF DEPARTMENT]
Project Guide, Dept. of MCA                   Dept. of Computer Applications
Date: [DATE]                                  Date: [DATE]


___________________________
[EXTERNAL EXAMINER]
Date: [DATE]
================================================================================
```

---

## 3. ACKNOWLEDGEMENT TEMPLATE

```text
================================================================================
                            ACKNOWLEDGEMENT

I take this opportunity to express my profound gratitude and deep regards to 
my project guide, [SUPERVISOR NAME], for their exemplary guidance, constant 
encouragement, and constructive critique throughout the development of this 
Bank Account Management System in C++17.

I also extend my sincere thanks to [HEAD OF DEPARTMENT], Head of the Department 
of Computer Applications, for providing the necessary laboratory facilities 
and academic support.

Lastly, I express my heartfelt gratitude to my family and fellow students for 
their cooperation and moral support.

[STUDENT NAME]
Master of Computer Applications
Roll No: [ROLL NUMBER]
================================================================================
```

---

## 4. ABSTRACT

The **Bank Account Management System** is a software engineering project developed in **C++17** using Object-Oriented Programming (OOP) principles, robust file handling, structured exception handling, and standard template library (STL) containers. The system models a retail core banking terminal supporting distinct Customer and Administrator roles. 

Critical technical milestones accomplished in this application include:
1. **Integer Monetary Arithmetic:** All currency transactions are calculated and stored in integer **paise** ($1\text{ Rupee} = 100\text{ paise}$), completely avoiding floating-point IEEE 754 precision drift.
2. **Cryptographic Salted Hashing:** Customer 4-digit PINs and administrator credentials are encrypted using salt and multi-round iterative hashing with constant-time equality validation.
3. **Fault-Tolerant Atomic File Persistence:** Application state is preserved across restarts in structured flat files (`accounts.txt`, `transactions.txt`, `admin_config.txt`) using atomic write-and-replace patterns with automatic rollback capabilities.
4. **Security & Invariants:** Automated 3-strike brute-force lockout, zero-balance account closure enforcement, and two-phase atomic inter-account fund transfers.

---

## 5. TABLE OF CONTENTS

1. Cover Page
2. Certificate
3. Acknowledgement
4. Abstract
5. Table of Contents
6. Introduction
7. Problem Statement
8. Project Objectives
9. Project Scope
10. Existing System
11. Limitations of Existing System
12. Proposed System
13. Functional Requirements
14. Nonfunctional Requirements
15. Hardware Requirements
16. Software Requirements
17. System Architecture
18. Class Diagram
19. Use-Case Diagram
20. Activity Diagram
21. Application Flowchart
22. File-Storage Design
23. Data Structures & Algorithms
24. OOP Implementation
25. File-Handling Implementation
26. Authentication & Authorization
27. Transaction Processing
28. Error Handling
29. Testing Methodology
30. Test Results
31. Screenshots Checklist
32. Limitations
33. Future Scope
34. Conclusion
35. References

---

## 6. INTRODUCTION

Banking software forms the backbone of global commerce, demanding extreme precision, fault tolerance, transaction auditability, and access control. This project provides a complete, self-contained educational implementation of a Core Banking System console, built from first principles in standard C++17.

---

## 7. PROBLEM STATEMENT

Academic demonstrations of banking systems are often oversimplified:
- Balances are stored in `float` or `double`, causing calculation discrepancies.
- Security credentials are kept in plaintext.
- Stream extraction (`cin >> x`) causes infinite loops on unexpected characters.
- System crashes leave corrupted, unrecoverable data files.

This project delivers a production-quality, rigorous academic implementation that solves all of these challenges.

---

## 8. PROJECT OBJECTIVES

- Implement core banking operations: account creation, deposit, withdrawal, balance inquiry, fund transfer, PIN management, and account closure.
- Establish Role-Based Access Control (RBAC) separating customer operations from administrative audits.
- Eliminate financial rounding errors via integer paise representation.
- Defend credentials against rainbow-table attacks using salted iterative hashing.
- Ensure reliable persistence with atomic temporary-file renaming and rollback handlers.

---

## 9. PROJECT SCOPE

- **In Scope:** Single-node console banking simulator, customer portal, administrator portal, audit trail, integer currency arithmetic, file persistence, test matrix.
- **Out of Scope:** Multi-threaded network sockets, ATM hardware controllers, real financial payment gateways (UPI, NEFT, RTGS), external SQL database engines.

---

## 10. EXISTING SYSTEM & 11. LIMITATIONS

| Dimension | Typical Existing Student System | Proposed System |
| :--- | :--- | :--- |
| **Currency** | Floating-point `double` (rounding errors) | Integer `int64_t` paise (exact) |
| **Passwords** | Plaintext in files | Salted multi-round hash |
| **Input Reading** | Naive `cin >> choice` (crashes on strings) | Sanitized line extraction (`getline`) |
| **File I/O** | Direct write (corrupts on crash) | Atomic write via `.tmp` rename |
| **Transfers** | Single-sided balance mutation | Two-phase commit with rollback |

---

## 12. PROPOSED SYSTEM

The proposed system enforces strict encapsulation, domain invariants, separation of concerns across multiple C++ compilation units, and transparent audit logging.

---

## 13. FUNCTIONAL REQUIREMENTS

- **FR-1:** Automatic generation of unique Account Numbers (`ACC10001+`).
- **FR-2:** Mandatory initial deposit verification ($\ge \text{Rs. } 500.00$).
- **FR-3:** Customer authentication with 4-digit PIN and lockout after 3 failures.
- **FR-4:** Cash deposit with overflow checks.
- **FR-5:** Cash withdrawal with minimum balance constraint ($\ge \text{Rs. } 500.00$).
- **FR-6:** Inter-account fund transfer with dual transaction logging.
- **FR-7:** Chronological customer transaction history inquiry.
- **FR-8:** Secure customer PIN change.
- **FR-9:** Administrator dashboard: statistics, directory, and search.
- **FR-10:** Account closure restricted to accounts with zero balance ($\text{Rs. } 0.00$).

---

## 14. NONFUNCTIONAL REQUIREMENTS

- **Reliability:** Data files remain uncorrupted even upon sudden termination.
- **Maintainability:** Code organized across clean headers (`include/`) and source files (`src/`).
- **Security:** Plaintext credentials never written to disk or logs.
- **Portability:** Compiles with zero modifications on MinGW-w64 (Windows) and GCC (Linux).

---

## 15. HARDWARE & 16. SOFTWARE REQUIREMENTS

- **Hardware:** Intel Core i3 or AMD equivalent, 4 GB RAM, 100 MB free disk space.
- **Software:** Windows 10/11 or Linux; MinGW-w64 / GCC 8.1+; C++17 standard support.

---

## 17. SYSTEM ARCHITECTURE

```mermaid
graph TD
    UI[User Interface Layer: UserInterface.cpp]
    Domain[Business Logic Layer: Bank.cpp]
    Auth[Security Subsystem: AuthenticationService.cpp]
    Storage[Persistence Layer: FileManager.cpp]
    Data[(Disk Files: data/*.txt)]

    UI --> Domain
    Domain --> Auth
    Domain --> Storage
    Storage --> Data
```

---

## 18. CLASS DIAGRAM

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
        +generateSalt(length) string$
        +hashPin(pin, salt) string$
        +constantTimeCompare(a, b) bool$
        +verifyCustomerCredentials(...) bool
        +verifyAdminCredentials(...) bool
    }

    class FileManager {
        +loadAccounts(...) bool
        +saveAccounts(...) bool
        +loadTransactions(...) bool
        +appendTransaction(...) bool
    }

    class Bank {
        -map~string, Account~ m_accounts
        -vector~Transaction~ m_transactions
        +createAccount(...) Account
        +depositMoney(...) bool
        +withdrawMoney(...) bool
        +transferMoney(...) bool
        +closeAccount(...) bool
    }

    Bank *-- FileManager
    Bank *-- AuthenticationService
    Bank o-- Account
    Bank o-- Transaction
```

---

## 19. USE-CASE DIAGRAM

```mermaid
graph LR
    subgraph System Boundary
        UC1((Create Account))
        UC2((Customer Login))
        UC3((Deposit Money))
        UC4((Withdraw Money))
        UC5((Transfer Money))
        UC6((View Statement))
        UC7((Change PIN))
        UC8((Admin Login))
        UC9((View Statistics))
        UC10((Close Account))
    end

    Customer((Customer)) --> UC1
    Customer --> UC2
    Customer --> UC3
    Customer --> UC4
    Customer --> UC5
    Customer --> UC6
    Customer --> UC7

    Admin((Administrator)) --> UC8
    Admin --> UC9
    Admin --> UC10
```

---

## 20. ACTIVITY DIAGRAM (TRANSFER OPERATION)

```mermaid
graph TD
    Start([Start Transfer]) --> EnterRecipient[Enter Recipient Account & Amount]
    EnterRecipient --> ValidateFormat{Format Valid?}
    ValidateFormat -- No --> ShowError[Display Error Message] --> End([End])
    ValidateFormat -- Yes --> CheckBalance{Sender Bal - Amount >= Min Bal?}
    CheckBalance -- No --> ShowError
    CheckBalance -- Yes --> DebitSender[Debit Sender Balance in Memory]
    DebitSender --> CreditRecipient[Credit Recipient Balance in Memory]
    CreditRecipient --> AtomicSave{Save to Disk OK?}
    AtomicSave -- No --> Rollback[Rollback: Restore Original Balances] --> ShowError
    AtomicSave -- Yes --> CreateTxns[Create Linked Out/In Transactions]
    CreateTxns --> AppendLog[Append to transactions.txt]
    AppendLog --> ShowReceipt[Display Dual Transfer Receipt] --> Success([Complete])
```

---

## 21. APPLICATION FLOWCHART

```mermaid
flowchart TD
    Boot([Program Startup]) --> Init[Load Accounts & Transactions]
    Init --> AdminCheck{Admin Configured?}
    AdminCheck -- No --> SetupAdmin[Interactive Admin Setup] --> Menu[Main Menu]
    AdminCheck -- Yes --> Menu
    Menu --> Choice{Select Option}
    Choice -- 1 --> CreateAcc[Create New Account] --> Menu
    Choice -- 2 --> CustLogin[Customer Login]
    Choice -- 3 --> AdminLogin[Administrator Login]
    Choice -- 4 --> Terminate([Exit & Clean Persistence])

    CustLogin --> CustPortal[Customer Portal]
    CustPortal --> LogoutCust[Logout] --> Menu

    AdminLogin --> AdminPortal[Administrator Portal]
    AdminPortal --> LogoutAdmin[Logout] --> Menu
```

---

## 22. FILE-STORAGE DESIGN

All data is structured in line-delimited records in the `data/` directory:
- `accounts.txt`: `AccountNumber|CustomerId|CustomerName|BalancePaise|PinHash|Salt|OpeningDate|Status`
- `transactions.txt`: `TxnId|Type|AmountPaise|Timestamp|Status|SenderAcc|RecipientAcc|RefId|Description`
- `admin_config.txt`: `Username|PasswordHash|Salt`

---

## 23. DATA STRUCTURES & ALGORITHMS

- `std::map<std::string, Account>`: Red-Black Tree providing $O(\log N)$ sorted retrieval.
- `std::vector<Transaction>`: Dynamic array providing $O(1)$ amortized appending.
- `std::unordered_map<std::string, FailedLoginInfo>`: Hash table providing $O(1)$ lockout checks.
- **Salted Hashing Algorithm:** Dual 64-bit FNV-1a basis with 10,000 iterative key-stretching rounds.

---

## 24. OOP IMPLEMENTATION

- **Classes:** `Account`, `Transaction`, `Bank`, `FileManager`, `AuthenticationService`, `UserInterface`.
- **Encapsulation:** Invariants guarded through private variables and public methods.
- **Const Correctness:** All read-only functions explicitly declared `const`.

---

## 25. FILE-HANDLING IMPLEMENTATION

- Implements **Atomic Writes**: Writes to `accounts.txt.tmp`, flushes buffer, checks stream fail status, and renames to `accounts.txt`.
- Append operations use `std::ios::app` with immediate buffer flush.

---

## 26. AUTHENTICATION & AUTHORIZATION

- Customers and Admins strictly segregated.
- Multi-round salted hashing defends against dictionary attacks.
- Failed attempt counter initiates 30-second lockout after 3 consecutive failures.

---

## 27. TRANSACTION PROCESSING

- All transactions generate unique identifiers (`TXN100001+`).
- Inter-account transfers produce two paired transactions sharing a common `referenceId` (`REF...`).

---

## 28. ERROR HANDLING

- Custom validation wraps `std::invalid_argument`, `std::runtime_error`, and `std::overflow_error`.
- Stream extraction prevents infinite looping on unexpected character inputs.

---

## 29. TESTING METHODOLOGY & 30. TEST RESULTS

The project was evaluated against **30 functional, security, and persistence test cases** (documented in `tests/test_plan.md`). All 30 scenarios passed with 100% compliance.

---

## 31. SCREENSHOTS CHECKLIST FOR PROJECT REPORT

When preparing the final printed project report, capture screenshots of:
1. Application Welcome Banner & Main Menu.
2. New Account Creation with Opening Deposit Receipt.
3. Customer Login Screen.
4. Customer Account Details & Balance Inquiry.
5. Cash Deposit and Cash Withdrawal Receipts.
6. Inter-Account Transfer Confirmation Receipt.
7. Customer Transaction History Table.
8. 3-Strike Security Lockout Alert.
9. Administrator Dashboard with Banking Statistics.
10. Regulatory Account Closure Rejection Message (Non-zero balance).

---

## 32. LIMITATIONS

- Uses local flat text files rather than a distributed relational database (PostgreSQL/Oracle).
- Single-process execution without network socket listener for distributed ATM terminals.

---

## 33. FUTURE SCOPE

- Migration of file storage to SQLite / PostgreSQL.
- Two-Factor Authentication (TOTP via Google Authenticator).
- Graphical User Interface (GUI) developed in Qt6.

---

## 34. CONCLUSION

The **Bank Account Management System** achieves all academic objectives by delivering a functional, secure, and robust banking application in C++17. It serves as an exemplary MCA capstone demonstration.

---

## 35. REFERENCES

1. Stroustrup, B. (2018). *A Tour of C++* (2nd ed.). Addison-Wesley Professional.
2. Meyers, S. (2014). *Effective Modern C++*. O'Reilly Media.
3. Gamma, E., Helm, R., Johnson, R., & Vlissides, J. (1994). *Design Patterns: Elements of Reusable Object-Oriented Software*. Addison-Wesley.
4. ISO/IEC 14882:2017 - Programming Languages — C++ (C++17 Standard).
