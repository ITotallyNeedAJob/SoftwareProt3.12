#include <string>
#include "scripts.hpp"
#include <cctype>
#include <cstring>
#include <limits>
namespace vmpclone {
namespace {
const ScriptEvidence kEvidence[] = {
    {"E01", "image", 0x1D31C80,
     "244c756156657273696f6e3a204c756120352e332e342020436f707972696768742028432920313939342d32303137204c75612e6f72672c205055432d52696f2024244c7561417574686f72733a20522e204965727573616c696d736368792c",
     "Lua runtime banner: Lua 5.3.4, Copyright 1994-2017 Lua.org, PUC-Rio"},
    {"E02", "image", 0x1D33944,
     "4c756120352e330074687265616420657870656374656400746f6f206d616e79",
     "_VERSION == \"Lua 5.3\""},
    {"E03", "image", 0x1D34D00,
     "6c75616f70656e5f257300000a096e6f206d6f64756c65202725732720696e20",
     "Lua C-module loader template luaopen_%s"},
    {"E04", "image", 0x1D32030,
     "50414e49433a20756e70726f746563746564206572726f7220696e2063616c6c20746f204c75612041504920282573290a000000636f726520616e64206c696272617279206861766520696e636f6d70",
     "Lua unprotected-error panic format"},
    {"E05", "image", 0xCCC134,
     "4f6e4265666f7265436f6d70696c6174696f6e004f6e4166746572436f6d70696c6174696f6e00004f6e4265666f72655361766546696c65000000004f6e41667465725361766546696c65004f6e4265666f72655061636b46696c6500000000",
     "Four observed hook names, contiguous string table"},
    {"E06", "image", 0xCCC180,
     "4f6e4265666f72655061636b46696c6500000000536372697074206572726f72",
     "Fifth hook OnBeforePackFile followed by Script error prefix"},
    {"E07", "image", 0xCCC194,
     "536372697074206572726f723a200000756e6b6e6f776e20657863657074696f",
     "Engine script-error diagnostic prefix"},
    {"E08", "image", 0xCCBE64,
     "736574456e7669726f6e6d656e745661726961626c650000636f6d6d616e644c696e65006f70656e4c696200696e7075",
     "vmprotect.setEnvironmentVariable, commandLine, openLib"},
    {"E09", "image", 0xCCBE88,
     "6f70656e4c696200696e70757446696c",
     "openLib binding"},
    {"E10", "image", 0xCC9CB8,
     "67657446756e6374696f6e005f5f676300000000616269006572726f7220696e",
     "library:getFunction, __gc, abi (libffi-backed call)"},
    {"E11", "image", 0xCCBF6C,
     "6f757470757441726368697465637475726500006c6963656e736573000000007072696e74000000766d70726f746563",
     "outputArchitecture, licenses, print, vmprotect global"},
    {"E12", "image", 0xCC9DF4,
     "636f756e740000006974656d00000000636c65617200000064657374726f7900",
     "Collection members count, item, clear, destroy"},
    {"E13", "image", 0xCC9E90,
     "7365676d656e74730000000073656374696f6e7300000000636f6d6d616e647300000000696d706f727473006578706f727473007265736f757263657300000072656c6f637300006d617046756e6374",
     "Model collections segments, sections, commands, imports, exports, resources, relocs, mapFunctions"},
    {"E14", "image", 0xCC9FC0,
     "6f666673657400007365676d656e74006974656d4279547970650000747970650000000073657441646472657373000073657453697a6500494d4147455f4449",
     "offset, segment, itemByType, type, setAddress, setSize, IMAGE_DI... constants"},
    {"E15", "image", 0xCCA460,
     "52545f52434441544100000052545f4d4553534147455441424c450052545f47524f55505f435552534f520052545f47",
     "RT_RCDATA and neighbouring resource-type constants"},
    {"E16", "image", 0xCC175C,
     "496e76616c6964506172616d6574657256616c7565000000496e76616c696450",
     "InvalidParameterValue (malformed-script error class)"},
    {"E17", "image", 0xCBECF8,
     "5363726970740000436f756e74000000436865636b4b65726e656c4d6f646544",
     "Script object category in the object-type table"},
    {"E18", "image", 0xCC9FF8,
     "494d4147455f4449524543544f52595f454e5452595f4558504f5254",
     "IMAGE_DIRECTORY_ENTRY_* constant family"},
    {"E19", "image", 0xCCA1C4,
     "494d4147455f53434e5f434e545f434f4445",
     "IMAGE_SCN_* constant family"},
    {"E20", "image", 0xCCA2C4,
     "494d4147455f444c4c4348415241435445524953544943535f44594e414d49435f42415345",
     "IMAGE_DLLCHARACTERISTICS_* constant family"},
    {"E21", "image", 0xCCBFE8,
     "7075626c6963457870",
     "License-object member family (publicExp, privateExp, modulus, ...)"},
    {"E22", "image", 0xCC9B00,
     "5f5f6d6574617461626c65",
     "Lua metamethod family bound on userdata (__index, __gc, __call, ...)"},
    {"F01", "Scripts/Script Events/Project1.exe.vmp", 0,
     "CDATA:function OnBeforeCompilation/OnAfterCompilation/OnAfterSaveFile; print()",
     "Three event hooks declared in source order; print literal equals hook name"},
    {"F02", "Scripts/Delphi Resources/Project1.exe.vmp", 0,
     "CDATA:OnBeforeSaveFile; itemByType(PE.RT_RCDATA); itemByName; destroy(); table.insert PACKAGEINFO,DVCLAL",
     "Resource deletion script and its two literal resource names"},
    {"F03", "SCRIPT-ENV", 0,
     "CDATA:setEnvironmentVariable(MYVAR,output); OutputFileName=%MYVAR%.exe",
     "Environment variable set by script and consumed by OutputFileName template"},
    {"F04", "SCRIPT-DLL", 0,
     "CDATA:openLib(user32.dll); getFunction(MessageBoxA); MessageBox(...)",
     "External library binding and libffi argument descriptor"},
    {"F05", "SCRIPT-RSN", 0,
     "CDATA:GetRandomSectionName; segments():count(); item(i); name(); setName(name)",
     "Segment rename script; random names are generated by string.char/math.random"},
    {"F06", "shipped tests/fixtures/real_capture.hpp", 0,
     "3c215b43444154415b66756e6374696f6e204f6e4265666f72655361766546696c65",
     "script fixture: CDATA beginning at recorded offset 0x224"},
    {"F07", "shipped tests/fixtures/real_capture.hpp", 0,
     "3c215b43444154415b66756e6374696f6e204f6e4265666f72655361766546696c65",
     "script fixture: same Delphi Resources body, second capture"},
    {"F08", "SCRIPT-CLONE", 0,
     "CDATA:local s = \"unclosed",
     "Malformed-script fixture: unterminated double-quoted literal"},
    {"C01", "SCRIPT-SRC", 0, "script_lines",
     "Line walk: trimmed lines numbered from one; trailing empty segment kept"},
    {"C02", "SCRIPT-SRC", 0, "literals",
     "Literal scan: single and double quotes, backslash consumes next byte"},
    {"C03", "SCRIPT-SRC", 0, "script_event_hooks",
     "Hook detection via `function OnXxx(` declarations in source order"},
    {"C04", "SCRIPT-SRC", 0, "script_api_calls",
     "Ten observable call categories preserved verbatim"},
    {"C05", "SCRIPT-SRC", 0, "random_section_name",
     "Deterministic section-name token for the product's random section name"},
    {"C06", "SCRIPT-SRC", 0, "script_event_lines",
     "Ordered log-line rendering for print/env/resource/section effects"},
    {"C07", "SCRIPT-SRC", 0, "script_environment / script_is_malformed",
     "NAME=VALUE extraction and odd-quote malformed check"},
};
const std::size_t kEvidenceCount = sizeof(kEvidence) / sizeof(kEvidence[0]);
const ScriptBinding kBindings[] = {
    {"lua", "__metatable", "E22"}, {"lua", "__index", "E22"},
    {"lua", "tostring", "E22"}, {"lua", "__add", "E22"},
    {"lua", "__sub", "E22"}, {"lua", "__mul", "E22"},
    {"lua", "__div", "E22"}, {"lua", "__mod", "E22"},
    {"lua", "__unm", "E22"}, {"lua", "__pow", "E22"},
    {"lua", "__band", "E22"}, {"lua", "__bor", "E22"},
    {"lua", "__bxor", "E22"}, {"lua", "__bnot", "E22"},
    {"lua", "__shr", "E22"}, {"lua", "__shl", "E22"},
    {"lua", "__eq", "E22"}, {"lua", "__lt", "E22"},
    {"lua", "__le", "E22"}, {"lua", "__tostring", "E22"},
    {"lua", "day", "E22"}, {"lua", "month", "E22"}, {"lua", "year", "E22"},
    {"lua", "luaopen_%s", "E03"},
    {"vmprotect", "core", "E11"}, {"vmprotect", "extractFilePath", "E08"},
    {"vmprotect", "extractFileName", "E08"}, {"vmprotect", "extractFileExt", "E08"},
    {"vmprotect", "expandEnvironmentVariables", "E08"},
    {"vmprotect", "setEnvironmentVariable", "E08"},
    {"vmprotect", "commandLine", "E08"}, {"vmprotect", "openLib", "E09"},
    {"vmprotect", "inputFile", "E08"}, {"vmprotect", "inputFileName", "E08"},
    {"vmprotect", "outputFile", "E08"}, {"vmprotect", "outputFileName", "E08"},
    {"vmprotect", "setOutputFileName", "E08"},
    {"vmprotect", "projectFileName", "E08"}, {"vmprotect", "watermarks", "E08"},
    {"vmprotect", "watermarkName", "E08"}, {"vmprotect", "setWatermarkName", "E08"},
    {"vmprotect", "setOptions", "E08"}, {"vmprotect", "vmSectionName", "E08"},
    {"vmprotect", "setVMSectionName", "E08"}, {"vmprotect", "saveProject", "E08"},
    {"vmprotect", "inputArchitecture", "E08"},
    {"vmprotect", "outputArchitecture", "E11"},
    {"vmprotect", "licenses", "E11"}, {"vmprotect", "print", "E11"},
    {"vmprotect", "vmprotect", "E11"},
    {"option", "Pack", "E21"}, {"option", "CheckDebugger", "E21"},
    {"option", "CheckVirtualMachine", "E21"}, {"option", "StripFixups", "E21"},
    {"option", "CETCompat", "E21"},
    {"library", "name", "E10"}, {"library", "address", "E10"},
    {"library", "close", "E10"}, {"library", "getFunction", "E10"},
    {"library", "__gc", "E10"}, {"library", "abi", "E10"},
    {"abi", "Byte", "E10"}, {"abi", "Word", "E10"}, {"abi", "DWord", "E10"},
    {"abi", "QWord", "E10"}, {"abi", "TByte", "E10"}, {"abi", "OWord", "E10"},
    {"abi", "FWord", "E10"}, {"abi", "Data", "E10"},
    {"collection", "count", "E12"}, {"collection", "item", "E12"},
    {"collection", "clear", "E12"}, {"collection", "destroy", "E12"},
    {"collection", "format", "E12"}, {"collection", "size", "E12"},
    {"collection", "seek", "E12"}, {"collection", "tell", "E12"},
    {"collection", "write", "E12"}, {"collection", "flush", "E12"},
    {"collection", "read", "E12"}, {"collection", "file", "E12"},
    {"collection", "addressSeek", "E13"}, {"collection", "itemByAddress", "E13"},
    {"collection", "itemByName", "E13"}, {"collection", "itemByType", "E14"},
    {"file", "entryPoint", "E13"}, {"file", "imageBase", "E13"},
    {"file", "cpuAddressSize", "E13"}, {"file", "dllCharacteristics", "E13"},
    {"file", "segments", "E13"}, {"file", "sections", "E13"},
    {"file", "commands", "E13"}, {"file", "imports", "E13"},
    {"file", "exports", "E13"}, {"file", "resources", "E13"},
    {"file", "relocs", "E13"}, {"file", "mapFunctions", "E13"},
    {"file", "folders", "E13"},
    {"segment", "memoryType", "E13"}, {"segment", "setName", "E13"},
    {"segment", "physicalOffset", "E13"}, {"segment", "physicalSize", "E13"},
    {"segment", "flags", "E13"},
    {"segment", "excludedFromPacking", "E13"},
    {"segment", "setExcludedFromPacking", "E13"},
    {"segment", "excludedFromMemoryProtection", "E13"},
    {"segment", "setExcludedFromMemoryProtection", "E13"},
    {"resource", "offset", "E14"}, {"resource", "segment", "E14"},
    {"resource", "type", "E14"}, {"resource", "setAddress", "E14"},
    {"resource", "setSize", "E14"}, {"resource", "destroy", "E12"},
    {"flag", "BeginMarker", "E10"}, {"flag", "FunctionMarker", "E10"},
    {"flag", "InverseFlag", "E10"}, {"flag", "LockPrefix", "E10"},
    {"flag", "VexPrefix", "E10"}, {"flag", "Far", "E10"},
    {"flag", "Breaked", "E10"}, {"flag", "ClearOriginalCode", "E10"},
    {"flag", "NeedCompile", "E10"}, {"flag", "CreateNewBlock", "E10"},
    {"license", "publicExp", "E21"}, {"license", "privateExp", "E21"},
    {"license", "modulus", "E21"}, {"license", "keyLength", "E21"},
    {"license", "hash", "E21"}, {"license", "itemBySerialNumber", "E21"},
    {"license", "importLicense", "E21"}, {"license", "customerName", "E21"},
    {"license", "customerEmail", "E21"}, {"license", "expireDate", "E21"},
    {"license", "hwid", "E21"}, {"license", "runningTimeLimit", "E21"},
    {"license", "maxBuild", "E21"}, {"license", "maxBuildDate", "E21"},
    {"license", "userData", "E21"}, {"license", "date", "E21"},
    {"license", "orderRef", "E21"}, {"license", "comments", "E21"},
    {"license", "serialNumber", "E21"}, {"license", "blocked", "E21"},
    {"license", "setBlocked", "E21"}, {"license", "Load", "E21"},
    {"license", "Register", "E21"}, {"license", "Install", "E21"},
    {"license", "fileName", "E21"}, {"license", "action", "E21"},
    {"license", "setFileName", "E21"}, {"license", "setAction", "E21"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_EXPORT", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_IMPORT", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_RESOURCE", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_EXCEPTION", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_SECURITY", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_BASERELOC", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_DEBUG", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_ARCHITECTURE", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_TLS", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_BOUND_IMPORT", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_IAT", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT", "E18"},
    {"constant", "IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR", "E18"},
    {"constant", "IMAGE_SCN_CNT_CODE", "E19"},
    {"constant", "IMAGE_SCN_CNT_INITIALIZED_DATA", "E19"},
    {"constant", "IMAGE_SCN_CNT_UNINITIALIZED_DATA", "E19"},
    {"constant", "IMAGE_SCN_MEM_DISCARDABLE", "E19"},
    {"constant", "IMAGE_SCN_MEM_NOT_CACHED", "E19"},
    {"constant", "IMAGE_SCN_MEM_NOT_PAGED", "E19"},
    {"constant", "IMAGE_SCN_MEM_SHARED", "E19"},
    {"constant", "IMAGE_SCN_MEM_EXECUTE", "E19"},
    {"constant", "IMAGE_SCN_MEM_READ", "E19"},
    {"constant", "IMAGE_SCN_MEM_WRITE", "E19"},
    {"constant", "IMAGE_DLLCHARACTERISTICS_DYNAMIC_BASE", "E20"},
    {"constant", "IMAGE_DLLCHARACTERISTICS_FORCE_INTEGRITY", "E20"},
    {"constant", "IMAGE_DLLCHARACTERISTICS_NX_COMPAT", "E20"},
    {"constant", "IMAGE_DLLCHARACTERISTICS_NO_ISOLATION", "E20"},
    {"constant", "IMAGE_DLLCHARACTERISTICS_NO_SEH", "E20"},
    {"constant", "IMAGE_DLLCHARACTERISTICS_NO_BIND", "E20"},
    {"constant", "IMAGE_DLLCHARACTERISTICS_WDM_DRIVER", "E20"},
    {"constant", "IMAGE_DLLCHARACTERISTICS_TERMINAL_SERVER_AWARE", "E20"},
    {"constant", "RT_CURSOR", "E15"}, {"constant", "RT_BITMAP", "E15"},
    {"constant", "RT_ICON", "E15"}, {"constant", "RT_MENU", "E15"},
    {"constant", "RT_DIALOG", "E15"}, {"constant", "RT_STRING", "E15"},
    {"constant", "RT_FONTDIR", "E15"}, {"constant", "RT_FONT", "E15"},
    {"constant", "RT_ACCELERATOR", "E15"}, {"constant", "RT_RCDATA", "E15"},
    {"constant", "RT_MESSAGETABLE", "E15"},
    {"constant", "RT_GROUP_CURSOR", "E15"}, {"constant", "RT_GROUP_ICON", "E15"},
    {"constant", "RT_VERSION", "E15"}, {"constant", "RT_DLGINCLUDE", "E15"},
    {"constant", "RT_PLUGPLAY", "E15"}, {"constant", "RT_VXD", "E15"},
    {"constant", "RT_ANICURSOR", "E15"}, {"constant", "RT_ANIICON", "E15"},
    {"constant", "RT_HTML", "E15"}, {"constant", "RT_MANIFEST", "E15"},
    {"host", "Script", "E17"}, {"host", "Script error: ", "E07"},
    {"host", "InvalidParameterValue", "E16"},
};
const std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);
bool is_ident_char(unsigned char ch) noexcept {
    return std::isalnum(ch) != 0 || ch == '_';
}
bool contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}
bool escaped_at(const std::string& text, std::size_t index) {
    std::size_t slashes = 0;
    while (index > 0 && text[index - 1u] == '\\') {
        ++slashes;
        --index;
    }
    return (slashes % 2u) == 1u;
}
std::string quoted(const std::string& value) { return "\"" + value + "\""; }
std::string literal_at(const std::vector<std::string>& values,
                       std::size_t index) {
    return index < values.size() ? values[index] : std::string();
}
bool has_call(const std::string& line, const char* token) {
    const std::size_t n = std::strlen(token);
    std::size_t pos = 0;
    while (pos < line.size()) {
        const std::size_t found = line.find(token, pos);
        if (found == std::string::npos) {
            return false;
        }
        const bool left_ok =
            found == 0u || !is_ident_char(static_cast<unsigned char>(line[found - 1u]));
        std::size_t after = found + n;
        while (after < line.size() &&
               (line[after] == ' ' || line[after] == '\t')) {
            ++after;
        }
        if (left_ok && after < line.size() && line[after] == '(') {
            return true;
        }
        pos = found + n;
    }
    return false;
}
std::string random_section_name(std::size_t index) {
    if (index >= 9999u) {
        return ".srn" + std::to_string(index + 1u);
    }
    const unsigned ordinal = static_cast<unsigned>(index) + 1u;
    std::string name = ".srn";
    if (ordinal < 10u) {
        name += "000";
    } else if (ordinal < 100u) {
        name += "00";
    } else if (ordinal < 1000u) {
        name += "0";
    }
    name += std::to_string(ordinal);
    return name;
}
struct CallToken {
    const char* token;
    ScriptApiCall::Kind kind;
};
const CallToken kCallTokens[] = {
    {"setEnvironmentVariable", ScriptApiCall::Kind::SetEnvironmentVariable},
    {"openLib", ScriptApiCall::Kind::OpenLib},
    {"getFunction", ScriptApiCall::Kind::GetFunction},
    {"outputArchitecture", ScriptApiCall::Kind::OutputArchitecture},
    {"segments", ScriptApiCall::Kind::Segments},
    {"setName", ScriptApiCall::Kind::SetName},
    {"itemByType", ScriptApiCall::Kind::ItemByType},
    {"itemByName", ScriptApiCall::Kind::ItemByName},
    {"itemByAddress", ScriptApiCall::Kind::ItemByAddress},
    {"destroy", ScriptApiCall::Kind::Destroy},
    {"MessageBox", ScriptApiCall::Kind::MessageBox},
    {"print", ScriptApiCall::Kind::Print},
    {"core", ScriptApiCall::Kind::Core},
    {"inputArchitecture", ScriptApiCall::Kind::InputArchitecture},
    {"saveProject", ScriptApiCall::Kind::SaveProject},
    {"setOutputFileName", ScriptApiCall::Kind::SetOutputFileName},
    {"extractFilePath", ScriptApiCall::Kind::ExtractFilePath},
    {"extractFileName", ScriptApiCall::Kind::ExtractFileName},
    {"extractFileExt", ScriptApiCall::Kind::ExtractFileExt},
    {"expandEnvironmentVariables", ScriptApiCall::Kind::ExpandEnvironmentVariables},
    {"commandLine", ScriptApiCall::Kind::CommandLine},
    {"inputFile", ScriptApiCall::Kind::InputFile},
    {"inputFileName", ScriptApiCall::Kind::InputFileName},
    {"outputFile", ScriptApiCall::Kind::OutputFile},
    {"outputFileName", ScriptApiCall::Kind::OutputFileName},
    {"projectFileName", ScriptApiCall::Kind::ProjectFileName},
    {"watermarks", ScriptApiCall::Kind::Watermarks},
    {"watermarkName", ScriptApiCall::Kind::WatermarkName},
    {"setWatermarkName", ScriptApiCall::Kind::SetWatermarkName},
    {"setOptions", ScriptApiCall::Kind::SetOptions},
    {"vmSectionName", ScriptApiCall::Kind::VmSectionName},
    {"setVMSectionName", ScriptApiCall::Kind::SetVMSectionName},
    {"licenses", ScriptApiCall::Kind::Licenses},
    {"count", ScriptApiCall::Kind::Count},
    {"item", ScriptApiCall::Kind::Item},
    {"sections", ScriptApiCall::Kind::Sections},
    {"imports", ScriptApiCall::Kind::Imports},
    {"exports", ScriptApiCall::Kind::Exports},
    {"relocs", ScriptApiCall::Kind::Relocs},
    {"mapFunctions", ScriptApiCall::Kind::MapFunctions},
    {"folders", ScriptApiCall::Kind::Folders},
    {"clear", ScriptApiCall::Kind::Clear},
    {"format", ScriptApiCall::Kind::Format},
    {"size", ScriptApiCall::Kind::Size},
    {"seek", ScriptApiCall::Kind::Seek},
    {"tell", ScriptApiCall::Kind::Tell},
    {"write", ScriptApiCall::Kind::Write},
    {"flush", ScriptApiCall::Kind::Flush},
    {"read", ScriptApiCall::Kind::Read},
    {"file", ScriptApiCall::Kind::File},
    {"entryPoint", ScriptApiCall::Kind::EntryPoint},
    {"imageBase", ScriptApiCall::Kind::ImageBase},
    {"cpuAddressSize", ScriptApiCall::Kind::CpuAddressSize},
    {"dllCharacteristics", ScriptApiCall::Kind::DllCharacteristics},
    {"addressSeek", ScriptApiCall::Kind::AddressSeek},
    {"memoryType", ScriptApiCall::Kind::MemoryType},
    {"physicalOffset", ScriptApiCall::Kind::PhysicalOffset},
    {"physicalSize", ScriptApiCall::Kind::PhysicalSize},
    {"flags", ScriptApiCall::Kind::Flags},
    {"excludedFromPacking", ScriptApiCall::Kind::ExcludedFromPacking},
    {"setExcludedFromPacking", ScriptApiCall::Kind::SetExcludedFromPacking},
    {"excludedFromMemoryProtection", ScriptApiCall::Kind::ExcludedFromMemoryProtection},
    {"setExcludedFromMemoryProtection", ScriptApiCall::Kind::SetExcludedFromMemoryProtection},
    {"setAddress", ScriptApiCall::Kind::SetAddress},
    {"setSize", ScriptApiCall::Kind::SetSize},
    {"type", ScriptApiCall::Kind::Type},
    {"name", ScriptApiCall::Kind::Name},
    {"close", ScriptApiCall::Kind::Close},
    {"abi", ScriptApiCall::Kind::Unknown},
    {"tostring", ScriptApiCall::Kind::Unknown},
};
const std::size_t kCallTokenCount = sizeof(kCallTokens) / sizeof(kCallTokens[0]);
const CallToken kPreciseOnlyTokens[] = {
    {"resources", ScriptApiCall::Kind::Resources},
};
const std::size_t kPreciseOnlyTokenCount =
    sizeof(kPreciseOnlyTokens) / sizeof(kPreciseOnlyTokens[0]);
