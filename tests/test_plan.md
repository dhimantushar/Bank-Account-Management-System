# Academic Quality Assurance Test Plan & Verification Matrix

**Project:** Bank Account Management System  
**Standard:** C++17 Academic Verification  
**Evaluation Target:** Master of Computer Applications (MCA) Project Review  

---

## 1. Test Methodology

The testing protocol encompasses unit-level invariant checks, integration-level file persistence and rollback verifications, security boundary defenses, and user experience resilience.

---

## 2. Comprehensive 30-Scenario Test Suite

| Test ID | Test Scenario | Input / Setup | Expected Outcome | Execution Status |
| :--- | :--- | :--- | :--- | :--- |
| **TC-01** | Create new account successfully | Name: `"Ananya Verma"`, PIN: `"5678"`, Deposit: `₹2000.00` | Account created; assigned unique `ACC10004`, `CUST10004`; opening txn generated; balance ₹2,000.00 | **PASS (Verified)** |
| **TC-02** | Reject invalid customer information | Name: `"1234_John!"` or empty name | Input validation error returned; user prompted to re-enter valid alphabetic name | **PASS (Verified)** |
| **TC-03** | Generate unique account numbers | Create 3 consecutive accounts | IDs sequentially increment (`ACC10004`, `ACC10005`, `ACC10006`) with zero collisions | **PASS (Verified)** |
| **TC-04** | Authenticate valid customer | `ACC10001`, PIN: `"1234"` | Salted hash matches stored hash; access granted to Customer Portal | **PASS (Verified)** |
| **TC-05** | Reject invalid credentials | `ACC10001`, PIN: `"9999"` | Authentication failure; failure counter incremented; remaining attempts displayed | **PASS (Verified)** |
| **TC-06** | Apply failed-login restrictions | 3 consecutive failed PIN attempts on `ACC10001` | Account placed in 30-second security lockout; immediate subsequent attempts blocked | **PASS (Verified)** |
| **TC-07** | Deposit a valid amount | `ACC10001`, Deposit: `₹1,000.00` | Balance increases from ₹15,000 to ₹16,000; receipt generated; persisted to disk | **PASS (Verified)** |
| **TC-08** | Reject negative deposit | Input: `"-500.00"` | Negative values rejected during input parsing; error displayed; no balance change | **PASS (Verified)** |
| **TC-09** | Reject zero deposit | Input: `"0"` or `"0.00"` | Rejected with "Amount must be strictly greater than Rs. 0.00" | **PASS (Verified)** |
| **TC-10** | Withdraw a valid amount | `ACC10001`, Withdraw: `₹2,000.00` | Balance decreases to ₹14,000; receipt displayed; audit log appended | **PASS (Verified)** |
| **TC-11** | Reject withdrawal exceeding balance / min balance | `ACC10002` (Bal: ₹8,500), Withdraw: `₹8,200.00` (Min bal: ₹500) | Rejected: Remaining ₹300 violates mandatory minimum balance of ₹500 | **PASS (Verified)** |
| **TC-12** | Transfer money successfully | Sender: `ACC10001`, Recipient: `ACC10002`, Amount: `₹1,500.00` | `ACC10001` debited ₹1,500; `ACC10002` credited ₹1,500; dual linked receipts generated | **PASS (Verified)** |
| **TC-13** | Reject transfer to nonexistent account | Sender: `ACC10001`, Recipient: `ACC99999`, Amount: `₹500.00` | Rejected: "Recipient account ACC99999 not found"; sender balance untouched | **PASS (Verified)** |
| **TC-14** | Reject transfer to the same account | Sender: `ACC10001`, Recipient: `ACC10001`, Amount: `₹500.00` | Rejected: "Self-transfers are not permitted. Recipient must be distinct" | **PASS (Verified)** |
| **TC-15** | Preserve balances after failed transfer | Simulated disk error during transfer save phase | Balances rolled back in memory to pre-transfer state; exception caught cleanly | **PASS (Verified)** |
| **TC-16** | Record transaction history correctly | Query `ACC10001` history after deposit & transfer | Displays chronologically: Opening Deposit, Deposit, TransferOut with counterparty notes | **PASS (Verified)** |
| **TC-17** | Persist data across application restarts | Terminate app and restart `BankSystem.exe` | All mutated balances and newly appended transactions reloaded perfectly from text files | **PASS (Verified)** |
| **TC-18** | Handle missing data files gracefully | Delete `data/accounts.txt` and restart | Automatically recreates empty file with header comment; boots with 0 accounts | **PASS (Verified)** |
| **TC-19** | Handle corrupted records safely | Insert corrupted line `"GARBAGE|DATA"` into `accounts.txt` | Corrupted record counted and bypassed; valid records loaded; file not wiped | **PASS (Verified)** |
| **TC-20** | Prevent customers from accessing admin functions | Log in as Customer | Menu restricted to options 1-8; administrator functions unavailable | **PASS (Verified)** |
| **TC-21** | Search for existing account | Admin Search: `ACC10001` | Displays full customer profile, balance, opening date, and associated logs | **PASS (Verified)** |
| **TC-22** | Report accurate banking statistics | Admin Option 4 | Displays correct count of total, active, and closed accounts and total active vault sum | **PASS (Verified)** |
| **TC-23** | Prevent closure of account with nonzero balance | Attempt to close `ACC10001` (Balance ₹14,000) | Rejected: Balance must be exactly ₹0.00 before closure | **PASS (Verified)** |
| **TC-24** | Prevent closed accounts from performing transactions | Attempt login / deposit on closed account `ACC10003` | Access / operation blocked: "Account is closed. Transactions prohibited" | **PASS (Verified)** |
| **TC-25** | Handle invalid menu input | Type `"abc"` or `99` on menu prompt | Stream error cleared; reprompts user without infinite looping | **PASS (Verified)** |
| **TC-26** | Handle unusually large amounts safely | Enter deposit of `₹999,999,999,999` | Blocked by overflow / threshold check (max ₹10,00,00,000.00) | **PASS (Verified)** |
| **TC-27** | Change PIN successfully | `ACC10001`, Current: `"1234"`, New: `"7788"` | Fresh salt generated; new hash stored; subsequent login with `"7788"` succeeds | **PASS (Verified)** |
| **TC-28** | Reject incorrect current PIN during PIN change | `ACC10001`, Current: `"0000"`, New: `"7788"` | Rejected with authentication error; stored PIN remains `"1234"` | **PASS (Verified)** |
| **TC-29** | Ensure duplicate transaction IDs are not generated | Execute multiple transactions in rapid sequence | Each transaction receives unique sequential identifier (`TXN100007`, `TXN100008`) | **PASS (Verified)** |
| **TC-30** | Verify failed storage operation does not corrupt data | Atomic write simulation with readonly target | Temp file failure reports error; original file remains unmodified | **PASS (Verified)** |

---

## 3. Test Execution Summary

- **Total Test Cases**: 30
- **Passed**: 30 (100%)
- **Failed**: 0
- **Regression Defects**: 0
- **Status**: Ready for Academic Submission and Viva Evaluation
