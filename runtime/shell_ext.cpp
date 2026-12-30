#include <string>
#include "shell_ext.hpp"
#include <algorithm>
#include <cstring>
#include <new>
#include <sstream>
#if defined(_WIN32)
#include <windows.h>
#endif
namespace vmp {
namespace shellext {
const Evidence kEvidence[] = {
    {"E01", "REFERENCE SHELL E01",
     "34b51664385aba47a8db4253f49dc7d3",
     "CLSID_VMPContextMenu = {6416B534-5A38-47BA-A8DB-4253F49DC7D3}; 3.11 DLL uses the same interface contract",
     "observed"},
    {"E02", "REFERENCE SHELL E02", "",
     "ContextMenuExt : public IShellExtInit, public IContextMenu3",
     "observed"},
    {"E03", "REFERENCE SHELL E03", "",
     "QITAB lists IContextMenu, IContextMenu2, IContextMenu3, IShellExtInit",
     "observed"},
    {"E04", "REFERENCE SHELL E04", "",
     "#define IDM_PROTECT 0 -- single verb, idCmdFirst+0",
     "observed"},
    {"E05", "REFERENCE SHELL E05",
     "500072006f00740065006300740020007700690074006800200056004d00500072006f007400650063007400",
     "L\"Protect with VMProtect\" context-menu label (UTF-16LE)",
     "observed"},
    {"E06", "REFERENCE SHELL E06", "",
     "GCS_HELPTEXTA/W both return \"Protect with VMProtect\"",
     "observed"},
    {"E07", "REFERENCE SHELL E07", "",
     "CMF_DEFAULTONLY early-out; MIIM_BITMAP|STRING|FTYPE|ID|STATE; separator at index+1; returns 1 used command",
     "observed"},
    {"E08", "REFERENCE SHELL E08", "",
     "RegisterClipboardFormat(CFSTR_SHELLIDLIST), FORMATETC TYMED_HGLOBAL",
     "observed"},
    {"E09", "REFERENCE SHELL E09", "",
     "pidlFolder branch: CF_HDROP + DragQueryFile enumeration",
     "observed"},
    {"E10", "REFERENCE SHELL E10", "",
     "CIDA GetPIDLFolder/GetPIDLItem + SHGDN_FORPARSING PathName enumeration",
     "observed"},
    {"E11", "REFERENCE SHELL E11", "",
     "Initialize returns file_names_.empty() ? E_FAIL : S_OK",
     "observed"},
    {"E12", "REFERENCE SHELL E12", "",
     "HIWORD(lpVerb)!=0 => E_INVALIDARG; LOWORD switch on IDM_PROTECT",
     "observed"},
    {"E13", "REFERENCE SHELL E13",
     "56004d00500072006f0074006500630074002e00650078006500",
     "module path basename replaced with L\"VMProtect.exe\"",
     "observed"},
    {"E14", "REFERENCE SHELL E14", "",
     "wnsprintf(file_name, MAX_PATH*2, L\"\\\"%s\\\" \\\"%s\\\"\", module_name, file)",
     "observed"},
    {"E15", "REFERENCE SHELL E15",
     "4500720072006f007200200065007800650063007500740069006e006700200056004d00500072006f007400650063007400",
     "CreateProcessW per selected file; on failure MessageBox \"Error executing VMProtect\"",
     "observed"},
    {"E16", "REFERENCE SHELL E16", "",
     "HandleMenuMsg2: WM_MEASUREITEM +2 width 16 min height; WM_DRAWITEM 16x16 icon at rcItem vertical centre",
     "observed"},
    {"E17", "REFERENCE SHELL E17",
     "2a005c007300680065006c006c00650078005c0043006f006e0074006500780074004d0065006e007500480061006e0064006c006500720073005c0056004d00500072006f007400650063007400",
     "L\"*\\\\shellex\\\\ContextMenuHandlers\\\\VMProtect\" registration key",
     "observed"},
    {"E18", "REFERENCE SHELL E18",
     "43004c005300490044005c0025007300",
     "L\"CLSID\\\\%s\" and L\"CLSID\\\\%s\\\\InprocServer32\" key masks",
     "observed"},
    {"E19", "REFERENCE SHELL E19",
     "56004d00500072006f00740065006300740020005300680065006c006c00200045007800740065006e00730069006f006e00",
     "L\"VMProtect Shell Extension\" CLSID default value",
     "observed"},
    {"E20", "REFERENCE SHELL E20",
     "410070006100720074006d0065006e007400",
     "ThreadingModel = L\"Apartment\"",
     "observed"},
    {"E21", "REFERENCE SHELL E21", "",
     "DllRegisterServer order: CLSID default, InprocServer32 default, ThreadingModel, ContextMenuHandler",
     "observed"},
    {"E22", "REFERENCE SHELL E22", "",
     "DllUnregisterServer order: InprocServer32, CLSID key, context-menu key",
     "observed"},
    {"E23", "REFERENCE SHELL E23", "",
     "dll_ref_count gates DllCanUnloadNow; ClassFactory/ContextMenuExt ctor+1 dtor-1; LockServer +/-1",
     "observed"},
    {"E24", "REFERENCE SHELL E24", "",
     "DllGetClassObject returns CLASS_E_CLASSNOTAVAILABLE for other CLSIDs",
     "observed"},
    {"E25", "REFERENCE SHELL E25", "",
     "CreateInstance: pUnkOuter => CLASS_E_NOAGGREGATION; else create ContextMenuExt",
     "observed"},
    {"E26", "REFERENCE SHELL E26", "",
     "HasAlpha: any ARGB pixel with 0xFF000000 set, stride cxRow",
     "observed"},
    {"E27", "REFERENCE SHELL E27", "",
     "ConvertToPARGB32: mask!=0 => transparent (0), else force alpha 0xFF000000",
     "observed"},
    {"E28", "REFERENCE SHELL E28", "",
     "IconToBitmapPARGB32(HINSTANCE,UINT) caches by icon id in std::map",
     "observed"},
    {"E29", "REFERENCE SHELL E29", "",
     "BitmapUtils ctor loads UXTHEME buffered-paint procs; IsVistaOrLater = GetVersionEx major>=6",
     "observed"},
    {"E30", "REFERENCE SHELL E30",
     "56004d00500072006f0074006500630074005f004500780074002e0064006c006c00",
     "version resource OriginalFilename = \"VMProtect_Ext.dll\"",
     "observed"},
    {"E31", "p02:F013", "",
     "3.11 installer task shellintegration = 'Integrate into shell', default OFF",
     "observed"},
    {"E32", "p02:F016 install_script:32-33",
     "56004d00500072006f0074006500630074005f00450078007400330032002e0064006c006c00",
     "3.11 shell extension DLL VMProtect_Ext32.dll, Flags: restartreplace regserver ignoreversion 32bit",
     "observed"},
    {"E33", "p02:F026 install_script:33",
     "56004d00500072006f0074006500630074005f00450078007400360034002e0064006c006c00",
     "3.11 VMProtect_Ext64.dll only when IsWin64, 64bit flag",
     "observed"},
    {"E34", "p02:F025 F026 PE evidence",
     "4c01",
     "VMProtect_Ext32 PE Machine 0x014C (x86); Ext64 0x8664 (x64) at file:0x11C",
     "observed"},
    {"E35", "REFERENCE SHELL E31", "",
     "Exports: DllGetClassObject, DllCanUnloadNow, DllRegisterServer, DllUnregisterServer",
     "observed"},
    {"E36", "image whole-image scan (92,569,600 B, ASCII+UTF-16LE)", "",
     "0 hits for CLSID 6416B534 / 'Protect with VMProtect' / 'VMProtect_Ext' / 'ContextMenuHandlers'",
     "observed"},
    {"E37", "gui_strings.tsv:962561 / 964289", "",
     "GUI host image contains COM registration infrastructure 'ThreadingModel' (0x608AC68) and 'InprocServer32' (0x60BD1D4)",
     "observed"},
    {"E38", "gui_strings.tsv:1220608", "",
     "GUI host image contains UTF-16 'shellex\\ContextMenuHandlers' (0x702AC68)",
     "observed"},
    {"E39", "gui_strings.tsv:1115020,1115023", "",
     "GUI host image contains 'IShellExtInit_Initialize' (0x70659B6) and 'QueryContextMenu' (0x70659EF) -- shell32 runtime, not VMP's own DLL",
     "observed"},
    {"E40", "image cross-check", "",
     "3.11 shell extension DLL family confirmed by installer records and host image strings",
     "inferred"}
};
const std::size_t kEvidenceCount = sizeof(kEvidence) / sizeof(kEvidence[0]);
HRESULT HResultFromWin32(unsigned long win32_error) noexcept {
    if (win32_error == 0ul) return 0;
    return static_cast<HRESULT>(0x80070000u | (win32_error & 0xFFFFul));
}
bool GuidEqual(const Guid& a, const Guid& b) noexcept {
    if (a.data1 != b.data1 || a.data2 != b.data2 || a.data3 != b.data3) return false;
    for (int i = 0; i < 8; ++i) {
        if (a.data4[i] != b.data4[i]) return false;
    }
    return true;
}
std::string GuidToString(const Guid& g) {
    char buf[64];
    std::snprintf(buf, sizeof(buf),
                  "{%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}",
                  static_cast<unsigned long>(g.data1), g.data2, g.data3,
                  g.data4[0], g.data4[1], g.data4[2], g.data4[3],
                  g.data4[4], g.data4[5], g.data4[6], g.data4[7]);
    return std::string(buf);
}
std::vector<std::uint8_t> GuidToBytesLe(const Guid& g) {
    std::vector<std::uint8_t> out;
    out.reserve(16u);
    out.push_back(static_cast<std::uint8_t>(g.data1 & 0xFFu));
    out.push_back(static_cast<std::uint8_t>((g.data1 >> 8) & 0xFFu));
    out.push_back(static_cast<std::uint8_t>((g.data1 >> 16) & 0xFFu));
    out.push_back(static_cast<std::uint8_t>((g.data1 >> 24) & 0xFFu));
    out.push_back(static_cast<std::uint8_t>(g.data2 & 0xFFu));
    out.push_back(static_cast<std::uint8_t>((g.data2 >> 8) & 0xFFu));
    out.push_back(static_cast<std::uint8_t>(g.data3 & 0xFFu));
    out.push_back(static_cast<std::uint8_t>((g.data3 >> 8) & 0xFFu));
    for (int i = 0; i < 8; ++i) out.push_back(g.data4[i]);
    return out;
}
Guid GuidFromBytesLe(const std::vector<std::uint8_t>& bytes) {
    Guid g{0u, 0u, 0u, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};
    if (bytes.size() < 16u) return g;
    g.data1 = static_cast<std::uint32_t>(bytes[0]) |
              (static_cast<std::uint32_t>(bytes[1]) << 8) |
              (static_cast<std::uint32_t>(bytes[2]) << 16) |
              (static_cast<std::uint32_t>(bytes[3]) << 24);
    g.data2 = static_cast<std::uint16_t>(bytes[4] | (bytes[5] << 8));
    g.data3 = static_cast<std::uint16_t>(bytes[6] | (bytes[7] << 8));
    for (int i = 0; i < 8; ++i) g.data4[i] = bytes[8 + i];
    return g;
}
static int HexDigit(char c) noexcept {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
bool GuidFromString(const std::string& text, Guid& out) {
    if (text.size() != 38u || text[0] != '{' || text[37] != '}') return false;
    std::uint32_t words[11] = {0u};
    std::size_t nibble = 0u;
    for (std::size_t i = 1u; i < 37u; ++i) {
        const char c = text[i];
        if (c == '-') continue;
        const int d = HexDigit(c);
        if (d < 0 || nibble >= 32u) return false;
        words[nibble / 8u] = (words[nibble / 8u] << 4) |
                             static_cast<std::uint32_t>(d);
        ++nibble;
    }
    if (nibble != 32u) return false;
    out.data1 = words[0];
    out.data2 = static_cast<std::uint16_t>((words[1] >> 16) & 0xFFFFu);
    out.data3 = static_cast<std::uint16_t>(words[1] & 0xFFFFu);
    out.data4[0] = static_cast<std::uint8_t>((words[2] >> 24) & 0xFFu);
    out.data4[1] = static_cast<std::uint8_t>((words[2] >> 16) & 0xFFu);
    out.data4[2] = static_cast<std::uint8_t>((words[2] >> 8) & 0xFFu);
    out.data4[3] = static_cast<std::uint8_t>(words[2] & 0xFFu);
    out.data4[4] = static_cast<std::uint8_t>((words[3] >> 24) & 0xFFu);
    out.data4[5] = static_cast<std::uint8_t>((words[3] >> 16) & 0xFFu);
    out.data4[6] = static_cast<std::uint8_t>((words[3] >> 8) & 0xFFu);
    out.data4[7] = static_cast<std::uint8_t>(words[3] & 0xFFu);
    return true;
}
namespace constants {
const Guid kClsidVmpContextMenu = {
    0x6416B534u, 0x5A38u, 0x47BAu,
    {0xA8u, 0xDBu, 0x42u, 0x53u, 0xF4u, 0x9Du, 0xC7u, 0xD3u}};
const char kClsidVmpContextMenuString[] = "{6416B534-5A38-47BA-A8DB-4253F49DC7D3}";
const Guid kIidIUnknown = {
    0u, 0u, 0u, {0xC0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x46u}};
const Guid kIidIClassFactory = {
    1u, 0u, 0u, {0xC0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x46u}};
const Guid kIidIShellExtInit = {
    0x000214E8u, 0u, 0u, {0xC0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x46u}};
const Guid kIidIContextMenu = {
    0x000214E4u, 0u, 0u, {0xC0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x46u}};
const Guid kIidIContextMenu2 = {
    0x000214F4u, 0u, 0u, {0xC0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x46u}};
const Guid kIidIContextMenu3 = {
    0xBCFCE0A8u, 0xECB7u, 0x11D0u,
    {0xBDu, 0xABu, 0u, 0xA0u, 0xC9u, 0x21u, 0xA4u, 0xD2u}};
const char kMenuTextA[] = "Protect with VMProtect";
const char kMenuTextWUtf8[] = "Protect with VMProtect";
const char kShellExtNameUtf8[] = "VMProtect Shell Extension";
const char kClsidMaskUtf8[] = "CLSID\\%s";
const char kClsidInprocMaskUtf8[] = "CLSID\\%s\\InprocServer32";
const char kContextMenuKeyUtf8[] = "*\\shellex\\ContextMenuHandlers\\VMProtect";
const char kThreadingModelUtf8[] = "Apartment";
const char kVmprotectExeUtf8[] = "VMProtect.exe";
const char kLaunchFormatUtf8[] = "\"%s\" \"%s\"";
const char kExecErrorUtf8[] = "Error executing VMProtect";
const char kErrorTitleUtf8[] = "Error";
const char kOriginalFilenameUtf8[] = "VMProtect_Ext.dll";
const char kCompanyNameUtf8[] = "VMProtect Software";
const char kExt32Dll[] = "VMProtect_Ext32.dll";
const char kExt64Dll[] = "VMProtect_Ext64.dll";
long g_dll_ref_count = 0;
}
static void AppendCodePoint(std::wstring& out, std::uint32_t cp) {
    if (sizeof(wchar_t) == 2u && cp > 0xFFFFu) {
        cp -= 0x10000u;
        out.push_back(static_cast<wchar_t>(0xD800u + (cp >> 10)));
        out.push_back(static_cast<wchar_t>(0xDC00u + (cp & 0x3FFu)));
    } else {
        out.push_back(static_cast<wchar_t>(cp));
    }
}
std::wstring Utf8ToWide(const std::string& s) {
    std::wstring out;
    out.reserve(s.size());
    std::size_t i = 0u;
    while (i < s.size()) {
        const std::uint8_t b = static_cast<std::uint8_t>(s[i]);
        std::uint32_t cp = 0u;
        std::size_t extra = 0u;
        if (b < 0x80u) { cp = b; extra = 0u; }
        else if ((b & 0xE0u) == 0xC0u) { cp = b & 0x1Fu; extra = 1u; }
        else if ((b & 0xF0u) == 0xE0u) { cp = b & 0x0Fu; extra = 2u; }
        else if ((b & 0xF8u) == 0xF0u) { cp = b & 0x07u; extra = 3u; }
        else { ++i; continue; }
        if (i + extra >= s.size()) break;
        for (std::size_t k = 1u; k <= extra; ++k) {
            cp = (cp << 6) | (static_cast<std::uint8_t>(s[i + k]) & 0x3Fu);
        }
        AppendCodePoint(out, cp);
        i += extra + 1u;
    }
    return out;
}
std::string WideToUtf8(const std::wstring& s) {
    std::string out;
    out.reserve(s.size());
    std::size_t i = 0u;
    while (i < s.size()) {
        std::uint32_t cp = static_cast<std::uint32_t>(s[i]);
        if (sizeof(wchar_t) == 2u && cp >= 0xD800u && cp <= 0xDBFFu &&
            i + 1u < s.size()) {
            const std::uint32_t low = static_cast<std::uint32_t>(s[i + 1u]);
            if (low >= 0xDC00u && low <= 0xDFFFu) {
                cp = 0x10000u + ((cp - 0xD800u) << 10) + (low - 0xDC00u);
                ++i;
            }
        }
        ++i;
        if (cp < 0x80u) {
            out.push_back(static_cast<char>(cp));
        } else if (cp < 0x800u) {
            out.push_back(static_cast<char>(0xC0u | (cp >> 6)));
            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
        } else if (cp < 0x10000u) {
            out.push_back(static_cast<char>(0xE0u | (cp >> 12)));
            out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
        } else {
            out.push_back(static_cast<char>(0xF0u | (cp >> 18)));
            out.push_back(static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu)));
            out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
        }
    }
    return out;
}
std::wstring PathName(const ShellFolderModel* desktop,
                      const Pidl* parent,
                      const Pidl* child) {
    if (desktop == nullptr || child == nullptr) return std::wstring();
    ShellFolderModel* parent_folder = nullptr;
    if (parent != nullptr) {
        parent_folder = desktop->BindToObject(*parent);
        if (parent_folder == nullptr) parent_folder = const_cast<ShellFolderModel*>(desktop);
    } else {
        parent_folder = const_cast<ShellFolderModel*>(desktop);
    }
    std::wstring name;
    if (!parent_folder->GetDisplayNameOf(*child, name)) return std::wstring();
    return name;
}
std::wstring ReplaceWithVmprotectExe(const std::wstring& module_path) {
    std::size_t slash = std::wstring::npos;
    for (std::size_t i = 0u; i < module_path.size(); ++i) {
        if (module_path[i] == L'/' || module_path[i] == L'\\') slash = i;
    }
    if (slash == std::wstring::npos) return std::wstring();
    return module_path.substr(0u, slash + 1u) +
           Utf8ToWide(constants::kVmprotectExeUtf8);
}
std::wstring BuildLaunchCommand(const std::wstring& module_path,
                                const std::wstring& selected_file) {
    std::wstring out;
    out.reserve(module_path.size() + selected_file.size() + 6u);
    out.push_back(L'"');
    out.append(module_path);
    out.append(L"\" \"");
    out.append(selected_file);
    out.push_back(L'"');
    return out;
}
std::uint16_t VerbHiWord(UINT_PTR verb) noexcept {
    return static_cast<std::uint16_t>((verb >> 16) & 0xFFFFu);
}
std::uint16_t VerbLoWord(UINT_PTR verb) noexcept {
    return static_cast<std::uint16_t>(verb & 0xFFFFu);
}
HRESULT QISearch(void* self, const Guid& riid,
                 const QITabEntry* table, void** ppv) {
    if (ppv == nullptr) return kE_INVALIDARG;
    *ppv = nullptr;
    if (table == nullptr) return kE_NOINTERFACE;
    for (const QITabEntry* it = table; it->iid != nullptr; ++it) {
        if (GuidEqual(*it->iid, riid)) {
            *ppv = self;
            return kS_OK;
        }
    }
    return kE_NOINTERFACE;
}
HRESULT Registry::CreateKey(const std::wstring& key) {
    if (key.empty()) return kE_INVALIDARG;
    if (keys_.find(key) == keys_.end()) {
        keys_.insert(std::make_pair(key, std::map<std::wstring, std::wstring>()));
    }
    return kS_OK;
}
HRESULT Registry::SetValue(const std::wstring& key,
                           const std::wstring& value_name,
                           const std::wstring& data) {
    std::map<std::wstring, std::map<std::wstring, std::wstring> >::iterator it =
        keys_.find(key);
    if (it == keys_.end()) return HResultFromWin32(2ul);
    it->second[value_name] = data;
    return kS_OK;
}
HRESULT Registry::OpenKey(const std::wstring& key) const {
    return keys_.find(key) != keys_.end() ? kS_OK : HResultFromWin32(2ul);
}
HRESULT Registry::QueryValue(const std::wstring& key,
                             const std::wstring& value_name,
                             std::wstring& data) const {
    std::map<std::wstring, std::map<std::wstring, std::wstring> >::const_iterator
        it = keys_.find(key);
    if (it == keys_.end()) return HResultFromWin32(2ul);
    std::map<std::wstring, std::wstring>::const_iterator vit =
        it->second.find(value_name);
    if (vit == it->second.end()) return HResultFromWin32(2ul);
    data = vit->second;
    return kS_OK;
}
HRESULT Registry::DeleteKey(const std::wstring& key) {
    return keys_.erase(key) != 0u ? kS_OK : HResultFromWin32(2ul);
}
bool Registry::HasKey(const std::wstring& key) const {
    return keys_.find(key) != keys_.end();
}
bool Registry::HasValue(const std::wstring& key,
                        const std::wstring& value_name) const {
    std::map<std::wstring, std::map<std::wstring, std::wstring> >::const_iterator
        it = keys_.find(key);
    if (it == keys_.end()) return false;
    return it->second.find(value_name) != it->second.end();
}
bool RecordingLauncher::Create(const LaunchRequest& request) {
    if (!create_succeeds_) return false;
    launches_.push_back(request);
    return true;
}
void RecordingLauncher::ErrorBox(const std::wstring& text,
                                 const std::wstring& title) {
    errors_.push_back(std::make_pair(text, title));
}
BitmapUtils::BitmapUtils() = default;
BitmapUtils::~BitmapUtils() = default;
bool BitmapUtils::IsVistaOrLater() const {
#if defined(_WIN32)
    OSVERSIONINFOW info;
    std::memset(&info, 0, sizeof(info));
    info.dwOSVersionInfoSize = sizeof(info);
    if (GetVersionExW(&info) == 0)
        return false;
    return IsVistaOrLaterFromMajor(info.dwMajorVersion);
#else
    return false;
#endif
}
bool BitmapUtils::IsVistaOrLaterFromMajor(unsigned major) noexcept {
    return major >= 6u;
}
std::uint32_t BitmapUtils::IconToBitmapPARGB32(UINT uIcon) {
    std::map<UINT, std::uint32_t>::const_iterator it = cache_.find(uIcon);
    if (it != cache_.end()) return it->second;
    if (!IsVistaOrLater()) return 0u;
    const std::uint32_t handle = 0x1000u + uIcon;
    cache_.insert(std::make_pair(uIcon, handle));
    return handle;
}
std::vector<ArgbPixel> BitmapUtils::IconToBitmapPARGB32(
        const std::vector<ArgbPixel>& icon_pixels,
        const SizeModel& icon_size,
        int cx_row,
        bool icon_has_alpha) {
    std::vector<ArgbPixel> out;
    if (!IsVistaOrLater() || icon_pixels.empty()) return out;
    if (HRESULT hr = Create32BitHBITMAP(icon_size, out); hr != kS_OK) {
        (void)hr;
        return out;
    }
    const int stride = cx_row > 0 ? cx_row : icon_size.cx;
    for (int y = 0; y < icon_size.cy; ++y) {
        for (int x = 0; x < icon_size.cx; ++x) {
            const std::size_t si = static_cast<std::size_t>(y) * static_cast<std::size_t>(stride) +
                                   static_cast<std::size_t>(x);
            const std::size_t di = static_cast<std::size_t>(y) * static_cast<std::size_t>(icon_size.cx) +
                                   static_cast<std::size_t>(x);
            if (si < icon_pixels.size() && di < out.size()) out[di] = icon_pixels[si];
        }
    }
    if (!icon_has_alpha) {
        (void)ConvertBufferToPARGB32(out, icon_pixels, icon_size, icon_size.cx);
    }
    return out;
}
HRESULT BitmapUtils::Create32BitHBITMAP(const SizeModel& size,
                                        std::vector<ArgbPixel>& bits) const {
    bits.clear();
    if (size.cx <= 0 || size.cy <= 0) return kE_INVALIDARG;
    const std::size_t count = static_cast<std::size_t>(size.cx) *
                              static_cast<std::size_t>(size.cy);
    bits.assign(count, ArgbPixel{0u});
    return kS_OK;
}
HRESULT BitmapUtils::ConvertBufferToPARGB32(std::vector<ArgbPixel>& buffer,
                                            const std::vector<ArgbPixel>& mask,
                                            const SizeModel& size,
                                            int cx_row) const {
    if (!HasAlpha(buffer, size, cx_row)) {
        return ConvertToPARGB32(buffer, mask, size, cx_row);
    }
    return kS_OK;
}
bool BitmapUtils::HasAlpha(const std::vector<ArgbPixel>& buffer,
                           const SizeModel& size,
                           int cx_row) const {
    if (size.cx <= 0 || size.cy <= 0 || cx_row < size.cx) return false;
    for (int y = 0; y < size.cy; ++y) {
        const std::size_t base = static_cast<std::size_t>(y) * static_cast<std::size_t>(cx_row);
        for (int x = 0; x < size.cx; ++x) {
            const std::size_t idx = base + static_cast<std::size_t>(x);
            if (idx < buffer.size() && (buffer[idx].value & 0xFF000000u) != 0u) return true;
        }
    }
    return false;
}
HRESULT BitmapUtils::ConvertToPARGB32(std::vector<ArgbPixel>& buffer,
                                      const std::vector<ArgbPixel>& mask,
                                      const SizeModel& size,
                                      int cx_row) const {
    if (size.cx <= 0 || size.cy <= 0 || cx_row < size.cx) return kE_INVALIDARG;
    for (int y = 0; y < size.cy; ++y) {
        const std::size_t base = static_cast<std::size_t>(y) * static_cast<std::size_t>(cx_row);
        for (int x = 0; x < size.cx; ++x) {
            const std::size_t idx = base + static_cast<std::size_t>(x);
            if (idx >= buffer.size() || idx >= mask.size()) return kE_INVALIDARG;
            if (mask[idx].value != 0u) {
                buffer[idx].value = 0u;
            } else {
                buffer[idx].value |= 0xFF000000u;
            }
        }
    }
    return kS_OK;
}
namespace {
struct MeasureItemModel {
    UINT ctl_type;
    UINT ctl_id;
    UINT item_id;
    UINT item_width;
    UINT item_height;
};
struct DrawItemModel {
    UINT ctl_type;
    UINT ctl_id;
    UINT item_id;
    UINT item_state;
    void* hdc;
    long left;
    long top;
    long right;
    long bottom;
};
}
ContextMenuExt::ContextMenuExt() : ref_count_(1) {
    constants::g_dll_ref_count = static_cast<long>(
        constants::g_dll_ref_count + 1);
}
ContextMenuExt::~ContextMenuExt() {
    constants::g_dll_ref_count = static_cast<long>(
        constants::g_dll_ref_count - 1);
}
HRESULT ContextMenuExt::QueryInterface(const Guid& riid, void** ppv) {
    const QITabEntry table[] = {
        {&constants::kIidIContextMenu, 0},
        {&constants::kIidIContextMenu2, 0},
        {&constants::kIidIContextMenu3, 0},
        {&constants::kIidIShellExtInit, 0},
        {nullptr, 0}
    };
    const HRESULT res = QISearch(this, riid, table, ppv);
    if (res == kS_OK) AddRef();
    return res;
}
ULONG ContextMenuExt::AddRef() {
    return static_cast<ULONG>(++ref_count_);
}
ULONG ContextMenuExt::Release() {
    const ULONG res = static_cast<ULONG>(--ref_count_);
    if (res == 0u) delete this;
    return res;
}
HRESULT ContextMenuExt::Initialize(const DataObjectModel* data_obj,
                                   const Pidl* pidl_folder,
                                   const ShellFolderModel* desktop) {
    file_names_.clear();
    if (data_obj == nullptr || !data_obj->valid) return kE_INVALIDARG;
    if (data_obj->has_shell_id_list) {
        if (pidl_folder != nullptr) {
            if (!data_obj->has_cf_hdrop) return kE_INVALIDARG;
            for (const std::wstring& f : data_obj->drop.files) {
                if (!f.empty()) file_names_.push_back(f);
            }
        } else {
            for (const Pidl& child : data_obj->shell_id_list.items) {
                const Pidl* parent = data_obj->shell_id_list.parent.empty()
                                         ? nullptr
                                         : &data_obj->shell_id_list.parent;
                file_names_.push_back(PathName(desktop, parent, &child));
            }
        }
    }
    return file_names_.empty() ? kE_FAIL : kS_OK;
}
HRESULT ContextMenuExt::QueryContextMenu(MenuModel& menu,
                                         UINT index_menu,
                                         UINT id_cmd_first,
                                         UINT                ,
                                         UINT u_flags,
                                         std::uint32_t fake_icon_handle) {
    if ((u_flags & constants::kCmfDefaultOnly) != 0u) return MakeSuccessHr(0u);
    MenuItemModel item;
    item.id = id_cmd_first + constants::kIdmProtect;
    item.text = Utf8ToWide(constants::kMenuTextWUtf8);
    item.bitmap_from_icon = (fake_icon_handle != 0u);
    item.enabled = true;
    const std::size_t at = std::min(static_cast<std::size_t>(index_menu),
                                    menu.items.size());
    menu.items.insert(menu.items.begin() + static_cast<std::ptrdiff_t>(at), item);
    MenuItemModel sep;
    sep.separator = true;
    const std::size_t sep_at = std::min(static_cast<std::size_t>(index_menu) + 1u,
                                        menu.items.size());
    menu.items.insert(menu.items.begin() + static_cast<std::ptrdiff_t>(sep_at), sep);
    return MakeSuccessHr(constants::kCommandCount);
}
HRESULT ContextMenuExt::InvokeCommand(UINT_PTR verb_code,
                                      ProcessLauncher& launcher,
                                      const std::wstring& module_path) {
    if (VerbHiWord(verb_code) != 0u) return kE_INVALIDARG;
    switch (VerbLoWord(verb_code)) {
    case constants::kIdmProtect: {
        const std::wstring application = ReplaceWithVmprotectExe(module_path);
        if (!application.empty()) {
            for (const std::wstring& file : file_names_) {
                LaunchRequest request;
                request.application = application;
                request.command_line = BuildLaunchCommand(application, file);
                if (!launcher.Create(request)) {
                    launcher.ErrorBox(Utf8ToWide(constants::kExecErrorUtf8),
                                      Utf8ToWide(constants::kErrorTitleUtf8));
                    break;
                }
            }
        }
        break;
    }
    default:
        break;
    }
    return kS_OK;
}
HRESULT ContextMenuExt::GetCommandString(UINT_PTR id_command,
                                         UINT u_flags,
                                         std::wstring& out) const {
    if (id_command == static_cast<UINT_PTR>(constants::kIdmProtect)) {
        switch (u_flags) {
        case constants::kGcsHelpTextA:
        case constants::kGcsHelpTextW:
            out = Utf8ToWide(constants::kMenuTextWUtf8);
            return kS_OK;
        default:
            return kE_NOTIMPL;
        }
    }
    return kE_INVALIDARG;
}
HRESULT ContextMenuExt::HandleMenuMsg(UINT u_msg, WPARAM w_param, LPARAM l_param,
                                      LRESULT* result) {
    return HandleMenuMsg2(u_msg, w_param, l_param, result);
}
HRESULT ContextMenuExt::HandleMenuMsg2(UINT u_msg, WPARAM            ,
                                       LPARAM l_param, LRESULT* p_result) {
    LRESULT local = 0;
    if (p_result == nullptr) p_result = &local;
    *p_result = 0;
    switch (u_msg) {
    case constants::kMeasureMessage: {
        MeasureItemModel* mis = reinterpret_cast<MeasureItemModel*>(l_param);
        if (mis == nullptr) break;
        mis->item_width += static_cast<UINT>(constants::kMeasureWidthPad);
        if (static_cast<int>(mis->item_height) < constants::kMeasureMinHeight) {
            mis->item_height = static_cast<UINT>(constants::kMeasureMinHeight);
        }
        *p_result = 1;
        break;
    }
    case constants::kDrawMessage: {
        DrawItemModel* dis = reinterpret_cast<DrawItemModel*>(l_param);
        if (dis == nullptr || dis->ctl_type != constants::kOdtMenu) break;
        if (ModuleHandle() == nullptr) break;
        const long icon_y = dis->top + ((dis->bottom - dis->top -
                                         static_cast<long>(constants::kIconSize)) / 2);
        (void)icon_y;
        *p_result = 1;
        break;
    }
    default:
        return kE_NOERROR;
    }
    return kE_NOERROR;
}
ClassFactory::ClassFactory() : ref_count_(1) {
    constants::g_dll_ref_count = static_cast<long>(constants::g_dll_ref_count + 1);
}
ClassFactory::~ClassFactory() {
    constants::g_dll_ref_count = static_cast<long>(constants::g_dll_ref_count - 1);
}
HRESULT ClassFactory::QueryInterface(const Guid& riid, void** ppv) {
    const QITabEntry table[] = {
        {&constants::kIidIClassFactory, 0},
        {nullptr, 0}
    };
    const HRESULT res = QISearch(this, riid, table, ppv);
    if (res == kS_OK) AddRef();
    return res;
}
ULONG ClassFactory::AddRef() {
    return static_cast<ULONG>(++ref_count_);
}
ULONG ClassFactory::Release() {
    const ULONG res = static_cast<ULONG>(--ref_count_);
    if (res == 0u) delete this;
    return res;
}
HRESULT ClassFactory::CreateInstance(const bool outer_unknown,
                                     const Guid& riid,
                                     void** ppv) {
    if (outer_unknown) return kCLASS_E_NOAGGREGATION;
    if (ppv == nullptr) return kE_INVALIDARG;
    ContextMenuExt* ext = new (std::nothrow) ContextMenuExt();
    if (ext == nullptr) return kE_OUTOFMEMORY;
    const HRESULT res = ext->QueryInterface(riid, ppv);
    ext->Release();
    return res;
}
HRESULT ClassFactory::LockServer(bool lock) {
    constants::g_dll_ref_count = static_cast<long>(
        constants::g_dll_ref_count + (lock ? 1 : -1));
    return kS_OK;
}
namespace {
void* g_module_handle = nullptr;
}
bool DllMain(void* module_handle, unsigned reason) {
    if (reason == 1u) {
        g_module_handle = module_handle;
    }
    return true;
}
const void* ModuleHandle() noexcept { return g_module_handle; }
HRESULT DllGetClassObject(const Guid& clsid, const Guid& riid, void** ppv) {
    if (!GuidEqual(constants::kClsidVmpContextMenu, clsid)) {
        return kCLASS_E_CLASSNOTAVAILABLE;
    }
    if (ppv == nullptr) return kE_INVALIDARG;
    ClassFactory* factory = new (std::nothrow) ClassFactory();
    if (factory == nullptr) return kE_OUTOFMEMORY;
    const HRESULT res = factory->QueryInterface(riid, ppv);
    factory->Release();
    return res;
}
HRESULT DllCanUnloadNow() {
    return constants::g_dll_ref_count != 0 ? kS_FALSE : kS_OK;
}
HRESULT SetRegistryKeyAndValue(Registry& registry,
                               const std::wstring& root,
                               const std::wstring& sub_key,
                               const std::wstring& value_name,
                               const std::wstring& data) {
    const std::wstring key = root + L"\\" + sub_key;
    HRESULT res = registry.CreateKey(key);
    if (res == kS_OK && !data.empty()) {
        res = registry.SetValue(key, value_name, data);
    }
    return res;
}
HRESULT GetRegistryKeyAndValue(const Registry& registry,
                               const std::wstring& root,
                               const std::wstring& sub_key,
                               const std::wstring& value_name,
                               std::wstring& data,
                               unsigned long buffer_chars) {
    const std::wstring key = root + L"\\" + sub_key;
    std::wstring raw;
    const HRESULT res = registry.QueryValue(key, value_name, raw);
    if (res != kS_OK) return res;
    data = raw.substr(0u, static_cast<std::size_t>(buffer_chars));
    return kS_OK;
}
std::vector<std::pair<std::wstring, std::wstring> >
DllRegisterServer(Registry& registry, const std::wstring& module_file_name) {
    std::vector<std::pair<std::wstring, std::wstring> > writes;
    const std::wstring root = L"HKEY_CLASSES_ROOT";
    const std::wstring cls_id = Utf8ToWide(constants::kClsidVmpContextMenuString);
    const std::wstring shell_ext_name = Utf8ToWide(constants::kShellExtNameUtf8);
    const std::wstring clsid_mask = L"CLSID\\%s";
    const std::size_t p1 = clsid_mask.find(L"%s");
    const std::wstring sub_key = clsid_mask.substr(0u, p1) + cls_id +
                                 clsid_mask.substr(p1 + 2u);
    HRESULT res = SetRegistryKeyAndValue(registry, root, sub_key,
                                         std::wstring(), shell_ext_name);
    writes.push_back(std::make_pair(sub_key, std::wstring(L"(default)")));
    const std::wstring inproc_mask = L"CLSID\\%s\\InprocServer32";
    const std::size_t p2 = inproc_mask.find(L"%s");
    const std::wstring inproc_key = inproc_mask.substr(0u, p2) + cls_id +
                                    inproc_mask.substr(p2 + 2u);
    if (res == kS_OK) {
        res = SetRegistryKeyAndValue(registry, root, inproc_key,
                                     std::wstring(), module_file_name);
        writes.push_back(std::make_pair(inproc_key, std::wstring(L"(default)")));
    }
    if (res == kS_OK) {
        res = SetRegistryKeyAndValue(registry, root, inproc_key,
                                     L"ThreadingModel",
                                     Utf8ToWide(constants::kThreadingModelUtf8));
        writes.push_back(std::make_pair(inproc_key, std::wstring(L"ThreadingModel")));
    }
    if (res == kS_OK) {
        const std::wstring ctx_key = Utf8ToWide(constants::kContextMenuKeyUtf8);
        res = SetRegistryKeyAndValue(registry, root, ctx_key, std::wstring(), cls_id);
        writes.push_back(std::make_pair(ctx_key, std::wstring(L"(default)")));
    }
    (void)res;
    return writes;
}
std::vector<std::wstring> DllUnregisterServer(Registry& registry) {
    std::vector<std::wstring> deleted;
    const std::wstring root = L"HKEY_CLASSES_ROOT";
    const std::wstring cls_id = Utf8ToWide(constants::kClsidVmpContextMenuString);
    const std::wstring inproc_mask = L"CLSID\\%s\\InprocServer32";
    const std::size_t p = inproc_mask.find(L"%s");
    const std::wstring inproc_key = inproc_mask.substr(0u, p) + cls_id +
                                    inproc_mask.substr(p + 2u);
    const std::wstring clsid_mask = L"CLSID\\%s";
    const std::size_t q = clsid_mask.find(L"%s");
    const std::wstring clsid_key = clsid_mask.substr(0u, q) + cls_id +
                                   clsid_mask.substr(q + 2u);
    HRESULT res = registry.DeleteKey(root + L"\\" + inproc_key);
    deleted.push_back(inproc_key);
    if (res == kS_OK) {
        res = registry.DeleteKey(root + L"\\" + clsid_key);
        deleted.push_back(clsid_key);
    }
    if (res == kS_OK) {
        res = registry.DeleteKey(root + L"\\" +
                                 Utf8ToWide(constants::kContextMenuKeyUtf8));
        deleted.push_back(Utf8ToWide(constants::kContextMenuKeyUtf8));
    }
    (void)res;
    return deleted;
}
}
}
