#pragma once
#include <string>
#include <vector>
namespace fmenu {
enum class Effect {
    Unhandled,
    Undo,
    Redo,
    Cut,
    Copy,
    Paste,
    Search,
    GoToAddress,
    Rename,
    DeleteFunction,
    ExcludedFromProtection,
    AddFile,
    Language,
    SaveSettings,
    AboutDialog
};
struct MenuState {
    std::vector<std::string> functions;
    std::vector<std::string> clipboard;
    std::vector<std::vector<std::string>> undo;
    std::vector<std::vector<std::string>> redo;
    std::string status;
    bool excluded = false;
};
struct MenuAction {
    Effect effect = Effect::Unhandled;
    std::string detail;
    bool functional = false;
};
MenuAction applyMenu(const std::string& label, MenuState& state, const std::string& argument);
const char* const* handledLabels();
std::size_t handledLabelCount();
}
