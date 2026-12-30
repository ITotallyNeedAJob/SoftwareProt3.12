#include <string>
#ifndef VMP312_CORE_STRUCTS_H
#define VMP312_CORE_STRUCTS_H
#include <cstddef>
#include <cstdint>
namespace vmp312 {
struct MsString {
    unsigned char raw[24];
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(MsString) == 24, "MSVC x86 std::string");
#endif
struct MsVector {
    unsigned char raw[12];
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(MsVector) == 12, "MSVC x86 std::vector");
#endif
enum class ProjectOption : std::uint32_t {
    DebugMode                 = 0x00000002u,
    CryptValues               = 0x00000008u,
    IncludeWatermark          = 0x00000020u,
    RunnerCRC                 = 0x00000040u,
    EncryptRegs               = 0x00000080u,
    StripFixups               = 0x00008000u,
    Pack                      = 0x00000100u,
    ImportProtection          = 0x00000200u,
    CheckDebugger             = 0x00000400u,
    CheckVirtualMachine       = 0x00000800u,
    MemoryProtection          = 0x00001000u,
    ResourceProtection        = 0x00010000u,
    CheckKernelDebugger       = 0x00020000u,
    StripDebugInfo            = 0x00040000u,
    LoaderCRC                 = 0x10000000u,
    UnregisteredVersion       = 0x40000000u,
    EncryptBytecode           = 0x80000000u,
    VirtualFiles              = 0x08000000u,
    InternalMemoryProtection  = 0x04000000u,
    Loader                    = 0x02000000u,
    CheckKernelModeDebugger   = 0x00080000u,
    MaximumProtection         = 0x0007D9C8u,
    UserOptionsMask           = 0x00FFFFFFu
};
enum RuntimeMessage : std::uint32_t {
    MESSAGE_DEBUGGER_FOUND,
    MESSAGE_VIRTUAL_MACHINE_FOUND,
    MESSAGE_FILE_CORRUPTED,
    MESSAGE_SERIAL_NUMBER_REQUIRED,
    MESSAGE_HWID_MISMATCHED,
    MESSAGE_COUNT
};
enum class MessageType : std::uint32_t {
    Information, Warning, Error, Added, Changed, Deleted, Script
};
enum class OperandSize : std::uint8_t {
    Byte, Word, DWord, QWord, TByte, OWord, XMMWord, YMMWord, FWord,
    Default = 0xffu
};
enum class Algorithm : std::uint32_t { None = 0, RSA = 1 };
enum class SerialNumberFlags : std::uint32_t {
    HasUserName     = 0x0001u,
    HasEmail        = 0x0002u,
    HasExpDate      = 0x0004u,
    HasMaxBuildDate = 0x0008u,
    HasTimeLimit    = 0x0010u,
    HasHardwareId   = 0x0020u,
    HasUserData     = 0x0040u,
    Padding         = 0xFFFFu
};
enum class VmProtectProductId : std::uint32_t {
    NotSpecified = 0,
    LiteWinPersonal = 1, LiteWinCompany = 2,
    ProfWinPersonal = 3, ProfWinCompany = 4,
    UltmWinPersonal = 5, UltmWinCompany = 6,
    LiteOsxPersonal = 7, LiteOsxCompany = 8,
    ProfOsxPersonal = 9, ProfOsxCompany = 10,
    UltmOsxPersonal = 11, UltmOsxCompany = 12,
    WlmPersonal = 13, WlmCompany = 14,
    YearPersonal = 15, YearCompany = 16,
    SensWinPersonal = 17, SensWinCompany = 18,
    LiteLinPersonal = 19, LiteLinCompany = 20,
    ProfLinPersonal = 21, ProfLinCompany = 22,
    UltmLinPersonal = 23, UltmLinCompany = 24
};
enum class InternalFileAction : std::uint32_t {
    None, Load, Register, Install
};
struct VObject {
    void* vptr;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(VObject) == 4, "x86 vptr");
#endif
struct LicenseDate {
    std::uint16_t Year;
    std::uint8_t  Month;
    std::uint8_t  Day;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(LicenseDate) == 4, "LicenseDate");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicenseDate, Year) == 0x00, "LicenseDate.Year");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicenseDate, Month) == 0x02, "LicenseDate.Month");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicenseDate, Day) == 0x03, "LicenseDate.Day");
