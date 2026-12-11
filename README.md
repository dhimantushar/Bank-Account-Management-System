# Bank Account Management System

A professional, modular, console-based banking application developed in **C++17** for academic submission, demonstration, and viva voce examination in Master of Computer Applications (MCA) or Bachelor of Technology (B.Tech / BCA) programs.

---

## 1. Project Overview & Problem Statement

### Academic Context
Traditional classroom banking examples frequently present naive designs: using floating-point variables for currency, storing credentials in plaintext, omitting validation, crashing on malformed input, and lacking persistent audit records. 

### Solution
The **Bank Account Management System** implements an enterprise-grade academic simulation featuring:
- **Integer Currency Arithmetic**: Financial balances and transactions operate strictly in integer **paise** ($1\text{ Rupee} = 100\text{ paise}$) with 64-bit bounds checking, eliminating floating-point rounding anomalies.
- **Salted Multi-Round Password Hashing**: Customer 4-digit PINs and Administrator master credentials are mathematically protected using high-iteration salted hashing with constant-time equality comparisons, preventing rainbow-table attacks.
- **Fault-Tolerant File Persistence**: Disk operations implement atomic temp-file write-and-replace (`.tmp` write followed by atomic rename) and dual-record ledger synchronization during inter-account transfers.
- **Role-Based Access Control (RBAC)**: Strict segregation between customer self-service capabilities and administrative audit/oversight operations.
- **Defensive Input Handling**: Robust standard I/O stream sanitization preventing infinite retry loops or unexpected crashes.

---

## 2. Key Features

### A. Customer Operations
1. **New Account Creation**: Auto-generation of unique account numbers (`ACC10001+`) and customer IDs (`CUST10001+`); verification of minimum initial deposit (₹500.00).
2. **Customer Authentication**: Secure login guarded by 4-digit PIN, consecutive failure counter, and automated 30-second lockout after 3 incorrect attempts.
3. **Balance Inquiry**: Instant view of account holder name, status, and formatted balance in Rupees and Paise.
4. **Cash Deposit**: Strict positive-value checks and overflow guards with printable deposit receipt.
5. **Cash Withdrawal**: Enforces mandatory minimum balance policy (₹500.00).
6. **Inter-Account Fund Transfer**: Atomic two-phase update between two active accounts; records linked outgoing (`TRANSFER_OUT`) and incoming (`TRANSFER_IN`) ledger entries sharing a unique reference ID.
7. **Transaction History**: Chronological view of customer-specific deposits, withdrawals, transfers, and security events.
8. **Credential Self-Management**: Secure PIN change with current PIN verification and confirmation matching.

### B. Administrator Operations
1. **Master Directory**: View all accounts with balances, opening dates, and operational status.
2. **Account Search**: Query accounts by exact account number.
3. **Audit Profile**: Inspect complete customer dossier and chronological transaction logs.
4. **Banking Statistics Dashboard**: Live aggregation of active accounts, closed accounts, vault deposit totals, and cumulative transaction volume.
5. **Account Closure**: Strict regulatory enforcement preventing closure if balance is non-zero (must be settled to exactly ₹0.00 first).
6. **System-Wide Audit Trail**: Chronological inspection of recent global transactions.

---

## 3. Technology Stack & Object-Oriented Design

| Dimension | Specification | Rationale |
| :--- | :--- | :--- |
| **Language** | C++17 (ISO/IEC 14882:2017) | Modern idioms, `<filesystem>`, `auto`, `steady_clock`. |
| **Compiler** | MinGW-w64 GCC 8.1+ / GCC 10+ | Standard Windows & Linux cross-platform compilation. |
| **Monetary Type** | `int64_t` (Integer Paise) | Prevents IEEE 754 floating-point drift ($0.1 + 0.2 \neq 0.3$). |
| **Data Structures** | `std::map`, `std::vector`, `std::unordered_map` | $O(\log N)$ sorted lookup for accounts, $O(1)$ amortized for lockout cache. |
| **Persistence** | Delimited Flat Files (`accounts.txt`, `transactions.txt`) | Portable, human-auditable academic persistence without heavy external DBMS engines. |

