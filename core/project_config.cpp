#include <string>
#include "project_config.hpp"
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <limits>
#include <sstream>
namespace vmpcfg {
namespace {
std::string to_lower(const std::string& text) {
    std::string out = text;
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return out;
}
const char* kBase64 =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
int base64_value(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}
}
std::string trim(const std::string& text) {
    std::size_t first = 0;
    while (first < text.size() &&
           std::isspace(static_cast<unsigned char>(text[first])) != 0) {
        ++first;
    }
    std::size_t last = text.size();
    while (last > first &&
           std::isspace(static_cast<unsigned char>(text[last - 1])) != 0) {
        --last;
    }
    return text.substr(first, last - first);
}
std::string xml_encode(const std::string& text) {
    std::string out;
    out.reserve(text.size() + 8u);
    for (const char c : text) {
        switch (c) {
            case '&':  out += "&amp;";  break;
            case '<':  out += "&lt;";   break;
            case '>':  out += "&gt;";   break;
            case '"':  out += "&quot;"; break;
            case '\'': out += "&apos;"; break;
            default:   out.push_back(c); break;
        }
    }
    return out;
}
std::string xml_decode(const std::string& input) {
    std::string output;
    output.reserve(input.size());
    for (std::size_t i = 0; i < input.size(); ++i) {
        if (input[i] != '&') {
            output.push_back(input[i]);
            continue;
        }
        const std::size_t semi = input.find(';', i + 1);
        if (semi == std::string::npos || semi - i > 16u) {
            output.push_back(input[i]);
            continue;
        }
        const std::string entity = input.substr(i + 1, semi - i - 1);
        if (entity == "quot") {
            output.push_back('"');
        } else if (entity == "apos") {
            output.push_back('\'');
        } else if (entity == "amp") {
            output.push_back('&');
        } else if (entity == "lt") {
            output.push_back('<');
        } else if (entity == "gt") {
            output.push_back('>');
        } else if (entity.size() > 1u && entity[0] == '#') {
            const bool hex = entity[1] == 'x' || entity[1] == 'X';
            const std::string digits = entity.substr(hex ? 2u : 1u);
            errno = 0;
            char* end = nullptr;
            const unsigned long cp =
                std::strtoul(digits.c_str(), &end, hex ? 16 : 10);
            if (errno == 0 && end != nullptr && *end == '\0' && cp <= 0x10FFFFul) {
                if (cp <= 0x7Ful) {
                    output.push_back(static_cast<char>(cp));
                } else if (cp <= 0x7FFul) {
                    output.push_back(static_cast<char>(0xC0u | (cp >> 6)));
                    output.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                } else if (cp <= 0xFFFFul) {
                    output.push_back(static_cast<char>(0xE0u | (cp >> 12)));
                    output.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
                    output.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                } else {
                    output.push_back(static_cast<char>(0xF0u | (cp >> 18)));
                    output.push_back(static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu)));
                    output.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
                    output.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                }
            } else {
                output.push_back('&');
                output += entity;
                output.push_back(';');
            }
        } else {
            output.push_back('&');
            output += entity;
            output.push_back(';');
        }
        i = semi;
    }
    return output;
}
bool parse_bool(const std::string& text) {
    const std::string lowered = to_lower(text);
    return lowered == "true" || lowered == "1" || lowered == "yes";
}
bool is_numeric_u32(const std::string& text) {
    if (text.empty()) return true;
    std::size_t pos = 0;
    int base = 10;
    if (text.size() > 2u && text[0] == '0' &&
        (text[1] == 'x' || text[1] == 'X')) {
        base = 16;
        pos = 2;
    }
    if (pos >= text.size()) return false;
    for (; pos < text.size(); ++pos) {
        const unsigned char c = static_cast<unsigned char>(text[pos]);
        if (base == 10) {
            if (std::isdigit(c) == 0) return false;
        } else if (std::isxdigit(c) == 0) {
            return false;
        }
    }
    errno = 0;
    char* end = nullptr;
    const unsigned long long value = std::strtoull(text.c_str(), &end, base);
    if (errno != 0 || end == nullptr || *end != '\0') return false;
    return value <= 0xFFFFFFFFull;
}
int numeric_base(const std::string& text) {
    return (text.size() > 2u && text[0] == '0' &&
            (text[1] == 'x' || text[1] == 'X')) ? 16 : 10;
}
std::uint32_t parse_u32(const std::string& text) {
    if (text.empty()) return 0u;
    errno = 0;
    char* end = nullptr;
    const unsigned long long value =
        std::strtoull(text.c_str(), &end, numeric_base(text));
    if (errno != 0 || end == nullptr || *end != '\0') return 0u;
    return static_cast<std::uint32_t>(value & 0xFFFFFFFFull);
}
int parse_int(const std::string& text) {
    if (text.empty()) return 0;
    errno = 0;
    char* end = nullptr;
    const long value = std::strtol(text.c_str(), &end, numeric_base(text));
    if (errno != 0 || end == nullptr || *end != '\0') return 0;
    if (value > std::numeric_limits<int>::max()) return std::numeric_limits<int>::max();
    if (value < std::numeric_limits<int>::min()) return std::numeric_limits<int>::min();
    return static_cast<int>(value);
}
std::uint64_t parse_u64(const std::string& text) {
    if (text.empty()) return 0u;
    errno = 0;
    char* end = nullptr;
    const unsigned long long value = std::strtoull(text.c_str(), &end, 0);
    if (errno != 0 || end == nullptr || *end != '\0') return 0u;
    return static_cast<std::uint64_t>(value);
}
std::string base64_encode(const std::vector<std::uint8_t>& bytes) {
    std::string out;
    std::size_t i = 0;
    while (i + 3u <= bytes.size()) {
        const std::uint32_t v = (static_cast<std::uint32_t>(bytes[i]) << 16) |
                                (static_cast<std::uint32_t>(bytes[i + 1]) << 8) |
                                static_cast<std::uint32_t>(bytes[i + 2]);
        out.push_back(kBase64[(v >> 18) & 63u]);
        out.push_back(kBase64[(v >> 12) & 63u]);
        out.push_back(kBase64[(v >> 6) & 63u]);
        out.push_back(kBase64[v & 63u]);
        i += 3u;
    }
    const std::size_t rest = bytes.size() - i;
    if (rest == 1u) {
        const std::uint32_t v = static_cast<std::uint32_t>(bytes[i]) << 16;
        out.push_back(kBase64[(v >> 18) & 63u]);
        out.push_back(kBase64[(v >> 12) & 63u]);
        out += "==";
    } else if (rest == 2u) {
        const std::uint32_t v = (static_cast<std::uint32_t>(bytes[i]) << 16) |
                                (static_cast<std::uint32_t>(bytes[i + 1]) << 8);
        out.push_back(kBase64[(v >> 18) & 63u]);
        out.push_back(kBase64[(v >> 12) & 63u]);
        out.push_back(kBase64[(v >> 6) & 63u]);
        out.push_back('=');
    }
    return out;
}
std::vector<std::uint8_t> base64_decode(const std::string& text) {
    std::vector<std::uint8_t> out;
    std::uint32_t acc = 0u;
    int bits = 0;
    for (const char c : text) {
        if (c == '=') break;
        const int v = base64_value(c);
        if (v < 0) continue;
        acc = (acc << 6) | static_cast<std::uint32_t>(v);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back(static_cast<std::uint8_t>((acc >> bits) & 0xFFu));
        }
    }
    return out;
}
const char* project_option_name(std::uint32_t bit) {
    switch (bit) {
        case cpDebugMode: return "cpDebugMode";
        case cpCryptValues: return "cpCryptValues";
        case cpIncludeWatermark: return "cpIncludeWatermark";
        case cpRunnerCRC: return "cpRunnerCRC";
        case cpEncryptRegs: return "cpEncryptRegs";
        case cpStripFixups: return "cpStripFixups";
        case cpPack: return "cpPack";
        case cpImportProtection: return "cpImportProtection";
        case cpCheckDebugger: return "cpCheckDebugger";
        case cpCheckVirtualMachine: return "cpCheckVirtualMachine";
        case cpMemoryProtection: return "cpMemoryProtection";
        case cpResourceProtection: return "cpResourceProtection";
        case cpCheckKernelDebugger: return "cpCheckKernelDebugger";
        case cpStripDebugInfo: return "cpStripDebugInfo";
        case cpLoader: return "cpLoader";
        case cpInternalMemoryProtection: return "cpInternalMemoryProtection";
        case cpVirtualFiles: return "cpVirtualFiles";
        case cpLoaderCRC: return "cpLoaderCRC";
        case cpUnregisteredVersion: return "cpUnregisteredVersion";
        case cpEncryptBytecode: return "cpEncryptBytecode";
        default: return "<unknown>";
    }
}
const char* compilation_type_name(int type) {
    switch (type) {
        case ctVirtualization: return "Virtualization";
        case ctMutation: return "Mutation";
        case ctUltra: return "Ultra";
        case ctVirtualizationLockByKey: return "VirtualizationLockByKey";
        case ctUltraLockByKey: return "UltraLockByKey";
        case ctNone: return "None";
        default: return "Unknown";
    }
}
DecodedOptions decode_options(std::uint32_t raw, const Project& project) {
    DecodedOptions d;
    d.raw = raw;
    d.debugMode             = (raw & cpDebugMode) != 0u;
    d.cryptValues           = (raw & cpCryptValues) != 0u;
    d.includeWatermark      = (raw & cpIncludeWatermark) != 0u;
    d.runnerCrc             = (raw & cpRunnerCRC) != 0u;
    d.encryptRegs           = (raw & cpEncryptRegs) != 0u;
    d.stripFixups           = (raw & cpStripFixups) != 0u;
    d.pack                  = (raw & cpPack) != 0u;
    d.importProtection      = (raw & cpImportProtection) != 0u;
    d.checkDebugger         = (raw & cpCheckDebugger) != 0u;
    d.checkVirtualMachine   = (raw & cpCheckVirtualMachine) != 0u;
    d.memoryProtection      = (raw & cpMemoryProtection) != 0u;
    d.resourceProtection    = (raw & cpResourceProtection) != 0u;
    d.checkKernelDebugger   = (raw & cpCheckKernelDebugger) != 0u;
    d.stripDebugInfo        = (raw & cpStripDebugInfo) != 0u;
    d.loader                = (raw & cpLoader) != 0u;
    d.internalMemoryProtection = (raw & cpInternalMemoryProtection) != 0u;
    d.virtualFiles          = (raw & cpVirtualFiles) != 0u;
    d.loaderCrc             = (raw & cpLoaderCRC) != 0u;
    d.unregisteredVersion   = (raw & cpUnregisteredVersion) != 0u;
    d.encryptBytecode       = (raw & cpEncryptBytecode) != 0u;
    d.unknownMask           = raw & ~cpUserOptionsMask;
    d.checkKernelModeDebuggerAttr = project.protection.checkKernelDebugger;
    if (d.checkKernelModeDebuggerAttr) d.checkKernelDebugger = true;
    d.vmSectionName = project.protection.vmCodeSectionName.empty()
                          ? std::string(defaults::vmCodeSectionName)
                          : project.protection.vmCodeSectionName;
    if (d.vmSectionName.size() > 8u) d.vmSectionName.resize(8u);
    d.vmInstances = project.protection.vmExecutorCount > 0
                        ? project.protection.vmExecutorCount : 1;
    d.vmComplexity = project.protection.vmComplexity.value_or(
        defaults::vmComplexity * d.vmInstances);
    return d;
}
namespace {
struct Attr { std::string name; std::string value; };
struct Node {
    std::string name;
    std::vector<Attr> attrs;
    std::string text;
    std::vector<std::size_t> child;
    bool cdata = false;
};
bool parse_xml(const std::string& original, std::vector<Node>& pool,
               std::size_t& root, std::string& declaration,
               std::string& error, int& error_line) {
    std::string source = original;
    if (source.size() >= 3u &&
        static_cast<unsigned char>(source[0]) == 0xEFu &&
        static_cast<unsigned char>(source[1]) == 0xBBu &&
        static_cast<unsigned char>(source[2]) == 0xBFu) {
        source.erase(0, 3);
    }
    declaration.clear();
    std::vector<std::size_t> stack;
    std::size_t i = 0;
    while (i < source.size()) {
        const std::size_t lt = source.find('<', i);
        if (lt == std::string::npos) {
            if (!stack.empty()) {
                pool[stack.back()].text +=
                    xml_decode(source.substr(i));
            }
            break;
        }
        if (lt > i && !stack.empty()) {
            pool[stack.back()].text += xml_decode(source.substr(i, lt - i));
        }
        error_line = static_cast<int>(std::count(source.begin(),
                       source.begin() + static_cast<std::ptrdiff_t>(lt), '\n')) + 1;
        if (source.compare(lt, 2, "<?") == 0) {
            const std::size_t end = source.find("?>", lt + 2);
            if (end == std::string::npos) {
                error = "unclosed processing instruction";
                return false;
            }
            if (declaration.empty()) declaration = source.substr(lt, end + 2u - lt);
            i = end + 2u;
            continue;
        }
        if (source.compare(lt, 4, "<!--") == 0) {
            const std::size_t end = source.find("-->", lt + 4);
            if (end == std::string::npos) {
                error = "unclosed comment";
                return false;
            }
            i = end + 3u;
            continue;
        }
        if (source.compare(lt, 9, "<![CDATA[") == 0) {
            const std::size_t end = source.find("]]>", lt + 9);
            if (end == std::string::npos) {
                error = "unclosed CDATA section";
                return false;
            }
            if (!stack.empty()) {
                pool[stack.back()].text += source.substr(lt + 9u, end - (lt + 9u));
                pool[stack.back()].cdata = true;
            }
            i = end + 3u;
            continue;
        }
        if (source.compare(lt, 2, "<!") == 0) {
            const std::size_t end = source.find('>', lt + 2);
            if (end == std::string::npos) {
                error = "unclosed declaration";
                return false;
            }
            i = end + 1u;
            continue;
        }
        if (source.compare(lt, 2, "</") == 0) {
            const std::size_t end = source.find('>', lt + 2);
            if (end == std::string::npos) {
                error = "unclosed closing tag";
                return false;
            }
            if (stack.empty()) {
                error = "unexpected closing tag";
                return false;
            }
            stack.pop_back();
            i = end + 1u;
            continue;
        }
        std::size_t cursor = lt + 1u;
        char quote = '\0';
        for (; cursor < source.size(); ++cursor) {
            const char c = source[cursor];
            if (quote != '\0') {
                if (c == quote) quote = '\0';
            } else if (c == '"' || c == '\'') {
                quote = c;
            } else if (c == '>') {
                break;
            }
        }
        if (cursor >= source.size()) {
            error = "unclosed opening tag";
            return false;
        }
        std::string inside = source.substr(lt + 1u, cursor - lt - 1u);
        bool self_closing = false;
        if (!inside.empty() && inside.back() == '/') {
            self_closing = true;
            inside.pop_back();
        }
        Node node;
        std::size_t pos = 0;
        while (pos < inside.size() &&
               std::isspace(static_cast<unsigned char>(inside[pos])) == 0) {
            ++pos;
        }
        node.name = inside.substr(0, pos);
        if (node.name.empty()) {
            error = "empty element name";
            return false;
        }
        while (pos < inside.size()) {
            while (pos < inside.size() &&
                   std::isspace(static_cast<unsigned char>(inside[pos])) != 0) {
                ++pos;
            }
            if (pos >= inside.size()) break;
            const std::size_t name_start = pos;
            while (pos < inside.size() && inside[pos] != '=' &&
                   std::isspace(static_cast<unsigned char>(inside[pos])) == 0) {
                ++pos;
            }
            const std::string attribute_name =
                inside.substr(name_start, pos - name_start);
            while (pos < inside.size() &&
                   std::isspace(static_cast<unsigned char>(inside[pos])) != 0) {
                ++pos;
            }
            if (pos >= inside.size() || inside[pos] != '=') break;
            ++pos;
            while (pos < inside.size() &&
                   std::isspace(static_cast<unsigned char>(inside[pos])) != 0) {
                ++pos;
            }
            if (pos >= inside.size() ||
                (inside[pos] != '"' && inside[pos] != '\'')) {
                break;
            }
            const char attribute_quote = inside[pos++];
            const std::size_t value_start = pos;
            while (pos < inside.size() && inside[pos] != attribute_quote) ++pos;
            const std::string value = inside.substr(value_start, pos - value_start);
            if (pos < inside.size()) ++pos;
            node.attrs.push_back({attribute_name, xml_decode(value)});
        }
        const std::size_t index = pool.size();
        pool.push_back(std::move(node));
        if (!stack.empty()) pool[stack.back()].child.push_back(index);
        if (!self_closing) stack.push_back(index);
        i = cursor + 1u;
    }
    if (pool.empty()) {
        error = "no root element";
        return false;
    }
    for (std::size_t index = 0; index < pool.size(); ++index) {
        if (pool[index].name == "Document") {
            root = index;
            return true;
        }
    }
    root = 0;
    return true;
}
const Node* child(const std::vector<Node>& pool, std::size_t index,
                  const std::string& name) {
    if (index >= pool.size()) return nullptr;
    for (const std::size_t candidate : pool[index].child) {
        if (candidate < pool.size() && pool[candidate].name == name) {
            return &pool[candidate];
        }
    }
    return nullptr;
}
std::string attribute(const Node& node, const std::string& name) {
    for (const Attr& item : node.attrs) {
        if (item.name == name) return item.value;
    }
    return std::string();
}
bool node_has(const Node& node, const std::string& name) {
    for (const Attr& item : node.attrs) {
        if (item.name == name) return true;
    }
    return false;
}
std::vector<RawAttribute> extra_attributes(
    const Node& node, const std::vector<std::string>& known) {
    std::vector<RawAttribute> out;
    for (const Attr& item : node.attrs) {
        if (std::find(known.begin(), known.end(), item.name) == known.end()) {
            out.emplace_back(item.name, item.value);
        }
    }
    return out;
}
std::vector<std::string> known_protection_attrs() {
    return {"InputFileName", "Options", "CheckKernelDebugger", "Packing",
            "CompressionMode", "VMCodeSectionName", "VMExecutorCount",
            "VMComplexity", "LicenseDataFileName", "OutputFileName",
            "WaterMarkName", "RunParameters", "VMOptions", "HWID",
            "ActivationServer"};
}
std::vector<std::string> known_procedure_attrs() {
    return {"MapAddress", "Address", "Architecture", "IncludedInCompilation",
            "Options", "CompilationType", "Folder", "Index", "BreakOffset"};
}
std::vector<std::string> known_license_manager_attrs() {
    return {"ProductCode", "LicenseData", "Algorithm", "Bits", "PublicExp",
            "PrivateExp", "Modulus", "BlackList"};
}
std::vector<std::string> known_license_attrs() {
    return {"Date", "CustomerName", "CustomerEmail", "OrderRef",
            "SerialNumber", "Blocked", "Comments"};
}
void read_folders(const std::vector<Node>& pool, std::size_t parent_index,
                  bool& present, std::vector<Folder>& folders) {
    const Node* container = child(pool, parent_index, "Folders");
    if (container == nullptr) {
        present = false;
        return;
    }
    present = true;
    for (const std::size_t folder_index : container->child) {
        if (folder_index >= pool.size()) continue;
        const Node& raw = pool[folder_index];
        if (raw.name != "Folder") continue;
        Folder folder;
        folder.name = attribute(raw, "Name");
        if (node_has(raw, "Parent")) folder.parent = parse_int(attribute(raw, "Parent"));
        if (node_has(raw, "Position")) folder.position = parse_int(attribute(raw, "Position"));
        folders.push_back(folder);
    }
}
bool script_is_malformed(const std::string& text) {
    std::size_t line_start = 0;
    while (line_start <= text.size()) {
        const std::size_t line_end = text.find('\n', line_start);
        const std::string line = text.substr(
            line_start, line_end == std::string::npos
                            ? std::string::npos : line_end - line_start);
        int quotes = 0;
        for (std::size_t i = 0; i < line.size(); ++i) {
            if (line[i] == '\\') { ++i; continue; }
            if (line[i] == '"') ++quotes;
        }
        if ((quotes % 2) != 0) return true;
        if (line_end == std::string::npos) break;
        line_start = line_end + 1u;
    }
    return false;
}
ParseResult fail(const std::string& code, const std::string& detail,
                 int line = 0) {
    ParseResult result;
    result.errorCode = code;
    result.errorDetail = detail;
    result.errorLine = line;
    return result;
}
}
ParseResult parse_xml(const std::string& xml_bytes) {
    std::vector<Node> pool;
    std::size_t root_index = 0;
    std::string declaration;
    std::string parse_error;
    int error_line = 0;
    if (!parse_xml(xml_bytes, pool, root_index, declaration, parse_error,
                   error_line)) {
        if (parse_error.find("CDATA") != std::string::npos) {
            return fail("InvalidParameterValue", "Script", error_line);
        }
        return fail("FileHasUnknownFormat", parse_error, error_line);
    }
    if (root_index >= pool.size() || pool[root_index].name != "Document") {
        const std::string name = root_index < pool.size()
                                     ? pool[root_index].name : std::string();
        return fail("FileHasIncorrectFormat", name, error_line);
    }
    if (declaration.empty()) {
    }
    const Node& root = pool[root_index];
    Project project;
    project.hasXmlDeclaration = !declaration.empty();
    if (project.hasXmlDeclaration) project.xmlDeclaration = declaration;
    project.hasVersion = node_has(root, "Version");
    project.version = attribute(root, "Version");
    project.documentAttrs = extra_attributes(root, {"Version"});
    const Node* protection = child(pool, root_index, "Protection");
    if (protection != nullptr) {
        const std::size_t pindex = static_cast<std::size_t>(protection - pool.data());
        ProtectionSettings& s = project.protection;
        s.inputFileName = attribute(*protection, "InputFileName");
        const std::string options_text = attribute(*protection, "Options");
        if (!is_numeric_u32(options_text)) {
            return fail("InvalidParameterValue", "Options", error_line);
        }
        s.options = parse_u32(options_text);
        s.hasCheckKernelDebugger = node_has(*protection, "CheckKernelDebugger");
        s.checkKernelDebugger = parse_bool(attribute(*protection, "CheckKernelDebugger"));
        s.hasPacking = node_has(*protection, "Packing");
        s.packing = parse_bool(attribute(*protection, "Packing"));
        s.hasCompressionMode = node_has(*protection, "CompressionMode");
        s.compressionMode = parse_int(attribute(*protection, "CompressionMode"));
        s.hasVmCodeSectionName = node_has(*protection, "VMCodeSectionName");
        s.vmCodeSectionName = attribute(*protection, "VMCodeSectionName");
        s.hasVmExecutorCount = node_has(*protection, "VMExecutorCount");
        s.vmExecutorCount = parse_int(attribute(*protection, "VMExecutorCount"));
        if (node_has(*protection, "VMComplexity")) {
            s.vmComplexity = parse_int(attribute(*protection, "VMComplexity"));
        }
        s.hasLicenseDataFileName = node_has(*protection, "LicenseDataFileName");
        s.licenseDataFileName = attribute(*protection, "LicenseDataFileName");
        s.hasOutputFileName = node_has(*protection, "OutputFileName");
        s.outputFileName = attribute(*protection, "OutputFileName");
        s.hasWaterMarkName = node_has(*protection, "WaterMarkName");
        s.waterMarkName = attribute(*protection, "WaterMarkName");
        s.hasRunParameters = node_has(*protection, "RunParameters");
        s.runParameters = attribute(*protection, "RunParameters");
        if (node_has(*protection, "VMOptions")) s.vmOptions = attribute(*protection, "VMOptions");
        if (node_has(*protection, "HWID")) s.hwid = attribute(*protection, "HWID");
        if (node_has(*protection, "ActivationServer")) {
            s.activationServer = attribute(*protection, "ActivationServer");
        }
        s.extraAttrs = extra_attributes(*protection, known_protection_attrs());
        read_folders(pool, pindex, s.hasFolders, s.folders);
        const Node* messages = child(pool, pindex, "Messages");
        s.hasMessages = messages != nullptr;
        if (messages != nullptr) {
            for (const std::size_t midx : messages->child) {
                if (midx >= pool.size() || pool[midx].name != "Message") continue;
                Message m;
                m.id = parse_u32(attribute(pool[midx], "Id"));
                m.hasText = pool[midx].text.size() > 0u ||
                            !pool[midx].child.empty() ||
                            node_has(pool[midx], "HasText");
                m.text = pool[midx].text;
                s.messages.push_back(m);
            }
        }
        const Node* procedures = child(pool, pindex, "Procedures");
        s.hasProcedures = procedures != nullptr;
        if (procedures != nullptr) {
            for (const std::size_t pidx : procedures->child) {
                if (pidx >= pool.size() || pool[pidx].name != "Procedure") continue;
                const Node& raw = pool[pidx];
                Procedure proc;
                proc.mapAddress = attribute(raw, "MapAddress");
                proc.address = attribute(raw, "Address");
                proc.architecture = attribute(raw, "Architecture");
                proc.hasIncludedInCompilation = node_has(raw, "IncludedInCompilation");
                proc.includedInCompilation =
                    parse_bool(attribute(raw, "IncludedInCompilation"));
                const std::string proc_options = attribute(raw, "Options");
                if (!is_numeric_u32(proc_options)) {
                    return fail("InvalidParameterValue", "Options", error_line);
                }
                proc.options = parse_u32(proc_options);
                proc.hasCompilationType = node_has(raw, "CompilationType");
                proc.compilationType = parse_int(attribute(raw, "CompilationType"));
                if (node_has(raw, "Folder")) proc.folder = parse_int(attribute(raw, "Folder"));
                if (node_has(raw, "Index")) proc.index = parse_u32(attribute(raw, "Index"));
                if (node_has(raw, "BreakOffset")) {
                    proc.breakOffset = parse_u32(attribute(raw, "BreakOffset"));
                }
                for (const std::size_t eidx : raw.child) {
                    if (eidx < pool.size() && pool[eidx].name == "ExtOffset") {
                        proc.extOffsets.push_back(
                            static_cast<std::int64_t>(parse_int(pool[eidx].text)));
                    }
                }
                proc.extraAttrs = extra_attributes(raw, known_procedure_attrs());
                s.procedures.push_back(proc);
            }
        }
        const Node* objects = child(pool, pindex, "Objects");
        s.hasObjects = objects != nullptr;
        if (objects != nullptr) {
            for (const std::size_t oidx : objects->child) {
                if (oidx >= pool.size() || pool[oidx].name != "Object") continue;
                const Node& raw = pool[oidx];
                ObjectEntry obj;
                obj.type = attribute(raw, "Type");
                obj.name = attribute(raw, "Name");
                obj.architecture = attribute(raw, "Architecture");
                obj.excludedFromPacking =
                    parse_bool(attribute(raw, "ExcludedFromPacking"));
                obj.excludedFromMemoryProtection =
                    parse_bool(attribute(raw, "ExcludedFromMemoryProtection"));
                obj.excludedFromImportProtection =
                    parse_bool(attribute(raw, "ExcludedFromImportProtection"));
                s.objects.push_back(obj);
            }
        }
    }
    const Node* lm = child(pool, root_index, "LicenseManager");
    if (lm == nullptr) lm = child(pool, root_index, "LicenseData");
    if (lm != nullptr) {
        LicenseManager& m = project.licenseManager;
        m.hasElement = true;
        m.elementName = lm->name;
        m.productCode = attribute(*lm, "ProductCode");
        m.licenseData = attribute(*lm, "LicenseData");
        m.algorithm = attribute(*lm, "Algorithm");
        m.publicExp = attribute(*lm, "PublicExp");
        m.privateExp = attribute(*lm, "PrivateExp");
        m.modulus = attribute(*lm, "Modulus");
        m.blackList = attribute(*lm, "BlackList");
        if (node_has(*lm, "Bits")) m.bits = parse_int(attribute(*lm, "Bits"));
        m.hasProductCode = node_has(*lm, "ProductCode");
        m.hasLicenseData = node_has(*lm, "LicenseData");
        m.hasAlgorithm = node_has(*lm, "Algorithm");
        m.hasPublicExp = node_has(*lm, "PublicExp");
        m.hasPrivateExp = node_has(*lm, "PrivateExp");
        m.hasModulus = node_has(*lm, "Modulus");
        m.hasBlackList = node_has(*lm, "BlackList");
        m.hasBits = node_has(*lm, "Bits");
        m.populated = m.hasProductCode || m.hasAlgorithm || m.hasPublicExp ||
                      m.hasPrivateExp || m.hasModulus || !lm->child.empty();
        m.extraAttrs = extra_attributes(*lm, known_license_manager_attrs());
        for (const std::size_t lidx : lm->child) {
            if (lidx >= pool.size() || pool[lidx].name != "License") continue;
            const Node& raw = pool[lidx];
            LicenseEntry entry;
            entry.date = attribute(raw, "Date");
            entry.customerName = attribute(raw, "CustomerName");
            entry.customerEmail = attribute(raw, "CustomerEmail");
            entry.orderRef = attribute(raw, "OrderRef");
            entry.serialNumber = attribute(raw, "SerialNumber");
            entry.blockedRaw = attribute(raw, "Blocked");
            entry.blocked = parse_bool(entry.blockedRaw);
            entry.hasOrderRef = node_has(raw, "OrderRef");
            entry.hasBlocked = node_has(raw, "Blocked");
            const Node* comments = child(pool, lidx, "Comments");
            entry.hasComments = comments != nullptr;
            entry.comments = comments == nullptr ? std::string()
                                                 : trim(comments->text);
            entry.extraAttrs = extra_attributes(raw, known_license_attrs());
            m.licenses.push_back(entry);
        }
    }
    const Node* dllbox = child(pool, root_index, "DLLBox");
    if (dllbox != nullptr) {
        project.dllBox.present = true;
        const std::size_t didx = static_cast<std::size_t>(dllbox - pool.data());
        read_folders(pool, didx, project.dllBox.hasFolders,
                     project.dllBox.folders);
        project.dllBox.hasIncludedInCompilation =
            node_has(*dllbox, "IncludedInCompilation");
        project.dllBox.includedInCompilation =
            parse_bool(attribute(*dllbox, "IncludedInCompilation"));
        for (const std::size_t fidx : dllbox->child) {
            if (fidx >= pool.size() || pool[fidx].name != "DLL") continue;
            const Node& raw = pool[fidx];
            DllEntry dll;
            dll.name = attribute(raw, "Name");
            dll.fileName = attribute(raw, "FileName");
            const std::uint32_t action = parse_u32(attribute(raw, "Options"));
            dll.action = action == 1u ? faLoad
                       : action == 2u ? faRegister
                       : action == 4u ? faInstall : faNone;
            if (node_has(raw, "Folder")) dll.folder = parse_int(attribute(raw, "Folder"));
            project.dllBox.dlls.push_back(dll);
        }
    }
    const Node* script = child(pool, root_index, "Script");
    if (script != nullptr) {
        project.script.present = true;
        project.script.hasIncludedInCompilation =
            node_has(*script, "IncludedInCompilation");
        project.script.includedInCompilation =
            parse_bool(attribute(*script, "IncludedInCompilation"));
        project.script.hasCdata = script->cdata;
        project.script.text = trim(script->text);
        project.script.extraAttrs =
            extra_attributes(*script, {"IncludedInCompilation"});
        if (script_is_malformed(project.script.text)) {
            return fail("InvalidParameterValue", "Script", error_line);
        }
    }
    for (const std::size_t idx : root.child) {
        if (idx >= pool.size()) continue;
        const Node& n = pool[idx];
        if (n.name == "Watermarks") {
            for (const std::size_t widx : n.child) {
                if (widx >= pool.size() || pool[widx].name != "Watermark") continue;
                const Node& raw = pool[widx];
                Watermark w;
                w.id = static_cast<std::size_t>(parse_u32(attribute(raw, "Id")));
                w.name = attribute(raw, "Name");
                w.useCount = static_cast<std::size_t>(parse_u32(attribute(raw, "UseCount")));
                w.enabled = node_has(raw, "Enabled")
                                ? parse_bool(attribute(raw, "Enabled")) : true;
                w.value = raw.text;
                project.watermarks.push_back(w);
            }
        } else if (n.name == "Templates") {
            for (const std::size_t tidx : n.child) {
                if (tidx >= pool.size() || pool[tidx].name != "Template") continue;
                const Node& raw = pool[tidx];
                ProjectTemplate t;
                t.name = attribute(raw, "Name");
                t.isDefault = parse_bool(attribute(raw, "Default"));
                t.options = parse_u32(attribute(raw, "Options"));
                t.vmSectionName = attribute(raw, "VMCodeSectionName");
                const Node* msgs = child(pool, tidx, "Messages");
                if (msgs != nullptr) {
                    for (const std::size_t mi : msgs->child) {
                        if (mi >= pool.size() || pool[mi].name != "Message") continue;
                        Message m;
                        m.id = parse_u32(attribute(pool[mi], "Id"));
                        m.text = pool[mi].text;
                        m.hasText = true;
                        t.messages.push_back(m);
                    }
                }
                project.templates.push_back(t);
            }
        } else if (n.name != "Protection" && n.name != "LicenseManager" &&
                   n.name != "LicenseData" && n.name != "DLLBox" &&
                   n.name != "Script") {
            project.extraDocumentChildren.push_back({n.name, n.text});
        }
    }
    project.sourcePath.clear();
    ParseResult result;
    result.ok = true;
    result.project = std::move(project);
    return result;
}
ParseResult parse_file(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return fail("FileNotFound", path);
    std::ostringstream buffer;
    buffer << in.rdbuf();
    return parse_xml(buffer.str());
}
namespace {
void append_attr(std::string& target, const std::string& name,
                 const std::string& value) {
    target += ' ';
    target += name;
    target += "=\"";
    target += xml_encode(value);
    target += '"';
}
void append_optional_attr(std::string& target, const std::string& name,
                          bool present, const std::string& value) {
    if (present) append_attr(target, name, value);
}
void append_attrs(std::string& target, const std::vector<RawAttribute>& attrs) {
    for (const RawAttribute& item : attrs) append_attr(target, item.first, item.second);
}
void line(std::string& out, int depth, const std::string& text) {
    out.append(static_cast<std::size_t>(depth), '\t');
    out += text;
    out += "\r\n";
}
std::string folders_block(bool present, const std::vector<Folder>& folders,
                          int depth) {
    if (!present) return std::string();
    std::string out(static_cast<std::size_t>(depth), '\t');
    if (folders.empty()) {
        out += "<Folders />\r\n";
        return out;
    }
    out += "<Folders>\r\n";
    for (const Folder& folder : folders) {
        std::string node = "<Folder";
        append_attr(node, "Name", folder.name);
        if (folder.parent) append_attr(node, "Parent", std::to_string(*folder.parent));
        if (folder.position) append_attr(node, "Position", std::to_string(*folder.position));
        node += " />";
        line(out, depth + 1, node);
    }
    out.append(static_cast<std::size_t>(depth), '\t');
    out += "</Folders>\r\n";
    return out;
}
std::string procedure_line(const Procedure& procedure) {
    std::string out = "<Procedure";
    append_optional_attr(out, "MapAddress", !procedure.mapAddress.empty(),
                         procedure.mapAddress);
    append_optional_attr(out, "Address", !procedure.address.empty(), procedure.address);
    append_optional_attr(out, "Architecture", !procedure.architecture.empty(),
                         procedure.architecture);
    if (procedure.hasIncludedInCompilation) {
        append_attr(out, "IncludedInCompilation",
                    procedure.includedInCompilation ? "true" : "false");
    }
    append_attr(out, "Options", std::to_string(procedure.options));
    if (procedure.hasCompilationType) {
        append_attr(out, "CompilationType", std::to_string(procedure.compilationType));
    }
    if (procedure.folder) append_attr(out, "Folder", std::to_string(*procedure.folder));
    if (procedure.index) append_attr(out, "Index", std::to_string(*procedure.index));
    if (procedure.breakOffset) {
        append_attr(out, "BreakOffset", std::to_string(*procedure.breakOffset));
    }
    append_attrs(out, procedure.extraAttrs);
    if (procedure.extOffsets.empty()) {
        out += " />";
        return out;
    }
    out += ">";
    for (const std::int64_t offset : procedure.extOffsets) {
        out += "<ExtOffset>";
        out += std::to_string(offset);
        out += "</ExtOffset>";
    }
    out += "</Procedure>";
    return out;
}
std::string license_block(const LicenseEntry& entry) {
    std::string open = "<License";
    append_attr(open, "Date", entry.date);
    append_attr(open, "CustomerName", entry.customerName);
    append_attr(open, "CustomerEmail", entry.customerEmail);
    if (entry.hasOrderRef) append_attr(open, "OrderRef", entry.orderRef);
    append_attr(open, "SerialNumber", entry.serialNumber);
    if (entry.hasBlocked) {
        std::string blocked = entry.blockedRaw;
        if (blocked.empty()) blocked = entry.blocked ? "true" : "false";
        append_attr(open, "Blocked", blocked);
    }
    append_attrs(open, entry.extraAttrs);
    if (!entry.hasComments) {
        open += " />\r\n";
        return open;
    }
    open += ">\r\n\t\t\t<Comments>";
    open += xml_encode(entry.comments);
    open += "</Comments>\r\n\t\t</License>\r\n";
    return open;
}
}
std::string serialize_xml(const Project& project) {
    std::string out;
    if (project.hasXmlDeclaration) {
        out += project.xmlDeclaration;
        out += "\r\n";
    }
    std::string document = "<Document";
    if (project.hasVersion) append_attr(document, "Version", project.version);
    append_attrs(document, project.documentAttrs);
    document += ">";
    out += document;
    out += "\r\n";
    const ProtectionSettings& s = project.protection;
    std::string protection = "<Protection";
    append_attr(protection, "InputFileName", s.inputFileName);
    append_attr(protection, "Options", std::to_string(s.options));
    append_optional_attr(protection, "CheckKernelDebugger", s.hasCheckKernelDebugger,
                         s.checkKernelDebugger ? "true" : "false");
    append_optional_attr(protection, "Packing", s.hasPacking,
                         s.packing ? "true" : "false");
    append_optional_attr(protection, "CompressionMode", s.hasCompressionMode,
                         std::to_string(s.compressionMode));
    append_optional_attr(protection, "VMCodeSectionName", s.hasVmCodeSectionName,
                         s.vmCodeSectionName);
    append_optional_attr(protection, "VMExecutorCount", s.hasVmExecutorCount,
                         std::to_string(s.vmExecutorCount));
    if (s.vmComplexity) {
        append_attr(protection, "VMComplexity", std::to_string(*s.vmComplexity));
    }
    append_optional_attr(protection, "LicenseDataFileName", s.hasLicenseDataFileName,
                         s.licenseDataFileName);
    append_optional_attr(protection, "OutputFileName", s.hasOutputFileName,
                         s.outputFileName);
    append_optional_attr(protection, "WaterMarkName", s.hasWaterMarkName,
                         s.waterMarkName);
    append_optional_attr(protection, "RunParameters", s.hasRunParameters,
                         s.runParameters);
    if (s.vmOptions) append_attr(protection, "VMOptions", *s.vmOptions);
    if (s.hwid) append_attr(protection, "HWID", *s.hwid);
    if (s.activationServer) append_attr(protection, "ActivationServer", *s.activationServer);
    append_attrs(protection, s.extraAttrs);
    protection += ">";
    line(out, 1, protection);
    if (s.hasMessages) {
        if (s.messages.empty()) {
            line(out, 2, "<Messages />");
        } else {
            line(out, 2, "<Messages>");
            for (const Message& m : s.messages) {
                std::string node = "<Message";
                append_attr(node, "Id", std::to_string(m.id));
                if (!m.hasText || m.text.empty()) {
                    node += " />";
                    line(out, 3, node);
                } else {
                    node += ">";
                    out.append(4u, '\t');
                    out += node;
                    out += xml_encode(m.text);
                    out += "</Message>\r\n";
                }
            }
            line(out, 2, "</Messages>");
        }
    }
    out += folders_block(s.hasFolders, s.folders, 2);
    if (s.hasProcedures && s.procedures.empty()) {
        line(out, 2, "<Procedures />");
    } else if (!s.procedures.empty()) {
        line(out, 2, "<Procedures>");
        for (const Procedure& procedure : s.procedures) {
            line(out, 3, procedure_line(procedure));
        }
        line(out, 2, "</Procedures>");
    }
    if (s.hasObjects) {
        if (s.objects.empty()) {
            line(out, 2, "<Objects />");
        } else {
            line(out, 2, "<Objects>");
            for (const ObjectEntry& obj : s.objects) {
                std::string node = "<Object";
                append_attr(node, "Type", obj.type);
                append_attr(node, "Name", obj.name);
                if (!obj.architecture.empty()) {
                    append_attr(node, "Architecture", obj.architecture);
                }
                if (obj.excludedFromPacking) append_attr(node, "ExcludedFromPacking", "true");
                if (obj.excludedFromMemoryProtection) {
                    append_attr(node, "ExcludedFromMemoryProtection", "true");
                }
                if (obj.excludedFromImportProtection) {
                    append_attr(node, "ExcludedFromImportProtection", "true");
                }
                node += " />";
                line(out, 3, node);
            }
            line(out, 2, "</Objects>");
        }
    }
    line(out, 1, "</Protection>");
    if (project.dllBox.present) {
        if (!project.dllBox.hasFolders && project.dllBox.dlls.empty() &&
            !project.dllBox.hasIncludedInCompilation) {
            line(out, 1, "<DLLBox />");
        } else {
            std::string open = "<DLLBox";
            if (project.dllBox.hasIncludedInCompilation) {
                append_attr(open, "IncludedInCompilation",
                            project.dllBox.includedInCompilation ? "true" : "false");
            }
            open += ">";
            line(out, 1, open);
            out += folders_block(project.dllBox.hasFolders, project.dllBox.folders, 2);
            for (const DllEntry& dll : project.dllBox.dlls) {
                std::string node = "<DLL";
                append_attr(node, "Name", dll.name);
                append_attr(node, "FileName", dll.fileName);
                const std::uint32_t action = static_cast<std::uint32_t>(dll.action);
                if (action != 0u) append_attr(node, "Options", std::to_string(action));
                if (dll.folder) append_attr(node, "Folder", std::to_string(*dll.folder));
                node += " />";
                line(out, 2, node);
            }
            line(out, 1, "</DLLBox>");
        }
    }
    if (project.script.present) {
        std::string open = "<Script";
        if (project.script.hasIncludedInCompilation) {
            append_attr(open, "IncludedInCompilation",
                        project.script.includedInCompilation ? "true" : "false");
        }
        append_attrs(open, project.script.extraAttrs);
        if (project.script.hasCdata && !project.script.text.empty()) {
            open += ">";
            line(out, 1, open);
            out += "\t\t<![CDATA[";
            out += project.script.text;
            out += "]]>\r\n";
            line(out, 1, "</Script>");
        } else if (project.script.hasIncludedInCompilation ||
                   !project.script.extraAttrs.empty()) {
            open += "></Script>";
            line(out, 1, open);
        } else {
            open += " />";
            line(out, 1, open);
        }
    }
    const LicenseManager& m = project.licenseManager;
    if (m.hasElement) {
        if (!m.populated && m.licenses.empty()) {
            std::string node = "<" + m.elementName + " />";
            line(out, 1, node);
        } else {
            std::string open = "<" + m.elementName;
            if (m.hasProductCode) append_attr(open, "ProductCode", m.productCode);
            if (m.hasLicenseData) append_attr(open, "LicenseData", m.licenseData);
            if (m.hasAlgorithm) append_attr(open, "Algorithm", m.algorithm);
            if (m.hasBits) append_attr(open, "Bits", std::to_string(m.bits));
            if (m.hasPublicExp) append_attr(open, "PublicExp", m.publicExp);
            if (m.hasPrivateExp) append_attr(open, "PrivateExp", m.privateExp);
            if (m.hasModulus) append_attr(open, "Modulus", m.modulus);
            if (m.hasBlackList) append_attr(open, "BlackList", m.blackList);
            append_attrs(open, m.extraAttrs);
            if (m.licenses.empty()) {
                open += " />";
                line(out, 1, open);
            } else {
                open += ">";
                line(out, 1, open);
                for (const LicenseEntry& entry : m.licenses) out += license_block(entry);
                line(out, 1, "</" + m.elementName + ">");
            }
        }
    }
    if (!project.watermarks.empty()) {
        line(out, 1, "<Watermarks>");
        for (const Watermark& w : project.watermarks) {
            std::string node = "<Watermark";
            append_attr(node, "Id", std::to_string(w.id));
            append_attr(node, "Name", w.name);
            append_attr(node, "UseCount", std::to_string(w.useCount));
            if (!w.enabled) append_attr(node, "Enabled", "false");
            node += ">";
            out.append(3u, '\t');
            out += node + xml_encode(w.value) + "</Watermark>\r\n";
        }
        line(out, 1, "</Watermarks>");
    }
    if (!project.templates.empty()) {
        line(out, 1, "<Templates>");
        for (const ProjectTemplate& t : project.templates) {
            std::string node = "<Template";
            append_attr(node, "Name", t.name);
            if (t.isDefault) append_attr(node, "Default", "true");
            append_attr(node, "Options", std::to_string(t.options));
            append_attr(node, "VMCodeSectionName", t.vmSectionName);
            node += ">";
            line(out, 2, node);
            if (t.messages.empty()) {
                line(out, 3, "<Messages />");
            } else {
                line(out, 3, "<Messages>");
                for (const Message& msg : t.messages) {
                    std::string mn = "<Message";
                    append_attr(mn, "Id", std::to_string(msg.id));
                    mn += ">";
                    out.append(4u, '\t');
                    out += mn + xml_encode(msg.text) + "</Message>\r\n";
                }
                line(out, 3, "</Messages>");
            }
            line(out, 2, "</Template>");
        }
        line(out, 1, "</Templates>");
    }
    for (const RawAttribute& extra : project.extraDocumentChildren) {
        line(out, 1, "<" + extra.first + ">" + xml_encode(extra.second) +
                         "</" + extra.first + ">");
    }
    line(out, 0, "</Document>");
    return out;
}
bool serialize_file(const std::string& path, const Project& project,
                    std::string& error) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) {
        error = path;
        return false;
    }
    const std::string data = serialize_xml(project);
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
    if (!out) {
        error = path;
        return false;
    }
    return true;
}
IniParseResult parse_ini(const std::string& text) {
    IniParseResult result;
    std::vector<std::pair<std::string, std::vector<RawAttribute>>> sections;
    std::string current;
    std::istringstream stream(text);
    std::string raw_line;
    while (std::getline(stream, raw_line)) {
        std::string ln = trim(raw_line);
        if (!ln.empty() && ln.front() == '\xEF') continue;
        if (ln.empty() || ln[0] == ';' || ln[0] == '#') continue;
        if (ln.front() == '[' && ln.back() == ']') {
            current = ln.substr(1u, ln.size() - 2u);
            sections.emplace_back(current, std::vector<RawAttribute>{});
            continue;
        }
        const std::size_t eq = ln.find('=');
        if (eq == std::string::npos) continue;
        std::string key = trim(ln.substr(0, eq));
        std::string value = trim(ln.substr(eq + 1u));
        if (sections.empty()) sections.emplace_back(std::string(), std::vector<RawAttribute>{});
        sections.back().second.emplace_back(std::move(key), std::move(value));
    }
    if (sections.empty()) {
        result.errorCode = "FileHasUnknownFormat";
        result.errorDetail = "no INI sections";
        return result;
    }
    const auto read = [&sections](const std::string& section,
                                  const std::string& key) -> std::string {
        for (const auto& sec : sections) {
            if (sec.first != section) continue;
            for (const RawAttribute& kv : sec.second) {
                if (kv.first == key) return kv.second;
            }
        }
        return std::string();
    };
    const auto count = [&read](const std::string& section) -> std::size_t {
        return static_cast<std::size_t>(parse_u32(read(section, "Count")));
    };
    IniProject& p = result.project;
    if (read("ProjectInfo", "InputFileName").empty() &&
        read("ProjectInfo", "Options").empty()) {
        result.errorCode = "FileHasUnknownFormat";
        result.errorDetail = "ProjectInfo missing";
        return result;
    }
    p.version = parse_int(read("ProjectInfo", "Version").empty()
                              ? "1" : read("ProjectInfo", "Version"));
    p.inputFileName = read("ProjectInfo", "InputFileName");
    p.options = parse_u32(read("ProjectInfo", "Options"));
    p.checkKernelModeDebugger =
        parse_bool(read("ProjectInfo", "CheckKernelModeDebugger"));
    p.vmCodeSectionName = read("ProjectInfo", "VMCodeSectionName");
    p.outputFileName = read("ProjectInfo", "OutputFileName");
    p.waterMarkName = read("ProjectInfo", "WaterMarkName");
    const std::size_t folder_count = count("Folders");
    for (std::size_t i = 0; i < folder_count; ++i) {
        Folder folder;
        folder.name = read("Folders", "FolderName" + std::to_string(i));
        const std::string parent = read("Folders", "ParentFolder" + std::to_string(i));
        if (!parent.empty()) folder.parent = parse_int(parent);
        p.folders.push_back(folder);
    }
    const std::size_t proc_count = count("Procedures");
    for (std::size_t i = 0; i < proc_count; ++i) {
        const std::string suffix = std::to_string(i);
        IniProject::IniProcedure proc;
        const int ct = parse_int(read("Procedures", "CompilationType" + suffix));
        proc.compilationType = ct > 2 ? ctVirtualization
                                      : static_cast<CompilationType>(static_cast<std::uint8_t>(ct));
        proc.options = parse_u32(read("Procedures", "Options" + suffix));
        proc.needCompile = parse_bool(read("Procedures", "NeedCompile" + suffix));
        const std::string parent = read("Procedures", "ParentFolder" + suffix);
        if (!parent.empty()) proc.parentFolder = parse_int(parent);
        proc.mapAddress = read("Procedures", "MapAddress" + suffix);
        proc.address = parse_u64(read("Procedures", "Address" + suffix));
        proc.breakAddress = parse_u32(read("Procedures", "BreakAddress" + suffix));
        const std::size_t ext_count =
            static_cast<std::size_t>(parse_u32(read("Procedures", "ExtAddressCount" + suffix)));
        for (std::size_t k = 0; k < ext_count; ++k) {
            proc.extAddresses.push_back(parse_u32(
                read("ExtAddress" + suffix, "Address" + std::to_string(k))));
        }
        p.procedures.push_back(proc);
    }
    const std::size_t dll_count = count("DLLs");
    for (std::size_t i = 0; i < dll_count; ++i) {
        const std::string suffix = std::to_string(i);
        IniProject::IniDll dll;
        dll.name = read("DLLs", "DLLName" + suffix);
        dll.fileName = read("DLLs", "DLLFileName" + suffix);
        p.dlls.push_back(dll);
    }
    result.ok = true;
    return result;
}
std::vector<ValidationIssue> validate(const Project& project) {
    std::vector<ValidationIssue> issues;
    if (project.protection.inputFileName.empty()) {
        issues.push_back({"FileNameNotSpecified", "Protection/@InputFileName"});
    }
    if (!project.licenseManager.algorithm.empty() && project.licenseManager.bits == 0) {
        issues.push_back({"LicensingParametersNotInitialized",
                          "LicenseManager/@Algorithm with @Bits=0"});
    }
    if (project.licenseManager.hasAlgorithm &&
        project.licenseManager.algorithm != "RSA") {
        issues.push_back({"UnsupportedAlgorithm", project.licenseManager.algorithm});
    }
    if (project.licenseManager.bits != 0 &&
        ((project.licenseManager.bits & 0xFu) != 0 ||
         project.licenseManager.bits < 1024 ||
         project.licenseManager.bits > 16384)) {
        issues.push_back({"InvalidKeyLength",
                          std::to_string(project.licenseManager.bits)});
    }
    return issues;
}
}
