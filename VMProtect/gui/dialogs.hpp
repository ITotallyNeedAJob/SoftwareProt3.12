#ifndef GDLG_DIALOGS_HPP
#define GDLG_DIALOGS_HPP
#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include "gui_app.hpp"
#include "settings.hpp"
namespace gdlg {
using gset::Settings;
enum class DialogKind { About, Options, License, File, Project, Tools, Help, Message };
struct Control {
    std::string id;
    std::string label;
    std::string kind;
    std::string value;
};
class DialogModel {
public:
    DialogModel(std::string name, DialogKind kind, std::string title);
    virtual ~DialogModel() = default;
    const std::string& name() const noexcept { return name_; }
    DialogKind kind() const noexcept { return kind_; }
    const std::string& title() const noexcept { return title_; }
    const std::vector<Control>& controls() const noexcept { return controls_; }
    std::size_t controlCount() const noexcept { return controls_.size(); }
    const Control* control(const std::string& id) const noexcept;
    void set(const std::string& id, const std::string& value);
    const std::string& status() const noexcept { return status_; }
    bool accepted() const noexcept { return accepted_; }
    virtual bool validate();
    virtual bool commit();
protected:
    void add(const std::string& id, const std::string& label,
             const std::string& kind, const std::string& value);
    void status(const std::string& value) { status_ = value; }
    void accepted(bool value) { accepted_ = value; }
protected:
    std::string name_;
    DialogKind kind_;
    std::string title_;
    std::vector<Control> controls_;
    std::string status_;
    bool accepted_ = false;
};
class AboutDialogModel final : public DialogModel {
public:
    AboutDialogModel();
};
class OptionsDialogModel final : public DialogModel {
public:
    explicit OptionsDialogModel(Settings& settings);
    bool validate() override;
    bool commit() override;
private:
    Settings& settings_;
};
class LicenseDialogModel final : public DialogModel {
public:
    LicenseDialogModel();
    bool validate() override;
    bool commit() override;
};
class FileDialogModel final : public DialogModel {
public:
    explicit FileDialogModel(bool saving);
    bool validate() override;
    bool commit() override;
private:
    bool saving_;
};
class ProjectDialogModel final : public DialogModel {
public:
    ProjectDialogModel(Settings& settings, r019gui::ProjectModel& project);
    bool validate() override;
    bool commit() override;
private:
    Settings& settings_;
    r019gui::ProjectModel& project_;
};
class ToolsDialogModel final : public DialogModel {
public:
    ToolsDialogModel();
};
class HelpDialogModel final : public DialogModel {
public:
    explicit HelpDialogModel(int language);
};
class MessageDialogModel final : public DialogModel {
public:
    explicit MessageDialogModel(const std::string& text);
};
std::unique_ptr<DialogModel> makeDialog(DialogKind kind, Settings& settings,
                                        r019gui::ProjectModel& project,
                                        int language = 0,
                                        const std::string& text = std::string());
std::string actionStatus(const std::string& actionId, Settings& settings,
                         r019gui::ProjectModel& project,
                         const std::string& path = std::string());
bool serialCorpusValid();
bool validateSerialText(const std::string& text, const std::string& hwid, std::string& status);
}
#endif
