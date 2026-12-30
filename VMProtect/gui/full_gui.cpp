#include "full_gui.hpp"
#include "ui_model.hpp"
#include "gui_app.hpp"
#include "project_config.hpp"
#include "license_common.hpp"
#include "settings.hpp"
#include "dialogs.hpp"
#include "msg_data.hpp"
#include "expectations.hpp"
#include "compile_core.hpp"
#include "menu_dispatch.hpp"
#include "n09/n09_evidence.hpp"
static_assert(sizeof(n09::kFns) / sizeof(n09::kFns[0]) == 68u, "n09 function evidence count");
static_assert(sizeof(n09::kCst) / sizeof(n09::kCst[0]) == 191u, "n09 constant evidence count");
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>
namespace fgui {
std::wstring uToW(const std::string& s) {
    if (s.empty()) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w((std::size_t)n, L'\0');
    if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}
std::string wToU(const std::wstring& w) {
    if (w.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s((std::size_t)n, '\0');
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], n, nullptr, nullptr);
    return s;
}
namespace {
struct Cmd {
    UINT id;
    int menu;
    int item;
    std::string text;
};
struct DlgState {
    int kind = 0;
    HWND parent = nullptr;
    HWND hwnd = nullptr;
    bool done = false;
    int result = 0;
    std::wstring text;
    std::vector<std::wstring> lines;
    HWND hList = nullptr;
    HWND hLang = nullptr;
    HWND hEdit1 = nullptr;
    HWND hEdit2 = nullptr;
    HWND hEdit3 = nullptr;
    HWND hEdit4 = nullptr;
    HWND hSec = nullptr;
    HWND hProfile = nullptr;
    HWND hAutoSave = nullptr;
    HWND hMutation = nullptr;
    HWND hVirtualize = nullptr;
    HWND hPack = nullptr;
    HWND hSectionNames = nullptr;
    HWND hSeed = nullptr;
};
gset::Settings g_settings;
fgui::CompileOutcome g_lastCompile;
std::string g_lastInput;
bool g_headless = false;
HINSTANCE g_inst = nullptr;
HWND g_main = nullptr;
HWND g_status = nullptr;
HWND g_tree = nullptr;
HWND g_list = nullptr;
HWND g_log = nullptr;
HFONT g_font = nullptr;
HBRUSH g_darkBrush = nullptr;
HBRUSH g_treeBrush = nullptr;
HBRUSH g_lightBrush = nullptr;
HBRUSH g_barBrush = nullptr;
std::vector<Cmd> g_cmds;
std::vector<std::pair<int, std::string>> g_recent;
std::vector<std::string> g_functions;
std::string g_projectPath;
std::string g_projectInputFile;
std::string g_statusText = "Ready";
std::string g_secName = ".vmp";
int g_language = 0;
bool g_loaded = false;
UINT g_nextId = 2000;
int g_shotDialog = -1;
std::string g_startupOpen;
const wchar_t* kFilter = L"Executable files (*.exe *.dll *.bpl *.ocx *.sys *.scr *.dylib *.so)\0*.exe;*.dll;*.bpl;*.ocx;*.sys;*.scr;*.dylib;*.so\0VMProtect project (*.vmp)\0*.vmp\0All files (*.*)\0*.*\0\0";
const wchar_t* kFilterVmp = L"VMProtect project (*.vmp)\0*.vmp\0All files (*.*)\0*.*\0\0";
LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
LRESULT CALLBACK DlgProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
int showDialog(int kind, const std::string& text = "");
void setStatus(const std::string& text) {
    g_statusText = text;
    if (g_status) SendMessageW(g_status, SB_SETTEXTW, 0, (LPARAM)uToW(text).c_str());
}
void appendLog(const std::string& text) {
    if (g_log) SendMessageW(g_log, LB_ADDSTRING, 0, (LPARAM)uToW(text).c_str());
    setStatus(text);
}
void syncFromSettings() {
    g_language = g_settings.getInt("language");
    g_secName = g_settings.get("VMCodeSectionName");
    g_recent.clear();
    const std::vector<std::string> files = g_settings.recentFiles();
    for (std::size_t i = 0; i < files.size(); ++i) g_recent.push_back({(int)i, files[i]});
}
void syncToSettings() {
    g_settings.setInt("language", g_language);
    g_settings.set("VMCodeSectionName", g_secName);
    std::vector<std::string> files;
    for (const auto& r : g_recent) files.push_back(r.second);
    for (const auto& f : files) g_settings.addRecentFile(f);
}
void loadSettings() {
    std::string error;
    g_settings.load(gset::configFileName(), error);
    syncFromSettings();
}
void saveSettings() {
    syncToSettings();
    std::string error;
    g_settings.save(gset::configFileName(), error);
    g_settings.saveCli(gset::cliFileName(), error);
}
void writeMeta(const std::string& tag, HWND hwnd) {
    wchar_t cls[256]{};
    wchar_t text[512]{};
    GetClassNameW(hwnd, cls, 256);
    GetWindowTextW(hwnd, text, 512);
    const std::string path = "shot_meta_" + tag + ".txt";
    std::ofstream out(path);
    out << tag << "|" << fgui::wToU(cls) << "|" << fgui::wToU(text) << "|" << g_statusText << "\n";
}
void addRecent(const std::string& path) {
    g_recent.erase(std::remove_if(g_recent.begin(), g_recent.end(), [&](const auto& r) { return r.second == path; }), g_recent.end());
    g_recent.insert(g_recent.begin(), {0, path});
    if (g_recent.size() > 8) g_recent.resize(8);
    saveSettings();
}
HMENU buildMenu() {
    HMENU bar = CreateMenu();
    auto models = fmodel::menus();
    for (std::size_t mi = 0; mi < models.size(); ++mi) {
        HMENU pop = CreatePopupMenu();
        for (std::size_t ii = 0; ii < models[mi].items.size(); ++ii) {
            UINT id = g_nextId++;
            g_cmds.push_back({id, (int)mi, (int)ii, models[mi].items[ii]});
            AppendMenuW(pop, MF_STRING, id, uToW(models[mi].items[ii]).c_str());
        }
        AppendMenuW(bar, MF_POPUP, (UINT_PTR)pop, uToW(models[mi].title).c_str());
    }
    return bar;
}
void registerClasses() {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MainProc;
    wc.hInstance = g_inst;
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = g_darkBrush;
    wc.lpszClassName = L"Qt5QWindowIcon";
    RegisterClassExW(&wc);
    WNDCLASSEXW dc{};
    dc.cbSize = sizeof(dc);
    dc.style = CS_HREDRAW | CS_VREDRAW;
    dc.lpfnWndProc = DlgProc;
    dc.hInstance = g_inst;
    dc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    dc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    dc.hbrBackground = g_barBrush;
    dc.lpszClassName = L"VMPFidelityDlg";
    RegisterClassExW(&dc);
}
void populateProject() {
    if (g_tree) SendMessageW(g_tree, LB_RESETCONTENT, 0, 0);
    if (g_list) SendMessageW(g_list, LB_RESETCONTENT, 0, 0);
    if (g_log) SendMessageW(g_log, LB_RESETCONTENT, 0, 0);
    g_functions.clear();
    auto addTree = [&](const std::string& s) { if (g_tree) SendMessageW(g_tree, LB_ADDSTRING, 0, (LPARAM)uToW(s).c_str()); };
    addTree("Project");
    addTree(fmodel::functionsTitle() + " (" + std::to_string(g_functions.size()) + ")");
    addTree(fmodel::licensesTitle());
    addTree(fmodel::filesTitle());
    addTree(fmodel::scriptTitle());
    addTree(fmodel::optionsTitle());
    addTree(fmodel::logTitle());
}
void refreshTree() {
    if (g_tree) SendMessageW(g_tree, LB_RESETCONTENT, 0, 0);
    auto addTree = [&](const std::string& s) { if (g_tree) SendMessageW(g_tree, LB_ADDSTRING, 0, (LPARAM)uToW(s).c_str()); };
    addTree("Project");
    addTree(fmodel::functionsTitle() + " (" + std::to_string(g_functions.size()) + ")");
    addTree(fmodel::licensesTitle());
    addTree(fmodel::filesTitle());
    addTree(fmodel::scriptTitle());
    addTree(fmodel::optionsTitle());
    addTree(fmodel::logTitle());
    for (const auto& f : g_functions) if (g_list) SendMessageW(g_list, LB_ADDSTRING, 0, (LPARAM)uToW(f).c_str());
}
void showMessage(const std::string& text, int kind = 3) {
    showDialog(kind, text);
}
int showDialog(int kind, const std::string& text) {
    DlgState ds;
    ds.kind = kind;
    ds.parent = g_main;
    ds.text = uToW(kind == 2 ? "Enter a serial number and click Validate." : text);
    if (kind == 1) {
        for (const auto& o : fmodel::options()) ds.lines.push_back(uToW(o.id + "  " + o.name + "  [" + o.def + "]"));
    }
    std::wstring t0 = uToW("About VMProtect Ultimate");
    std::wstring t1 = uToW("Options");
    std::wstring t2 = uToW("License Information");
    std::wstring t4 = uToW("Input");
    const wchar_t* title = L"VMProtect Ultimate";
    if (kind == 0) title = t0.c_str();
    if (kind == 1) title = t1.c_str();
    if (kind == 2) title = t2.c_str();
    if (kind == 4) title = t4.c_str();
    HWND dlg = CreateWindowExW(WS_EX_DLGMODALFRAME, L"VMPFidelityDlg", title, WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_BORDER, 200, 160, kind == 1 ? 620 : 520, kind == 1 ? 720 : 360, g_main, nullptr, g_inst, &ds);
    if (!dlg) return 0;
    ds.hwnd = dlg;
    const char* tags[5] = {"about", "options", "license", "message", "file"};
    if (kind >= 0 && kind < 5) {
        g_statusText = kind == 0 ? "About" : kind == 1 ? "Options" :
                       kind == 2 ? "License Information" : "Ready";
        writeMeta(tags[kind], dlg);
    }
    ShowWindow(dlg, SW_SHOW);
    UpdateWindow(dlg);
    if (g_main) EnableWindow(g_main, FALSE);
    MSG msg;
    while (!ds.done && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(dlg, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (g_main) EnableWindow(g_main, TRUE);
    if (g_main) SetForegroundWindow(g_main);
    DestroyWindow(dlg);
    return ds.result;
}
std::string pickFile(bool save, bool vmpOnly) {
    wchar_t buf[MAX_PATH]{};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_main;
    ofn.lpstrFilter = vmpOnly ? kFilterVmp : kFilter;
    ofn.lpstrFile = buf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = save ? L"Save Project As" : L"Open";
    ofn.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | (save ? OFN_OVERWRITEPROMPT : 0);
    ofn.lpstrDefExt = L"vmp";
    bool ok = save ? GetSaveFileNameW(&ofn) != 0 : GetOpenFileNameW(&ofn) != 0;
    if (!ok) return "";
    return wToU(buf);
}
void doOpen(const std::string& path) {
    if (path.empty()) return;
    vmpcfg::ParseResult pr = vmpcfg::parse_file(path);
    if (!pr.ok) {
        showMessage("OpenFileError: " + pr.errorCode + " " + pr.errorDetail);
        return;
    }
    g_projectPath = path;
    g_projectInputFile = pr.project.protection.inputFileName;
    if (!g_projectInputFile.empty()) {
        const bool rooted = g_projectInputFile.find(':') != std::string::npos ||
                            g_projectInputFile.front() == '\\' || g_projectInputFile.front() == '/';
        if (!rooted) {
            const std::size_t slash = path.find_last_of("\\/");
            if (slash != std::string::npos) g_projectInputFile = path.substr(0u, slash + 1u) + g_projectInputFile;
        }
    }
    g_functions.clear();
    for (const auto& p : pr.project.protection.procedures) g_functions.push_back(p.mapAddress.empty() ? p.address : p.mapAddress);
    g_loaded = true;
    ShowWindow(g_tree, SW_SHOW);
    ShowWindow(g_list, SW_SHOW);
    ShowWindow(g_log, SW_SHOW);
    refreshTree();
    addRecent(path);
    setStatus(path);
    InvalidateRect(g_main, nullptr, TRUE);
}
void doSave(bool as) {
    std::string path = g_projectPath;
    if (as || path.empty()) path = pickFile(true, true);
    if (path.empty()) return;
    vmpcfg::Project project;
    project.protection.inputFileName = "";
    project.protection.vmCodeSectionName = g_secName;
    project.protection.procedures.resize(g_functions.size());
    for (std::size_t i = 0; i < g_functions.size(); ++i) {
        project.protection.procedures[i].mapAddress = g_functions[i];
        project.protection.procedures[i].includedInCompilation = true;
        project.protection.procedures[i].compilationType = vmpcfg::ctVirtualization;
    }
    std::string err;
    if (!vmpcfg::serialize_file(path, project, err)) showMessage("SaveFileError: " + err);
    else {
        g_projectPath = path;
        g_loaded = true;
        addRecent(path);
        setStatus(path);
    }
}
void writeCompileResult() {
    std::ofstream out("compile_result.txt", std::ios::binary | std::ios::trunc);
    out << "ok=" << (g_lastCompile.ok ? "true" : "false") << "\n";
    out << "transformed=" << (g_lastCompile.transformed ? "true" : "false") << "\n";
    out << "input_size=" << g_lastCompile.inputSize << "\n";
    out << "output_size=" << g_lastCompile.outputSize << "\n";
    out << "error=" << g_lastCompile.error << "\n";
    for (const auto& line : g_lastCompile.stageLines) out << "stage=" << line << "\n";
    out.flush();
}
void doCompile() {
    std::string input = g_settings.get("inputFile");
    if (input.empty()) input = g_projectInputFile;
    if (input.empty()) {
        g_lastCompile = fgui::CompileOutcome{};
        g_lastCompile.ok = false;
        g_lastCompile.error = "no input file";
        writeCompileResult();
        if (!g_headless) {
            appendLog("Compilation error: " + g_lastCompile.error);
            setStatus("Error");
        }
        return;
    }
    if (!g_loaded) {
        if (!g_headless) showMessage("Functions for protection not selected");
        g_lastCompile.ok = false;
        g_lastCompile.error = "no project loaded";
        if (g_headless) writeCompileResult();
        return;
    }
    std::string output = g_settings.get("outputFile");
    if (output.empty()) output = fgui::deriveOutputPath(input);
    g_lastCompile = fgui::compileFile(input, output, fgui::optionsFromSettings(g_settings));
    if (g_headless) {
        writeCompileResult();
        return;
    }
    appendLog("Compiling " + input);
    if (!g_lastCompile.ok) {
        appendLog("Compilation error: " + g_lastCompile.error);
        setStatus("Error");
        showMessage("Compilation error: " + g_lastCompile.error);
        return;
    }
    for (const auto& line : g_lastCompile.stageLines) appendLog("Stage " + line);
    appendLog(g_lastCompile.transformed
                  ? "Compilation complete: transformed output written to " + output
                  : "Compilation complete: no transformation applied, output written to " + output);
    setStatus("Compiled");
}
void doExecute() {
    showMessage("Execute: " + (g_projectPath.empty() ? "no project loaded" : g_projectPath));
}
void doAddFunction() {
    if (!g_loaded) {
        showMessage("Open a project first");
        return;
    }
    std::string path = pickFile(false, false);
    if (path.empty()) return;
    std::size_t slash = path.find_last_of("\\/");
    g_functions.push_back(slash == std::string::npos ? path : path.substr(slash + 1));
    refreshTree();
    setStatus("Add Function: " + g_functions.back());
}
void applyMenuEffect(const std::string& label, const std::string& argument) {
    std::string arg = argument;
    if (label == "Add File" && arg.empty()) arg = pickFile(false, false);
    if (label == "Add File" && arg.empty()) return;
    fmenu::MenuState state;
    state.functions = g_functions;
    state.status = g_statusText;
    const fmenu::MenuAction action = fmenu::applyMenu(label, state, arg);
    g_functions = state.functions;
    refreshTree();
    setStatus(state.status);
    if (action.effect == fmenu::Effect::SaveSettings) saveSettings();
    else if (action.effect == fmenu::Effect::AboutDialog) showDialog(0);
    else if (action.effect == fmenu::Effect::Language) showDialog(1);
}
void dispatch(UINT id) {
    auto it = std::find_if(g_cmds.begin(), g_cmds.end(), [&](const Cmd& c) { return c.id == id; });
    if (it == g_cmds.end()) return;
    const std::string& t = it->text;
    if (t == "Open...") { std::string p = pickFile(false, false); doOpen(p); }
    else if (t == "Save Project") doSave(false);
    else if (t == "Save Project As...") doSave(true);
    else if (t == "Save Licenses As...") { std::string p = pickFile(true, false); if (!p.empty()) setStatus("Save Licenses As: " + p); }
    else if (t == "Close") { g_loaded = false; g_functions.clear(); g_projectPath.clear(); g_projectInputFile.clear(); populateProject(); ShowWindow(g_tree, SW_HIDE); ShowWindow(g_list, SW_HIDE); ShowWindow(g_log, SW_HIDE); InvalidateRect(g_main, nullptr, TRUE); setStatus("Ready"); }
    else if (t == "Exit") PostMessageW(g_main, WM_CLOSE, 0, 0);
    else if (t == "Recent Files") { std::string s = fmodel::recentTitle(); for (const auto& r : g_recent) s += "\n" + r.second; showMessage(s); }
    else if (t == "Compile") doCompile();
    else if (t == "Execute" || t == "Execute Original" || t == "Execute Protected") doExecute();
    else if (t == "Add Function") doAddFunction();
    else if (t == "Add Folder") showDialog(4);
    else if (t == "Add License") showDialog(2);
    else if (t == "Settings" || t == "Options" || t == "Protection" || t == "VM Options") showDialog(1);
    else if (t == "About") showDialog(0);
    else if (t == "About Qt") showMessage("About Qt 5.6.0 static msvc2015");
    else if (t == "Help") showMessage(fmodel::message(111, g_language));
    else if (t == "Examples") showMessage(fmodel::message(75, g_language));
    else if (t == "Home Page") showMessage("http://www.vmpsoft.com");
    else if (t == "Calculator") showMessage(fmodel::message(21, g_language));
    else if (t == "Templates") showMessage(fmodel::message(252, g_language));
    else if (t == "Dump") showMessage(fmodel::message(69, g_language));
    else if (t == "Watermarks") showMessage(fmodel::message(279, g_language));
    else if (t == "Stack Trace Decoder") showMessage(fmodel::message(246, g_language));
    else if (t == "Import License" || t == "Import Protection" || t == "Export Key Pair") showMessage(t + ": " + fmodel::message(t == "Import License" ? 117 : (t == "Import Protection" ? 122 : 83), g_language));
    else if (t == "Search" || t == "Go To Address" || t == "Rename") {
        g_lastInput.clear();
        showDialog(4);
        applyMenuEffect(t, g_lastInput);
    } else applyMenuEffect(t, "");
}
void drawWelcome(HDC dc, RECT rc) {
    RECT card{rc.left + (rc.right - rc.left) / 2 - 290, rc.top + 60, rc.left + (rc.right - rc.left) / 2 + 290, rc.top + 350};
    HBRUSH white = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(dc, &card, white);
    Rectangle(dc, card.left, card.top, card.right, card.bottom);
    DeleteObject(white);
    SetTextColor(dc, RGB(40, 44, 52));
    HFONT old = (HFONT)SelectObject(dc, g_font);
    RECT head{card.left + 24, card.top + 18, card.right - 20, card.top + 52};
    DrawTextW(dc, uToW(fmodel::welcomeTitle()).c_str(), -1, &head, DT_LEFT | DT_SINGLELINE);
    RECT recent{card.left + 24, card.top + 80, card.left + 270, card.bottom - 20};
    std::wstring rt = uToW(fmodel::recentTitle());
    DrawTextW(dc, rt.c_str(), -1, &recent, DT_LEFT | DT_SINGLELINE);
    int y = card.top + 112;
    for (std::size_t i = 0; i < g_recent.size() && i < 5; ++i) {
        RECT r{card.left + 38, y, card.right - 20, y + 22};
        std::wstring s = uToW(g_recent[i].second);
        DrawTextW(dc, s.c_str(), -1, &r, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
        y += 26;
    }
    RECT quick{card.left + 290, card.top + 80, card.right - 20, card.bottom - 20};
    DrawTextW(dc, uToW(fmodel::quickTitle()).c_str(), -1, &quick, DT_LEFT | DT_SINGLELINE);
    const wchar_t* qs[3] = {L"Open...", L"Examples...", L"Help"};
    COLORREF cols[3] = {RGB(240, 170, 40), RGB(220, 190, 60), RGB(70, 130, 200)};
    y = card.top + 116;
    for (int i = 0; i < 3; ++i) {
        HBRUSH b = CreateSolidBrush(cols[i]);
        RECT box{card.left + 292, y + 1, card.left + 306, y + 15};
        FillRect(dc, &box, b);
        DeleteObject(b);
        RECT r{card.left + 316, y, card.right - 20, y + 22};
        DrawTextW(dc, qs[i], -1, &r, DT_LEFT | DT_SINGLELINE);
        y += 30;
    }
    SelectObject(dc, old);
}
LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    switch (msg) {
    case WM_CREATE: {
        UNREFERENCED_PARAMETER(lparam);
        INITCOMMONCONTROLSEX ic{};
        ic.dwSize = sizeof(ic);
        ic.dwICC = ICC_BAR_CLASSES;
        InitCommonControlsEx(&ic);
        g_status = CreateStatusWindowW(WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP, L"Ready", hwnd, 5000);
        g_tree = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_VISIBLE | LBS_NOTIFY | WS_VSCROLL | WS_BORDER, 0, 28, 300, 560, hwnd, (HMENU)5100, g_inst, nullptr);
        g_list = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_VISIBLE | LBS_NOTIFY | WS_VSCROLL | WS_BORDER, 302, 28, 390, 350, hwnd, (HMENU)5101, g_inst, nullptr);
        g_log = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER, 302, 382, 390, 206, hwnd, (HMENU)5102, g_inst, nullptr);
        CreateWindowExW(0, L"BUTTON", L"O", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 4, 2, 28, 22, hwnd, (HMENU)5200, g_inst, nullptr);
        CreateWindowExW(0, L"BUTTON", L"S", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 34, 2, 28, 22, hwnd, (HMENU)5201, g_inst, nullptr);
        CreateWindowExW(0, L"BUTTON", L">", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 64, 2, 28, 22, hwnd, (HMENU)5202, g_inst, nullptr);
        ShowWindow(g_tree, SW_HIDE);
        ShowWindow(g_list, SW_HIDE);
        ShowWindow(g_log, SW_HIDE);
        populateProject();
        if (g_shotDialog >= 0) PostMessageW(hwnd, WM_APP + 1, (WPARAM)g_shotDialog, 0);
        return 0;
    }
    case WM_APP + 1: {
        int k = (int)wparam;
        if (k == 0) showDialog(0);
        else if (k == 1) showDialog(1);
        else if (k == 2) showDialog(2);
        else PostQuitMessage(0);
        return 0;
    }
    case WM_SIZE: {
        int w = LOWORD(lparam);
        int h = HIWORD(lparam);
        if (g_status) SendMessageW(g_status, WM_SIZE, 0, 0);
        if (g_tree && g_loaded) MoveWindow(g_tree, 0, 28, 300, h - 50, TRUE);
        if (g_list && g_loaded) MoveWindow(g_list, 302, 28, w - 304, h * 55 / 100 - 28, TRUE);
        if (g_log && g_loaded) MoveWindow(g_log, 302, h * 55 / 100, w - 304, h - h * 55 / 100 - 24, TRUE);
        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
        HBRUSH dark = CreateSolidBrush(RGB(43, 43, 43));
        FillRect(dc, &rc, dark);
        DeleteObject(dark);
        if (!g_loaded) drawWelcome(dc, rc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_CTLCOLORLISTBOX: {
        HDC dc = (HDC)wparam;
        HWND box = (HWND)lparam;
        SetTextColor(dc, box == g_tree ? RGB(224, 224, 224) : RGB(30, 30, 30));
        SetBkColor(dc, box == g_tree ? RGB(31, 31, 31) : RGB(255, 255, 255));
        SelectObject(dc, g_font);
        return (LRESULT)(box == g_tree ? g_treeBrush : g_lightBrush);
    }
    case WM_CTLCOLORBTN: {
        HDC dc = (HDC)wparam;
        SetTextColor(dc, RGB(240, 240, 240));
        SetBkColor(dc, RGB(60, 60, 67));
        SelectObject(dc, g_font);
        return (LRESULT)g_barBrush;
    }
    case WM_COMMAND: {
        UINT id = LOWORD(wparam);
        if (id == 5200) { std::string p = pickFile(false, false); doOpen(p); return 0; }
        if (id == 5201) { doSave(false); return 0; }
        if (id == 5202) { doCompile(); return 0; }
        dispatch(id);
        return 0;
    }
    case WM_KEYDOWN: {
        if (wparam == VK_F9) doCompile();
        return 0;
    }
    case WM_CLOSE: DestroyWindow(hwnd); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    default: return DefWindowProcW(hwnd, msg, wparam, lparam);
    }
}
LRESULT CALLBACK DlgProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    DlgState* ds = (DlgState*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    if (msg == WM_CREATE) {
        CREATESTRUCTW* cs = (CREATESTRUCTW*)lparam;
        ds = (DlgState*)cs->lpCreateParams;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)ds);
        if (ds->kind == 0) {
            CreateWindowExW(0, L"BUTTON", L"OK", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 400, 290, 90, 26, hwnd, (HMENU)IDOK, g_inst, nullptr);
            CreateWindowExW(0, L"BUTTON", L"Help", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 292, 290, 90, 26, hwnd, (HMENU)500, g_inst, nullptr);
            CreateWindowExW(0, L"BUTTON", L"Purchase License...", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 20, 290, 160, 26, hwnd, (HMENU)501, g_inst, nullptr);
        } else if (ds->kind == 1) {
            ds->hList = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER, 12, 36, 520, 300, hwnd, (HMENU)600, g_inst, nullptr);
            for (const auto& s : ds->lines) SendMessageW(ds->hList, LB_ADDSTRING, 0, (LPARAM)s.c_str());
            ds->hLang = CreateWindowExW(0, L"COMBOBOX", L"", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL, 12, 350, 150, 90, hwnd, (HMENU)601, g_inst, nullptr);
            for (int i = 0; i < 5; ++i) SendMessageW(ds->hLang, CB_ADDSTRING, 0, (LPARAM)uToW(fmsg::langNames[i]).c_str());
            SendMessageW(ds->hLang, CB_SETCURSEL, g_language, 0);
            const wchar_t* lbl[6] = {L"Pack output file", L"Import protection", L"Memory protection", L"Resource protection", L"Strip debug info", L"Check kernel debugger"};
            const char* keys6[6] = {"packOutputFile", "importProtection", "memoryProtection", "resourceProtection", "stripDebugInfo", "checkKernelDebugger"};
            for (int i = 0; i < 6; ++i) {
                HWND box = CreateWindowExW(0, L"BUTTON", lbl[i], WS_CHILD | WS_VISIBLE | BS_CHECKBOX, 12, 386 + i * 22, 230, 20, hwnd, (HMENU)(INT_PTR)(700 + i), g_inst, nullptr);
                SendMessageW(box, BM_SETCHECK, g_settings.getBool(keys6[i]) ? BST_CHECKED : BST_UNCHECKED, 0);
            }
            CreateWindowExW(0, L"STATIC", L"VM code section name", WS_CHILD | WS_VISIBLE | SS_LEFT, 270, 350, 180, 20, hwnd, (HMENU)710, g_inst, nullptr);
            ds->hSec = CreateWindowExW(0, L"EDIT", uToW(g_secName).c_str(), WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 270, 374, 180, 22, hwnd, (HMENU)711, g_inst, nullptr);
            ds->hProfile = CreateWindowExW(0, L"COMBOBOX", L"", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL, 300, 430, 190, 100, hwnd, (HMENU)712, g_inst, nullptr);
            const wchar_t* profiles[5] = {L"Custom", L"Minimal", L"Standard", L"Maximum", L"Ultra"};
            for (int i = 0; i < 5; ++i) SendMessageW(ds->hProfile, CB_ADDSTRING, 0, (LPARAM)profiles[i]);
            if (SendMessageW(ds->hProfile, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)uToW(g_settings.profile()).c_str()) == CB_ERR)
                SendMessageW(ds->hProfile, CB_SETCURSEL, 0, 0);
            ds->hAutoSave = CreateWindowExW(0, L"BUTTON", L"AutoSave Project After Compilation", WS_CHILD | WS_VISIBLE | BS_CHECKBOX, 270, 500, 250, 20, hwnd, (HMENU)713, g_inst, nullptr);
            SendMessageW(ds->hAutoSave, BM_SETCHECK, g_settings.getBool("AutoSaveProject") ? BST_CHECKED : BST_UNCHECKED, 0);
            ds->hMutation = CreateWindowExW(0, L"BUTTON", L"Mutation", WS_CHILD | WS_VISIBLE | BS_CHECKBOX, 12, 524, 230, 20, hwnd, (HMENU)714, g_inst, nullptr);
            SendMessageW(ds->hMutation, BM_SETCHECK, g_settings.getBool("mutation") ? BST_CHECKED : BST_UNCHECKED, 0);
            ds->hVirtualize = CreateWindowExW(0, L"BUTTON", L"Virtualization", WS_CHILD | WS_VISIBLE | BS_CHECKBOX, 12, 546, 230, 20, hwnd, (HMENU)715, g_inst, nullptr);
            SendMessageW(ds->hVirtualize, BM_SETCHECK, g_settings.getBool("virtualize") ? BST_CHECKED : BST_UNCHECKED, 0);
            ds->hPack = CreateWindowExW(0, L"BUTTON", L"Packing", WS_CHILD | WS_VISIBLE | BS_CHECKBOX, 270, 524, 230, 20, hwnd, (HMENU)716, g_inst, nullptr);
            SendMessageW(ds->hPack, BM_SETCHECK, g_settings.getBool("pack") ? BST_CHECKED : BST_UNCHECKED, 0);
            ds->hSectionNames = CreateWindowExW(0, L"BUTTON", L"Use section names", WS_CHILD | WS_VISIBLE | BS_CHECKBOX, 270, 546, 230, 20, hwnd, (HMENU)717, g_inst, nullptr);
            SendMessageW(ds->hSectionNames, BM_SETCHECK, g_settings.getBool("section-names") ? BST_CHECKED : BST_UNCHECKED, 0);
            CreateWindowExW(0, L"STATIC", L"Section name seed", WS_CHILD | WS_VISIBLE | SS_LEFT, 12, 572, 150, 20, hwnd, (HMENU)718, g_inst, nullptr);
            ds->hSeed = CreateWindowExW(0, L"EDIT", uToW(g_settings.get("seed")).c_str(), WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 170, 570, 160, 22, hwnd, (HMENU)719, g_inst, nullptr);
            CreateWindowExW(0, L"BUTTON", L"OK", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 460, 640, 100, 26, hwnd, (HMENU)IDOK, g_inst, nullptr);
            CreateWindowExW(0, L"BUTTON", L"Cancel", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 340, 640, 100, 26, hwnd, (HMENU)IDCANCEL, g_inst, nullptr);
            CreateWindowExW(0, L"BUTTON", L"Help", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 220, 640, 100, 26, hwnd, (HMENU)500, g_inst, nullptr);
        } else if (ds->kind == 2) {
            const wchar_t* lbl[4] = {L"Name", L"Email", L"Hardware ID", L"Serial number"};
            HWND edits[4]{};
            for (int i = 0; i < 4; ++i) {
                CreateWindowExW(0, L"STATIC", lbl[i], WS_CHILD | WS_VISIBLE | SS_LEFT, 16, 24 + i * 34, 120, 20, hwnd, (HMENU)(INT_PTR)(800 + i), g_inst, nullptr);
                edits[i] = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 140, 22 + i * 34, 350, 22, hwnd, (HMENU)(INT_PTR)(810 + i), g_inst, nullptr);
            }
            ds->hEdit1 = edits[0]; ds->hEdit2 = edits[1]; ds->hEdit3 = edits[2]; ds->hEdit4 = edits[3];
            CreateWindowExW(0, L"BUTTON", L"Validate", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 16, 170, 100, 26, hwnd, (HMENU)IDOK, g_inst, nullptr);
            CreateWindowExW(0, L"BUTTON", L"Close", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 126, 170, 100, 26, hwnd, (HMENU)IDCANCEL, g_inst, nullptr);
            CreateWindowExW(0, L"BUTTON", L"Help", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 236, 170, 100, 26, hwnd, (HMENU)500, g_inst, nullptr);
        } else if (ds->kind == 3) {
            CreateWindowExW(0, L"BUTTON", L"OK", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 360, 290, 90, 26, hwnd, (HMENU)IDOK, g_inst, nullptr);
        } else if (ds->kind == 4) {
            CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 16, 30, 450, 24, hwnd, (HMENU)820, g_inst, nullptr);
            CreateWindowExW(0, L"BUTTON", L"OK", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 220, 80, 90, 26, hwnd, (HMENU)IDOK, g_inst, nullptr);
            CreateWindowExW(0, L"BUTTON", L"Cancel", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 320, 80, 90, 26, hwnd, (HMENU)IDCANCEL, g_inst, nullptr);
        }
        return 0;
    }
    if (!ds) return DefWindowProcW(hwnd, msg, wparam, lparam);
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect(dc, &rc, g_barBrush);
        HFONT old = (HFONT)SelectObject(dc, g_font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(35, 35, 35));
        if (ds->kind == 0) {
            HBRUSH banner = CreateSolidBrush(RGB(232, 89, 12));
            RECT b{0, 0, rc.right, 56};
            FillRect(dc, &b, banner);
            DeleteObject(banner);
            SetTextColor(dc, RGB(255, 255, 255));
            RECT h{18, 10, rc.right - 10, 44};
            DrawTextW(dc, uToW(r019gui::AppInfo::product()).c_str(), -1, &h, DT_LEFT | DT_SINGLELINE);
            SetTextColor(dc, RGB(35, 35, 35));
            std::wstring info = uToW(std::string("Version ") + r019gui::AppInfo::version() + "  Build " + r019gui::AppInfo::build() + "\n" + r019gui::AppInfo::copyright() + "\n" + r019gui::AppInfo::homePage() + "\n\n" + fmodel::message(65, g_language) + "\n" + fmodel::message(258, g_language));
            RECT t{20, 72, rc.right - 20, 280};
            DrawTextW(dc, info.c_str(), -1, &t, DT_LEFT | DT_WORDBREAK);
        } else if (ds->kind == 3) {
            RECT t{20, 20, rc.right - 20, 280};
            DrawTextW(dc, ds->text.c_str(), -1, &t, DT_LEFT | DT_WORDBREAK);
        } else if (ds->kind == 1) {
            RECT t{12, 8, rc.right - 12, 30};
            DrawTextW(dc, L"Options", -1, &t, DT_LEFT | DT_SINGLELINE);
        } else if (ds->kind == 2) {
            RECT t{16, 206, rc.right - 16, 285};
            DrawTextW(dc, ds->text.c_str(), -1, &t, DT_LEFT | DT_WORDBREAK);
        }
        SelectObject(dc, old);
        EndPaint(hwnd, &ps);
        return 0;
    }
    if (msg == WM_CTLCOLORSTATIC || msg == WM_CTLCOLORLISTBOX || msg == WM_CTLCOLOREDIT) {
        HDC dc = (HDC)wparam;
        SetBkColor(dc, GetSysColor(COLOR_3DFACE));
        SetTextColor(dc, RGB(35, 35, 35));
        SelectObject(dc, g_font);
        return (LRESULT)g_barBrush;
    }
    if (msg == WM_COMMAND) {
        UINT id = LOWORD(wparam);
        if (id == IDOK || id == IDCANCEL || id == 2) {
            if (ds->kind == 1 && id == IDOK) {
                g_language = (int)SendMessageW(ds->hLang, CB_GETCURSEL, 0, 0);
                wchar_t sec[128]{};
                GetWindowTextW(ds->hSec, sec, 128);
                g_secName = wToU(sec);
                if (g_secName.empty()) g_secName = ".vmp";
                const char* keys[6] = {"packOutputFile", "importProtection", "memoryProtection", "resourceProtection", "stripDebugInfo", "checkKernelDebugger"};
                for (int i = 0; i < 6; ++i) {
                    const bool on = SendMessageW(GetDlgItem(hwnd, 700 + i), BM_GETCHECK, 0, 0) == BST_CHECKED;
                    g_settings.setBool(keys[i], on);
                }
                wchar_t profile[64]{};
                const int pidx = (int)SendMessageW(ds->hProfile, CB_GETCURSEL, 0, 0);
                if (pidx >= 0 && pidx < 5) SendMessageW(ds->hProfile, CB_GETLBTEXT, (WPARAM)pidx, (LPARAM)profile);
                g_settings.setProfile(wToU(profile));
                g_settings.setBool("AutoSaveProject", SendMessageW(ds->hAutoSave, BM_GETCHECK, 0, 0) == BST_CHECKED);
                g_settings.setBool("mutation", SendMessageW(ds->hMutation, BM_GETCHECK, 0, 0) == BST_CHECKED);
                g_settings.setBool("virtualize", SendMessageW(ds->hVirtualize, BM_GETCHECK, 0, 0) == BST_CHECKED);
                g_settings.setBool("pack", SendMessageW(ds->hPack, BM_GETCHECK, 0, 0) == BST_CHECKED);
                g_settings.setBool("section-names", SendMessageW(ds->hSectionNames, BM_GETCHECK, 0, 0) == BST_CHECKED);
                wchar_t seedText[64]{};
                GetWindowTextW(ds->hSeed, seedText, 64);
                g_settings.set("seed", wToU(seedText));
                saveSettings();
                setStatus("Options saved");
            }
            if (ds->kind == 4 && id == IDOK) {
                wchar_t inputText[512]{};
                GetWindowTextW(GetDlgItem(hwnd, 820), inputText, 512);
                g_lastInput = wToU(inputText);
            }
            if (ds->kind == 2 && id == IDOK) {
                wchar_t a[256]{}, b[256]{}, c[1024]{}, d[1024]{};
                GetWindowTextW(ds->hEdit1, a, 256);
                GetWindowTextW(ds->hEdit2, b, 256);
                GetWindowTextW(ds->hEdit3, c, 1024);
                GetWindowTextW(ds->hEdit4, d, 1024);
                std::string serial = wToU(d);
                std::string hwid = wToU(c);
                std::string status;
                const bool valid = gdlg::validateSerialText(serial, hwid, status);
                std::string res;
                res += "Name: " + wToU(a) + "\nEmail: " + wToU(b) + "\n";
                res += valid ? "License accepted\n" : "License rejected\n";
                res += status;
                ds->text = uToW(res);
                setStatus(status);
                InvalidateRect(hwnd, nullptr, TRUE);
                return 0;
            }
            ds->result = id == IDOK ? 1 : 0;
            ds->done = true;
            return 0;
        }
        if (id == 500) { ds->text = uToW(fmodel::message(111, g_language)); InvalidateRect(hwnd, nullptr, TRUE); return 0; }
        if (id == 501) { ds->done = true; ds->result = 2; return 0; }
        return 0;
    }
    if (msg == WM_CLOSE) {
        if (ds) { ds->done = true; ds->result = 0; }
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wparam, lparam);
}
}
int run(int argc, char** argv) {
    g_inst = GetModuleHandleW(nullptr);
    g_darkBrush = CreateSolidBrush(RGB(43, 43, 43));
    g_treeBrush = CreateSolidBrush(RGB(31, 31, 31));
    g_lightBrush = CreateSolidBrush(RGB(255, 255, 255));
    g_barBrush = CreateSolidBrush(GetSysColor(COLOR_3DFACE));
    g_font = CreateFontW(-12, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    loadSettings();
    registerClasses();
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--dialog") == 0 && i + 1 < argc) {
            std::string d = argv[++i];
            if (d == "about") g_shotDialog = 0;
            if (d == "options") g_shotDialog = 1;
            if (d == "license") g_shotDialog = 2;
        }
        if (std::strcmp(argv[i], "--open") == 0 && i + 1 < argc) g_startupOpen = argv[++i];
        if (std::strcmp(argv[i], "--compile") == 0 && i + 2 < argc) {
            g_headless = true;
            g_settings.set("inputFile", argv[++i]);
            g_settings.set("outputFile", argv[++i]);
        }
    }
    if (g_headless) {
        g_loaded = true;
        doCompile();
        return g_lastCompile.ok ? 0 : 1;
    }
    HMENU menu = buildMenu();
    HWND hwnd = CreateWindowExW(0, L"Qt5QWindowIcon", uToW(fmodel::windowTitle()).c_str(), WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT, 1000, 660, nullptr, menu, g_inst, nullptr);
    if (!hwnd) return 1;
    g_main = hwnd;
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    writeMeta("main", hwnd);
    if (!g_startupOpen.empty()) doOpen(g_startupOpen);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    saveSettings();
    DeleteObject(g_font);
    DeleteObject(g_darkBrush);
    DeleteObject(g_treeBrush);
    DeleteObject(g_lightBrush);
    DeleteObject(g_barBrush);
    return 0;
}
}
