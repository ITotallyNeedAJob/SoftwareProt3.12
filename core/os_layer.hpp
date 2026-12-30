#ifndef VMP312_OS_LAYER_HPP
#define VMP312_OS_LAYER_HPP
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace vmp312 {
namespace os_layer {
constexpr std::uint32_t kImageSize          = 0x05848000u;
constexpr std::uint32_t kRuntimeBase        = 0x007C0000u;
constexpr std::uint32_t kOriginalBase       = 0x00400000u;
constexpr std::uint32_t kLoadDelta          = 0x003C0000u;
constexpr std::uint32_t kRvaLoadResource          = 0x00CCA63Cu;
constexpr std::uint32_t kRvaFindResourceA         = 0x00CCA64Cu;
constexpr std::uint32_t kRvaFindResourceExA       = 0x00CCA65Cu;
constexpr std::uint32_t kRvaFindResourceW         = 0x00CCA66Cu;
constexpr std::uint32_t kRvaFindResourceExW       = 0x00CCA67Cu;
constexpr std::uint32_t kRvaLoadStringA           = 0x00CCA68Cu;
constexpr std::uint32_t kRvaLoadStringW           = 0x00CCA698u;
constexpr std::uint32_t kRvaEnumResourceNamesA    = 0x00CCA6A4u;
constexpr std::uint32_t kRvaEnumResourceNamesW    = 0x00CCA6B8u;
constexpr std::uint32_t kRvaEnumResourceLanguagesA= 0x00CCA6CCu;
constexpr std::uint32_t kRvaEnumResourceLanguagesW= 0x00CCA6E4u;
constexpr std::uint32_t kRvaEnumResourceTypesA    = 0x00CCA6FCu;
constexpr std::uint32_t kRvaEnumResourceTypesW    = 0x00CCA710u;
constexpr std::uint32_t kRvaRtTypes         = 0x00CCA400u;
constexpr std::uint32_t kRvaRtBitmap        = 0x00CCA408u;
constexpr std::uint32_t kRvaRtIcon          = 0x00CCA414u;
constexpr std::uint32_t kRvaRtMenu          = 0x00CCA41Cu;
constexpr std::uint32_t kRvaRtDialog        = 0x00CCA424u;
constexpr std::uint32_t kRvaRtString        = 0x00CCA430u;
constexpr std::uint32_t kRvaRtRcdata        = 0x00CCA460u;
constexpr std::uint32_t kRvaRtVersion       = 0x00CCA49Cu;
constexpr std::uint32_t kRvaRtManifest      = 0x00CCA4F0u;
constexpr std::uint32_t kRvaRtToolbar       = 0x00CCA508u;
constexpr std::uint32_t kRvaNtSetInformationThread       = 0x01D2E580u;
constexpr std::uint32_t kRvaNtQueryInformationThread     = 0x01D2E598u;
constexpr std::uint32_t kRvaNtQuerySystemInformation     = 0x01D2E5B4u;
constexpr std::uint32_t kRvaNtQueryInformationProcess    = 0x01D2E5D0u;
constexpr std::uint32_t kRvaNtClose                      = 0x01D2E5ECu;
constexpr std::uint32_t kRvaNtProtectVirtualMemory       = 0x01D2E5F4u;
constexpr std::uint32_t kRvaNtAllocateVirtualMemory      = 0x01D2E60Cu;
constexpr std::uint32_t kRvaNtFreeVirtualMemory          = 0x01D2E624u;
constexpr std::uint32_t kRvaNtUnmapViewOfSection         = 0x01D2E638u;
constexpr std::uint32_t kRvaNtOpenFile                   = 0x01D2E650u;
constexpr std::uint32_t kRvaNtRaiseHardError             = 0x01D2E65Cu;
constexpr std::uint32_t kRvaNtCreateSection              = 0x01D2E670u;
constexpr std::uint32_t kRvaNtMapViewOfSection           = 0x01D2E680u;
constexpr std::uint32_t kRvaNtQueryVolumeInformationFile = 0x01D2E694u;
constexpr std::uint32_t kRvaNtDeviceIoControlFile        = 0x01D2E6B4u;
constexpr std::uint32_t kRvaNtQueryVirtualMemory         = 0x01D2E6CCu;
constexpr std::uint32_t kRvaGetComputerNameW            = 0x01D2E6E4u;
constexpr std::uint32_t kRvaFlsAlloc          = 0x01D362ECu;
constexpr std::uint32_t kRvaFlsFree           = 0x01D362F8u;
constexpr std::uint32_t kRvaFlsGetValue       = 0x01D36300u;
constexpr std::uint32_t kRvaFlsSetValue       = 0x01D3630Cu;
constexpr std::uint32_t kRvaInitCritSectionEx = 0x01D36318u;
constexpr std::uint32_t kRvaInitOnceExecute   = 0x01D36334u;
constexpr std::uint32_t kRvaCreateEventExW    = 0x01D36348u;
constexpr std::uint32_t kRvaCreateSemaphoreW  = 0x01D36358u;
constexpr std::uint32_t kRvaCreateThreadpoolTimer = 0x01D36380u;
constexpr std::uint32_t kRvaGetTickCount64B   = 0x01D364A4u;
constexpr std::uint32_t kRvaGetSystemTimePrecise = 0x01D364F0u;
constexpr std::uint32_t kRvaGetCurrentPackageId  = 0x01D36490u;
constexpr std::uint32_t kRvaGetTickCount64A   = 0x00B21F90u;
constexpr std::uint32_t kRvaSleep             = 0x00A7A8A0u;
constexpr std::uint32_t kRvaGetSystemTimeAsFileTime = 0x02D44066u;
constexpr std::uint32_t kRvaGetDateFormatEx   = 0x01D3BE58u;
constexpr std::uint32_t kRvaGetTimeFormatEx   = 0x01D3BEACu;
constexpr std::uint32_t kRvaIsDebuggerPresentA= 0x00CC2D5Du;
constexpr std::uint32_t kRvaIsDebuggerPresentB= 0x00CCA540u;
constexpr std::uint32_t kRvaRaiseException    = 0x018CBD81u;
constexpr std::uint32_t kRvaWriteFile         = 0x01C593E2u;
constexpr std::uint32_t kRvaExitProcessA      = 0x0169CC68u;
constexpr std::uint32_t kRvaExitThreadA       = 0x0169CC74u;
constexpr std::uint32_t kRvaDispatch          = 0x044B7A77u;
constexpr std::int32_t kStatusSuccess            = 0x00000000;
constexpr std::int32_t kStatusNotImplemented     = 0xC0000002;
constexpr std::int32_t kStatusInfoLengthMismatch = 0xC0000004;
constexpr std::int32_t kStatusInvalidParameter   = 0xC000000D;
constexpr std::int32_t kStatusAccessDenied       = 0xC0000022;
constexpr std::int32_t kStatusBufferTooSmall     = 0xC0000023;
constexpr std::int32_t kStatusObjectNameNotFound = 0xC0000034;
constexpr std::int32_t kStatusNoMoreEntries      = 0x8000001A;
constexpr std::int32_t kStatusBufferOverflow     = 0x80000005;
struct EvidenceRun {
    const char*         name;
    std::uint32_t       rva;
    std::size_t         size;
    const std::uint8_t* data;
    const char*         note;
};
std::size_t evidence_run_count();
const EvidenceRun* evidence_runs();
extern const std::uint8_t kEvRtTypes[];          extern const std::size_t kEvRtTypesLen;
extern const std::uint8_t kEvSdkResourceNames[]; extern const std::size_t kEvSdkResourceNamesLen;
extern const std::uint8_t kEvResourceApis[];     extern const std::size_t kEvResourceApisLen;
extern const std::uint8_t kEvNtImports[];        extern const std::size_t kEvNtImportsLen;
extern const std::uint8_t kEvKernelImports[];    extern const std::size_t kEvKernelImportsLen;
extern const std::uint8_t kEvTimeImports[];      extern const std::size_t kEvTimeImportsLen;
extern const std::uint8_t kEvHiddenIatName[];    extern const std::size_t kEvHiddenIatNameLen;
extern const std::uint8_t kEvIsDebuggerPresent[];extern const std::size_t kEvIsDebuggerPresentLen;
extern const std::uint8_t kEvGetTickCount64A[];  extern const std::size_t kEvGetTickCount64ALen;
extern const std::uint8_t kEvSleep[];            extern const std::size_t kEvSleepLen;
extern const std::uint8_t kEvWriteFile[];        extern const std::size_t kEvWriteFileLen;
extern const std::uint8_t kEvRaiseException[];   extern const std::size_t kEvRaiseExceptionLen;
extern const std::uint8_t kEvExitProcessA[];     extern const std::size_t kEvExitProcessALen;
extern const std::uint8_t kEvExitThreadA[];      extern const std::size_t kEvExitThreadALen;
extern const std::uint8_t kEvDispatch[];         extern const std::size_t kEvDispatchLen;
bool read_u8(const std::uint8_t* image, std::size_t size,
             std::uint32_t rva, std::uint8_t* out);
bool read_u16(const std::uint8_t* image, std::size_t size,
              std::uint32_t rva, std::uint16_t* out);
bool read_u32(const std::uint8_t* image, std::size_t size,
              std::uint32_t rva, std::uint32_t* out);
bool read_bytes(const std::uint8_t* image, std::size_t size,
                std::uint32_t rva, std::uint8_t* dst, std::size_t n);
bool read_cstring(const std::uint8_t* image, std::size_t size,
                  std::uint32_t rva, std::size_t max_len, std::string* out);
bool verify_evidence(const std::uint8_t* image, std::size_t image_size,
                     std::string* err);
enum class ImportCategory : std::uint8_t {
    Registry, File, Resource, Environment, Process, Time,
    Memory, Import, Integrity, Other
};
struct HiddenImport {
    const char*       api;
    const char*       dll;
    std::uint32_t     rva;
    ImportCategory    category;
    std::uint32_t     ror13_add;
    std::uint32_t     ror13_xor;
    std::uint32_t     rol7_xor;
    std::uint32_t     fnv1a;
    std::uint32_t     djb2;
    const char*       evidence;
    std::vector<std::uint8_t> bytes;
};
extern const HiddenImport kHiddenImports[];
extern const std::size_t kHiddenImportCount;
std::size_t hidden_import_count();
const HiddenImport& hidden_import_at(std::size_t i);
const HiddenImport* find_hidden_import(const char* api);
const HiddenImport* find_hidden_import_by_rva(std::uint32_t rva);
const char* category_name(ImportCategory c);
std::size_t count_by_category(ImportCategory c);
std::uint32_t ror32(std::uint32_t v, unsigned n);
std::uint32_t rol32(std::uint32_t v, unsigned n);
std::uint32_t hash_ror13_add(const char* name);
std::uint32_t hash_ror13_xor(const char* name);
std::uint32_t hash_rol7_xor(const char* name);
std::uint32_t hash_fnv1a(const char* name);
std::uint32_t hash_djb2(const char* name);
bool verify_hidden_import_hashes(const std::uint8_t* image, std::size_t image_size,
                                 std::size_t* checked, std::string* err);
extern const char* const kAbsentNames[];
extern const std::size_t kAbsentNameCount;
std::size_t absent_name_count();
const char* absent_name_at(std::size_t i);
using Handle = std::uint64_t;
using NtStatus = std::int32_t;
constexpr Handle kInvalidHandle = 0u;
constexpr std::uint64_t kFileUseCurrentPosition = 0xFFFFFFFFFFFFFFFEull;
enum class VirtualObjectType : std::uint8_t { File, Section, Map, Key };
const char* virtual_object_type_name(VirtualObjectType t);
struct VirtualObject {
    VirtualObjectType type;
    void*             ref;
    Handle            handle;
    std::uint64_t     file_position;
    std::uint32_t     attributes;
    std::uint32_t     access;
};
class VirtualObjectList {
public:
    VirtualObjectList();
    ~VirtualObjectList();
    VirtualObjectList(const VirtualObjectList&) = delete;
    VirtualObjectList& operator=(const VirtualObjectList&) = delete;
    VirtualObject* Add(VirtualObjectType type, void* ref, Handle handle,
                       std::uint32_t access);
    bool DeleteObject(Handle handle);
    bool DeleteRef(void* ref, Handle handle = 0);
    VirtualObject* GetObject(Handle handle) const;
    VirtualObject* GetFile(Handle handle) const;
    VirtualObject* GetSection(Handle handle) const;
    VirtualObject* GetMap(void* process, void* map) const;
    VirtualObject* GetKey(Handle handle) const;
    VirtualObject* at(std::size_t index) const;
    std::size_t size() const;
    std::uint32_t GetHandleCount(Handle handle) const;
    std::uint32_t GetPointerCount(const void* ref) const;
private:
    void Delete(std::size_t index);
    std::vector<std::unique_ptr<VirtualObject>> v_;
};
class UnicodeString {
public:
    UnicodeString();
    explicit UnicodeString(const wchar_t* s);
    UnicodeString(const wchar_t* s, std::size_t n);
    UnicodeString(const UnicodeString& other);
    UnicodeString& operator=(const UnicodeString& other);
    ~UnicodeString();
    std::size_t size() const;
    const wchar_t* c_str() const;
    UnicodeString& append(const wchar_t* s);
    UnicodeString& append(const wchar_t* s, std::size_t n);
    UnicodeString& operator+(wchar_t c);
    UnicodeString& operator+(const wchar_t* s);
    bool operator==(const wchar_t* s) const;
private:
    wchar_t*      data_;
    std::size_t   size_;
};
class Path {
public:
    explicit Path(const wchar_t* str);
    UnicodeString Combine(const wchar_t* str) const;
    std::size_t parts() const;
private:
    std::vector<UnicodeString> list_;
};
struct NtApi {
    NtStatus (*reg_open)(const wchar_t* path, std::uint32_t access, Handle* out) = nullptr;
    NtStatus (*reg_create)(const wchar_t* path, std::uint32_t access, Handle* out, std::uint32_t* disposition) = nullptr;
    NtStatus (*reg_query_value)(Handle key, const wchar_t* name, std::uint32_t* type,
                                void* data, std::uint32_t* size) = nullptr;
    NtStatus (*reg_set_value)(Handle key, const wchar_t* name, std::uint32_t type,
                              const void* data, std::uint32_t size) = nullptr;
    NtStatus (*reg_delete_value)(Handle key, const wchar_t* name) = nullptr;
    NtStatus (*reg_delete_key)(Handle key) = nullptr;
    NtStatus (*reg_enum_key)(Handle key, std::uint32_t index, wchar_t* name,
                             std::uint32_t cap) = nullptr;
    NtStatus (*reg_enum_value)(Handle key, std::uint32_t index, wchar_t* name,
                               std::uint32_t cap, std::uint32_t* type) = nullptr;
    NtStatus (*file_open)(const wchar_t* path, std::uint32_t access, std::uint32_t disposition,
                          Handle* out) = nullptr;
    NtStatus (*file_read)(Handle file, std::uint64_t offset, void* dst,
                          std::uint32_t n, std::uint32_t* done) = nullptr;
    NtStatus (*file_write)(Handle file, std::uint64_t offset, const void* src,
                           std::uint32_t n, std::uint32_t* done) = nullptr;
    NtStatus (*file_size)(Handle file, std::uint64_t* out) = nullptr;
    NtStatus (*file_query_attributes)(const wchar_t* path, std::uint32_t* out) = nullptr;
    NtStatus (*section_create)(Handle file, std::uint64_t size, Handle* out) = nullptr;
    NtStatus (*section_map)(Handle section, void** base, std::uint64_t* size) = nullptr;
    NtStatus (*section_unmap)(void* base) = nullptr;
    void*    (*res_find)(const wchar_t* type, const wchar_t* name, std::uint16_t lang) = nullptr;
    NtStatus (*res_load)(void* entry, const std::uint8_t** data, std::uint32_t* size) = nullptr;
    NtStatus (*res_string)(std::uint32_t id, wchar_t* buf, std::uint32_t cap) = nullptr;
    NtStatus (*res_enum)(std::uint32_t level, const wchar_t* type, std::uint32_t index,
                         wchar_t* out, std::uint32_t cap) = nullptr;
    NtStatus (*env_get)(const wchar_t* name, wchar_t* out, std::uint32_t cap) = nullptr;
    NtStatus (*env_set)(const wchar_t* name, const wchar_t* value) = nullptr;
    NtStatus (*env_expand)(const wchar_t* src, wchar_t* out, std::uint32_t cap) = nullptr;
    NtStatus (*env_computer_name)(wchar_t* out, std::uint32_t cap) = nullptr;
    Handle   (*proc_current)() = nullptr;
    Handle   (*thread_current)() = nullptr;
    std::uint32_t (*proc_id)() = nullptr;
    std::uint32_t (*thread_id)() = nullptr;
    Handle   (*thread_create)(void (*fn)(void*), void* arg) = nullptr;
    NtStatus (*thread_suspend)(Handle thread) = nullptr;
    NtStatus (*thread_resume)(Handle thread) = nullptr;
    NtStatus (*thread_wait)(Handle thread, std::uint32_t ms) = nullptr;
    void     (*proc_exit)(std::uint32_t code) = nullptr;
    std::uint64_t (*tick64)() = nullptr;
    NtStatus      (*system_time_as_filetime)(std::uint64_t* out) = nullptr;
    NtStatus      (*precise_filetime)(std::uint64_t* out) = nullptr;
    NtStatus      (*qpc)(std::uint64_t* counter, std::uint64_t* freq) = nullptr;
    void          (*sleep)(std::uint32_t ms) = nullptr;
    NtStatus (*virt_protect)(void* addr, std::uint64_t size, std::uint32_t protect,
                             std::uint32_t* old) = nullptr;
    void*    (*get_proc)(const wchar_t* module, const char* api) = nullptr;
    NtStatus (*close)(Handle handle) = nullptr;
};
inline bool nt_success(NtStatus s) { return s >= 0; }
struct RegistryValue {
    std::wstring                 name;
    std::uint32_t                type;
    std::vector<std::uint8_t>    data;
};
class RegistryKey {
public:
    RegistryKey();
    RegistryKey(RegistryKey* owner, const wchar_t* name, bool is_real);
    ~RegistryKey();
    RegistryKey(const RegistryKey&) = delete;
    RegistryKey& operator=(const RegistryKey&) = delete;
    RegistryKey* GetKey(const wchar_t* name) const;
    RegistryKey* AddKey(const wchar_t* name, bool is_real, bool* existed);
    bool DeleteKey(const wchar_t* name);
    const wchar_t* name() const;
    UnicodeString full_name() const;
    void SetValue(const wchar_t* name, std::uint32_t type,
                  const void* data, std::uint32_t size);
    bool DeleteValue(const wchar_t* name);
    const RegistryValue* GetValue(const wchar_t* name) const;
    bool is_real() const;
    void set_is_wow(bool v);
    bool is_wow() const;
    void Touch();
    RegistryKey* owner() const;
    RegistryKey* child(std::size_t i) const;
    std::size_t children() const;
    const RegistryValue* value(std::size_t i) const;
    std::size_t values() const;
    std::uint64_t last_write_time() const;
private:
    RegistryKey* FindChild(const wchar_t* name) const;
    std::wstring      name_;
    RegistryKey*      owner_;
    bool              is_real_;
    bool              is_wow_;
    std::vector<std::unique_ptr<RegistryKey>> keys_;
    std::vector<RegistryValue> values_;
    std::uint64_t     last_write_time_;
};
class RegistryManager {
public:
    RegistryManager(const NtApi& api, VirtualObjectList* objects);
    NtStatus NtOpenKey(const wchar_t* path, std::uint32_t access, Handle* out);
    NtStatus NtCreateKey(const wchar_t* path, std::uint32_t access, Handle* out,
                         std::uint32_t* disposition);
    NtStatus NtQueryValueKey(Handle key, const wchar_t* name, std::uint32_t* type,
                             void* data, std::uint32_t* size);
    NtStatus NtSetValueKey(Handle key, const wchar_t* name, std::uint32_t type,
                           const void* data, std::uint32_t size);
    NtStatus NtDeleteValueKey(Handle key, const wchar_t* name);
    NtStatus NtDeleteKey(Handle key);
    NtStatus NtEnumerateKey(Handle key, std::uint32_t index, wchar_t* out, std::uint32_t cap);
    NtStatus NtEnumerateValueKey(Handle key, std::uint32_t index, wchar_t* out,
                                 std::uint32_t cap, std::uint32_t* type);
    RegistryKey& cache();
    RegistryKey* GetVirtualKey(const wchar_t* path);
    void BeginRegisterServer();
    void EndRegisterServer();
private:
    const NtApi& api_;
    VirtualObjectList* objects_;
    RegistryKey cache_;
    bool append_mode_;
};
struct FileStandardInfo {
    std::uint64_t allocation_size;
    std::uint64_t end_of_file;
    std::uint32_t number_of_links;
    bool          delete_pending;
    bool          directory;
};
class FileManager {
public:
    FileManager(const NtApi& api, VirtualObjectList* objects);
    NtStatus NtOpenFile(const wchar_t* path, std::uint32_t access, Handle* out);
    NtStatus NtCreateFile(const wchar_t* path, std::uint32_t access,
                          std::uint32_t disposition, Handle* out);
    NtStatus NtReadFile(Handle file, std::uint64_t offset, void* dst,
                        std::uint32_t n, std::uint32_t* done);
    NtStatus NtWriteFile(Handle file, std::uint64_t offset, const void* src,
                         std::uint32_t n, std::uint32_t* done);
    NtStatus NtQueryInformationFile(Handle file, FileStandardInfo* out);
    NtStatus NtQueryAttributesFile(const wchar_t* path, std::uint32_t* out);
    NtStatus NtCreateSection(Handle file, std::uint64_t size, Handle* out);
    NtStatus NtMapViewOfSection(Handle section, void** base, std::uint64_t* size);
    NtStatus NtUnmapViewOfSection(void* base);
    bool SetFilePosition(Handle file, std::uint64_t position);
    std::uint64_t FilePosition(Handle file) const;
    bool OpenFiles(RegistryManager& registry);
private:
    const NtApi& api_;
    VirtualObjectList* objects_;
};
struct ResourceDataEntry {
    std::uint32_t offset;
    std::uint32_t size;
    std::uint32_t code_page;
    std::uint32_t reserved;
};
class ResourceManager {
public:
    ResourceManager(const NtApi& api, const std::uint8_t* data,
                    std::uint32_t key, VirtualObjectList* objects);
    void* FindResourceA(const char* type, const char* name, std::uint16_t lang);
    void* FindResourceW(const wchar_t* type, const wchar_t* name, std::uint16_t lang);
    void* FindResourceExW(const wchar_t* type, const wchar_t* name, std::uint16_t lang);
    NtStatus LoadResource(void* entry, const std::uint8_t** data, std::uint32_t* size);
    NtStatus LoadStringW(std::uint32_t id, wchar_t* buf, std::uint32_t cap);
    NtStatus LoadStringA(std::uint32_t id, char* buf, std::uint32_t cap);
    NtStatus EnumResourceTypesW(std::uint32_t index, wchar_t* out, std::uint32_t cap);
    NtStatus EnumResourceNamesW(const wchar_t* type, std::uint32_t index,
                                wchar_t* out, std::uint32_t cap);
    NtStatus EnumResourceLanguagesW(const wchar_t* type, const wchar_t* name,
                                    std::uint32_t index, std::uint16_t* out);
    std::uint16_t DecryptWord(std::uint16_t v) const;
    const std::uint8_t* data() const;
    std::uint32_t key() const;
private:
    std::wstring NarrowToWide(const char* s) const;
    const NtApi& api_;
    const std::uint8_t* data_;
    std::uint32_t key_;
    VirtualObjectList* objects_;
};
class EnvironmentManager {
public:
    explicit EnvironmentManager(const NtApi& api);
    NtStatus GetVariable(const wchar_t* name, wchar_t* out, std::uint32_t cap);
    NtStatus SetVariable(const wchar_t* name, const wchar_t* value);
    NtStatus ExpandStrings(const wchar_t* src, wchar_t* out, std::uint32_t cap);
    NtStatus ComputerName(wchar_t* out, std::uint32_t cap);
    bool IsVirtualised(const wchar_t* name) const;
private:
    const NtApi& api_;
    std::vector<std::wstring> virtualised_;
};
class ProcessManager {
public:
    explicit ProcessManager(const NtApi& api);
    Handle CurrentProcess() const;
    Handle CurrentThread() const;
    std::uint32_t CurrentProcessId() const;
    std::uint32_t CurrentThreadId() const;
    Handle CreateThread(void (*fn)(void*), void* arg);
    NtStatus SuspendThread(Handle thread);
    NtStatus ResumeThread(Handle thread);
    NtStatus WaitThread(Handle thread, std::uint32_t ms);
    void ExitProcess(std::uint32_t code);
private:
    const NtApi& api_;
};
class TimeManager {
public:
    explicit TimeManager(const NtApi& api);
    std::uint64_t Tick64() const;
    std::uint64_t SystemTimeAsFileTime() const;
    std::uint64_t PreciseFileTime() const;
    bool QueryPerformance(std::uint64_t* counter, std::uint64_t* freq) const;
    void Sleep(std::uint32_t ms) const;
    static std::uint64_t FileTimeToUnix(std::uint64_t filetime);
    static std::uint64_t UnixToFileTime(std::uint64_t unix_seconds);
private:
    const NtApi& api_;
};
struct HookedApi {
    void*         api;
    void*         old_handler;
    std::uint32_t crc;
    std::vector<std::uint8_t> original;
    std::vector<std::uint8_t> patch;
    std::vector<std::uint8_t> trampoline;
    std::vector<std::uint8_t> detour;
    bool          active;
};
class HookManager {
public:
    explicit HookManager(const NtApi& api);
    ~HookManager();
    HookManager(const HookManager&) = delete;
    HookManager& operator=(const HookManager&) = delete;
    void* HookAPI(const wchar_t* module, const char* api_name, void* handler,
                  void** previous);
    void* HookAPIForward(const wchar_t* module, const char* api_name, void** previous);
    bool UnhookAPI(void* handler);
    void Begin();
    void End();
    std::size_t count() const;
    const HookedApi* at(std::size_t i) const;
    static std::uint32_t Crc32(const std::uint8_t* data, std::size_t n);
private:
    const NtApi& api_;
    std::vector<HookedApi> hooks_;
    std::vector<Handle> threads_;
    std::uint32_t update_count_;
};
class Core {
public:
    explicit Core(const NtApi& api);
    bool Init(void* instance);
    VirtualObjectList& objects();
    RegistryManager& registry_manager();
    FileManager& file_manager();
    ResourceManager& resource_manager();
    EnvironmentManager& environment_manager();
    ProcessManager& process_manager();
    TimeManager& time_manager();
    HookManager& hook_manager();
    NtStatus NtClose(Handle h);
    NtStatus NtProtectVirtualMemory(void* base, std::uint64_t size,
                                    std::uint32_t protect, std::uint32_t* old);
    void HookAPIs();
    void UnhookAPIs();
    bool initialized() const;
private:
    const NtApi& api_;
    VirtualObjectList objects_;
    RegistryManager registry_;
    FileManager file_;
    ResourceManager resource_;
    EnvironmentManager environment_;
    ProcessManager process_;
    TimeManager time_;
    HookManager hooks_;
    bool initialized_;
    void* instance_;
};
bool selftest();
}
}
#endif