### OOP Concepts Demonstrated
1. **Encapsulation**: Private state variables within `Account`, `Transaction`, `Bank`, and `AuthenticationService` guarded by public invariant-checked methods.
2. **Abstraction**: The user interface interacts strictly through high-level business contracts (`bank.transferMoney(...)`) without needing to understand underlying atomic file replacement or key stretching.
3. **Const Correctness**: Extensive usage of `const` member functions and const-references to guarantee immutability across query pathways.
4. **Separation of Concerns**: Single Responsibility Principle (SRP) applied across Data Access (`FileManager`), Security (`AuthenticationService`), Domain Logic (`Bank`), Presentation (`UserInterface`), and Entities (`Account`, `Transaction`).

---

## 4. Directory Structure

```text
BankAccountManagementSystem/
|-- src/
|   |-- main.cpp                    # Application entry point and workflow routing
|   |-- Account.cpp                 # Account model implementation
|   |-- Transaction.cpp             # Audit transaction implementation
|   |-- Bank.cpp                    # Domain business coordinator
|   |-- FileManager.cpp             # Atomic I/O and persistence handling
|   |-- AuthenticationService.cpp   # Salted hashing and lockout tracking
|   |-- UserInterface.cpp           # Menu rendering and stream parsing
|
|-- include/
|   |-- Account.h                   # Account header
|   |-- Transaction.h               # Transaction header
|   |-- Bank.h                      # Bank coordinator header
|   |-- FileManager.h               # File manager header
|   |-- AuthenticationService.h     # Security service header
|   |-- UserInterface.h             # UI helper header
|
|-- data/
|   |-- accounts.txt                # Account records database
|   |-- transactions.txt            # Audit trail log file
|   |-- admin_config.txt            # Salted administrator credentials
|
|-- tests/
|   |-- test_plan.md                # 30-Scenario academic test matrix
|
|-- docs/
|   |-- project_report.md           # 35-Section comprehensive project report
|   |-- system_design.md            # Architecture, workflows, and diagrams
|   |-- viva_questions.md           # 45+ Curated viva questions and answers
|
|-- .gitignore                      # Git configuration
|-- Makefile                        # Multi-platform build configuration
|-- README.md                       # Complete user and technical manual
```

---

## 5. Prerequisites & Environment Setup

### Recommended Windows Environment
- **Operating System**: Windows 10 or Windows 11 (64-bit)
- **Editor**: Visual Studio Code (with C/C++ extension by Microsoft)
- **Compiler**: MinGW-w64 (GCC 8.1.0 or newer)

