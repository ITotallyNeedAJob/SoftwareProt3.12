#ifndef VMP312_LICENSE_COMMON_HPP
#define VMP312_LICENSE_COMMON_HPP
#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
namespace vmp312 {
std::vector<std::uint8_t> bytesOf(std::string_view s);
enum class Error : int {
    AllRight                      = 0,
    UnsupportedAlgorithm          = 1,
    UnsupportedNumberOfBits       = 2,
    UserNameIsTooLong             = 3,
    EmailIsTooLong                = 4,
    UserDataIsTooLong             = 5,
    HwidHasBadSize                = 6,
    ProductCodeHasBadSize         = 7,
    SerialNumberTooLong           = 8,
    BadProductInfo                = 9,
    BadSerialNumberInfo           = 10,
    BadSerialNumberContainer      = 11,
    NotEmptySerialNumberContainer = 12,
    BadPrivateExponent            = 13,
    BadModulus                    = 14,
    HwidIsTooLong                 = 15,
    MalformedSerial               = 16,
    ChecksumMismatch              = 17,
    ProductCodeMismatch           = 18,
    BadPublicExponent             = 19,
    HwidMismatch                  = 20,
    SerialExpired                 = 21,
    RunningTimeOver               = 22,
    MaxBuildExpired               = 23,
    SerialBlacklisted             = 24,
    BadActivationRequest          = 25,
    BadActivationResponse         = 26,
    ActivationCodeRejected        = 27,
    BadConfig                     = 28
};
const char* errorName(Error e);
enum SerialStateFlag : std::uint32_t {
    SERIAL_STATE_SUCCESS                = 0x00000000u,
    SERIAL_STATE_FLAG_CORRUPTED         = 0x00000001u,
    SERIAL_STATE_FLAG_INVALID           = 0x00000002u,
    SERIAL_STATE_FLAG_BLACKLISTED       = 0x00000004u,
    SERIAL_STATE_FLAG_DATE_EXPIRED      = 0x00000008u,
    SERIAL_STATE_FLAG_RUNNING_TIME_OVER = 0x00000010u,
    SERIAL_STATE_FLAG_BAD_HWID          = 0x00000020u,
    SERIAL_STATE_FLAG_MAX_BUILD_EXPIRED = 0x00000040u
};
enum class Chunk : std::uint8_t {
    Version      = 0x01,
    UserName     = 0x02,
    Email        = 0x03,
    HardwareId   = 0x04,
    ExpDate      = 0x05,
    TimeLimit    = 0x06,
    ProductCode  = 0x07,
    UserData     = 0x08,
    MaxBuildDate = 0x09,
    End          = 0xFF
};
enum SerialFlags : std::uint32_t {
    HasUserName     = 0x01u,
    HasEmail        = 0x02u,
    HasExpDate      = 0x04u,
    HasMaxBuildDate = 0x08u,
    HasTimeLimit    = 0x10u,
    HasHardwareId   = 0x20u,
    HasUserData     = 0x40u
};
constexpr std::uint32_t kAlgorithmRsa   = 0u;
constexpr std::size_t   kProductCodeSize = 8u;
constexpr std::size_t   kMinBits = 1024u;
constexpr std::size_t   kMaxBits = 16384u;
struct SerialInfo {
    std::uint32_t flags = 0;
    std::string   userName;
    std::string   email;
    std::string   hardwareId;
    std::uint32_t expDate = 0;
    std::uint8_t  timeLimit = 0;
    std::vector<std::uint8_t> userData;
    std::uint32_t maxBuildDate = 0;
};
struct ProductInfo {
    std::uint32_t algorithm = kAlgorithmRsa;
    std::size_t   nBits = 0;
    std::vector<std::uint8_t> privateExponent;
    std::vector<std::uint8_t> modulus;
    std::vector<std::uint8_t> productCode;
};
struct VerifyKey {
    std::size_t nBits = 0;
    std::vector<std::uint8_t> publicExponent;
    std::vector<std::uint8_t> modulus;
};
struct StateContext {
    std::uint32_t todayPacked = 0;
    std::uint32_t buildPacked = 0;
    std::uint32_t runningMinutesUsed = 0;
    std::vector<std::uint8_t> currentHwid;
    std::vector<std::string> blacklistedSerials;
};
std::uint32_t makeDate(std::uint16_t year, std::uint8_t month, std::uint8_t day);
struct Date {
    std::uint16_t year = 0;
    std::uint8_t month = 0;
    std::uint8_t day = 0;
};
Date unpackDate(std::uint32_t packed);
std::uint32_t evaluateSerialState(const SerialInfo& info,
                                  const StateContext& ctx,
                                  std::string_view serialText = {});
std::vector<std::string> decodeStateFlags(std::uint32_t flags);
std::string base64Encode(const std::vector<std::uint8_t>& data, bool lineBreaks);
std::vector<std::uint8_t> base64Decode(std::string_view text);
std::optional<std::vector<std::uint8_t>> base64DecodeStrict(std::string_view text);
std::string sha1Hex(const std::vector<std::uint8_t>& data);
std::vector<std::uint8_t> serialChecksum(const std::vector<std::uint8_t>& body);
Error buildSerialBody(const ProductInfo& product, const SerialInfo& info,
                      std::vector<std::uint8_t>& out);
Error padPkcs1Like(const std::vector<std::uint8_t>& body, std::size_t nBits,
                   std::uint64_t rngSeed, std::vector<std::uint8_t>& out);
Error generateSerial(const ProductInfo& product, const SerialInfo& info,
                     std::string& outSerial, std::uint64_t rngSeed = 0);
Error validateSerial(const std::string& serial, const VerifyKey& key,
                     const std::vector<std::uint8_t>& expectedProductCode,
                     SerialInfo* parsed = nullptr);
std::optional<std::vector<std::uint8_t>> decodeHwid(std::string_view text);
std::string encodeHwid(const std::vector<std::uint8_t>& bytes);
bool hwidEquals(std::string_view a, std::string_view b);
struct LicenseEntry {
    std::string date;
    std::string customerName;
    std::string customerEmail;
    std::string orderRef;
    std::string serialNumber;
    bool blocked = false;
};
struct LicenseManagerConfig {
    bool populated = false;
    std::string productCode;
    std::string licenseData;
    std::string algorithm;
    int bits = 0;
    std::string publicExp;
    std::string privateExp;
    std::string modulus;
    std::string blackList;
    std::vector<LicenseEntry> licenses;
};
struct LicenseSummary {
    std::string productCode;
    std::string algorithm;
    int bits = 0;
    std::size_t productCodeBytes = 0;
    std::size_t modulusBytes = 0;
    std::size_t licenseCount = 0;
    std::size_t blockedCount = 0;
    std::vector<std::string> entries;
    std::vector<std::string> errors;
};
LicenseSummary summarizeLicense(const LicenseManagerConfig& config);
LicenseManagerConfig parseLicenseManagerXml(std::string_view xml);
LicenseManagerConfig loadLicenseIniFile(const std::string& path);
enum class ActivationStatus : int {
    Ok = 0, SmallBuffer = 1, NoConnection = 2, BadReply = 3, Banned = 4,
    Corrupted = 5, BadCode = 6, AlreadyUsed = 7, SerialUnknown = 8,
    Expired = 9, NotAvailable = 10
};
const char* activationStatusName(ActivationStatus s);
struct ActivationRequest {
    std::string code;
    std::string hwid;
};
struct ActivationResponse {
    std::uint32_t status = 0;
    std::string serial;
};
std::string makeOfflineActivationString(const ActivationRequest& request);
std::optional<ActivationRequest> parseOfflineActivationString(std::string_view text);
std::string makeOfflineActivationResponseString(const ActivationResponse& response);
std::optional<ActivationResponse> parseOfflineActivationResponseString(std::string_view text);
struct ActivationAuthority {
    ProductInfo product;
    std::vector<std::string> allowedCodes;
    Error issue(const ActivationRequest& request, ActivationResponse& out,
                std::uint64_t rngSeed = 0) const;
};
struct ActivationClient {
    VerifyKey key;
    std::vector<std::uint8_t> expectedProductCode;
    std::vector<std::uint8_t> currentHwid;
    Error redeem(const ActivationResponse& response, std::string& outSerial,
                 SerialInfo* parsed = nullptr) const;
};
int runSelftest(std::ostream& out);
}
#endif
