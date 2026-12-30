#include <string>
#include "markers.hpp"
namespace vmpclone::markers {
namespace {
struct Declaration {
    std::string_view name;
    const char* text;
};
constexpr Declaration kDeclarations[] = {
    {"VMProtectFunction", "void VMP_API VMProtectFunction();"},
    {"VMProtectFunctionVirtualization", "void VMP_API VMProtectFunctionVirtualization();"},
    {"VMProtectFunctionMutation", "void VMP_API VMProtectFunctionMutation();"},
    {"VMProtectFunctionUltra", "void VMP_API VMProtectFunctionUltra();"},
    {"VMProtectFunctionVirtualizationLockByKey", "void VMP_API VMProtectFunctionVirtualizationLockByKey();"},
    {"VMProtectFunctionUltraLockByKey", "void VMP_API VMProtectFunctionUltraLockByKey();"},
    {"VMProtectBegin", "void VMP_API VMProtectBegin(const char *name);"},
    {"VMProtectBeginVirtualization", "void VMP_API VMProtectBeginVirtualization(const char *name);"},
    {"VMProtectBeginMutation", "void VMP_API VMProtectBeginMutation(const char *name);"},
    {"VMProtectBeginUltra", "void VMP_API VMProtectBeginUltra(const char *name);"},
    {"VMProtectBeginVirtualizationLockByKey", "void VMP_API VMProtectBeginVirtualizationLockByKey(const char *name);"},
    {"VMProtectBeginUltraLockByKey", "void VMP_API VMProtectBeginUltraLockByKey(const char *name);"},
    {"VMProtectEnd", "void VMP_API VMProtectEnd(void);"},
    {"VMProtectIsProtected", "bool VMP_API VMProtectIsProtected();"},
    {"VMProtectIsVirtualMachinePresent", "bool VMP_API VMProtectIsVirtualMachinePresent(void);"},
    {"VMProtectIsDebuggerPresent", "bool VMP_API VMProtectIsDebuggerPresent(bool checkDebuggerPresent);"},
    {"VMProtectIsValidImageCRC", "bool VMP_API VMProtectIsValidImageCRC(void);"},
    {"VMProtectDecryptStringA", "const char * VMP_API VMProtectDecryptStringA(const char *value);"},
    {"VMProtectDecryptStringW", "const VMP_WCHAR * VMP_API VMProtectDecryptStringW(const VMP_WCHAR *value);"},
    {"VMProtectFreeString", "bool VMP_API VMProtectFreeString(const void *value);"},
    {"VMProtectSetSerialNumber", "int VMP_API VMProtectSetSerialNumber(const char *serial);"},
    {"VMProtectGetSerialNumberState", "int VMP_API VMProtectGetSerialNumberState();"},
    {"VMProtectGetSerialNumberData", "bool VMP_API VMProtectGetSerialNumberData(VMProtectSerialNumberData *data, int size);"},
    {"VMProtectGetCurrentHWID", "int VMP_API VMProtectGetCurrentHWID(char *hwid, int size);"},
    {"VMProtectActivateLicense", "int VMP_API VMProtectActivateLicense(const char *code, char *serial, int size);"},
    {"VMProtectDeactivateLicense", "int VMP_API VMProtectDeactivateLicense(const char *serial);"},
    {"VMProtectGetOfflineActivationString", "int VMP_API VMProtectGetOfflineActivationString(const char *code, char *buf, int size);"},
    {"VMProtectGetOfflineDeactivationString", "int VMP_API VMProtectGetOfflineDeactivationString(const char *serial, char *buf, int size);"},
};
}
const Record kRecords[kRecordCount] = {
    {0xCC29F0u, Category::WholeFunction, "VMProtectFunction", 0xCC2BB0u, 0u, Method::Auto},
    {0xCC2A00u, Category::WholeFunction, "VMProtectFunctionVirtualization", 0xCC2BC4u, 0u, Method::Virtualization},
    {0xCC2A10u, Category::WholeFunction, "VMProtectFunctionMutation", 0xCC2BE4u, 0u, Method::Mutation},
    {0xCC2A20u, Category::WholeFunction, "VMProtectFunctionUltra", 0xCC2C00u, 0u, Method::Ultra},
    {0xCC2A30u, Category::WholeFunction, "VMProtectFunctionVirtualizationLockByKey", 0xCC2C18u, 0x10u, Method::Virtualization},
    {0xCC2A40u, Category::WholeFunction, "VMProtectFunctionUltraLockByKey", 0xCC2C44u, 0x10u, Method::Ultra},
    {0xCC2A50u, Category::Begin, "VMProtectBegin", 0xCC2C64u, 0u, Method::Auto},
    {0xCC2A60u, Category::Begin, "VMProtectBeginVirtualization", 0xCC2C74u, 0u, Method::Virtualization},
    {0xCC2A70u, Category::Begin, "VMProtectBeginMutation", 0xCC2C94u, 0u, Method::Mutation},
    {0xCC2A80u, Category::Begin, "VMProtectBeginUltra", 0xCC2CACu, 0u, Method::Ultra},
    {0xCC2A90u, Category::Begin, "VMProtectBeginVirtualizationLockByKey", 0xCC2CC0u, 0x10u, Method::Virtualization},
    {0xCC2AA0u, Category::Begin, "VMProtectBeginUltraLockByKey", 0xCC2CE8u, 0x10u, Method::Ultra},
    {0xCC2AB0u, Category::End, "VMProtectEnd", 0xCC2D08u, 0u, Method::Auto},
    {0xCC2AC0u, Category::IsProtected, "VMProtectIsProtected", 0xCC2D18u, 0u, Method::Auto},
    {0xCC2AD0u, Category::IsVirtualMachinePresent, "VMProtectIsVirtualMachinePresent", 0xCC2D30u, 0u, Method::Auto},
    {0xCC2AE0u, Category::IsDebuggerPresent, "VMProtectIsDebuggerPresent", 0xCC2D54u, 0u, Method::Auto},
    {0xCC2AF0u, Category::IsValidImageCRC, "VMProtectIsValidImageCRC", 0xCC2D70u, 0u, Method::Auto},
    {0xCC2B00u, Category::DecryptStringA, "VMProtectDecryptStringA", 0xCC2D8Cu, 0u, Method::Auto},
    {0xCC2B10u, Category::DecryptStringW, "VMProtectDecryptStringW", 0xCC2DA4u, 0u, Method::Auto},
    {0xCC2B20u, Category::FreeString, "VMProtectFreeString", 0xCC2DBCu, 0u, Method::Auto},
    {0xCC2B30u, Category::SetSerialNumber, "VMProtectSetSerialNumber", 0xCC2DD0u, 0u, Method::Auto},
    {0xCC2B40u, Category::GetSerialNumberState, "VMProtectGetSerialNumberState", 0xCC2DECu, 0u, Method::Auto},
    {0xCC2B50u, Category::GetSerialNumberData, "VMProtectGetSerialNumberData", 0xCC2E0Cu, 0u, Method::Auto},
    {0xCC2B60u, Category::GetCurrentHWID, "VMProtectGetCurrentHWID", 0xCC2E2Cu, 0u, Method::Auto},
    {0xCC2B70u, Category::ActivateLicense, "VMProtectActivateLicense", 0xCC2E44u, 0u, Method::Auto},
    {0xCC2B80u, Category::DeactivateLicense, "VMProtectDeactivateLicense", 0xCC2E60u, 0u, Method::Auto},
    {0xCC2B90u, Category::GetOfflineActivationString, "VMProtectGetOfflineActivationString", 0xCC2E7Cu, 0u, Method::Auto},
    {0xCC2BA0u, Category::GetOfflineDeactivationString, "VMProtectGetOfflineDeactivationString", 0xCC2EA0u, 0u, Method::Auto},
};
const Record* record_at(std::size_t index) noexcept {
    if (index >= kRecordCount) return nullptr;
    return &kRecords[index];
}
const Record* find_by_name(std::string_view name) noexcept {
    for (const Record& record : kRecords) {
        if (record.name == name) return &record;
    }
    return nullptr;
}
const Record* find_by_record_rva(std::uint32_t rva) noexcept {
    for (const Record& record : kRecords) {
        if (record.record_rva == rva) return &record;
    }
    return nullptr;
}
OptionMapping option_mapping(const Record& record) noexcept {
    if (!has_compilation(record)) {
        return {kNoCompilation, 0u,
                "runtime/utility/licensing API; no .vmp Procedure entry"};
    }
    if (record.category == Category::WholeFunction) {
        if (is_lock_by_key(record)) {
            return {compilation_type(record), procedure_options(record),
                    "whole-function protection via symbol/MAP; method locked to serial (bit13)"};
        }
        return {compilation_type(record), procedure_options(record),
                "whole-function protection via symbol/MAP; method in CompilationType"};
    }
    if (is_lock_by_key(record)) {
        return {compilation_type(record), procedure_options(record),
                "code-part region, VMProtectBegin..VMProtectEnd; method locked to serial (bit13)"};
    }
    return {compilation_type(record), procedure_options(record),
            "code-part region, VMProtectBegin..VMProtectEnd; bit0 marks the marker"};
}
const char* category_name(Category category) noexcept {
    switch (category) {
        case Category::Begin:                        return "Begin";
        case Category::End:                          return "End";
        case Category::IsVirtualMachinePresent:      return "IsVirtualMachinePresent";
        case Category::IsDebuggerPresent:            return "IsDebuggerPresent";
        case Category::IsValidImageCRC:              return "IsValidImageCRC";
        case Category::DecryptStringA:               return "DecryptStringA";
        case Category::DecryptStringW:               return "DecryptStringW";
        case Category::FreeString:                   return "FreeString";
        case Category::ActivateLicense:              return "ActivateLicense";
        case Category::DeactivateLicense:            return "DeactivateLicense";
        case Category::GetOfflineActivationString:   return "GetOfflineActivationString";
        case Category::GetOfflineDeactivationString: return "GetOfflineDeactivationString";
        case Category::SetSerialNumber:              return "SetSerialNumber";
        case Category::GetSerialNumberState:         return "GetSerialNumberState";
        case Category::GetSerialNumberData:          return "GetSerialNumberData";
        case Category::GetCurrentHWID:               return "GetCurrentHWID";
        case Category::IsProtected:                  return "IsProtected";
        case Category::WholeFunction:                return "WholeFunction";
    }
    return "Unknown";
}
const char* method_name(Method method) noexcept {
    switch (method) {
        case Method::Virtualization: return "Virtualization";
        case Method::Mutation:       return "Mutation";
        case Method::Ultra:          return "Ultra";
        case Method::Auto:           return "Auto";
    }
    return "Unknown";
}
const char* sdk_declaration(const Record& record) noexcept {
    for (const Declaration& declaration : kDeclarations) {
        if (declaration.name == record.name) return declaration.text;
    }
    return "";
}
const char* compilation_type_name(int type) noexcept {
    if (type == kMethodAuto) return "Auto";
    if (type < 0 || (type & ~0x1Fu) != 0) return "Unknown";
    const int method = type & 0x0Fu;
    const bool locked = (type & kFlagLockByKey) != 0;
    if (method > 2) return "Unknown";
    if (locked) {
        switch (method) {
            case 0: return "VirtualizationLockByKey";
            case 1: return "MutationLockByKey";
            case 2: return "UltraLockByKey";
        }
    } else {
        switch (method) {
            case 0: return "Virtualization";
            case 1: return "Mutation";
            case 2: return "Ultra";
        }
    }
    return "Unknown";
}
}
