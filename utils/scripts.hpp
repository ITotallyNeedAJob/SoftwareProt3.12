#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace vmpclone {
struct ScriptEvidence {
    const char* id;
    const char* source;
    std::uint32_t rva;
    const char* bytes;
    const char* claim;
};
std::size_t script_evidence_count() noexcept;
ScriptEvidence script_evidence(std::size_t index) noexcept;
const ScriptEvidence* script_evidence_find(const char* id) noexcept;
struct LuaRuntimeInfo {
    const char* version;
    std::uint32_t version_rva;
    const char* short_version;
    std::uint32_t short_version_rva;
    const char* loader_template;
    std::uint32_t loader_template_rva;
    const char* panic_format;
    std::uint32_t panic_format_rva;
};
LuaRuntimeInfo lua_runtime_info() noexcept;
bool lua_runtime_is_534() noexcept;
enum class ScriptEvent : unsigned {
    OnBeforeCompilation = 0,
    OnAfterCompilation = 1,
    OnBeforeSaveFile = 2,
    OnAfterSaveFile = 3,
    OnBeforePackFile = 4,
};
const char* script_event_name(ScriptEvent event) noexcept;
ScriptEvent script_event_from_name(std::string_view name, bool* found = nullptr) noexcept;
std::vector<ScriptEvent> script_event_hooks(const std::string& script);
std::vector<ScriptEvent> script_event_phase_order();
struct ScriptLine {
    std::size_t number = 0;
    std::string text;
};
std::string script_trim(std::string_view text);
std::vector<ScriptLine> script_lines(const std::string& script);
std::string_view script_cdata(std::string_view project_xml);
std::string script_from_project(std::string_view project_xml);
bool script_included_in_compilation(std::string_view project_xml);
std::string script_output_file_template(std::string_view project_xml);
std::vector<std::string> script_literals(const std::string& line);
struct ScriptApiCall {
    enum class Kind : unsigned {
        SetEnvironmentVariable = 0,
        OpenLib,
        GetFunction,
        OutputArchitecture,
        Segments,
        SetName,
        Resources,
        Destroy,
        MessageBox,
        Print,
        Core,
        InputArchitecture,
        SaveProject,
        SetOutputFileName,
        ExtractFilePath,
        ExtractFileName,
        ExtractFileExt,
        ExpandEnvironmentVariables,
        CommandLine,
        InputFile,
        InputFileName,
        OutputFile,
        OutputFileName,
        ProjectFileName,
        Watermarks,
        WatermarkName,
        SetWatermarkName,
        SetOptions,
        VmSectionName,
        SetVMSectionName,
        Licenses,
        Count,
        Item,
        ItemByAddress,
        ItemByName,
        ItemByType,
        Sections,
        Imports,
        Exports,
        Relocs,
        MapFunctions,
        Folders,
        Clear,
        Format,
        Size,
        Seek,
        Tell,
        Write,
        Flush,
        Read,
        File,
        EntryPoint,
        ImageBase,
        CpuAddressSize,
        DllCharacteristics,
        AddressSeek,
        MemoryType,
        PhysicalOffset,
        PhysicalSize,
        Flags,
        ExcludedFromPacking,
        SetExcludedFromPacking,
        ExcludedFromMemoryProtection,
        SetExcludedFromMemoryProtection,
        SetAddress,
        SetSize,
        Type,
        Name,
        Close,
        Unknown
    };
    Kind kind = Kind::Unknown;
    std::size_t line = 0;
    std::string first;
    std::string second;
};
const char* script_api_kind_name(ScriptApiCall::Kind kind) noexcept;
std::vector<ScriptApiCall> script_api_calls(const std::string& script);
std::vector<ScriptApiCall> script_api_calls_full(const std::string& script);
struct ScriptBinding {
    const char* object;
    const char* name;
    const char* evidence_id;
};
std::size_t script_binding_count() noexcept;
ScriptBinding script_binding(std::size_t index) noexcept;
const ScriptBinding* script_binding_find(std::string_view name) noexcept;
bool script_is_malformed(const std::string& script);
std::vector<std::pair<std::string, std::string>> script_environment(
    const std::string& script);
std::vector<std::string> script_resource_names(const std::string& script);
std::vector<std::string> script_event_lines(
    const std::string& script, const std::vector<std::string>& sectionNames);
std::string expand_environment_variables(
    const std::string& templ,
    const std::vector<std::pair<std::string, std::string>>& env);
const char* script_error_prefix() noexcept;
}
namespace vmp312 {
namespace scripts = ::vmpclone;
}
