#ifndef R019_GUI_APP_HPP
#define R019_GUI_APP_HPP
#include <cstdint>
#include <map>
#include <string>
#include <vector>
namespace r019gui {
struct AppInfo {
    static const char* product();
    static const char* version();
    static const char* build();
    static const char* copyright();
    static const char* homePage();
    static const char* windowClass();
    static const char* demoTitle();
};
struct MessageEntry {
    std::uint32_t id;
    std::uint32_t rva;
    std::string   text;
    std::uint32_t value_rva;
    std::string   value;
};
class MessageTable {
public:
    static const MessageTable& instance();
    std::size_t size() const noexcept { return entries_.size(); }
    bool contains(std::uint32_t id) const noexcept;
    const std::string& text(std::uint32_t id) const;
    const std::string& value(std::uint32_t id) const;
    const MessageEntry& at(std::size_t index) const;
    std::uint32_t idByName(const std::string& name) const noexcept;
    bool findText(const std::string& text, std::uint32_t& id) const noexcept;
private:
    MessageTable();
    std::vector<MessageEntry> entries_;
    std::map<std::string, std::uint32_t> by_name_;
};
enum class ThemeChoice { Dark, Light };
class ThemeModel {
public:
    static const char* registryKey();
    static const char* registryValue();
    static const char* stateKey();
    static const char* darkStyleSheet();
    static const char* lightStyleSheet();
    static const char* darkResource();
    static const char* lightResource();
    static const char* dwmApi();
    static const char* dwmSetWindowAttribute();
    static const char* codeFont();
    static const char* choiceName(ThemeChoice choice);
    static const char* styleSheet(ThemeChoice choice);
    static const char* styleSheet(bool isDark);
    static ThemeChoice fromRegistryValue(std::uint32_t appsUseLightTheme);
    static bool isDarkFromRegistry(std::uint32_t appsUseLightTheme);
};
struct AppMethodMeta {
    const char* name;
    const char* kind;
    const char* ret;
    const char* params;
    unsigned int argc;
};
struct AppClassMeta {
    const char* name;
    const char* super_name;
    std::uint32_t qmo_rva;
    std::vector<AppMethodMeta> methods;
};
class AppClasses {
public:
    static const std::vector<AppClassMeta>& all();
    static const AppClassMeta* find(const std::string& name) noexcept;
    static const AppMethodMeta* findMethod(const std::string& className, const std::string& methodName) noexcept;
    static std::size_t signalCount() noexcept;
    static std::size_t slotCount() noexcept;
};
struct UiString { std::uint32_t rva; std::string text; };
class UiStrings {
public:
    static const std::vector<UiString>& all();
    static bool contains(const std::string& text) noexcept;
    static std::uint32_t rvaOf(const std::string& text) noexcept;
};
struct Resource { std::uint32_t rva; std::string path; };
class Resources {
public:
    static const std::vector<Resource>& all();
    static bool exists(const std::string& path) noexcept;
    static std::uint32_t rvaOf(const std::string& path) noexcept;
};
enum class NotificationType { Info, Warning, Error, Progress, Stage };
struct BaseObject {
    explicit BaseObject(std::string name) : name_(std::move(name)) {}
    virtual ~BaseObject() = default;
    const std::string& name() const noexcept { return name_; }
private:
    std::string name_;
};
enum class CompilationType { None, Mutation, Virtualization, Ultra };
struct ProjectFunction {
    std::string name;
    std::uint64_t address = 0;
    CompilationType type = CompilationType::Virtualization;
    bool included = true;
    bool compiled = false;
};
struct ProjectNode {
    enum class Kind { Root, Folder, Function, License, File, Script, Options, Watermark };
    Kind kind = Kind::Folder;
    std::string name;
    std::vector<ProjectNode> children;
};
class ProjectModel : public BaseObject {
public:
    ProjectModel();
    void clear();
    void setInputFile(const std::string& file);
    const std::string& inputFile() const noexcept { return input_file_; }
    void setOutputFile(const std::string& file);
    const std::string& outputFile() const noexcept { return output_file_; }
    void addFunction(const ProjectFunction& fn);
    bool removeFunction(const std::string& name);
    ProjectFunction* findFunction(const std::string& name);
    std::size_t functionCount() const noexcept { return functions_.size(); }
    const std::vector<ProjectFunction>& functions() const noexcept { return functions_; }
    void addFolder(const std::string& name);
    std::size_t folderCount() const noexcept { return folders_.size(); }
    bool modified() const noexcept { return modified_; }
    void setModified(bool value);
    const std::vector<std::string>& signalLog() const noexcept { return signal_log_; }
    const ProjectNode& root() const noexcept { return root_; }
private:
    void emitSignal(const char* name);
    std::string input_file_, output_file_;
    std::vector<ProjectFunction> functions_;
    std::vector<std::string> folders_;
    bool modified_ = false;
    ProjectNode root_;
    std::vector<std::string> signal_log_;
};
class BaseModel : public BaseObject {
public:
    explicit BaseModel(std::string name) : BaseObject(std::move(name)) {}
    const std::vector<std::string>& signalLog() const noexcept { return signal_log_; }
    void nodeUpdated();
    void nodeRemoved();
    void objectRemoved();
protected:
    void emitModelSignal(const char* name);
private:
    std::vector<std::string> signal_log_;
};
class MapFunctionBundleListModel : public BaseModel {
public:
    MapFunctionBundleListModel();
};
class MapFunctionListModel : public BaseModel {
public:
    MapFunctionListModel();
};
class WatermarksModel : public BaseModel {
public:
    WatermarksModel();
};
class TemplatesModel : public BaseModel {
public:
    TemplatesModel();
};
class InfoModel : public BaseModel {
public:
    InfoModel();
    bool modified() const noexcept { return modified_; }
    void setModified(bool value);
private:
    bool modified_ = false;
};
class ProjectTreeDelegate : public BaseObject {
public:
    ProjectTreeDelegate();
};
class WatermarksTreeDelegate : public BaseObject {
public:
    WatermarksTreeDelegate();
};
class TemplatesTreeDelegate : public BaseObject {
public:
    TemplatesTreeDelegate();
};
class PropertyEditorDelegate : public BaseObject {
public:
    PropertyEditorDelegate();
};
class TreePropertyEditor : public BaseObject {
public:
    TreePropertyEditor();
    void dataChanged(const std::string& topLeft, const std::string& bottomRight, int roles);
    const std::vector<std::string>& changes() const noexcept { return changes_; }
private:
    std::vector<std::string> changes_;
};
struct PropertyDate { std::string text; };
class PropertyEditor : public BaseObject {
public:
    PropertyEditor();
    void editorChanged(const std::string& value);
    void editorChanged(bool value);
    void editorChanged(const PropertyDate& value);
    void editorChanged(int value);
    void slotPropertyDestroyed(void* property);
    void slotPropertyChanged(void* property);
    void nameChanged(const std::string& value);
    void emailChanged(const std::string& value);
    void dateChanged(const PropertyDate& value);
    void orderChanged(const std::string& value);
    void commentsChanged(const std::string& value);
    void blockedChanged(bool value);
    void fileNameChanged(const std::string& value);
    void actionChanged(int value);
    void compilationTypeChanged(CompilationType value);
    void lockToKeyChanged(bool value);
    void complexityChanged(int value);
    void excludedFromPackingChanged(bool value);
    void excludedFromMemoryProtectionChanged(bool value);
    void excludedFromProtectionChanged(bool value);
    void vmVersionChanged(int value);
    void vmInstancesChanged(int value);
    void vmComplexityChanged(int value);
    void memoryProtectionChanged(bool value);
    void importProtectionChanged(bool value);
    void resourceProtectionChanged(bool value);
    void packOutputFileChanged(bool value);
    void outputFileChanged(const std::string& value);
    void detectionDebuggerChanged(int value);
    void detectioncpVMToolsChanged(bool value);
    void vmSectionNameChanged(const std::string& value);
    void stripDebugInfoChanged(bool value);
    void stripRelocationsChanged(bool value);
    void cetCompatibleChanged(bool value);
    void watermarkNameChanged(const std::string& value);
    void hwidChanged(const std::string& value);
    void messageDebuggerFoundChanged(const std::string& value);
    void messageVMToolsFoundChanged(const std::string& value);
    void messageFileCorruptedChanged(const std::string& value);
    void messageSerialNumberRequiredChanged(const std::string& value);
    void messageHWIDMismatchedChanged(const std::string& value);
    void licenseDataFileNameChanged(const std::string& value);
    void activationServerChanged(const std::string& value);
    void addressChanged(const std::string& value);
    void offsetChanged(const std::string& value);
    void segmentChanged(int value);
    const std::map<std::string, std::string>& changes() const noexcept { return changes_; }
private:
    void record(const char* name, const std::string& value);
    std::map<std::string, std::string> changes_;
};
struct Action {
    std::string id, text, shortcut, icon;
};
struct Menu {
    std::string title;
    std::vector<Action> actions;
};
class MenuBar {
public:
    static const std::vector<Menu>& menus();
    static const Action* find(const std::string& id) noexcept;
};
class MainWindow : public BaseObject {
public:
    MainWindow();
    ProjectModel& project() noexcept { return project_; }
    const ProjectModel& project() const noexcept { return project_; }
    const std::vector<std::string>& actionLog() const noexcept { return action_log_; }
    const std::string& status() const noexcept { return status_; }
    int progress() const noexcept { return progress_; }
    bool dialogOpen() const noexcept { return dialog_open_; }
    void notify(NotificationType type, BaseObject* sender, const std::string& message);
    void startProgress(const std::string& caption);
    void stepProgress(int value);
    void endStage();
    void projectFilterChanged();
    void projectItemChanged();
    void treeItemDoubleClicked(int index);
    void open();
    void loadFile(const std::string& filenameOrBundle);
    void save();
    void saveAs();
    void saveLicenses();
    void closeFile();
    void projectTabMoved(int from, int to);
    void columnResized(int column, int oldWidth, int newWidth);
    void scriptNotify(int notification);
    void undo();
    void redo();
    void copy();
    void paste();
    void addFunction();
    void addFolder();
    void addFunctionFolder();
    void rename();
    void excludeFromCompilation();
    void mutationChecked();
    void virtualizationChecked();
    void ultraChecked();
    void block();
    void homePage();
    void help();
    void about();
    void projectModified();
    void projectNodeRemoved(ProjectNode* node);
    void projectNodeUpdated(ProjectNode* node);
    void projectObjectRemoved(void* object);
    void compile();
    void execute();
    void executeOriginal();
    void executeProtected();
    void projectContextMenu();
    void scriptContextMenu();
    void functionContextMenu();
    void functionDel();
    void loadFileFromHistory();
    void loadFileFromBoot();
    void addLicense();
    void addFileFolder();
    void addFile();
    void createKeyPair();
    void exportKeyPair();
    void useOtherProject();
    void importLicense();
    void importProject();
    void examples();
    void stackDecoder();
    void watermarks();
    void settings();
    void showFile();
    void logItemDoubleClicked(int index);
    void functionItemDoubleClicked(int index);
    void importItemDoubleClicked(int index);
    void disasmItemDoubleClicked(int index);
    void goTo();
    void search();
    void contextFindNext();
    void contextFindPrevious();
    void contextFind();
    void forward();
    void incremental();
    void contextFindClosed();
    void scriptModeClicked(int index);
    void templatesShow();
    void templatesSave();
    void templatesEdit();
    void templateSelect(int index);
    void updateEditActions();
    void treeSectionClicked(int section);
    void recentFileContextMenu();
    void openRecentFile();
    void removeRecentFile();
    void fileChanged(const std::string& path);
private:
    void record(const char* method);
    ProjectModel project_;
    std::vector<std::string> action_log_;
    std::string status_;
    int progress_ = 0;
    bool dialog_open_ = false;
};
class Dialog : public BaseObject {
public:
    explicit Dialog(std::string name);
    void applyDarkTitleBar(bool dark);
    bool darkTitleBar() const noexcept { return dark_title_bar_; }
    const std::vector<std::string>& titleBarActions() const noexcept { return title_bar_actions_; }
private:
    bool dark_title_bar_ = false;
    std::vector<std::string> title_bar_actions_;
};
class AccordionWidget : public BaseObject {
public:
    AccordionWidget();
    void currentChanged(int index);
    void resized();
    void setCurrentIndex(int index);
    void onButtonClicked();
    int currentIndex() const noexcept { return current_index_; }
    bool first() const noexcept { return first_; }
    const std::vector<int>& currentChangedLog() const noexcept { return current_changed_log_; }
    int resizedLog() const noexcept { return resized_count_; }
    const std::vector<std::string>& actionLog() const noexcept { return action_log_; }
    static const char* objectName() noexcept { return "accordion"; }
    static const char* stateKey() noexcept { return "first"; }
private:
    int current_index_ = 0;
    bool first_ = true;
    std::vector<int> current_changed_log_;
    int resized_count_ = 0;
    std::vector<std::string> action_log_;
};
class AboutDialog : public Dialog {
public:
    AboutDialog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void help();
    void purchaseLicense();
    void purchaseSubscriptionPersonal();
    void purchaseSubscriptionCompany();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class StackDecoder : public Dialog {
public:
    StackDecoder();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void fileChanged();
    void helpClicked(bool checked);
    void reject();
    void decode();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class TemplateSaveDialog : public Dialog {
public:
    TemplateSaveDialog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void nameChanged();
    void helpClicked(bool checked);
    void okButtonClicked();
    void reject();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class TemplatesWindow : public Dialog {
public:
    TemplatesWindow();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void renameClicked();
    void delClicked();
    void templateIndexChanged();
    void contextMenuRequested();
    void helpClicked(bool checked);
    void reject();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class ExportKeyPairDialog : public Dialog {
public:
    ExportKeyPairDialog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void formatChanged(int index);
    void helpClicked(bool checked);
    void reject();
    void copyClicked();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class FunctionDialog : public Dialog {
public:
    FunctionDialog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void functionsTreeSelectionChanged();
    void okButtonClicked();
    void sectionClicked(int index);
    void functionsFilterChanged();
    void compilationTypeChanged(int value);
    void helpClicked(bool checked);
    void reject();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class ImportLicenseDialog : public Dialog {
public:
    ImportLicenseDialog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void helpClicked(bool checked);
    void reject();
    void accept();
    void serialChanged();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class LicenseDialog : public Dialog {
public:
    LicenseDialog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void helpClicked(bool checked);
    void reject();
    void okButtonClicked();
    void nameChanged();
    void emailChanged();
    void serialNameChanged();
    void serialEmailChanged();
    void HWIDChanged();
    void expirationDateChanged();
    void timeLimitChanged();
    void maxBuildDateChanged();
    void userDataChanged();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class MessageDialog : public Dialog {
public:
    MessageDialog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void buttonClicked();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class ProgressDialog : public Dialog {
public:
    ProgressDialog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void cancel();
    void startProgress(const std::string& caption);
    void stepProgress(int value);
    void notify(NotificationType type, BaseObject* sender, const std::string& message);
    void cancelClicked();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class SettingsDialog : public Dialog {
public:
    SettingsDialog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void helpClicked(bool checked);
    void okButtonClicked();
    void reject();
    void themeChanged(int value);
    int themeValue() const noexcept { return theme_value_; }
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
    int theme_value_ = 0;
};
class WatermarksWindow : public Dialog {
public:
    WatermarksWindow();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void addClicked();
    void delClicked();
    void renameClicked();
    void blockClicked();
    void watermarkSearchChanged();
    void watermarkIndexChanged();
    void itemDoubleClicked(int index);
    void okButtonClicked();
    void scanButtonClicked();
    void watermarkNodeUpdated(ProjectNode* node);
    void watermarkNodeRemoved(ProjectNode* node);
    void fileButtonClicked();
    void processButtonClicked();
    void processEditDropDown();
    void processEditChanged();
    void contextMenuRequested();
    void helpClicked(bool checked);
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class WatermarkDialog : public Dialog {
public:
    WatermarkDialog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void helpClicked(bool checked);
    void changed();
    void reject();
    void generateClicked();
    void okButtonClicked();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class StringListEdit : public BaseObject {
public:
    StringListEdit();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void slotTextChanged(const std::string& text);
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class ButtonLineEdit : public BaseObject {
public:
    ButtonLineEdit();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void buttonClicked();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class SearchLineEdit : public BaseObject {
public:
    SearchLineEdit();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void buttonClicked();
    void updateButton(const std::string& text);
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class FileNameEdit : public BaseObject {
public:
    FileNameEdit();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void fileOpened(const std::string& value);
    void buttonClicked();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class WatermarkEdit : public BaseObject {
public:
    WatermarkEdit();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void buttonClicked();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class ScriptEdit : public BaseObject {
public:
    ScriptEdit();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void updateUI();
    void undo();
    void redo();
    void copy();
    void paste();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class TabWidget : public BaseObject {
public:
    TabWidget();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void resized();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class BinEditor : public BaseObject {
public:
    BinEditor();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void dataChanged();
    void selectAll();
    void copy();
    void deleteSelection();
    void paste();
    void undo();
    void redo();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class FindWidget : public BaseObject {
public:
    FindWidget();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void findNext();
    void findPrevious();
    void escapePressed();
    void find(const std::string& text, bool forward, bool incremental);
    void updateButtons(const std::string& text);
    void textChanged(const std::string& text);
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class Label : public BaseObject {
public:
    Label();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void doubleClicked();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class BaseLog : public BaseObject {
public:
    BaseLog();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
    void cancelClicked();
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class DisasmView : public BaseObject {
public:
    DisasmView();
    const std::vector<std::string>& actions() const noexcept { return actions_; }
    bool accepted() const noexcept { return accepted_; }
    const std::string& value() const noexcept { return value_; }
private:
    void record(const char* method);
    std::vector<std::string> actions_;
    bool accepted_ = false;
    std::string value_;
};
class GuiApplication : public BaseObject {
public:
    GuiApplication();
    void loadFile(const std::string& path);
    bool notify(NotificationType type, const std::string& message);
    MainWindow& window() noexcept { return window_; }
    const std::vector<std::string>& log() const noexcept { return log_; }
private:
    MainWindow window_;
    std::vector<std::string> log_;
};
}
#endif