bool legacy_kind(ScriptApiCall::Kind kind, ScriptApiCall::Kind* out) {
    switch (kind) {
        case ScriptApiCall::Kind::SetEnvironmentVariable:
        case ScriptApiCall::Kind::OpenLib:
        case ScriptApiCall::Kind::GetFunction:
        case ScriptApiCall::Kind::OutputArchitecture:
        case ScriptApiCall::Kind::Segments:
        case ScriptApiCall::Kind::SetName:
        case ScriptApiCall::Kind::Destroy:
        case ScriptApiCall::Kind::MessageBox:
        case ScriptApiCall::Kind::Print:
            *out = kind;
            return true;
        case ScriptApiCall::Kind::ItemByType:
        case ScriptApiCall::Kind::ItemByName:
            *out = ScriptApiCall::Kind::Resources;
            return true;
        default:
            return false;
    }
}
std::vector<ScriptApiCall> scan_calls(const std::string& script, bool precise) {
    std::vector<ScriptApiCall> calls;
    for (const ScriptLine& line : script_lines(script)) {
        const std::vector<std::string> values = script_literals(line.text);
        for (std::size_t table = 0u; table < 2u; ++table) {
            if (table == 1u && !precise) {
                continue;
            }
            const CallToken* tokens = table == 0u ? kCallTokens : kPreciseOnlyTokens;
            const std::size_t count = table == 0u ? kCallTokenCount : kPreciseOnlyTokenCount;
            for (std::size_t i = 0; i < count; ++i) {
                if (!has_call(line.text, tokens[i].token)) {
                    continue;
                }
                ScriptApiCall call;
                call.kind = tokens[i].kind;
                call.line = line.number;
                call.first = literal_at(values, 0u);
                call.second = literal_at(values, 1u);
                if (!precise) {
                    ScriptApiCall::Kind legacy = ScriptApiCall::Kind::Unknown;
                    if (!legacy_kind(call.kind, &legacy)) {
                        continue;
                    }
                    call.kind = legacy;
                } else if (call.kind == ScriptApiCall::Kind::Unknown) {
                    continue;
                }
                calls.push_back(call);
            }
        }
    }
    return calls;
}
std::string_view attribute_value(std::string_view xml, std::string_view tag,
                                 std::string_view attribute) {
    const std::size_t tag_pos = xml.find(tag);
    if (tag_pos == std::string_view::npos) {
        return {};
    }
    const std::size_t open_end = xml.find('>', tag_pos);
    if (open_end == std::string_view::npos) {
        return {};
    }
    const std::string_view head = xml.substr(tag_pos, open_end - tag_pos);
    const std::size_t attr_pos = head.find(attribute);
    if (attr_pos == std::string_view::npos) {
        return {};
    }
    const std::size_t eq = head.find('=', attr_pos + attribute.size());
    if (eq == std::string_view::npos || eq + 1u >= head.size()) {
        return {};
    }
    const char quote = head[eq + 1u];
    if (quote != '"' && quote != '\'') {
        return {};
    }
    const std::size_t begin = eq + 2u;
    const std::size_t end = head.find(quote, begin);
    if (end == std::string_view::npos) {
        return {};
    }
    return head.substr(begin, end - begin);
}
}
std::size_t script_evidence_count() noexcept { return kEvidenceCount; }
ScriptEvidence script_evidence(std::size_t index) noexcept {
    if (index >= kEvidenceCount) {
        return kEvidence[0];
    }
    return kEvidence[index];
}
const ScriptEvidence* script_evidence_find(const char* id) noexcept {
    if (id == nullptr) {
        return nullptr;
    }
    for (std::size_t i = 0; i < kEvidenceCount; ++i) {
        if (std::strcmp(kEvidence[i].id, id) == 0) {
            return &kEvidence[i];
        }
    }
    return nullptr;
}
LuaRuntimeInfo lua_runtime_info() noexcept {
    LuaRuntimeInfo info;
    info.version = "$LuaVersion: Lua 5.3.4  Copyright (C) 1994-2017 Lua.org, PUC-Rio";
    info.version_rva = 0x1D31C80u;
    info.short_version = "Lua 5.3";
    info.short_version_rva = 0x1D33944u;
    info.loader_template = "luaopen_%s";
    info.loader_template_rva = 0x1D34D00u;
    info.panic_format = "PANIC: unprotected error in call to Lua API (%s)";
    info.panic_format_rva = 0x1D32030u;
    return info;
}
bool lua_runtime_is_534() noexcept {
    const LuaRuntimeInfo info = lua_runtime_info();
    return std::strncmp(info.version, "$LuaVersion: Lua 5.3.4", 22u) == 0 &&
           std::strcmp(info.short_version, "Lua 5.3") == 0 &&
           std::strcmp(info.loader_template, "luaopen_%s") == 0 &&
           std::strstr(info.panic_format, "Lua API (%s)") != nullptr;
}
const char* script_event_name(ScriptEvent event) noexcept {
    switch (event) {
        case ScriptEvent::OnBeforeCompilation: return "OnBeforeCompilation";
        case ScriptEvent::OnAfterCompilation:  return "OnAfterCompilation";
        case ScriptEvent::OnBeforeSaveFile:    return "OnBeforeSaveFile";
        case ScriptEvent::OnAfterSaveFile:     return "OnAfterSaveFile";
        case ScriptEvent::OnBeforePackFile:    return "OnBeforePackFile";
    }
    return "";
}
ScriptEvent script_event_from_name(std::string_view name, bool* found) noexcept {
    static constexpr ScriptEvent kEvents[] = {
        ScriptEvent::OnBeforeCompilation,
        ScriptEvent::OnAfterCompilation,
        ScriptEvent::OnBeforeSaveFile,
        ScriptEvent::OnAfterSaveFile,
        ScriptEvent::OnBeforePackFile,
    };
    if (found != nullptr) {
        *found = false;
    }
    for (ScriptEvent event : kEvents) {
        if (name == script_event_name(event)) {
            if (found != nullptr) {
                *found = true;
            }
            return event;
        }
    }
    return ScriptEvent::OnBeforeCompilation;
}
std::vector<ScriptEvent> script_event_hooks(const std::string& script) {
    static constexpr ScriptEvent kHooks[] = {
        ScriptEvent::OnBeforeCompilation,
        ScriptEvent::OnAfterCompilation,
        ScriptEvent::OnBeforeSaveFile,
        ScriptEvent::OnAfterSaveFile,
        ScriptEvent::OnBeforePackFile,
    };
    std::vector<ScriptEvent> hooks;
    for (const ScriptLine& line : script_lines(script)) {
        if (!contains(line.text, "function ")) {
            continue;
        }
        for (ScriptEvent hook : kHooks) {
            const std::string declaration =
                std::string("function ") + script_event_name(hook) + "(";
            if (contains(line.text, declaration)) {
                hooks.push_back(hook);
            }
        }
    }
    return hooks;
}
std::vector<ScriptEvent> script_event_phase_order() {
    return {
        ScriptEvent::OnBeforeCompilation,
        ScriptEvent::OnAfterCompilation,
        ScriptEvent::OnBeforeSaveFile,
        ScriptEvent::OnAfterSaveFile,
        ScriptEvent::OnBeforePackFile,
    };
}
std::string script_trim(std::string_view text) {
    const std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string_view::npos) {
        return std::string();
    }
    const std::size_t last = text.find_last_not_of(" \t\r\n");
    return std::string(text.substr(first, last - first + 1u));
}
std::vector<ScriptLine> script_lines(const std::string& script) {
    std::vector<ScriptLine> out;
    std::size_t start = 0;
    std::size_t number = 1;
    while (start <= script.size()) {
        const std::size_t end = script.find('\n', start);
        const std::size_t length =
            end == std::string::npos ? std::string::npos : end - start;
        out.push_back(ScriptLine{
            number++, script_trim(std::string_view(script).substr(start, length))});
        if (end == std::string::npos) {
            break;
        }
        start = end + 1u;
    }
    return out;
}
std::string_view script_cdata(std::string_view project_xml) {
    const std::size_t script_pos = project_xml.find("<Script");
    if (script_pos == std::string_view::npos) {
        return {};
    }
    const std::size_t begin_tag = project_xml.find("<![CDATA[", script_pos);
    if (begin_tag == std::string_view::npos) {
        return {};
    }
    const std::size_t body = begin_tag + 9u;
    const std::size_t end_tag = project_xml.find("]]>", body);
    if (end_tag == std::string_view::npos) {
        return {};
    }
    return project_xml.substr(body, end_tag - body);
}
std::string script_from_project(std::string_view project_xml) {
    return std::string(script_cdata(project_xml));
}
bool script_included_in_compilation(std::string_view project_xml) {
    const std::string_view value =
        attribute_value(project_xml, "<Script", "IncludedInCompilation");
    return value == "true" || value == "True" || value == "1";
}
std::string script_output_file_template(std::string_view project_xml) {
    return std::string(
        attribute_value(project_xml, "<Protection", "OutputFileName"));
}
std::vector<std::string> script_literals(const std::string& line) {
    std::vector<std::string> values;
    std::size_t i = 0;
    while (i < line.size()) {
        const char quote = line[i];
        if (quote != '"' && quote != '\'') {
            ++i;
            continue;
        }
        if (escaped_at(line, i)) {
            ++i;
            continue;
        }
        std::string value;
        ++i;
        while (i < line.size() && line[i] != quote) {
            if (line[i] == '\\' && i + 1u < line.size()) {
                ++i;
            }
            value.push_back(line[i]);
            ++i;
        }
        if (i < line.size()) {
            ++i;
        }
        values.push_back(value);
    }
    return values;
}
const char* script_api_kind_name(ScriptApiCall::Kind kind) noexcept {
    switch (kind) {
        case ScriptApiCall::Kind::SetEnvironmentVariable: return "setEnvironmentVariable";
        case ScriptApiCall::Kind::OpenLib: return "openLib";
        case ScriptApiCall::Kind::GetFunction: return "getFunction";
        case ScriptApiCall::Kind::OutputArchitecture: return "outputArchitecture";
        case ScriptApiCall::Kind::Segments: return "segments";
        case ScriptApiCall::Kind::SetName: return "setName";
        case ScriptApiCall::Kind::Resources: return "resources";
        case ScriptApiCall::Kind::Destroy: return "destroy";
        case ScriptApiCall::Kind::MessageBox: return "MessageBox";
        case ScriptApiCall::Kind::Print: return "print";
        case ScriptApiCall::Kind::Core: return "core";
        case ScriptApiCall::Kind::InputArchitecture: return "inputArchitecture";
        case ScriptApiCall::Kind::SaveProject: return "saveProject";
        case ScriptApiCall::Kind::SetOutputFileName: return "setOutputFileName";
        case ScriptApiCall::Kind::ExtractFilePath: return "extractFilePath";
        case ScriptApiCall::Kind::ExtractFileName: return "extractFileName";
        case ScriptApiCall::Kind::ExtractFileExt: return "extractFileExt";
        case ScriptApiCall::Kind::ExpandEnvironmentVariables: return "expandEnvironmentVariables";
        case ScriptApiCall::Kind::CommandLine: return "commandLine";
        case ScriptApiCall::Kind::InputFile: return "inputFile";
        case ScriptApiCall::Kind::InputFileName: return "inputFileName";
        case ScriptApiCall::Kind::OutputFile: return "outputFile";
        case ScriptApiCall::Kind::OutputFileName: return "outputFileName";
        case ScriptApiCall::Kind::ProjectFileName: return "projectFileName";
        case ScriptApiCall::Kind::Watermarks: return "watermarks";
        case ScriptApiCall::Kind::WatermarkName: return "watermarkName";
        case ScriptApiCall::Kind::SetWatermarkName: return "setWatermarkName";
        case ScriptApiCall::Kind::SetOptions: return "setOptions";
        case ScriptApiCall::Kind::VmSectionName: return "vmSectionName";
        case ScriptApiCall::Kind::SetVMSectionName: return "setVMSectionName";
        case ScriptApiCall::Kind::Licenses: return "licenses";
        case ScriptApiCall::Kind::Count: return "count";
        case ScriptApiCall::Kind::Item: return "item";
        case ScriptApiCall::Kind::ItemByAddress: return "itemByAddress";
        case ScriptApiCall::Kind::ItemByName: return "itemByName";
        case ScriptApiCall::Kind::ItemByType: return "itemByType";
        case ScriptApiCall::Kind::Sections: return "sections";
        case ScriptApiCall::Kind::Imports: return "imports";
        case ScriptApiCall::Kind::Exports: return "exports";
        case ScriptApiCall::Kind::Relocs: return "relocs";
        case ScriptApiCall::Kind::MapFunctions: return "mapFunctions";
        case ScriptApiCall::Kind::Folders: return "folders";
        case ScriptApiCall::Kind::Clear: return "clear";
        case ScriptApiCall::Kind::Format: return "format";
        case ScriptApiCall::Kind::Size: return "size";
        case ScriptApiCall::Kind::Seek: return "seek";
        case ScriptApiCall::Kind::Tell: return "tell";
        case ScriptApiCall::Kind::Write: return "write";
        case ScriptApiCall::Kind::Flush: return "flush";
        case ScriptApiCall::Kind::Read: return "read";
        case ScriptApiCall::Kind::File: return "file";
        case ScriptApiCall::Kind::EntryPoint: return "entryPoint";
        case ScriptApiCall::Kind::ImageBase: return "imageBase";
        case ScriptApiCall::Kind::CpuAddressSize: return "cpuAddressSize";
        case ScriptApiCall::Kind::DllCharacteristics: return "dllCharacteristics";
        case ScriptApiCall::Kind::AddressSeek: return "addressSeek";
        case ScriptApiCall::Kind::MemoryType: return "memoryType";
        case ScriptApiCall::Kind::PhysicalOffset: return "physicalOffset";
        case ScriptApiCall::Kind::PhysicalSize: return "physicalSize";
        case ScriptApiCall::Kind::Flags: return "flags";
        case ScriptApiCall::Kind::ExcludedFromPacking: return "excludedFromPacking";
        case ScriptApiCall::Kind::SetExcludedFromPacking: return "setExcludedFromPacking";
        case ScriptApiCall::Kind::ExcludedFromMemoryProtection: return "excludedFromMemoryProtection";
        case ScriptApiCall::Kind::SetExcludedFromMemoryProtection: return "setExcludedFromMemoryProtection";
        case ScriptApiCall::Kind::SetAddress: return "setAddress";
        case ScriptApiCall::Kind::SetSize: return "setSize";
        case ScriptApiCall::Kind::Type: return "type";
        case ScriptApiCall::Kind::Name: return "name";
        case ScriptApiCall::Kind::Close: return "close";
        case ScriptApiCall::Kind::Unknown: return "";
    }
    return "";
}
std::vector<ScriptApiCall> script_api_calls(const std::string& script) {
    return scan_calls(script, false);
}
std::vector<ScriptApiCall> script_api_calls_full(const std::string& script) {
    return scan_calls(script, true);
}
std::size_t script_binding_count() noexcept { return kBindingCount; }
ScriptBinding script_binding(std::size_t index) noexcept {
    if (index >= kBindingCount) {
        return kBindings[0];
    }
    return kBindings[index];
}
const ScriptBinding* script_binding_find(std::string_view name) noexcept {
    for (std::size_t i = 0; i < kBindingCount; ++i) {
        if (name == kBindings[i].name) {
            return &kBindings[i];
        }
    }
    return nullptr;
}
bool script_is_malformed(const std::string& script) {
    for (const ScriptLine& line : script_lines(script)) {
        std::size_t double_quotes = 0;
        std::size_t single_quotes = 0;
        for (std::size_t i = 0; i < line.text.size(); ++i) {
            const char ch = line.text[i];
            if (ch != '"' && ch != '\'') {
                continue;
            }
            if (escaped_at(line.text, i)) {
                continue;
            }
            if (ch == '"') {
                ++double_quotes;
            } else {
                ++single_quotes;
            }
        }
        if (double_quotes % 2u != 0u || single_quotes % 2u != 0u) {
            return true;
        }
    }
    return false;
}
std::vector<std::pair<std::string, std::string>> script_environment(
    const std::string& script) {
    std::vector<std::pair<std::string, std::string>> values;
    for (const ScriptLine& line : script_lines(script)) {
        if (!contains(line.text, "setEnvironmentVariable")) {
            continue;
        }
        const std::vector<std::string> quoted_values = script_literals(line.text);
        if (quoted_values.size() >= 2u) {
            values.emplace_back(quoted_values[0u], quoted_values[1u]);
        }
    }
    return values;
}
std::vector<std::string> script_resource_names(const std::string& script) {
    std::vector<std::string> names;
    for (const ScriptLine& line : script_lines(script)) {
        if (!contains(line.text, "table.insert")) {
            continue;
        }
        const std::vector<std::string> values = script_literals(line.text);
        if (!values.empty()) {
            names.push_back(values.back());
        }
    }
    return names;
}
std::vector<std::string> script_event_lines(
    const std::string& script, const std::vector<std::string>& sectionNames) {
    const std::vector<std::string> resourceNames = script_resource_names(script);
    std::vector<std::string> lines;
    for (const ScriptLine& line : script_lines(script)) {
        const std::string& text = line.text;
        if (contains(text, "setEnvironmentVariable")) {
            const std::vector<std::string> values = script_literals(text);
            std::string rendered = "setEnvironmentVariable(";
            for (std::size_t i = 0; i < values.size(); ++i) {
                if (i != 0u) {
                    rendered += ", ";
                }
                rendered += quoted(values[i]);
            }
            rendered += ")";
            lines.push_back(rendered);
        } else if (contains(text, "is deleted")) {
            for (const std::string& name : resourceNames) {
                lines.push_back("Resource " + quoted(name) + " is deleted");
            }
        } else if (contains(text, "setName(")) {
            for (std::size_t i = 0; i < sectionNames.size(); ++i) {
                lines.push_back("Section " + quoted(sectionNames[i]) +
                                " is renamed to " + quoted(random_section_name(i)));
            }
        } else if (contains(text, "openLib")) {
            const std::vector<std::string> values = script_literals(text);
            lines.push_back("openLib(" + quoted(literal_at(values, 0u)) +
                            ") skipped: no GUI in the headless clone");
        } else if (contains(text, "getFunction")) {
            const std::vector<std::string> values = script_literals(text);
            lines.push_back("getFunction(" + quoted(literal_at(values, 0u)) +
                            ") skipped: no GUI in the headless clone");
        } else if (contains(text, "print(") &&
                   !contains(text, "string.format")) {
            const std::vector<std::string> values = script_literals(text);
            if (!values.empty()) {
                lines.push_back(values.front());
            }
        }
    }
    return lines;
}
std::string expand_environment_variables(
    const std::string& templ,
    const std::vector<std::pair<std::string, std::string>>& env) {
    std::string out;
    out.reserve(templ.size());
    std::size_t pos = 0;
    while (pos < templ.size()) {
        if (templ[pos] != '%') {
            out.push_back(templ[pos]);
            ++pos;
            continue;
        }
        const std::size_t close = templ.find('%', pos + 1u);
        if (close == std::string::npos) {
            out.push_back(templ[pos]);
            ++pos;
            continue;
        }
        const std::string name = templ.substr(pos + 1u, close - pos - 1u);
        bool replaced = false;
        for (const auto& pair : env) {
            if (pair.first == name) {
                out += pair.second;
                replaced = true;
                break;
            }
        }
        if (!replaced) {
            out.push_back('%');
            out += name;
            out.push_back('%');
        }
        pos = close + 1u;
    }
    return out;
}
const char* script_error_prefix() noexcept { return "Script error: "; }
}
