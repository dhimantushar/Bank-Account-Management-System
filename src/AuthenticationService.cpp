#include "AuthenticationService.h"
#include <random>
#include <sstream>
#include <iomanip>
#include <chrono>

AuthenticationService::AuthenticationService()
    : m_adminUsername(""),
      m_adminPasswordHash(""),
      m_adminSalt(""),
      m_isAdminConfigured(false) {}

std::string AuthenticationService::generateSalt(size_t length) {
    static const char hexChars[] = "0123456789abcdef";
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dis(0, 15);

    std::string salt;
    salt.reserve(length);
    for (size_t i = 0; i < length; ++i) {
        salt += hexChars[dis(gen)];
    }
    return salt;
}

std::string AuthenticationService::hashPin(const std::string& pin, const std::string& salt) {
    // 64-bit FNV-1a base constants
    const uint64_t FNV_OFFSET_BASIS_1 = 0xcbf29ce484222325ULL;
    const uint64_t FNV_PRIME_1        = 0x100000001b3ULL;

    const uint64_t FNV_OFFSET_BASIS_2 = 0x84222325cbf29ce4ULL;
    const uint64_t FNV_PRIME_2        = 0x00000100000001b3ULL;

    std::string input = pin + ":" + salt + "#BankSecureAuth2026";

    uint64_t hash1 = FNV_OFFSET_BASIS_1;
    uint64_t hash2 = FNV_OFFSET_BASIS_2;

    for (char c : input) {
        hash1 ^= static_cast<uint8_t>(c);
        hash1 *= FNV_PRIME_1;

        hash2 ^= static_cast<uint8_t>(c);
        hash2 *= FNV_PRIME_2;
    }

    // Key stretching: 10,000 iterative rounds with bitwise Avalanche transformation
    // (SplitMix64 constants) to resist rainbow tables and brute-force cracking
    for (int round = 0; round < 10000; ++round) {
        hash1 ^= (hash2 + 0x9e3779b97f4a7c15ULL + (hash1 << 6) + (hash1 >> 2));
        hash1 = (hash1 ^ (hash1 >> 30)) * 0xbf58476d1ce4e5b9ULL;
        hash1 = (hash1 ^ (hash1 >> 27)) * 0x94d049bb133111ebULL;
        hash1 ^= (hash1 >> 31);

        hash2 ^= (hash1 + 0x517cc1b727220a95ULL + (hash2 << 5) + (hash2 >> 3));
        hash2 = (hash2 ^ (hash2 >> 32)) * 0xd6e8feb86659fd93ULL;
        hash2 = (hash2 ^ (hash2 >> 28)) * 0xa24baa293b6e7099ULL;
        hash2 ^= (hash2 >> 29);
    }

    std::ostringstream oss;
    oss << std::hex << std::setfill('0') << std::setw(16) << hash1
        << std::hex << std::setfill('0') << std::setw(16) << hash2;
    return oss.str();
}

bool AuthenticationService::constantTimeCompare(const std::string& a, const std::string& b) {
    if (a.length() != b.length()) {
        return false;
    }
    int result = 0;
    for (size_t i = 0; i < a.length(); ++i) {
        result |= (static_cast<unsigned char>(a[i]) ^ static_cast<unsigned char>(b[i]));
    }
    return result == 0;
}

bool AuthenticationService::isAccountLocked(const std::string& accountNumber, int& remainingSecondsOut) {
    auto it = m_failedAttempts.find(accountNumber);
    if (it == m_failedAttempts.end()) {
        remainingSecondsOut = 0;
        return false;
    }

    if (it->second.isLocked) {
        auto now = std::chrono::steady_clock::now();
        if (now < it->second.lockExpiryTime) {
            auto remaining = std::chrono::duration_cast<std::chrono::seconds>(it->second.lockExpiryTime - now).count();
            remainingSecondsOut = static_cast<int>(remaining > 0 ? remaining : 1);
            return true;
        } else {
            // Lock expired, reset lock flag
            it->second.isLocked = false;
            it->second.attempts = 0;
            remainingSecondsOut = 0;
            return false;
        }
    }
    remainingSecondsOut = 0;
    return false;
}

void AuthenticationService::recordSuccessfulLogin(const std::string& accountNumber) {
    m_failedAttempts.erase(accountNumber);
}

void AuthenticationService::recordFailedLogin(const std::string& accountNumber) {
    FailedLoginInfo& info = m_failedAttempts[accountNumber];
    info.attempts++;
    if (info.attempts >= MAX_FAILED_ATTEMPTS) {
        info.isLocked = true;
        info.lockExpiryTime = std::chrono::steady_clock::now() + std::chrono::seconds(LOCKOUT_DURATION_SECONDS);
    }
}

void AuthenticationService::unlockAccount(const std::string& accountNumber) {
    m_failedAttempts.erase(accountNumber);
}

bool AuthenticationService::verifyCustomerCredentials(const std::string& accountNumber,
                                                      const std::string& enteredPin,
                                                      const std::string& storedHash,
                                                      const std::string& storedSalt,
                                                      std::string& outErrorMessage) {
    int remainingSeconds = 0;
    if (isAccountLocked(accountNumber, remainingSeconds)) {
        outErrorMessage = "Account temporarily locked due to 3 consecutive failed login attempts. Please wait " +
                          std::to_string(remainingSeconds) + " second(s) before retrying.";
        return false;
    }

    std::string calculatedHash = hashPin(enteredPin, storedSalt);
    if (constantTimeCompare(calculatedHash, storedHash)) {
        recordSuccessfulLogin(accountNumber);
        return true;
    } else {
        recordFailedLogin(accountNumber);
        int remAttempts = MAX_FAILED_ATTEMPTS - m_failedAttempts[accountNumber].attempts;
        if (remAttempts > 0) {
            outErrorMessage = "Invalid 4-digit PIN. " + std::to_string(remAttempts) +
                              " attempt(s) remaining before security lockout.";
        } else {
            outErrorMessage = "Invalid PIN. Maximum failed attempts exceeded! Account is now temporarily locked for 30 seconds.";
        }
        return false;
    }
}

void AuthenticationService::setAdminCredentials(const std::string& username,
                                                const std::string& passwordHash,
                                                const std::string& salt) {
    m_adminUsername = username;
    m_adminPasswordHash = passwordHash;
    m_adminSalt = salt;
    m_isAdminConfigured = !username.empty() && !passwordHash.empty();
}

bool AuthenticationService::verifyAdminCredentials(const std::string& username, const std::string& password) {
    if (!m_isAdminConfigured) {
        return false;
    }
    if (username != m_adminUsername) {
        return false;
    }
    std::string calculatedHash = hashPin(password, m_adminSalt);
    return constantTimeCompare(calculatedHash, m_adminPasswordHash);
}

void AuthenticationService::configureInitialAdmin(const std::string& username, const std::string& rawPassword) {
    std::string salt = generateSalt(16);
    std::string hash = hashPin(rawPassword, salt);
    setAdminCredentials(username, hash, salt);
}
