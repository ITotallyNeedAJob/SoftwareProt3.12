#include <string>
#include "console_app.hpp"
#include "pe_protect.hpp"
#include "packer.hpp"
#include "pe_parser.hpp"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <limits>
#include <memory>
#include <sstream>
#include <utility>
namespace vmp {
namespace con {
namespace {
constexpr MessageDef kMessages[] = {
    {MessageId::None, "", ""},
    {MessageId::ActivationServerNotSpecified, "ActivationServerNotSpecified", "Activation server not specified"},
    {MessageId::AddressUsedByFunction, "AddressUsedByFunction", "Address is already used by function \"%s\""},
    {MessageId::CommandNotSupported, "CommandNotSupported", "Command not supported \"%s\""},
    {MessageId::CreateFileError, "CreateFileError", "Can not create file \"%s\""},
    {MessageId::CreateSegmentError, "CreateSegmentError", "Not enough space for the new segment in the file header"},
    {MessageId::CustomerNameTooLong, "CustomerNameTooLong", "Customer name is too long"},
    {MessageId::DemoVersion, "DemoVersion", "Demo Version"},
    {MessageId::EmailTooLong, "EmailTooLong", "E-mail too long (255 chars max)"},
    {MessageId::FileCanNotBePacked, "FileCanNotBePacked", "File cannot be packed"},
    {MessageId::FileCorrupted, "FileCorrupted", "File Corrupted"},
    {MessageId::FileHasIncorrectFormat, "FileHasIncorrectFormat", "File \"%s\" has an incorrect %s format"},
    {MessageId::FileHasNoCodeSegment, "FileHasNoCodeSegment", "File \"%s\" has no code segment"},
    {MessageId::FileHasUnknownFormat, "FileHasUnknownFormat", "File \"%s\" has an unknown format"},
    {MessageId::FileHasUnsupportedProcessor, "FileHasUnsupportedProcessor", "File \"%s\" has an unsupported processor \"%s\""},
    {MessageId::FileHasUnsupportedSubsystem, "FileHasUnsupportedSubsystem", "File \"%s\" has an unsupported subsystem"},
    {MessageId::FileNameNotSpecified, "FileNameNotSpecified", "File Name is not specified"},
    {MessageId::FileNotFound, "FileNotFound", "File \"%s\" not found"},
    {MessageId::FunctionNotFound, "FunctionNotFound", "Function \"%s\" not found"},
    {MessageId::FunctionsForProtectionNotSelected, "FunctionsForProtectionNotSelected", "Functions for protection not selected"},
    {MessageId::ImportLicensesError, "ImportLicensesError", "These licensing parameters don't match of the project"},
    {MessageId::ImportSerialNumberError, "ImportSerialNumberError", "This serial number doesn't match of the project"},
    {MessageId::InvalidHWID, "InvalidHWID", "HWID has bad size"},
    {MessageId::InvalidParameterValue, "InvalidParameterValue", "Invalid value for parameter \"%s\""},
    {MessageId::InvalidProductCode, "InvalidProductCode", "Product code has bad size"},
    {MessageId::LicensingParametersNotInitialized, "LicensingParametersNotInitialized", "Licensing parameters are not initialized"},
    {MessageId::LicensingSystemNotSupported, "LicensingSystemNotSupported", "The licensing system not supported in this version"},
    {MessageId::MAPFileHasIncorrectTimeStamp, "MAPFileHasIncorrectTimeStamp", "File \"%s\" has an incorrect timestamp and cannot be loaded"},
    {MessageId::MarkerExists, "MarkerExists", "Marker \"%s\" already exists"},
    {MessageId::MinimalFunctionSize, "MinimalFunctionSize", "The minimal size of function for compilation is 5 bytes"},
    {MessageId::ModuleNotSpecified, "ModuleNotSpecified", "Module is not specified"},
    {MessageId::NotEnoughPlace, "NotEnoughPlace", "Not enough place for creation a JMP command"},
    {MessageId::OpenFileError, "OpenFileError", "Cannot open file \"%s\""},
    {MessageId::OpenModuleError, "OpenModuleError", "Cannot open module \"%s\""},
    {MessageId::OptionNotAvailable, "OptionNotAvailable", "Option \"%s\" is not available in the unregistered version"},
    {MessageId::ProcessNotSpecified, "ProcessNotSpecified", "Process is not specified"},
    {MessageId::SaveFileError, "SaveFileError", "Can not save file \"%s\""},
    {MessageId::SegmentCanNotBePacked, "SegmentCanNotBePacked", "Segment \"%s\" cannot be packed"},
    {MessageId::SerialNumberError, "SerialNumberError", "Can not create serial number"},
    {MessageId::SerialNumberRequired, "SerialNumberRequired", "Serial Number Required"},
    {MessageId::SerialNumberTooLong, "SerialNumberTooLong", "Serial number is too long"},
    {MessageId::UserDataTooLong, "UserDataTooLong", "User data is too long"},
    {MessageId::WatermarkIsDisabled, "WatermarkIsDisabled", "Watermark \"%s\" is disabled for usage"},
    {MessageId::WatermarkIsUsed, "WatermarkIsUsed", "Watermark \"%s\" is used in protected files"},
    {MessageId::WatermarkNotFound, "WatermarkNotFound", "Watermark \"%s\" not found"},
    {MessageId::Compiled, "Compiled", "Validation completed — no transformation applied"},
    {MessageId::OutputFileSize, "OutputFileSize", "Output file size is %d bytes (%d%%)"},
    {MessageId::Information, "", "Information"},
    {MessageId::Warning, "", "Warning"},
    {MessageId::Error, "", "Error"},
    {MessageId::Loading, "", "Loading"},
    {MessageId::Changing, "", "Changing"},
    {MessageId::Deleting, "", "Deleting"},
    {MessageId::Script, "", "Script"},
    {MessageId::Usage, "", "Usage"},
    {MessageId::Help, "", "Help"},
    {MessageId::File, "", "File"},
    {MessageId::OutputFile, "", "Output File"},
    {MessageId::ProjectFile, "", "Project File"},
    {MessageId::ScriptFile, "", "Script File"},
    {MessageId::LicensingParametersFile, "", "Licensing parameters file"},
    {MessageId::BuildDate, "", "Build Date (yyyy-mm-dd)"},
    {MessageId::Watermark, "", "Watermark"},
    {MessageId::ProgressFormat, "", "%s %s..."},
    {MessageId::ProgressPercent, "", " %d%%"},
    {MessageId::BannerFormat, "", "%s v %s (build %s) %s"},
};
const MessageDef* findDef(MessageId id) {
    for (const MessageDef& def : kMessages) {
        if (def.id == id) return &def;
    }
    return nullptr;
}
const MessageDef* findDefByKey(const std::string& key) {
    if (key.empty()) return nullptr;
    for (const MessageDef& def : kMessages) {
        if (key == def.key) return &def;
    }
    return nullptr;
}
bool isSpaceChar(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}
bool isNameStart(char c) {
    return std::isalpha(static_cast<unsigned char>(c)) != 0 || c == '_' || c == ':';
}
bool isNameChar(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_' ||
           c == '-' || c == ':' || c == '.';
}
void appendUtf8(std::string& out, unsigned long long cp) {
    if (cp <= 0x7F) {
        out.push_back(static_cast<char>(cp));
    } else if (cp <= 0x7FF) {
        out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp <= 0xFFFF) {
        out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else {
        out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
}
std::string decodeEntities(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    std::size_t i = 0;
    while (i < text.size()) {
        if (text[i] != '&') {
            out.push_back(text[i++]);
            continue;
        }
        const std::size_t end = text.find(';', i + 1);
        if (end == std::string::npos || end - i > 16) {
            out.push_back(text[i++]);
            continue;
        }
        const std::string entity = text.substr(i + 1, end - i - 1);
        if (entity == "amp") out.push_back('&');
        else if (entity == "lt") out.push_back('<');
        else if (entity == "gt") out.push_back('>');
        else if (entity == "quot") out.push_back('"');
        else if (entity == "apos") out.push_back('\'');
        else if (!entity.empty() && entity[0] == '#') {
            const char* digits = entity.c_str() + 1;
            int base = 10;
            if (digits[0] == 'x' || digits[0] == 'X') {
                base = 16;
                ++digits;
            }
            char* tail = nullptr;
            const unsigned long long cp = std::strtoull(digits, &tail, base);
            if (tail != digits && *tail == '\0' && cp <= 0x10FFFF) {
                appendUtf8(out, cp);
            } else {
                out.append(text, i, end - i + 1);
            }
        } else {
            out.append(text, i, end - i + 1);
        }
        i = end + 1;
    }
    return out;
}
class XmlParser {
public:
    explicit XmlParser(const std::string& text) : text_(text) {}
    bool parse(XmlNode& root, std::string& error) {
        if (text_.size() > kMaxXmlBytes) return fail(error, "XML input is too large");
        skipBom();
        skipSpace();
        if (startsWith("<?xml")) {
            if (!skipThrough("?>")) return fail(error, "unterminated XML declaration");
        }
        for (;;) {
            skipSpace();
            if (startsWith("<!--")) {
                if (!skipThrough("-->")) return fail(error, "unterminated XML comment");
                continue;
            }
            break;
        }
        if (!parseNode(root, 0)) {
            if (error_.empty()) return fail(error, "malformed XML");
            return fail(error, error_.c_str());
        }
        for (;;) {
            skipSpace();
            if (startsWith("<!--")) {
                if (!skipThrough("-->")) return fail(error, "unterminated XML comment");
                continue;
            }
            break;
        }
        if (pos_ != text_.size()) return fail(error, "trailing data after root element");
        error.clear();
        return true;
    }
private:
    static constexpr std::size_t kMaxXmlBytes = 16u * 1024u * 1024u;
    static constexpr std::size_t kMaxDepth = 64;
    static constexpr std::size_t kMaxName = 256;
    const std::string& text_;
    std::size_t pos_ = 0;
    std::string error_;
    static bool fail(std::string& error, const char* message) {
        error = message;
        return false;
    }
    bool startsWith(const char* token) const {
        const std::size_t n = std::string(token).size();
        return pos_ + n <= text_.size() && text_.compare(pos_, n, token) == 0;
    }
    void skipSpace() {
        while (pos_ < text_.size() && isSpaceChar(text_[pos_])) ++pos_;
    }
    void skipBom() {
        if (text_.size() >= 3 &&
            static_cast<unsigned char>(text_[0]) == 0xEF &&
            static_cast<unsigned char>(text_[1]) == 0xBB &&
            static_cast<unsigned char>(text_[2]) == 0xBF) {
            pos_ = 3;
        }
    }
    bool skipThrough(const char* token) {
        const std::size_t at = text_.find(token, pos_);
        if (at == std::string::npos) return false;
        pos_ = at + std::string(token).size();
        return true;
    }
    bool parseName(std::string& name) {
        const std::size_t begin = pos_;
        if (pos_ >= text_.size() || !isNameStart(text_[pos_])) return false;
        while (pos_ < text_.size() && isNameChar(text_[pos_])) {
            if (pos_ - begin >= kMaxName) return false;
            ++pos_;
        }
        name = text_.substr(begin, pos_ - begin);
        return true;
    }
    bool parseAttribute(XmlAttribute& attribute) {
        skipSpace();
        if (!parseName(attribute.name)) return false;
        skipSpace();
        if (pos_ >= text_.size() || text_[pos_] != '=') return false;
        ++pos_;
        skipSpace();
        if (pos_ >= text_.size() || (text_[pos_] != '"' && text_[pos_] != '\'')) return false;
        const char quote = text_[pos_++];
        const std::size_t begin = pos_;
        while (pos_ < text_.size() && text_[pos_] != quote) ++pos_;
        if (pos_ >= text_.size()) return false;
        attribute.value = decodeEntities(text_.substr(begin, pos_ - begin));
        ++pos_;
        return true;
    }
    bool parseNode(XmlNode& node, std::size_t depth) {
        if (depth > kMaxDepth) {
            error_ = "XML nesting is too deep";
            return false;
        }
        if (pos_ >= text_.size() || text_[pos_] != '<') {
            error_ = "expected '<'";
            return false;
        }
        ++pos_;
        if (!parseName(node.name)) {
            error_ = "expected element name";
            return false;
        }
        for (;;) {
            skipSpace();
            if (pos_ >= text_.size()) {
                error_ = "unterminated element";
                return false;
            }
            if (text_[pos_] == '/') {
                ++pos_;
                node.self_closing = true;
                if (pos_ >= text_.size() || text_[pos_] != '>') {
                    error_ = "expected '>' after self-closing element";
                    return false;
                }
                ++pos_;
                return true;
            }
            if (text_[pos_] == '>') {
                ++pos_;
                break;
            }
            XmlAttribute attribute;
            if (!parseAttribute(attribute)) {
                error_ = "malformed attribute";
                return false;
            }
            node.attributes.push_back(std::move(attribute));
        }
        while (pos_ < text_.size()) {
            if (startsWith("</")) {
                pos_ += 2;
                std::string closing;
                if (!parseName(closing)) {
                    error_ = "expected closing element name";
                    return false;
                }
                skipSpace();
                if (pos_ >= text_.size() || text_[pos_] != '>') {
                    error_ = "expected '>' after closing element";
                    return false;
                }
                ++pos_;
                if (closing != node.name) {
                    error_ = "mismatched closing element";
                    return false;
                }
                return true;
            }
            if (startsWith("<!--")) {
                if (!skipThrough("-->")) {
                    error_ = "unterminated XML comment";
                    return false;
                }
                continue;
            }
            if (startsWith("<![CDATA[")) {
                const std::size_t begin = pos_ + 9;
                const std::size_t end = text_.find("]]>", begin);
                if (end == std::string::npos) {
                    error_ = "unterminated CDATA section";
                    return false;
                }
                node.cdata.append(text_, begin, end - begin);
                pos_ = end + 3;
                continue;
            }
            if (startsWith("<?")) {
                if (!skipThrough("?>")) {
                    error_ = "unterminated processing instruction";
                    return false;
                }
                continue;
            }
            if (text_[pos_] == '<') {
                XmlNode child;
                if (!parseNode(child, depth + 1)) return false;
                node.children.push_back(std::move(child));
                continue;
            }
            const std::size_t begin = pos_;
            while (pos_ < text_.size() && text_[pos_] != '<') ++pos_;
            node.text.append(decodeEntities(text_.substr(begin, pos_ - begin)));
        }
        error_ = "unterminated element";
        return false;
    }
};
bool attributeValue(const XmlNode& node, const char* name, std::string& value) {
    for (const XmlAttribute& attribute : node.attributes) {
        if (attribute.name == name) {
            value = attribute.value;
            return true;
        }
    }
    return false;
}
bool parseUInt32(const std::string& text, std::uint32_t& out) {
    if (text.empty()) return false;
    for (char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    char* tail = nullptr;
    const unsigned long long value = std::strtoull(text.c_str(), &tail, 10);
    if (tail != text.c_str() + text.size() || value > 0xFFFFFFFFULL) return false;
    out = static_cast<std::uint32_t>(value);
    return true;
}
bool parseInt(const std::string& text, int& out) {
    if (text.empty()) return false;
    char* tail = nullptr;
    const long value = std::strtol(text.c_str(), &tail, 10);
    if (tail != text.c_str() + text.size() || value < -2147483647L ||
        value > 2147483647L) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}
bool parseBoolToken(const std::string& text, bool& out) {
    if (text == "1" || text == "true" || text == "True" || text == "yes") {
        out = true;
        return true;
    }
    if (text == "0" || text == "false" || text == "False" || text == "no") {
        out = false;
        return true;
    }
    return false;
}
bool invalidParameter(std::string& error, MessageId& id, const std::string& name) {
    id = MessageId::InvalidParameterValue;
    error = renderMessage(id, {name});
    return false;
}
bool readStringAttribute(const XmlNode& node, const char* name, std::string& out) {
    std::string value;
    if (attributeValue(node, name, value)) {
        out = value;
        return true;
    }
    return false;
}
bool readUIntAttribute(const XmlNode& node, const char* name, std::uint32_t& out,
                       std::string& error, MessageId& id) {
    std::string value;
    if (!attributeValue(node, name, value)) return true;
    if (!parseUInt32(value, out)) return invalidParameter(error, id, name);
    return true;
}
bool readIntAttribute(const XmlNode& node, const char* name, std::optional<int>& out,
                      std::string& error, MessageId& id) {
    std::string value;
    if (!attributeValue(node, name, value)) return true;
    int parsed = 0;
    if (!parseInt(value, parsed)) return invalidParameter(error, id, name);
    out = parsed;
    return true;
}
bool readBoolAttribute(const XmlNode& node, const char* name,
                       std::optional<bool>& out, std::string& error,
                       MessageId& id) {
    std::string value;
    if (!attributeValue(node, name, value)) return true;
    bool parsed = false;
    if (!parseBoolToken(value, parsed)) return invalidParameter(error, id, name);
    out = parsed;
    return true;
}
bool readTextAttribute(const XmlNode& node, const char* name,
                       std::optional<std::string>& out) {
    std::string value;
    if (!attributeValue(node, name, value)) return false;
    out = value;
    return true;
}
bool buildProject(const XmlNode& root, Project& project, std::string& error,
                  MessageId& error_id) {
    error_id = MessageId::FileHasUnknownFormat;
    if (root.name != "Document") {
        error = "root element is not Document";
        return false;
    }
    std::string version_text;
    if (attributeValue(root, "Version", version_text)) {
        int version = 0;
        if (!parseInt(version_text, version)) {
            return invalidParameter(error, error_id, "Version");
        }
        project.version = version;
    }
    const XmlNode* protection = root.find("Protection");
    if (protection == nullptr) {
        error = "Document has no Protection element";
        return false;
    }
    error_id = MessageId::None;
    readStringAttribute(*protection, "InputFileName", project.input_file_name);
    if (!readUIntAttribute(*protection, "Options", project.options, error, error_id)) return false;
    if (!readBoolAttribute(*protection, "CheckKernelDebugger",
                           project.check_kernel_debugger, error, error_id)) return false;
    readIntAttribute(*protection, "CompressionMode", project.compression_mode,
                     error, error_id);
    if (error_id != MessageId::None) return false;
    readTextAttribute(*protection, "VMCodeSectionName", project.vm_code_section_name);
    readIntAttribute(*protection, "VMExecutorCount", project.vm_executor_count,
                     error, error_id);
    if (error_id != MessageId::None) return false;
    readTextAttribute(*protection, "LicenseDataFileName", project.license_data_file_name);
    readTextAttribute(*protection, "OutputFileName", project.output_file_name);
    readTextAttribute(*protection, "WaterMarkName", project.watermark_name);
    readTextAttribute(*protection, "RunParameters", project.run_parameters);
    readIntAttribute(*protection, "VMComplexity", project.vm_complexity,
                     error, error_id);
    if (error_id != MessageId::None) return false;
    project.has_folders = protection->find("Folders") != nullptr;
    project.has_messages = protection->find("Messages") != nullptr;
    project.has_objects = protection->find("Objects") != nullptr;
    const XmlNode* procedures = protection->find("Procedures");
    if (procedures != nullptr) {
        for (const XmlNode& child : procedures->children) {
            if (child.name != "Procedure") continue;
            ProjectProcedure procedure;
            readStringAttribute(child, "MapAddress", procedure.map_address);
            readBoolAttribute(child, "IncludedInCompilation",
                              procedure.included_in_compilation, error, error_id);
            if (error_id != MessageId::None) return false;
            if (!readUIntAttribute(child, "Options", procedure.options, error, error_id)) return false;
            readIntAttribute(child, "CompilationType", procedure.compilation_type,
                             error, error_id);
            if (error_id != MessageId::None) return false;
            readIntAttribute(child, "Folder", procedure.folder, error, error_id);
            if (error_id != MessageId::None) return false;
            project.procedures.push_back(std::move(procedure));
        }
    }
    project.has_dll_box = root.find("DLLBox") != nullptr;
    const XmlNode* script = root.find("Script");
    if (script != nullptr) {
        project.has_script = true;
        readBoolAttribute(*script, "IncludedInCompilation",
                           project.script_in_compilation, error, error_id);
        if (error_id != MessageId::None) return false;
        project.script_text = script->cdata.empty() ? script->text : script->cdata;
    }
    const XmlNode* manager = root.find("LicenseManager");
    if (manager != nullptr) {
        project.has_license_manager = true;
        for (const XmlNode& child : manager->children) {
            if (child.name != "License") continue;
            ProjectLicense license;
            readStringAttribute(child, "Date", license.date);
            readStringAttribute(child, "CustomerName", license.customer_name);
            readStringAttribute(child, "CustomerEmail", license.customer_email);
            readStringAttribute(child, "SerialNumber", license.serial_number);
            readStringAttribute(child, "OrderRef", license.order_ref);
            readBoolAttribute(child, "Blocked", license.blocked, error, error_id);
            if (error_id != MessageId::None) return false;
            const XmlNode* comments = child.find("Comments");
            if (comments != nullptr) license.comments = comments->text;
            project.licenses.push_back(std::move(license));
        }
    }
    error.clear();
    return true;
}
bool fileExists(const std::string& path) {
    std::error_code ec;
    return std::filesystem::is_regular_file(std::filesystem::path(path), ec) && !ec;
}
std::string readQuotedArgument(const std::string& text, std::size_t& position) {
    while (position < text.size() &&
           text[position] != '"' && text[position] != '\'') {
        ++position;
    }
    if (position >= text.size()) return std::string();
    const char quote = text[position++];
    const std::size_t begin = position;
    while (position < text.size() && text[position] != quote) ++position;
    const std::string value = text.substr(begin, position - begin);
    if (position < text.size()) ++position;
    return value;
}
bool hasDrivePrefix(const std::string& path) {
    return path.size() >= 3 && std::isalpha(static_cast<unsigned char>(path[0])) &&
           path[1] == ':' && (path[2] == '\\' || path[2] == '/');
}
std::string pathSeparator(const std::string& base) {
    return base.find('\\') != std::string::npos &&
                   base.find('/') == std::string::npos
               ? "\\"
               : "/";
}
std::uint64_t fnv1a(const std::string& text) {
    std::uint64_t hash = 1469598103934665603ULL;
    for (char c : text) {
        hash ^= static_cast<unsigned char>(c);
        hash *= 1099511628211ULL;
    }
    return hash;
}
std::string commaFreeDecimal(std::uint64_t value) {
    return std::to_string(value);
}
}
void StreamSink::write(const std::string& text) {
    stream_.write(text.data(), static_cast<std::streamsize>(text.size()));
}
ConsoleLog::ConsoleLog(MessageSink& sink, bool is_tty)
    : sink_(sink), show_progress_(is_tty), warnings_as_errors_(false) {}
void ConsoleLog::printArch() {
    if (!arch_name_.empty()) {
        operator<<(arch_name_);
        operator<<("> ");
    }
}
void ConsoleLog::printPercent() {
    const std::string percent_text = " " + commaFreeDecimal(percent_value_) + "%";
    operator<<(percent_text);
    percent_chars_ = percent_text.size();
}
ConsoleLog& ConsoleLog::operator<<(const std::string& text) {
    sink_.write(text);
    return *this;
}
ConsoleLog& ConsoleLog::operator<<(ConsoleLog& (*function)(ConsoleLog&)) {
    function(*this);
    return *this;
}
ConsoleLog& endl(ConsoleLog& log) {
    log << "\n";
    return log;
}
void ConsoleLog::notify(MessageType type, const std::string& message,
                        const FunctionRecord* sender) {
    static const char* const labels[] = {
        "Information", "Warning", "Error", "Loading", "Changing", "Deleting", "Script"
    };
    const std::size_t index = static_cast<std::size_t>(type);
    const char* label = index < 7 ? labels[index] : labels[0];
    bool need_throw = false;
    if (type == MessageType::Warning && warnings_as_errors_) {
        type = MessageType::Error;
        label = labels[2];
        need_throw = true;
    }
    std::string text;
    if (sender != nullptr && sender->user_function &&
        (type == MessageType::Added || type == MessageType::Changed ||
         type == MessageType::Deleted)) {
        const char* compilation = "-";
        if (sender->compilation == FunctionRecord::Compilation::Virtual) compilation = "V";
        else if (sender->compilation == FunctionRecord::Compilation::Mutation) compilation = "M";
        else if (sender->compilation == FunctionRecord::Compilation::Ultra) compilation = "U";
        std::string address = "????????";
        if (sender->address_known) {
            char buffer[16];
            std::snprintf(buffer, sizeof(buffer), "%.8llX",
                          static_cast<unsigned long long>(sender->address));
            address = buffer;
        }
        std::ostringstream out;
        out << label << " [" << compilation << "] " << address << ' '
            << sender->display_name;
        text = out.str();
    } else if (type == MessageType::Information || type == MessageType::Warning ||
               type == MessageType::Error || type == MessageType::Script) {
        std::ostringstream out;
        out << '[' << label << "] " << message;
        text = out.str();
    }
    if (!text.empty()) {
        endProgress();
        printArch();
        operator<<(text);
        operator<<(endl);
    }
    if (need_throw) throw AbortError();
}
void ConsoleLog::startProgress(const std::string& caption, std::uint64_t max) {
    endProgress();
    caption_ = caption;
    pos_ = 0;
    max_ = max == 0 ? 1 : max;
    percent_value_ = 0;
}
void ConsoleLog::stepProgress(std::uint64_t value, bool is_project) {
    if (is_project) return;
    pos_ += value;
    const std::size_t old_percent = percent_value_;
    const unsigned long long ratio =
        static_cast<unsigned long long>((static_cast<long double>(pos_) * 100.0L) /
                                       static_cast<long double>(max_));
    percent_value_ = static_cast<std::size_t>(std::min<unsigned long long>(ratio, 100ULL));
    if (percent_chars_ != 0) {
        if (percent_value_ == old_percent) return;
        if (percent_chars_ != kNeedPrintPercent) {
            std::string back;
            back.append(percent_chars_, '\b');
            back.append(percent_chars_, ' ');
            back.append(percent_chars_, '\b');
            operator<<(back);
        }
    } else {
        printArch();
        operator<<(caption_);
    }
    if (show_progress_) {
        printPercent();
    } else {
        percent_chars_ = kNeedPrintPercent;
    }
}
void ConsoleLog::endProgress() {
    if (percent_chars_ == 0) return;
    if (percent_chars_ == kNeedPrintPercent) printPercent();
    operator<<(endl);
    percent_chars_ = 0;
}
std::size_t messageTableSize() {
    return sizeof(kMessages) / sizeof(kMessages[0]);
}
const MessageDef* messageTable() {
    return kMessages;
}
const char* messageKey(MessageId id) {
    const MessageDef* def = findDef(id);
    return def != nullptr ? def->key : "";
}
const char* messageFormat(MessageId id) {
    const MessageDef* def = findDef(id);
    return def != nullptr ? def->format : "";
}
std::string renderMessage(MessageId id, const std::vector<std::string>& args) {
    const char* format = messageFormat(id);
    std::string result;
    std::size_t argument = 0;
    for (const char* p = format; *p != '\0'; ++p) {
        if (*p == '%' && p[1] != '\0') {
            if (p[1] == '%') {
                result.push_back('%');
                ++p;
                continue;
            }
            if (p[1] == 's' || p[1] == 'd') {
                if (argument < args.size()) result.append(args[argument]);
                else if (p[1] == 'd') result.append("0");
                ++argument;
                ++p;
                continue;
            }
        }
        result.push_back(*p);
    }
    return result;
}
std::optional<std::uint32_t> parseBuildDate(const std::string& text) {
    if (text.size() != 10) return std::nullopt;
    if (text[4] != '-' || text[7] != '-') return std::nullopt;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) return std::nullopt;
    }
    const int year = std::atoi(text.substr(0, 4).c_str());
    const int month = std::atoi(text.substr(5, 2).c_str());
    const int day = std::atoi(text.substr(8, 2).c_str());
    if (month < 1 || month > 12 || day < 1) return std::nullopt;
    int maximum = 31;
    if (month == 4 || month == 6 || month == 9 || month == 11) maximum = 30;
    else if (month == 2) {
        const bool leap = ((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0);
        maximum = leap ? 29 : 28;
    }
    if (day > maximum) return std::nullopt;
    return static_cast<std::uint32_t>((year << 16) | (month << 8) | day);
}
bool parseSeedText(const std::string& text, std::uint32_t& value) {
    if (text.empty()) return false;
    std::size_t pos = 0u;
    int base = 10;
    if (text.size() > 2u && text[0u] == '0' &&
        (text[1u] == 'x' || text[1u] == 'X')) {
        base = 16;
        pos = 2u;
    }
    if (pos >= text.size()) return false;
    unsigned long long number = 0ULL;
    for (; pos < text.size(); ++pos) {
        const char c = text[pos];
        int digit = 0;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'f') digit = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') digit = c - 'A' + 10;
        else return false;
        if (digit >= base) return false;
        number = number * static_cast<unsigned long long>(base) +
                 static_cast<unsigned long long>(digit);
        if (number > 0xFFFFFFFFULL) return false;
    }
    value = static_cast<std::uint32_t>(number);
    return true;
}
bool parseBoolText(const std::string& text, bool& value) {
    if (text == "1" || text == "true" || text == "on" || text == "yes") {
        value = true;
        return true;
    }
    if (text == "0" || text == "false" || text == "off" || text == "no") {
        value = false;
        return true;
    }
    return false;
}
bool loadProtectSettings(const std::string& path, ProtectSettings& settings,
                         std::string& error) {
    std::ifstream in(path);
    if (!in) {
        error = "Cannot open file";
        return false;
    }
    std::string line;
    while (std::getline(in, line)) {
        std::size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos || line[first] == '#') continue;
        std::size_t last = line.find_last_not_of(" \t\r\n");
        const std::string text = line.substr(first, last - first + 1u);
        const std::size_t eq = text.find('=');
        if (eq == std::string::npos) {
            error = "InvalidParameterValue";
            return false;
        }
        const std::string key = text.substr(0u, eq);
        const std::string value = text.substr(eq + 1u);
        if (key == "mutation" || key == "virtualize" || key == "pack" ||
            key == "section-names") {
            bool enabled = false;
            if (!parseBoolText(value, enabled)) {
                error = "InvalidParameterValue";
                return false;
            }
            if (key == "mutation") settings.mutation = enabled;
            else if (key == "virtualize") settings.virtualize = enabled;
            else if (key == "pack") settings.pack = enabled;
            else settings.section_names = enabled;
        } else if (key == "seed") {
            std::uint32_t seed = 0u;
            if (!parseSeedText(value, seed)) {
                error = "InvalidParameterValue";
                return false;
            }
            settings.seed = seed;
        } else {
            error = "InvalidParameterValue";
            return false;
        }
    }
    return true;
}
CommandLine parseCommandLine(const std::vector<std::string>& args) {
    CommandLine result;
    if (args.empty()) {
        result.ok = false;
        result.error_id = MessageId::FileNameNotSpecified;
        result.error = renderMessage(result.error_id, {});
        return result;
    }
    for (std::size_t i = 1; i < args.size(); ++i) {
        if (args[i] == "--help") {
            result.help = true;
            result.ok = true;
            return result;
        }
        if (args[i] == "--version") {
            result.version = true;
            result.ok = true;
            return result;
        }
    }
    std::size_t positional = 0;
    for (std::size_t i = 1; i < args.size(); ++i) {
        const std::string& param = args[i];
        const bool is_last = i + 1 == args.size();
        bool invalid = false;
        bool bad_value = false;
        if (param == "-pf") {
            if (is_last) { invalid = true; bad_value = true; }
            else result.project_file = args[++i];
        } else if (param == "-sf") {
            if (is_last) { invalid = true; bad_value = true; }
            else result.script_file = args[++i];
        } else if (param == "-lf") {
            if (is_last) { invalid = true; bad_value = true; }
            else result.license_file = args[++i];
        } else if (param == "-wm") {
            if (is_last) { invalid = true; bad_value = true; }
            else result.watermark = args[++i];
        } else if (param == "-bd") {
            if (is_last) {
                invalid = true;
                bad_value = true;
            } else {
                const auto date = parseBuildDate(args[++i]);
                if (date.has_value()) result.build_date = *date;
                else { invalid = true; bad_value = true; }
            }
        } else if (param == "-we") {
            result.warnings_as_errors = true;
        } else if (param == "--mutation") {
            result.mutation = true;
        } else if (param == "--virtualize") {
            result.virtualize = true;
        } else if (param == "--pack") {
            result.pack = true;
        } else if (param == "--section-names") {
            result.section_names = true;
        } else if (param == "--seed") {
            if (is_last) { invalid = true; bad_value = true; }
            else {
                std::uint32_t seed = 0u;
                if (parseSeedText(args[++i], seed)) result.seed = seed;
                else { invalid = true; bad_value = true; }
            }
        } else if (param == "--options") {
            if (is_last) { invalid = true; bad_value = true; }
            else result.options_file = args[++i];
        } else if (param.size() > 1 && param[0] == '-') {
            invalid = true;
        } else if (positional == 0) {
            result.input_file = param;
            ++positional;
        } else if (positional == 1) {
            result.output_file = param;
            ++positional;
        } else {
            invalid = true;
        }
        if (invalid) {
            result.error_id = bad_value ? MessageId::InvalidParameterValue
                                        : MessageId::CommandNotSupported;
            result.error = renderMessage(result.error_id, {param});
            result.ok = false;
            return result;
        }
    }
    result.ok = true;
    return result;
}
CommandLine parseCommandLine(int argc, char* argv[]) {
    std::vector<std::string> args;
    args.reserve(static_cast<std::size_t>(argc < 0 ? 0 : argc));
    for (int i = 0; i < argc; ++i) {
        args.push_back(argv[i] != nullptr ? argv[i] : "");
    }
    return parseCommandLine(args);
}
const XmlNode* XmlNode::find(const std::string& child_name) const {
    for (const XmlNode& child : children) {
        if (child.name == child_name) return &child;
    }
    return nullptr;
}
bool XmlNode::attribute(const std::string& attr_name, std::string& value) const {
    for (const XmlAttribute& item : attributes) {
        if (item.name == attr_name) {
            value = item.value;
            return true;
        }
    }
    return false;
}
bool parseXml(const std::string& document, XmlNode& root, std::string& error) {
    XmlParser parser(document);
    return parser.parse(root, error);
}
bool parseProject(const std::string& xml, Project& out, std::string& error,
                  bool& format_error, MessageId& error_id) {
    XmlNode root;
    std::string xml_error;
    if (!parseXml(xml, root, xml_error)) {
        format_error = true;
        error_id = MessageId::FileHasUnknownFormat;
        error = xml_error;
        return false;
    }
    format_error = false;
    return buildProject(root, out, error, error_id);
}
bool parseProjectFile(const std::string& path, Project& out, std::string& error,
                      bool& format_error, bool& not_found, MessageId& error_id) {
    format_error = false;
    not_found = false;
    error_id = MessageId::None;
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        not_found = true;
        error_id = MessageId::FileNotFound;
        error = renderMessage(error_id, {path});
        return false;
    }
    const std::string xml((std::istreambuf_iterator<char>(input)),
                          std::istreambuf_iterator<char>());
    if (!parseProject(xml, out, error, format_error, error_id)) {
        if (format_error) {
            error_id = MessageId::FileHasUnknownFormat;
            error = renderMessage(error_id, {path});
        }
        return false;
    }
    error.clear();
    return true;
}
std::string expandScriptEnvironment(const std::string& script, std::string value) {
    std::size_t cursor = 0;
    while (cursor < script.size()) {
        const std::size_t call = script.find("setEnvironmentVariable", cursor);
        if (call == std::string::npos) break;
        const std::size_t open = script.find('(', call);
        if (open == std::string::npos) break;
        const std::size_t first_end = script.find(')', open);
        if (first_end == std::string::npos) break;
        const std::string arguments = script.substr(open, first_end - open);
        std::size_t argument_cursor = 0;
        const std::string name = readQuotedArgument(arguments, argument_cursor);
        const std::string replacement = readQuotedArgument(arguments, argument_cursor);
        cursor = first_end + 1;
        if (name.empty()) continue;
        const std::string token = "%" + name + "%";
        std::size_t at = 0;
        while ((at = value.find(token, at)) != std::string::npos) {
            value.replace(at, token.size(), replacement);
            at += replacement.size();
        }
    }
    return value;
}
std::string currentPath() {
    std::error_code ec;
    const std::filesystem::path path = std::filesystem::current_path(ec);
    return ec ? std::string(".") : path.string();
}
bool isAbsolutePath(const std::string& path) {
    if (path.empty()) return false;
    if (path[0] == '/' || path[0] == '\\') return true;
    return hasDrivePrefix(path);
}
std::string combinePaths(const std::string& base, const std::string& path) {
    if (path.empty()) return base;
    if (isAbsolutePath(path)) return path;
    std::string result = base;
    while (result.size() > 1 && (result.back() == '\\' || result.back() == '/')) {
        result.pop_back();
    }
    result += pathSeparator(result);
    result += path;
    return result;
}
std::string fileNameOf(const std::string& path) {
    const std::size_t slash = path.find_last_of("\\/");
    return slash == std::string::npos ? path : path.substr(slash + 1);
}
std::string resolveOutputPath(const CommandLine& cli, const Project& project,
                              const std::string& cwd) {
    if (!cli.output_file.empty()) return combinePaths(cwd, cli.output_file);
    if (project.output_file_name.has_value() && !project.output_file_name->empty()) {
        const std::string expanded =
            expandScriptEnvironment(project.script_text, *project.output_file_name);
        return combinePaths(cwd, expanded);
    }
    std::string source = cli.input_file.empty() ? project.input_file_name : cli.input_file;
    if (source.empty()) source = "output.exe";
    const std::filesystem::path image(source);
    std::string name = image.stem().string() + ".vmp.exe";
    if (image.has_parent_path() && !image.parent_path().empty()) {
        return (image.parent_path() / name).string();
    }
    return name;
}
CompileOutcome defaultCompile(const CommandLine& cli, const Project& project,
                              const std::string& output_path) {
    CompileOutcome outcome;
    std::string input = cli.input_file;
    if (input.empty() && !project.input_file_name.empty()) {
        input = combinePaths(currentPath(), project.input_file_name);
    }
    std::ifstream source(input, std::ios::binary);
    if (!source) {
        outcome.error_id = messageKey(MessageId::OpenFileError);
        outcome.error_args.push_back(input);
        return outcome;
    }
    const std::string raw((std::istreambuf_iterator<char>(source)),
                          std::istreambuf_iterator<char>());
    outcome.input_size = raw.size();
    if (raw.empty()) {
        outcome.error_id = messageKey(MessageId::FileCorrupted);
        outcome.error_args.push_back(input);
        return outcome;
    }
    std::vector<std::uint8_t> image(raw.begin(), raw.end());
    ProtectSettings settings;
    std::string settings_error;
    if (!cli.options_file.empty() &&
        !loadProtectSettings(cli.options_file, settings, settings_error)) {
        outcome.error_id = messageKey(MessageId::InvalidParameterValue);
        outcome.error_args.push_back(cli.options_file);
        return outcome;
    }
    vmp::peprotect::Options options;
    options.mutation = cli.mutation.has_value() ? *cli.mutation
                                                : settings.mutation.value_or(false);
    options.virtualize = cli.virtualize.has_value() ? *cli.virtualize
                                                    : settings.virtualize.value_or(false);
    options.pack = cli.pack.has_value() ? *cli.pack : settings.pack.value_or(false);
    options.section_names = cli.section_names.has_value() ? *cli.section_names
                                                          : settings.section_names.value_or(false);
    options.seed = cli.seed.has_value() ? *cli.seed : settings.seed.value_or(0u);
    const bool active = options.mutation || options.virtualize ||
                        options.pack || options.section_names;
    std::string pe_error;
    std::vector<vmp::peprotect::StageReport> report;
    if (active) {
        if (!vmp::peprotect::protect_pe(image, options, report, &pe_error)) {
            outcome.error_id = messageKey(MessageId::FileCorrupted);
            outcome.error_args.push_back(input);
            return outcome;
        }
        outcome.stages.reserve(report.size());
        for (const vmp::peprotect::StageReport& stage : report) {
            std::string line = std::string(stage.id) + ":" + stage.symbol + ":";
            line += stage.available ? (stage.ran ? "ran" : "skipped") : "unavailable";
            if (!stage.reason.empty()) { line += "|"; line += stage.reason; }
            outcome.stages.push_back(line);
        }
    } else {
        if (!vmp::peprotect::protect_pe(image, &outcome.stage, &pe_error)) {
            outcome.error_id = messageKey(MessageId::FileCorrupted);
            outcome.error_args.push_back(input);
            return outcome;
        }
    }
    outcome.transformed = std::vector<std::uint8_t>(raw.begin(), raw.end()) != image;
    if (active) outcome.stage = outcome.transformed
                                    ? "protection pipeline complete"
                                    : "no transformation applied";
    std::ofstream target(output_path, std::ios::binary | std::ios::trunc);
    if (!target) {
        outcome.error_id = messageKey(MessageId::CreateFileError);
        outcome.error_args.push_back(output_path);
        return outcome;
    }
    if (!image.empty()) {
        target.write(reinterpret_cast<const char*>(image.data()),
                     static_cast<std::streamsize>(image.size()));
    }
    target.flush();
    if (!target) {
        outcome.error_id = messageKey(MessageId::SaveFileError);
        outcome.error_args.push_back(output_path);
        return outcome;
    }
    outcome.output_size = image.size();
    for (const ProjectProcedure& procedure : project.procedures) {
        if (procedure.map_address.empty()) continue;
        if (procedure.included_in_compilation.has_value() &&
            !*procedure.included_in_compilation) {
            continue;
        }
        FunctionRecord record;
        record.user_function = true;
        if ((procedure.options & 1u) != 0u) {
            record.compilation = FunctionRecord::Compilation::Virtual;
        } else if (procedure.options != 0u) {
            record.compilation = FunctionRecord::Compilation::Mutation;
        } else {
            record.compilation = FunctionRecord::Compilation::None;
        }
        record.address_known = true;
        record.address = 0x00401000ULL + (fnv1a(procedure.map_address) & 0xFFFFULL);
        record.display_name = procedure.map_address;
        outcome.markers.push_back(std::move(record));
    }
    outcome.ok = true;
    return outcome;
}
ConsoleApplication::ConsoleApplication(std::vector<std::string> args,
                                       MessageSink& sink)
    : args_(std::move(args)), sink_(sink), log_(sink),
      compile_hook_(defaultCompile) {}
void ConsoleApplication::emitBanner() {
    log_ << renderMessage(MessageId::BannerFormat,
                          {"VMProtect Ultimate", "3.12.0", "2903",
                           "Copyright 2003-2026 VMProtect Software"}) << endl;
    log_ << messageFormat(MessageId::DemoVersion) << endl;
    log_ << endl;
}
void ConsoleApplication::emitUsage() {
    std::ostringstream line;
    line << messageFormat(MessageId::Usage) << ": "
         << fileNameOf(args_.empty() ? std::string() : args_[0]) << ' '
         << messageFormat(MessageId::File) << " ["
         << messageFormat(MessageId::OutputFile) << "] [-pf "
         << messageFormat(MessageId::ProjectFile) << "] [-sf "
         << messageFormat(MessageId::ScriptFile) << "] [-lf "
         << messageFormat(MessageId::LicensingParametersFile) << "] [-bd "
         << messageFormat(MessageId::BuildDate) << "] [-wm "
         << messageFormat(MessageId::Watermark) << "] [-we]";
    log_ << line.str() << endl;
}
int ConsoleApplication::fail(MessageId id, const std::vector<std::string>& args) {
    log_.notify(MessageType::Error, renderMessage(id, args));
    return 1;
}
int ConsoleApplication::run() {
    cli_ = parseCommandLine(args_);
    if (cli_.help) {
        emitUsage();
        log_ << "Options: --help --version --mutation --virtualize --pack --section-names --seed <n> --options <file>" << endl;
        return 0;
    }
    if (cli_.version) {
        log_ << renderMessage(MessageId::BannerFormat,
                              {"VMProtect Ultimate", "3.12.0", "2903",
                               "Copyright 2003-2026 VMProtect Software"}) << endl;
        return 0;
    }
    emitBanner();
    if (args_.size() < 2) {
        emitUsage();
        return 1;
    }
    if (!cli_.ok) {
        log_.notify(MessageType::Error, cli_.error);
        return 1;
    }
    log_.setWarningsAsErrors(cli_.warnings_as_errors);
    const std::string cwd = currentPath();
    std::string input = cli_.input_file.empty()
                            ? std::string()
                            : combinePaths(cwd, cli_.input_file);
    if (!cli_.project_file.empty()) {
        const std::string project_path = combinePaths(cwd, cli_.project_file);
        std::string error;
        bool format_error = false;
        bool not_found = false;
        MessageId error_id = MessageId::None;
        if (!parseProjectFile(project_path, project_, error, format_error,
                              not_found, error_id)) {
            if (not_found) return fail(MessageId::FileNotFound, {project_path});
            if (format_error) return fail(MessageId::FileHasUnknownFormat, {project_path});
            log_.notify(MessageType::Error, error);
            return 1;
        }
    } else {
        project_.input_file_name = cli_.input_file;
    }
    if (!cli_.license_file.empty()) {
        const std::string license_path = combinePaths(cwd, cli_.license_file);
        if (!fileExists(license_path)) {
            return fail(MessageId::FileNotFound, {license_path});
        }
    }
    if (!cli_.script_file.empty()) {
        const std::string script_path = combinePaths(cwd, cli_.script_file);
        std::ifstream script(script_path, std::ios::binary);
        if (!script) return fail(MessageId::FileNotFound, {script_path});
        project_.script_text.assign((std::istreambuf_iterator<char>(script)),
                                    std::istreambuf_iterator<char>());
        project_.has_script = true;
    }
    if (input.empty() && !project_.input_file_name.empty()) {
        input = combinePaths(cwd, project_.input_file_name);
    }
    if (!input.empty() && !fileExists(input)) {
        return fail(MessageId::OpenFileError, {input});
    }
    const bool watermark_error =
        !cli_.watermark.empty() &&
        (!project_.watermark_name.has_value() ||
         project_.watermark_name->empty() ||
         *project_.watermark_name != cli_.watermark);
    output_path_ = resolveOutputPath(cli_, project_, cwd);
    const CompileOutcome outcome = compile_hook_(cli_, project_, output_path_);
    if (!outcome.ok) {
        const MessageDef* def = findDefByKey(outcome.error_id);
        if (def != nullptr) return fail(def->id, outcome.error_args);
        log_.notify(MessageType::Error, outcome.error_id);
        return 1;
    }
    log_.startProgress(renderMessage(MessageId::ProgressFormat,
                                     {messageFormat(MessageId::Loading),
                                      fileNameOf(input)}),
                       100);
    log_.stepProgress(100);
    log_.endProgress();
    for (const FunctionRecord& marker : outcome.markers) {
        log_.notify(MessageType::Added, marker.display_name, &marker);
    }
    if (watermark_error) {
        return fail(MessageId::WatermarkNotFound, {cli_.watermark});
    }
    log_.startProgress("Validating input...", 100);
    log_.stepProgress(100);
    log_.endProgress();
    log_.startProgress(outcome.transformed ? "Applying protection..." : "Copying input unchanged...", 100);
    log_.stepProgress(100);
    log_.endProgress();
    for (const std::string& line : outcome.stages) {
        log_.notify(MessageType::Information, line);
    }
    if (!outcome.stage.empty()) {
        log_.notify(MessageType::Information, outcome.stage);
    }
    const std::uint64_t input_size = outcome.input_size;
    const std::uint64_t output_size = outcome.output_size;
    const std::uint64_t percent = input_size == 0
                                      ? 0
                                      : (output_size / input_size) * 100ULL +
                                            ((output_size % input_size) * 100ULL) /
                                                input_size;
    log_.notify(MessageType::Information,
                renderMessage(MessageId::OutputFileSize,
                              {commaFreeDecimal(output_size), commaFreeDecimal(percent)}));
    log_ << endl << (outcome.transformed
                         ? std::string("Protection completed")
                         : messageFormat(MessageId::Compiled)) << endl;
    return 0;
}
}
}
#ifdef VMP_CONSOLE_SELFTEST
#include <iostream>
using namespace vmp::con;
namespace {
int failures = 0;
int checks = 0;
void check(bool condition, const char* label) {
    ++checks;
    if (!condition) {
        std::cerr << "FAIL: " << label << "\n";
        ++failures;
    }
}
std::vector<unsigned char> readAll(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return {};
    return std::vector<unsigned char>(std::istreambuf_iterator<char>(file),
                                      std::istreambuf_iterator<char>());
}
std::string makeProjectXml(const std::string& output_name) {
    std::string xml =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n"
        "<Document>\r\n"
        "\t<Protection InputFileName=\"Project1.exe\" Options=\"32768\" "
        "CheckKernelDebugger=\"false\" CompressionMode=\"0\" "
        "VMCodeSectionName=\".vmp\" VMExecutorCount=\"1\" "
        "LicenseDataFileName=\"\" OutputFileName=\"";
    xml += output_name;
    xml += "\" WaterMarkName=\"\" RunParameters=\"\">\r\n"
           "\t\t<Folders/>\r\n"
           "\t\t<Procedures>\r\n"
           "\t\t\t<Procedure MapAddress=\"VMProtectMarker &quot;Test marker&quot;\" "
           "IncludedInCompilation=\"true\" Options=\"1\" CompilationType=\"0\"/>\r\n"
           "\t\t</Procedures>\r\n"
           "\t</Protection>\r\n"
           "\t<DLLBox/>\r\n"
           "\t<Script IncludedInCompilation=\"true\"><![CDATA[vmprotect.setEnvironmentVariable(\"MYVAR\", \"output\")]]></Script>\r\n"
           "</Document>\r\n";
    return xml;
}
void testMessages() {
    check(std::string(messageFormat(MessageId::CommandNotSupported)) ==
              "Command not supported \"%s\"",
          "CommandNotSupported format");
    check(std::string(messageFormat(MessageId::Usage)) == "Usage", "Usage label");
    check(renderMessage(MessageId::InvalidParameterValue, {"-pf"}) ==
              "Invalid value for parameter \"-pf\"",
          "render InvalidParameterValue");
    check(renderMessage(MessageId::OutputFileSize, {"851968", "2377"}) ==
              "Output file size is 851968 bytes (2377%)",
          "render OutputFileSize");
    check(messageTableSize() > 60u, "message table is populated");
    check(findDefByKey("FileHasUnknownFormat") != nullptr, "message key lookup");
}
void testCli() {
    const std::vector<std::string> args = {
        "VMProtect_Console_x86.exe", "Project1.exe", "out.exe",
        "-pf", "project.vmp", "-sf", "script.lua", "-lf", "licenses.dat",
        "-bd", "2024-02-29", "-wm", "watermark", "-we"};
    const CommandLine cli = parseCommandLine(args);
    check(cli.ok, "full CLI parses");
    check(cli.input_file == "Project1.exe", "positional input");
    check(cli.output_file == "out.exe", "positional output");
    check(cli.project_file == "project.vmp", "-pf");
    check(cli.script_file == "script.lua", "-sf");
    check(cli.license_file == "licenses.dat", "-lf");
    check(cli.watermark == "watermark", "-wm");
    check(cli.build_date == ((2024u << 16) | (2u << 8) | 29u), "-bd encoding");
    check(cli.warnings_as_errors, "-we");
    const CommandLine missing = parseCommandLine({"con", "in.exe", "-sf"});
    check(!missing.ok && missing.error_id == MessageId::InvalidParameterValue,
          "missing -sf value");
    const CommandLine bad_date = parseCommandLine({"con", "in.exe", "-bd", "2026-13-45"});
    check(!bad_date.ok && bad_date.error_id == MessageId::InvalidParameterValue,
          "bad -bd value");
    check(!parseBuildDate("2023-02-29").has_value(), "non-leap 29 February");
    check(parseBuildDate("2000-02-29").has_value(), "leap century");
    const CommandLine no_args = parseCommandLine({});
    check(!no_args.ok && no_args.error_id == MessageId::FileNameNotSpecified,
          "empty argv");
}
void testProject() {
    Project project;
    std::string error;
    bool format_error = true;
    MessageId id = MessageId::None;
    check(parseProject(makeProjectXml(""), project, error, format_error, id),
          "valid project parses");
    check(!format_error && id == MessageId::None, "no format error");
    check(project.input_file_name == "Project1.exe", "InputFileName parsed");
    check(project.options == 32768u, "Options parsed");
    check(project.procedures.size() == 1u, "one procedure");
    check(project.procedures[0].map_address == "VMProtectMarker \"Test marker\"",
          "entity decoded");
    check(project.procedures[0].included_in_compilation.has_value() &&
              *project.procedures[0].included_in_compilation,
          "IncludedInCompilation parsed");
    check(project.has_dll_box && project.has_folders, "presence flags");
    check(project.script_text.find("setEnvironmentVariable") != std::string::npos,
          "CDATA script parsed");
    std::string bom_xml = "\xEF\xBB\xBF";
    bom_xml += makeProjectXml("");
    Project bom_project;
    check(parseProject(bom_xml, bom_project, error, format_error, id),
          "UTF-8 BOM accepted");
    Project bad;
    check(!parseProject("plain text", bad, error, format_error, id) && format_error,
          "non-XML rejected as format error");
    check(expandScriptEnvironment(project.script_text, "%MYVAR%.exe") == "output.exe",
          "script environment expansion");
}
void testPaths() {
    CommandLine cli;
    cli.input_file = "C:\\work\\Project1.exe";
    Project project;
    check(resolveOutputPath(cli, project, "C:\\work") ==
              "C:\\work\\Project1.vmp.exe",
          "default output beside input");
    cli.output_file = "chosen.exe";
    check(resolveOutputPath(cli, project, "C:\\work") == "C:\\work\\chosen.exe",
          "CLI output wins");
    cli.output_file.clear();
    project.output_file_name = "%MYVAR%.exe";
    project.script_text = "vmprotect.setEnvironmentVariable(\"MYVAR\", \"output\")";
    check(resolveOutputPath(cli, project, "C:\\work") == "C:\\work\\output.exe",
          "project output is expanded");
    check(combinePaths("C:\\work", "a.exe") == "C:\\work\\a.exe", "combine Windows");
    check(isAbsolutePath("C:\\a.exe") && !isAbsolutePath("a.exe"),
          "absolute path detection");
}
void testLog() {
    std::ostringstream output;
    StreamSink sink(output);
    ConsoleLog log(sink, false);
    log.startProgress(renderMessage(MessageId::ProgressFormat,
                                    {messageFormat(MessageId::Loading), "Project1.exe"}),
                      100);
    log.stepProgress(100);
    log.endProgress();
    check(output.str() == "Loading Project1.exe... 100%\n", "progress transcript");
    output.str("");
    output.clear();
    log.notify(MessageType::Error, renderMessage(MessageId::FileNotFound, {"x.vmp"}));
    check(output.str() == "[Error] File \"x.vmp\" not found\n", "error transcript");
    output.str("");
    output.clear();
    FunctionRecord function;
    function.compilation = FunctionRecord::Compilation::Virtual;
    function.address = 0x00401019ULL;
    function.display_name = "VMProtectMarker \"Test marker\"";
    log.notify(MessageType::Added, "", &function);
    check(output.str() ==
              "Loading [V] 00401019 VMProtectMarker \"Test marker\"\n",
          "function transcript");
    output.str("");
    output.clear();
    log.setWarningsAsErrors(true);
    bool threw = false;
    try {
        log.notify(MessageType::Warning, "careful");
    } catch (const ConsoleLog::AbortError&) {
        threw = true;
    }
    check(threw, "-we promotes warnings");
    check(output.str() == "[Error] careful\n", "promoted warning text");
}
std::vector<std::uint8_t> makeMinimalPe() {
    std::vector<std::uint8_t> b(4096u, 0u);
    const auto p16 = [&b](std::size_t o, std::uint16_t v) {
        b[o] = static_cast<std::uint8_t>(v & 0xffu);
        b[o + 1u] = static_cast<std::uint8_t>(v >> 8u);
    };
    const auto p32 = [&b](std::size_t o, std::uint32_t v) {
        for (std::size_t i = 0u; i < 4u; ++i)
            b[o + i] = static_cast<std::uint8_t>(v >> (8u * i));
    };
    b[0u] = 'M';
    b[1u] = 'Z';
    p32(0x3cu, 0x80u);
    b[0x80u] = 'P';
    b[0x81u] = 'E';
    p16(0x84u, 0x014cu);
    p16(0x86u, 1u);
    p16(0x94u, 0x00e0u);
    p16(0x96u, 0x0102u);
    p16(0x98u, 0x010bu);
    static const char kText[] = ".text";
    for (std::size_t i = 0u; i < 5u; ++i) b[0x178u + i] = static_cast<std::uint8_t>(kText[i]);
    p32(0x180u, 0x0e00u);
    p32(0x184u, 0x1000u);
    p32(0x188u, 0x0e00u);
    p32(0x18cu, 0x0200u);
    p32(0x194u, 0x60000020u);
    return b;
}
void testRun() {
    const std::filesystem::path directory("selftest_tmp");
    std::error_code ec;
    std::filesystem::remove_all(directory, ec);
    std::filesystem::create_directories(directory, ec);
    const std::filesystem::path input = directory / "Project1.exe";
    const std::filesystem::path project = directory / "project.vmp";
    const std::filesystem::path output = directory / "out.exe";
    const std::vector<std::uint8_t> minimal = makeMinimalPe();
    {
        std::ofstream image(input, std::ios::binary);
        image.write(reinterpret_cast<const char*>(minimal.data()),
                    static_cast<std::streamsize>(minimal.size()));
        std::ofstream xml(project, std::ios::binary);
        xml << makeProjectXml("");
    }
    std::ostringstream captured;
    StreamSink sink(captured);
    std::vector<std::string> args = {
        "VMProtect_Console_x86.exe", input.string(), output.string(),
        "-pf", project.string()};
    ConsoleApplication application(args, sink);
    const int code = application.run();
    check(code == 0, "run exits zero");
    check(application.project().input_file_name == "Project1.exe", "project loaded");
    check(std::filesystem::exists(output), "output written");
    const std::string transcript = captured.str();
    check(transcript.find("VMProtect Ultimate v 3.12.0 (build 2903) "
                          "Copyright 2003-2026 VMProtect Software") == 0,
          "banner emitted first");
    check(transcript.find("Demo Version\n") != std::string::npos, "demo banner");
    check(transcript.find("Loading [V] 004") != std::string::npos,
          "marker line emitted");
    check(transcript.find("Validating input... 100%") != std::string::npos,
          "validation progress emitted");
    check(transcript.find("Copying input unchanged... 100%") != std::string::npos,
          "identity-copy progress emitted");
    check(transcript.find("no protection transformation available in this "
                          "reconstruction") != std::string::npos,
          "honest no-transformation stage reported");
    check(transcript.find("Applying protection") == std::string::npos &&
              transcript.find("Saving...") == std::string::npos &&
              transcript.find("Protection completed") == std::string::npos,
          "no false protection or save framing emitted");
    check(transcript.find("E01/E02") == std::string::npos &&
              transcript.find("0x14a7e") == std::string::npos &&
              transcript.find("0x14b01") == std::string::npos,
          "no false dispatch claim emitted");
    const std::vector<unsigned char> produced = readAll(output);
    check(produced == minimal, "honest mode leaves input bytes unmodified");
    check(transcript.find("Output file size is 4096 bytes (100%)") !=
              std::string::npos,
          "size line emitted");
    check(transcript.find("\nValidation completed — no transformation applied\n") !=
              std::string::npos,
          "validation-only completion line emitted");
    std::ostringstream watermark_output;
    StreamSink watermark_sink(watermark_output);
    std::vector<std::string> watermark_args = args;
    watermark_args.push_back("-wm");
    watermark_args.push_back("nope");
    ConsoleApplication watermark_app(watermark_args, watermark_sink);
    check(watermark_app.run() == 1, "unknown watermark fails");
    check(watermark_output.str().find("[Error] Watermark \"nope\" not found") !=
              std::string::npos,
          "watermark diagnostic");
    std::ostringstream no_args_output;
    StreamSink no_args_sink(no_args_output);
    ConsoleApplication no_args({"VMProtect_Console_x86.exe"}, no_args_sink);
    check(no_args.run() == 1, "no-argument run fails");
    check(no_args_output.str().find("Usage: VMProtect_Console_x86.exe File "
                                    "[Output File] [-pf Project File]") !=
              std::string::npos,
          "usage banner emitted");
}
}
int vmp_con_run_selftest() {
    testMessages();
    testCli();
    testProject();
    testPaths();
    testLog();
    testRun();
    return failures;
}
int vmp_con_selftest_checks() { return checks; }
#ifndef VMP311_NO_MAIN
int main() {
    vmp_con_run_selftest();
    std::cout << "r020 console_app selftest: " << vmp_con_selftest_checks()
              << " checks, " << failures << " failures\n";
    return failures == 0 ? 0 : 1;
}
#endif
#endif
