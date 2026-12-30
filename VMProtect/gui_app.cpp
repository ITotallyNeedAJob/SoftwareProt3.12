#include <string>
#include "gui_app.hpp"
#include <algorithm>
namespace r019gui {
const char* AppInfo::product()    { return "VMProtect Ultimate"; }
const char* AppInfo::version()    { return "3.12.0"; }
const char* AppInfo::build()      { return "2903"; }
const char* AppInfo::copyright()  { return "Copyright 2003-2026 VMProtect Software"; }
const char* AppInfo::homePage()   { return "http://www.vmpsoft.com"; }
const char* AppInfo::windowClass(){ return "Qt5QWindowIcon"; }
const char* AppInfo::demoTitle()  { return "VMProtect Ultimate [demo]"; }
const char* ThemeModel::registryKey() { return "Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"; }
const char* ThemeModel::registryValue() { return "AppsUseLightTheme"; }
const char* ThemeModel::stateKey() { return "isDark"; }
const char* ThemeModel::darkStyleSheet() { return ":/dark.qss"; }
const char* ThemeModel::lightStyleSheet() { return ":/light.qss"; }
const char* ThemeModel::darkResource() { return "dark.qss"; }
const char* ThemeModel::lightResource() { return "light.qss"; }
const char* ThemeModel::dwmApi() { return "dwmapi"; }
const char* ThemeModel::dwmSetWindowAttribute() { return "DwmSetWindowAttribute"; }
const char* ThemeModel::codeFont() { return "Consolas"; }
const char* ThemeModel::choiceName(ThemeChoice choice) {
    return choice == ThemeChoice::Dark ? "Dark" : "Light";
}
const char* ThemeModel::styleSheet(ThemeChoice choice) {
    return choice == ThemeChoice::Dark ? darkStyleSheet() : lightStyleSheet();
}
const char* ThemeModel::styleSheet(bool isDark) {
    return isDark ? darkStyleSheet() : lightStyleSheet();
}
ThemeChoice ThemeModel::fromRegistryValue(std::uint32_t appsUseLightTheme) {
    return appsUseLightTheme == 0u ? ThemeChoice::Dark : ThemeChoice::Light;
}
bool ThemeModel::isDarkFromRegistry(std::uint32_t appsUseLightTheme) {
    return appsUseLightTheme == 0u;
}
MessageTable::MessageTable() {
    entries_.push_back(MessageEntry{0, 0x00ED77D0u, "Architecture", 0x00ED77D0u, "Architecture"});
    entries_.push_back(MessageEntry{1, 0x00ED7E1Cu, "About", 0x00ED7E1Cu, "About"});
    entries_.push_back(MessageEntry{2, 0x00ED7E24u, "Action", 0x00ED7E24u, "Action"});
    entries_.push_back(MessageEntry{3, 0x00ED7B18u, "ActivationServer", 0x00ED7E30u, "Activation Server"});
    entries_.push_back(MessageEntry{4, 0x00EDAB90u, "ActivationServerNotSpecified", 0x00ED7E48u, "Activation server not specified"});
    entries_.push_back(MessageEntry{5, 0x00ED7E68u, "Add", 0x00ED7E68u, "Add"});
    entries_.push_back(MessageEntry{6, 0x00EDABB0u, "AddFile", 0x00ED7E70u, "Add File"});
    entries_.push_back(MessageEntry{7, 0x00EDABB8u, "AddFolder", 0x00ED7E80u, "Add Folder"});
    entries_.push_back(MessageEntry{8, 0x00EDABC8u, "AddFunction", 0x00ED7E90u, "Add Function"});
    entries_.push_back(MessageEntry{9, 0x00ED7EA0u, "Additional", 0x00ED7EA0u, "Additional"});
    entries_.push_back(MessageEntry{10, 0x00EDABD8u, "AddLicense", 0x00ED7EB0u, "Add License"});
    entries_.push_back(MessageEntry{11, 0x00ED7818u, "Address", 0x00ED7818u, "Address"});
    entries_.push_back(MessageEntry{12, 0x00EDABE8u, "AddressUsedByFunction", 0x00ED7EC0u, "Address is already used by function \"%s\""});
    entries_.push_back(MessageEntry{13, 0x00EDAC00u, "AddWatermark", 0x00ED7EF0u, "Add Watermark"});
    entries_.push_back(MessageEntry{14, 0x00EDAC10u, "AllFiles", 0x00ED7F00u, "All Files"});
    entries_.push_back(MessageEntry{15, 0x00ED7F10u, "Assemblies", 0x00ED7F10u, "Assemblies"});
    entries_.push_back(MessageEntry{16, 0x00EDAC20u, "AutoSaveProject", 0x00ED7F20u, "AutoSave Project After Compilation"});
    entries_.push_back(MessageEntry{17, 0x00ED7F44u, "Back", 0x00ED7F44u, "Back"});
    entries_.push_back(MessageEntry{18, 0x00ED7B78u, "Blocked", 0x00ED7B78u, "Blocked"});
    entries_.push_back(MessageEntry{19, 0x00EDAC30u, "BreakAddress", 0x00ED7F50u, "End of Function"});
    entries_.push_back(MessageEntry{20, 0x00EDAC40u, "BuildDate", 0x00ED7F60u, "Build Date (yyyy-mm-dd)"});
    entries_.push_back(MessageEntry{21, 0x00ED7F78u, "Calculator", 0x00ED7F78u, "Calculator"});
    entries_.push_back(MessageEntry{22, 0x00ED7F84u, "Cancel", 0x00ED7F84u, "Cancel"});
    entries_.push_back(MessageEntry{23, 0x00EDAC50u, "CaseSensitive", 0x00ED7F90u, "Case sensitive"});
    entries_.push_back(MessageEntry{24, 0x00ED7FA0u, "Changing", 0x00ED7FA0u, "Changing"});
    entries_.push_back(MessageEntry{25, 0x00ED7FACu, "Close", 0x00ED7FACu, "Close"});
    entries_.push_back(MessageEntry{26, 0x00ED7FB4u, "Code", 0x00ED7FB4u, "Code"});
    entries_.push_back(MessageEntry{27, 0x00ED7FC0u, "Contains", 0x00ED7FC0u, "Contains"});
    entries_.push_back(MessageEntry{28, 0x00ED7B80u, "Comments", 0x00ED7B80u, "Comments"});
    entries_.push_back(MessageEntry{29, 0x00EDAC60u, "CommandNotSupported", 0x00ED7FD0u, "Command not supported \"%s\""});
    entries_.push_back(MessageEntry{30, 0x00ED77E0u, "Complexity", 0x00ED77E0u, "Complexity"});
    entries_.push_back(MessageEntry{31, 0x00EDAC78u, "CompilationLog", 0x00ED7FF0u, "Compilation Log"});
    entries_.push_back(MessageEntry{32, 0x00ED7248u, "CompilationType", 0x00ED8000u, "Compilation Type"});
    entries_.push_back(MessageEntry{33, 0x00EDAC88u, "CompilationTypeHelp", 0x00ED8020u, "The correct choice of the protection method against analyzing and cracking each protected object (procedure, function, code fragment) will ensure the optimal proportion between the protection level and the execution performance."});
    entries_.push_back(MessageEntry{34, 0x00ED8108u, "Compile", 0x00ED8108u, "Compile"});
    entries_.push_back(MessageEntry{35, 0x00EDACA0u, "Compiled", 0x00ED8110u, "Compilation completed"});
    entries_.push_back(MessageEntry{36, 0x00ED8128u, "Compiling", 0x00ED8128u, "Compiling"});
    entries_.push_back(MessageEntry{37, 0x00ED8138u, "Confirmation", 0x00ED8138u, "Confirmation"});
    entries_.push_back(MessageEntry{38, 0x00ED8148u, "Contents", 0x00ED8148u, "Contents"});
    entries_.push_back(MessageEntry{39, 0x00ED8158u, "Continue", 0x00ED8158u, "Continue"});
    entries_.push_back(MessageEntry{40, 0x00ED8164u, "Copy", 0x00ED8164u, "Copy"});
    entries_.push_back(MessageEntry{41, 0x00ED78E4u, "Count", 0x00ED78E4u, "Count"});
    entries_.push_back(MessageEntry{42, 0x00ED816Cu, "CPU", 0x00ED816Cu, "CPU"});
    entries_.push_back(MessageEntry{43, 0x00EDACB0u, "CreateFileError", 0x00ED8170u, "Can not create file \"%s\""});
    entries_.push_back(MessageEntry{44, 0x00EDACC0u, "CreateSegmentError", 0x00ED8190u, "Not enough space for the new segment in the file header"});
    entries_.push_back(MessageEntry{45, 0x00ED7B38u, "CustomerName", 0x00ED81C8u, "Customer Name"});
    entries_.push_back(MessageEntry{46, 0x00EDACD8u, "CustomerNameTooLong", 0x00ED81D8u, "Customer name is too long"});
    entries_.push_back(MessageEntry{47, 0x00ED81F4u, "Cut", 0x00ED81F4u, "Cut"});
    entries_.push_back(MessageEntry{48, 0x00ED81F8u, "Dark", 0x00ED81F8u, "Dark"});
    entries_.push_back(MessageEntry{49, 0x00ED7B2Cu, "Date", 0x00ED7B2Cu, "Date"});
    entries_.push_back(MessageEntry{50, 0x00ED8200u, "Decode", 0x00ED8200u, "Decode"});
    entries_.push_back(MessageEntry{51, 0x00ED8208u, "Debugger", 0x00ED8208u, "Debugger"});
    entries_.push_back(MessageEntry{52, 0x00EDACF0u, "DebuggerFound", 0x00ED8218u, "Debugger Found"});
    entries_.push_back(MessageEntry{53, 0x00EDAD00u, "DebuggerHelp", 0x00ED8230u, "This option prevents the debugging of the protected file. There are 2 types of debuggers: user-mode (OllyDBG, WinDBG, etc) and kernel-mode (SoftICE, Syser, etc)."});
    entries_.push_back(MessageEntry{54, 0x00EDAD10u, "DebugMode", 0x00ED82D8u, "Debug Mode"});
    entries_.push_back(MessageEntry{55, 0x00EDAD20u, "DebugModeHelp", 0x00ED82F0u, "When the \"Debug Mode\" option is enabled, the INT 03 instruction will take the place of the original code. It is a regular breakpoint and a service instruction when the program is running in the debugger."});
    entries_.push_back(MessageEntry{56, 0x00ED83C0u, "Default", 0x00ED83C0u, "Default"});
    entries_.push_back(MessageEntry{57, 0x00C4F868u, "Delete", 0x00C4F868u, "Delete"});
    entries_.push_back(MessageEntry{58, 0x00EDAD30u, "DeleteFile", 0x00ED83C8u, "Delete file"});
    entries_.push_back(MessageEntry{59, 0x00EDAD40u, "DeleteFolder", 0x00ED83D8u, "Delete folder"});
    entries_.push_back(MessageEntry{60, 0x00EDAD50u, "DeleteFunction", 0x00ED83E8u, "Delete function"});
    entries_.push_back(MessageEntry{61, 0x00EDAD60u, "DeleteLicense", 0x00ED83F8u, "Delete license"});
    entries_.push_back(MessageEntry{62, 0x00EDAD70u, "DeleteDefaultTemplate", 0x00ED8410u, "Can't delete the default template. Do you want to reset it to default state?"});
    entries_.push_back(MessageEntry{63, 0x00EDAD88u, "DeleteTemplate", 0x00ED8460u, "Delete template"});
    entries_.push_back(MessageEntry{64, 0x00EDAD98u, "DeleteWatermark", 0x00ED8470u, "Delete watermark"});
    entries_.push_back(MessageEntry{65, 0x00ED8488u, "Deleting", 0x00ED8488u, "Deleting"});
    entries_.push_back(MessageEntry{66, 0x00EDADA8u, "DemoVersion", 0x00ED8498u, "Demo Version"});
    entries_.push_back(MessageEntry{67, 0x00ED84A8u, "Details", 0x00ED84A8u, "Details"});
    entries_.push_back(MessageEntry{68, 0x00ED84B0u, "Detection", 0x00ED84B0u, "Detection"});
    entries_.push_back(MessageEntry{69, 0x00ED84C0u, "Directories", 0x00ED84C0u, "Directories"});
    entries_.push_back(MessageEntry{70, 0x00ED84CCu, "Dump", 0x00ED84CCu, "Dump"});
    entries_.push_back(MessageEntry{71, 0x00ED84D4u, "Edit", 0x00ED84D4u, "Edit"});
    entries_.push_back(MessageEntry{72, 0x00ED84DCu, "Email", 0x00ED84DCu, "Email"});
    entries_.push_back(MessageEntry{73, 0x00EDADB8u, "EmailTooLong", 0x00ED84E8u, "E-mail too long (255 chars max)"});
    entries_.push_back(MessageEntry{74, 0x00ED8508u, "Error", 0x00ED8508u, "Error"});
    entries_.push_back(MessageEntry{75, 0x00ED8510u, "Ethernet", 0x00ED8510u, "Ethernet"});
    entries_.push_back(MessageEntry{76, 0x00ED8520u, "Examples", 0x00ED8520u, "Examples"});
    entries_.push_back(MessageEntry{77, 0x00ED7898u, "ExcludedFromProtection", 0x00ED8530u, "Excluded From Protection"});
    entries_.push_back(MessageEntry{78, 0x00ED7848u, "ExcludedFromPacking", 0x00ED8550u, "Excluded From Packing"});
    entries_.push_back(MessageEntry{79, 0x00EDADC8u, "ExecutableFiles", 0x00ED8568u, "Executable Files"});
    entries_.push_back(MessageEntry{80, 0x00ED8580u, "Execute", 0x00ED8580u, "Execute"});
    entries_.push_back(MessageEntry{81, 0x00ED8588u, "Exit", 0x00ED8588u, "Exit"});
    entries_.push_back(MessageEntry{82, 0x00EDADD8u, "ExpirationDate", 0x00ED8590u, "Expiration Date"});
    entries_.push_back(MessageEntry{83, 0x00ED85A0u, "Export", 0x00ED85A0u, "Export"});
    entries_.push_back(MessageEntry{84, 0x00EDADE8u, "ExportKeyPair", 0x00ED85A8u, "Export Key Pair"});
    entries_.push_back(MessageEntry{85, 0x00ED85B8u, "Exports", 0x00ED85B8u, "Exports"});
    entries_.push_back(MessageEntry{86, 0x00EDADF8u, "ExternalAddress", 0x00ED85C0u, "External Address"});
    entries_.push_back(MessageEntry{87, 0x00ED85D4u, "File", 0x00ED85D4u, "File"});
    entries_.push_back(MessageEntry{88, 0x00EDAE08u, "FileCanNotBePacked", 0x00ED85E0u, "File cannot be packed"});
    entries_.push_back(MessageEntry{89, 0x00EDAE20u, "FileCorrupted", 0x00ED85F8u, "File Corrupted"});
    entries_.push_back(MessageEntry{90, 0x00EDAE30u, "FileHasIncorrectFormat", 0x00ED8608u, "File \"%s\" has an incorrect %s format"});
    entries_.push_back(MessageEntry{91, 0x00EDAE48u, "FileHasNoCodeSegment", 0x00ED8630u, "File \"%s\" has no code segment"});
    entries_.push_back(MessageEntry{92, 0x00EDAE60u, "FileHasUnknownFormat", 0x00ED8650u, "File \"%s\" has an unknown format"});
    entries_.push_back(MessageEntry{93, 0x00EDAE78u, "FileHasUnsupportedProcessor", 0x00ED8670u, "File \"%s\" has an unsupported processor \"%s\""});
    entries_.push_back(MessageEntry{94, 0x00EDAE98u, "FileHasUnsupportedSubsystem", 0x00ED86A0u, "File \"%s\" has an unsupported subsystem"});
    entries_.push_back(MessageEntry{95, 0x00ED78C0u, "FileName", 0x00ED86C8u, "File Name"});
    entries_.push_back(MessageEntry{96, 0x00EDAEB8u, "FileNameNotSpecified", 0x00ED86D8u, "File Name is not specified"});
    entries_.push_back(MessageEntry{97, 0x00EDAED0u, "FileNotFound", 0x00ED86F8u, "File \"%s\" not found"});
    entries_.push_back(MessageEntry{98, 0x00ED870Cu, "Files", 0x00ED870Cu, "Files"});
    entries_.push_back(MessageEntry{99, 0x00ED8714u, "Flags", 0x00ED8714u, "Flags"});
    entries_.push_back(MessageEntry{100, 0x00ED871Cu, "Format", 0x00ED871Cu, "Format"});
    entries_.push_back(MessageEntry{101, 0x00ED8728u, "Forward", 0x00ED8728u, "Forward"});
    entries_.push_back(MessageEntry{102, 0x00EDAEE0u, "FreeUpdatesPeriod", 0x00ED8730u, "Free Updates Period"});
    entries_.push_back(MessageEntry{103, 0x00ED8748u, "Function", 0x00ED8748u, "Function"});
    entries_.push_back(MessageEntry{104, 0x00EDAEF8u, "FunctionNotFound", 0x00ED8758u, "Function \"%s\" not found"});
    entries_.push_back(MessageEntry{105, 0x00ED8770u, "Functions", 0x00ED8770u, "Functions"});
    entries_.push_back(MessageEntry{106, 0x00EDAF10u, "FunctionsForProtection", 0x00ED8780u, "Functions for Protection"});
    entries_.push_back(MessageEntry{107, 0x00EDAF28u, "FunctionsForProtectionNotSelected", 0x00ED87A0u, "Functions for protection not selected"});
    entries_.push_back(MessageEntry{108, 0x00ED87C8u, "Generate", 0x00ED87C8u, "Generate"});
    entries_.push_back(MessageEntry{109, 0x00EDAF4Cu, "GoTo", 0x00ED87D8u, "Go To Address"});
    entries_.push_back(MessageEntry{110, 0x00EDAF58u, "HardwareID", 0x00ED87E8u, "Hardware ID"});
    entries_.push_back(MessageEntry{111, 0x00ED87F4u, "HDD", 0x00ED87F4u, "HDD"});
    entries_.push_back(MessageEntry{112, 0x00ED87F8u, "Help", 0x00ED87F8u, "Help"});
    entries_.push_back(MessageEntry{113, 0x00ED8800u, "Header", 0x00ED8800u, "Header"});
    entries_.push_back(MessageEntry{114, 0x00EDAF68u, "HomePage", 0x00ED8808u, "Home Page"});
    entries_.push_back(MessageEntry{115, 0x00ED8814u, "Host", 0x00ED8814u, "Host"});
    entries_.push_back(MessageEntry{116, 0x00EDAF78u, "HWIDMismatched", 0x00ED8820u, "HWID Mismatched"});
    entries_.push_back(MessageEntry{117, 0x00ED788Cu, "Import", 0x00ED788Cu, "Import"});
    entries_.push_back(MessageEntry{118, 0x00EDAF88u, "ImportLicense", 0x00ED8830u, "Import License"});
    entries_.push_back(MessageEntry{119, 0x00EDAF98u, "ImportLicenseFromSerialNumber", 0x00ED8840u, "Import License from a Serial Number"});
    entries_.push_back(MessageEntry{120, 0x00EDAFB8u, "ImportLicensesError", 0x00ED8868u, "These licensing parameters don't match of the project"});
    entries_.push_back(MessageEntry{121, 0x00EDAFD0u, "ImportLicensesFromProjectFile", 0x00ED88A0u, "Import Licenses from a Project File"});
    entries_.push_back(MessageEntry{122, 0x00EDAFF0u, "ImportLicensesResult", 0x00ED88C8u, "Licenses imported: %d\nLicenses blocked: %d"});
    entries_.push_back(MessageEntry{123, 0x00EDB008u, "ImportProtection", 0x00ED88F8u, "Import Protection"});
    entries_.push_back(MessageEntry{124, 0x00EDB020u, "ImportProtectionHelp", 0x00ED8910u, "This option allows you to hide the list of APIs used by the protected program from the cracker."});
    entries_.push_back(MessageEntry{125, 0x00ED8970u, "Imports", 0x00ED8970u, "Imports"});
    entries_.push_back(MessageEntry{126, 0x00EDB038u, "ImportSerialNumberError", 0x00ED8978u, "This serial number doesn't match of the project"});
    entries_.push_back(MessageEntry{127, 0x00ED89A8u, "Information", 0x00ED89A8u, "Information"});
    entries_.push_back(MessageEntry{128, 0x00EDB050u, "InstallCOMServer", 0x00ED89B8u, "Install COM Server"});
    entries_.push_back(MessageEntry{129, 0x00ED89D0u, "Instances", 0x00ED89D0u, "Instances"});
    entries_.push_back(MessageEntry{130, 0x00EDB068u, "InvalidHWID", 0x00ED89E0u, "HWID has bad size"});
    entries_.push_back(MessageEntry{131, 0x00EDB078u, "InvalidParameterValue", 0x00ED89F8u, "Invalid value for parameter \"%s\""});
    entries_.push_back(MessageEntry{132, 0x00EDB090u, "InvalidProductCode", 0x00ED8A20u, "Product code has bad size"});
    entries_.push_back(MessageEntry{133, 0x00EDB0A4u, "Items", 0x00ED8A40u, "item(s)"});
    entries_.push_back(MessageEntry{134, 0x00EDB0B0u, "JumpToInternalAddress", 0x00ED8A48u, "Jump to the internal address: %.8llX"});
    entries_.push_back(MessageEntry{135, 0x00EDB0C8u, "JumpToCommandPart", 0x00ED8A70u, "Jump on a part of a command"});
    entries_.push_back(MessageEntry{136, 0x00EDB0E0u, "KeyLength", 0x00ED8A90u, "Key Length"});
    entries_.push_back(MessageEntry{137, 0x00EDB0F0u, "KeyPairAlgorithm", 0x00ED8AA0u, "Key Pair Algorithm"});
    entries_.push_back(MessageEntry{138, 0x00EDB108u, "KeyPairExportResult", 0x00ED8AB8u, "Results of export"});
    entries_.push_back(MessageEntry{139, 0x00EDB120u, "KeyPairExportTarget", 0x00ED8AD0u, "Export format"});
    entries_.push_back(MessageEntry{140, 0x00EDB138u, "KeyPairHelp", 0x00ED8AE0u, "In order to use the licensing system you need to generate a pair of keys. This pair will be used for serial number generation and checking."});
    entries_.push_back(MessageEntry{141, 0x00ED8B70u, "Language", 0x00ED8B70u, "Language"});
    entries_.push_back(MessageEntry{142, 0x00ED8B7Cu, "Light", 0x00ED8B7Cu, "Light"});
    entries_.push_back(MessageEntry{143, 0x00ED8B88u, "Licenses", 0x00ED8B88u, "Licenses"});
    entries_.push_back(MessageEntry{144, 0x00EDB148u, "LicensingParameters", 0x00ED8B98u, "Licensing Parameters"});
    entries_.push_back(MessageEntry{145, 0x00EDB160u, "LicensingParametersFile", 0x00ED8BB0u, "Licensing parameters file"});
    entries_.push_back(MessageEntry{146, 0x00EDB178u, "LicensingParametersHelp", 0x00ED8BD0u, "The software licensing system used to generation and validation of serial numbers. Various limitations are supported: date of expiration, running time limit, hardware lock, code encryption, limitation of free updates and much more."});
    entries_.push_back(MessageEntry{147, 0x00EDB190u, "LicensingParametersNotInitialized", 0x00ED8CB8u, "Licensing parameters are not initialized"});
    entries_.push_back(MessageEntry{148, 0x00EDB1B8u, "LicensingSystemNotSupported", 0x00ED8CE8u, "The licensing system not supported in this version"});
    entries_.push_back(MessageEntry{149, 0x00ED78D0u, "LoadAtStart", 0x00ED8D20u, "Load at Start"});
    entries_.push_back(MessageEntry{150, 0x00ED8D30u, "Loading", 0x00ED8D30u, "Loading"});
    entries_.push_back(MessageEntry{151, 0x00EDB1D8u, "LockToHWID", 0x00ED8D38u, "Lock To HWID"});
    entries_.push_back(MessageEntry{152, 0x00EDB1E8u, "LockToSerialNumber", 0x00ED8D48u, "Lock To Serial Number"});
    entries_.push_back(MessageEntry{153, 0x00EDB200u, "LockToSerialNumberHelp", 0x00ED8D60u, "When this option is enabled, virtualized code is encrypted and can be executed only if the serial number is provided."});
    entries_.push_back(MessageEntry{154, 0x00EDB218u, "MAPFileHasIncorrectTimeStamp", 0x00ED8DD8u, "File \"%s\" has an incorrect timestamp and cannot be loaded"});
    entries_.push_back(MessageEntry{155, 0x00ED8E14u, "Marker", 0x00ED8E14u, "Marker"});
    entries_.push_back(MessageEntry{156, 0x00EDB238u, "MarkerExists", 0x00ED8E20u, "Marker \"%s\" already exists"});
    entries_.push_back(MessageEntry{157, 0x00EDB248u, "MaxBuildDate", 0x00ED8E40u, "Max Build Date"});
    entries_.push_back(MessageEntry{158, 0x00EDB258u, "MemoryProtection", 0x00ED8E50u, "Memory Protection"});
    entries_.push_back(MessageEntry{159, 0x00EDB270u, "MemoryProtectionHelp", 0x00ED8E70u, "This option allows protection of the file on disk and image in memory from any changes."});
    entries_.push_back(MessageEntry{160, 0x00ED77B0u, "Messages", 0x00ED77B0u, "Messages"});
    entries_.push_back(MessageEntry{161, 0x00EDB288u, "MinimalFunctionSize", 0x00ED8EC8u, "The minimal size of function for compilation is 5 bytes"});
    entries_.push_back(MessageEntry{162, 0x00ED8F00u, "Module", 0x00ED8F00u, "Module"});
    entries_.push_back(MessageEntry{163, 0x00EDB2A0u, "ModuleNotSpecified", 0x00ED8F08u, "Module is not specified"});
    entries_.push_back(MessageEntry{164, 0x00ED7B10u, "Modulus", 0x00ED7B10u, "Modulus"});
    entries_.push_back(MessageEntry{165, 0x00ED8F20u, "Mutation", 0x00ED8F20u, "Mutation"});
    entries_.push_back(MessageEntry{166, 0x00ED7608u, "Name", 0x00ED7608u, "Name"});
    entries_.push_back(MessageEntry{167, 0x00ED8F2Cu, "Next", 0x00ED8F2Cu, "Next"});
    entries_.push_back(MessageEntry{168, 0x00EDB2B8u, "NewTemplate", 0x00ED8F38u, "New template"});
    entries_.push_back(MessageEntry{169, 0x00ED8F48u, "No", 0x00ED8F48u, "No"});
    entries_.push_back(MessageEntry{170, 0x00ED8F4Cu, "None", 0x00ED8F4Cu, "None"});
    entries_.push_back(MessageEntry{171, 0x00EDB2C8u, "NotEnoughPlace", 0x00ED8F58u, "Not enough place for creation a JMP command"});
    entries_.push_back(MessageEntry{172, 0x00ED8F84u, "OK", 0x00ED8F84u, "OK"});
    entries_.push_back(MessageEntry{173, 0x00ED8F88u, "Open", 0x00ED8F88u, "Open"});
    entries_.push_back(MessageEntry{174, 0x00EDB2D8u, "OpenFileError", 0x00ED8F90u, "Cannot open file \"%s\""});
    entries_.push_back(MessageEntry{175, 0x00EDB2E8u, "OpenModuleError", 0x00ED8FA8u, "Cannot open module \"%s\""});
    entries_.push_back(MessageEntry{176, 0x00EDB2F8u, "OperationCanceledByUser", 0x00ED8FC0u, "Operation canceled by user"});
    entries_.push_back(MessageEntry{177, 0x00EDB310u, "OptionNotAvailable", 0x00ED8FE0u, "Option \"%s\" is not available in the unregistered version"});
    entries_.push_back(MessageEntry{178, 0x00ED76F8u, "Options", 0x00ED76F8u, "Options"});
    entries_.push_back(MessageEntry{179, 0x00ED7B58u, "OrderRef", 0x00ED9020u, "Order #"});
    entries_.push_back(MessageEntry{180, 0x00EDB328u, "OutputFile", 0x00ED9028u, "Output File"});
    entries_.push_back(MessageEntry{181, 0x00EDB338u, "OutputFileSize", 0x00ED9038u, "Output file size is %d bytes (%d%%)"});
    entries_.push_back(MessageEntry{182, 0x00EDB348u, "OverwriteTemplate", 0x00ED9060u, "Overwrite existing template?"});
    entries_.push_back(MessageEntry{183, 0x00ED9080u, "Packing", 0x00ED9080u, "Packing"});
    entries_.push_back(MessageEntry{184, 0x00EDB360u, "PackOutputFile", 0x00ED9088u, "Pack the Output File"});
    entries_.push_back(MessageEntry{185, 0x00EDB370u, "PackOutputFileHelp", 0x00ED90A0u, "This option enables packing of the protected file, which makes it smaller."});
    entries_.push_back(MessageEntry{186, 0x00ED90F0u, "Parameters", 0x00ED90F0u, "Parameters"});
    entries_.push_back(MessageEntry{187, 0x00EDB388u, "ParametersForDelphi", 0x00ED9100u, "Parameters for KeyGen.dll (Pascal)"});
    entries_.push_back(MessageEntry{188, 0x00EDB3A0u, "ParametersForMSVC", 0x00ED9128u, "Parameters for KeyGen.dll (C/C++)"});
    entries_.push_back(MessageEntry{189, 0x00EDB3B8u, "ParametersForNET", 0x00ED9150u, "Parameters for KeyGen.Net/PayPro Global"});
    entries_.push_back(MessageEntry{190, 0x00EDB3D0u, "ParametersForPHP", 0x00ED9178u, "Parameters for keygen.php"});
    entries_.push_back(MessageEntry{191, 0x00ED9194u, "Paste", 0x00ED9194u, "Paste"});
    entries_.push_back(MessageEntry{192, 0x00EDB3E8u, "PasteSerialNumber", 0x00ED91A0u, "Enter serial number"});
    entries_.push_back(MessageEntry{193, 0x00EDB400u, "Previous", 0x00ED91B4u, "Prev"});
    entries_.push_back(MessageEntry{194, 0x00ED7B00u, "PrivateExp", 0x00ED91C0u, "Private Exp"});
    entries_.push_back(MessageEntry{195, 0x00ED91D0u, "Process", 0x00ED91D0u, "Process"});
    entries_.push_back(MessageEntry{196, 0x00EDB410u, "ProcessNotSpecified", 0x00ED91D8u, "Process is not specified"});
    entries_.push_back(MessageEntry{197, 0x00ED7AD8u, "ProductCode", 0x00ED91F8u, "Product Code"});
    entries_.push_back(MessageEntry{198, 0x00ED9208u, "Project", 0x00ED9208u, "Project"});
    entries_.push_back(MessageEntry{199, 0x00EDB428u, "ProjectFile", 0x00ED9210u, "Project File"});
    entries_.push_back(MessageEntry{200, 0x00EDB438u, "ProjectFiles", 0x00ED9220u, "Project Files"});
    entries_.push_back(MessageEntry{201, 0x00ED7668u, "Protection", 0x00ED7668u, "Protection"});
    entries_.push_back(MessageEntry{202, 0x00ED7AF0u, "PublicExp", 0x00ED9230u, "Public Exp"});
    entries_.push_back(MessageEntry{203, 0x00EDB448u, "PurchaseLicense", 0x00ED9240u, "Purchase a License"});
    entries_.push_back(MessageEntry{204, 0x00EDB458u, "PurchaseSubscription", 0x00ED9258u, "Purchase a Subscription"});
    entries_.push_back(MessageEntry{205, 0x00EDB470u, "QuickStart", 0x00ED9270u, "Quick Start"});
    entries_.push_back(MessageEntry{206, 0x00EDB480u, "RawAddress", 0x00ED9280u, "Raw Address"});
    entries_.push_back(MessageEntry{207, 0x00EDB490u, "RawSize", 0x00ED9290u, "Raw Size"});
    entries_.push_back(MessageEntry{208, 0x00EDB498u, "RecentFiles", 0x00ED92A0u, "Recent Files"});
    entries_.push_back(MessageEntry{209, 0x00ED92B0u, "Redo", 0x00ED92B0u, "Redo"});
    entries_.push_back(MessageEntry{210, 0x00ED92B8u, "References", 0x00ED92B8u, "References"});
    entries_.push_back(MessageEntry{211, 0x00EDB4A8u, "RegisterCOMServer", 0x00ED92C8u, "Register COM Server"});
    entries_.push_back(MessageEntry{212, 0x00EDB4C0u, "RegisteredTo", 0x00ED92E0u, "Registered to"});
    entries_.push_back(MessageEntry{213, 0x00ED92F0u, "Rename", 0x00ED92F0u, "Rename"});
    entries_.push_back(MessageEntry{214, 0x00EDB4D0u, "ResourceProtection", 0x00ED92F8u, "Resource Protection"});
    entries_.push_back(MessageEntry{215, 0x00EDB4E8u, "ResourceProtectionHelp", 0x00ED9310u, "This option allows to encrypt resources, except icons, manifest and some other system types."});
    entries_.push_back(MessageEntry{216, 0x00ED9370u, "Resources", 0x00ED9370u, "Resources"});
    entries_.push_back(MessageEntry{217, 0x00EDB500u, "RunningTimeLimit", 0x00ED9380u, "Running Time Limit"});
    entries_.push_back(MessageEntry{218, 0x00ED9394u, "Save", 0x00ED9394u, "Save"});
    entries_.push_back(MessageEntry{219, 0x00EDB518u, "SaveFileError", 0x00ED93A0u, "Can not save file \"%s\""});
    entries_.push_back(MessageEntry{220, 0x00EDB528u, "SaveLicensesAs", 0x00ED93B8u, "Save Licenses As"});
    entries_.push_back(MessageEntry{221, 0x00EDB538u, "SaveProject", 0x00ED93D0u, "Save Project"});
    entries_.push_back(MessageEntry{222, 0x00EDB548u, "SaveProjectAs", 0x00ED93E0u, "Save Project As"});
    entries_.push_back(MessageEntry{223, 0x00EDB558u, "SaveTemplateAs", 0x00ED93F0u, "Save Template As"});
    entries_.push_back(MessageEntry{224, 0x00ED9404u, "Saving", 0x00ED9404u, "Saving"});
    entries_.push_back(MessageEntry{225, 0x00EDB568u, "SavingStartupCode", 0x00ED9410u, "Saving startup code"});
    entries_.push_back(MessageEntry{226, 0x00ED78DCu, "Script", 0x00ED78DCu, "Script"});
    entries_.push_back(MessageEntry{227, 0x00EDB580u, "ScriptFile", 0x00ED9428u, "Script File"});
    entries_.push_back(MessageEntry{228, 0x00ED9434u, "Search", 0x00ED9434u, "Search"});
    entries_.push_back(MessageEntry{229, 0x00EDB590u, "SearchInFile", 0x00ED9440u, "Search in file"});
    entries_.push_back(MessageEntry{230, 0x00ED9450u, "Searching", 0x00ED9450u, "Searching"});
    entries_.push_back(MessageEntry{231, 0x00EDB5A0u, "SearchInModule", 0x00ED9460u, "Search in module"});
    entries_.push_back(MessageEntry{232, 0x00EDB5B0u, "SearchResult", 0x00ED9478u, "Search Result"});
    entries_.push_back(MessageEntry{233, 0x00EDB5C0u, "SearchResults", 0x00ED9488u, "Search results"});
    entries_.push_back(MessageEntry{234, 0x00EDB5D0u, "SearchWrapped", 0x00ED9498u, "Search wrapped"});
    entries_.push_back(MessageEntry{235, 0x00EDB5E0u, "SegmentCanNotBePacked", 0x00ED94A8u, "Segment \"%s\" cannot be packed"});
    entries_.push_back(MessageEntry{236, 0x00ED7840u, "Segment", 0x00ED7840u, "Segment"});
    entries_.push_back(MessageEntry{237, 0x00ED94C8u, "Segments", 0x00ED94C8u, "Segments"});
    entries_.push_back(MessageEntry{238, 0x00ED7B68u, "SerialNumber", 0x00ED94D8u, "Serial Number"});
    entries_.push_back(MessageEntry{239, 0x00EDB5F8u, "SerialNumberContents", 0x00ED94E8u, "Serial Number Contents"});
    entries_.push_back(MessageEntry{240, 0x00EDB610u, "SerialNumberError", 0x00ED9500u, "Can not create serial number"});
    entries_.push_back(MessageEntry{241, 0x00EDB628u, "SerialNumberRequired", 0x00ED9520u, "Serial Number Required"});
    entries_.push_back(MessageEntry{242, 0x00EDB640u, "SerialNumberTooLong", 0x00ED9538u, "Serial number is too long"});
    entries_.push_back(MessageEntry{243, 0x00ED9558u, "Settings", 0x00ED9558u, "Settings"});
    entries_.push_back(MessageEntry{244, 0x00ED9564u, "Setup", 0x00ED9564u, "Setup"});
    entries_.push_back(MessageEntry{245, 0x00EDB658u, "ShadowStackCompatible", 0x00ED9570u, "Shadow Stack Compatible"});
    entries_.push_back(MessageEntry{246, 0x00EDB670u, "ShowProtectedFunctions", 0x00ED9588u, "Show protected functions only"});
    entries_.push_back(MessageEntry{247, 0x00ED95A8u, "Size", 0x00ED95A8u, "Size"});
    entries_.push_back(MessageEntry{248, 0x00EDB688u, "StackTrace", 0x00ED95B0u, "Stack Trace"});
    entries_.push_back(MessageEntry{249, 0x00EDB698u, "StackTraceDecoder", 0x00ED95C0u, "Stack Trace Decoder for .NET"});
    entries_.push_back(MessageEntry{250, 0x00ED95E0u, "Start", 0x00ED95E0u, "Start"});
    entries_.push_back(MessageEntry{251, 0x00ED95E8u, "String", 0x00ED95E8u, "String"});
    entries_.push_back(MessageEntry{252, 0x00EDB6B0u, "StripDebugInfo", 0x00ED95F0u, "Strip Debug Information"});
    entries_.push_back(MessageEntry{253, 0x00EDB6C0u, "StripRelocations", 0x00ED9608u, "Strip Relocations (for EXE files only)"});
    entries_.push_back(MessageEntry{254, 0x00ED7C00u, "Templates", 0x00ED7C00u, "Templates"});
    entries_.push_back(MessageEntry{255, 0x00ED9630u, "Theme", 0x00ED9630u, "Theme"});
    entries_.push_back(MessageEntry{256, 0x00ED9638u, "Tools", 0x00ED9638u, "Tools"});
    entries_.push_back(MessageEntry{257, 0x00ED7838u, "Type", 0x00ED7838u, "Type"});
    entries_.push_back(MessageEntry{258, 0x00ED9640u, "Ultra", 0x00ED9640u, "Ultra"});
    entries_.push_back(MessageEntry{259, 0x00ED9648u, "Undo", 0x00ED9648u, "Undo"});
    entries_.push_back(MessageEntry{260, 0x00ED9650u, "Unknown", 0x00ED9650u, "Unknown"});
    entries_.push_back(MessageEntry{261, 0x00EDB6D8u, "UnregisteredVersion", 0x00ED9658u, "Unregistered Version"});
    entries_.push_back(MessageEntry{262, 0x00ED9670u, "Usage", 0x00ED9670u, "Usage"});
    entries_.push_back(MessageEntry{263, 0x00EDB6F0u, "UsageCount", 0x00ED9678u, "Usage Count"});
    entries_.push_back(MessageEntry{264, 0x00EDB700u, "UseOtherProject", 0x00ED9688u, "Use other project file"});
    entries_.push_back(MessageEntry{265, 0x00EDB710u, "UserData", 0x00ED96A0u, "User Data"});
    entries_.push_back(MessageEntry{266, 0x00EDB720u, "UserDataTooLong", 0x00ED96B0u, "User data is too long"});
    entries_.push_back(MessageEntry{267, 0x00ED96C8u, "Value", 0x00ED96C8u, "Value"});
    entries_.push_back(MessageEntry{268, 0x00ED76D0u, "Version", 0x00ED76D0u, "Version"});
    entries_.push_back(MessageEntry{269, 0x00EDB730u, "VirtualMachine", 0x00ED96D0u, "Virtual Machine"});
    entries_.push_back(MessageEntry{270, 0x00ED96E0u, "Virtualization", 0x00ED96E0u, "Virtualization"});
    entries_.push_back(MessageEntry{271, 0x00EDB740u, "VirtualizationTools", 0x00ED96F0u, "Virtualization Tools"});
    entries_.push_back(MessageEntry{272, 0x00EDB758u, "VirtualizationToolsFound", 0x00ED9708u, "Virtualization Tools Found"});
    entries_.push_back(MessageEntry{273, 0x00EDB778u, "VirtualizationToolsHelp", 0x00ED9730u, "This option prevents the protected file from being run in all kinds of virtual environments: VMware, Virtual PC, VirtualBox, Sandboxie."});
    entries_.push_back(MessageEntry{274, 0x00EDB790u, "VMSegmentsHelp", 0x00ED97C0u, "Additional segments will be added to the file during compilation. Data will be written to these segments (virtualized code, mutated code, VM interpreters, watermarks, etc)."});
    entries_.push_back(MessageEntry{275, 0x00ED9870u, "Warning", 0x00ED9870u, "Warning"});
    entries_.push_back(MessageEntry{276, 0x00EDB7A0u, "WatchedFileChange", 0x00ED9880u, "File \"%s\" has been modified by another program.\nDo you want to reload it?"});
    entries_.push_back(MessageEntry{277, 0x00ED7270u, "Watermark", 0x00ED7270u, "Watermark"});
    entries_.push_back(MessageEntry{278, 0x00EDB7B8u, "WatermarkHelp", 0x00ED98D0u, "Use the drop-down list to select the necessary watermark in order to include it in the protected file."});
    entries_.push_back(MessageEntry{279, 0x00EDB7C8u, "WatermarkIsDisabled", 0x00ED9938u, "Watermark \"%s\" is disabled for usage"});
    entries_.push_back(MessageEntry{280, 0x00EDB7E0u, "WatermarkIsUsed", 0x00ED9960u, "Watermark \"%s\" is used in protected files"});
    entries_.push_back(MessageEntry{281, 0x00EDB7F0u, "WatermarkNotFound", 0x00ED9990u, "Watermark \"%s\" not found"});
    entries_.push_back(MessageEntry{282, 0x00ED7260u, "Watermarks", 0x00ED7260u, "Watermarks"});
    entries_.push_back(MessageEntry{283, 0x00EDB808u, "Welcome", 0x00ED99B0u, "Welcome to"});
    entries_.push_back(MessageEntry{284, 0x00ED99BCu, "Yes", 0x00ED99BCu, "Yes"});
    for (const auto& e : entries_) by_name_.emplace(e.text, e.id);
}
const MessageTable& MessageTable::instance() {
    static const MessageTable table;
    return table;
}
bool MessageTable::contains(std::uint32_t id) const noexcept {
    return id < entries_.size() && entries_[id].id == id;
}
const std::string& MessageTable::text(std::uint32_t id) const {
    static const std::string empty;
    return contains(id) ? entries_[id].text : empty;
}
const std::string& MessageTable::value(std::uint32_t id) const {
    static const std::string empty;
    return contains(id) ? entries_[id].value : empty;
}
const MessageEntry& MessageTable::at(std::size_t index) const {
    return entries_.at(index);
}
std::uint32_t MessageTable::idByName(const std::string& name) const noexcept {
    auto it = by_name_.find(name);
    return it == by_name_.end() ? 0U : it->second;
}
bool MessageTable::findText(const std::string& value, std::uint32_t& id) const noexcept {
    auto it = by_name_.find(value);
    if (it == by_name_.end()) return false;
    id = it->second;
    return true;
}
const std::vector<UiString>& UiStrings::all() {
    static const std::vector<UiString> table = {
        {0xCBF040, "*.lng"},
        {0xCBF048, "Langs"},
        {0xCBF050, "About"},
        {0xCBF058, "Action"},
        {0xCBF060, "Activation Server"},
        {0xCBF074, "Activation server not specified"},
        {0xCBF098, "Add File"},
        {0xCBF0A4, "Add Folder"},
        {0xCBF0B0, "Add Function"},
        {0xCBF0C0, "Additional"},
        {0xCBF0CC, "Add License"},
        {0xCBF0D8, "Address is already used by function \"%s\""},
        {0xCBF104, "Add Watermark"},
        {0xCBF114, "All Files"},
        {0xCBF120, "Assemblies"},
        {0xCBF12C, "AutoSave Project After Compilation"},
        {0xCBF150, "Back"},
        {0xCBF158, "End of Function"},
        {0xCBF168, "Build Date (yyyy-mm-dd)"},
        {0xCBF180, "Calculator"},
        {0xCBF18C, "Cancel"},
        {0xCBF194, "Case sensitive"},
        {0xCBF1A4, "Changing"},
        {0xCBF1B0, "Close"},
        {0xCBF1B8, "Code"},
        {0xCBF1C0, "Contains"},
        {0xCBF1CC, "Command not supported \"%s\""},
        {0xCBF1E8, "Compilation Log"},
        {0xCBF1F8, "Compilation Type"},
        {0xCBF210, "The correct choice of the protection method against analyzing and cracking each protected object (procedure, function, code fragment) will ensure the optimal proportion between the protection level and the execution performance."},
        {0xCBF2F8, "Compile"},
        {0xCBF300, "Compilation completed"},
        {0xCBF318, "Compiling"},
        {0xCBF324, "Confirmation"},
        {0xCBF334, "Contents"},
        {0xCBF340, "Continue"},
        {0xCBF34C, "Copy"},
        {0xCBF358, "Can not create file \"%s\""},
        {0xCBF374, "Not enough space for the new segment in the file header"},
        {0xCBF3AC, "Customer Name"},
        {0xCBF3BC, "Customer name is too long"},
        {0xCBF3DC, "Decode"},
        {0xCBF3E4, "Debugger"},
        {0xCBF3F0, "Debugger Found"},
        {0xCBF400, "This option prevents the debugging of the protected file. There are 2 types of debuggers: user-mode (OllyDBG, WinDBG, etc) and kernel-mode (SoftICE, Syser, etc)."},
        {0xCBF4A4, "Debug Mode"},
        {0xCBF4B0, "When the \"Debug Mode\" option is enabled, the INT 03 instruction will take the place of the original code. It is a regular breakpoint and a service instruction when the program is running in the debugger."},
        {0xCBF57C, "Default"},
        {0xCBF584, "Delete file"},
        {0xCBF590, "Delete folder"},
        {0xCBF5A0, "Delete function"},
        {0xCBF5B0, "Delete license"},
        {0xCBF5C0, "Can't delete the default template. Do you want to reset it to default state?"},
        {0xCBF610, "Delete template"},
        {0xCBF620, "Delete watermark"},
        {0xCBF634, "Deleting"},
        {0xCBF640, "Demo Version"},
        {0xCBF650, "Details"},
        {0xCBF658, "Detection"},
        {0xCBF664, "Directories"},
        {0xCBF670, "Dump"},
        {0xCBF678, "Edit"},
        {0xCBF680, "Email"},
        {0xCBF688, "E-mail too long (255 chars max)"},
        {0xCBF6A8, "Error"},
        {0xCBF6B0, "Ethernet"},
        {0xCBF6BC, "Examples"},
        {0xCBF6C8, "Excluded From Protection"},
        {0xCBF6E4, "Excluded From Packing"},
        {0xCBF6FC, "Executable Files"},
        {0xCBF710, "Execute"},
        {0xCBF718, "Exit"},
        {0xCBF720, "Expiration Date"},
        {0xCBF730, "Export"},
        {0xCBF738, "Export Key Pair"},
        {0xCBF748, "Exports"},
        {0xCBF750, "External Address"},
        {0xCBF764, "File"},
        {0xCBF76C, "File cannot be packed"},
        {0xCBF784, "File Corrupted"},
        {0xCBF794, "File \"%s\" has an incorrect %s format"},
        {0xCBF7BC, "File \"%s\" has no code segment"},
        {0xCBF7DC, "File \"%s\" has an unknown format"},
        {0xCBF7FC, "File \"%s\" has an unsupported processor \"%s\""},
        {0xCBF828, "File \"%s\" has an unsupported subsystem"},
        {0xCBF850, "File Name"},
        {0xCBF85C, "File Name is not specified"},
        {0xCBF878, "File \"%s\" not found"},
        {0xCBF88C, "Files"},
        {0xCBF894, "Flags"},
        {0xCBF89C, "Format"},
        {0xCBF8A4, "Forward"},
        {0xCBF8AC, "Free Updates Period"},
        {0xCBF8C0, "Function"},
        {0xCBF8CC, "Function \"%s\" not found"},
        {0xCBF8E4, "Functions"},
        {0xCBF8F0, "Functions for Protection"},
        {0xCBF90C, "Functions for protection not selected"},
        {0xCBF934, "Generate"},
        {0xCBF940, "Go To Address"},
        {0xCBF950, "Hardware ID"},
        {0xCBF960, "Help"},
        {0xCBF968, "Header"},
        {0xCBF970, "Home Page"},
        {0xCBF97C, "Host"},
        {0xCBF984, "HWID Mismatched"},
        {0xCBF994, "Import License"},
        {0xCBF9A4, "Import License from a Serial Number"},
        {0xCBF9C8, "These licensing parameters don't match of the project"},
        {0xCBFA00, "Import Licenses from a Project File"},
        {0xCBFA24, "Licenses imported: %d"},
        {0xCBFA3A, "Licenses blocked: %d"},
        {0xCBFA50, "Import Protection"},
        {0xCBFA68, "This option allows you to hide the list of APIs used by the protected program from the cracker."},
        {0xCBFAC8, "Imports"},
        {0xCBFAD0, "This serial number doesn't match of the project"},
        {0xCBFB00, "Information"},
        {0xCBFB0C, "Install COM Server"},
        {0xCBFB20, "Instances"},
        {0xCBFB2C, "HWID has bad size"},
        {0xCBFB40, "Invalid value for parameter \"%s\""},
        {0xCBFB64, "Product code has bad size"},
        {0xCBFB80, "item(s)"},
        {0xCBFB88, "Jump to the internal address: %.8llX"},
        {0xCBFBB0, "Jump on a part of a command"},
        {0xCBFBCC, "Key Length"},
        {0xCBFBD8, "Key Pair Algorithm"},
        {0xCBFBEC, "Results of export"},
        {0xCBFC00, "Export format"},
        {0xCBFC10, "In order to use the licensing system you need to generate a pair of keys. This pair will be used for serial number generation and checking."},
        {0xCBFC9C, "Language"},
        {0xCBFCA8, "Licenses"},
        {0xCBFCB4, "Licensing Parameters"},
        {0xCBFCCC, "Licensing parameters file"},
        {0xCBFCE8, "The software licensing system used to generation and validation of serial numbers. Various limitations are supported: date of expiration, running time limit, hardware lock, code encryption, limitation of free updates and much more."},
        {0xCBFDD0, "Licensing parameters are not initialized"},
        {0xCBFDFC, "The licensing system not supported in this version"},
        {0xCBFE30, "Load at Start"},
        {0xCBFE40, "Loading"},
        {0xCBFE48, "Lock To HWID"},
        {0xCBFE58, "Lock To Serial Number"},
        {0xCBFE70, "When this option is enabled, virtualized code is encrypted and can be executed only if the serial number is provided."},
        {0xCBFEE8, "File \"%s\" has an incorrect timestamp and cannot be loaded"},
        {0xCBFF24, "Marker"},
        {0xCBFF2C, "Marker \"%s\" already exists"},
        {0xCBFF48, "Max Build Date"},
        {0xCBFF58, "Memory Protection"},
        {0xCBFF70, "This option allows protection of the file on disk and image in memory from any changes."},
        {0xCBFFC8, "The minimal size of function for compilation is 5 bytes"},
        {0xCC0000, "Module"},
        {0xCC0008, "Module is not specified"},
        {0xCC0020, "Mutation"},
        {0xCC002C, "Next"},
        {0xCC0034, "New template"},
        {0xCC0048, "None"},
        {0xCC0050, "Not enough place for creation a JMP command"},
        {0xCC0080, "Open"},
        {0xCC0088, "Cannot open file \"%s\""},
        {0xCC00A0, "Cannot open module \"%s\""},
        {0xCC00B8, "Operation canceled by user"},
        {0xCC00D4, "Option \"%s\" is not available in the unregistered version"},
        {0xCC0110, "Order #"},
        {0xCC0118, "Output File"},
        {0xCC0124, "Output file size is %d bytes (%d%%)"},
        {0xCC0148, "Overwrite existing template?"},
        {0xCC0168, "Packing"},
        {0xCC0170, "Pack the Output File"},
        {0xCC0188, "This option enables packing of the protected file, which makes it smaller."},
        {0xCC01D4, "Parameters"},
        {0xCC01E0, "Parameters for KeyGen.dll (Pascal)"},
        {0xCC0204, "Parameters for KeyGen.dll (C/C++)"},
        {0xCC0228, "Parameters for KeyGen.Net/PayPro Global"},
        {0xCC0250, "Parameters for keygen.php"},
        {0xCC026C, "Paste"},
        {0xCC0274, "Enter serial number"},
        {0xCC0288, "Prev"},
        {0xCC0290, "Private Exp"},
        {0xCC029C, "Process"},
        {0xCC02A4, "Process is not specified"},
        {0xCC02C0, "Product Code"},
        {0xCC02D0, "Project"},
        {0xCC02D8, "Project File"},
        {0xCC02E8, "Project Files"},
        {0xCC02F8, "Public Exp"},
        {0xCC0304, "Purchase a License"},
        {0xCC0318, "Purchase a Subscription"},
        {0xCC0330, "Quick Start"},
        {0xCC033C, "Raw Address"},
        {0xCC0348, "Raw Size"},
        {0xCC0354, "Recent Files"},
        {0xCC0364, "Redo"},
        {0xCC036C, "References"},
        {0xCC0378, "Register COM Server"},
        {0xCC038C, "Registered to"},
        {0xCC039C, "Rename"},
        {0xCC03A4, "Resource Protection"},
        {0xCC03B8, "This option allows to encrypt resources, except icons, manifest and some other system types."},
        {0xCC0418, "Resources"},
        {0xCC0424, "Running Time Limit"},
        {0xCC0438, "Save"},
        {0xCC0440, "Can not save file \"%s\""},
        {0xCC0458, "Save Licenses As"},
        {0xCC046C, "Save Project"},
        {0xCC047C, "Save Project As"},
        {0xCC048C, "Save Template As"},
        {0xCC04A0, "Saving"},
        {0xCC04A8, "Saving startup code"},
        {0xCC04BC, "Script File"},
        {0xCC04C8, "Search"},
        {0xCC04D0, "Search in file"},
        {0xCC04E0, "Searching"},
        {0xCC04EC, "Search in module"},
        {0xCC0500, "Search Result"},
        {0xCC0510, "Search results"},
        {0xCC0520, "Search wrapped"},
        {0xCC0530, "Segment \"%s\" cannot be packed"},
        {0xCC0550, "Segments"},
        {0xCC055C, "Serial Number"},
        {0xCC056C, "Serial Number Contents"},
        {0xCC0584, "Can not create serial number"},
        {0xCC05A4, "Serial Number Required"},
        {0xCC05BC, "Serial number is too long"},
        {0xCC05D8, "Settings"},
        {0xCC05E4, "Setup"},
        {0xCC05EC, "Shadow Stack Compatible"},
        {0xCC0604, "Show protected functions only"},
        {0xCC0624, "Size"},
        {0xCC062C, "Stack Trace"},
        {0xCC0638, "Stack Trace Decoder for .NET"},
        {0xCC0658, "Start"},
        {0xCC0660, "String"},
        {0xCC0668, "Strip Debug Information"},
        {0xCC0680, "Strip Relocations (for EXE files only)"},
        {0xCC06A8, "Tools"},
        {0xCC06B0, "Ultra"},
        {0xCC06B8, "Undo"},
        {0xCC06C0, "Unknown"},
        {0xCC06C8, "Unregistered Version"},
        {0xCC06E0, "Usage"},
        {0xCC06E8, "Usage Count"},
        {0xCC06F4, "Use other project file"},
        {0xCC070C, "User Data"},
        {0xCC0718, "User data is too long"},
        {0xCC0730, "Value"},
        {0xCC0738, "Virtual Machine"},
        {0xCC0748, "Virtualization"},
        {0xCC0758, "Virtualization Tools"},
        {0xCC0770, "Virtualization Tools Found"},
        {0xCC0790, "This option prevents the protected file from being run in all kinds of virtual environments: VMware, Virtual PC, VirtualBox, Sandboxie."},
        {0xCC0818, "Additional segments will be added to the file during compilation. Data will be written to these segments (virtualized code, mutated code, VM interpreters, watermarks, etc)."},
        {0xCC08C8, "Warning"},
        {0xCC08D0, "File \"%s\" has been modified by another program."},
        {0xCC0900, "Do you want to reload it?"},
        {0xCC0920, "Use the drop-down list to select the necessary watermark in order to include it in the protected file."},
        {0xCC0988, "Watermark \"%s\" is disabled for usage"},
        {0xCC09B0, "Watermark \"%s\" is used in protected files"},
        {0xCC09DC, "Watermark \"%s\" not found"},
        {0xCC09F8, "Welcome to"},
        {0xD13850, "qt_instdate=2012-12-20"},
        {0xD13870, "qt_prfxpath=e:/Qt/Qt5.6.0-64/5.6/Src/qtbase"},
        {0xC0BC10, "VMProtectAlgorithms g_Algorithm = ALGORITHM_RSA;"},
        {0xC0BC48, "size_t g_nBits = %1;"},
        {0xC0BC60, "byte g_vPrivate[%1] = {"},
        {0xC0BC78, "};"},
        {0xC0BC80, "byte g_vModulus[%1] = {"},
        {0xC0BC98, "byte g_vProductCode[%1] = {%2};"},
        {0xC0BCB8, "g_Algorithm: Longword = ALGORITHM_RSA;"},
        {0xC0BCE0, "g_nBits: Longword = %1;"},
        {0xC0BCF8, "g_vPrivate: array [0..%1] of Byte = ("},
        {0xC0BD20, ");"},
        {0xC0BD28, "g_vModulus: array [0..%1] of Byte = ("},
        {0xC0BD50, "g_vProductCode: array [0..%1] of Byte = (%2);"},
        {0xC0BD80, "<vmp-lm-product algorithm=\"RSA\" bits=\"%1\" exp=\"%2\" mod=\"%3\" product=\"%4\"/>"},
        {0xC0BDD0, "$exported_algorithm = \"RSA\";"},
        {0xC0BDF0, "$exported_bits = %1;"},
        {0xC0BE08, "$exported_private = \"%1\";"},
        {0xC0BE28, "$exported_modulus = \"%1\";"},
        {0xC0BE48, "$exported_product_code = \"%1\";"},
        {0xC095F0, "Copyright 2003-2026 VMProtect Software"},
        {0xC09618, "VMProtect Ultimate"},
        {0xED7AA4, "3.12.0"},
        {0xED7AAC, "2903"},
        {0xC08FA0, "A debugger has been found running in your system.\nPlease, unload it from memory and restart your program."},
        {0xC09080, "Sorry, this application cannot run under a Virtual Machine."},
        {0xC09100, "File corrupted! This program has been manipulated and maybe\nit's infected by a Virus or cracked. This file won't work anymore."},
        {0xC09200, "This code requires valid serial number to run.\nProgram will be terminated."},
        {0xC092A0, "This application cannot be executed on this computer."},
        {0xC0962C, "F1"},
        {0xC0B058, "F2"},
        {0xC0B0F8, "Del"},
        {0xC11E10, "Ctrl+O"},
        {0xC11EEC, "Ctrl+S"},
        {0xC12000, "Ctrl+W"},
        {0xC1290C, "Ins"},
        {0xC129A0, "Ctrl+G"},
        {0xC12CE0, "Ctrl+I"},
        {0xC12D80, "Ctrl+Shift+I"},
        {0xC134B8, "F9"},
        {0xC13598, "F5"},
        {0xC13740, "Ctrl+F"},
        {0xC094F8, "DwmSetWindowAttribute"},
        {0xC0E810, "Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"},
        {0xC0E890, "AppsUseLightTheme"},
        {0xC0E8B4, "isDark"},
        {0xC0E8D8, ":/dark.qss"},
        {0xC0E908, ":/light.qss"},
        {0xC0A180, "Symbol maps (*.map);;%1 (*.*)"},
        {0xC0AC08, " (%1)"},
        {0xC0BA18, "Consolas"},
        {0xC0CC50, "%1 (%2 + %3)"},
        {0xC0CF18, "Invalid address"},
        {0xC0E438, "%1:\n%2"},
        {0xC13DF0, "RSA"},
        {0xC14970, "%1 \"%2\"?"},
        {0xC14A30, "%1 (*.exe *.dll *.bpl *.ocx *.sys *.scr *.dylib *.so);;%2 (*.vmp);;%3 (*.*)"},
        {0xC14A80, "%1 (*.vmp);;%2 (*.*)"},
        {0xC14B40, "/VMProtect"},
        {0xC14B50, "/select,"},
        {0xC14B60, "explorer "},
        {0xC14B70, "%1%2 %3 %4"},
        {0xC14FC0, "%s%.8llX: "},
        {0xC14FCC, "Ln: %1"},
        {0xC14FD8, "Col: %2"},
        {0xC14FE0, "OVR"},
        {0xC14FE4, "INS"},
        {0xC14FE8, "The license data not found in the file \"%1\""},
        {0xC15018, "The licensing parameters are not found in the file \"%1\""},
        {0xC15050, "%1 (*.dll);;%2 (*.*)"},
        {0xC15068, "%1 (*.*)"},
        {0xC15074, ".."},
        {0xC156A0, "%1.\n%2 \"%3\"?"},
        {0xC156A4, "%2 \"%3\"?"},
        {0xC156B0, "open"},
        {0xC15770, "<html><style>br{mso-data-placement:same-cell;}</style><table>"},
        {0xC157B0, "</tr>"},
        {0xC157B8, "<tr>"},
        {0xC157C0, "<td>"},
        {0xC157C8, "</td>"},
        {0xC157D0, "</table></html>"},
        {0xC15840, "%1 <SPAN style='color: rgb(%2,%3,%4);'>%5</SPAN>"},
        {0xC15874, "%1 %2"},
        {0xC1587C, " %1"},
        {0xC19530, "Please provide meaningful name"},
        {0xC21240, "Readable"},
        {0xC21250, "Writable"},
        {0xC21260, "Executable"},
        {0xC2126C, "Shared"},
        {0xC21278, "Discardable"},
        {0xC21288, "NotPaged"},
        {0xC21580, "Compact"},
        {0xC21A50, "%1 (*.exe *.dll *.bpl *.ocx *.sys *.scr *.dylib *.so);;%2 (*.*)"},
        {0xC21B48, "User-mode"},
        {0xC21B58, "User-mode + Kernel-mode"},
        {0xC22528, "%1 (*.vmp);; %2 (*.*)"},
        {0xC226DC, "RSA %1"},
        {0xC496D0, "%1.\n%2?"},
        {0xC496EC, "[%1] "},
        {0xC4F5C4, "&Undo"},
        {0xC4F650, "&Redo"},
        {0xC4F6D8, "Cu&t"},
        {0xC4F758, "&Copy"},
        {0xC4F7E0, "&Paste"},
        {0xC4F868, "Delete"},
        {0xC4F8F8, "Select All"},
        {0xC4FD28, "<img src=\":/images/wrap.png\">&nbsp;"},
        {0xC4FD50, "QLineEdit{color: #ff3c08; background: #fff6f4;}"},
        {0xED76B8, "New markers and strings"},
        {0xEDB958, "Value can not be encoded"},
        {0xEDB978, "%Y-%m-%d %H:%M:%S"},
        {0xC09B78, "https://vmpsoft.com/order?products[1][id]=35518"},
        {0xC09BA8, "https://vmpsoft.com/order?products[1][id]=35531"},
        {0xC0E920, "https://vmpsoft.com/"},
        {0xC0E938, "vmprotect/user-manual"},
        {0xC12190, "http://www.vmpsoft.com"},
        {0xC14A98, "https://vmpsoft.com"},
        {0xC09A58, "bootTop"},
        {0xC09A80, "version"},
        {0xC09A88, "bootHSeparator"},
        {0xC09A98, "boot"},
        {0xC09AA0, "unregistered"},
        {0xC09B40, "copyright"},
        {0xC09BD8, "contact"},
        {0xC0A178, "header"},
        {0xC0A960, "gridEditor"},
        {0xC0A96C, "editor"},
        {0xC0B198, "grid"},
        {0xC0BE68, "#export"},
        {0xC0CF30, "#SearchFunction"},
        {0xC0CF40, "#AddFunction"},
        {0xC0D5F0, "#managing-licenses"},
        {0xC13C68, "project"},
        {0xC13DE8, "note"},
        {0xC14108, "desktop"},
        {0xC14428, "bootVSeparator"},
        {0xC14AB0, "#options-section"},
        {0xC14AC8, "#script-section"},
        {0xC14AD8, "#files-section"},
        {0xC14AE8, "#functions-for-protection-section"},
        {0xC14B10, "#functions-section"},
        {0xC14B28, "#details-section"},
        {0xC15C18, "messageBox"},
        {0xC474C8, "#tools-menu"},
        {0xC496F8, "#watermark-setup"},
        {0xC49710, "#searching-for-watermarks"},
        {0xC4FD88, "tooltip"},
        {0xC4FD90, "accordion"},
        {0xC4FD9C, "first"},
    };
    return table;
}
bool UiStrings::contains(const std::string& value) noexcept {
    const auto& t = all();
    return std::any_of(t.begin(), t.end(), [&](const UiString& u) { return u.text == value; });
}
std::uint32_t UiStrings::rvaOf(const std::string& value) noexcept {
    const auto& t = all();
    for (const auto& u : t) if (u.text == value) return u.rva;
    return 0;
}
namespace {
const std::uint8_t kBuiltinIcon[] = {
    0x89,0x50,0x4E,0x47,0x0D,0x0A,0x1A,0x0A,0x00,0x00,0x00,0x0D,0x49,0x48,0x44,0x52,
    0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x01,0x08,0x06,0x00,0x00,0x00,0x1F,0x15,0xC4,
    0x89,0x00,0x00,0x00,0x0D,0x49,0x44,0x41,0x54,0x08,0xD7,0x63,0xF8,0xCF,0xC0,0xF0,
    0x1F,0x00,0x05,0x00,0x01,0xFF,0x9E,0x3C,0x6D,0x00,0x00,0x00,0x00,0x49,0x45,0x4E,
    0x44,0xAE,0x42,0x60,0x82
};
}
const std::uint8_t* builtin_icon(std::size_t* size) {
    if (size) *size = sizeof(kBuiltinIcon);
    return kBuiltinIcon;
}
const std::vector<Resource>& Resources::all() {
    static const std::vector<Resource> table = {
        {0xC456E7, "builtin/light.qss"},
        {0xC456FF, "builtin/dark.qss"},
        {0xC45727, "builtin/images/menu_arrow_hover.png"},
        {0xC45755, "builtin/images/menu_arrow.png"},
        {0xC45777, "builtin/images/next.png"},
        {0xC4578D, "builtin/images/project_checked.png"},
        {0xC457B9, "builtin/images/boot_help.png"},
        {0xC457D9, "builtin/images/goto_disabled.png"},
        {0xC45801, "builtin/images/help_icon.png"},
        {0xC45821, "builtin/images/item_load_command.png"},
        {0xC45851, "builtin/images/forward_disabled.png"},
        {0xC4587F, "builtin/images/copy_hover.png"},
        {0xC458A1, "builtin/images/paste.png"},
        {0xC458B9, "builtin/images/file_open.png"},
        {0xC458D9, "builtin/images/up_down_disabled.png"},
        {0xC45907, "builtin/images/item_m.png"},
        {0xC45921, "builtin/images/logo.png"},
        {0xC45937, "builtin/images/browse.png"},
        {0xC45951, "builtin/images/cancel_hover.png"},
        {0xC45977, "builtin/images/item_v.png"},
        {0xC45991, "builtin/images/check_off_hover.png"},
        {0xC459BD, "builtin/images/item_code.png"},
        {0xC459DB, "builtin/images/gbullet_key.png"},
        {0xC459FF, "builtin/images/branch_closed.png"},
        {0xC45A27, "builtin/images/star.png"},
        {0xC45A3D, "builtin/images/scroll_down_hover.png"},
        {0xC45A6D, "builtin/images/gear.png"},
        {0xC45A83, "builtin/images/disk.png"},
        {0xC45A99, "builtin/images/disk_disabled.png"},
        {0xC45ABF, "builtin/images/gsearch_gray.png"},
        {0xC45AE5, "builtin/images/back.png"},
        {0xC45AFB, "builtin/images/execute_disabled.png"},
        {0xC45B29, "builtin/images/project_hover.png"},
        {0xC45B51, "builtin/images/forward_hover.png"},
        {0xC45B79, "builtin/images/back_disabled.png"},
        {0xC45BA1, "builtin/images/bullet_import.png"},
        {0xC45BC7, "builtin/images/gdisabled.png"},
        {0xC45BE7, "builtin/images/previous.png"},
        {0xC45C05, "builtin/images/compile_disabled.png"},
        {0xC45C31, "builtin/images/gopen_disabled.png"},
        {0xC45C5B, "builtin/images/goto.png"},
        {0xC45C71, "builtin/images/item_export.png"},
        {0xC45C95, "builtin/images/scroll_down.png"},
        {0xC45CB9, "builtin/images/add.png"},
        {0xC45CCD, "builtin/images/functions_hover.png"},
        {0xC45CF9, "builtin/images/disk_hover.png"},
        {0xC45D1B, "builtin/images/import.png"},
        {0xC45D35, "builtin/images/link.png"},
        {0xC45D4B, "builtin/images/back_hover.png"},
        {0xC45D6D, "builtin/images/code.png"},
        {0xC45D83, "builtin/images/radiobutton_checked.png"},
        {0xC45DB7, "builtin/images/cancel.png"},
        {0xC45DCF, "builtin/images/gcheckbox.png"},
        {0xC45DEF, "builtin/images/execute.png"},
        {0xC45E0B, "builtin/images/item_u.png"},
        {0xC45E25, "builtin/images/branch_open.png"},
        {0xC45E49, "builtin/images/copy_disabled.png"},
        {0xC45E6F, "builtin/images/gstar_gray.png"},
        {0xC45E91, "builtin/images/boot_examples.png"},
        {0xC45EB7, "builtin/images/gscript.png"},
        {0xC45ED3, "builtin/images/details_hover.png"},
        {0xC45EFB, "builtin/images/compile.png"},
        {0xC45F17, "builtin/images/project.png"},
        {0xC45F33, "builtin/images/key_gray.png"},
        {0xC45F51, "builtin/images/check_off.png"},
        {0xC45F71, "builtin/images/help_gray.png"},
        {0xC45F91, "builtin/images/bullet_warning.png"},
        {0xC45FBB, "builtin/images/cut_hover.png"},
        {0xC45FDB, "builtin/images/bullet_delete.png"},
        {0xC46001, "builtin/images/gup_arrow.png"},
        {0xC46021, "builtin/images/warning.png"},
        {0xC4603D, "builtin/images/scroll_right.png"},
        {0xC46063, "builtin/images/execute_hover.png"},
        {0xC4608B, "builtin/images/goto_hover.png"},
        {0xC460AD, "builtin/images/folder.png"},
        {0xC460C5, "builtin/images/gfile_open_hover.png"},
        {0xC460F3, "builtin/images/cancel_gray.png"},
        {0xC46117, "builtin/images/open.png"},
        {0xC4612D, "builtin/images/functions.png"},
        {0xC4614D, "builtin/images/delete.png"},
        {0xC46167, "builtin/images/item.png"},
        {0xC4617D, "builtin/images/folder_close.png"},
        {0xC461A3, "builtin/images/open_hover.png"},
        {0xC461C5, "builtin/images/copy.png"},
        {0xC461DB, "builtin/images/forward.png"},
        {0xC461F7, "builtin/images/down_arrow.png"},
        {0xC46219, "builtin/images/add_disabled.png"},
        {0xC4623F, "builtin/images/dump.png"},
        {0xC46253, "builtin/images/gscroll_left_hover.png"},
        {0xC46285, "builtin/images/functions_checked.png"},
        {0xC462B5, "builtin/images/key.png"},
        {0xC462C9, "builtin/images/scroll_right_hover.png"},
        {0xC462FB, "builtin/images/ref" "erence" ".png"},
        {0xC4631B, "builtin/images/radiobutton.png"},
        {0xC4633F, "builtin/images/paste_hover.png"},
        {0xC46363, "builtin/images/scroll_left.png"},
        {0xC46387, "builtin/images/search.png"},
        {0xC463A1, "builtin/images/item_key.png"},
        {0xC463BF, "builtin/images/lightning.png"},
        {0xC463DF, "builtin/images/up_arrow_disabled.png"},
        {0xC4640D, "builtin/images/gcheck_on.png"},
        {0xC4642D, "builtin/images/database.png"},
        {0xC4644B, "builtin/images/processor.png"},
        {0xC46469, "builtin/images/gerror.png"},
        {0xC46481, "builtin/images/gscroll_up.png"},
        {0xC464A3, "builtin/images/checkbox_checked.png"},
        {0xC464D1, "builtin/images/tool.png"},
        {0xC464E7, "builtin/images/cut.png"},
        {0xC464FB, "builtin/images/add_gray.png"},
        {0xC46519, "builtin/images/down_arrow_disabled.png"},
        {0xC4654D, "builtin/images/boot_open.png"},
        {0xC4656D, "builtin/images/item_file.png"},
        {0xC4658D, "builtin/images/box.png"},
        {0xC465A1, "builtin/images/check_on_hover.png"},
        {0xC465CB, "builtin/images/menu_arrow_disabled.png"},
        {0xC465FF, "builtin/images/item_property.png"},
        {0xC46627, "builtin/images/scroll_up_hover.png"},
        {0xC46653, "builtin/images/export.png"},
        {0xC4666D, "builtin/images/details.png"},
        {0xC46689, "builtin/images/item_import.png"},
        {0xC466AD, "builtin/images/details_checked.png"},
        {0xC466D7, "builtin/images/gcalc.png"},
        {0xC466EF, "builtin/images/add_hover.png"},
        {0xC4670F, "builtin/images/item_resource.png"},
        {0xC46737, "builtin/images/paste_disabled.png"},
        {0xC46761, "builtin/images/up_down.png"},
        {0xC4677D, "builtin/images/cut_disabled.png"},
        {0xC467A3, "builtin/images/information.png"},
        {0xC467C7, "builtin/images/compile_hover.png"},
        {0xC45715, "builtin/images/"},
    };
    return table;
}
bool Resources::exists(const std::string& path) noexcept {
    const std::string key = path.rfind(":/", 0) == 0 ? "builtin/" + path.substr(2) : (path == "/images" ? "builtin/images/" : path);
    const auto& t = all();
    return std::any_of(t.begin(), t.end(), [&](const Resource& r) { return r.path == key; });
}
std::uint32_t Resources::rvaOf(const std::string& path) noexcept {
    const std::string key = path.rfind(":/", 0) == 0 ? "builtin/" + path.substr(2) : (path == "/images" ? "builtin/images/" : path);
    const auto& t = all();
    for (const auto& r : t) if (r.path == key) return r.rva;
    return 0u;
}
const std::vector<Menu>& MenuBar::menus() {
    static const std::vector<Menu> table = {
        {"File", {
            {"open", "Open...", "Ctrl+O", "builtin/images/open.png"},
            {"save", "Save Project", "Ctrl+S", "builtin/images/disk.png"},
            {"saveAs", "Save Project As...", "", ""},
            {"saveLicenses", "Save Licenses As...", "", ""},
            {"closeFile", "Close", "Ctrl+W", ""},
            {"openRecentFile", "Recent Files", "", ""},
            {"exit", "Exit", "", ""},
        }},
        {"Edit", {
            {"undo", "Undo", "", ""},
            {"redo", "Redo", "", ""},
            {"cut", "Cut", "", "builtin/images/cut.png"},
            {"copy", "Copy", "", "builtin/images/copy.png"},
            {"paste", "Paste", "", "builtin/images/paste.png"},
            {"search", "Search", "Ctrl+F", "builtin/images/search.png"},
            {"goTo", "Go To Address", "Ctrl+G", "builtin/images/goto.png"},
            {"rename", "Rename", "", ""},
            {"functionDel", "Delete function", "", ""},
            {"excludeFromCompilation", "Excluded From Protection", "", ""},
        }},
        {"Project", {
            {"addFunction", "Add Function", "", "builtin/images/add.png"},
            {"addFolder", "Add Folder", "", ""},
            {"addLicense", "Add License", "", ""},
            {"addFile", "Add File", "", ""},
            {"importLicense", "Import License", "Ctrl+I", ""},
            {"importProject", "Import Protection", "Ctrl+Shift+I", ""},
            {"exportKeyPair", "Export Key Pair", "", ""},
            {"compile", "Compile", "F9", "builtin/images/compile.png"},
            {"execute", "Execute", "", "builtin/images/execute.png"},
            {"executeOriginal", "Execute Original", "", ""},
            {"executeProtected", "Execute Protected", "", ""},
            {"watermarks", "Watermarks", "", ""},
            {"stackDecoder", "Stack Trace Decoder", "", ""},
            {"settings", "Settings", "", ""},
        }},
        {"Tools", {
            {"calculator", "Calculator", "", "builtin/images/calc.png"},
            {"templatesShow", "Templates", "", ""},
            {"homePage", "Home Page", "", ""},
            {"dump", "Dump", "", "builtin/images/dump.png"},
        }},
        {"Help", {
            {"help", "Help", "", "builtin/images/help_gray.png"},
            {"examples", "Examples", "", "builtin/images/boot_examples.png"},
            {"about", "About", "", ""},
            {"aboutQt", "About Qt", "", ""},
        }},
    };
    return table;
}
const Action* MenuBar::find(const std::string& id) noexcept {
    for (const auto& m : menus())
        for (const auto& a : m.actions)
            if (a.id == id) return &a;
    return nullptr;
}
ProjectModel::ProjectModel() : BaseObject("ProjectModel") {
    root_.kind = ProjectNode::Kind::Root;
    root_.name = "Project";
}
void ProjectModel::clear() {
    input_file_.clear(); output_file_.clear();
    functions_.clear(); folders_.clear();
    root_.children.clear();
    setModified(false);
    emitSignal("clear");
}
void ProjectModel::setInputFile(const std::string& file) {
    input_file_ = file;
    setModified(true);
    emitSignal("fileChanged");
}
void ProjectModel::setOutputFile(const std::string& file) {
    output_file_ = file;
    emitSignal("projectItemChanged");
}
void ProjectModel::addFunction(const ProjectFunction& fn) {
    functions_.push_back(fn);
    ProjectNode node; node.kind = ProjectNode::Kind::Function; node.name = fn.name;
    root_.children.push_back(node);
    setModified(true);
    emitSignal("nodeUpdated");
}
bool ProjectModel::removeFunction(const std::string& name) {
    auto it = std::find_if(functions_.begin(), functions_.end(),
                           [&](const ProjectFunction& f) { return f.name == name; });
    if (it == functions_.end()) return false;
    functions_.erase(it);
    auto nit = std::find_if(root_.children.begin(), root_.children.end(),
                            [&](const ProjectNode& n) { return n.name == name; });
    if (nit != root_.children.end()) root_.children.erase(nit);
    setModified(true);
    emitSignal("nodeRemoved");
    return true;
}
ProjectFunction* ProjectModel::findFunction(const std::string& name) {
    auto it = std::find_if(functions_.begin(), functions_.end(),
                           [&](const ProjectFunction& f) { return f.name == name; });
    return it == functions_.end() ? nullptr : &*it;
}
void ProjectModel::addFolder(const std::string& name) {
    folders_.push_back(name);
    ProjectNode node; node.kind = ProjectNode::Kind::Folder; node.name = name;
    root_.children.push_back(node);
    setModified(true);
    emitSignal("nodeUpdated");
}
void ProjectModel::setModified(bool value) {
    if (modified_ == value) return;
    modified_ = value;
    emitSignal("modified");
}
void ProjectModel::emitSignal(const char* name) {
    signal_log_.emplace_back(name);
}
void BaseModel::emitModelSignal(const char* name) { signal_log_.emplace_back(name); }
void BaseModel::nodeUpdated() { emitModelSignal("nodeUpdated"); }
void BaseModel::nodeRemoved() { emitModelSignal("nodeRemoved"); }
void BaseModel::objectRemoved() { emitModelSignal("objectRemoved"); }
MapFunctionBundleListModel::MapFunctionBundleListModel() : BaseModel("MapFunctionBundleListModel") {}
MapFunctionListModel::MapFunctionListModel() : BaseModel("MapFunctionListModel") {}
WatermarksModel::WatermarksModel() : BaseModel("WatermarksModel") {}
TemplatesModel::TemplatesModel() : BaseModel("TemplatesModel") {}
InfoModel::InfoModel() : BaseModel("InfoModel") {}
void InfoModel::setModified(bool value) {
    if (modified_ == value) return;
    modified_ = value;
    emitModelSignal("modified");
}
ProjectTreeDelegate::ProjectTreeDelegate() : BaseObject("ProjectTreeDelegate") {}
WatermarksTreeDelegate::WatermarksTreeDelegate() : BaseObject("WatermarksTreeDelegate") {}
TemplatesTreeDelegate::TemplatesTreeDelegate() : BaseObject("TemplatesTreeDelegate") {}
PropertyEditorDelegate::PropertyEditorDelegate() : BaseObject("PropertyEditorDelegate") {}
TreePropertyEditor::TreePropertyEditor() : BaseObject("TreePropertyEditor") {}
void TreePropertyEditor::dataChanged(const std::string& topLeft, const std::string& bottomRight, int roles) {
    changes_.push_back(topLeft + ".." + bottomRight + ":roles=" + std::to_string(roles));
}
PropertyEditor::PropertyEditor() : BaseObject("PropertyEditor") {}
void PropertyEditor::record(const char* name, const std::string& value) {
    changes_[name] = value;
}
void PropertyEditor::editorChanged(const std::string& value) {
    record("editorChanged", value);
}
void PropertyEditor::editorChanged(bool value) {
    record("editorChanged", value ? "true" : "false");
}
void PropertyEditor::editorChanged(const PropertyDate& value) {
    record("editorChanged", value.text);
}
void PropertyEditor::editorChanged(int value) {
    record("editorChanged", std::to_string(value));
}
void PropertyEditor::slotPropertyDestroyed(void* property) {
    record("slotPropertyDestroyed", (property ? "set" : "null"));
}
void PropertyEditor::slotPropertyChanged(void* property) {
    record("slotPropertyChanged", (property ? "set" : "null"));
}
void PropertyEditor::nameChanged(const std::string& value) {
    record("nameChanged", value);
}
void PropertyEditor::emailChanged(const std::string& value) {
    record("emailChanged", value);
}
void PropertyEditor::dateChanged(const PropertyDate& value) {
    record("dateChanged", value.text);
}
void PropertyEditor::orderChanged(const std::string& value) {
    record("orderChanged", value);
}
void PropertyEditor::commentsChanged(const std::string& value) {
    record("commentsChanged", value);
}
void PropertyEditor::blockedChanged(bool value) {
    record("blockedChanged", value ? "true" : "false");
}
void PropertyEditor::fileNameChanged(const std::string& value) {
    record("fileNameChanged", value);
}
void PropertyEditor::actionChanged(int value) {
    record("actionChanged", std::to_string(value));
}
void PropertyEditor::compilationTypeChanged(CompilationType value) {
    record("compilationTypeChanged", value == CompilationType::Ultra ? "ultra" : "other");
}
void PropertyEditor::lockToKeyChanged(bool value) {
    record("lockToKeyChanged", value ? "true" : "false");
}
void PropertyEditor::complexityChanged(int value) {
    record("complexityChanged", std::to_string(value));
}
void PropertyEditor::excludedFromPackingChanged(bool value) {
    record("excludedFromPackingChanged", value ? "true" : "false");
}
void PropertyEditor::excludedFromMemoryProtectionChanged(bool value) {
    record("excludedFromMemoryProtectionChanged", value ? "true" : "false");
}
void PropertyEditor::excludedFromProtectionChanged(bool value) {
    record("excludedFromProtectionChanged", value ? "true" : "false");
}
void PropertyEditor::vmVersionChanged(int value) {
    record("vmVersionChanged", std::to_string(value));
}
void PropertyEditor::vmInstancesChanged(int value) {
    record("vmInstancesChanged", std::to_string(value));
}
void PropertyEditor::vmComplexityChanged(int value) {
    record("vmComplexityChanged", std::to_string(value));
}
void PropertyEditor::memoryProtectionChanged(bool value) {
    record("memoryProtectionChanged", value ? "true" : "false");
}
void PropertyEditor::importProtectionChanged(bool value) {
    record("importProtectionChanged", value ? "true" : "false");
}
void PropertyEditor::resourceProtectionChanged(bool value) {
    record("resourceProtectionChanged", value ? "true" : "false");
}
void PropertyEditor::packOutputFileChanged(bool value) {
    record("packOutputFileChanged", value ? "true" : "false");
}
void PropertyEditor::outputFileChanged(const std::string& value) {
    record("outputFileChanged", value);
}
void PropertyEditor::detectionDebuggerChanged(int value) {
    record("detectionDebuggerChanged", std::to_string(value));
}
void PropertyEditor::detectioncpVMToolsChanged(bool value) {
    record("detectioncpVMToolsChanged", value ? "true" : "false");
}
void PropertyEditor::vmSectionNameChanged(const std::string& value) {
    record("vmSectionNameChanged", value);
}
void PropertyEditor::stripDebugInfoChanged(bool value) {
    record("stripDebugInfoChanged", value ? "true" : "false");
}
void PropertyEditor::stripRelocationsChanged(bool value) {
    record("stripRelocationsChanged", value ? "true" : "false");
}
void PropertyEditor::cetCompatibleChanged(bool value) {
    record("cetCompatibleChanged", value ? "true" : "false");
}
void PropertyEditor::watermarkNameChanged(const std::string& value) {
    record("watermarkNameChanged", value);
}
void PropertyEditor::hwidChanged(const std::string& value) {
    record("hwidChanged", value);
}
void PropertyEditor::messageDebuggerFoundChanged(const std::string& value) {
    record("messageDebuggerFoundChanged", value);
}
void PropertyEditor::messageVMToolsFoundChanged(const std::string& value) {
    record("messageVMToolsFoundChanged", value);
}
void PropertyEditor::messageFileCorruptedChanged(const std::string& value) {
    record("messageFileCorruptedChanged", value);
}
void PropertyEditor::messageSerialNumberRequiredChanged(const std::string& value) {
    record("messageSerialNumberRequiredChanged", value);
}
void PropertyEditor::messageHWIDMismatchedChanged(const std::string& value) {
    record("messageHWIDMismatchedChanged", value);
}
void PropertyEditor::licenseDataFileNameChanged(const std::string& value) {
    record("licenseDataFileNameChanged", value);
}
void PropertyEditor::activationServerChanged(const std::string& value) {
    record("activationServerChanged", value);
}
void PropertyEditor::addressChanged(const std::string& value) {
    record("addressChanged", value);
}
void PropertyEditor::offsetChanged(const std::string& value) {
    record("offsetChanged", value);
}
void PropertyEditor::segmentChanged(int value) {
    record("segmentChanged", std::to_string(value));
}
MainWindow::MainWindow() : BaseObject("MainWindow") {
    status_ = "ready";
}
void MainWindow::record(const char* method) {
    action_log_.emplace_back(method);
}
void MainWindow::notify(NotificationType type, BaseObject* sender, const std::string& message) {
    record("notify");
        status_ = message;
        (void)type; (void)sender;
        return;
}
void MainWindow::startProgress(const std::string& caption) {
    record("startProgress");
        status_ = caption; progress_ = 0; dialog_open_ = true;
        return;
}
void MainWindow::stepProgress(int value) {
    record("stepProgress");
        progress_ = value;
        return;
}
void MainWindow::endStage() {
    record("endStage");
        progress_ = 100; dialog_open_ = false;
        return;
}
void MainWindow::projectFilterChanged() {
    record("projectFilterChanged");
}
void MainWindow::projectItemChanged() {
    record("projectItemChanged");
}
void MainWindow::treeItemDoubleClicked(int index) {
    record("treeItemDoubleClicked");
    (void)index;
}
void MainWindow::open() {
    record("open");
        status_ = "open";
        return;
}
void MainWindow::loadFile(const std::string& filenameOrBundle) {
    record("loadFile");
        project_.setInputFile(filenameOrBundle); status_ = "loaded";
        return;
}
void MainWindow::save() {
    record("save");
        project_.setModified(false); status_ = "saved";
        return;
}
void MainWindow::saveAs() {
    record("saveAs");
        status_ = "saved-as";
        return;
}
void MainWindow::saveLicenses() {
    record("saveLicenses");
        status_ = "licenses-saved";
        return;
}
void MainWindow::closeFile() {
    record("closeFile");
        project_.clear(); status_ = "closed";
        return;
}
void MainWindow::projectTabMoved(int from, int to) {
    record("projectTabMoved");
    (void)from;
    (void)to;
}
void MainWindow::columnResized(int column, int oldWidth, int newWidth) {
    record("columnResized");
    (void)column;
    (void)oldWidth;
    (void)newWidth;
}
void MainWindow::scriptNotify(int notification) {
    record("scriptNotify");
    (void)notification;
}
void MainWindow::undo() {
    record("undo");
}
void MainWindow::redo() {
    record("redo");
}
void MainWindow::copy() {
    record("copy");
}
void MainWindow::paste() {
    record("paste");
}
void MainWindow::addFunction() {
    record("addFunction");
        { ProjectFunction fn; fn.name = "Function"; project_.addFunction(fn); }
        status_ = "function-added";
        return;
}
void MainWindow::addFolder() {
    record("addFolder");
        project_.addFolder("New folder"); status_ = "folder-added";
        return;
}
void MainWindow::addFunctionFolder() {
    record("addFunctionFolder");
}
void MainWindow::rename() {
    record("rename");
}
void MainWindow::excludeFromCompilation() {
    record("excludeFromCompilation");
}
void MainWindow::mutationChecked() {
    record("mutationChecked");
}
void MainWindow::virtualizationChecked() {
    record("virtualizationChecked");
}
void MainWindow::ultraChecked() {
    record("ultraChecked");
}
void MainWindow::block() {
    record("block");
}
void MainWindow::homePage() {
    record("homePage");
}
void MainWindow::help() {
    record("help");
        status_ = "help";
        return;
}
void MainWindow::about() {
    record("about");
        dialog_open_ = true; status_ = "about";
        return;
}
void MainWindow::projectModified() {
    record("projectModified");
        project_.setModified(true);
        return;
}
void MainWindow::projectNodeRemoved(ProjectNode* node) {
    record("projectNodeRemoved");
    (void)node;
}
void MainWindow::projectNodeUpdated(ProjectNode* node) {
    record("projectNodeUpdated");
    (void)node;
}
void MainWindow::projectObjectRemoved(void* object) {
    record("projectObjectRemoved");
    (void)object;
}
void MainWindow::compile() {
    record("compile");
        status_ = "compiled"; progress_ = 100;
        return;
}
void MainWindow::execute() {
    record("execute");
        status_ = "executing";
        return;
}
void MainWindow::executeOriginal() {
    record("executeOriginal");
        status_ = "executing-original";
        return;
}
void MainWindow::executeProtected() {
    record("executeProtected");
        status_ = "executing-protected";
        return;
}
void MainWindow::projectContextMenu() {
    record("projectContextMenu");
}
void MainWindow::scriptContextMenu() {
    record("scriptContextMenu");
}
void MainWindow::functionContextMenu() {
    record("functionContextMenu");
}
void MainWindow::functionDel() {
    record("functionDel");
}
void MainWindow::loadFileFromHistory() {
    record("loadFileFromHistory");
}
void MainWindow::loadFileFromBoot() {
    record("loadFileFromBoot");
}
void MainWindow::addLicense() {
    record("addLicense");
}
void MainWindow::addFileFolder() {
    record("addFileFolder");
}
void MainWindow::addFile() {
    record("addFile");
}
void MainWindow::createKeyPair() {
    record("createKeyPair");
}
void MainWindow::exportKeyPair() {
    record("exportKeyPair");
}
void MainWindow::useOtherProject() {
    record("useOtherProject");
}
void MainWindow::importLicense() {
    record("importLicense");
}
void MainWindow::importProject() {
    record("importProject");
}
void MainWindow::examples() {
    record("examples");
}
void MainWindow::stackDecoder() {
    record("stackDecoder");
}
void MainWindow::watermarks() {
    record("watermarks");
}
void MainWindow::settings() {
    record("settings");
}
void MainWindow::showFile() {
    record("showFile");
}
void MainWindow::logItemDoubleClicked(int index) {
    record("logItemDoubleClicked");
    (void)index;
}
void MainWindow::functionItemDoubleClicked(int index) {
    record("functionItemDoubleClicked");
    (void)index;
}
void MainWindow::importItemDoubleClicked(int index) {
    record("importItemDoubleClicked");
    (void)index;
}
void MainWindow::disasmItemDoubleClicked(int index) {
    record("disasmItemDoubleClicked");
    (void)index;
}
void MainWindow::goTo() {
    record("goTo");
        status_ = "goto";
        return;
}
void MainWindow::search() {
    record("search");
        status_ = "searching";
        return;
}
void MainWindow::contextFindNext() {
    record("contextFindNext");
}
void MainWindow::contextFindPrevious() {
    record("contextFindPrevious");
}
void MainWindow::contextFind() {
    record("contextFind");
}
void MainWindow::forward() {
    record("forward");
}
void MainWindow::incremental() {
    record("incremental");
}
void MainWindow::contextFindClosed() {
    record("contextFindClosed");
}
void MainWindow::scriptModeClicked(int index) {
    record("scriptModeClicked");
    (void)index;
}
void MainWindow::templatesShow() {
    record("templatesShow");
}
void MainWindow::templatesSave() {
    record("templatesSave");
}
void MainWindow::templatesEdit() {
    record("templatesEdit");
}
void MainWindow::templateSelect(int index) {
    record("templateSelect");
    (void)index;
}
void MainWindow::updateEditActions() {
    record("updateEditActions");
}
void MainWindow::treeSectionClicked(int section) {
    record("treeSectionClicked");
    (void)section;
}
void MainWindow::recentFileContextMenu() {
    record("recentFileContextMenu");
}
void MainWindow::openRecentFile() {
    record("openRecentFile");
}
void MainWindow::removeRecentFile() {
    record("removeRecentFile");
}
void MainWindow::fileChanged(const std::string& path) {
    record("fileChanged");
        project_.setInputFile(path); status_ = "file-changed";
        return;
}
Dialog::Dialog(std::string name) : BaseObject(std::move(name)) {}
void Dialog::applyDarkTitleBar(bool dark) {
    dark_title_bar_ = dark;
    title_bar_actions_.emplace_back("DwmSetWindowAttribute");
}
AccordionWidget::AccordionWidget() : BaseObject("accordion") {}
void AccordionWidget::currentChanged(int index) {
    current_changed_log_.push_back(index);
}
void AccordionWidget::resized() {
    ++resized_count_;
}
void AccordionWidget::setCurrentIndex(int index) {
    current_index_ = index;
    action_log_.emplace_back("setCurrentIndex");
    currentChanged(index);
}
void AccordionWidget::onButtonClicked() {
    action_log_.emplace_back("onButtonClicked");
}
AboutDialog::AboutDialog() : Dialog("AboutDialog") {}
void AboutDialog::record(const char* method) { actions_.emplace_back(method); }
void AboutDialog::help() {
    record("help");
}
void AboutDialog::purchaseLicense() {
    record("purchaseLicense");
}
void AboutDialog::purchaseSubscriptionPersonal() {
    record("purchaseSubscriptionPersonal");
}
void AboutDialog::purchaseSubscriptionCompany() {
    record("purchaseSubscriptionCompany");
}
StackDecoder::StackDecoder() : Dialog("StackDecoder") {}
void StackDecoder::record(const char* method) { actions_.emplace_back(method); }
void StackDecoder::fileChanged() {
    record("fileChanged");
}
void StackDecoder::helpClicked(bool checked) {
    record("helpClicked");
    (void)checked;
}
void StackDecoder::reject() {
    record("reject");
}
void StackDecoder::decode() {
    record("decode");
}
TemplateSaveDialog::TemplateSaveDialog() : Dialog("TemplateSaveDialog") {}
void TemplateSaveDialog::record(const char* method) { actions_.emplace_back(method); }
void TemplateSaveDialog::nameChanged() {
    record("nameChanged");
    value_ = "nameChanged";
}
void TemplateSaveDialog::helpClicked(bool checked) {
    record("helpClicked");
    (void)checked;
}
void TemplateSaveDialog::okButtonClicked() {
    record("okButtonClicked");
    accepted_ = true;
}
void TemplateSaveDialog::reject() {
    record("reject");
}
TemplatesWindow::TemplatesWindow() : Dialog("TemplatesWindow") {}
void TemplatesWindow::record(const char* method) { actions_.emplace_back(method); }
void TemplatesWindow::renameClicked() {
    record("renameClicked");
}
void TemplatesWindow::delClicked() {
    record("delClicked");
}
void TemplatesWindow::templateIndexChanged() {
    record("templateIndexChanged");
}
void TemplatesWindow::contextMenuRequested() {
    record("contextMenuRequested");
}
void TemplatesWindow::helpClicked(bool checked) {
    record("helpClicked");
    (void)checked;
}
void TemplatesWindow::reject() {
    record("reject");
}
ExportKeyPairDialog::ExportKeyPairDialog() : Dialog("ExportKeyPairDialog") {}
void ExportKeyPairDialog::record(const char* method) { actions_.emplace_back(method); }
void ExportKeyPairDialog::formatChanged(int index) {
    record("formatChanged");
    (void)index;
}
void ExportKeyPairDialog::helpClicked(bool checked) {
    record("helpClicked");
    (void)checked;
}
void ExportKeyPairDialog::reject() {
    record("reject");
}
void ExportKeyPairDialog::copyClicked() {
    record("copyClicked");
}
FunctionDialog::FunctionDialog() : Dialog("FunctionDialog") {}
void FunctionDialog::record(const char* method) { actions_.emplace_back(method); }
void FunctionDialog::functionsTreeSelectionChanged() {
    record("functionsTreeSelectionChanged");
}
void FunctionDialog::okButtonClicked() {
    record("okButtonClicked");
    accepted_ = true;
}
void FunctionDialog::sectionClicked(int index) {
    record("sectionClicked");
    (void)index;
}
void FunctionDialog::functionsFilterChanged() {
    record("functionsFilterChanged");
}
void FunctionDialog::compilationTypeChanged(int value) {
    record("compilationTypeChanged");
    (void)value;
}
void FunctionDialog::helpClicked(bool checked) {
    record("helpClicked");
    (void)checked;
}
void FunctionDialog::reject() {
    record("reject");
}
ImportLicenseDialog::ImportLicenseDialog() : Dialog("ImportLicenseDialog") {}
void ImportLicenseDialog::record(const char* method) { actions_.emplace_back(method); }
void ImportLicenseDialog::helpClicked(bool checked) {
    record("helpClicked");
    (void)checked;
}
void ImportLicenseDialog::reject() {
    record("reject");
}
void ImportLicenseDialog::accept() {
    record("accept");
    accepted_ = true;
}
void ImportLicenseDialog::serialChanged() {
    record("serialChanged");
    value_ = "serialChanged";
}
LicenseDialog::LicenseDialog() : Dialog("LicenseDialog") {}
void LicenseDialog::record(const char* method) { actions_.emplace_back(method); }
void LicenseDialog::helpClicked(bool checked) {
    record("helpClicked");
    (void)checked;
}
void LicenseDialog::reject() {
    record("reject");
}
void LicenseDialog::okButtonClicked() {
    record("okButtonClicked");
    accepted_ = true;
}
void LicenseDialog::nameChanged() {
    record("nameChanged");
    value_ = "nameChanged";
}
void LicenseDialog::emailChanged() {
    record("emailChanged");
}
void LicenseDialog::serialNameChanged() {
    record("serialNameChanged");
}
void LicenseDialog::serialEmailChanged() {
    record("serialEmailChanged");
}
void LicenseDialog::HWIDChanged() {
    record("HWIDChanged");
}
void LicenseDialog::expirationDateChanged() {
    record("expirationDateChanged");
}
void LicenseDialog::timeLimitChanged() {
    record("timeLimitChanged");
}
void LicenseDialog::maxBuildDateChanged() {
    record("maxBuildDateChanged");
}
void LicenseDialog::userDataChanged() {
    record("userDataChanged");
}
MessageDialog::MessageDialog() : Dialog("MessageDialog") {}
void MessageDialog::record(const char* method) { actions_.emplace_back(method); }
void MessageDialog::buttonClicked() {
    record("buttonClicked");
}
ProgressDialog::ProgressDialog() : Dialog("ProgressDialog") {}
void ProgressDialog::record(const char* method) { actions_.emplace_back(method); }
void ProgressDialog::cancel() {
    record("cancel");
}
void ProgressDialog::startProgress(const std::string& caption) {
    record("startProgress");
    (void)caption;
}
void ProgressDialog::stepProgress(int value) {
    record("stepProgress");
    (void)value;
}
void ProgressDialog::notify(NotificationType type, BaseObject* sender, const std::string& message) {
    record("notify");
    (void)type;
    (void)sender;
    (void)message;
}
void ProgressDialog::cancelClicked() {
    record("cancelClicked");
}
SettingsDialog::SettingsDialog() : Dialog("SettingsDialog") {}
void SettingsDialog::record(const char* method) { actions_.emplace_back(method); }
void SettingsDialog::helpClicked(bool checked) {
    record("helpClicked");
    (void)checked;
}
void SettingsDialog::okButtonClicked() {
    record("okButtonClicked");
    accepted_ = true;
}
void SettingsDialog::reject() {
    record("reject");
}
void SettingsDialog::themeChanged(int value) {
    record("themeChanged");
    theme_value_ = value;
}
WatermarksWindow::WatermarksWindow() : Dialog("WatermarksWindow") {}
void WatermarksWindow::record(const char* method) { actions_.emplace_back(method); }
void WatermarksWindow::addClicked() {
    record("addClicked");
}
void WatermarksWindow::delClicked() {
    record("delClicked");
}
void WatermarksWindow::renameClicked() {
    record("renameClicked");
}
void WatermarksWindow::blockClicked() {
    record("blockClicked");
}
void WatermarksWindow::watermarkSearchChanged() {
    record("watermarkSearchChanged");
}
void WatermarksWindow::watermarkIndexChanged() {
    record("watermarkIndexChanged");
}
void WatermarksWindow::itemDoubleClicked(int index) {
    record("itemDoubleClicked");
    (void)index;
}
void WatermarksWindow::okButtonClicked() {
    record("okButtonClicked");
    accepted_ = true;
}
void WatermarksWindow::scanButtonClicked() {
    record("scanButtonClicked");
}
void WatermarksWindow::watermarkNodeUpdated(ProjectNode* node) {
    record("watermarkNodeUpdated");
    (void)node;
}
void WatermarksWindow::watermarkNodeRemoved(ProjectNode* node) {
    record("watermarkNodeRemoved");
    (void)node;
}
void WatermarksWindow::fileButtonClicked() {
    record("fileButtonClicked");
}
void WatermarksWindow::processButtonClicked() {
    record("processButtonClicked");
}
void WatermarksWindow::processEditDropDown() {
    record("processEditDropDown");
}
void WatermarksWindow::processEditChanged() {
    record("processEditChanged");
}
void WatermarksWindow::contextMenuRequested() {
    record("contextMenuRequested");
}
void WatermarksWindow::helpClicked(bool checked) {
    record("helpClicked");
    (void)checked;
}
WatermarkDialog::WatermarkDialog() : Dialog("WatermarkDialog") {}
void WatermarkDialog::record(const char* method) { actions_.emplace_back(method); }
void WatermarkDialog::helpClicked(bool checked) {
    record("helpClicked");
    (void)checked;
}
void WatermarkDialog::changed() {
    record("changed");
    value_ = "changed";
}
void WatermarkDialog::reject() {
    record("reject");
}
void WatermarkDialog::generateClicked() {
    record("generateClicked");
}
void WatermarkDialog::okButtonClicked() {
    record("okButtonClicked");
    accepted_ = true;
}
StringListEdit::StringListEdit() : BaseObject("StringListEdit") {}
void StringListEdit::record(const char* method) { actions_.emplace_back(method); }
void StringListEdit::slotTextChanged(const std::string& text) {
    record("slotTextChanged");
    (void)text;
}
ButtonLineEdit::ButtonLineEdit() : BaseObject("ButtonLineEdit") {}
void ButtonLineEdit::record(const char* method) { actions_.emplace_back(method); }
void ButtonLineEdit::buttonClicked() {
    record("buttonClicked");
}
SearchLineEdit::SearchLineEdit() : BaseObject("SearchLineEdit") {}
void SearchLineEdit::record(const char* method) { actions_.emplace_back(method); }
void SearchLineEdit::buttonClicked() {
    record("buttonClicked");
}
void SearchLineEdit::updateButton(const std::string& text) {
    record("updateButton");
    (void)text;
}
FileNameEdit::FileNameEdit() : BaseObject("FileNameEdit") {}
void FileNameEdit::record(const char* method) { actions_.emplace_back(method); }
void FileNameEdit::fileOpened(const std::string& value) {
    record("fileOpened");
    (void)value;
}
void FileNameEdit::buttonClicked() {
    record("buttonClicked");
}
WatermarkEdit::WatermarkEdit() : BaseObject("WatermarkEdit") {}
void WatermarkEdit::record(const char* method) { actions_.emplace_back(method); }
void WatermarkEdit::buttonClicked() {
    record("buttonClicked");
}
ScriptEdit::ScriptEdit() : BaseObject("ScriptEdit") {}
void ScriptEdit::record(const char* method) { actions_.emplace_back(method); }
void ScriptEdit::updateUI() {
    record("updateUI");
}
void ScriptEdit::undo() {
    record("undo");
}
void ScriptEdit::redo() {
    record("redo");
}
void ScriptEdit::copy() {
    record("copy");
}
void ScriptEdit::paste() {
    record("paste");
}
TabWidget::TabWidget() : BaseObject("TabWidget") {}
void TabWidget::record(const char* method) { actions_.emplace_back(method); }
void TabWidget::resized() {
    record("resized");
}
BinEditor::BinEditor() : BaseObject("BinEditor") {}
void BinEditor::record(const char* method) { actions_.emplace_back(method); }
void BinEditor::dataChanged() {
    record("dataChanged");
}
void BinEditor::selectAll() {
    record("selectAll");
}
void BinEditor::copy() {
    record("copy");
}
void BinEditor::deleteSelection() {
    record("deleteSelection");
}
void BinEditor::paste() {
    record("paste");
}
void BinEditor::undo() {
    record("undo");
}
void BinEditor::redo() {
    record("redo");
}
FindWidget::FindWidget() : BaseObject("FindWidget") {}
void FindWidget::record(const char* method) { actions_.emplace_back(method); }
void FindWidget::findNext() {
    record("findNext");
}
void FindWidget::findPrevious() {
    record("findPrevious");
}
void FindWidget::escapePressed() {
    record("escapePressed");
}
void FindWidget::find(const std::string& text, bool forward, bool incremental) {
    record("find");
    (void)text;
    (void)forward;
    (void)incremental;
}
void FindWidget::updateButtons(const std::string& text) {
    record("updateButtons");
    (void)text;
}
void FindWidget::textChanged(const std::string& text) {
    record("textChanged");
    (void)text;
}
Label::Label() : BaseObject("Label") {}
void Label::record(const char* method) { actions_.emplace_back(method); }
void Label::doubleClicked() {
    record("doubleClicked");
}
BaseLog::BaseLog() : BaseObject("BaseLog") {}
void BaseLog::record(const char* method) { actions_.emplace_back(method); }
void BaseLog::cancelClicked() {
    record("cancelClicked");
}
DisasmView::DisasmView() : BaseObject("DisasmView") {}
void DisasmView::record(const char* method) { actions_.emplace_back(method); }
const std::vector<AppClassMeta>& AppClasses::all() {
    static const std::vector<AppClassMeta> table = {
        {"AboutDialog", "Dialog", 0x00C09310u, {
            {"purchaseLicense", "slot", "void", "", 0u},
            {"purchaseSubscriptionPersonal", "slot", "void", "", 0u},
            {"purchaseSubscriptionCompany", "slot", "void", "", 0u},
            {"help", "slot", "void", "", 0u},
        }},
        {"StackDecoder", "Dialog", 0x00C09BF0u, {
            {"fileChanged", "slot", "void", "", 0u},
            {"decode", "slot", "void", "", 0u},
        }},
        {"TemplateSaveDialog", "Dialog", 0x00C0A420u, {
            {"okButtonClicked", "slot", "void", "", 0u},
            {"helpClicked", "slot", "void", "", 0u},
            {"nameChanged", "slot", "void", "", 0u},
        }},
        {"TemplatesWindow", "Dialog", 0x00C0AC10u, {
            {"helpClicked", "slot", "void", "", 0u},
            {"contextMenuRequested", "slot", "void", "QPoint p", 1u},
            {"delClicked", "slot", "void", "", 0u},
            {"renameClicked", "slot", "void", "", 0u},
            {"templateIndexChanged", "slot", "void", "", 0u},
        }},
        {"ExportKeyPairDialog", "Dialog", 0x00C0B470u, {
            {"formatChanged", "slot", "void", "int format", 1u},
            {"copyClicked", "slot", "void", "", 0u},
            {"helpClicked", "slot", "void", "", 0u},
        }},
        {"FunctionDialog", "Dialog", 0x00C0C150u, {
            {"okButtonClicked", "slot", "void", "", 0u},
            {"functionsTreeSelectionChanged", "slot", "void", "QItemSelection selected, QItemSelection deselected", 2u},
            {"functionsFilterChanged", "slot", "void", "", 0u},
            {"helpClicked", "slot", "void", "", 0u},
            {"sectionClicked", "slot", "void", "int index", 1u},
            {"compilationTypeChanged", "slot", "void", "int value", 1u},
        }},
        {"ImportLicenseDialog", "Dialog", 0x00C0CF50u, {
            {"serialChanged", "slot", "void", "", 0u},
            {"helpClicked", "slot", "void", "", 0u},
        }},
        {"LicenseDialog", "Dialog", 0x00C0D610u, {
            {"okButtonClicked", "slot", "void", "", 0u},
            {"nameChanged", "slot", "void", "", 0u},
            {"emailChanged", "slot", "void", "", 0u},
            {"serialNameChanged", "slot", "void", "", 0u},
            {"serialEmailChanged", "slot", "void", "", 0u},
            {"HWIDChanged", "slot", "void", "", 0u},
            {"expirationDateChanged", "slot", "void", "", 0u},
            {"timeLimitChanged", "slot", "void", "", 0u},
            {"maxBuildDateChanged", "slot", "void", "", 0u},
            {"userDataChanged", "slot", "void", "", 0u},
            {"helpClicked", "slot", "void", "", 0u},
        }},
        {"Application", "QApplication", 0x00C0E470u, {
            {"fileOpenEvent", "signal", "void", "QString", 1u},
        }},
        {"MainWindow", "QMainWindow", 0x00C0E988u, {
            {"notify", "slot", "void", "NotificationType type, BaseObject* sender, QString message", 3u},
            {"startProgress", "slot", "void", "QString caption, qulonglong max", 2u},
            {"stepProgress", "slot", "void", "qulonglong value", 1u},
            {"endStage", "slot", "void", "", 0u},
            {"projectFilterChanged", "slot", "void", "", 0u},
            {"projectItemChanged", "slot", "void", "", 0u},
            {"treeItemDoubleClicked", "slot", "void", "QModelIndex index", 1u},
            {"open", "slot", "void", "", 0u},
            {"loadFile", "slot", "void", "QString filenameOrBundle", 1u},
            {"save", "slot", "bool", "", 0u},
            {"saveAs", "slot", "void", "", 0u},
            {"saveLicenses", "slot", "void", "", 0u},
            {"closeFile", "slot", "bool", "", 0u},
            {"projectTabMoved", "slot", "void", "", 0u},
            {"scriptNotify", "slot", "void", "SCNotification* scn", 1u},
            {"undo", "slot", "void", "", 0u},
            {"redo", "slot", "void", "", 0u},
            {"copy", "slot", "void", "", 0u},
            {"cut", "slot", "void", "", 0u},
            {"paste", "slot", "void", "", 0u},
            {"addFunction", "slot", "void", "", 0u},
            {"addFolder", "slot", "void", "", 0u},
            {"addFunctionFolder", "slot", "void", "", 0u},
            {"rename", "slot", "void", "", 0u},
            {"excludeFromCompilation", "slot", "void", "", 0u},
            {"mutationChecked", "slot", "void", "", 0u},
            {"virtualizationChecked", "slot", "void", "", 0u},
            {"ultraChecked", "slot", "void", "", 0u},
            {"block", "slot", "void", "", 0u},
            {"del", "slot", "void", "", 0u},
            {"homePage", "slot", "void", "", 0u},
            {"help", "slot", "void", "", 0u},
            {"about", "slot", "void", "", 0u},
            {"projectModified", "slot", "void", "", 0u},
            {"projectNodeRemoved", "slot", "void", "ProjectNode* node", 1u},
            {"projectNodeUpdated", "slot", "void", "ProjectNode* node", 1u},
            {"projectObjectRemoved", "slot", "void", "void* object", 1u},
            {"compile", "slot", "void", "", 0u},
            {"execute", "slot", "void", "", 0u},
            {"executeOriginal", "slot", "void", "", 0u},
            {"executeProtected", "slot", "void", "", 0u},
            {"projectContextMenu", "slot", "void", "QPoint p", 1u},
            {"scriptContextMenu", "slot", "void", "QPoint p", 1u},
            {"functionContextMenu", "slot", "void", "QPoint p", 1u},
            {"functionDel", "slot", "void", "", 0u},
            {"loadFileFromHistory", "slot", "void", "", 0u},
            {"loadFileFromBoot", "slot", "void", "", 0u},
            {"addLicense", "slot", "void", "", 0u},
            {"addFileFolder", "slot", "void", "", 0u},
            {"addFile", "slot", "void", "", 0u},
            {"createKeyPair", "slot", "void", "", 0u},
            {"exportKeyPair", "slot", "void", "", 0u},
            {"useOtherProject", "slot", "void", "", 0u},
            {"importLicense", "slot", "void", "", 0u},
            {"importProject", "slot", "void", "", 0u},
            {"examples", "slot", "void", "", 0u},
            {"stackDecoder", "slot", "void", "", 0u},
            {"watermarks", "slot", "void", "", 0u},
            {"settings", "slot", "void", "", 0u},
            {"showFile", "slot", "void", "", 0u},
            {"logItemDoubleClicked", "slot", "void", "QModelIndex index", 1u},
            {"functionItemDoubleClicked", "slot", "void", "QModelIndex index", 1u},
            {"importItemDoubleClicked", "slot", "void", "QModelIndex index", 1u},
            {"disasmItemDoubleClicked", "slot", "void", "QModelIndex index", 1u},
            {"goTo", "slot", "void", "", 0u},
            {"search", "slot", "void", "", 0u},
            {"contextFindNext", "slot", "void", "", 0u},
            {"contextFindPrevious", "slot", "void", "", 0u},
            {"contextFind", "slot", "void", "QString ttf, bool forward, bool incremental", 3u},
            {"contextFindClosed", "slot", "void", "", 0u},
            {"scriptModeClicked", "slot", "void", "", 0u},
            {"templatesShow", "slot", "void", "", 0u},
            {"templatesSave", "slot", "void", "", 0u},
            {"templatesEdit", "slot", "void", "", 0u},
            {"templateSelect", "slot", "void", "", 0u},
            {"updateEditActions", "slot", "void", "", 0u},
            {"treeSectionClicked", "slot", "void", "int index", 1u},
            {"recentFileContextMenu", "slot", "void", "QPoint p", 1u},
            {"openRecentFile", "slot", "void", "", 0u},
            {"removeRecentFile", "slot", "void", "", 0u},
            {"fileChanged", "slot", "void", "QString path", 1u},
            {"columnResized", "slot", "void", "int column, int oldWidth, int newWidth", 3u},
        }},
        {"MessageDialog", "Dialog", 0x00C158B0u, {
            {"buttonClicked", "slot", "void", "QAbstractButton* button", 1u},
        }},
        {"ProjectModel", "BaseModel", 0x00C15D20u, {
            {"modified", "signal", "void", "", 0u},
        }},
        {"InfoModel", "BaseModel", 0x00C15D50u, {
            {"modified", "signal", "void", "", 0u},
        }},
        {"MapFunctionBundleListModel", "QAbstractItemModel", 0x00C15D80u, {}},
        {"MapFunctionListModel", "QAbstractItemModel", 0x00C15DB0u, {}},
        {"WatermarksModel", "BaseModel", 0x00C15DE0u, {}},
        {"TemplatesModel", "BaseModel", 0x00C15E10u, {}},
        {"ProjectTreeDelegate", "QStyledItemDelegate", 0x00C15E40u, {}},
        {"WatermarksTreeDelegate", "QStyledItemDelegate", 0x00C15E70u, {}},
        {"TemplatesTreeDelegate", "QStyledItemDelegate", 0x00C15EA0u, {}},
        {"BaseModel", "QAbstractItemModel", 0x00C16500u, {
            {"nodeUpdated", "signal", "void", "ProjectNode* node", 1u},
            {"nodeRemoved", "signal", "void", "ProjectNode* node", 1u},
            {"objectRemoved", "signal", "void", "void* object", 1u},
        }},
        {"ProgressDialog", "Dialog", 0x00C19620u, {
            {"cancel", "signal", "void", "", 0u},
            {"startProgress", "slot", "void", "QString caption, qulonglong max", 2u},
            {"stepProgress", "slot", "void", "qulonglong value", 1u},
            {"notify", "slot", "void", "NotificationType type, BaseObject* sender, QString message", 3u},
            {"cancelClicked", "slot", "void", "", 0u},
        }},
        {"GUILog", "QObject", 0x00C19650u, {
            {"notify", "signal", "void", "NotificationType type, BaseObject* sender, QString message", 3u},
            {"startProgress", "signal", "void", "QString, qulonglong", 2u},
            {"stepProgress", "signal", "void", "qulonglong", 1u},
            {"endStage", "signal", "void", "", 0u},
            {"cancel", "slot", "void", "", 0u},
        }},
        {"ResourcePropertyManager", "PropertyManager", 0x00C1A1D0u, {
            {"excludedFromPackingChanged", "slot", "void", "bool value", 1u},
        }},
        {"LoadCommandPropertyManager", "PropertyManager", 0x00C1A200u, {}},
        {"CorePropertyManager", "PropertyManager", 0x00C1A230u, {
            {"memoryProtectionChanged", "slot", "void", "bool value", 1u},
            {"importProtectionChanged", "slot", "void", "bool value", 1u},
            {"resourceProtectionChanged", "slot", "void", "bool value", 1u},
            {"packOutputFileChanged", "slot", "void", "bool value", 1u},
            {"cetCompatibleChanged", "slot", "void", "bool value", 1u},
            {"watermarkNameChanged", "slot", "void", "QString value", 1u},
            {"hwidChanged", "slot", "void", "QString value", 1u},
            {"outputFileChanged", "slot", "void", "QString value", 1u},
            {"detectionDebuggerChanged", "slot", "void", "int value", 1u},
            {"detectioncpVMToolsChanged", "slot", "void", "bool value", 1u},
            {"vmSectionNameChanged", "slot", "void", "QString value", 1u},
            {"stripDebugInfoChanged", "slot", "void", "bool value", 1u},
            {"stripRelocationsChanged", "slot", "void", "bool value", 1u},
            {"messageDebuggerFoundChanged", "slot", "void", "QString value", 1u},
            {"messageVMToolsFoundChanged", "slot", "void", "QString value", 1u},
            {"messageFileCorruptedChanged", "slot", "void", "QString value", 1u},
            {"messageSerialNumberRequiredChanged", "slot", "void", "QString value", 1u},
            {"messageHWIDMismatchedChanged", "slot", "void", "QString value", 1u},
            {"licenseDataFileNameChanged", "slot", "void", "QString value", 1u},
            {"activationServerChanged", "slot", "void", "QString value", 1u},
            {"vmComplexityChanged", "slot", "void", "int value", 1u},
            {"vmVersionChanged", "slot", "void", "int value", 1u},
            {"vmInstancesChanged", "slot", "void", "int value", 1u},
        }},
        {"WatermarkPropertyManager", "PropertyManager", 0x00C1A260u, {
            {"nameChanged", "slot", "void", "QString value", 1u},
            {"blockedChanged", "slot", "void", "bool value", 1u},
        }},
        {"AddressCalculator", "PropertyManager", 0x00C1A290u, {
            {"addressChanged", "slot", "void", "QString value", 1u},
            {"offsetChanged", "slot", "void", "QString value", 1u},
            {"segmentChanged", "slot", "void", "int value", 1u},
        }},
        {"Property", "QObject", 0x00C1C900u, {
            {"destroyed", "signal", "void", "Property* prop", 1u},
            {"changed", "signal", "void", "Property* prop", 1u},
        }},
        {"StringProperty", "Property", 0x00C1C930u, {
            {"valueChanged", "signal", "void", "QString value", 1u},
            {"editorChanged", "slot", "void", "QString value", 1u},
        }},
        {"BoolProperty", "Property", 0x00C1C960u, {
            {"valueChanged", "signal", "void", "bool value", 1u},
            {"editorChanged", "slot", "void", "bool value", 1u},
        }},
        {"DateProperty", "Property", 0x00C1C990u, {
            {"valueChanged", "signal", "void", "QDate value", 1u},
            {"editorChanged", "slot", "void", "QDate value", 1u},
        }},
        {"GroupProperty", "Property", 0x00C1C9C0u, {}},
        {"CommandProperty", "Property", 0x00C1C9F0u, {}},
        {"EnumProperty", "Property", 0x00C1CA20u, {
            {"valueChanged", "signal", "void", "int value", 1u},
            {"editorChanged", "slot", "void", "int value", 1u},
        }},
        {"ValueProperty", "Property", 0x00C1CA50u, {
            {"valueChanged", "signal", "void", "int value", 1u},
            {"editorChanged", "slot", "void", "int value", 1u},
        }},
        {"CompilationTypeProperty", "Property", 0x00C1CA80u, {
            {"valueChanged", "signal", "void", "CompilationType value", 1u},
            {"editorChanged", "slot", "void", "int value", 1u},
        }},
        {"FileNameProperty", "Property", 0x00C1CAB0u, {
            {"valueChanged", "signal", "void", "QString value", 1u},
            {"editorChanged", "slot", "void", "QString value", 1u},
        }},
        {"WatermarkProperty", "Property", 0x00C1CAE0u, {
            {"valueChanged", "signal", "void", "QString value", 1u},
            {"editorChanged", "slot", "void", "QString value", 1u},
        }},
        {"PropertyManager", "QAbstractItemModel", 0x00C1CB10u, {
            {"slotPropertyChanged", "slot", "void", "Property* prop", 1u},
            {"slotPropertyDestroyed", "slot", "void", "Property* prop", 1u},
        }},
        {"PropertyEditorDelegate", "QStyledItemDelegate", 0x00C1CB40u, {}},
        {"TreePropertyEditor", "QTreeView", 0x00C1CB70u, {
            {"dataChanged", "slot", "void", "QModelIndex topLeft, QModelIndex bottomRight, QVector<int> roles", 3u},
            {"dataChanged", "slot", "void", "QModelIndex topLeft, QModelIndex bottomRight", 2u},
        }},
        {"LicensePropertyManager", "PropertyManager", 0x00C1CBA0u, {
            {"nameChanged", "slot", "void", "QString value", 1u},
            {"emailChanged", "slot", "void", "QString value", 1u},
            {"orderChanged", "slot", "void", "QString value", 1u},
            {"dateChanged", "slot", "void", "QDate value", 1u},
            {"commentsChanged", "slot", "void", "QString value", 1u},
            {"blockedChanged", "slot", "void", "bool value", 1u},
        }},
        {"InternalFilePropertyManager", "PropertyManager", 0x00C1CBD0u, {
            {"nameChanged", "slot", "void", "QString value", 1u},
            {"fileNameChanged", "slot", "void", "QString value", 1u},
            {"actionChanged", "slot", "void", "int value", 1u},
        }},
        {"AssemblyPropertyManager", "PropertyManager", 0x00C1CC00u, {
            {"nameChanged", "slot", "void", "QString value", 1u},
            {"fileNameChanged", "slot", "void", "QString value", 1u},
        }},
        {"FunctionPropertyManager", "PropertyManager", 0x00C1CC30u, {
            {"compilationTypeChanged", "slot", "void", "CompilationType value", 1u},
            {"lockToKeyChanged", "slot", "void", "bool value", 1u},
            {"complexityChanged", "slot", "void", "int value", 1u},
        }},
        {"ArchitecturePropertyManager", "PropertyManager", 0x00C1CC60u, {}},
        {"SectionPropertyManager", "PropertyManager", 0x00C1CC90u, {}},
        {"SegmentPropertyManager", "PropertyManager", 0x00C1CCC0u, {
            {"excludedFromPackingChanged", "slot", "void", "bool value", 1u},
            {"excludedFromMemoryProtectionChanged", "slot", "void", "bool value", 1u},
        }},
        {"ImportPropertyManager", "PropertyManager", 0x00C1CCF0u, {
            {"excludedFromProtectionChanged", "slot", "void", "bool value", 1u},
        }},
        {"ImportFunctionPropertyManager", "PropertyManager", 0x00C1CD20u, {}},
        {"ExportPropertyManager", "PropertyManager", 0x00C1CD50u, {}},
        {"SettingsDialog", "Dialog", 0x00C46F50u, {
            {"okButtonClicked", "slot", "void", "", 0u},
            {"helpClicked", "slot", "void", "", 0u},
            {"themeChanged", "slot", "void", "int value", 1u},
        }},
        {"WatermarksWindow", "Dialog", 0x00C474E0u, {
            {"addClicked", "slot", "void", "", 0u},
            {"delClicked", "slot", "void", "", 0u},
            {"renameClicked", "slot", "void", "", 0u},
            {"blockClicked", "slot", "void", "", 0u},
            {"watermarkSearchChanged", "slot", "void", "", 0u},
            {"watermarkIndexChanged", "slot", "void", "", 0u},
            {"itemDoubleClicked", "slot", "void", "QModelIndex index", 1u},
            {"okButtonClicked", "slot", "void", "", 0u},
            {"scanButtonClicked", "slot", "void", "", 0u},
            {"watermarkNodeUpdated", "slot", "void", "ProjectNode* node", 1u},
            {"watermarkNodeRemoved", "slot", "void", "ProjectNode* node", 1u},
            {"fileButtonClicked", "slot", "void", "", 0u},
            {"processButtonClicked", "slot", "void", "", 0u},
            {"processEditDropDown", "slot", "void", "", 0u},
            {"processEditChanged", "slot", "void", "", 0u},
            {"contextMenuRequested", "slot", "void", "QPoint p", 1u},
            {"helpClicked", "slot", "void", "", 0u},
        }},
        {"WatermarkDialog", "Dialog", 0x00C49790u, {
            {"okButtonClicked", "slot", "void", "", 0u},
            {"changed", "slot", "void", "", 0u},
            {"generateClicked", "slot", "void", "", 0u},
            {"helpClicked", "slot", "void", "", 0u},
        }},
        {"LineEditHelper", "QLineEdit", 0x00C4A940u, {
            {"doubleClicked", "signal", "void", "", 0u},
        }},
        {"EnumEdit", "QComboBox", 0x00C4A970u, {
            {"dropDown", "signal", "void", "", 0u},
            {"editDoubleClicked", "slot", "void", "", 0u},
        }},
        {"ValueEdit", "QSpinBox", 0x00C4A9A0u, {}},
        {"BoolEdit", "EnumEdit", 0x00C4A9D0u, {
            {"toggled", "signal", "void", "bool value", 1u},
            {"slotCurrentIndexChanged", "slot", "void", "int value", 1u},
        }},
        {"StringListEdit", "QPlainTextEdit", 0x00C4AA00u, {
            {"textChanged", "signal", "void", "QString string", 1u},
            {"slotTextChanged", "slot", "void", "", 0u},
        }},
        {"ButtonLineEdit", "QLineEdit", 0x00C4AA30u, {
            {"buttonClicked", "slot", "void", "", 0u},
        }},
        {"SearchLineEdit", "ButtonLineEdit", 0x00C4AA60u, {
            {"buttonClicked", "slot", "void", "", 0u},
            {"updateButton", "slot", "void", "QString text", 1u},
        }},
        {"FileNameEdit", "ButtonLineEdit", 0x00C4AA90u, {
            {"fileOpened", "signal", "void", "QString value", 1u},
            {"buttonClicked", "slot", "void", "", 0u},
        }},
        {"WatermarkEdit", "ButtonLineEdit", 0x00C4AAC0u, {
            {"buttonClicked", "slot", "void", "", 0u},
        }},
        {"ScriptEdit", "Scintilla::ScintillaEditBase", 0x00C4AAF0u, {
            {"updateUI", "signal", "void", "", 0u},
            {"undo", "slot", "void", "", 0u},
            {"redo", "slot", "void", "", 0u},
            {"copy", "slot", "void", "", 0u},
            {"cut", "slot", "void", "", 0u},
            {"paste", "slot", "void", "", 0u},
        }},
        {"TabWidget", "QTabWidget", 0x00C4AB20u, {
            {"resized", "signal", "void", "", 0u},
        }},
        {"BinEditor", "QAbstractScrollArea", 0x00C4AB50u, {
            {"dataChanged", "signal", "void", "", 0u},
            {"selectAll", "slot", "void", "", 0u},
            {"copy", "slot", "void", "", 0u},
            {"cut", "slot", "void", "", 0u},
            {"deleteSelection", "slot", "bool", "", 0u},
            {"paste", "slot", "void", "", 0u},
            {"undo", "slot", "void", "", 0u},
            {"redo", "slot", "void", "", 0u},
        }},
        {"FindWidget", "QFrame", 0x00C4AB80u, {
            {"findNext", "signal", "void", "", 0u},
            {"findPrevious", "signal", "void", "", 0u},
            {"escapePressed", "signal", "void", "", 0u},
            {"find", "signal", "void", "QString text, bool forward, bool incremental", 3u},
            {"updateButtons", "slot", "void", "", 0u},
            {"textChanged", "slot", "void", "QString text", 1u},
        }},
        {"Label", "QLabel", 0x00C4ABB0u, {
            {"doubleClicked", "signal", "void", "", 0u},
        }},
        {"DisasmView", "QTableView", 0x00C4ABE0u, {}},
        {"AccordionWidget", "QWidget", 0x00C4AC10u, {
            {"currentChanged", "signal", "void", "int index", 1u},
            {"resized", "signal", "void", "", 0u},
            {"setCurrentIndex", "slot", "void", "int index", 1u},
            {"onButtonClicked", "slot", "void", "", 0u},
        }},
        {"Dialog", "QDialog", 0x00C4AC40u, {}},
    };
    return table;
}
const AppClassMeta* AppClasses::find(const std::string& name) noexcept {
    const auto& t = all();
    for (const auto& c : t) if (name == c.name) return &c;
    return nullptr;
}
const AppMethodMeta* AppClasses::findMethod(const std::string& className, const std::string& methodName) noexcept {
    const AppClassMeta* c = find(className);
    if (!c) return nullptr;
    for (const auto& m : c->methods) if (methodName == m.name) return &m;
    return nullptr;
}
std::size_t AppClasses::signalCount() noexcept {
    std::size_t count = 0;
    for (const auto& c : all()) for (const auto& m : c.methods) if (std::string(m.kind) == "signal") ++count;
    return count;
}
std::size_t AppClasses::slotCount() noexcept {
    std::size_t count = 0;
    for (const auto& c : all()) for (const auto& m : c.methods) if (std::string(m.kind) == "slot") ++count;
    return count;
}
GuiApplication::GuiApplication() : BaseObject("Application") {}
void GuiApplication::loadFile(const std::string& path) {
    log_.push_back("loadFile:" + path);
    window_.loadFile(path);
}
bool GuiApplication::notify(NotificationType type, const std::string& message) {
    log_.push_back(message);
    window_.notify(type, this, message);
    return true;
}
}
