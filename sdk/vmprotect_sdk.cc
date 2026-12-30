#ifndef VMP_SDK_IMPLEMENTATION
#define VMP_SDK_IMPLEMENTATION
#endif
#include "VMProtectSDK.h"
#include "integrity.hpp"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>
#if defined(_WIN32)
#include <windows.h>
#include <winreg.h>
#endif
namespace {
bool ini_get(const char* key, char* out, std::size_t cap)
{
    if (out == nullptr || cap == 0)
        return false;
    out[0] = '\0';
    std::FILE* f = std::fopen("VMProtectLicense.ini", "rb");
    if (f == nullptr)
        return false;
    char line[1024];
    bool in_section = false;
    bool found = false;
    while (found == false && std::fgets(line, sizeof(line), f) != nullptr) {
        std::size_t n = std::strlen(line);
        while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r'))
            line[--n] = '\0';
        char* p = line;
        while (*p == ' ' || *p == '\t')
            ++p;
        if (*p == '\0' || *p == ';' || *p == '#')
            continue;
        if (*p == '[') {
            char* end = p + 1;
            while (*end != '\0' && *end != ']')
                ++end;
            if (*end == ']') {
                *end = '\0';
                in_section = (std::strcmp(p + 1, "TestLicense") == 0);
            }
            continue;
        }
        if (in_section == false)
            continue;
        char* eq = p;
        while (*eq != '\0' && *eq != '=' && *eq != ':')
            ++eq;
        if (*eq == '\0')
            continue;
        *eq = '\0';
        char* kend = p + std::strlen(p);
        while (kend > p && (kend[-1] == ' ' || kend[-1] == '\t'))
            *--kend = '\0';
        char* value = eq + 1;
        while (*value == ' ' || *value == '\t')
            ++value;
        char* vend = value + std::strlen(value);
        while (vend > value && (vend[-1] == ' ' || vend[-1] == '\t'))
            *--vend = '\0';
        if (std::strcmp(p, key) == 0) {
            const std::size_t len = static_cast<std::size_t>(vend - value);
            const std::size_t copy = len < cap - 1 ? len : cap - 1;
            std::memcpy(out, value, copy);
            out[copy] = '\0';
            found = true;
        }
    }
    std::fclose(f);
    return found;
}
std::string cfg(const char* key, const char* fallback)
{
    char buf[1024];
    if (ini_get(key, buf, sizeof(buf)))
        return std::string(buf);
    return std::string(fallback);
}
unsigned long now_minutes()
{
    return static_cast<unsigned long>(std::time(nullptr) / 60UL);
}
const unsigned long g_time_of_start = now_minutes();
bool g_serial_is_correct = false;
bool g_serial_is_blacklisted = false;
bool parse_date(const char* s, unsigned short& year,
                unsigned char& month, unsigned char& day)
{
    if (s == nullptr || std::strlen(s) != 8)
        return false;
    for (int i = 0; i < 8; ++i) {
        if (std::isdigit(static_cast<unsigned char>(s[i])) == 0)
            return false;
    }
    int y = 0, m = 0, d = 0;
    for (int i = 0; i < 4; ++i)
        y = y * 10 + (s[i] - '0');
    m = (s[4] - '0') * 10 + (s[5] - '0');
    d = (s[6] - '0') * 10 + (s[7] - '0');
    if (m < 1 || m > 12 || d < 1 || d > 31)
        return false;
    year = static_cast<unsigned short>(y);
    month = static_cast<unsigned char>(m);
    day = static_cast<unsigned char>(d);
    return true;
}
unsigned long packed_today()
{
    const std::time_t raw = std::time(nullptr);
    const std::tm* t = std::localtime(&raw);
    if (t == nullptr)
        return 0;
    return (static_cast<unsigned long>(t->tm_year + 1900) << 16) |
           (static_cast<unsigned long>(t->tm_mon + 1) << 8) |
           static_cast<unsigned long>(t->tm_mday);
}
unsigned long packed_date(const std::string& s)
{
    unsigned short y = 0;
    unsigned char m = 0, d = 0;
    if (parse_date(s.c_str(), y, m, d) == false)
        return 0;
    return (static_cast<unsigned long>(y) << 16) |
           (static_cast<unsigned long>(m) << 8) |
           static_cast<unsigned long>(d);
}
void utf8_to_vmpwchar(const char* src, VMP_WCHAR* dst, std::size_t dst_units)
{
    if (dst == nullptr || dst_units == 0)
        return;
    if (src == nullptr) {
        dst[0] = 0;
        return;
    }
    const unsigned char* p = reinterpret_cast<const unsigned char*>(src);
    std::size_t di = 0;
    while (*p != 0 && di + 1 < dst_units) {
        unsigned int cp = 0;
        unsigned int extra = 0;
        if (*p < 0x80U) {
            cp = *p++;
        } else if ((*p & 0xE0U) == 0xC0U && p[1] != 0) {
            cp = static_cast<unsigned int>(*p++ & 0x1FU);
            extra = 1;
        } else if ((*p & 0xF0U) == 0xE0U && p[1] != 0 && p[2] != 0) {
            cp = static_cast<unsigned int>(*p++ & 0x0FU);
            extra = 2;
        } else if ((*p & 0xF8U) == 0xF0U && p[1] != 0 && p[2] != 0 && p[3] != 0) {
            cp = static_cast<unsigned int>(*p++ & 0x07U);
            extra = 3;
        } else {
            ++p;
            continue;
        }
        bool bad = false;
        for (unsigned int i = 0; i < extra; ++i) {
            if ((*p & 0xC0U) != 0x80U) {
                bad = true;
                break;
            }
            cp = (cp << 6) | static_cast<unsigned int>(*p++ & 0x3FU);
        }
        if (bad)
            continue;
        if (cp < 0x10000U) {
            dst[di++] = static_cast<VMP_WCHAR>(cp);
        } else if (cp <= 0x10FFFFU && di + 2 < dst_units) {
            cp -= 0x10000U;
            dst[di++] = static_cast<VMP_WCHAR>(0xD800U + (cp >> 10));
            dst[di++] = static_cast<VMP_WCHAR>(0xDC00U + (cp & 0x3FFU));
        }
    }
    dst[di] = static_cast<VMP_WCHAR>(0);
}
void set_wstring(VMP_WCHAR* field, std::size_t units, const char* key,
                 const char* fallback)
{
    const std::string value = cfg(key, fallback);
    if (value.empty()) {
        field[0] = 0;
        return;
    }
    utf8_to_vmpwchar(value.c_str(), field, units);
}
}
namespace vmp_sdk_detail {
bool contains_marker(const std::uint8_t* data, std::size_t size)
{
    static const char marker[] = "VMProtectIsProtected";
    if (data == nullptr || size < sizeof(marker) - 1u)
        return false;
    for (std::size_t i = 0u; i + sizeof(marker) - 1u <= size; ++i) {
        if (std::memcmp(data + i, marker, sizeof(marker) - 1u) == 0)
            return true;
    }
    return false;
}
bool contains_vm_artifact(const char* text)
{
    static const char* const names[] = {
        "VMware", "Virtual PC", "VirtualBox", "Sandboxie"
    };
    if (text == nullptr)
        return false;
    for (const char* name : names) {
        if (std::strstr(text, name) != nullptr)
            return true;
    }
    return false;
}
bool vm_present_by_registry()
{
#if defined(_WIN32)
    static const char* const keys[] = {
        "SOFTWARE\\VMware, Inc.\\VMware Tools",
        "SOFTWARE\\Oracle\\VirtualBox Guest Additions",
        "SOFTWARE\\Microsoft\\Virtual Machine\\Guest\\Parameters",
        "SOFTWARE\\Sandboxie"
    };
    for (const char* key : keys) {
        HKEY h = nullptr;
        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, key, 0u, KEY_READ, &h) == ERROR_SUCCESS) {
            RegCloseKey(h);
            return true;
        }
    }