### Installing MinGW-w64 on Windows
1. Download **MinGW-w64** via MSYS2 (recommended) from [msys2.org](https://www.msys2.org/) or via the standalone WinLibs distribution from [winlibs.com](https://winlibs.com/).
2. Extract or install to `C:\mingw64`.
3. Add `C:\mingw64\bin` to your Windows System `PATH` Environment Variable:
   - Press `Win + R`, type `sysdm.cpl`, and hit Enter.
   - Click **Advanced** tab $\rightarrow$ **Environment Variables**.
   - Under **System variables**, select `Path` $\rightarrow$ **Edit** $\rightarrow$ **New**.
   - Add `C:\mingw64\bin` and click **OK**.
4. Verify installation in Command Prompt or PowerShell:
   ```cmd
   g++ --version
   ```
   *Expected output: `g++ (MinGW-w64...) 8.x.x` or newer.*

---

## 6. Build and Execution Instructions

### Option 1: Direct Compilation via g++ (Fastest)

Open PowerShell or Command Prompt inside the `BankAccountManagementSystem/` project root directory:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o BankSystem.exe
```

Run the application:
```cmd
.\BankSystem.exe
```

### Option 2: Using Makefile
If `make` or `mingw32-make` is present:
```bash
make
make run
```
To clean build artifacts:
```bash
make clean
```

### Option 3: Compiling on Linux or macOS
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o BankSystem
./BankSystem
```

---

## 7. First-Time Setup & Preloaded Demonstration Data

### Preloaded Demonstration Credentials
The database comes pre-configured with realistic demo accounts in `data/`:

| Role | Identifier | Credential | Balance | Status | Note |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Administrator** | `admin` | `admin123` | N/A | Active | Master System Admin |
| **Customer 1** | `ACC10001` | `1234` | ₹15,000.00 | Active | Rohan Sharma (Primary Demo) |
| **Customer 2** | `ACC10002` | `4321` | ₹8,500.00 | Active | Priya Patel (Transfer Target) |
| **Customer 3** | `ACC10003` | `1111` | ₹0.00 | Closed | Amit Kumar (Closed Account Demo) |

*Note: If `data/admin_config.txt` is removed, the program automatically enters interactive First-Time Setup mode on startup to configure a new administrator username and password.*

---

## 8. Step-by-Step Demonstration Script for Viva

Follow this sequence during your academic presentation:

1. **Start Application**: Run `.\BankSystem.exe`. Note the initialization message showing pre-loaded records.
2. **Customer Login**:
   - Select `2` (Customer Login).
   - Enter `ACC10001` and PIN `1234`.
   - View Account Details (Option 1) and Balance (Option 2).
3. **Execute Cash Deposit**:
   - Select `3` (Deposit Money).
   - Enter `2500` (₹2,500.00).
   - View the generated transaction receipt (`TXN...`) and verify the updated balance.
4. **Execute Fund Transfer**:
   - Select `5` (Transfer Money).
   - Recipient Account: `ACC10002`.
   - Transfer Amount: `1500.50` (₹1,500.50).
   - Confirm with `y`.
   - Inspect the dual receipt showing sender debit and recipient credit with shared reference ID (`REF...`).
5. **Inspect Transaction History**:
   - Select `6` (View Transaction History).
   - Show the evaluator the chronological statement with type, timestamps, and amounts.
6. **Demonstrate Security Lockout**:
   - Select `8` (Logout).
   - Select `2` (Customer Login) with `ACC10001`.
   - Deliberately enter wrong PIN (`9999`) three consecutive times.
   - Demonstrate the active 30-second lockout blocking further attempts.
7. **Demonstrate Administrator Audit**:
   - Select `3` (Administrator Login).
   - Username: `admin`, Password: `admin123`.
   - View Banking Statistics (Option 4).
   - View All Accounts (Option 1) to show both updated balances.
   - View Recent Transactions (Option 6) to show global audit trails.
8. **Demonstrate Account Closure Rule**:
   - Select `5` (Close Bank Account).
   - Attempt to close `ACC10001` (Active with balance).
   - Show the system rejecting closure because balance $\neq$ ₹0.00.

---

## 9. Security & Reliability Considerations

1. **Storage Integrity**: All updates write to temporary `.tmp` files first, followed by atomic filesystem replacement to prevent partial write corruption on power loss.
2. **Academic Limitations**:
   - This application is designed for local academic simulation. Flat text files do not provide transactional write-ahead logging (WAL) or multi-threaded row-level locking found in enterprise database servers (e.g., PostgreSQL, Oracle).
   - Password hashing uses an in-tree multi-round Avalanche FNV-1a salted implementation to eliminate third-party dependency linking headaches during viva evaluation. In enterprise banking, industry standards like bcrypt, scrypt, or Argon2id would be used.
3. **No Plaintext Credential Exposure**: PINs and passwords are never displayed in menus, written to receipts, or stored in plaintext in the file system.

---

## 10. Future Enhancements
- Integration of an embedded SQLite or PostgreSQL backend for relational ACID compliance.
- Implementation of multi-threading mutex locks for concurrent ATM network emulation.
- Two-factor authentication (TOTP/SMS OTP) integration.
- GUI transition using Qt6 or web microservices.
