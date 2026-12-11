#ifndef AUTHENTICATION_SERVICE_H
#define AUTHENTICATION_SERVICE_H

#include <string>
#include <unordered_map>
#include <chrono>
#include <cstdint>

/**
 * @struct FailedLoginInfo
 * @brief Tracks consecutive failed attempts and lockout duration per account.
 */
struct FailedLoginInfo {
    int attempts = 0;
    std::chrono::steady_clock::time_point lockExpiryTime;
    bool isLocked = false;
};

/**
 * @class AuthenticationService
 * @brief Handles credential verification, salted hashing, failed-attempt tracking,
 *        and role-based security barriers.
 * 
 * Key Design Principles:
 * - Salted Iterative Hashing: PINs are hashed using salt + multi-round Avalanche FNV-1a.
 *   This prevents dictionary attacks and rainbow tables without external library dependencies.
 * - Constant-Time Comparison: Timing-attack defense during hash validation.
 * - Brute-Force Rate Limiting: Lockout after 3 consecutive failures.
 * - Admin Decoupling: Admin credentials stored externally with salt and hash in admin_config.txt.
 */
class AuthenticationService {
private:
    static constexpr int MAX_FAILED_ATTEMPTS = 3;
    static constexpr int LOCKOUT_DURATION_SECONDS = 30; // 30 seconds academic demo lockout

    std::unordered_map<std::string, FailedLoginInfo> m_failedAttempts;
    std::string m_adminUsername;
    std::string m_adminPasswordHash;
    std::string m_adminSalt;
    bool m_isAdminConfigured;

public:
    AuthenticationService();
    ~AuthenticationService() = default;

    // Cryptographic utility routines
    static std::string generateSalt(size_t length = 16);
    static std::string hashPin(const std::string& pin, const std::string& salt);
    static bool constantTimeCompare(const std::string& a, const std::string& b);

    // Customer Authentication
    bool verifyCustomerCredentials(const std::string& accountNumber,
                                   const std::string& enteredPin,
                                   const std::string& storedHash,
                                   const std::string& storedSalt,
                                   std::string& outErrorMessage);

    void recordSuccessfulLogin(const std::string& accountNumber);
    void recordFailedLogin(const std::string& accountNumber);
    bool isAccountLocked(const std::string& accountNumber, int& remainingSecondsOut);
    void unlockAccount(const std::string& accountNumber);

    // Administrator Authentication & Configuration
    bool isAdminConfigured() const { return m_isAdminConfigured; }
    void setAdminCredentials(const std::string& username, const std::string& passwordHash, const std::string& salt);
    bool verifyAdminCredentials(const std::string& username, const std::string& password);
    void configureInitialAdmin(const std::string& username, const std::string& rawPassword);

    std::string getAdminUsername() const { return m_adminUsername; }
    std::string getAdminPasswordHash() const { return m_adminPasswordHash; }
    std::string getAdminSalt() const { return m_adminSalt; }
};

#endif // AUTHENTICATION_SERVICE_H
