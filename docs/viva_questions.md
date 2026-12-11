# Comprehensive MCA Viva Voce Questions & Answers
## Bank Account Management System (C++17)

This reference manual contains **45 project-specific viva questions and model answers** designed for Master of Computer Applications (MCA), B.Tech (CSE/IT), and BCA final examinations.

---

### Module 1: Project Introduction & Problem Definition

#### Q1: What is the core objective of the Bank Account Management System?
**Answer:** The objective is to design and develop a robust, modular, console-based banking application in C++17 that accurately models commercial retail banking operations—including account opening, cash deposit, withdrawal, inter-account fund transfer, transaction audit trails, and role-based administrative governance—while upholding strict software engineering standards such as integer monetary arithmetic, cryptographic salted hashing, and atomic file persistence.

#### Q2: What limitations exist in typical student banking projects, and how does your project resolve them?
**Answer:** Standard classroom projects typically suffer from:
1. *Floating-point roundoff errors* caused by using `float` or `double` for currency.
2. *Plaintext credential storage* where passwords and PINs are kept visible in text files.
3. *Fragile input processing* causing infinite loops when a user enters a letter instead of an integer.
4. *Data corruption on failure* when partially written files corrupt records.
Our project resolves these by using `int64_t` paise for monetary arithmetic, multi-round salted cryptographic hashing with constant-time equality checks, bulletproof stream extraction with type verification, and atomic temp-file write-and-replace routines.

#### Q3: Why is this project described as an "academic simulation" rather than a "production platform"?
**Answer:** An enterprise production platform requires distributed ACID transactional databases (like PostgreSQL/Oracle), distributed locking, hardware security modules (HSM) for PIN encryption, TLS 1.3 socket transport, and regulatory compliance (PCI-DSS, RBI guidelines). Our system is an academic simulation that demonstrates these fundamental computer science and software engineering principles within a single-node, console-based environment without third-party enterprise infrastructure.

---

### Module 2: C++ & Language Architecture

#### Q4: Which version of C++ is used, and which specific C++17 features were utilized?
**Answer:** The project uses **C++17**. Specific features utilized include:
- `std::filesystem` for portable directory creation, existence checks, and atomic file replacements.
- `enum class` for strongly-typed, scoped enumerations (`AccountStatus`, `TransactionType`, `TransactionStatus`).
- Structured uniform initialization and auto type deduction.
- `<chrono>` high-resolution clocks (`std::chrono::steady_clock`) for tamper-resistant lockout timing.

#### Q5: Explain the Object-Oriented Programming (OOP) concepts implemented in this system.
**Answer:**
1. **Encapsulation:** State variables (e.g., `m_balancePaise`, `m_pinHash`) are declared `private` in `Account`, `Transaction`, and `Bank`. They can only be accessed or mutated through validated public member functions (`deposit()`, `withdraw()`).
2. **Abstraction:** The presentation layer (`UserInterface`) interacts with business logic via clean, high-level contracts (e.g., `bank.transferMoney()`) without knowing the details of temporary file renaming or hash iterations.
3. **Const Correctness:** Member functions that do not alter object state (`getBalanceRupees()`, `getAccountNumber()`, `getAllAccounts()`) are marked `const`, guaranteeing compiler-enforced read-only safety.
4. **Separation of Concerns:** Business logic (`Bank`), security (`AuthenticationService`), file I/O (`FileManager`), and rendering (`UserInterface`) are separated into dedicated classes.

#### Q6: Why did you not force deep inheritance hierarchies or polymorphism into the core domain?
**Answer:** We followed the sound software design principle: *"Favor composition over inheritance"* and avoided speculative generality. In this banking model, `SavingsAccount` and `CurrentAccount` would share 95% identical behavior without differing virtual dispatch requirements. Forcing an abstract base `BaseAccount` with virtual methods merely for the sake of demonstrating polymorphism adds unnecessary pointer indirection (`std::unique_ptr<BaseAccount>`) without tangible benefits. We used strong composition: `Bank` owns a `FileManager` and an `AuthenticationService`.

