#pragma once
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>
namespace vmp {
namespace shellext {
struct Evidence {
    const char* id;
    const char* locus;
    const char* bytes_hex;
    const char* meaning;
    const char* confidence;
};
extern const Evidence kEvidence[];
extern const std::size_t kEvidenceCount;
using HRESULT = std::int32_t;
using ULONG = std::uint32_t;
using UINT = std::uint32_t;
using UINT_PTR = std::uintptr_t;
using WPARAM = std::uintptr_t;
using LPARAM = std::intptr_t;
using LRESULT = std::intptr_t;
constexpr HRESULT kS_OK = 0;
constexpr HRESULT kS_FALSE = 1;
constexpr HRESULT kE_NOERROR = 0;
constexpr HRESULT kE_NOTIMPL = static_cast<HRESULT>(0x80004001u);
constexpr HRESULT kE_FAIL = static_cast<HRESULT>(0x80004005u);
constexpr HRESULT kE_INVALIDARG = static_cast<HRESULT>(0x80070057u);
constexpr HRESULT kE_OUTOFMEMORY = static_cast<HRESULT>(0x8007000Eu);
constexpr HRESULT kE_NOINTERFACE = static_cast<HRESULT>(0x80004002u);
constexpr HRESULT kCLASS_E_NOAGGREGATION = static_cast<HRESULT>(0x80040110u);
constexpr HRESULT kCLASS_E_CLASSNOTAVAILABLE = static_cast<HRESULT>(0x80040111u);
constexpr HRESULT MakeSuccessHr(std::uint16_t code) noexcept {
    return static_cast<HRESULT>(code);
}
HRESULT HResultFromWin32(unsigned long win32_error) noexcept;
struct Guid {
    std::uint32_t data1;
    std::uint16_t data2;
    std::uint16_t data3;
    std::uint8_t data4[8];
};
bool GuidEqual(const Guid& a, const Guid& b) noexcept;
std::string GuidToString(const Guid& g);
std::vector<std::uint8_t> GuidToBytesLe(const Guid& g);
Guid GuidFromBytesLe(const std::vector<std::uint8_t>& bytes);
bool GuidFromString(const std::string& text, Guid& out);
namespace constants {
extern const Guid kClsidVmpContextMenu;
extern const char kClsidVmpContextMenuString[];
extern const Guid kIidIUnknown;
extern const Guid kIidIClassFactory;
extern const Guid kIidIShellExtInit;
extern const Guid kIidIContextMenu;
extern const Guid kIidIContextMenu2;
extern const Guid kIidIContextMenu3;
constexpr UINT kIdmProtect = 0u;
constexpr UINT kCommandCount = 1u;
extern const char kMenuTextA[];
extern const char kMenuTextWUtf8[];
extern const char kShellExtNameUtf8[];
extern const char kClsidMaskUtf8[];
extern const char kClsidInprocMaskUtf8[];
extern const char kContextMenuKeyUtf8[];
extern const char kThreadingModelUtf8[];
extern const char kVmprotectExeUtf8[];
extern const char kLaunchFormatUtf8[];
extern const char kExecErrorUtf8[];
extern const char kErrorTitleUtf8[];
extern const char kOriginalFilenameUtf8[];
extern const char kCompanyNameUtf8[];
extern const char kExt32Dll[];
extern const char kExt64Dll[];
constexpr UINT kIdiIcon = 101u;
constexpr int kIconSize = 16;
constexpr UINT kMeasureMessage = 0x011Du;
constexpr UINT kDrawMessage = 0x002Cu;
constexpr UINT kOdtMenu = 1u;
constexpr UINT kDiNormal = 3u;
constexpr int kMeasureMinHeight = 16;
constexpr int kMeasureWidthPad = 2;
constexpr UINT kCmfDefaultOnly = 0x00000001u;
constexpr UINT kGcsHelpTextA = 2u;
constexpr UINT kGcsHelpTextW = 4u;
extern long g_dll_ref_count;
}
using Pidl = std::vector<std::uint8_t>;
class ShellFolderModel {
public:
    virtual ~ShellFolderModel() = default;
    virtual ShellFolderModel* BindToObject(const Pidl& pidl) const = 0;
    virtual bool GetDisplayNameOf(const Pidl& pidl, std::wstring& out) const = 0;
};
std::wstring PathName(const ShellFolderModel* desktop,
                      const Pidl* parent,
                      const Pidl* child);
struct CidaModel {
    std::vector<Pidl> items;
    Pidl parent;
};
struct DropModel {
    std::vector<std::wstring> files;
};
struct DataObjectModel {
    bool valid = false;
    bool has_shell_id_list = false;
    CidaModel shell_id_list;
    bool has_cf_hdrop = false;
    DropModel drop;
};
struct MenuItemModel {
    UINT id = 0;
    std::wstring text;
    bool bitmap_from_icon = false;
    bool separator = false;
    bool enabled = false;
    int width_pad = 0;
    int min_height = 0;
};
struct MenuModel {
    std::vector<MenuItemModel> items;
    UINT insert_at = 0;
};
struct LaunchRequest {
    std::wstring application;
    std::wstring command_line;
};
class ProcessLauncher {
public:
    virtual ~ProcessLauncher() = default;
    virtual bool Create(const LaunchRequest& request) = 0;
    virtual void ErrorBox(const std::wstring& text, const std::wstring& title) = 0;
};
class RecordingLauncher : public ProcessLauncher {
public:
    bool Create(const LaunchRequest& request) override;
    void ErrorBox(const std::wstring& text, const std::wstring& title) override;
    const std::vector<LaunchRequest>& launches() const noexcept { return launches_; }
    const std::vector<std::pair<std::wstring, std::wstring> >& errors() const noexcept {
        return errors_;
    }
    void set_create_succeeds(bool value) noexcept { create_succeeds_ = value; }
private:
    std::vector<LaunchRequest> launches_;
    std::vector<std::pair<std::wstring, std::wstring> > errors_;
    bool create_succeeds_ = true;
};
class Registry {
public:
    HRESULT CreateKey(const std::wstring& key);
    HRESULT SetValue(const std::wstring& key,
                     const std::wstring& value_name,
                     const std::wstring& data);
    HRESULT OpenKey(const std::wstring& key) const;
    HRESULT QueryValue(const std::wstring& key,
                       const std::wstring& value_name,
                       std::wstring& data) const;
    HRESULT DeleteKey(const std::wstring& key);
    bool HasKey(const std::wstring& key) const;
    bool HasValue(const std::wstring& key, const std::wstring& value_name) const;
    std::size_t key_count() const noexcept { return keys_.size(); }
private:
    std::map<std::wstring, std::map<std::wstring, std::wstring> > keys_;
};
struct QITabEntry {
    const Guid* iid;
    std::ptrdiff_t offset;
};
HRESULT QISearch(void* self,
                 const Guid& riid,
                 const QITabEntry* table,
                 void** ppv);
struct ArgbPixel { std::uint32_t value; };
struct SizeModel { int cx; int cy; };
class BitmapUtils {
public:
    BitmapUtils();
    ~BitmapUtils();
    bool IsVistaOrLater() const;
    static bool IsVistaOrLaterFromMajor(unsigned major) noexcept;
    std::uint32_t IconToBitmapPARGB32(UINT uIcon);
    std::vector<ArgbPixel> IconToBitmapPARGB32(const std::vector<ArgbPixel>& icon_pixels,
                                               const SizeModel& icon_size,
                                               int cx_row,
                                               bool icon_has_alpha);
    HRESULT Create32BitHBITMAP(const SizeModel& size,
                               std::vector<ArgbPixel>& bits) const;
    HRESULT ConvertBufferToPARGB32(std::vector<ArgbPixel>& buffer,
                                   const std::vector<ArgbPixel>& mask,
                                   const SizeModel& size,
                                   int cx_row) const;
    bool HasAlpha(const std::vector<ArgbPixel>& buffer,
                  const SizeModel& size,
                  int cx_row) const;
    HRESULT ConvertToPARGB32(std::vector<ArgbPixel>& buffer,
                             const std::vector<ArgbPixel>& mask,
                             const SizeModel& size,
                             int cx_row) const;
    std::size_t cache_size() const noexcept { return cache_.size(); }
private:
    std::map<UINT, std::uint32_t> cache_;
};
class ContextMenuExt {
public:
    ContextMenuExt();
    ~ContextMenuExt();
    HRESULT QueryInterface(const Guid& riid, void** ppv);
    ULONG AddRef();
    ULONG Release();
    HRESULT Initialize(const DataObjectModel* data_obj,
                       const Pidl* pidl_folder,
                       const ShellFolderModel* desktop);
    HRESULT QueryContextMenu(MenuModel& menu,
                             UINT index_menu,
                             UINT id_cmd_first,
                             UINT id_cmd_last,
                             UINT u_flags,
                             std::uint32_t fake_icon_handle);
    HRESULT InvokeCommand(UINT_PTR verb_code,
                          ProcessLauncher& launcher,
                          const std::wstring& module_path);
    HRESULT GetCommandString(UINT_PTR id_command,
                             UINT u_flags,
                             std::wstring& out) const;
    HRESULT HandleMenuMsg(UINT u_msg, WPARAM w_param, LPARAM l_param,
                          LRESULT* result);
    HRESULT HandleMenuMsg2(UINT u_msg, WPARAM w_param, LPARAM l_param,
                           LRESULT* result);
    ULONG ref_count() const noexcept { return ref_count_; }
    const std::vector<std::wstring>& file_names() const noexcept {
        return file_names_;
    }
private:
    long ref_count_;
    BitmapUtils utils_;
    std::vector<std::wstring> file_names_;
};
class ClassFactory {
public:
    ClassFactory();
    ~ClassFactory();
    HRESULT QueryInterface(const Guid& riid, void** ppv);
    ULONG AddRef();
    ULONG Release();
    HRESULT CreateInstance(const bool outer_unknown,
                           const Guid& riid,
                           void** ppv);
    HRESULT LockServer(bool lock);
    ULONG ref_count() const noexcept { return ref_count_; }
private:
    long ref_count_;
};
bool DllMain(void* module_handle, unsigned reason);
const void* ModuleHandle() noexcept;
HRESULT DllGetClassObject(const Guid& clsid, const Guid& riid, void** ppv);
HRESULT DllCanUnloadNow();
std::vector<std::pair<std::wstring, std::wstring> >
DllRegisterServer(Registry& registry, const std::wstring& module_file_name);
std::vector<std::wstring> DllUnregisterServer(Registry& registry);
HRESULT SetRegistryKeyAndValue(Registry& registry,
                               const std::wstring& root,
                               const std::wstring& sub_key,
                               const std::wstring& value_name,
                               const std::wstring& data);
HRESULT GetRegistryKeyAndValue(const Registry& registry,
                               const std::wstring& root,
                               const std::wstring& sub_key,
                               const std::wstring& value_name,
                               std::wstring& data,
                               unsigned long buffer_chars);
std::wstring BuildLaunchCommand(const std::wstring& module_path,
                                const std::wstring& selected_file);
std::wstring ReplaceWithVmprotectExe(const std::wstring& module_path);
std::uint16_t VerbHiWord(UINT_PTR verb) noexcept;
std::uint16_t VerbLoWord(UINT_PTR verb) noexcept;
std::wstring Utf8ToWide(const std::string& s);
std::string WideToUtf8(const std::wstring& s);
}
}