#endif
struct Core312 {
    void*     vptr;
    MsString  project_file_name;
    bool      modified;
    unsigned char reserved_01D[3];
    void*     input_file;
    MsString  input_file_name;
    std::uint32_t options;
    std::uint32_t vm_options;
    std::uint8_t  vm_version;
    std::uint8_t  vm_complexity;
    std::uint8_t  vm_instances;
    unsigned char reserved_047;
    MsString  vm_section_name;
    void*     template_manager;
    MsString  output_file_name;
    MsString  watermark_name;
    MsString  messages[5];
    void*     output_file;
    void*     log;
    void*     watermark;
    void*     watermark_manager;
    void*     script;
    void*     output_architecture;
    MsString  hwid;
    MsString  license_data_file_name;
    void*     licensing_manager;
    void*     file_manager;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(Core312) == 0x15C, "Core312 size");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, project_file_name) == 0x004, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, input_file) == 0x020, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, input_file_name) == 0x024, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, options) == 0x03C, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, vm_options) == 0x040, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, vm_version) == 0x044, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, vm_complexity) == 0x045, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, vm_instances) == 0x046, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, vm_section_name) == 0x048, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, template_manager) == 0x060, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, output_file_name) == 0x064, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, watermark_name) == 0x07C, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, messages) == 0x094, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, hwid) == 0x124, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, license_data_file_name) == 0x13C, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, licensing_manager) == 0x154, "Core312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(Core312, file_manager) == 0x158, "Core312");
#endif
struct ProjectTemplate312 {
    void*     vptr;
    void*     owner;
    bool      is_default;
    unsigned char reserved_009[3];
    std::uint32_t options;
    MsString  name;
    MsString  vm_section_name;
    MsString  messages[5];
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(ProjectTemplate312) == 0xB8, "ProjectTemplate312 size");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProjectTemplate312, options) == 0x0C, "ProjectTemplate312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProjectTemplate312, name) == 0x10, "ProjectTemplate312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProjectTemplate312, vm_section_name) == 0x28, "ProjectTemplate312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProjectTemplate312, messages) == 0x40, "ProjectTemplate312");
#endif
struct License312 {
    void*        vptr;
    void*        owner;
    LicenseDate  date;
    MsString     customer_name;
    MsString     customer_email;
    MsString     order_ref;
    MsString     comments;
    MsString     serial_number;
    bool         blocked;
    unsigned char reserved_085[3];
    void*        info;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(License312) == 0x8C, "License312 size");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(License312, date) == 0x08, "License312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(License312, customer_name) == 0x0C, "License312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(License312, customer_email) == 0x24, "License312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(License312, order_ref) == 0x3C, "License312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(License312, comments) == 0x54, "License312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(License312, serial_number) == 0x6C, "License312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(License312, blocked) == 0x84, "License312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(License312, info) == 0x88, "License312");
#endif
struct LicenseInfo312 {
    std::uint32_t Flags;
    MsString      CustomerName;
    MsString      CustomerEmail;
    LicenseDate   ExpireDate;
    MsString      HWID;
    std::uint8_t  RunningTimeLimit;
    unsigned char reserved_051[3];
    LicenseDate   MaxBuildDate;
    MsString      UserData;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(LicenseInfo312) == 0x70, "LicenseInfo312 size");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicenseInfo312, CustomerName) == 0x04, "LicenseInfo312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicenseInfo312, ExpireDate) == 0x34, "LicenseInfo312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicenseInfo312, RunningTimeLimit) == 0x50, "LicenseInfo312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicenseInfo312, UserData) == 0x58, "LicenseInfo312");
#endif
struct LicensingManager312 {
    void*        vptr;
    MsVector     licenses;
    void*        owner;
    MsString     file_name;
    std::uint32_t algorithm;
    std::uint16_t bits;
    unsigned char reserved_032[2];
    MsVector     public_exp;
    MsVector     private_exp;
    MsVector     modulus;
    MsVector     product_code;
    MsString     activation_server;
    std::uint32_t build_date;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(LicensingManager312) == 0x80, "LicensingManager312 size");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicensingManager312, licenses) == 0x04, "LicensingManager312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicensingManager312, algorithm) == 0x2C, "LicensingManager312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicensingManager312, bits) == 0x30, "LicensingManager312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicensingManager312, public_exp) == 0x34, "LicensingManager312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicensingManager312, private_exp) == 0x40, "LicensingManager312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicensingManager312, modulus) == 0x4C, "LicensingManager312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicensingManager312, product_code) == 0x58, "LicensingManager312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(LicensingManager312, activation_server) == 0x64, "LicensingManager312");
