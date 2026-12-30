#ifndef R023_LANGUAGE_HPP
#define R023_LANGUAGE_HPP
#include <cstddef>
#include <cstdint>
#include <string>
namespace vmp312 {
inline constexpr std::size_t kMessageCount = 285;
inline constexpr std::size_t kLanguageCount = 5;
inline constexpr std::uint32_t kNoOffset = 0xFFFFFFFFu;
inline constexpr std::uint32_t kImageBaseRva = 0x7C0000u;   
inline constexpr std::uint32_t kKeyTableRva = 0xCC0A08u;    
enum class LangString : std::uint16_t {
    lsArchitecture = 0,
    lsAbout = 1,
    lsAction = 2,
    lsActivationServer = 3,
    lsActivationServerNotSpecified = 4,
    lsAdd = 5,
    lsAddFile = 6,
    lsAddFolder = 7,
    lsAddFunction = 8,
    lsAdditional = 9,
    lsAddLicense = 10,
    lsAddress = 11,
    lsAddressUsedByFunction = 12,
    lsAddWatermark = 13,
    lsAllFiles = 14,
    lsAssemblies = 15,
    lsAutoSaveProject = 16,
    lsBack = 17,
    lsBlocked = 18,
    lsBreakAddress = 19,
    lsBuildDate = 20,
    lsCalculator = 21,
    lsCancel = 22,
    lsCaseSensitive = 23,
    lsChanging = 24,
    lsClose = 25,
    lsCode = 26,
    lsContains = 27,
    lsComments = 28,
    lsCommandNotSupported = 29,
    lsComplexity = 30,
    lsCompilationLog = 31,
    lsCompilationType = 32,
    lsCompilationTypeHelp = 33,
    lsCompile = 34,
    lsCompiled = 35,
    lsCompiling = 36,
    lsConfirmation = 37,
    lsContents = 38,
    lsContinue = 39,
    lsCopy = 40,
    lsCount = 41,
    lsCPU = 42,
    lsCreateFileError = 43,
    lsCreateSegmentError = 44,
    lsCustomerName = 45,
    lsCustomerNameTooLong = 46,
    lsCut = 47,
    lsDate = 48,
    lsDecode = 49,
    lsDebugger = 50,
    lsDebuggerFound = 51,
    lsDebuggerHelp = 52,
    lsDebugMode = 53,
    lsDebugModeHelp = 54,
    lsDefault = 55,
    lsDelete = 56,
    lsDeleteFile = 57,
    lsDeleteFolder = 58,
    lsDeleteFunction = 59,
    lsDeleteLicense = 60,
    lsDeleteDefaultTemplate = 61,
    lsDeleteTemplate = 62,
    lsDeleteWatermark = 63,
    lsDeleting = 64,
    lsDemoVersion = 65,
    lsDetails = 66,
    lsDetection = 67,
    lsDirectories = 68,
    lsDump = 69,
    lsEdit = 70,
    lsEmail = 71,
    lsEmailTooLong = 72,
    lsError = 73,
    lsEthernet = 74,
    lsExamples = 75,
    lsExcludedFromProtection = 76,
    lsExcludedFromPacking = 77,
    lsExecutableFiles = 78,
    lsExecute = 79,
    lsExit = 80,
    lsExpirationDate = 81,
    lsExport = 82,
    lsExportKeyPair = 83,
    lsExports = 84,
    lsExternalAddress = 85,
    lsFile = 86,
    lsFileCanNotBePacked = 87,
    lsFileCorrupted = 88,
    lsFileHasIncorrectFormat = 89,
    lsFileHasNoCodeSegment = 90,
    lsFileHasUnknownFormat = 91,
    lsFileHasUnsupportedProcessor = 92,
    lsFileHasUnsupportedSubsystem = 93,
    lsFileName = 94,
    lsFileNameNotSpecified = 95,
    lsFileNotFound = 96,
    lsFiles = 97,
    lsFlags = 98,
    lsFormat = 99,
    lsForward = 100,
    lsFreeUpdatesPeriod = 101,
    lsFunction = 102,
    lsFunctionNotFound = 103,
    lsFunctions = 104,
    lsFunctionsForProtection = 105,
    lsFunctionsForProtectionNotSelected = 106,
    lsGenerate = 107,
    lsGoTo = 108,
    lsHardwareID = 109,
    lsHDD = 110,
    lsHelp = 111,
    lsHeader = 112,
    lsHomePage = 113,
    lsHost = 114,
    lsHWIDMismatched = 115,
    lsImport = 116,
    lsImportLicense = 117,
    lsImportLicenseFromSerialNumber = 118,
    lsImportLicensesError = 119,
    lsImportLicensesFromProjectFile = 120,
    lsImportLicensesResult = 121,
    lsImportProtection = 122,
    lsImportProtectionHelp = 123,
    lsImports = 124,
    lsImportSerialNumberError = 125,
    lsInformation = 126,
    lsInstallCOMServer = 127,
    lsInstances = 128,
    lsInvalidHWID = 129,
    lsInvalidParameterValue = 130,
    lsInvalidProductCode = 131,
    lsItems = 132,
    lsJumpToInternalAddress = 133,
    lsJumpToCommandPart = 134,
    lsKeyLength = 135,
    lsKeyPairAlgorithm = 136,
    lsKeyPairExportResult = 137,
    lsKeyPairExportTarget = 138,
    lsKeyPairHelp = 139,
    lsLanguage = 140,
    lsLicenses = 141,
    lsLicensingParameters = 142,
    lsLicensingParametersFile = 143,
    lsLicensingParametersHelp = 144,
    lsLicensingParametersNotInitialized = 145,
    lsLicensingSystemNotSupported = 146,
    lsLoadAtStart = 147,
    lsLoading = 148,
    lsLockToHWID = 149,
    lsLockToSerialNumber = 150,
    lsLockToSerialNumberHelp = 151,
    lsMAPFileHasIncorrectTimeStamp = 152,
    lsMarker = 153,
    lsMarkerExists = 154,
    lsMaxBuildDate = 155,
    lsMemoryProtection = 156,
    lsMemoryProtectionHelp = 157,
    lsMessages = 158,
    lsMinimalFunctionSize = 159,
    lsModule = 160,
    lsModuleNotSpecified = 161,
    lsModulus = 162,
    lsMutation = 163,
    lsName = 164,
    lsNext = 165,
    lsNewTemplate = 166,
    lsNo = 167,
    lsNone = 168,
    lsNotEnoughPlace = 169,
    lsOK = 170,
    lsOpen = 171,
    lsOpenFileError = 172,
    lsOpenModuleError = 173,
    lsOperationCanceledByUser = 174,
    lsOptionNotAvailable = 175,
    lsOptions = 176,
    lsOrderRef = 177,
    lsOutputFile = 178,
    lsOutputFileSize = 179,
    lsOverwriteTemplate = 180,
    lsPacking = 181,
    lsPackOutputFile = 182,
    lsPackOutputFileHelp = 183,
    lsParameters = 184,
    lsParametersForDelphi = 185,
    lsParametersForMSVC = 186,
    lsParametersForNET = 187,
    lsParametersForPHP = 188,
    lsPaste = 189,
    lsPasteSerialNumber = 190,
    lsPrevious = 191,
    lsPrivateExp = 192,
    lsProcess = 193,
    lsProcessNotSpecified = 194,
    lsProductCode = 195,
    lsProject = 196,
    lsProjectFile = 197,
    lsProjectFiles = 198,
    lsProtection = 199,
    lsPublicExp = 200,
    lsPurchaseLicense = 201,
    lsPurchaseSubscription = 202,
    lsQuickStart = 203,
    lsRawAddress = 204,
    lsRawSize = 205,
    lsRecentFiles = 206,
    lsRedo = 207,
    lsReferences = 208,
    lsRegisterCOMServer = 209,
    lsRegisteredTo = 210,
    lsRename = 211,
    lsResourceProtection = 212,
    lsResourceProtectionHelp = 213,
    lsResources = 214,
    lsRunningTimeLimit = 215,
    lsSave = 216,
    lsSaveFileError = 217,
    lsSaveLicensesAs = 218,
    lsSaveProject = 219,
    lsSaveProjectAs = 220,
    lsSaveTemplateAs = 221,
    lsSaving = 222,
    lsSavingStartupCode = 223,
    lsScript = 224,
    lsScriptFile = 225,
    lsSearch = 226,
    lsSearchInFile = 227,
    lsSearching = 228,
    lsSearchInModule = 229,
    lsSearchResult = 230,
    lsSearchResults = 231,
    lsSearchWrapped = 232,
    lsSegmentCanNotBePacked = 233,
    lsSegment = 234,
    lsSegments = 235,
    lsSerialNumber = 236,
    lsSerialNumberContents = 237,
    lsSerialNumberError = 238,
    lsSerialNumberRequired = 239,
    lsSerialNumberTooLong = 240,
    lsSettings = 241,
    lsSetup = 242,
    lsShadowStackCompatible = 243,
    lsShowProtectedFunctions = 244,
    lsSize = 245,
    lsStackTrace = 246,
    lsStackTraceDecoder = 247,
    lsStart = 248,
    lsString = 249,
    lsStripDebugInfo = 250,
    lsStripRelocations = 251,
    lsTemplates = 252,
    lsTools = 253,
    lsType = 254,
    lsUltra = 255,
    lsUndo = 256,
    lsUnknown = 257,
    lsUnregisteredVersion = 258,
    lsUsage = 259,
    lsUsageCount = 260,
    lsUseOtherProject = 261,
    lsUserData = 262,
    lsUserDataTooLong = 263,
    lsValue = 264,
    lsVersion = 265,
    lsVirtualMachine = 266,
    lsVirtualization = 267,
    lsVirtualizationTools = 268,
    lsVirtualizationToolsFound = 269,
    lsVirtualizationToolsHelp = 270,
    lsVMSegmentsHelp = 271,
    lsWarning = 272,
    lsWatchedFileChange = 273,
    lsWatermark = 274,
    lsWatermarkHelp = 275,
    lsWatermarkIsDisabled = 276,
    lsWatermarkIsUsed = 277,
    lsWatermarkNotFound = 278,
    lsWatermarks = 279,
    lsWelcome = 280,
    lsYes = 281,
    lsDark = 282,
    lsLight = 283,
    lsTheme = 284,
    lsCNT = kMessageCount
};
enum class LangId : std::size_t { en = 0, de = 1, fr = 2, ru = 3, zh = 4, CNT = kLanguageCount };
struct LangEvidence {
    std::uint32_t en_key, en_val;
    std::uint32_t de_key, de_val;
    std::uint32_t fr_key, fr_val;
    std::uint32_t ru_key, ru_val;
    std::uint32_t zh_key, zh_val;
    std::uint32_t img_key_rva;   
    std::uint32_t img_val_rva;   
    std::uint32_t img_keytab;   
};
struct LangMessage {
    LangString id;
    const char* key;                       
    const char* value[kLanguageCount];     
    LangEvidence evidence;
};
struct TranslatedFlag {
    const char* key;
    const char* value;
    std::uint32_t fr_offset;
};
struct LangFileInfo {
    LangId id;
    const char* code;
    const char* file_name;
    const char* encoding;
    std::uint32_t file_size;
    std::uint32_t main_count;
};
extern const LangMessage kMessages[kMessageCount];
extern const LangFileInfo kLangFiles[kLanguageCount];
extern const TranslatedFlag kFrenchTranslatedFlags[21];
extern const char* const kDefaultLanguage;
class LangStringList;
std::size_t apply_lng_bytes(LangStringList& out, const unsigned char* data, std::size_t size);
class LangStringList {
public:
    LangStringList();
    void use_defaults();
    std::string operator[](LangString id) const;
    std::string operator[](const char* key) const;
    const char* key(LangString id) const;
    const char* fallback(LangString id) const;
    LangString find_key(const std::string& key) const;
    bool load_file(LangId lang, const char* path);
    void set_override(LangString id, const std::string& value);
    LangId current() const { return current_; }
private:
    friend std::size_t apply_lng_bytes(LangStringList&, const unsigned char*, std::size_t);
    std::string values_[kMessageCount];
    LangId current_;
};
class LanguageManager {
public:
    LanguageManager();
    bool add_file(LangId id, const char* path);
    bool set_language(LangId id);
    bool set_language(const char* code);
    LangStringList& strings() { return strings_; }
    const LangStringList& strings() const { return strings_; }
private:
    const char* paths_[kLanguageCount];
    LangStringList strings_;
};
std::size_t verify_image_key_table(const unsigned char* image, std::size_t image_size);
struct CompletedCell { std::uint16_t idx; std::uint8_t lang; std::uint8_t kind; std::uint16_t len; std::uint32_t va; };
extern const CompletedCell kCompletedCells[5];
} 
#endif 