#### Q7: What is the difference between `std::map` and `std::unordered_map`, and where are they used in this project?
**Answer:**
- `std::map` is implemented as a self-balancing Red-Black binary search tree offering $O(\log N)$ search, insertion, and deletion with keys maintained in sorted order. It is used in `Bank::m_accounts` so that accounts are naturally sorted by account number.
- `std::unordered_map` is implemented as an array of hash buckets offering average $O(1)$ constant-time lookup. It is used in `AuthenticationService::m_failedAttempts` for fast credential lockout tracking where sorting is unnecessary.

---

### Module 3: Monetary Representation & Arithmetic

#### Q8: Why is using `double` or `float` considered catastrophic in financial software?
**Answer:** Floating-point numbers are represented in binary using the IEEE 754 standard (sign, exponent, mantissa). Numbers like $0.1$ or $0.05$ cannot be represented precisely in binary fractions, leading to repeating binary expansions ($0.000110011...$). Accumulating multiple transactions leads to round-off drift ($0.1 + 0.2 = 0.30000000000000004$), causing accounting discrepancies, audit failures, and potential financial arbitrage.

#### Q9: How does your project achieve exact monetary precision?
**Answer:** All monetary computations use **integer paise** ($1\text{ Rupee} = 100\text{ paise}$) stored in signed 64-bit integers (`int64_t`). For instance, ₹1,500.50 is stored internally as the exact integer `150050`. Floating-point arithmetic is never used during calculations. Conversion to Rupee decimal format occurs only at the final string presentation boundary.

#### Q10: How do you guard against 64-bit integer overflow?
**Answer:** Before every addition in `Account::deposit`, the code verifies:
```cpp
if (std::numeric_limits<int64_t>::max() - m_balancePaise < amountPaise) {
    throw std::overflow_error("Monetary overflow detected");
}
```
Furthermore, the system enforces a maximum transaction limit of ₹10,00,00,000.00 (₹10 Crores = $10^{10}$ paise), which is orders of magnitude below `INT64_MAX` ($\approx 9.22 \times 10^{18}$ paise), ensuring overflow is mathematically impossible during normal operations.

---

### Module 4: Security, Authentication & Cryptography

#### Q11: Why is storing PINs in plaintext a severe vulnerability?
**Answer:** If the underlying operating system or database file is inspected by an unauthorized user, backup technician, or compromised by malware, all customer accounts are instantly compromised. Plaintext passwords violate foundational security standards including PCI-DSS.

#### Q12: Explain how the salted hashing mechanism works in this project.
**Answer:**
1. When an account or admin credential is created, a high-entropy 16-character pseudo-random hexadecimal **salt** is generated.
2. The salt is concatenated with the PIN and an application-specific pepper string (`pin + ":" + salt + "#BankSecureAuth2026"`).
3. The composite string is hashed using dual 64-bit FNV-1a basis constants followed by **10,000 iterative key-stretching rounds** with SplitMix64 bitwise avalanche mixing.
4. The resulting 64-character hexadecimal digest and the salt are stored in the database. The raw PIN is discarded from memory immediately.

#### Q13: What is the purpose of adding a cryptographic "salt"?
**Answer:** A salt ensures that two customers who choose the identical PIN (e.g., `1234`) will have completely different stored hash values because their salts are unique. This completely defeats pre-computed dictionary lookup attacks such as **Rainbow Tables**.

#### Q14: What is a "timing attack" and how does `constantTimeCompare` prevent it?
**Answer:** In standard string comparison (`==`), the function returns `false` as soon as the first non-matching character is found. An attacker can measure the time taken in CPU nanoseconds to determine how many leading characters of a password hash were guessed correctly. Our `constantTimeCompare` iterates through all characters using bitwise OR (`result |= (a[i] ^ b[i])`), taking the exact same execution time regardless of where the mismatch occurs.

