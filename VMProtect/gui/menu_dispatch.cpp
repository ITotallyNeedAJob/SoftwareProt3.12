#include "menu_dispatch.hpp"
#include <algorithm>
namespace fmenu {
namespace {
const char* const kHandled[] = {
    "Undo", "Redo", "Cut", "Copy", "Paste", "Search", "Go To Address",
    "Rename", "Delete function", "Excluded From Protection", "Add File",
    "Language", "Save Settings", "About VMProtect Ultimate"
};
void pushUndo(MenuState& state) {
    state.undo.push_back(state.functions);
    if (state.undo.size() > 32u) state.undo.erase(state.undo.begin());
    state.redo.clear();
}
std::string lastFunction(const MenuState& state) {
    return state.functions.empty() ? std::string() : state.functions.back();
}
}
MenuAction applyMenu(const std::string& label, MenuState& state, const std::string& argument) {
    MenuAction action;
    if (label == "Undo") {
        action.effect = Effect::Undo;
        if (!state.undo.empty()) {
            state.redo.push_back(state.functions);
            state.functions = state.undo.back();
            state.undo.pop_back();
            state.status = "Undo";
        } else {
            state.status = "Nothing to undo";
        }
    } else if (label == "Redo") {
        action.effect = Effect::Redo;
        if (!state.redo.empty()) {
            state.undo.push_back(state.functions);
            state.functions = state.redo.back();
            state.redo.pop_back();
            state.status = "Redo";
        } else {
            state.status = "Nothing to redo";
        }
    } else if (label == "Cut") {
        action.effect = Effect::Cut;
        std::string value = lastFunction(state);
        if (!value.empty()) {
            state.clipboard.clear();
            state.clipboard.push_back(value);
            pushUndo(state);
            state.functions.pop_back();
            state.status = "Cut: " + value;
        } else {
            state.status = "No function selected";
        }
    } else if (label == "Copy") {
        action.effect = Effect::Copy;
        std::string value = lastFunction(state);
        state.clipboard.clear();
        if (!value.empty()) state.clipboard.push_back(value);
        state.status = value.empty() ? std::string("No function selected") : std::string("Copy: ") + value;
    } else if (label == "Paste") {
        action.effect = Effect::Paste;
        if (!state.clipboard.empty()) {
            pushUndo(state);
            for (const auto& value : state.clipboard) state.functions.push_back(value);
            state.status = "Paste: " + std::to_string(state.clipboard.size());
        } else {
            state.status = "Clipboard empty";
        }
    } else if (label == "Search") {
        action.effect = Effect::Search;
        const std::string query = argument.empty() ? std::string("main") : argument;
        std::size_t matches = 0u;
        for (const auto& function : state.functions) {
            if (function.find(query) != std::string::npos) ++matches;
        }
        state.status = "Search: " + std::to_string(matches) + " match(es) for " + query;
        action.detail = state.status;
    } else if (label == "Go To Address") {
        action.effect = Effect::GoToAddress;
        const std::string address = argument.empty() ? std::string("0x401000") : argument;
        state.status = "Go To Address: " + address;
        action.detail = address;
    } else if (label == "Rename") {
        action.effect = Effect::Rename;
        const std::string name = argument.empty() ? std::string("renamed") : argument;
        if (!state.functions.empty()) {
            pushUndo(state);
            state.functions.back() = name;
            state.status = "Rename: " + name;
        } else {
            state.status = "No function selected";
        }
    } else if (label == "Delete function") {
        action.effect = Effect::DeleteFunction;
        if (!state.functions.empty()) {
            pushUndo(state);
            const std::string value = state.functions.back();
            state.functions.pop_back();
            state.status = "Deleted: " + value;
        } else {
            state.status = "No function selected";
        }
    } else if (label == "Excluded From Protection") {
        action.effect = Effect::ExcludedFromProtection;
        state.excluded = !state.excluded;
        state.status = state.excluded ? "Excluded from protection" : "Included in protection";
    } else if (label == "Add File") {
        action.effect = Effect::AddFile;
        const std::string path = argument.empty() ? std::string("unspecified") : argument;
        pushUndo(state);
        state.functions.push_back(path);
        state.status = "Add File: " + path;
        action.detail = path;
    } else if (label == "Language") {
        action.effect = Effect::Language;
        state.status = "Language settings";
    } else if (label == "Save Settings") {
        action.effect = Effect::SaveSettings;
        state.status = "Settings saved";
    } else if (label == "About VMProtect Ultimate") {
        action.effect = Effect::AboutDialog;
        state.status = "About";
    }
    action.functional = action.effect != Effect::Unhandled;
    return action;
}
const char* const* handledLabels() { return kHandled; }
std::size_t handledLabelCount() { return sizeof(kHandled) / sizeof(kHandled[0]); }
}
