#include "settings.hpp"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <utility>
namespace gset {
namespace {
const Descriptor kDescriptors[] = {
    {"language", "Language", "Interface", "0", "int"},
    {"isDark", "Theme", "Interface", "false", "bool"},
    {"VMCodeSectionName", "VM code section name", "Protection", ".vmp", "string"},
    {"AutoSaveProject", "AutoSave Project After Compilation", "Project", "false", "bool"},
    {"mutation", "Mutation", "Protection", "false", "bool"},
    {"virtualize", "Virtualization", "Protection", "false", "bool"},
    {"pack", "Packing", "Protection", "false", "bool"},
    {"section-names", "Use section names", "Protection", "false", "bool"},
    {"seed", "Section name seed", "Protection", "0", "u32"},
    {"packOutputFile", "Pack output file", "Protection", "false", "bool"},
    {"importProtection", "Import protection", "Protection", "false", "bool"},
    {"memoryProtection", "Memory protection", "Protection", "false", "bool"},
    {"resourceProtection", "Resource protection", "Protection", "false", "bool"},
    {"stripDebugInfo", "Strip debug info", "Protection", "false", "bool"},
    {"stripRelocations", "Strip relocations", "Protection", "false", "bool"},
    {"checkDebugger", "Check debugger", "Detection", "false", "bool"},
    {"checkVirtualMachine", "Check virtualization tools", "Detection", "false", "bool"},
    {"checkKernelDebugger", "Check kernel debugger", "Detection", "false", "bool"},
    {"cryptValues", "Encrypt constants", "Protection", "false", "bool"},
    {"runnerCRC", "Runner CRC", "Protection", "false", "bool"},
    {"encryptRegs", "Encrypt registers", "Protection", "false", "bool"},
    {"debugMode", "Debug mode", "Detection", "false", "bool"},
    {"includeWatermark", "Include watermark", "Watermarks", "false", "bool"},
    {"loader", "Loader", "Advanced", "false", "bool"},
    {"internalMemoryProtection", "Internal memory protection", "Advanced", "false", "bool"},
    {"virtualFiles", "Virtual files", "Advanced", "false", "bool"},
    {"loaderCRC", "Loader CRC", "Advanced", "false", "bool"},
    {"encryptBytecode", "Encrypt bytecode", "Advanced", "false", "bool"},
    {"vmComplexity", "VM complexity", "Protection", "20", "int"},
    {"vmExecutorCount", "VM executor count", "Protection", "1", "int"},
    {"vmInstances", "VM instances", "Protection", "1", "int"},
    {"compressionMode", "Compression mode", "Protection", "0", "int"},
    {"keyLength", "Key length", "Licensing", "2048", "int"},
    {"protectionProfile", "Protection profile", "Protection", "Custom", "profile"},
    {"inputFile", "Input file", "Project", "", "string"},
    {"outputFile", "Output file", "Project", "", "string"},
    {"watermarkName", "Watermark name", "Watermarks", "", "string"},
    {"licenseDataFileName", "Licensing parameters file", "Licensing", "", "string"},
    {"activationServer", "Activation server", "Licensing", "", "string"},
    {"hwid", "Hardware ID", "Licensing", "", "string"},
    {"runParameters", "Run parameters", "Project", "", "string"},
    {"showProtectedFunctions", "Show protected functions", "Interface", "false", "bool"},
    {"caseSensitive", "Case sensitive", "Search", "false", "bool"},
    {"forward", "Search forward", "Search", "true", "bool"},
    {"incremental", "Incremental search", "Search", "false", "bool"},
    {"welcomeVisible", "Show welcome page", "Interface", "true", "bool"},
    {"toolbarVisible", "Show toolbar", "Interface", "true", "bool"},
    {"recentFiles", "Recent files", "Project", "", "string"}
};
const std::vector<std::string> kCliKeys = {"mutation", "virtualize", "pack", "section-names", "seed"};
std::string join(const std::vector<std::string>& parts, char separator) {
    std::string out;
    for (std::size_t i = 0; i < parts.size(); ++i) {
        if (i) out += separator;
        out += parts[i];
    }
    return out;
}
std::vector<std::string> split(const std::string& text, char separator) {
    std::vector<std::string> out;
    std::size_t start = 0;
    while (start <= text.size()) {
        std::size_t end = text.find(separator, start);
        if (end == std::string::npos) {
            if (start < text.size()) out.push_back(text.substr(start));
            break;
        }
        if (end > start) out.push_back(text.substr(start, end - start));
        start = end + 1;
    }
    return out;
}
bool parseBool(const std::string& value) {
    return value == "true" || value == "1" || value == "yes" || value == "on";
}
}
const std::vector<Descriptor>& descriptors() {
    static const std::vector<Descriptor> table(kDescriptors, kDescriptors + sizeof(kDescriptors) / sizeof(kDescriptors[0]));
    return table;
}
const Descriptor* descriptor(const std::string& key) {
    for (const auto& d : descriptors()) if (d.key == key) return &d;
    return nullptr;
}
const std::vector<std::string>& cliKeys() { return kCliKeys; }
const char* configFileName() { return "gui_settings.vmp"; }
const char* cliFileName() { return "protect.settings"; }
Settings::Settings() { reset(); }
void Settings::reset() {
    values_.clear();
    for (const auto& d : descriptors()) values_[d.key] = d.def;
    changed_ = false;
}
std::string Settings::get(const std::string& key) const {
    auto it = values_.find(key);
    return it == values_.end() ? std::string() : it->second;
}
bool Settings::getBool(const std::string& key) const { return parseBool(get(key)); }
std::uint32_t Settings::getU32(const std::string& key) const {
    const std::string value = get(key);
    unsigned long long parsed = 0ULL;
    std::size_t pos = 0;
    if (value.size() > 2 && value[0] == '0' && (value[1] == 'x' || value[1] == 'X')) {
        pos = 2;
        for (; pos < value.size(); ++pos) {
            const char c = value[pos];
            int digit = 0;
            if (c >= '0' && c <= '9') digit = c - '0';
            else if (c >= 'a' && c <= 'f') digit = c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') digit = c - 'A' + 10;
            else break;
            parsed = parsed * 16ULL + static_cast<unsigned long long>(digit);
        }
    } else {
        for (std::size_t i = 0; i < value.size(); ++i) {
            if (value[i] < '0' || value[i] > '9') break;
            parsed = parsed * 10ULL + static_cast<unsigned long long>(value[i] - '0');
        }
    }
    return static_cast<std::uint32_t>(parsed > 0xFFFFFFFFULL ? 0ULL : parsed);
}
int Settings::getInt(const std::string& key) const { return static_cast<int>(getU32(key)); }
void Settings::set(const std::string& key, const std::string& value) {
    auto it = values_.find(key);
    if (it != values_.end() && it->second == value) return;
    values_[key] = value;
    changed_ = true;
}
void Settings::setBool(const std::string& key, bool value) { set(key, value ? "true" : "false"); }
void Settings::setU32(const std::string& key, std::uint32_t value) {
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "%u", value);
    set(key, buffer);
}
void Settings::setInt(const std::string& key, int value) {
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "%d", value);
    set(key, buffer);
}
std::uint32_t Settings::profileMask(const std::string& profile) const {
    if (profile == "Minimal") return vmpcfg::cpPack;
    if (profile == "Standard") return vmpcfg::cpPack | vmpcfg::cpImportProtection | vmpcfg::cpMemoryProtection;
    if (profile == "Maximum") return vmpcfg::cpMaximumProtection;
    if (profile == "Ultra") return vmpcfg::cpMaximumProtection | vmpcfg::cpEncryptBytecode |
        vmpcfg::cpLoaderCRC | vmpcfg::cpInternalMemoryProtection;
    return 0u;
}
std::uint32_t Settings::protectionMask() const {
    std::uint32_t mask = profileMask(profile());
    if (getBool("pack")) mask |= vmpcfg::cpPack;
    if (getBool("cryptValues")) mask |= vmpcfg::cpCryptValues;
    if (getBool("runnerCRC")) mask |= vmpcfg::cpRunnerCRC;
    if (getBool("encryptRegs")) mask |= vmpcfg::cpEncryptRegs;
    if (getBool("importProtection")) mask |= vmpcfg::cpImportProtection;
    if (getBool("checkDebugger")) mask |= vmpcfg::cpCheckDebugger;
    if (getBool("checkVirtualMachine")) mask |= vmpcfg::cpCheckVirtualMachine;
    if (getBool("memoryProtection")) mask |= vmpcfg::cpMemoryProtection;
    if (getBool("resourceProtection")) mask |= vmpcfg::cpResourceProtection;
    if (getBool("checkKernelDebugger")) mask |= vmpcfg::cpCheckKernelDebugger;
    if (getBool("stripDebugInfo")) mask |= vmpcfg::cpStripDebugInfo;
    if (getBool("stripRelocations")) mask |= vmpcfg::cpStripFixups;
    if (getBool("debugMode")) mask |= vmpcfg::cpDebugMode;
    if (getBool("includeWatermark")) mask |= vmpcfg::cpIncludeWatermark;
    if (getBool("loader")) mask |= vmpcfg::cpLoader;
    if (getBool("internalMemoryProtection")) mask |= vmpcfg::cpInternalMemoryProtection;
    if (getBool("virtualFiles")) mask |= vmpcfg::cpVirtualFiles;
    if (getBool("loaderCRC")) mask |= vmpcfg::cpLoaderCRC;
    if (getBool("encryptBytecode")) mask |= vmpcfg::cpEncryptBytecode;
    return mask;
}
std::string Settings::profile() const { return get("protectionProfile"); }
void Settings::setProfile(const std::string& value) { set("protectionProfile", value); }
bool Settings::isDark() const { return getBool("isDark"); }
void Settings::setDark(bool value) { setBool("isDark", value); }
std::string Settings::themeName() const { return isDark() ? "Dark" : "Light"; }
bool Settings::setThemeName(const std::string& name) {
    if (name == "Dark") { setDark(true); return true; }
    if (name == "Light") { setDark(false); return true; }
    return false;
}
std::string protectionProfileName(std::uint32_t mask) {
    Settings probe;
    const std::string names[] = {"Minimal", "Standard", "Maximum", "Ultra"};
    for (const auto& name : names) if (probe.profileMask(name) == mask) return name;
    return "Custom";
}
void Settings::applyTo(vmpcfg::Project& project) const {
    project.protection.options = protectionMask();
    project.protection.vmCodeSectionName = get("VMCodeSectionName");
    project.protection.checkKernelDebugger = getBool("checkKernelDebugger");
    project.protection.compressionMode = getInt("compressionMode");
    project.protection.vmExecutorCount = getInt("vmExecutorCount");
    project.protection.vmComplexity = getInt("vmComplexity");
    project.protection.inputFileName = get("inputFile");
    project.protection.outputFileName = get("outputFile");
    project.protection.waterMarkName = get("watermarkName");
    project.protection.licenseDataFileName = get("licenseDataFileName");
    project.protection.runParameters = get("runParameters");
    project.protection.hasVmCodeSectionName = true;
    project.protection.hasCompressionMode = true;
    project.protection.hasVmExecutorCount = true;
    project.protection.hasCheckKernelDebugger = true;
    project.documentAttrs.clear();
    for (const auto& kv : values_) project.documentAttrs.push_back(kv);
}
std::vector<std::string> Settings::stageFlags() const {
    std::vector<std::string> out;
    for (const auto& key : kCliKeys) {
        if (key == "seed") {
            if (getU32("seed") != 0u) {
                out.push_back("--seed");
                out.push_back(get("seed"));
            }
        } else if (getBool(key)) {
            out.push_back("--" + key);
        }
    }
    return out;
}
std::vector<std::string> Settings::recentFiles() const { return split(get("recentFiles"), ';'); }
void Settings::addRecentFile(const std::string& path) {
    std::vector<std::string> files = recentFiles();
    files.erase(std::remove(files.begin(), files.end(), path), files.end());
    files.insert(files.begin(), path);
    if (files.size() > 8u) files.resize(8u);
    set("recentFiles", join(files, ';'));
}
bool Settings::load(const std::string& path, std::string& error) {
    vmpcfg::ParseResult parsed = vmpcfg::parse_file(path);
    if (!parsed.ok) {
        error = parsed.errorCode;
        return false;
    }
    reset();
    for (const auto& kv : parsed.project.documentAttrs) values_[kv.first] = kv.second;
    values_["VMCodeSectionName"] = parsed.project.protection.vmCodeSectionName.empty()
        ? descriptor("VMCodeSectionName")->def : parsed.project.protection.vmCodeSectionName;
    values_["inputFile"] = parsed.project.protection.inputFileName;
    values_["outputFile"] = parsed.project.protection.outputFileName;
    values_["watermarkName"] = parsed.project.protection.waterMarkName;
    if (parsed.project.protection.vmComplexity) values_["vmComplexity"] = std::to_string(*parsed.project.protection.vmComplexity);
    changed_ = false;
    return true;
}
bool Settings::save(const std::string& path, std::string& error) const {
    vmpcfg::Project project;
    applyTo(project);
    if (!vmpcfg::serialize_file(path, project, error)) return false;
    return true;
}
bool Settings::saveCli(const std::string& path, std::string& error) const {
    std::ofstream out(path);
    if (!out) {
        error = "CreateFileError";
        return false;
    }
    for (const auto& key : kCliKeys) out << key << "=" << get(key) << "\n";
    out.flush();
    if (!out) {
        error = "SaveFileError";
        return false;
    }
    return true;
}
}