#endif
    return false;
}
std::uint32_t image_crc32(const std::uint8_t* data, std::size_t size)
{
    if (data == nullptr)
        return 0u;
    return vmp311::integrity::crc32_bytewise(data, size, 0u);
}
bool read_self_image(std::vector<std::uint8_t>* out)
{
    out->clear();
#if defined(_WIN32)
    char path[MAX_PATH] = {0};
    const DWORD n = GetModuleFileNameA(nullptr, path, sizeof(path));
    if (n == 0u || n >= sizeof(path))
        return false;
#else
    const char* path = "/proc/self/exe";
#endif
    std::FILE* f = std::fopen(path, "rb");
    if (f == nullptr)
        return false;
    std::fseek(f, 0, SEEK_END);
    const long sz = std::ftell(f);
    if (sz <= 0) {
        std::fclose(f);
        return false;
    }
    std::fseek(f, 0, SEEK_SET);
    out->resize(static_cast<std::size_t>(sz));
    const std::size_t got = std::fread(out->data(), 1u, out->size(), f);
    std::fclose(f);
    out->resize(got);
    return got != 0u;
}
bool self_crc_baseline(std::uint32_t* crc)
{
    std::vector<std::uint8_t> bytes;
    if (!read_self_image(&bytes))
        return false;
    *crc = image_crc32(bytes.data(), bytes.size());
    return true;
}
}
extern "C" {
void VMP_API VMProtectFunction() {}
void VMP_API VMProtectFunctionVirtualization() {}
void VMP_API VMProtectFunctionMutation() {}
void VMP_API VMProtectFunctionUltra() {}
void VMP_API VMProtectFunctionVirtualizationLockByKey() {}
void VMP_API VMProtectFunctionUltraLockByKey() {}
void VMP_API VMProtectBegin(const char*) {}
void VMP_API VMProtectBeginVirtualization(const char*) {}
void VMP_API VMProtectBeginMutation(const char*) {}
void VMP_API VMProtectBeginUltra(const char*) {}
void VMP_API VMProtectBeginVirtualizationLockByKey(const char*) {}
void VMP_API VMProtectBeginUltraLockByKey(const char*) {}
void VMP_API VMProtectEnd(void) {}
bool VMP_API VMProtectIsProtected()
{
    std::vector<std::uint8_t> bytes;
    if (vmp_sdk_detail::read_self_image(&bytes) == false)
        return false;
    return vmp_sdk_detail::contains_marker(bytes.data(), bytes.size());
}
bool VMP_API VMProtectIsDebuggerPresent(bool check_kernel_mode)
{
    (void)check_kernel_mode;
#if defined(_WIN32)
    return IsDebuggerPresent() != 0;
#else
    return false;
#endif
}
bool VMP_API VMProtectIsVirtualMachinePresent(void)
{
    static const bool present = vmp_sdk_detail::vm_present_by_registry();
    return present;
}
bool VMP_API VMProtectIsValidImageCRC(void)
{
    static bool have_baseline = false;
    static std::uint32_t baseline = 0u;
    if (have_baseline == false) {
        have_baseline = vmp_sdk_detail::self_crc_baseline(&baseline);
        if (have_baseline == false)
            return false;
    }
    std::vector<std::uint8_t> bytes;
    if (vmp_sdk_detail::read_self_image(&bytes) == false)
        return false;
    return vmp_sdk_detail::image_crc32(bytes.data(), bytes.size()) == baseline;
}
const char* VMP_API VMProtectDecryptStringA(const char* value)
{
    return value;
}
const VMP_WCHAR* VMP_API VMProtectDecryptStringW(const VMP_WCHAR* value)
{
    return value;
}
bool VMP_API VMProtectFreeString(const void* value)
{
    (void)value;
    return true;
}
int VMP_API VMProtectGetSerialNumberState()
{
    if (g_serial_is_correct == false)
        return SERIAL_STATE_FLAG_INVALID;
    if (g_serial_is_blacklisted)
        return SERIAL_STATE_FLAG_BLACKLISTED;
    int state = SERIAL_STATE_SUCCESS;
    const std::string limit = cfg("TimeLimit", "");
    if (limit.empty() == false) {
        const int minutes = std::atoi(limit.c_str());
        if (minutes >= 0 && minutes <= 255) {
            const unsigned long elapsed =
                now_minutes() >= g_time_of_start ? now_minutes() - g_time_of_start : 0UL;
            if (static_cast<unsigned long>(minutes) <= elapsed)
                state |= SERIAL_STATE_FLAG_RUNNING_TIME_OVER;
        }
    }
    const std::string expire = cfg("ExpDate", "");
    if (expire.empty() == false) {
        const unsigned long exp = packed_date(expire);
        if (exp != 0 && packed_today() > exp)
            state |= SERIAL_STATE_FLAG_DATE_EXPIRED;
    }
    const std::string maxbuild = cfg("MaxBuildDate", "");
    if (maxbuild.empty() == false) {
        const unsigned long mb = packed_date(maxbuild);
        if (mb != 0 && packed_today() > mb)
            state |= SERIAL_STATE_FLAG_MAX_BUILD_EXPIRED;
    }
    const std::string key_hwid = cfg("KeyHWID", "");
    if (key_hwid.empty() == false) {
        const std::string my_hwid = cfg("MyHWID", "myhwid");
        if (key_hwid != my_hwid)
            state |= SERIAL_STATE_FLAG_BAD_HWID;
    }
    return state;
}
int VMP_API VMProtectSetSerialNumber(const char* serial)
{
    g_serial_is_correct = false;
    g_serial_is_blacklisted = false;
    if (serial == nullptr || serial[0] == '\0')
        return SERIAL_STATE_FLAG_INVALID;
    std::string cleaned;
    for (const char* p = serial; *p != '\0'; ++p) {
        const unsigned char c = static_cast<unsigned char>(*p);
        const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                        (c >= '0' && c <= '9') || c == '+' || c == '/' || c == '=';
        if (ok)
            cleaned.push_back(static_cast<char>(c));
    }
    const std::string accepted = cfg("AcceptedSerialNumber", "serialnumber");
    g_serial_is_correct = (cleaned == accepted);
    const std::string blacklisted = cfg("BlackListedSerialNumber", "");
    if (blacklisted.empty() == false)
        g_serial_is_blacklisted = (cleaned == blacklisted);
    return VMProtectGetSerialNumberState();
}
bool VMP_API VMProtectGetSerialNumberData(VMProtectSerialNumberData* data, int size)
{
    if (data == nullptr || size != static_cast<int>(sizeof(VMProtectSerialNumberData)))
        return false;
    std::memset(data, 0, sizeof(VMProtectSerialNumberData));
    data->nState = VMProtectGetSerialNumberState();
    if ((data->nState & (SERIAL_STATE_FLAG_INVALID | SERIAL_STATE_FLAG_BLACKLISTED)) != 0)
        return true;
    set_wstring(data->wUserName, 256, "UserName", "");
    set_wstring(data->wEMail, 256, "EMail", "");
    const std::string limit = cfg("TimeLimit", "");
    if (limit.empty() == false) {
        int minutes = std::atoi(limit.c_str());
        if (minutes < 0)
            minutes = 0;
        else if (minutes > 255)
            minutes = 255;
        data->bRunningTime = minutes;
    }
    const std::string expire = cfg("ExpDate", "");
    if (parse_date(expire.c_str(), data->dtExpire.wYear,
                   data->dtExpire.bMonth, data->dtExpire.bDay) == false) {
        data->dtExpire.wYear = 0;
        data->dtExpire.bMonth = 0;
        data->dtExpire.bDay = 0;
    }
    const std::string maxbuild = cfg("MaxBuildDate", "");
    if (parse_date(maxbuild.c_str(), data->dtMaxBuild.wYear,
                   data->dtMaxBuild.bMonth, data->dtMaxBuild.bDay) == false) {
        data->dtMaxBuild.wYear = 0;
        data->dtMaxBuild.bMonth = 0;
        data->dtMaxBuild.bDay = 0;
    }
    const std::string userdata = cfg("UserData", "");
    if (userdata.size() > 0 && (userdata.size() % 2) == 0 &&
        userdata.size() <= 255U * 2U) {
        std::size_t dst = 0;
        bool bad = false;
        for (std::size_t i = 0; i < userdata.size(); i += 2) {
            int hi = 0, lo = 0;
            const char ch = userdata[i];
            const char cl = userdata[i + 1];
            if (ch >= '0' && ch <= '9') hi = ch - '0';
            else if (ch >= 'a' && ch <= 'f') hi = ch - 'a' + 10;
            else if (ch >= 'A' && ch <= 'F') hi = ch - 'A' + 10;
            else { bad = true; break; }
            if (cl >= '0' && cl <= '9') lo = cl - '0';
            else if (cl >= 'a' && cl <= 'f') lo = cl - 'a' + 10;
            else if (cl >= 'A' && cl <= 'F') lo = cl - 'A' + 10;
            else { bad = true; break; }
            data->bUserData[dst++] = static_cast<unsigned char>((hi << 4) | lo);
        }
        if (bad) {
            data->nUserDataLength = 0;
            std::memset(data->bUserData, 0, sizeof(data->bUserData));
        } else {
            data->nUserDataLength = static_cast<unsigned char>(dst);
        }
    }
    return true;
}
int VMP_API VMProtectGetCurrentHWID(char* hwid, int size)
{
    if (hwid != nullptr && size == 0)
        return 0;
    const std::string value = cfg("MyHWID", "myhwid");
    int result = static_cast<int>(value.size());
    if (hwid != nullptr) {
        int copy = result;
        if (size - 1 < copy)
            copy = size - 1;
        if (copy > 0)
            std::memcpy(hwid, value.data(), static_cast<std::size_t>(copy));
        hwid[copy] = '\0';
    }
    return result + 1;
}
int VMP_API VMProtectActivateLicense(const char* code, char* serial, int size)
{
    if (code == nullptr)
        return ACTIVATION_BAD_CODE;
    const std::string accepted_code = cfg("AcceptedActivationCode", "activationcode");
    if (std::strcmp(code, accepted_code.c_str()) != 0)
        return ACTIVATION_BAD_CODE;
    const std::string accepted_serial = cfg("AcceptedSerialNumber", "serialnumber");
    const int need = static_cast<int>(accepted_serial.size());
    if (size <= 0 || need > size - 1)
        return ACTIVATION_SMALL_BUFFER;
    std::memcpy(serial, accepted_serial.data(), static_cast<std::size_t>(need));
    serial[need] = '\0';
    return ACTIVATION_OK;
}
int VMP_API VMProtectDeactivateLicense(const char* serial)
{
    (void)serial;
    return ACTIVATION_OK;
}
int VMP_API VMProtectGetOfflineActivationString(const char* code,
                                                char* buf, int size)
{
    (void)code;
    if (buf != nullptr && size > 0)
        buf[0] = '\0';
    return ACTIVATION_OK;
}
int VMP_API VMProtectGetOfflineDeactivationString(const char* serial,
                                                  char* buf, int size)
{
    (void)serial;
    if (buf != nullptr && size > 0)
        buf[0] = '\0';
    return ACTIVATION_OK;
}
}
#if defined(VMP_SDK_SELFTEST)
#include <cstdio>
#include "fixtures_bytes.hpp"
static std::uint32_t reference_crc32(const unsigned char* data, std::size_t n)
{
    std::uint32_t crc = 0xFFFFFFFFu;
    for (std::size_t i = 0u; i < n; ++i) {
        crc ^= data[i];
        for (int k = 0; k < 8; ++k)
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}
static int g_checks = 0;
static int g_failures = 0;
static void check(bool ok, const char* what)
{
    ++g_checks;
    if (ok == false) {
        ++g_failures;
        std::printf("FAIL: %s\n", what);
    }
}
#define CHECK(expr) check((expr), #expr)
#ifndef VMP311_NO_MAIN
int main()
{
    CHECK(SERIAL_STATE_SUCCESS == 0);
    CHECK(SERIAL_STATE_FLAG_CORRUPTED == 0x00000001);
    CHECK(SERIAL_STATE_FLAG_INVALID == 0x00000002);
    CHECK(SERIAL_STATE_FLAG_BLACKLISTED == 0x00000004);
    CHECK(SERIAL_STATE_FLAG_DATE_EXPIRED == 0x00000008);
    CHECK(SERIAL_STATE_FLAG_RUNNING_TIME_OVER == 0x00000010);
    CHECK(SERIAL_STATE_FLAG_BAD_HWID == 0x00000020);
    CHECK(SERIAL_STATE_FLAG_MAX_BUILD_EXPIRED == 0x00000040);
    CHECK(ACTIVATION_OK == 0);
    CHECK(ACTIVATION_SMALL_BUFFER == 1);
    CHECK(ACTIVATION_NO_CONNECTION == 2);
    CHECK(ACTIVATION_BAD_REPLY == 3);
    CHECK(ACTIVATION_BANNED == 4);
    CHECK(ACTIVATION_CORRUPTED == 5);
    CHECK(ACTIVATION_BAD_CODE == 6);
    CHECK(ACTIVATION_ALREADY_USED == 7);
    CHECK(ACTIVATION_SERIAL_UNKNOWN == 8);
    CHECK(ACTIVATION_EXPIRED == 9);
    CHECK(ACTIVATION_NOT_AVAILABLE == 10);
    CHECK(sizeof(VMProtectDate) == 4);
    CHECK(sizeof(VMProtectSerialNumberData) == 1296);
    VMProtectFunction();
    VMProtectFunctionVirtualization();
    VMProtectFunctionMutation();
    VMProtectFunctionUltra();
    VMProtectFunctionVirtualizationLockByKey();
    VMProtectFunctionUltraLockByKey();
    VMProtectBegin("region");
    VMProtectBeginVirtualization("virt");
    VMProtectBeginMutation("mut");
    VMProtectBeginUltra("ultra");
    VMProtectBeginVirtualizationLockByKey("virt-key");
    VMProtectBeginUltraLockByKey("ultra-key");
    VMProtectEnd();
    CHECK(true);
    CHECK(vmp_sdk_detail::contains_marker(vmp311::integrity::kEvMarkerTable,
                                            vmp311::integrity::kEvMarkerTableLen));
    CHECK(!vmp_sdk_detail::contains_marker(fixtures::xut::plain_slice,
                                            fixtures::xut::slice_size));
    CHECK(vmp_sdk_detail::contains_vm_artifact("VirtualBox Guest Additions"));
    CHECK(!vmp_sdk_detail::contains_vm_artifact("VMProtectIsProtected"));
    CHECK(vmp_sdk_detail::vm_present_by_registry() ==
          VMProtectIsVirtualMachinePresent());
    CHECK(vmp_sdk_detail::image_crc32(fixtures::xut::plain_slice,
                                       fixtures::xut::slice_size) ==
          reference_crc32(fixtures::xut::plain_slice, fixtures::xut::slice_size));
    CHECK(vmp_sdk_detail::image_crc32(nullptr, 0u) == 0u);
    (void)VMProtectIsProtected();
    (void)VMProtectIsDebuggerPresent(false);
    (void)VMProtectIsValidImageCRC();
    const char* plain = "encrypted";
    CHECK(VMProtectDecryptStringA(plain) == plain);
    const VMP_WCHAR wide[] = { 'a', 'b', 0 };
    CHECK(VMProtectDecryptStringW(wide) == wide);
    CHECK(VMProtectFreeString(plain) == true);
    CHECK(VMProtectSetSerialNumber(nullptr) == SERIAL_STATE_FLAG_INVALID);
    CHECK(VMProtectSetSerialNumber("") == SERIAL_STATE_FLAG_INVALID);
    CHECK(VMProtectSetSerialNumber("serialnumber") == SERIAL_STATE_SUCCESS);
    CHECK(VMProtectGetSerialNumberState() == SERIAL_STATE_SUCCESS);
    VMProtectSerialNumberData data;
    std::memset(&data, 0xAA, sizeof(data));
    CHECK(VMProtectGetSerialNumberData(nullptr, 1) == false);
    CHECK(VMProtectGetSerialNumberData(&data, 1) == false);
    CHECK(VMProtectGetSerialNumberData(&data, sizeof(data)) == true);
    CHECK(data.nState == SERIAL_STATE_SUCCESS);
    CHECK(data.nUserDataLength == 0);
    const int needed = VMProtectGetCurrentHWID(nullptr, 0);
    CHECK(needed == 7);
    char hwid[32];
    CHECK(VMProtectGetCurrentHWID(hwid, static_cast<int>(sizeof(hwid))) == needed);
    CHECK(std::strcmp(hwid, "myhwid") == 0);
    CHECK(VMProtectGetCurrentHWID(hwid, 0) == 0);
    CHECK(VMProtectSetSerialNumber("!!!") == SERIAL_STATE_FLAG_INVALID);
    char serial[64] = { 0 };
    CHECK(VMProtectActivateLicense(nullptr, serial, sizeof(serial)) == ACTIVATION_BAD_CODE);
    CHECK(VMProtectActivateLicense("wrong", serial, sizeof(serial)) == ACTIVATION_BAD_CODE);
    CHECK(VMProtectActivateLicense("activationcode", serial, 2) == ACTIVATION_SMALL_BUFFER);
    CHECK(VMProtectActivateLicense("activationcode", serial, sizeof(serial)) == ACTIVATION_OK);
    CHECK(std::strcmp(serial, "serialnumber") == 0);
    CHECK(VMProtectDeactivateLicense(serial) == ACTIVATION_OK);
    CHECK(VMProtectGetOfflineActivationString("activationcode", serial, sizeof(serial)) == ACTIVATION_OK);
    CHECK(serial[0] == '\0');
    CHECK(VMProtectGetOfflineDeactivationString("serialnumber", serial, sizeof(serial)) == ACTIVATION_OK);
    CHECK(serial[0] == '\0');
    std::printf("SELFTEST %s: %d checks, %d failures\n",
                g_failures == 0 ? "PASS" : "FAIL", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
#endif
#endif
