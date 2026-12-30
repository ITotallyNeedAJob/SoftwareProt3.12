#include <string>
#pragma once
#include <cstddef>
#include <cstdint>
#include <string_view>
namespace vmpclone::markers {
inline constexpr std::uint32_t kImageBase = 0x007C0000u;
inline constexpr std::uint32_t kTableBeginRva = 0x00CC29F0u;
inline constexpr std::uint32_t kTableEndRva = 0x00CC2BB0u;
inline constexpr std::uint32_t kRecordStride = 0x10u;
inline constexpr std::size_t kRecordCount = 28u;
inline constexpr std::uint32_t kFlagLockByKey = 0x10u;
inline constexpr std::uint32_t kOptionMarkerRegion = 0x00000001u;
inline constexpr std::uint32_t kOptionLockByKey = 0x00002000u;
inline constexpr int kMethodAuto = 0xFF;
inline constexpr int kNoCompilation = -1;
enum class Category : std::uint32_t {
    Begin                        = 0x01u,
    End                          = 0x02u,
    IsVirtualMachinePresent      = 0x03u,
    IsDebuggerPresent            = 0x04u,
    IsValidImageCRC              = 0x05u,
    DecryptStringA               = 0x06u,
    DecryptStringW               = 0x07u,
    FreeString                   = 0x08u,
    ActivateLicense              = 0x09u,
    DeactivateLicense            = 0x0Au,
    GetOfflineActivationString   = 0x0Bu,
    GetOfflineDeactivationString = 0x0Cu,
    SetSerialNumber              = 0x0Du,
    GetSerialNumberState         = 0x0Eu,
    GetSerialNumberData          = 0x0Fu,
    GetCurrentHWID               = 0x10u,
    IsProtected                  = 0x21u,
    WholeFunction                = 0x27u,
};
enum class Method : std::uint32_t {
    Virtualization = 0u,
    Mutation       = 1u,
    Ultra          = 2u,
    Auto           = 0xFFu,
};
struct Record {
    std::uint32_t record_rva;
    Category category;
    std::string_view name;
    std::uint32_t name_rva;
    std::uint32_t flags;
    Method method;
};
extern const Record kRecords[kRecordCount];
inline constexpr std::size_t record_count() noexcept { return kRecordCount; }
const Record* record_at(std::size_t index) noexcept;
const Record* find_by_name(std::string_view name) noexcept;
const Record* find_by_record_rva(std::uint32_t rva) noexcept;
constexpr bool is_lock_by_key(const Record& record) noexcept {
    return (record.flags & kFlagLockByKey) != 0u;
}
constexpr bool has_compilation(const Record& record) noexcept {
    return record.category == Category::WholeFunction ||
           record.category == Category::Begin;
}
constexpr int raw_method(const Record& record) noexcept {
    return static_cast<int>(record.method);
}
constexpr int compilation_type(const Record& record) noexcept {
    if (!has_compilation(record)) return kNoCompilation;
    const int method = raw_method(record);
    const int base = method == kMethodAuto ? 0 : method;
    return base | (is_lock_by_key(record) ? 0x10 : 0);
}
constexpr std::uint32_t procedure_options(const Record& record) noexcept {
    if (!has_compilation(record)) return 0u;
    std::uint32_t value = record.category == Category::Begin
                              ? kOptionMarkerRegion
                              : 0u;
    if (is_lock_by_key(record)) value |= kOptionLockByKey;
    return value;
}
struct OptionMapping {
    int compilation_type;
    std::uint32_t procedure_options;
    const char* effect;
};
OptionMapping option_mapping(const Record& record) noexcept;
const char* category_name(Category category) noexcept;
const char* method_name(Method method) noexcept;
const char* sdk_declaration(const Record& record) noexcept;
const char* compilation_type_name(int type) noexcept;
}
