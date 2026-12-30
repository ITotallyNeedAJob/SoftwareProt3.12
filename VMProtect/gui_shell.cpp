#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <cstdio>
#include "gui_shell.h"
#include "resource.h"
const char* windowClass() {
    return "Qt5QWindowIcon";
}
const char* windowTitle() {
    return "VMProtect Ultimate [demo]";
}
const char* productName() {
    return "VMProtect Ultimate";
}
const char* productVersion() {
    return "3.12.0";
}
const char* productBuild() {
    return "2903";
}
const char* copyrightText() {
    return "Copyright 2003-2026 VMProtect Software";
}
const char* homePageUrl() {
    return "http:" "/" "/www.vmpsoft.com";
}
namespace {
struct CommandSpec {
    int id;
    const char* label;
};
const CommandSpec kCommands[] = {
    {CmdFileOpen, "Open..."},
    {CmdFileSaveProject, "Save Project"},
    {CmdFileSaveProjectAs, "Save Project As..."},
    {CmdFileSaveLicensesAs, "Save Licenses As..."},
    {CmdFileClose, "Close"},
    {CmdFileRecentFiles, "Recent Files"},
    {CmdFileExit, "Exit"},
    {CmdEditUndo, "Undo"},
    {CmdEditRedo, "Redo"},
    {CmdEditCut, "Cut"},
    {CmdEditCopy, "Copy"},
    {CmdEditPaste, "Paste"},
    {CmdEditSearch, "Search"},
    {CmdEditGoToAddress, "Go To Address"},
    {CmdProjectAddFunction, "Add Function"},
    {CmdProjectAddFolder, "Add Folder"},
    {CmdProjectAddLicense, "Add License"},
    {CmdProjectAddFile, "Add File"},
    {CmdProjectImportLicense, "Import License"},
    {CmdProjectImportProtection, "Import Protection"},
    {CmdProjectExportKeyPair, "Export Key Pair"},
    {CmdProjectCompile, "Compile"},
    {CmdProjectExecute, "Execute"},
    {CmdToolsCalculator, "Calculator"},
    {CmdToolsTemplates, "Templates"},
    {CmdToolsHomePage, "Home Page"},
    {CmdToolsDump, "Dump"},
    {CmdOptionsSettings, "Settings"},
    {CmdOptionsLanguage, "Language"},
    {CmdOptionsAutoSaveProject, "AutoSaveProject"},
    {CmdHelpHelp, "Help"},
    {CmdHelpExamples, "Examples"},
    {CmdHelpAbout, "About"},
    {CmdHelpAboutQt, "About Qt"},
    {CmdAboutAbout, "About VMProtect Ultimate"},
    {CmdAboutHomePage, "Home Page"}
};
const char* labelFor(int id) {
    for (const CommandSpec& spec : kCommands) {
        if (spec.id == id) return spec.label;
    }
    return nullptr;
}
void addItem(HMENU menu, int id) {
    AppendMenuA(menu, MF_STRING, static_cast<UINT_PTR>(id), labelFor(id));
}
HMENU buildMenuBar() {
    HMENU bar = CreateMenu();
    HMENU file = CreateMenu();
    addItem(file, CmdFileOpen);
    addItem(file, CmdFileSaveProject);
    addItem(file, CmdFileSaveProjectAs);
    addItem(file, CmdFileSaveLicensesAs);
    AppendMenuA(file, MF_SEPARATOR, 0, nullptr);
    addItem(file, CmdFileClose);
    addItem(file, CmdFileRecentFiles);
    AppendMenuA(file, MF_SEPARATOR, 0, nullptr);
    addItem(file, CmdFileExit);
    AppendMenuA(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(file), "File");
    HMENU edit = CreateMenu();
    addItem(edit, CmdEditUndo);
    addItem(edit, CmdEditRedo);
    AppendMenuA(edit, MF_SEPARATOR, 0, nullptr);
    addItem(edit, CmdEditCut);
    addItem(edit, CmdEditCopy);
    addItem(edit, CmdEditPaste);
    AppendMenuA(edit, MF_SEPARATOR, 0, nullptr);
    addItem(edit, CmdEditSearch);
    addItem(edit, CmdEditGoToAddress);
    AppendMenuA(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(edit), "Edit");
    HMENU project = CreateMenu();
    addItem(project, CmdProjectAddFunction);
    addItem(project, CmdProjectAddFolder);
    addItem(project, CmdProjectAddLicense);
    addItem(project, CmdProjectAddFile);
    AppendMenuA(project, MF_SEPARATOR, 0, nullptr);
    addItem(project, CmdProjectImportLicense);
    addItem(project, CmdProjectImportProtection);
    addItem(project, CmdProjectExportKeyPair);
    AppendMenuA(project, MF_SEPARATOR, 0, nullptr);
    addItem(project, CmdProjectCompile);
    addItem(project, CmdProjectExecute);
    AppendMenuA(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(project), "Project");
    HMENU tools = CreateMenu();
    addItem(tools, CmdToolsCalculator);
    addItem(tools, CmdToolsTemplates);
    addItem(tools, CmdToolsHomePage);
    addItem(tools, CmdToolsDump);
    AppendMenuA(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(tools), "Tools");
    HMENU options = CreateMenu();
    addItem(options, CmdOptionsSettings);
    addItem(options, CmdOptionsLanguage);
    addItem(options, CmdOptionsAutoSaveProject);
    AppendMenuA(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(options), "Options");
    HMENU help = CreateMenu();
    addItem(help, CmdHelpHelp);
    addItem(help, CmdHelpExamples);
    AppendMenuA(help, MF_SEPARATOR, 0, nullptr);
    addItem(help, CmdHelpAbout);
    addItem(help, CmdHelpAboutQt);
    AppendMenuA(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(help), "Help");
    HMENU about = CreateMenu();
    addItem(about, CmdAboutAbout);
    addItem(about, CmdAboutHomePage);
    AppendMenuA(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(about), "About");
    return bar;
}
const char* aboutText() {
    return "VMProtect Ultimate\n"
           "Version 3.12.0 (build 2903)\n\n"
           "Copyright 2003-2026 VMProtect Software\n\n"
           "http:" "/" "/www.vmpsoft.com";
}
void handleCommand(HWND hwnd, int id) {
    if (id == CmdFileExit) {
        DestroyWindow(hwnd);
        return;
    }
    if (id == CmdHelpAbout || id == CmdAboutAbout) {
        MessageBoxA(hwnd, aboutText(), "About VMProtect Ultimate", MB_OK | MB_ICONINFORMATION);
        return;
    }
    if (id == CmdToolsHomePage || id == CmdAboutHomePage) {
        ShellExecuteA(nullptr, "open", homePageUrl(), nullptr, nullptr, SW_SHOWNORMAL);
        return;
    }
    const char* label = labelFor(id);
    if (label != nullptr) {
        MessageBoxA(hwnd, label, productName(), MB_OK | MB_ICONINFORMATION);
    }
}
HINSTANCE g_instance = nullptr;
HWND g_status = nullptr;
void setStatusText() {
    char text[512];
    std::snprintf(text, sizeof(text), "%s  |  Version %s  |  Build %s  |  %s  |  %s",
                  productName(), productVersion(), productBuild(),
                  copyrightText(), windowTitle());
    SendMessageA(g_status, SB_SETTEXT, 0, reinterpret_cast<LPARAM>(text));
}
LRESULT CALLBACK shellWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        g_status = CreateWindowExA(0, STATUSCLASSNAMEA, nullptr,
                                   WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,
                                   0, 0, 0, 0, hwnd,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(1)),
                                   g_instance, nullptr);
        setStatusText();
        return 0;
    case WM_SIZE:
        if (g_status != nullptr) SendMessageA(g_status, WM_SIZE, 0, 0);
        return 0;
    case WM_COMMAND:
        handleCommand(hwnd, static_cast<int>(LOWORD(wParam)));
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
}
}
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)lpCmdLine;
    g_instance = hInstance;
    INITCOMMONCONTROLSEX icc{};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_BAR_CLASSES;
    InitCommonControlsEx(&icc);
    WNDCLASSEXA wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = shellWndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconA(hInstance, IDI_APPLICATION);
    wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(GetStockObject(WHITE_BRUSH));
    wc.lpszClassName = windowClass();
    if (RegisterClassExA(&wc) == 0) return 1;
    const int width = 960;
    const int height = 620;
    const int x = (GetSystemMetrics(SM_CXSCREEN) - width) / 2;
    const int y = (GetSystemMetrics(SM_CYSCREEN) - height) / 2;
    HWND hwnd = CreateWindowExA(0, windowClass(), windowTitle(),
                                WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                                x, y, width, height, nullptr, buildMenuBar(),
                                hInstance, nullptr);
    if (hwnd == nullptr) return 2;
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    MSG msg{};
    while (GetMessageA(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return static_cast<int>(msg.wParam);
}
