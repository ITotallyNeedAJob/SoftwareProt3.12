#include "ui_model.hpp"
#include "gui_app.hpp"
#include "expectations.hpp"
#include "msg_data.hpp"
#include <cstddef>
namespace fmodel {
std::vector<Menu> menus() {
    std::vector<Menu> out;
    for (const auto& m : r019gui::MenuBar::menus()) {
        Menu row;
        row.title = m.title;
        for (const auto& a : m.actions) row.items.push_back(a.text);
        out.push_back(row);
    }
    for (std::size_t i = 5; i < 7; ++i) {
        Menu row;
        row.title = fexp::menus[i].title;
        for (std::size_t j = 0; j < fexp::menus[i].count; ++j) row.items.push_back(fexp::menus[i].items[j]);
        out.push_back(row);
    }
    return out;
}
std::vector<Opt> options() {
    std::vector<Opt> out;
    for (std::size_t i = 0; i < sizeof(fexp::options) / sizeof(fexp::options[0]); ++i) {
        Opt row;
        row.id = fexp::options[i].id;
        row.name = fexp::options[i].name;
        row.def = fexp::options[i].def;
        row.evidence = fexp::options[i].evidence;
        out.push_back(row);
    }
    return out;
}
std::string windowClass() { return r019gui::AppInfo::windowClass(); }
std::string windowTitle() { return r019gui::AppInfo::demoTitle(); }
std::string welcomeTitle() { return "Welcome to VMProtect Ultimate"; }
std::string recentTitle() { return "Recent Files"; }
std::string quickTitle() { return "Quick Start"; }
std::string quickOpen() { return "Open..."; }
std::string quickExamples() { return "Examples..."; }
std::string quickHelp() { return "Help"; }
std::string functionsTitle() { return "Functions for Protection"; }
std::string licensesTitle() { return "Licenses"; }
std::string filesTitle() { return "Files"; }
std::string scriptTitle() { return "Script"; }
std::string optionsTitle() { return "Options"; }
std::string logTitle() { return "Compilation Log"; }
std::string addFunctionTitle() { return "Add Function"; }
std::string message(int id, int lang) {
    if (id < 0 || id >= 285 || lang < 0 || lang > 4) return "";
    const char* p = fmsg::rows[id].value[lang];
    return p ? p : "";
}
}
