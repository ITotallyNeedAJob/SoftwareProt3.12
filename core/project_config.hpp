#ifndef VMPCFG_PROJECT_CONFIG_HPP
#define VMPCFG_PROJECT_CONFIG_HPP
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>
namespace vmpcfg {
enum ProjectOption : std::uint32_t {
    cpDebugMode               = 0x00000002u,
    cpCryptValues             = 0x00000008u,
    cpIncludeWatermark        = 0x00000020u,
    cpRunnerCRC               = 0x00000040u,
    cpEncryptRegs             = 0x00000080u,
    cpStripFixups             = 0x00008000u,
    cpPack                    = 0x00000100u,
    cpImportProtection        = 0x00000200u,
    cpCheckDebugger           = 0x00000400u,
    cpCheckVirtualMachine     = 0x00000800u,
    cpMemoryProtection        = 0x00001000u,
    cpResourceProtection      = 0x00010000u,
    cpCheckKernelDebugger     = 0x00020000u,
    cpStripDebugInfo          = 0x00040000u,
    cpLoader                  = 0x02000000u,
    cpInternalMemoryProtection= 0x04000000u,
    cpVirtualFiles            = 0x08000000u,
    cpLoaderCRC               = 0x10000000u,
    cpUnregisteredVersion     = 0x40000000u,
    cpEncryptBytecode         = 0x80000000u,
    cpMaximumProtection       = cpCryptValues | cpRunnerCRC | cpEncryptRegs |
                                cpPack | cpImportProtection | cpMemoryProtection |
                                cpResourceProtection | cpStripDebugInfo,
    cpUserOptionsMask         = 0x00FFFFFFu
};
enum CompilationType : std::uint8_t {
    ctVirtualization          = 0,
    ctMutation                = 1,
    ctUltra                   = 2,
    ctVirtualizationLockByKey = 3,
    ctUltraLockByKey          = 4,
    ctNone                    = 0xFF
};
enum CompilationOption : std::uint32_t {
    coLockToKey               = 0x00002000u,
    coProcedureBit0           = 0x00000001u
};
enum InternalFileAction : std::uint8_t {
    faNone = 0, faLoad = 1, faRegister = 2, faInstall = 4
};
enum Algorithm : std::uint8_t { alNone = 0, alRSA = 1 };
enum SerialNumberFlags : std::uint32_t {
    HAS_USER_NAME      = 0x0001u,
    HAS_EMAIL          = 0x0002u,
    HAS_EXP_DATE       = 0x0004u,
    HAS_MAX_BUILD_DATE = 0x0008u,
    HAS_TIME_LIMIT     = 0x0010u,
    HAS_HARDWARE_ID    = 0x0020u,
    HAS_USER_DATA      = 0x0040u,
    SN_FLAGS_PADDING   = 0xFFFFu
};
enum VMProtectProductId : std::uint8_t {
    VPI_NOT_SPECIFIED = 0,
    VPI_LITE_WIN_PERSONAL = 1,  VPI_LITE_WIN_COMPANY = 2,
    VPI_PROF_WIN_PERSONAL = 3,  VPI_PROF_WIN_COMPANY = 4,
    VPI_ULTM_WIN_PERSONAL = 5,  VPI_ULTM_WIN_COMPANY = 6,
    VPI_LITE_OSX_PERSONAL = 7,  VPI_LITE_OSX_COMPANY = 8,
    VPI_PROF_OSX_PERSONAL = 9,  VPI_PROF_OSX_COMPANY = 10,
    VPI_ULTM_OSX_PERSONAL = 11, VPI_ULTM_OSX_COMPANY = 12,
    VPI_WLM_PERSONAL = 13,      VPI_WLM_COMPANY = 14,
    VPI_YEAR_PESONAL = 15,      VPI_YEAR_COMPANY = 16,
    VPI_SENS_WIN_PERSONAL = 17, VPI_SENS_WIN_COMPANY = 18,
    VPI_LITE_LIN_PERSONAL = 19, VPI_LITE_LIN_COMPANY = 20,
    VPI_PROF_LIN_PERSONAL = 21, VPI_PROF_LIN_COMPANY = 22,
    VPI_ULTM_LIN_PERSONAL = 23, VPI_ULTM_LIN_COMPANY = 24
};
enum MessageType : std::uint8_t {
    mtInformation, mtWarning, mtError, mtAdded, mtChanged, mtDeleted, mtScript
};
enum ImportOption : std::uint32_t {
    ioNone = 0x0000u, ioNoReturn = 0x0001u, ioHasDataReference = 0x0002u,
    ioNative = 0x0004u, ioHasCompilationType = 0x0008u, ioLockToKey = 0x0010u,
    ioFromRuntime = 0x0020u, ioNoReferences = 0x0040u, ioIsRelative = 0x0080u,
    ioHasDirectReference = 0x0100u, ioHasCallPrefix = 0x0200u
};
enum RuntimeOptions : std::uint32_t {
    roNone = 0u, roHWID = 0x0001u, roKey = 0x0002u, roResources = 0x0004u,
    roStrings = 0x0008u, roBundler = 0x0010u, roRegistry = 0x0020u,
    roActivation = 0x0040u, roMemoryProtection = 0x0080u
};
enum CompilerFunctionOption : std::uint32_t { coUsed = 1u, coNoReturn = 2u };
enum OperandSize : std::uint8_t {
    osByte, osWord, osDWord, osQWord, osTByte, osOWord, osXMMWord,
    osYMMWord, osFWord, osDefault = 0xFFu
};
namespace observed_bits {
constexpr std::uint32_t k0008 = 0x00000008u;
constexpr std::uint32_t k0040 = 0x00000040u;
constexpr std::uint32_t k0080 = 0x00000080u;
constexpr std::uint32_t k0100 = 0x00000100u;
constexpr std::uint32_t k0200 = 0x00000200u;
constexpr std::uint32_t k1000 = 0x00001000u;
constexpr std::uint32_t k8000 = 0x00008000u;
constexpr std::uint32_t k40000 = 0x00040000u;
constexpr std::uint32_t k80000 = 0x00080000u;
constexpr std::uint32_t kAll = k0008 | k0040 | k0080 | k0100 | k0200 |
                                k1000 | k8000 | k40000 | k80000;
}
namespace defaults {
constexpr std::uint32_t options = cpPack;
constexpr const char* vmCodeSectionName = ".vmp";
constexpr const char* xmlDeclaration =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>";
constexpr int compressionMode = 0;
constexpr int vmExecutorCount = 1;
constexpr int vmComplexity = 20;
constexpr int bits = 2048;
constexpr const char* algorithm = "RSA";
constexpr bool includedInCompilation = true;
}
using RawAttribute = std::pair<std::string, std::string>;
struct Folder {
    std::string name;
    std::optional<int> parent;
    std::optional<int> position;
};
struct Procedure {
    std::string mapAddress;
    std::string address;
    std::string architecture;
    bool includedInCompilation = false;
    std::uint32_t options = 0;
    int compilationType = static_cast<int>(ctVirtualization);
    std::optional<int> folder;
    std::optional<std::uint32_t> index;
    std::optional<std::uint32_t> breakOffset;
    std::vector<std::int64_t> extOffsets;
    bool hasIncludedInCompilation = false;
    bool hasCompilationType = false;
    std::vector<RawAttribute> extraAttrs;
};
struct Message {
    std::uint32_t id = 0;
    std::string text;
    bool hasText = false;
};
struct ObjectEntry {
    std::string type;
    std::string name;
    std::string architecture;
    bool excludedFromPacking = false;
    bool excludedFromMemoryProtection = false;
    bool excludedFromImportProtection = false;
};
struct ProtectionSettings {
    std::string inputFileName;
    std::uint32_t options = 0;
    bool checkKernelDebugger = false;
    bool packing = false;
    int compressionMode = 0;
    std::string vmCodeSectionName;
    int vmExecutorCount = 0;
    std::optional<int> vmComplexity;
    std::string licenseDataFileName;
    std::string outputFileName;
    std::string waterMarkName;
    std::string runParameters;
    std::optional<std::string> vmOptions;
    std::optional<std::string> hwid;
    std::optional<std::string> activationServer;
    std::vector<Folder> folders;
    std::vector<Message> messages;
    std::vector<Procedure> procedures;
    std::vector<ObjectEntry> objects;
    bool hasFolders = false;
    bool hasProcedures = false;
    bool hasMessages = false;
    bool hasObjects = false;
    bool hasCheckKernelDebugger = false;
    bool hasPacking = false;
    bool hasCompressionMode = false;
    bool hasVmCodeSectionName = false;
    bool hasVmExecutorCount = false;
    bool hasLicenseDataFileName = false;
    bool hasOutputFileName = false;
    bool hasWaterMarkName = false;
    bool hasRunParameters = false;
    std::vector<RawAttribute> extraAttrs;
};
struct LicenseEntry {
    std::string date;
    std::string customerName;
    std::string customerEmail;
    std::string orderRef;
    std::string serialNumber;
    bool blocked = false;
    std::string comments;
    bool hasOrderRef = false;
    bool hasBlocked = false;
    std::string blockedRaw;
    bool hasComments = false;
    std::vector<RawAttribute> extraAttrs;
};
struct LicenseManager {
    std::string elementName = "LicenseManager";
    std::string productCode;
    std::string licenseData;
    std::string algorithm;
    std::string publicExp;
    std::string privateExp;
    std::string modulus;
    std::string blackList;
    int bits = 0;
    std::vector<LicenseEntry> licenses;
    bool hasElement = false;
    bool populated = false;
    bool hasProductCode = false;
    bool hasLicenseData = false;
    bool hasAlgorithm = false;
    bool hasPublicExp = false;
    bool hasPrivateExp = false;
    bool hasModulus = false;
    bool hasBlackList = false;
    bool hasBits = false;
    std::vector<RawAttribute> extraAttrs;
};
struct DllEntry {
    std::string name;
    std::string fileName;
    InternalFileAction action = faNone;
    std::optional<int> folder;
};
struct DllBox {
    bool present = false;
    bool hasFolders = false;
    std::vector<Folder> folders;
    std::vector<DllEntry> dlls;
    bool includedInCompilation = true;
    bool hasIncludedInCompilation = false;
};
struct Script {
    bool present = false;
    bool includedInCompilation = true;
    bool hasIncludedInCompilation = false;
    bool hasCdata = false;
    std::string text;
    std::vector<RawAttribute> extraAttrs;
};
struct Watermark {
    std::size_t id = 0;
    std::string name;
    std::string value;
    std::size_t useCount = 0;
    bool enabled = true;
};
struct ProjectTemplate {
    std::string name;
    bool isDefault = false;
    std::uint32_t options = cpMaximumProtection;
    std::string vmSectionName;
    std::vector<Message> messages;
};
struct Project {
    std::string version;
    bool hasVersion = false;
    bool hasXmlDeclaration = true;
    std::string xmlDeclaration = defaults::xmlDeclaration;
    std::vector<RawAttribute> documentAttrs;
    ProtectionSettings protection;
    LicenseManager licenseManager;
    DllBox dllBox;
    Script script;
    std::vector<Watermark> watermarks;
    std::vector<ProjectTemplate> templates;
    std::string sourcePath;
    std::vector<RawAttribute> extraDocumentChildren;
};
struct IniProject {
    int version = 1;
    std::string inputFileName;
    std::uint32_t options = 0;
    bool checkKernelModeDebugger = false;
    std::string vmCodeSectionName;
    std::string outputFileName;
    std::string waterMarkName;
    std::vector<Folder> folders;
    struct IniProcedure {
        CompilationType compilationType = ctVirtualization;
        std::uint32_t options = 0;
        bool needCompile = false;
        std::optional<int> parentFolder;
        std::string mapAddress;
        std::uint64_t address = 0;
        std::uint32_t breakAddress = 0;
        std::vector<std::uint32_t> extAddresses;
    };
    std::vector<IniProcedure> procedures;
    struct IniDll { std::string name; std::string fileName; };
    std::vector<IniDll> dlls;
    std::string scriptFile;
};
struct ParseResult {
    bool ok = false;
    Project project;
    std::string errorCode;
    std::string errorDetail;
    int errorLine = 0;
};
struct IniParseResult {
    bool ok = false;
    IniProject project;
    std::string errorCode;
    std::string errorDetail;
};
struct ValidationIssue {
    std::string code;
    std::string detail;
};
struct DecodedOptions {
    std::uint32_t raw = 0;
    bool debugMode = false;
    bool cryptValues = false;
    bool includeWatermark = false;
    bool runnerCrc = false;
    bool encryptRegs = false;
    bool stripFixups = false;
    bool pack = false;
    bool importProtection = false;
    bool checkDebugger = false;
    bool checkVirtualMachine = false;
    bool memoryProtection = false;
    bool resourceProtection = false;
    bool checkKernelDebugger = false;
    bool stripDebugInfo = false;
    bool loader = false;
    bool internalMemoryProtection = false;
    bool virtualFiles = false;
    bool loaderCrc = false;
    bool unregisteredVersion = false;
    bool encryptBytecode = false;
    std::uint32_t unknownMask = 0;
    std::string vmSectionName;
    int vmInstances = 1;
    int vmComplexity = defaults::vmComplexity;
    bool checkKernelModeDebuggerAttr = false;
};
ParseResult parse_xml(const std::string& xml_bytes);
ParseResult parse_file(const std::string& path);
std::string serialize_xml(const Project& project);
bool serialize_file(const std::string& path, const Project& project,
                    std::string& error);
IniParseResult parse_ini(const std::string& text);
std::vector<ValidationIssue> validate(const Project& project);
DecodedOptions decode_options(std::uint32_t raw, const Project& project);
const char* project_option_name(std::uint32_t bit);
const char* compilation_type_name(int type);
std::string base64_encode(const std::vector<std::uint8_t>& bytes);
std::vector<std::uint8_t> base64_decode(const std::string& text);
std::string xml_encode(const std::string& text);
std::string xml_decode(const std::string& text);
bool parse_bool(const std::string& text);
int parse_int(const std::string& text);
std::uint32_t parse_u32(const std::string& text);
bool is_numeric_u32(const std::string& text);
std::string trim(const std::string& text);
}
#endif