#### Q15: How does the brute-force lockout mechanism function?
**Answer:** When an incorrect PIN is entered for an account, `AuthenticationService` increments that account's failure counter. Upon 3 consecutive failures, `isLocked` is flagged as `true`, and an expiry timestamp is set to `current_time + 30 seconds`. Any subsequent login attempts during this window are rejected immediately without testing the password, thwarting automated automated dictionary tools.

---

### Module 5: File Handling & Persistence Integrity

#### Q16: Describe the file organization in the `data/` directory.
**Answer:**
- `accounts.txt`: Contains customer master records formatted as: `AccountNumber|CustomerId|CustomerName|BalancePaise|PinHash|Salt|OpeningDate|Status`.
- `transactions.txt`: Contains immutable append-only audit trail records formatted as: `TxnId|Type|AmountPaise|Timestamp|Status|SenderAcc|RecipientAcc|RefId|Description`.
- `admin_config.txt`: Contains administrator credentials formatted as: `Username|PasswordHash|Salt`.

#### Q17: What is an "Atomic File Write" and why is it implemented?
**Answer:** If an application writes directly to `accounts.txt` and a power cut or system crash occurs mid-write, the existing file is truncated and left permanently corrupted. To prevent this, `FileManager::saveAccounts` writes the full updated data to a temporary file (`accounts.txt.tmp`), flushes the stream buffer to disk, and then performs an atomic rename (`std::filesystem::rename`) to replace the target file in a single OS filesystem operation.

#### Q18: How does the system handle corrupted or malformed lines in data files?
**Answer:** In `FileManager::loadAccounts`, each line is read in isolation inside a `try-catch` block. If a line is malformed (e.g., missing delimiter pipes or containing invalid numerical characters), the parser throws an exception, increments `outCorruptedCount`, and continues reading subsequent valid records. It does not crash or wipe existing valid data.

#### Q19: How are customer names containing spaces handled safely?
**Answer:** We use the pipe character (`|`) as the storage delimiter rather than whitespace. Since customer names (e.g., `"Dr. Rajesh Kumar Sharma"`) contain spaces, the delimiter remains distinct. During input validation, the system explicitly disallows the pipe character (`|`) within user input.

---

### Module 6: Business Rules & Transaction Processing

#### Q20: Explain the Two-Phase Commit and Rollback mechanism implemented in `Bank::transferMoney`.
**Answer:**
1. **Validation Phase:** Sender and recipient accounts are retrieved; active statuses are checked; minimum balance constraints are validated.
2. **Phase 1 (In-Memory Mutation):** Sender balance is debited and recipient balance is credited.
3. **Phase 2 (Disk Persistence):** The updated state is saved via `FileManager::saveAccounts`. If disk write fails, the catch handler initiates a **rollback**: sender is re-credited, recipient is debited back to initial values, and an explanatory exception is thrown.
4. **Audit Phase:** Upon successful write, two linked ledger records (`TRANSFER_OUT` and `TRANSFER_IN`) sharing the exact same `referenceId` are appended to the transaction log.

#### Q21: What is the mandatory minimum balance policy, and how is it enforced?
**Answer:** The system enforces a configurable minimum balance of ₹500.00 (`50000` paise). During cash withdrawal or outgoing fund transfers, `Account::withdraw` checks `m_balancePaise - amountPaise < minBalancePaise`. If true, the operation is blocked with an informative error message.

#### Q22: What are the conditions required before an account can be closed?
**Answer:** Under banking regulations implemented in `Bank::closeAccount`:
1. The account balance must be exactly **₹0.00**. If the account holds any positive funds, closure is rejected with instructions to withdraw or transfer all funds first.
2. The account must currently be in `Active` status.
3. The closure is recorded in the permanent audit trail with a dedicated transaction record (`ACCOUNT_CLOSURE`), retaining the account in the ledger marked as `Closed` for historical compliance.

#### Q23: Why do outgoing and incoming transfer records share a reference ID?
**Answer:** In banking reconciliation, auditors must verify that money debited from Account A corresponds exactly to money credited to Account B. By attaching a common unique reference identifier (`REF...`) to both the sender's `TRANSFER_OUT` and recipient's `TRANSFER_IN` logs, the two records are cryptographically tied and easily cross-referenced.

