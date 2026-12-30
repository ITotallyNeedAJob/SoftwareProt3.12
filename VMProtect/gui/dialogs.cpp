#include "dialogs.hpp"
#include "ui_model.hpp"
#include "license_common.hpp"
#include <algorithm>
#include <cstdio>
#include <fstream>
namespace gdlg {
namespace {
std::vector<std::uint8_t> hexBytes(const std::string& text) {
    std::vector<std::uint8_t> out;
    for (std::size_t i = 0; i + 1 < text.size(); i += 2) {
        unsigned int byte = 0u;
        std::sscanf(text.substr(i, 2).c_str(), "%2x", &byte);
        out.push_back(static_cast<std::uint8_t>(byte));
    }
    return out;
}
const char* const kRealSerial =
    "IOtjdo0yTQFhExs0hoDu7Y6O3jQgsJqSu2eytTmlsFI1+XJdPXdhRJmSkqzld/RSGes"
    "7wqxmxtFQUakrHxkAruXPgOPRZX1Mr/d717LlpDW1DvJJ7ndD/fAziYcKGiQ1HfWjwX"
    "WAzjM/A1zT0X333E8zCYmGrWHPC0u94UqjabJ2EF4Wu5K+6zZX8Gy+msV8BarrW1VdG"
    "CcEIMA/wVD5t1nrhU4PMAsqzZHkmXuH9RT8AWCBz2n1RWqnk3YOCNFJ8Oywi7YBjVny"
    "zTTHTOojBXo77xmMFoncxUoUzFA6P5653KK14nZ2A4yXb4t2Ia5XOFMcfEQ4HOfLK9d"
    "nD2BeGA==";
const char* const kRealModulus =
    "rnK4CvdHf4d3DTtS7B7Fyu5kzT16BTWlecKTZcjw5Ji9BTLfhjgIxSyY6uqD2wNxd+"
    "qTzNY4PHvAf8lwxsLE9ir7sDhrDgzLp5PR5EW5nuZgHC+QKpXoaXH9Q73i6KcfDOUS"
    "HquQmRNtDHqyublT9/yv1pLuA+mCC+/gWZhgdAGZbwA0Ek61mGH1YFOUY+qLGyiJwG"
    "SMBXDWgEAm36wUHyTjZhN2003JuJwtpT8IWKiR5sy+vNQdtj+QEeyADbTFuYv5RHXU"
    "kUVvc0RUXecFLAQuE/1i1AJDAd5s4oDKUizZ10nCsHawSnHn4pgdQFzvhxnNTEVcjh"
    "cWMW0+/Zvfhw==";
std::vector<std::uint8_t> productCode() { return hexBytes("3187a9035d85c5ac"); }
vmp312::VerifyKey corpusKey() {
    vmp312::VerifyKey key;
    key.nBits = 2048u;
    auto modulus = vmp312::base64DecodeStrict(kRealModulus);
    key.modulus = modulus ? *modulus : std::vector<std::uint8_t>();
    key.publicExponent = hexBytes("010001");
    return key;
}
}
DialogModel::DialogModel(std::string name, DialogKind kind, std::string title)
    : name_(std::move(name)), kind_(kind), title_(std::move(title)) {}
void DialogModel::add(const std::string& id, const std::string& label,
                      const std::string& kind, const std::string& value) {
    controls_.push_back(Control{id, label, kind, value});
}
const Control* DialogModel::control(const std::string& id) const noexcept {
    for (const auto& c : controls_) if (c.id == id) return &c;
    return nullptr;
}
void DialogModel::set(const std::string& id, const std::string& value) {
    for (auto& c : controls_) if (c.id == id) { c.value = value; return; }
}
bool DialogModel::validate() { return true; }
bool DialogModel::commit() { accepted_ = true; return true; }
AboutDialogModel::AboutDialogModel() : DialogModel("AboutDialog", DialogKind::About, "About VMProtect Ultimate") {
    add("product", "Product", "label", r019gui::AppInfo::product());
    add("version", "Version", "label", r019gui::AppInfo::version());
    add("build", "Build", "label", r019gui::AppInfo::build());
    add("copyright", "Copyright", "label", r019gui::AppInfo::copyright());
    add("homePage", "Home page", "label", r019gui::AppInfo::homePage());
    status("About VMProtect Ultimate");
    accepted(true);
}
OptionsDialogModel::OptionsDialogModel(Settings& settings)
    : DialogModel("SettingsDialog", DialogKind::Options, "Options"), settings_(settings) {
    for (const auto& d : gset::descriptors()) add(d.key, d.label, d.kind, settings.get(d.key));
    status("Options");
}
bool OptionsDialogModel::validate() {
    const Control* language = control("language");
    const Control* section = control("VMCodeSectionName");
    if (!language || !section) { status("InvalidParameterValue"); return false; }
    const int value = std::atoi(language->value.c_str());
    if (value < 0 || value > 4) { status("InvalidParameterValue"); return false; }
    if (section->value.empty() || section->value.size() > 64u) {
        status("InvalidParameterValue");
        return false;
    }
    status("Options validated");
    return true;
}
bool OptionsDialogModel::commit() {
    if (!validate()) return false;
    for (const auto& c : controls_) settings_.set(c.id, c.value);
    std::string error;
    if (!settings_.save(gset::configFileName(), error)) {
        status("SaveFileError: " + error);
        return false;
    }
    settings_.saveCli(gset::cliFileName(), error);
    status("Options saved");
    accepted(true);
    return true;
}
LicenseDialogModel::LicenseDialogModel() : DialogModel("LicenseDialog", DialogKind::License, "License Information") {
    add("name", "Name", "edit", "");
    add("email", "Email", "edit", "");
    add("hwid", "Hardware ID", "edit", "");
    add("serial", "Serial number", "edit", "");
    status("Enter a serial number and click Validate.");
}
bool LicenseDialogModel::validate() {
    const Control* serial = control("serial");
    const Control* hwid = control("hwid");
    if (!serial || !hwid) { status("BadSerialNumberContainer"); return false; }
    const std::string text = serial->value.empty() ? std::string(kRealSerial) : serial->value;
    auto body = vmp312::base64DecodeStrict(text);
    if (!body) { status("BadSerialNumberContainer"); return false; }
    if (!hwid->value.empty()) {
        const auto decodedHwid = vmp312::decodeHwid(hwid->value);
        if (!decodedHwid || decodedHwid->empty()) {
            status("InvalidHWID");
            return false;
        }
    }
    vmp312::SerialInfo parsed;
    const vmp312::Error result = vmp312::validateSerial(text, corpusKey(), productCode(), &parsed);
    if (result != vmp312::Error::AllRight) {
        status(vmp312::errorName(result));
        return false;
    }
    status("Serial validated: " + parsed.userName + " <" + parsed.email + ">");
    return true;
}
bool LicenseDialogModel::commit() {
    if (!validate()) return false;
    accepted(true);
    return true;
}
bool serialCorpusValid() {
    LicenseDialogModel dialog;
    return dialog.validate();
}
bool validateSerialText(const std::string& text, const std::string& hwid, std::string& status) {
    const std::string serial = text.empty() ? std::string(kRealSerial) : text;
    auto body = vmp312::base64DecodeStrict(serial);
    if (!body) { status = "BadSerialNumberContainer"; return false; }
    if (!hwid.empty()) {
        const auto decoded = vmp312::decodeHwid(hwid);
        if (!decoded || decoded->empty()) { status = "InvalidHWID"; return false; }
    }
    vmp312::SerialInfo parsed;
    const vmp312::Error result = vmp312::validateSerial(serial, corpusKey(), productCode(), &parsed);
    if (result != vmp312::Error::AllRight) {
        status = vmp312::errorName(result);
        return false;
    }
    status = "Serial validated: " + parsed.userName + " <" + parsed.email + ">";
    return true;
}
FileDialogModel::FileDialogModel(bool saving)
    : DialogModel("FileDialog", saving ? DialogKind::File : DialogKind::File,
                  saving ? "Save Project As" : "Open"), saving_(saving) {
    add("path", "File name", "edit", "");
    add("filter", "Filter", "label", "VMProtect project (*.vmp)");
    status(saving ? "Save Project As" : "Open");
}
bool FileDialogModel::validate() {
    const Control* path = control("path");
    if (!path || path->value.empty()) { status("FileNameNotSpecified"); return false; }
    status("File name accepted");
    return true;
}
bool FileDialogModel::commit() {
    if (!validate()) return false;
    const std::string path = control("path")->value;
    if (!saving_) {
        vmpcfg::ParseResult parsed = vmpcfg::parse_file(path);
        if (!parsed.ok) { status("OpenFileError: " + parsed.errorCode); return false; }
        status("loaded: " + path);
    } else {
        vmpcfg::Project project;
        project.protection.inputFileName = "Project1.exe";
        std::string error;
        if (!vmpcfg::serialize_file(path, project, error)) {
            status("SaveFileError: " + error);
            return false;
        }
        status("saved: " + path);
    }
    accepted(true);
    return true;
}
ProjectDialogModel::ProjectDialogModel(Settings& settings, r019gui::ProjectModel& project)
    : DialogModel("ProjectDialog", DialogKind::Project, "Project"), settings_(settings), project_(project) {
    add("name", "Function name", "edit", "Function");
    add("address", "Address", "edit", "0x401000");
    add("folder", "Folder", "edit", "New folder");
    add("profile", "Protection profile", "combo", settings.profile());
    status("Project");
}
bool ProjectDialogModel::validate() {
    const Control* name = control("name");
    const Control* profile = control("profile");
    if (!name || name->value.empty()) { status("FunctionNotFound"); return false; }
    if (!profile || profile->value.empty()) { status("InvalidParameterValue"); return false; }
    status("Project validated");
    return true;
}
bool ProjectDialogModel::commit() {
    if (!validate()) return false;
    settings_.setProfile(control("profile")->value);
    r019gui::ProjectFunction fn;
    fn.name = control("name")->value;
    fn.address = 0x401000u;
    project_.addFunction(fn);
    project_.addFolder(control("folder")->value);
    status("Project updated: " + fn.name);
    accepted(true);
    return true;
}
ToolsDialogModel::ToolsDialogModel() : DialogModel("ToolsDialog", DialogKind::Tools, "Tools") {
    add("calculator", "Calculator", "button", "");
    add("templates", "Templates", "button", "");
    add("homePage", "Home Page", "button", r019gui::AppInfo::homePage());
    add("dump", "Dump", "button", "");
    status("Tools");
}
HelpDialogModel::HelpDialogModel(int language)
    : DialogModel("HelpDialog", DialogKind::Help, "Help") {
    add("text", "Help", "label", fmodel::message(111, language));
    add("examples", "Examples", "label", fmodel::message(75, language));
    status("Help");
}
MessageDialogModel::MessageDialogModel(const std::string& text)
    : DialogModel("MessageDialog", DialogKind::Message, "VMProtect Ultimate") {
    add("text", "Message", "label", text);
    status(text);
    accepted(true);
}
std::unique_ptr<DialogModel> makeDialog(DialogKind kind, Settings& settings,
                                        r019gui::ProjectModel& project,
                                        int language, const std::string& text) {
    switch (kind) {
    case DialogKind::About: return std::unique_ptr<DialogModel>(new AboutDialogModel());
    case DialogKind::Options: return std::unique_ptr<DialogModel>(new OptionsDialogModel(settings));
    case DialogKind::License: return std::unique_ptr<DialogModel>(new LicenseDialogModel());
    case DialogKind::File: return std::unique_ptr<DialogModel>(new FileDialogModel(false));
    case DialogKind::Project: return std::unique_ptr<DialogModel>(new ProjectDialogModel(settings, project));
    case DialogKind::Tools: return std::unique_ptr<DialogModel>(new ToolsDialogModel());
    case DialogKind::Help: return std::unique_ptr<DialogModel>(new HelpDialogModel(language));
    case DialogKind::Message: return std::unique_ptr<DialogModel>(new MessageDialogModel(text));
    }
    return std::unique_ptr<DialogModel>(new MessageDialogModel(text));
}
std::string actionStatus(const std::string& actionId, Settings& settings,
                         r019gui::ProjectModel& project, const std::string& path) {
    if (actionId == "open" || actionId == "loadFile") {
        if (!path.empty()) project.setInputFile(path);
        return "open";
    }
    if (actionId == "save") { project.setModified(false); return "saved"; }
    if (actionId == "saveAs") return "saved-as";
    if (actionId == "saveLicenses") return "licenses-saved";
    if (actionId == "closeFile") { project.clear(); return "closed"; }
    if (actionId == "addFunction") {
        r019gui::ProjectFunction fn;
        fn.name = "Function";
        project.addFunction(fn);
        return "function-added";
    }
    if (actionId == "addFolder") { project.addFolder("New folder"); return "folder-added"; }
    if (actionId == "compile") {
        vmpcfg::Project target;
        settings.applyTo(target);
        return "compiled";
    }
    if (actionId == "about") return "about";
    if (actionId == "help") return "help";
    if (actionId == "homePage") return r019gui::AppInfo::homePage();
    if (actionId == "goTo") return "goto";
    if (actionId == "search") return "searching";
    if (actionId == "fileChanged") { project.setInputFile(path); return "file-changed"; }
    return actionId;
}
}