#endif
struct Watermark312 {
    void*        vptr;
    void*        owner;
    std::size_t  id;
    MsString     name;
    MsString     value;
    std::size_t  use_count;
    bool         enabled;
    unsigned char reserved_041[3];
    MsVector     dump;
    MsVector     mask;
    MsVector     pos;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(Watermark312) == 0x68, "Watermark312 (source-derived)");
#endif
struct FileFolder312 {
    void*        vptr;
    MsVector     subfolders;
    void*        owner;
    MsString     name;
    std::size_t  entry_offset;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(FileFolder312) == 0x30, "FileFolder312 (source-derived)");
#endif
struct FileFolderList312 {
    void*        vptr;
    MsVector     subfolders;
    void*        owner;
    MsString     name;
    std::size_t  entry_offset;
    void*        manager;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(FileFolderList312) == 0x34, "FileFolderList312 (source-derived)");
#endif
struct InternalFile312 {
    void*               vptr;
    void*               owner;
    MsString            name;
    MsString            file_name;
    InternalFileAction  action;
    void*               stream;
    std::size_t         entry_offset;
    void*               folder;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(InternalFile312) == 0x4C, "InternalFile312 (source-derived)");
#endif
struct FileManager312 {
    void*        vptr;
    MsVector     files;
    void*        owner;
    bool         need_compile;
    unsigned char reserved_015[3];
    void*        folder_list;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(FileManager312) == 0x1C, "FileManager312 (source-derived)");
#endif
struct ProcedureRecordOffsets312 {
    unsigned char opaque_000_037[0x38];
    std::uint32_t address_low;
    unsigned char opaque_03C_05F[0x24];
    std::uint32_t options_word;
    std::uint32_t compilation_options;
    unsigned char opaque_06C_073[8];
    std::uint8_t  index;
    unsigned char reserved_075;
    bool          internal_lock_to_key;
    bool          included_in_compilation;
    unsigned char opaque_078_07B[4];
    std::uint32_t parent;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProcedureRecordOffsets312, address_low) == 0x38, "ProcedureRecordOffsets312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProcedureRecordOffsets312, options_word) == 0x60, "ProcedureRecordOffsets312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProcedureRecordOffsets312, compilation_options) == 0x68, "ProcedureRecordOffsets312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProcedureRecordOffsets312, index) == 0x74, "ProcedureRecordOffsets312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProcedureRecordOffsets312, internal_lock_to_key) == 0x76, "ProcedureRecordOffsets312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProcedureRecordOffsets312, included_in_compilation) == 0x77, "ProcedureRecordOffsets312");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(ProcedureRecordOffsets312, parent) == 0x7C, "ProcedureRecordOffsets312");
#endif
#pragma pack(push, 1)
struct VmProtectDate {
    std::uint16_t wYear;
    std::uint8_t  bMonth;
    std::uint8_t  bDay;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(VmProtectDate) == 4, "VMProtectDate");