---

### Module 7: User Interface & Robust Input Processing

#### Q24: How does the application prevent infinite loops when a user enters invalid characters (e.g., "abc" for an integer)?
**Answer:** When standard `std::cin >> val` encounters non-numeric input, `std::cin` enters a fail state (`std::cin.fail() == true`) and stops reading. If unhandled, subsequent read operations fail indefinitely. Our `UserInterface` reads entire lines using `std::getline(std::cin, input)` and parses numbers using `std::stoll` with index checks. If an error occurs, the stream is cleared, bad input is safely consumed, and the user is re-prompted.

#### Q25: How does `readRupeeAmount` convert decimal inputs into integer paise without float roundoff?
**Answer:** `readRupeeAmount` treats the input as a string. It locates the decimal point (`.`), splits the string into a `rupeesPart` and a `paisePart`, validates that both substrings consist exclusively of digits, normalizes the paise string to exactly 2 digits (e.g., `"5"` becomes `"50"`), and calculates:
$$\text{totalPaise} = (\text{rupees} \times 100) + \text{paise}$$
This pure integer parsing completely avoids floating-point inaccuracies.

---

### Module 8: Administrator Roles & Statistics

#### Q26: How does the system enforce Role-Based Access Control (RBAC)?
**Answer:** Customer sessions and Administrator sessions have completely segregated menu loops and authentication flows. Customers authenticate using an Account Number and 4-digit PIN and are restricted strictly to options 1 through 8 (viewing only their own records). Administrators authenticate via separate administrative credentials loaded from `admin_config.txt` and access system-wide analytics, account closures, and global audit histories.

#### Q27: What statistics are calculated in the Administrator Dashboard?
**Answer:**
- Total accounts registered.
- Count of active accounts vs. closed accounts.
- Total vault deposits held across all active accounts (in Rupees and Paise).
- Total transaction count and aggregate transaction volume.

---

### Module 9: Testing & Quality Assurance

#### Q28: How many test scenarios are documented in the test plan, and what categories do they cover?
**Answer:** There are 30 detailed test scenarios categorized into:
- Functional operations (Account creation, deposit, withdrawal, transfer, balance inquiry).
- Input validation (empty names, invalid PIN formats, negative numbers, zero amounts).
- Security verifications (invalid credentials, brute-force lockouts, constant-time compare).
- Reliability & recovery (corrupted record handling, missing data files, atomic write rollback).

#### Q29: How did you test persistence across application restarts?
**Answer:** An account was created and credited with ₹10,000.00. The application was terminated completely. Upon relaunching `BankSystem.exe`, the startup initialization routine read `accounts.txt` and verified that the newly created account and its balance were preserved accurately.

#### Q30: What happens if `data/accounts.txt` is missing on program startup?
**Answer:** In `FileManager::initializeStorage()`, the system checks for the presence of the data directory and data files using `std::filesystem::exists`. If missing, it creates the directory and writes fresh files containing formatted comment headers, booting cleanly with zero accounts rather than crashing.

---

### Module 10: Advanced Viva Questions & Edge Cases

#### Q31: What is the Big-O time complexity of account lookup?
**Answer:** The in-memory accounts are stored in `std::map<std::string, Account>`. Searching for an account by its account number string takes $O(L \cdot \log N)$ time, where $N$ is the number of accounts and $L$ is the string length.

#### Q32: What is the Big-O time complexity of appending a transaction?
**Answer:** Appending to `std::vector<Transaction>` is $O(1)$ amortized time. Appending to `data/transactions.txt` in `std::ios::app` mode is $O(1)$ I/O operations because the file pointer is placed immediately at the end of the file.

#### Q33: Why did you use `std::chrono::steady_clock` instead of `std::chrono::system_clock` for the lockout timer?
**Answer:** `system_clock` represents the wall-clock time and can be manually modified by the user or adjusted by NTP synchronization. If a user sets their computer clock forward by 10 minutes, a lockout based on `system_clock` would be bypassed. `steady_clock` is monotonic and guaranteed to increment continuously, making it tamper-proof.

