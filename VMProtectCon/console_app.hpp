#ifndef VMP_SWARM_R020_CONSOLE_APP_HPP
#define VMP_SWARM_R020_CONSOLE_APP_HPP
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <optional>
#include <string>
#include <utility>
#include <vector>
namespace vmp {
namespace con {
enum class MessageId {
    None,
    ActivationServerNotSpecified,
    AddressUsedByFunction,
    CommandNotSupported,
    CreateFileError,
    CreateSegmentError,
    CustomerNameTooLong,
    DemoVersion,
    EmailTooLong,
    FileCanNotBePacked,
    FileCorrupted,
    FileHasIncorrectFormat,
    FileHasNoCodeSegment,
    FileHasUnknownFormat,
    FileHasUnsupportedProcessor,
    FileHasUnsupportedSubsystem,
    FileNameNotSpecified,
    FileNotFound,
    FunctionNotFound,
    FunctionsForProtectionNotSelected,
    ImportLicensesError,
    ImportSerialNumberError,
    InvalidHWID,
    InvalidParameterValue,
    InvalidProductCode,
    LicensingParametersNotInitialized,
    LicensingSystemNotSupported,
    MAPFileHasIncorrectTimeStamp,
    MarkerExists,
    MinimalFunctionSize,
    ModuleNotSpecified,
    NotEnoughPlace,
    OpenFileError,
    OpenModuleError,
    OptionNotAvailable,
    ProcessNotSpecified,
    SaveFileError,
    SegmentCanNotBePacked,
    SerialNumberError,
    SerialNumberRequired,
    SerialNumberTooLong,
    UserDataTooLong,
    WatermarkIsDisabled,
    WatermarkIsUsed,
    WatermarkNotFound,
    Compiled,
    OutputFileSize,
    Information,
    Warning,
    Error,
    Loading,
    Changing,
    Deleting,
    Script,
    Usage,
    Help,
    File,
    OutputFile,
    ProjectFile,
    ScriptFile,
    LicensingParametersFile,
    BuildDate,
    Watermark,
    ProgressFormat,
    ProgressPercent,
    BannerFormat,
};
enum class MessageType {
    Information,
    Warning,
    Error,
    Added,
    Changed,
    Deleted,
    Script
};
struct FunctionRecord {
    enum class Compilation { Virtual, Mutation, Ultra, None };
    bool user_function = true;
    Compilation compilation = Compilation::Virtual;
    bool address_known = true;
    std::uint64_t address = 0;
    std::string display_name;
};
class MessageSink {
public:
    virtual ~MessageSink() = default;
    virtual void write(const std::string& text) = 0;
};
class StreamSink : public MessageSink {
public:
    explicit StreamSink(std::ostream& stream) : stream_(stream) {}
    void write(const std::string& text) override;
private:
    std::ostream& stream_;
};
class ConsoleLog {
public:
    explicit ConsoleLog(MessageSink& sink, bool is_tty = false);
    void notify(MessageType type, const std::string& message,
                const FunctionRecord* sender = nullptr);
    void startProgress(const std::string& caption, std::uint64_t max);
    void stepProgress(std::uint64_t value, bool is_project = false);
    void endProgress();
    void setWarningsAsErrors(bool value) { warnings_as_errors_ = value; }
    bool warningsAsErrors() const { return warnings_as_errors_; }
    void setArchName(const std::string& name) { arch_name_ = name; }
    const std::string& archName() const { return arch_name_; }
    ConsoleLog& operator<<(const std::string& text);
    ConsoleLog& operator<<(ConsoleLog& (*function)(ConsoleLog&));
    struct AbortError {};
private:
    static const std::size_t kNeedPrintPercent = static_cast<std::size_t>(-1);
    void printArch();
    void printPercent();
    MessageSink& sink_;
    bool show_progress_;
    bool warnings_as_errors_;
    std::string arch_name_;
    std::string caption_;
    std::uint64_t pos_ = 0;
    std::uint64_t max_ = 0;
    std::size_t percent_value_ = 0;
    std::size_t percent_chars_ = 0;
};
ConsoleLog& endl(ConsoleLog& log);
struct CommandLine {
    std::string input_file;
    std::string output_file;
    std::string project_file;
    std::string script_file;
    std::string license_file;
    std::string watermark;
    std::uint32_t build_date = 0;
    bool warnings_as_errors = false;
    std::optional<bool> mutation;
    std::optional<bool> virtualize;
    std::optional<bool> pack;
    std::optional<bool> section_names;
    std::optional<std::uint32_t> seed;
    std::string options_file;
    bool help = false;
    bool version = false;
    bool ok = false;
    MessageId error_id = MessageId::None;
    std::string error;
    bool hasError() const { return !error.empty(); }
};
CommandLine parseCommandLine(const std::vector<std::string>& args);
CommandLine parseCommandLine(int argc, char* argv[]);
std::optional<std::uint32_t> parseBuildDate(const std::string& text);
struct MessageDef {
    MessageId id;
    const char* key;
    const char* format;
};
std::size_t messageTableSize();
const MessageDef* messageTable();
const char* messageKey(MessageId id);
const char* messageFormat(MessageId id);
std::string renderMessage(MessageId id, const std::vector<std::string>& args);
struct XmlAttribute {
    std::string name;
    std::string value;
};
struct XmlNode {
    std::string name;
    std::vector<XmlAttribute> attributes;
    std::string text;
    std::string cdata;
    bool self_closing = false;
    std::vector<XmlNode> children;
    const XmlNode* find(const std::string& child_name) const;
    bool attribute(const std::string& name, std::string& value) const;
};
bool parseXml(const std::string& document, XmlNode& root, std::string& error);
struct ProjectProcedure {
    std::string map_address;
    std::optional<bool> included_in_compilation;
    std::uint32_t options = 0;
    std::optional<int> compilation_type;
    std::optional<int> folder;
};
struct ProjectLicense {
    std::string date;
    std::string customer_name;
    std::string customer_email;
    std::string serial_number;
    std::string order_ref;
    std::optional<bool> blocked;
    std::string comments;
};
struct Project {
    std::optional<int> version;
    std::string input_file_name;
    std::uint32_t options = 0;
    std::optional<bool> check_kernel_debugger;
    std::optional<int> compression_mode;
    std::optional<std::string> vm_code_section_name;
    std::optional<int> vm_executor_count;
    std::optional<std::string> license_data_file_name;
    std::optional<std::string> output_file_name;
    std::optional<std::string> watermark_name;
    std::optional<std::string> run_parameters;
    std::optional<int> vm_complexity;
    bool has_folders = false;
    bool has_messages = false;
    bool has_objects = false;
    bool has_dll_box = false;
    bool has_script = false;
    std::optional<bool> script_in_compilation;
    std::string script_text;
    std::vector<ProjectProcedure> procedures;
    std::vector<ProjectLicense> licenses;
    bool has_license_manager = false;
};
bool parseProject(const std::string& xml, Project& out, std::string& error,
                  bool& format_error, MessageId& error_id);
bool parseProjectFile(const std::string& path, Project& out,
                      std::string& error, bool& format_error, bool& not_found,
                      MessageId& error_id);
std::string expandScriptEnvironment(const std::string& script, std::string value);
std::string currentPath();
bool isAbsolutePath(const std::string& path);
std::string combinePaths(const std::string& base, const std::string& path);
std::string fileNameOf(const std::string& path);
std::string resolveOutputPath(const CommandLine& cli, const Project& project,
                              const std::string& cwd);
struct CompileOutcome {
    bool ok = false;
    bool transformed = false;
    std::string error_id;
    std::vector<std::string> error_args;
    std::vector<FunctionRecord> markers;
    std::uint64_t input_size = 0;
    std::uint64_t output_size = 0;
    std::string stage;
    std::vector<std::string> stages;
};
struct ProtectSettings {
    std::optional<bool> mutation;
    std::optional<bool> virtualize;
    std::optional<bool> pack;
    std::optional<bool> section_names;
    std::optional<std::uint32_t> seed;
};
bool loadProtectSettings(const std::string& path, ProtectSettings& settings, std::string& error);
using CompileHook = std::function<CompileOutcome(
    const CommandLine&, const Project&, const std::string&)>;
CompileOutcome defaultCompile(const CommandLine& cli, const Project& project,
                              const std::string& output_path);
class ConsoleApplication {
public:
    ConsoleApplication(std::vector<std::string> args, MessageSink& sink);
    void setCompileHook(CompileHook hook) { compile_hook_ = std::move(hook); }
    int run();
    const CommandLine& commandLine() const { return cli_; }
    const Project& project() const { return project_; }
    const std::string& outputPath() const { return output_path_; }
private:
    void emitBanner();
    void emitUsage();
    int fail(MessageId id, const std::vector<std::string>& args);
    std::vector<std::string> args_;
    MessageSink& sink_;
    ConsoleLog log_;
    CommandLine cli_;
    Project project_;
    std::string output_path_;
    CompileHook compile_hook_;
};
}
}
#endif