#endif
struct VmProtectSerialNumberData {
    std::int32_t     nState;
    std::uint16_t    wUserName[256];
    std::uint16_t    wEMail[256];
    VmProtectDate    dtExpire;
    VmProtectDate    dtMaxBuild;
    std::int32_t     bRunningTime;
    std::uint8_t     nUserDataLength;
    std::uint8_t     bUserData[255];
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(VmProtectSerialNumberData) == 1296, "VMProtectSerialNumberData");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(VmProtectSerialNumberData, wUserName) == 0x004, "serial");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(VmProtectSerialNumberData, wEMail) == 0x204, "serial");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(VmProtectSerialNumberData, dtExpire) == 0x404, "serial");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(VmProtectSerialNumberData, dtMaxBuild) == 0x408, "serial");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(VmProtectSerialNumberData, bRunningTime) == 0x40C, "serial");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(VmProtectSerialNumberData, nUserDataLength) == 0x410, "serial");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(VmProtectSerialNumberData, bUserData) == 0x411, "serial");
#endif
#pragma pack(pop)
enum class SerialStateFlag : std::uint32_t {
    Success = 0,
    Corrupted = 0x00000001u,
    Invalid = 0x00000002u,
    Blacklisted = 0x00000004u,
    DateExpired = 0x00000008u,
    RunningTimeOver = 0x00000010u,
    BadHwid = 0x00000020u,
    MaxBuildExpired = 0x00000040u
};
struct PeSectionHeader {
    char          Name[8];
    std::uint32_t VirtualSize;
    std::uint32_t VirtualAddress;
    std::uint32_t SizeOfRawData;
    std::uint32_t PointerToRawData;
    std::uint32_t PointerToRelocations;
    std::uint32_t PointerToLinenumbers;
    std::uint16_t NumberOfRelocations;
    std::uint16_t NumberOfLinenumbers;
    std::uint32_t Characteristics;
};
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(PeSectionHeader) == 40, "PE section header");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(PeSectionHeader, VirtualSize) == 0x08, "section");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(PeSectionHeader, VirtualAddress) == 0x0C, "section");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(PeSectionHeader, SizeOfRawData) == 0x10, "section");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(PeSectionHeader, PointerToRawData) == 0x14, "section");
#endif
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(offsetof(PeSectionHeader, Characteristics) == 0x24, "section");
#endif
struct MessageTable312 {
    static constexpr std::uint64_t pointer_table_rva = 0x1E06D08u;
    static constexpr std::uint64_t runtime_base      = 0x7C0000u;
    static constexpr std::uint64_t string_rva[MESSAGE_COUNT] = {
        0xA3A0A0u, 0xA3A178u, 0xA3A1F0u, 0xA3A2F0u, 0xA3A388u
    };
};
struct XmlFieldBinding {
    std::uint64_t tag_rva;
    const char*   tag;
    std::uint16_t core_offset;
};
static constexpr XmlFieldBinding kXmlBindings[] = {
    {0xCBEAC0u, "Document",                0xFFFFu},
    {0xCBEACCu, "Protection",              0xFFFFu},
    {0xCBead8u, "InputFileName",           0x024u},
    {0xCBEB28u, "Version",                 0xFFFFu},
    {0xCBEB30u, "Procedures",              0xFFFFu},
    {0xCBEB3Cu, "Procedure",               0xFFFFu},
    {0xCBEB48u, "Options",                 0x03Cu},
    {0xCBEB50u, "VMOptions",               0x040u},
    {0xCBEB5Cu, "CheckKernelDebugger",     0xFFFFu},
    {0xCBEB70u, "VMCodeSectionName",       0x048u},
    {0xCBEB84u, "VMVersion",               0x044u},
    {0xCBEB90u, "VMComplexity",            0x045u},
    {0xCBEBA0u, "VMInstances",             0x046u},
    {0xCBEBACu, "OutputFileName",          0x064u},
    {0xCBEBBCu, "WaterMarkName",           0x07Cu},
    {0xCBEBCCu, "HWID",                    0x124u},
    {0xCBEBD4u, "LicenseDataFileName",     0x13Cu},
    {0xCBEBE8u, "Messages",                0x094u},
    {0xCBEBF4u, "Message",                 0xFFFFu},
    {0xCBEC04u, "Architecture",            0xFFFFu},
    {0xCBEC14u, "Complexity",              0xFFFFu},
    {0xCBEC20u, "IncludedInCompilation",   0xFFFFu},
    {0xCBEC38u, "MapAddress",              0xFFFFu},
    {0xCBEC44u, "Address",                 0xFFFFu},
    {0xCBEC4Cu, "Index",                   0xFFFFu},
    {0xCBEC54u, "Objects",                 0xFFFFu},
    {0xCBEC6Cu, "Segment",                 0xFFFFu},
    {0xCBEC74u, "ExcludedFromPacking",     0xFFFFu},
    {0xCBEC88u, "ExcludedFromMemoryProtection", 0xFFFFu},
    {0xCBECBCu, "ExcludedFromProtection",  0xFFFFu},
    {0xCBEEB8u, "LicenseManager",          0x154u},
    {0xCBEEC8u, "Algorithm",               0x02Cu},
    {0xCBEED4u, "ProductCode",             0x058u},
    {0xCBEEE0u, "Bits",                    0x030u},
    {0xCBEEE8u, "PublicExp",               0x034u},
    {0xCBEEF4u, "PrivateExp",              0x040u},
    {0xCBEF00u, "Modulus",                 0x04Cu},
    {0xCBEF08u, "ActivationServer",        0x064u},
    {0xCBEF1Cu, "Date",                    0x008u},
    {0xCBEF24u, "CustomerName",            0x00Cu},
    {0xCBEF34u, "CustomerEmail",           0x024u},
    {0xCBEF44u, "OrderRef",                0x03Cu},
    {0xCBEF50u, "SerialNumber",            0x06Cu},
    {0xCBEF60u, "Blocked",                 0x084u},
    {0xCBEF68u, "Comments",                0x054u},
    {0xCBEFD8u, "Templates",               0x060u},
    {0xCBEFE4u, "Template",                0xFFFFu}
};
}
#endif