#### Q34: What happens if someone tries to withdraw an amount larger than `int64_t` maximum?
**Answer:** In `UserInterface::readRupeeAmount`, the input is checked against a ceiling of ₹10,00,00,000.00. Any value exceeding this limit is rejected during input parsing. If a larger value bypasses this, `std::stoll` throws `std::out_of_range`, which is caught and converted to a user-friendly error.

#### Q35: What happens if a customer attempts to transfer funds to their own account?
**Answer:** `Bank::transferMoney` performs a self-transfer check at the start:
`if (senderAccount == recipientAccount) throw std::invalid_argument("Self-transfers are not permitted");`
This prevents redundant balance mutations and duplicate transaction logging.

#### Q36: Why are transaction IDs generated as `TXN100001` instead of purely random numbers?
**Answer:** Sequential prefix identifiers provide natural chronological sorting, human readability on receipts, and guaranteed uniqueness by finding $\max(\text{existing IDs}) + 1$.

#### Q37: Why are destructor methods marked `= default` in class declarations?
**Answer:** Modern C++ adheres to the *Rule of Zero*: classes whose members manage their own resources (such as `std::string`, `std::map`, and `int64_t`) do not require manual resource deallocation, copy constructors, or copy assignment operators. Marking the destructor `= default` signals that compiler-generated cleanup is safe and complete.

#### Q38: How does the system ensure customer PINs are never leaked to logs?
**Answer:** In the `Transaction` entity, the fields stored are `transactionId`, `type`, `amountPaise`, `timestamp`, `status`, `senderAccount`, `recipientAccount`, `referenceId`, and `description`. Neither the raw PIN, nor the salt, nor the PIN hash are included in transaction records or console receipts.

#### Q39: Can an administrator view a customer's PIN?
**Answer:** No. Even the system administrator can only view the customer's account number, customer ID, full name, balance, status, opening date, and transaction history. The PIN hash and salt remain strictly within the security subsystem and are never displayed in administrator views.

#### Q40: What happens if an account is closed and someone attempts to deposit money into it?
**Answer:** `Account::deposit` checks `if (m_status != AccountStatus::Active) throw std::runtime_error("Transaction rejected: Account is closed")`. Both deposits and fund transfers to closed accounts are blocked.

#### Q41: Explain the use of namespace `std::filesystem`.
**Answer:** Introduced in C++17, `std::filesystem` provides an OS-independent API for inspecting file paths, checking permissions, querying file existence, creating directories, and performing atomic file renames without requiring Windows-specific (`windows.h`) or POSIX-specific (`unistd.h`) headers.

#### Q42: What compiler flags are recommended for compiling this project, and why?
**Answer:** We recommend:
`g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -O2`
- `-std=c++17`: Enforces C++17 language compliance.
- `-Wall -Wextra -pedantic`: Activates all standard and extra compiler warnings to enforce strict code quality.
- `-Iinclude`: Adds the header directory to the include path.
- `-O2`: Enables level-2 code optimization for runtime efficiency.

#### Q43: How does the system handle names with honorifics or periods (e.g., "Dr. A. P. J. Abdul Kalam")?
**Answer:** `Bank::isValidName` permits alphabetic characters, spaces, periods (`.`), and apostrophes (`'`), while verifying that the total length is between 2 and 60 characters and contains at least one alphabetic letter.

#### Q44: What design pattern is most evident in the relationship between `UserInterface` and `Bank`?
**Answer:** The **Facade Pattern** and **MVC (Model-View-Controller)** pattern. `Bank` acts as a facade and controller coordinating `Account` models and services, while `UserInterface` serves as the view.

#### Q45: If you had another month to work on this project, what single architectural improvement would you implement?
**Answer:** I would replace the flat text file persistence layer with an embedded relational database engine like **SQLite3** or **PostgreSQL** via C++ bindings. This would replace custom atomic file renaming with native database-level ACID transactions, Write-Ahead Logging (WAL), and concurrent connection pooling.
