#include <string>
#include "os_layer.hpp"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <cwchar>
#include <ctime>
#include <fstream>
#include <limits>
namespace vmp311 {
namespace os_layer {
#include "tables.inc"
namespace {
struct RunMeta { const char* name; std::uint32_t rva; const std::uint8_t* data;
                 std::size_t size; const char* note; };
const RunMeta kRuns[] = {
    {"kEvRtTypes", kRvaRtTypes, kEvRtTypes, kEvRtTypesLen, "RT_* type strings"},
    {"kEvSdkResourceNames", 0x00CCA528u, kEvSdkResourceNames, kEvSdkResourceNamesLen,
     "SDK/resource names"},
    {"kEvResourceApis", kRvaLoadResource, kEvResourceApis, kEvResourceApisLen,
     "resource manager API names"},
    {"kEvNtImports", kRvaNtSetInformationThread, kEvNtImports, kEvNtImportsLen,
     "ntdll hidden-import pool"},
    {"kEvKernelImports", kRvaFlsAlloc, kEvKernelImports, kEvKernelImportsLen,
     "kernel32 CRT/thread pool"},
    {"kEvTimeImports", kRvaGetDateFormatEx, kEvTimeImports, kEvTimeImportsLen,
     "date/time hidden-import pool"},
    {"kEvHiddenIatName", kRvaGetSystemTimeAsFileTime, kEvHiddenIatName,
     kEvHiddenIatNameLen, "hidden 13th IAT name"},
    {"kEvIsDebuggerPresent", kRvaIsDebuggerPresentA, kEvIsDebuggerPresent,
     kEvIsDebuggerPresentLen, "IsDebuggerPresent"},
    {"kEvGetTickCount64A", kRvaGetTickCount64A, kEvGetTickCount64A,
     kEvGetTickCount64ALen, "GetTickCount64 copy A"},
    {"kEvSleep", kRvaSleep, kEvSleep, kEvSleepLen, "Sleep"},
    {"kEvWriteFile", kRvaWriteFile, kEvWriteFile, kEvWriteFileLen, "WriteFile"},
    {"kEvRaiseException", kRvaRaiseException, kEvRaiseException,
     kEvRaiseExceptionLen, "__Unwind_RaiseException"},
    {"kEvExitProcessA", kRvaExitProcessA, kEvExitProcessA, kEvExitProcessALen,
     "ExitProcess"},
    {"kEvExitThreadA", kRvaExitThreadA, kEvExitThreadA, kEvExitThreadALen,
     "ExitThread"},
    {"kEvDispatch", kRvaDispatch, kEvDispatch, kEvDispatchLen, "VM dispatcher"},
};
const std::size_t kRunCount = sizeof(kRuns) / sizeof(kRuns[0]);
}
std::size_t evidence_run_count() { return kRunCount; }
const EvidenceRun* evidence_runs() {
    static EvidenceRun out[kRunCount];
    static bool built = false;
    if (!built) {
        for (std::size_t i = 0; i < kRunCount; ++i) {
            out[i].name = kRuns[i].name;
            out[i].rva = kRuns[i].rva;
            out[i].size = kRuns[i].size;
            out[i].data = kRuns[i].data;
            out[i].note = kRuns[i].note;
        }
        built = true;
    }
    return out;
}
bool read_u8(const std::uint8_t* image, std::size_t size,
             std::uint32_t rva, std::uint8_t* out) {
    if (!image || !out || static_cast<std::size_t>(rva) >= size) return false;
    *out = image[rva];
    return true;
}
bool read_u16(const std::uint8_t* image, std::size_t size,
              std::uint32_t rva, std::uint16_t* out) {
    if (!image || !out || static_cast<std::size_t>(rva) + 2u > size) return false;
    *out = static_cast<std::uint16_t>(image[rva]) |
           static_cast<std::uint16_t>(static_cast<std::uint16_t>(image[rva + 1]) << 8);
    return true;
}
bool read_u32(const std::uint8_t* image, std::size_t size,
              std::uint32_t rva, std::uint32_t* out) {
    if (!image || !out || static_cast<std::size_t>(rva) + 4u > size) return false;
    *out = static_cast<std::uint32_t>(image[rva]) |
           (static_cast<std::uint32_t>(image[rva + 1]) << 8) |
           (static_cast<std::uint32_t>(image[rva + 2]) << 16) |
           (static_cast<std::uint32_t>(image[rva + 3]) << 24);
    return true;
}
bool read_bytes(const std::uint8_t* image, std::size_t size,
                std::uint32_t rva, std::uint8_t* dst, std::size_t n) {
    if (!image || !dst || static_cast<std::size_t>(rva) + n > size) return false;
    std::memcpy(dst, image + rva, n);
    return true;
}
bool read_cstring(const std::uint8_t* image, std::size_t size,
                  std::uint32_t rva, std::size_t max_len, std::string* out) {
    if (!image || !out || static_cast<std::size_t>(rva) >= size) return false;
    std::string s;
    for (std::size_t i = 0; i < max_len && static_cast<std::size_t>(rva) + i < size; ++i) {
        const std::uint8_t c = image[static_cast<std::size_t>(rva) + i];
        if (c == 0) { *out = s; return true; }
        s.push_back(static_cast<char>(c));
    }
    return false;
}
bool verify_evidence(const std::uint8_t* image, std::size_t image_size,
                     std::string* err) {
    for (std::size_t i = 0; i < kRunCount; ++i) {
        if (kRuns[i].size == 0 || !kRuns[i].data) {
            if (err) *err = std::string("empty evidence run: ") + kRuns[i].name;
            return false;
        }
        if (static_cast<std::size_t>(kRuns[i].rva) + kRuns[i].size > image_size) {
            if (err) *err = std::string("evidence run past image: ") + kRuns[i].name;
            return false;
        }
        if (image && std::memcmp(image + kRuns[i].rva, kRuns[i].data, kRuns[i].size) != 0) {
            if (err) *err = std::string("byte mismatch: ") + kRuns[i].name;
            return false;
        }
    }
    return true;
}
std::uint32_t ror32(std::uint32_t v, unsigned n) {
    n &= 31u;
    return n == 0u ? v : ((v >> n) | (v << (32u - n)));
}
std::uint32_t rol32(std::uint32_t v, unsigned n) {
    n &= 31u;
    return n == 0u ? v : ((v << n) | (v >> (32u - n)));
}
std::uint32_t hash_ror13_add(const char* name) {
    std::uint32_t h = 0u;
    if (!name) return h;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(name); *p; ++p)
        h = ror32(h, 13u) + static_cast<std::uint32_t>(*p);
    return h;
}
std::uint32_t hash_ror13_xor(const char* name) {
    std::uint32_t h = 0u;
    if (!name) return h;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(name); *p; ++p)
        h = ror32(h, 13u) ^ static_cast<std::uint32_t>(*p);
    return h;
}
std::uint32_t hash_rol7_xor(const char* name) {
    std::uint32_t h = 0u;
    if (!name) return h;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(name); *p; ++p)
        h = rol32(h, 7u) ^ static_cast<std::uint32_t>(*p);
    return h;
}
std::uint32_t hash_fnv1a(const char* name) {
    std::uint32_t h = 0x811C9DC5u;
    if (!name) return h;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(name); *p; ++p)
        h = (h ^ static_cast<std::uint32_t>(*p)) * 0x01000193u;
    return h;
}
std::uint32_t hash_djb2(const char* name) {
    std::uint32_t h = 5381u;
    if (!name) return h;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(name); *p; ++p)
        h = h * 33u + static_cast<std::uint32_t>(*p);
    return h;
}
std::size_t hidden_import_count() { return kHiddenImportCount; }
const HiddenImport& hidden_import_at(std::size_t i) { return kHiddenImports[i]; }
const HiddenImport* find_hidden_import(const char* api) {
    if (!api) return nullptr;
    for (std::size_t i = 0; i < kHiddenImportCount; ++i)
        if (std::strcmp(kHiddenImports[i].api, api) == 0) return &kHiddenImports[i];
    return nullptr;
}
const HiddenImport* find_hidden_import_by_rva(std::uint32_t rva) {
    for (std::size_t i = 0; i < kHiddenImportCount; ++i)
        if (kHiddenImports[i].rva == rva) return &kHiddenImports[i];
    return nullptr;
}
const char* category_name(ImportCategory c) {
    switch (c) {
        case ImportCategory::Registry: return "registry";
        case ImportCategory::File: return "file";
        case ImportCategory::Resource: return "resource";
        case ImportCategory::Environment: return "environment";
        case ImportCategory::Process: return "process";
        case ImportCategory::Time: return "time";
        case ImportCategory::Memory: return "memory";
        case ImportCategory::Import: return "import";
        case ImportCategory::Integrity: return "integrity";
        case ImportCategory::Other: return "other";
    }
    return "unknown";
}
std::size_t count_by_category(ImportCategory c) {
    std::size_t n = 0;
    for (std::size_t i = 0; i < kHiddenImportCount; ++i)
        if (kHiddenImports[i].category == c) ++n;
    return n;
}
bool verify_hidden_import_hashes(const std::uint8_t* image, std::size_t image_size,
                                 std::size_t* checked, std::string* err) {
    std::size_t n = 0;
    for (std::size_t i = 0; i < kHiddenImportCount; ++i) {
        const HiddenImport& h = kHiddenImports[i];
        if (hash_ror13_add(h.api) != h.ror13_add ||
            hash_ror13_xor(h.api) != h.ror13_xor ||
            hash_rol7_xor(h.api) != h.rol7_xor ||
            hash_fnv1a(h.api) != h.fnv1a ||
            hash_djb2(h.api) != h.djb2) {
            if (err) *err = std::string("hash mismatch for ") + h.api;
            return false;
        }
        if (h.bytes.size() != std::strlen(h.api) + 1u) {
            if (err) *err = std::string("byte length mismatch for ") + h.api;
            return false;
        }
        if (std::memcmp(h.bytes.data(), h.api, h.bytes.size() - 1u) != 0 ||
            h.bytes.back() != 0) {
            if (err) *err = std::string("byte content mismatch for ") + h.api;
            return false;
        }
        if (image) {
            if (static_cast<std::size_t>(h.rva) + h.bytes.size() > image_size ||
                std::memcmp(image + h.rva, h.bytes.data(), h.bytes.size()) != 0) {
                if (err) *err = std::string("image byte mismatch for ") + h.api;
                return false;
            }
        }
        ++n;
    }
    if (checked) *checked = n;
    return true;
}
const char* const kAbsentNames[] = {
    "RegOpenKeyExA", "RegOpenKeyExW", "RegCloseKey", "RegQueryValueExA",
    "RegQueryValueExW", "RegCreateKeyExW", "RegSetValueExW", "RegEnumKeyExW",
    "RegGetValueW", "CreateFileA", "CreateFileW", "ReadFile", "CloseHandle",
    "FindFirstFileW", "DeleteFileW", "GetEnvironmentVariableA",
    "GetEnvironmentVariableW", "SetEnvironmentVariableW", "ExpandEnvironmentStringsW",
    "GetSystemDirectoryW", "GetWindowsDirectoryW", "GetCurrentProcess",
    "GetCurrentThread", "CreateProcessW", "OpenProcess", "LoadLibraryW",
    "GetProcAddress", "CreateThread", "SuspendThread", "ResumeThread",
    "GetThreadContext", "SetThreadContext", "VirtualAlloc", "VirtualProtect",
    "HeapAlloc", "QueryPerformanceCounter", "QueryPerformanceFrequency",
    "GetLocalTime",
};
const std::size_t kAbsentNameCount = sizeof(kAbsentNames) / sizeof(kAbsentNames[0]);
std::size_t absent_name_count() { return kAbsentNameCount; }
const char* absent_name_at(std::size_t i) { return kAbsentNames[i]; }
const char* virtual_object_type_name(VirtualObjectType t) {
    switch (t) {
        case VirtualObjectType::File: return "OBJECT_FILE";
        case VirtualObjectType::Section: return "OBJECT_SECTION";
        case VirtualObjectType::Map: return "OBJECT_MAP";
        case VirtualObjectType::Key: return "OBJECT_KEY";
    }
    return "OBJECT_UNKNOWN";
}
VirtualObjectList::VirtualObjectList() = default;
VirtualObjectList::~VirtualObjectList() = default;
VirtualObject* VirtualObjectList::Add(VirtualObjectType type, void* ref, Handle handle,
                                      std::uint32_t access) {
    if (handle != 0) {
        VirtualObject* existing = GetObject(handle);
        if (existing) {
            existing->type = type;
            existing->ref = ref;
            existing->access = access;
            return existing;
        }
    }
    auto obj = std::unique_ptr<VirtualObject>(new VirtualObject);
    obj->type = type;
    obj->ref = ref;
    obj->handle = handle;
    obj->file_position = 0;
    obj->attributes = 0;
    obj->access = access;
    VirtualObject* p = obj.get();
    v_.push_back(std::move(obj));
    return p;
}
void VirtualObjectList::Delete(std::size_t index) {
    if (index < v_.size()) v_.erase(v_.begin() + static_cast<std::ptrdiff_t>(index));
}
bool VirtualObjectList::DeleteObject(Handle handle) {
    for (std::size_t i = 0; i < v_.size(); ++i)
        if (v_[i]->handle == handle) { Delete(i); return true; }
    return false;
}
bool VirtualObjectList::DeleteRef(void* ref, Handle handle) {
    for (std::size_t i = 0; i < v_.size(); ++i)
        if (v_[i]->ref == ref && (handle == 0 || v_[i]->handle == handle)) {
            Delete(i); return true;
        }
    return false;
}
VirtualObject* VirtualObjectList::GetObject(Handle handle) const {
    for (const auto& o : v_) if (o->handle == handle) return o.get();
    return nullptr;
}
VirtualObject* VirtualObjectList::GetFile(Handle handle) const {
    VirtualObject* o = GetObject(handle);
    return (o && o->type == VirtualObjectType::File) ? o : nullptr;
}
VirtualObject* VirtualObjectList::GetSection(Handle handle) const {
    VirtualObject* o = GetObject(handle);
    return (o && o->type == VirtualObjectType::Section) ? o : nullptr;
}
VirtualObject* VirtualObjectList::GetMap(void* process, void* map) const {
    (void)process;
    for (const auto& o : v_)
        if (o->type == VirtualObjectType::Map && o->ref == map) return o.get();
    return nullptr;
}
VirtualObject* VirtualObjectList::GetKey(Handle handle) const {
    VirtualObject* o = GetObject(handle);
    return (o && o->type == VirtualObjectType::Key) ? o : nullptr;
}
VirtualObject* VirtualObjectList::at(std::size_t index) const {
    return index < v_.size() ? v_[index].get() : nullptr;
}
std::size_t VirtualObjectList::size() const { return v_.size(); }
std::uint32_t VirtualObjectList::GetHandleCount(Handle handle) const {
    std::uint32_t n = 0;
    for (const auto& o : v_) if (o->handle == handle) ++n;
    return n;
}
std::uint32_t VirtualObjectList::GetPointerCount(const void* ref) const {
    std::uint32_t n = 0;
    for (const auto& o : v_) if (o->ref == ref) ++n;
    return n;
}
UnicodeString::UnicodeString() : data_(nullptr), size_(0) {
    data_ = new wchar_t[1]; data_[0] = 0;
}
UnicodeString::UnicodeString(const wchar_t* s) : data_(nullptr), size_(0) {
    if (s) { while (s[size_]) ++size_; }
    data_ = new wchar_t[size_ + 1];
    if (s) std::memcpy(data_, s, size_ * sizeof(wchar_t));
    data_[size_] = 0;
}
UnicodeString::UnicodeString(const wchar_t* s, std::size_t n) : data_(nullptr), size_(n) {
    data_ = new wchar_t[n + 1];
    if (s && n) std::memcpy(data_, s, n * sizeof(wchar_t));
    data_[n] = 0;
}
UnicodeString::UnicodeString(const UnicodeString& other) : data_(nullptr), size_(other.size_) {
    data_ = new wchar_t[size_ + 1];
    std::memcpy(data_, other.data_, size_ * sizeof(wchar_t));
    data_[size_] = 0;
}
UnicodeString& UnicodeString::operator=(const UnicodeString& other) {
    if (this != &other) {
        wchar_t* nd = new wchar_t[other.size_ + 1];
        std::memcpy(nd, other.data_, other.size_ * sizeof(wchar_t));
        nd[other.size_] = 0;
        delete[] data_;
        data_ = nd;
        size_ = other.size_;
    }
    return *this;
}
UnicodeString::~UnicodeString() { delete[] data_; }
std::size_t UnicodeString::size() const { return size_; }
const wchar_t* UnicodeString::c_str() const { return data_; }
UnicodeString& UnicodeString::append(const wchar_t* s) {
    return s ? append(s, std::wcslen(s)) : *this;
}
UnicodeString& UnicodeString::append(const wchar_t* s, std::size_t n) {
    if (!s || n == 0) return *this;
    wchar_t* nd = new wchar_t[size_ + n + 1];
    if (size_) std::memcpy(nd, data_, size_ * sizeof(wchar_t));
    std::memcpy(nd + size_, s, n * sizeof(wchar_t));
    nd[size_ + n] = 0;
    delete[] data_;
    data_ = nd;
    size_ += n;
    return *this;
}
UnicodeString& UnicodeString::operator+(wchar_t c) { return append(&c, 1); }
UnicodeString& UnicodeString::operator+(const wchar_t* s) { return append(s); }
bool UnicodeString::operator==(const wchar_t* s) const {
    return s ? std::wcscmp(data_, s) == 0 : size_ == 0;
}
Path::Path(const wchar_t* str) {
    if (!str) return;
    const wchar_t* last = str;
    const wchar_t* cur = str;
    while (*cur) {
        if (*cur == L'\\') {
            if (cur > last) list_.push_back(UnicodeString(last, static_cast<std::size_t>(cur - last)));
            last = cur + 1;
        }
        ++cur;
    }
    if (cur > last) list_.push_back(UnicodeString(last, static_cast<std::size_t>(cur - last)));
}
UnicodeString Path::Combine(const wchar_t* str) const {
    std::vector<const UnicodeString*> folders;
    for (const auto& f : list_) folders.push_back(&f);
    Path p(str);
    for (const auto& f : p.list_) {
        if (f == L".") continue;
        if (f == L"..") { if (!folders.empty()) folders.pop_back(); }
        else folders.push_back(&f);
    }
    UnicodeString res;
    for (std::size_t i = 0; i < folders.size(); ++i) {
        if (i > 0) res.append(L"\\", 1);
        res.append(folders[i]->c_str());
    }
    return res;
}
std::size_t Path::parts() const { return list_.size(); }
RegistryKey::RegistryKey() : name_(), owner_(nullptr), is_real_(true), is_wow_(false),
                             last_write_time_(0) {}
RegistryKey::RegistryKey(RegistryKey* owner, const wchar_t* name, bool is_real)
    : name_(name ? name : L""), owner_(owner), is_real_(is_real), is_wow_(false),
      last_write_time_(0) {}
RegistryKey::~RegistryKey() = default;
RegistryKey* RegistryKey::FindChild(const wchar_t* name) const {
    if (!name) return nullptr;
    for (const auto& c : keys_) if (c->name_ == name) return c.get();
    return nullptr;
}
RegistryKey* RegistryKey::GetKey(const wchar_t* name) const { return FindChild(name); }
RegistryKey* RegistryKey::AddKey(const wchar_t* name, bool is_real, bool* existed) {
    if (!name || !*name) return nullptr;
    RegistryKey* cur = this;
    const wchar_t* p = name;
    while (*p) {
        const wchar_t* start = p;
        while (*p && *p != L'\\') ++p;
        const std::wstring part(start, static_cast<std::size_t>(p - start));
        if (part.empty()) { if (*p) ++p; continue; }
        RegistryKey* next = cur->FindChild(part.c_str());
        if (!next) {
            cur->keys_.push_back(std::unique_ptr<RegistryKey>(
                new RegistryKey(cur, part.c_str(), is_real)));
            next = cur->keys_.back().get();
            if (existed) *existed = false;
        } else if (existed) {
            *existed = true;
        }
        cur = next;
        if (*p == L'\\') ++p;
    }
    cur->last_write_time_ = static_cast<std::uint64_t>(time(nullptr));
    return cur;
}
bool RegistryKey::DeleteKey(const wchar_t* name) {
    if (!name) return false;
    for (std::size_t i = 0; i < keys_.size(); ++i) {
        if (keys_[i]->name_ == name) {
            keys_.erase(keys_.begin() + static_cast<std::ptrdiff_t>(i));
            last_write_time_ = static_cast<std::uint64_t>(std::time(nullptr));
            return true;
        }
    }
    return false;
}
const wchar_t* RegistryKey::name() const { return name_.c_str(); }
UnicodeString RegistryKey::full_name() const {
    std::vector<const RegistryKey*> chain;
    const RegistryKey* cur = this;
    while (cur && cur->owner_) { chain.push_back(cur); cur = cur->owner_; }
    UnicodeString res;
    for (std::size_t i = chain.size(); i > 0; --i) {
        if (res.size()) res.append(L"\\", 1);
        res.append(chain[i - 1]->name_.c_str());
    }
    return res;
}
void RegistryKey::SetValue(const wchar_t* name, std::uint32_t type,
                           const void* data, std::uint32_t size) {
    if (!name) return;
    const std::size_t n = std::wcslen(name);
    const std::uint8_t* b = static_cast<const std::uint8_t*>(data);
    std::vector<std::uint8_t> payload;
    if (b && size) payload.assign(b, b + size);
    for (auto& v : values_) {
        if (v.name.size() == n && std::wcscmp(v.name.c_str(), name) == 0) {
            v.type = type; v.data = payload;
            last_write_time_ = static_cast<std::uint64_t>(std::time(nullptr));
            return;
        }
    }
    RegistryValue rv; rv.name = name; rv.type = type; rv.data = payload;
    values_.push_back(std::move(rv));
    last_write_time_ = static_cast<std::uint64_t>(std::time(nullptr));
}
bool RegistryKey::DeleteValue(const wchar_t* name) {
    if (!name) return false;
    for (std::size_t i = 0; i < values_.size(); ++i) {
        if (values_[i].name == name) {
            values_.erase(values_.begin() + static_cast<std::ptrdiff_t>(i));
            last_write_time_ = static_cast<std::uint64_t>(std::time(nullptr));
            return true;
        }
    }
    return false;
}
const RegistryValue* RegistryKey::GetValue(const wchar_t* name) const {
    if (!name) return nullptr;
    for (const auto& v : values_)
        if (v.name == name) return &v;
    return nullptr;
}
bool RegistryKey::is_real() const { return is_real_; }
void RegistryKey::set_is_wow(bool v) { is_wow_ = v; }
bool RegistryKey::is_wow() const { return is_wow_; }
void RegistryKey::Touch() { last_write_time_ = static_cast<std::uint64_t>(std::time(nullptr)); }
RegistryKey* RegistryKey::owner() const { return owner_; }
RegistryKey* RegistryKey::child(std::size_t i) const {
    return i < keys_.size() ? keys_[i].get() : nullptr;
}
std::size_t RegistryKey::children() const { return keys_.size(); }
const RegistryValue* RegistryKey::value(std::size_t i) const {
    return i < values_.size() ? &values_[i] : nullptr;
}
std::size_t RegistryKey::values() const { return values_.size(); }
std::uint64_t RegistryKey::last_write_time() const { return last_write_time_; }
RegistryManager::RegistryManager(const NtApi& api, VirtualObjectList* objects)
    : api_(api), objects_(objects), cache_(), append_mode_(false) {}
NtStatus RegistryManager::NtOpenKey(const wchar_t* path, std::uint32_t access, Handle* out) {
    if (!path || !out || !api_.reg_open) return kStatusNotImplemented;
    *out = kInvalidHandle;
    const NtStatus st = api_.reg_open(path, access, out);
    if (nt_success(st) && objects_ && *out != kInvalidHandle)
        objects_->Add(VirtualObjectType::Key, const_cast<wchar_t*>(path), *out, access);
    return st;
}
NtStatus RegistryManager::NtCreateKey(const wchar_t* path, std::uint32_t access,
                                      Handle* out, std::uint32_t* disposition) {
    if (!path || !out || !api_.reg_create) return kStatusNotImplemented;
    *out = kInvalidHandle;
    std::uint32_t disp = 0;
    const NtStatus st = api_.reg_create(path, access, out, &disp);
    if (disposition) *disposition = disp;
    if (nt_success(st) && objects_ && *out != kInvalidHandle)
        objects_->Add(VirtualObjectType::Key, const_cast<wchar_t*>(path), *out, access);
    if (!nt_success(st) || !path) return st;
    bool existed = false;
    cache_.AddKey(path, true, &existed);
    if (disposition) *disposition = existed ? 1u : 2u;
    return st;
}
NtStatus RegistryManager::NtQueryValueKey(Handle key, const wchar_t* name,
                                          std::uint32_t* type, void* data,
                                          std::uint32_t* size) {
    if (!name || !size || !api_.reg_query_value) return kStatusNotImplemented;
    if (objects_) {
        VirtualObject* o = objects_->GetKey(key);
        if (o && o->ref) {
            const RegistryKey* vk = cache_.GetKey(static_cast<const wchar_t*>(o->ref));
            if (vk) {
                const RegistryValue* v = vk->GetValue(name);
                if (!v) return kStatusObjectNameNotFound;
                if (type) *type = v->type;
                if (!data || *size < v->data.size()) {
                    *size = static_cast<std::uint32_t>(v->data.size());
                    return kStatusBufferTooSmall;
                }
                std::memcpy(data, v->data.data(), v->data.size());
                *size = static_cast<std::uint32_t>(v->data.size());
                return kStatusSuccess;
            }
        }
    }
    return api_.reg_query_value(key, name, type, data, size);
}
NtStatus RegistryManager::NtSetValueKey(Handle key, const wchar_t* name,
                                        std::uint32_t type, const void* data,
                                        std::uint32_t size) {
    if (!name || !api_.reg_set_value) return kStatusNotImplemented;
    if (objects_) {
        VirtualObject* o = objects_->GetKey(key);
        if (o && o->ref) {
            RegistryKey* vk = cache_.GetKey(static_cast<const wchar_t*>(o->ref));
            if (vk) {
                vk->SetValue(name, type, data, size);
                if (append_mode_) vk->Touch();
                return kStatusSuccess;
            }
        }
    }
    return api_.reg_set_value(key, name, type, data, size);
}
NtStatus RegistryManager::NtDeleteValueKey(Handle key, const wchar_t* name) {
    if (!name) return kStatusInvalidParameter;
    if (objects_) {
        VirtualObject* o = objects_->GetKey(key);
        if (o && o->ref) {
            RegistryKey* vk = cache_.GetKey(static_cast<const wchar_t*>(o->ref));
            if (vk) return vk->DeleteValue(name) ? kStatusSuccess : kStatusObjectNameNotFound;
        }
    }
    return api_.reg_delete_value ? api_.reg_delete_value(key, name) : kStatusNotImplemented;
}
NtStatus RegistryManager::NtDeleteKey(Handle key) {
    if (objects_) {
        VirtualObject* o = objects_->GetKey(key);
        if (o && o->ref) cache_.DeleteKey(static_cast<const wchar_t*>(o->ref));
    }
    const NtStatus st = api_.reg_delete_key ? api_.reg_delete_key(key) : kStatusSuccess;
    if (objects_) objects_->DeleteObject(key);
    return st;
}
NtStatus RegistryManager::NtEnumerateKey(Handle key, std::uint32_t index,
                                         wchar_t* out, std::uint32_t cap) {
    if (!out || cap == 0) return kStatusInvalidParameter;
    if (objects_) {
        VirtualObject* o = objects_->GetKey(key);
        if (o && o->ref) {
            const RegistryKey* vk = cache_.GetKey(static_cast<const wchar_t*>(o->ref));
            if (vk) {
                if (index >= vk->children()) return kStatusNoMoreEntries;
                const wchar_t* n = vk->child(index)->name();
                const std::size_t nlen = std::wcslen(n);
                if (nlen + 1 > cap) return kStatusBufferTooSmall;
                std::memcpy(out, n, (nlen + 1) * sizeof(wchar_t));
                return kStatusSuccess;
            }
        }
    }
    return api_.reg_enum_key ? api_.reg_enum_key(key, index, out, cap) : kStatusNotImplemented;
}
NtStatus RegistryManager::NtEnumerateValueKey(Handle key, std::uint32_t index,
                                              wchar_t* out, std::uint32_t cap,
                                              std::uint32_t* type) {
    if (!out || cap == 0) return kStatusInvalidParameter;
    if (objects_) {
        VirtualObject* o = objects_->GetKey(key);
        if (o && o->ref) {
            const RegistryKey* vk = cache_.GetKey(static_cast<const wchar_t*>(o->ref));
            if (vk) {
                if (index >= vk->values()) return kStatusNoMoreEntries;
                const RegistryValue& v = *vk->value(index);
                if (v.name.size() + 1 > cap) return kStatusBufferTooSmall;
                std::memcpy(out, v.name.c_str(), (v.name.size() + 1) * sizeof(wchar_t));
                if (type) *type = v.type;
                return kStatusSuccess;
            }
        }
    }
    return api_.reg_enum_value ? api_.reg_enum_value(key, index, out, cap, type)
                               : kStatusNotImplemented;
}
RegistryKey& RegistryManager::cache() { return cache_; }
RegistryKey* RegistryManager::GetVirtualKey(const wchar_t* path) {
    return path ? cache_.GetKey(path) : nullptr;
}
void RegistryManager::BeginRegisterServer() { append_mode_ = true; }
void RegistryManager::EndRegisterServer() { append_mode_ = false; }
FileManager::FileManager(const NtApi& api, VirtualObjectList* objects)
    : api_(api), objects_(objects) {}
NtStatus FileManager::NtOpenFile(const wchar_t* path, std::uint32_t access, Handle* out) {
    if (!path || !out || !api_.file_open) return kStatusNotImplemented;
    *out = kInvalidHandle;
    const NtStatus st = api_.file_open(path, access, 1u, out);
    if (nt_success(st) && objects_ && *out != kInvalidHandle)
        objects_->Add(VirtualObjectType::File, const_cast<wchar_t*>(path), *out, access);
    return st;
}
NtStatus FileManager::NtCreateFile(const wchar_t* path, std::uint32_t access,
                                   std::uint32_t disposition, Handle* out) {
    if (!path || !out || !api_.file_open || disposition > 5u) return kStatusInvalidParameter;
    *out = kInvalidHandle;
    const NtStatus st = api_.file_open(path, access, disposition, out);
    if (nt_success(st) && objects_ && *out != kInvalidHandle)
        objects_->Add(VirtualObjectType::File, const_cast<wchar_t*>(path), *out, access);
    return st;
}
NtStatus FileManager::NtReadFile(Handle file, std::uint64_t offset, void* dst,
                                 std::uint32_t n, std::uint32_t* done) {
    if (!dst || !api_.file_read) return kStatusNotImplemented;
    VirtualObject* o = objects_ ? objects_->GetFile(file) : nullptr;
    const std::uint64_t pos = (offset == kFileUseCurrentPosition && o) ? o->file_position : offset;
    std::uint32_t got = 0;
    const NtStatus st = api_.file_read(file, pos, dst, n, &got);
    if (done) *done = got;
    if (o && nt_success(st)) o->file_position = pos + got;
    return st;
}
NtStatus FileManager::NtWriteFile(Handle file, std::uint64_t offset, const void* src,
                                  std::uint32_t n, std::uint32_t* done) {
    if (!src || !api_.file_write) return kStatusNotImplemented;
    VirtualObject* o = objects_ ? objects_->GetFile(file) : nullptr;
    const std::uint64_t pos = (offset == kFileUseCurrentPosition && o) ? o->file_position : offset;
    std::uint32_t put = 0;
    const NtStatus st = api_.file_write(file, pos, src, n, &put);
    if (done) *done = put;
    if (o && nt_success(st)) o->file_position = pos + put;
    return st;
}
NtStatus FileManager::NtQueryInformationFile(Handle file, FileStandardInfo* out) {
    if (!out || !api_.file_size) return kStatusNotImplemented;
    std::uint64_t size = 0;
    const NtStatus st = api_.file_size(file, &size);
    if (nt_success(st)) {
        out->end_of_file = size;
        out->allocation_size = (size + 0x1FFu) & ~std::uint64_t(0x1FFu);
        out->number_of_links = 1;
        out->delete_pending = false;
        out->directory = false;
    }
    return st;
}
NtStatus FileManager::NtQueryAttributesFile(const wchar_t* path, std::uint32_t* out) {
    if (!path || !out || !api_.file_query_attributes) return kStatusNotImplemented;
    return api_.file_query_attributes(path, out);
}
NtStatus FileManager::NtCreateSection(Handle file, std::uint64_t size, Handle* out) {
    if (!out || !api_.section_create) return kStatusNotImplemented;
    *out = kInvalidHandle;
    const NtStatus st = api_.section_create(file, size, out);
    if (nt_success(st) && objects_ && *out != kInvalidHandle)
        objects_->Add(VirtualObjectType::Section, nullptr, *out, 0);
    return st;
}
NtStatus FileManager::NtMapViewOfSection(Handle section, void** base, std::uint64_t* size) {
    if (!base || !api_.section_map) return kStatusNotImplemented;
    *base = nullptr;
    const NtStatus st = api_.section_map(section, base, size);
    if (nt_success(st) && objects_ && *base)
        objects_->Add(VirtualObjectType::Map, *base, section, 0);
    return st;
}
NtStatus FileManager::NtUnmapViewOfSection(void* base) {
    if (!base) return kStatusInvalidParameter;
    const NtStatus st = api_.section_unmap ? api_.section_unmap(base) : kStatusSuccess;
    if (objects_) objects_->DeleteRef(base);
    return st;
}
bool FileManager::SetFilePosition(Handle file, std::uint64_t position) {
    VirtualObject* o = objects_ ? objects_->GetFile(file) : nullptr;
    if (!o) return false;
    o->file_position = position;
    return true;
}
std::uint64_t FileManager::FilePosition(Handle file) const {
    VirtualObject* o = objects_ ? objects_->GetFile(file) : nullptr;
    return o ? o->file_position : 0;
}
bool FileManager::OpenFiles(RegistryManager& registry) {
    bool any = false;
    RegistryKey& root = registry.cache();
    for (std::size_t i = 0; i < root.children(); ++i) {
        RegistryKey* k = root.child(i);
        const RegistryValue* v = k->GetValue(L"File");
        if (!v || v->data.empty()) continue;
        Handle h = kInvalidHandle;
        if (nt_success(NtCreateFile(k->name(), 0x80000000u, 1u, &h))) any = true;
    }
    return any;
}
ResourceManager::ResourceManager(const NtApi& api, const std::uint8_t* data,
                                 std::uint32_t key, VirtualObjectList* objects)
    : api_(api), data_(data), key_(key), objects_(objects) {}
std::wstring ResourceManager::NarrowToWide(const char* s) const {
    std::wstring out;
    if (!s) return out;
    while (*s) out.push_back(static_cast<wchar_t>(static_cast<unsigned char>(*s++)));
    return out;
}
std::uint16_t ResourceManager::DecryptWord(std::uint16_t v) const {
    const std::uint16_t k = static_cast<std::uint16_t>(key_ ^ (key_ >> 16));
    return static_cast<std::uint16_t>(rol32(v, 5u) ^ k);
}
const std::uint8_t* ResourceManager::data() const { return data_; }
std::uint32_t ResourceManager::key() const { return key_; }
void* ResourceManager::FindResourceA(const char* type, const char* name, std::uint16_t lang) {
    if (!api_.res_find) return nullptr;
    const std::wstring wt = NarrowToWide(type);
    const std::wstring wn = NarrowToWide(name);
    void* e = api_.res_find(wt.c_str(), wn.c_str(), lang);
    if (e && objects_) objects_->Add(VirtualObjectType::Map, e, 0, 0);
    return e;
}
void* ResourceManager::FindResourceW(const wchar_t* type, const wchar_t* name,
                                     std::uint16_t lang) {
    if (!api_.res_find) return nullptr;
    void* e = api_.res_find(type, name, lang);
    if (e && objects_) objects_->Add(VirtualObjectType::Map, e, 0, 0);
    return e;
}
void* ResourceManager::FindResourceExW(const wchar_t* type, const wchar_t* name,
                                       std::uint16_t lang) {
    return FindResourceW(type, name, lang);
}
NtStatus ResourceManager::LoadResource(void* entry, const std::uint8_t** data,
                                       std::uint32_t* size) {
    if (!entry || !data || !size || !api_.res_load) return kStatusInvalidParameter;
    *data = nullptr; *size = 0;
    const NtStatus st = api_.res_load(entry, data, size);
    if (nt_success(st) && objects_)
        objects_->Add(VirtualObjectType::Section, const_cast<void*>(static_cast<const void*>(*data)), 0, 0);
    return st;
}
NtStatus ResourceManager::LoadStringW(std::uint32_t id, wchar_t* buf, std::uint32_t cap) {
    if (!buf || cap == 0 || !api_.res_string) return kStatusInvalidParameter;
    return api_.res_string(id, buf, cap);
}
NtStatus ResourceManager::LoadStringA(std::uint32_t id, char* buf, std::uint32_t cap) {
    if (!buf || cap == 0 || !api_.res_string) return kStatusInvalidParameter;
    std::vector<wchar_t> wide(cap);
    const NtStatus st = api_.res_string(id, wide.data(), static_cast<std::uint32_t>(wide.size()));
    if (!nt_success(st)) return st;
    std::size_t i = 0;
    for (; i + 1 < wide.size() && wide[i] != 0 && i + 1 < cap; ++i)
        buf[i] = static_cast<char>(wide[i] & 0xFFu);
    buf[i] = 0;
    return st;
}
NtStatus ResourceManager::EnumResourceTypesW(std::uint32_t index, wchar_t* out,
                                             std::uint32_t cap) {
    if (!out || cap == 0 || !api_.res_enum) return kStatusInvalidParameter;
    return api_.res_enum(0u, nullptr, index, out, cap);
}
NtStatus ResourceManager::EnumResourceNamesW(const wchar_t* type, std::uint32_t index,
                                             wchar_t* out, std::uint32_t cap) {
    if (!type || !out || cap == 0 || !api_.res_enum) return kStatusInvalidParameter;
    return api_.res_enum(1u, type, index, out, cap);
}
NtStatus ResourceManager::EnumResourceLanguagesW(const wchar_t* type, const wchar_t* name,
                                                 std::uint32_t index, std::uint16_t* out) {
    if (!type || !name || !out || !api_.res_enum) return kStatusInvalidParameter;
    wchar_t buf[64] = {0};
    const NtStatus st = api_.res_enum(2u, type, index, buf, 64u);
    if (!nt_success(st)) return st;
    (void)name;
    *out = static_cast<std::uint16_t>(buf[0]);
    return st;
}
EnvironmentManager::EnvironmentManager(const NtApi& api) : api_(api) {}
NtStatus EnvironmentManager::GetVariable(const wchar_t* name, wchar_t* out,
                                         std::uint32_t cap) {
    if (!name || !out || cap == 0) return kStatusInvalidParameter;
    for (const auto& v : virtualised_) {
        const std::wstring n(name);
        if (v.size() > n.size() && v.compare(0, n.size(), n) == 0 &&
            v[n.size()] == L'=') {
            const std::wstring value = v.substr(n.size() + 1);
            if (value.size() + 1 > cap) return kStatusBufferTooSmall;
            std::memcpy(out, value.c_str(), (value.size() + 1) * sizeof(wchar_t));
            return kStatusSuccess;
        }
    }
    return api_.env_get ? api_.env_get(name, out, cap) : kStatusNotImplemented;
}
NtStatus EnvironmentManager::SetVariable(const wchar_t* name, const wchar_t* value) {
    if (!name || !value) return kStatusInvalidParameter;
    const std::wstring entry = std::wstring(name) + L"=" + value;
    for (auto& v : virtualised_) {
        const std::wstring prefix = std::wstring(name) + L"=";
        if (v.size() >= prefix.size() && v.compare(0, prefix.size(), prefix) == 0) {
            v = entry;
            return kStatusSuccess;
        }
    }
    virtualised_.push_back(entry);
    return api_.env_set ? api_.env_set(name, value) : kStatusSuccess;
}
NtStatus EnvironmentManager::ExpandStrings(const wchar_t* src, wchar_t* out,
                                           std::uint32_t cap) {
    if (!src || !out || cap == 0) return kStatusInvalidParameter;
    const std::wstring s(src);
    std::wstring r;
    std::size_t i = 0;
    while (i < s.size()) {
        const std::size_t open = s.find(L'%', i);
        if (open == std::wstring::npos) { r.append(s, i, std::wstring::npos); break; }
        r.append(s, i, open - i);
        const std::size_t close = s.find(L'%', open + 1);
        if (close == std::wstring::npos) { r.push_back(L'%'); i = open + 1; continue; }
        const std::wstring var = s.substr(open + 1, close - open - 1);
        bool done = false;
        for (const auto& v : virtualised_) {
            const std::wstring prefix = var + L"=";
            if (v.size() >= prefix.size() && v.compare(0, prefix.size(), prefix) == 0) {
                r.append(v, prefix.size(), std::wstring::npos);
                done = true; break;
            }
        }
        if (!done) r.append(s, open, close - open + 1);
        i = close + 1;
    }
    if (!api_.env_expand) {
        if (r.size() + 1 > cap) return kStatusBufferTooSmall;
        std::memcpy(out, r.c_str(), (r.size() + 1) * sizeof(wchar_t));
        return kStatusSuccess;
    }
    wchar_t tmp[1024] = {0};
    const NtStatus st = api_.env_expand(src, tmp, 1024u);
    if (!nt_success(st)) return st;
    if (std::wcslen(tmp) + 1 > cap) return kStatusBufferTooSmall;
    std::wcscpy(out, tmp);
    return st;
}
NtStatus EnvironmentManager::ComputerName(wchar_t* out, std::uint32_t cap) {
    if (!out || cap == 0) return kStatusInvalidParameter;
    return api_.env_computer_name ? api_.env_computer_name(out, cap) : kStatusNotImplemented;
}
bool EnvironmentManager::IsVirtualised(const wchar_t* name) const {
    if (!name) return false;
    const std::wstring prefix = std::wstring(name) + L"=";
    for (const auto& v : virtualised_)
        if (v.size() >= prefix.size() && v.compare(0, prefix.size(), prefix) == 0) return true;
    return false;
}
ProcessManager::ProcessManager(const NtApi& api) : api_(api) {}
Handle ProcessManager::CurrentProcess() const { return api_.proc_current ? api_.proc_current() : kInvalidHandle; }
Handle ProcessManager::CurrentThread() const { return api_.thread_current ? api_.thread_current() : kInvalidHandle; }
std::uint32_t ProcessManager::CurrentProcessId() const { return api_.proc_id ? api_.proc_id() : 0; }
std::uint32_t ProcessManager::CurrentThreadId() const { return api_.thread_id ? api_.thread_id() : 0; }
Handle ProcessManager::CreateThread(void (*fn)(void*), void* arg) {
    if (!fn || !api_.thread_create) return kInvalidHandle;
    return api_.thread_create(fn, arg);
}
NtStatus ProcessManager::SuspendThread(Handle thread) {
    return api_.thread_suspend ? api_.thread_suspend(thread) : kStatusNotImplemented;
}
NtStatus ProcessManager::ResumeThread(Handle thread) {
    return api_.thread_resume ? api_.thread_resume(thread) : kStatusNotImplemented;
}
NtStatus ProcessManager::WaitThread(Handle thread, std::uint32_t ms) {
    return api_.thread_wait ? api_.thread_wait(thread, ms) : kStatusNotImplemented;
}
void ProcessManager::ExitProcess(std::uint32_t code) {
    if (api_.proc_exit) api_.proc_exit(code);
}
TimeManager::TimeManager(const NtApi& api) : api_(api) {}
std::uint64_t TimeManager::Tick64() const { return api_.tick64 ? api_.tick64() : 0; }
std::uint64_t TimeManager::SystemTimeAsFileTime() const {
    std::uint64_t t = 0;
    if (api_.system_time_as_filetime) api_.system_time_as_filetime(&t);
    return t;
}
std::uint64_t TimeManager::PreciseFileTime() const {
    std::uint64_t t = 0;
    if (api_.precise_filetime) api_.precise_filetime(&t);
    return t;
}
bool TimeManager::QueryPerformance(std::uint64_t* counter, std::uint64_t* freq) const {
    if (!api_.qpc || !counter || !freq) return false;
    return nt_success(api_.qpc(counter, freq));
}
void TimeManager::Sleep(std::uint32_t ms) const { if (api_.sleep) api_.sleep(ms); }
std::uint64_t TimeManager::FileTimeToUnix(std::uint64_t filetime) {
    constexpr std::uint64_t kEpochOffset = 116444736000000000ull;
    return filetime > kEpochOffset ? (filetime - kEpochOffset) / 10000000ull : 0;
}
std::uint64_t TimeManager::UnixToFileTime(std::uint64_t unix_seconds) {
    constexpr std::uint64_t kEpochOffset = 116444736000000000ull;
    return kEpochOffset + unix_seconds * 10000000ull;
}
HookManager::HookManager(const NtApi& api)
    : api_(api), hooks_(), threads_(), update_count_(0) {}
HookManager::~HookManager() {
    for (std::size_t i = 0; i < hooks_.size(); ++i)
        if (hooks_[i].active) UnhookAPI(hooks_[i].api);
}
std::uint32_t HookManager::Crc32(const std::uint8_t* data, std::size_t n) {
    std::uint32_t crc = 0xFFFFFFFFu;
    if (!data) return 0;
    for (std::size_t i = 0; i < n; ++i) {
        crc ^= data[i];
        for (int k = 0; k < 8; ++k)
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}
void* HookManager::HookAPI(const wchar_t* module, const char* api_name,
                           void* handler, void** previous) {
    if (!api_name || !handler || !api_.get_proc || !api_.virt_protect) return nullptr;
    void* target = api_.get_proc(module, api_name);
    if (!target) return nullptr;
    HookedApi h;
    h.api = target;
    h.old_handler = nullptr;
    h.original.assign(16, 0);
    std::memcpy(h.original.data(), target, h.original.size());
    h.crc = Crc32(h.original.data(), h.original.size());
    h.active = false;
    const std::uintptr_t from = reinterpret_cast<std::uintptr_t>(target) + 5u;
    const std::uintptr_t to = reinterpret_cast<std::uintptr_t>(handler);
    const std::uint32_t rel = static_cast<std::uint32_t>(to >= from ? to - from
                                                                     : from - to);
    h.patch.clear();
    h.patch.push_back(0xE9);
    h.patch.push_back(static_cast<std::uint8_t>(rel));
    h.patch.push_back(static_cast<std::uint8_t>(rel >> 8));
    h.patch.push_back(static_cast<std::uint8_t>(rel >> 16));
    h.patch.push_back(static_cast<std::uint8_t>(rel >> 24));
    std::uint32_t old = 0;
    const NtStatus st = api_.virt_protect(target, h.patch.size(), 0x40u, &old);
    if (!nt_success(st)) return nullptr;
    std::memcpy(target, h.patch.data(), h.patch.size());
    h.active = true;
    hooks_.push_back(std::move(h));
    if (previous) *previous = hooks_.back().original.data();
    ++update_count_;
    return target;
}
void* HookManager::HookAPIForward(const wchar_t* module, const char* api_name,
                                  void** previous) {
    if (!api_name || !api_.get_proc || !api_.virt_protect) return nullptr;
    void* target = api_.get_proc(module, api_name);
    if (!target) return nullptr;
    constexpr std::size_t kPrologue = 16u;
    std::vector<std::uint8_t> trampoline(kPrologue + 14u, 0u);
    std::memcpy(trampoline.data(), target, kPrologue);
    trampoline[kPrologue]      = 0xFFu;
    trampoline[kPrologue + 1u] = 0x25u;
    const std::uint64_t cont = static_cast<std::uint64_t>(
        reinterpret_cast<std::uintptr_t>(target) + kPrologue);
    for (unsigned int i = 0u; i < 8u; ++i)
        trampoline[kPrologue + 6u + i] =
            static_cast<std::uint8_t>(cont >> (8u * i));
    std::vector<std::uint8_t> detour(12u, 0u);
    detour[0u] = 0x48u;
    detour[1u] = 0xB8u;
    const std::uint64_t trampoline_addr =
        static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(trampoline.data()));
    for (unsigned int i = 0u; i < 8u; ++i)
        detour[2u + i] = static_cast<std::uint8_t>(trampoline_addr >> (8u * i));
    detour[10u] = 0xFFu;
    detour[11u] = 0xE0u;
    std::uint32_t old = 0u;
    if (!nt_success(api_.virt_protect(trampoline.data(), trampoline.size(), 0x40u, &old)))
        return nullptr;
    if (!nt_success(api_.virt_protect(detour.data(), detour.size(), 0x40u, &old)))
        return nullptr;
    void* result = HookAPI(module, api_name, detour.data(), previous);
    if (!result) return nullptr;
    hooks_.back().trampoline = std::move(trampoline);
    hooks_.back().detour = std::move(detour);
    if (previous) *previous = hooks_.back().trampoline.data();
    return result;
}
bool HookManager::UnhookAPI(void* handler) {
    for (std::size_t i = 0; i < hooks_.size(); ++i) {
        HookedApi& h = hooks_[i];
        if (!h.active) continue;
        if (h.api != handler) continue;
        if (Crc32(h.original.data(), h.original.size()) != h.crc) return false;
        std::uint32_t old = 0;
        if (!nt_success(api_.virt_protect(h.api, h.patch.size(), 0x40u, &old))) return false;
        std::memcpy(h.api, h.original.data(), h.patch.size());
        h.active = false;
        return true;
    }
    return false;
}
void HookManager::Begin() {
    threads_.clear();
    if (!api_.thread_suspend) return;
    const Handle t = api_.thread_current ? api_.thread_current() : kInvalidHandle;
    if (t != kInvalidHandle && nt_success(api_.thread_suspend(t))) threads_.push_back(t);
}
void HookManager::End() {
    for (Handle t : threads_)
        if (api_.thread_resume) api_.thread_resume(t);
    threads_.clear();
    ++update_count_;
}
std::size_t HookManager::count() const { return hooks_.size(); }
const HookedApi* HookManager::at(std::size_t i) const {
    return i < hooks_.size() ? &hooks_[i] : nullptr;
}
Core::Core(const NtApi& api)
    : api_(api), objects_(), registry_(api, &objects_), file_(api, &objects_),
      resource_(api, nullptr, 0, &objects_), environment_(api), process_(api),
      time_(api), hooks_(api), initialized_(false), instance_(nullptr) {}
bool Core::Init(void* instance) {
    if (initialized_) return true;
    instance_ = instance;
    initialized_ = true;
    return true;
}
VirtualObjectList& Core::objects() { return objects_; }
RegistryManager& Core::registry_manager() { return registry_; }
FileManager& Core::file_manager() { return file_; }
ResourceManager& Core::resource_manager() { return resource_; }
EnvironmentManager& Core::environment_manager() { return environment_; }
ProcessManager& Core::process_manager() { return process_; }
TimeManager& Core::time_manager() { return time_; }
HookManager& Core::hook_manager() { return hooks_; }
NtStatus Core::NtClose(Handle h) {
    const NtStatus st = api_.close ? api_.close(h) : kStatusSuccess;
    objects_.DeleteObject(h);
    return st;
}
NtStatus Core::NtProtectVirtualMemory(void* base, std::uint64_t size,
                                      std::uint32_t protect, std::uint32_t* old) {
    return api_.virt_protect ? api_.virt_protect(base, size, protect, old)
                             : kStatusNotImplemented;
}
void Core::HookAPIs() {
    static const char* const kNames[] = {
        "LoadResource", "FindResourceA", "FindResourceExA", "FindResourceW",
        "FindResourceExW", "LoadStringA", "LoadStringW",
        "EnumResourceNamesA", "EnumResourceNamesW",
        "EnumResourceLanguagesA", "EnumResourceLanguagesW",
        "EnumResourceTypesA", "EnumResourceTypesW",
    };
    for (const char* n : kNames) {
        void* prev = nullptr;
        hooks_.HookAPIForward(L"kernel32.dll", n, &prev);
    }
}
void Core::UnhookAPIs() {
    for (std::size_t i = 0; i < hooks_.count(); ++i) {
        const HookedApi* h = hooks_.at(i);
        if (h && h->active) hooks_.UnhookAPI(h->api);
    }
}
bool Core::initialized() const { return initialized_; }
namespace {
int g_failures = 0;
int g_checks = 0;
#define VMP_CHECK(cond) do { ++g_checks; if (!(cond)) { ++g_failures; \
    std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)
unsigned char g_hook_target[64] = {0xC3};
int g_suspended = 0;
bool g_exited = false;
void g_thread_fn(void*) {}
NtStatus fake_reg_open(const wchar_t*, std::uint32_t, Handle* out) {
    static Handle next = 0x1000;
    *out = next++; return kStatusSuccess;
}
NtStatus fake_reg_create(const wchar_t*, std::uint32_t, Handle* out, std::uint32_t* d) {
    *d = 2; return fake_reg_open(nullptr, 0, out);
}
NtStatus fake_reg_query(Handle, const wchar_t*, std::uint32_t* t, void* data, std::uint32_t* n) {
    if (t) *t = 1;
    if (!data || *n < 4) { *n = 4; return kStatusBufferTooSmall; }
    const std::uint32_t v = 0x12345678u;
    std::memcpy(data, &v, 4); *n = 4; return kStatusSuccess;
}
NtStatus fake_reg_set(Handle, const wchar_t*, std::uint32_t, const void*, std::uint32_t) {
    return kStatusSuccess;
}
NtStatus fake_reg_del_value(Handle, const wchar_t*) { return kStatusSuccess; }
NtStatus fake_reg_del_key(Handle) { return kStatusSuccess; }
NtStatus fake_reg_enum_key(Handle, std::uint32_t, wchar_t*, std::uint32_t) {
    return kStatusSuccess;
}
NtStatus fake_reg_enum_value(Handle, std::uint32_t, wchar_t*, std::uint32_t, std::uint32_t*) {
    return kStatusSuccess;
}
NtStatus fake_file_open(const wchar_t*, std::uint32_t, std::uint32_t, Handle* out) {
    static Handle next = 0x2000;
    *out = next++; return kStatusSuccess;
}
NtStatus fake_file_read(Handle, std::uint64_t off, void* dst, std::uint32_t n, std::uint32_t* done) {
    std::memset(dst, static_cast<int>(off & 0xFFu), n); *done = n; return kStatusSuccess;
}
NtStatus fake_file_write(Handle, std::uint64_t, const void*, std::uint32_t n, std::uint32_t* done) {
    *done = n; return kStatusSuccess;
}
NtStatus fake_file_size(Handle, std::uint64_t* out) { *out = 4096; return kStatusSuccess; }
NtStatus fake_file_attr(const wchar_t*, std::uint32_t* out) { *out = 0x80; return kStatusSuccess; }
NtStatus fake_section_create(Handle, std::uint64_t, Handle* out) {
    static Handle next = 0x3000; *out = next++; return kStatusSuccess;
}
NtStatus fake_section_map(Handle, void** base, std::uint64_t* size) {
    static unsigned char mem[64] = {0};
    *base = mem; if (size) *size = sizeof(mem); return kStatusSuccess;
}
NtStatus fake_section_unmap(void*) { return kStatusSuccess; }
struct FakeResource { int id; };
FakeResource g_resource = {7};
void* fake_res_find(const wchar_t* type, const wchar_t* name, std::uint16_t lang) {
    if (!type || !name || lang != 0x409u) return nullptr;
    return &g_resource;
}
NtStatus fake_res_load(void* entry, const std::uint8_t** data, std::uint32_t* size) {
    static const std::uint8_t blob[] = {1, 2, 3, 4};
    if (entry != &g_resource) return kStatusObjectNameNotFound;
    *data = blob; *size = sizeof(blob); return kStatusSuccess;
}
NtStatus fake_res_string(std::uint32_t id, wchar_t* buf, std::uint32_t cap) {
    if (cap < 5) return kStatusBufferTooSmall;
    std::swprintf(buf, cap, L"R%u", id); return kStatusSuccess;
}
NtStatus fake_res_enum(std::uint32_t level, const wchar_t* type, std::uint32_t index,
                       wchar_t* out, std::uint32_t cap) {
    if (index != 0 || cap < 2) return kStatusNoMoreEntries;
    if (level == 2 && !type) return kStatusInvalidParameter;
    out[0] = L'R'; out[1] = 0; return kStatusSuccess;
}
NtStatus fake_env_get(const wchar_t* name, wchar_t* out, std::uint32_t cap) {
    if (cap < 4) return kStatusBufferTooSmall;
    std::wcscpy(out, (name && name[0] == L'T') ? L"42" : L"xx");
    return kStatusSuccess;
}
NtStatus fake_env_set(const wchar_t*, const wchar_t*) { return kStatusSuccess; }
NtStatus fake_env_expand(const wchar_t*, wchar_t* out, std::uint32_t) {
    std::wcscpy(out, L"expanded"); return kStatusSuccess;
}
NtStatus fake_env_computer(wchar_t* out, std::uint32_t cap) {
    if (cap < 8) return kStatusBufferTooSmall;
    std::wcscpy(out, L"VMPBOX"); return kStatusSuccess;
}
Handle fake_proc() { return 0xAA; }
Handle fake_thread() { return 0xBB; }
std::uint32_t fake_pid() { return 1234; }
std::uint32_t fake_tid() { return 5678; }
Handle fake_create_thread(void (*)(void*), void*) { return 0xCC; }
NtStatus fake_suspend(Handle) { ++g_suspended; return kStatusSuccess; }
NtStatus fake_resume(Handle) { --g_suspended; return kStatusSuccess; }
NtStatus fake_wait(Handle, std::uint32_t) { return kStatusSuccess; }
void fake_exit(std::uint32_t) { g_exited = true; }
std::uint64_t fake_tick() { return 1234567; }
NtStatus fake_ft(std::uint64_t* out) { *out = TimeManager::UnixToFileTime(1000); return kStatusSuccess; }
NtStatus fake_pft(std::uint64_t* out) { *out = TimeManager::UnixToFileTime(1001); return kStatusSuccess; }
NtStatus fake_qpc(std::uint64_t* c, std::uint64_t* f) { *c = 99; *f = 10000000; return kStatusSuccess; }
void fake_sleep(std::uint32_t) {}
NtStatus fake_protect(void*, std::uint64_t, std::uint32_t, std::uint32_t* old) {
    if (old) *old = 0x20;
    return kStatusSuccess;
}
void* fake_get_proc(const wchar_t*, const char*) { return g_hook_target; }
NtStatus fake_close(Handle) { return kStatusSuccess; }
NtApi make_api() {
    NtApi a;
    a.reg_open = fake_reg_open; a.reg_create = fake_reg_create;
    a.reg_query_value = fake_reg_query; a.reg_set_value = fake_reg_set;
    a.reg_delete_value = fake_reg_del_value; a.reg_delete_key = fake_reg_del_key;
    a.reg_enum_key = fake_reg_enum_key; a.reg_enum_value = fake_reg_enum_value;
    a.file_open = fake_file_open; a.file_read = fake_file_read; a.file_write = fake_file_write;
    a.file_size = fake_file_size; a.file_query_attributes = fake_file_attr;
    a.section_create = fake_section_create; a.section_map = fake_section_map;
    a.section_unmap = fake_section_unmap;
    a.res_find = fake_res_find; a.res_load = fake_res_load;
    a.res_string = fake_res_string; a.res_enum = fake_res_enum;
    a.env_get = fake_env_get; a.env_set = fake_env_set;
    a.env_expand = fake_env_expand; a.env_computer_name = fake_env_computer;
    a.proc_current = fake_proc; a.thread_current = fake_thread;
    a.proc_id = fake_pid; a.thread_id = fake_tid; a.thread_create = fake_create_thread;
    a.thread_suspend = fake_suspend; a.thread_resume = fake_resume;
    a.thread_wait = fake_wait; a.proc_exit = fake_exit;
    a.tick64 = fake_tick; a.system_time_as_filetime = fake_ft;
    a.precise_filetime = fake_pft; a.qpc = fake_qpc; a.sleep = fake_sleep;
    a.virt_protect = fake_protect; a.get_proc = fake_get_proc; a.close = fake_close;
    return a;
}
}
bool selftest() {
    g_failures = 0;
    g_checks = 0;
    VMP_CHECK(evidence_run_count() == 15);
    std::string err;
    std::vector<std::uint8_t> image(static_cast<std::size_t>(kImageSize), 0u);
    for (std::size_t i = 0u; i < evidence_run_count(); ++i) {
        const EvidenceRun& run = evidence_runs()[i];
        if (run.size > 0u && run.data != nullptr &&
            static_cast<std::size_t>(run.rva) + run.size <= image.size()) {
            std::memcpy(image.data() + run.rva, run.data, run.size);
        }
    }
    for (std::size_t i = 0u; i < hidden_import_count(); ++i) {
        const HiddenImport& h = hidden_import_at(i);
        if (static_cast<std::size_t>(h.rva) + h.bytes.size() <= image.size()) {
            std::memcpy(image.data() + h.rva, h.bytes.data(), h.bytes.size());
        }
    }
    VMP_CHECK(verify_evidence(image.data(), image.size(), &err));
    std::size_t checked = 0;
    VMP_CHECK(verify_hidden_import_hashes(image.data(), image.size(), &checked, &err));
    VMP_CHECK(checked == hidden_import_count());
    VMP_CHECK(hidden_import_count() == 77);
    VMP_CHECK(find_hidden_import("NtOpenFile") != nullptr);
    VMP_CHECK(find_hidden_import("RegOpenKeyExW") == nullptr);
    VMP_CHECK(find_hidden_import_by_rva(kRvaNtClose) != nullptr);
    VMP_CHECK(count_by_category(ImportCategory::Resource) >= 13);
    VMP_CHECK(count_by_category(ImportCategory::Time) >= 5);
    VMP_CHECK(absent_name_count() == 38);
    for (std::size_t i = 0; i < absent_name_count(); ++i)
        VMP_CHECK(find_hidden_import(absent_name_at(i)) == nullptr);
    const HiddenImport* ntclose = find_hidden_import("NtClose");
    VMP_CHECK(ntclose != nullptr);
    if (ntclose) {
        VMP_CHECK(ntclose->ror13_add == 0xdcd44c5fu);
        VMP_CHECK(ntclose->ror13_xor == 0xdaa42b9fu);
        VMP_CHECK(ntclose->rol7_xor == 0x3d9ac241u);
        VMP_CHECK(ntclose->fnv1a == 0x6b372c05u);
        VMP_CHECK(ntclose->djb2 == 0x8b8e133du);
    }
    VMP_CHECK(HookManager::Crc32(reinterpret_cast<const std::uint8_t*>("123456789"), 9) == 0xCBF43926u);
    VMP_CHECK(ror32(1u, 1) == 0x80000000u);
    VMP_CHECK(rol32(0x80000000u, 1) == 1u);
    const std::uint8_t tiny[] = {0x78, 0x56, 0x34, 0x12, 0x00};
    std::uint32_t u32 = 0;
    VMP_CHECK(read_u32(tiny, sizeof(tiny), 0, &u32) && u32 == 0x12345678u);
    VMP_CHECK(!read_u32(tiny, sizeof(tiny), 2, &u32));
    std::string s;
    VMP_CHECK(read_cstring(tiny, sizeof(tiny), 4, 8, &s) && s.empty());
    VirtualObjectList vol;
    int ref = 5;
    VirtualObject* vo = vol.Add(VirtualObjectType::File, &ref, 0x77, 3);
    VMP_CHECK(vo != nullptr && vol.size() == 1);
    VMP_CHECK(vol.GetFile(0x77) == vo && vol.GetKey(0x77) == nullptr);
    VMP_CHECK(vol.GetHandleCount(0x77) == 1 && vol.GetPointerCount(&ref) == 1);
    VMP_CHECK(vol.Add(VirtualObjectType::File, &ref, 0x77, 5) == vo && vol.size() == 1);
    VMP_CHECK(vol.DeleteObject(0x77) && vol.size() == 0);
    VMP_CHECK(std::strcmp(virtual_object_type_name(VirtualObjectType::Key), "OBJECT_KEY") == 0);
    UnicodeString us(L"one\\two");
    us.append(L"\\three");
    VMP_CHECK(std::wcscmp(us.c_str(), L"one\\two\\three") == 0);
    UnicodeString copy(us);
    VMP_CHECK(copy == us.c_str() && copy.size() == us.size());
    Path path(L"root\\child");
    UnicodeString folded = path.Combine(L"..\\other\\.\\x");
    VMP_CHECK(std::wcscmp(folded.c_str(), L"root\\other\\x") == 0);
    VMP_CHECK(path.parts() == 2);
    const NtApi api = make_api();
    RegistryManager reg(api, &vol);
    Handle key = kInvalidHandle;
    VMP_CHECK(nt_success(reg.NtOpenKey(L"Software\\VMP", 1, &key)));
    VMP_CHECK(vol.GetKey(key) != nullptr);
    const std::uint32_t value = 0xAABBCCDDu;
    VMP_CHECK(nt_success(reg.NtSetValueKey(key, L"Answer", 4, &value, 4)));
    std::uint32_t type = 0;
    std::uint32_t data = 0;
    std::uint32_t size = sizeof(data);
    VMP_CHECK(nt_success(reg.NtQueryValueKey(key, L"Answer", &type, &data, &size)));
    VMP_CHECK(type == 1u && size == 4u && data == 0x12345678u);
    reg.BeginRegisterServer();
    reg.NtSetValueKey(key, L"Virtual", 1, &value, 4);
    reg.EndRegisterServer();
    wchar_t name[64] = {0};
    VMP_CHECK(nt_success(reg.NtEnumerateKey(key, 0, name, 64)));
    std::uint32_t vtype = 0;
    VMP_CHECK(nt_success(reg.NtEnumerateValueKey(key, 0, name, 64, &vtype)));
    bool existed = true;
    RegistryKey* vk = reg.cache().AddKey(L"Software\\Virtual", true, &existed);
    VMP_CHECK(vk != nullptr && !existed);
    vk->SetValue(L"N", 4, &value, 4);
    VMP_CHECK(vk->GetValue(L"N") != nullptr && vk->GetValue(L"N")->data.size() == 4);
    VMP_CHECK(vk->DeleteValue(L"N") && vk->GetValue(L"N") == nullptr);
    VMP_CHECK(vk->full_name().size() > 0);
    VMP_CHECK(vk->last_write_time() != 0);
    VMP_CHECK(reg.cache().GetKey(L"Software") != nullptr);
    VMP_CHECK(reg.cache().GetKey(L"Software")->GetKey(L"Virtual") == vk);
    FileManager files(api, &vol);
    Handle fh = kInvalidHandle;
    VMP_CHECK(nt_success(files.NtOpenFile(L"license.bin", 1, &fh)));
    VMP_CHECK(files.SetFilePosition(fh, 9) && files.FilePosition(fh) == 9);
    unsigned char buf[8] = {0};
    std::uint32_t done = 0;
    VMP_CHECK(nt_success(files.NtReadFile(fh, kFileUseCurrentPosition, buf, 8, &done)));
    VMP_CHECK(done == 8 && buf[0] == 9 && files.FilePosition(fh) == 17);
    VMP_CHECK(nt_success(files.NtWriteFile(fh, 0, buf, 8, &done)) && done == 8);
    FileStandardInfo fsi;
    VMP_CHECK(nt_success(files.NtQueryInformationFile(fh, &fsi)) && fsi.end_of_file == 4096);
    std::uint32_t attr = 0;
    VMP_CHECK(nt_success(files.NtQueryAttributesFile(L"x", &attr)) && attr == 0x80);
    Handle sec = kInvalidHandle;
    VMP_CHECK(nt_success(files.NtCreateSection(fh, 4096, &sec)));
    void* base = nullptr; std::uint64_t vsize = 0;
    VMP_CHECK(nt_success(files.NtMapViewOfSection(sec, &base, &vsize)) && base != nullptr);
    VMP_CHECK(nt_success(files.NtUnmapViewOfSection(base)));
    ResourceManager res(api, g_hook_target, 0x12345678u, &vol);
    void* entry = res.FindResourceW(L"RT_RCDATA", L"LICENSE", 0x409u);
    VMP_CHECK(entry == &g_resource);
    const std::uint8_t* rb = nullptr; std::uint32_t rs = 0;
    VMP_CHECK(nt_success(res.LoadResource(entry, &rb, &rs)) && rs == 4);
    wchar_t wbuf[16] = {0};
    VMP_CHECK(nt_success(res.LoadStringW(7, wbuf, 16)) && std::wcsncmp(wbuf, L"R7", 2) == 0);
    char abuf[16] = {0};
    VMP_CHECK(nt_success(res.LoadStringA(9, abuf, 16)) && abuf[0] == 'R');
    wchar_t enumBuf[16] = {0};
    VMP_CHECK(nt_success(res.EnumResourceTypesW(0, enumBuf, 16)) && enumBuf[0] == L'R');
    VMP_CHECK(nt_success(res.EnumResourceNamesW(L"RT_RCDATA", 0, enumBuf, 16)));
    std::uint16_t lang = 0;
    VMP_CHECK(nt_success(res.EnumResourceLanguagesW(L"T", L"N", 0, &lang)) && lang == L'R');
    VMP_CHECK(res.DecryptWord(0) == static_cast<std::uint16_t>(0x12345678u ^ (0x12345678u >> 16)));
    VMP_CHECK(res.data() == g_hook_target && res.key() == 0x12345678u);
    EnvironmentManager env(api);
    wchar_t ebuf[64] = {0};
    VMP_CHECK(nt_success(env.GetVariable(L"TEMP", ebuf, 64)) && std::wcscmp(ebuf, L"42") == 0);
    VMP_CHECK(nt_success(env.SetVariable(L"VMPVAR", L"1")) && env.IsVirtualised(L"VMPVAR"));
    VMP_CHECK(nt_success(env.GetVariable(L"VMPVAR", ebuf, 64)) && std::wcscmp(ebuf, L"1") == 0);
    VMP_CHECK(nt_success(env.ExpandStrings(L"%VMPVAR%", ebuf, 64)));
    VMP_CHECK(nt_success(env.ComputerName(ebuf, 64)) && std::wcscmp(ebuf, L"VMPBOX") == 0);
    ProcessManager proc(api);
    VMP_CHECK(proc.CurrentProcess() == 0xAA && proc.CurrentThread() == 0xBB);
    VMP_CHECK(proc.CurrentProcessId() == 1234 && proc.CurrentThreadId() == 5678);
    VMP_CHECK(proc.CreateThread(g_thread_fn, nullptr) == 0xCC);
    VMP_CHECK(nt_success(proc.SuspendThread(0xBB)) && g_suspended == 1);
    VMP_CHECK(nt_success(proc.ResumeThread(0xBB)) && g_suspended == 0);
    VMP_CHECK(nt_success(proc.WaitThread(0xBB, 0)));
    proc.ExitProcess(3); VMP_CHECK(g_exited);
    TimeManager tm(api);
    VMP_CHECK(tm.Tick64() == 1234567);
    VMP_CHECK(tm.SystemTimeAsFileTime() == TimeManager::UnixToFileTime(1000));
    VMP_CHECK(tm.PreciseFileTime() == TimeManager::UnixToFileTime(1001));
    std::uint64_t ctr = 0, freq = 0;
    VMP_CHECK(tm.QueryPerformance(&ctr, &freq) && ctr == 99 && freq == 10000000);
    VMP_CHECK(TimeManager::FileTimeToUnix(TimeManager::UnixToFileTime(777)) == 777);
    tm.Sleep(1);
    HookManager hooks(api);
    hooks.Begin(); VMP_CHECK(g_suspended == 1);
    hooks.End();   VMP_CHECK(g_suspended == 0);
    const std::uint8_t original = g_hook_target[0];
    void* prev = nullptr;
    VMP_CHECK(hooks.HookAPI(L"kernel32.dll", "LoadResource",
                            reinterpret_cast<void*>(&g_thread_fn), &prev) != nullptr);
    VMP_CHECK(hooks.count() == 1 && g_hook_target[0] == 0xE9);
    VMP_CHECK(hooks.at(0) != nullptr && hooks.at(0)->crc == HookManager::Crc32(hooks.at(0)->original.data(), 16));
    VMP_CHECK(hooks.UnhookAPI(g_hook_target) && g_hook_target[0] == original);
    Core core(api);
    VMP_CHECK(core.Init(&g_resource));
    VMP_CHECK(core.initialized());
    VMP_CHECK(&core.registry_manager() != nullptr && &core.file_manager() != nullptr);
    VMP_CHECK(&core.resource_manager() != nullptr && &core.environment_manager() != nullptr);
    VMP_CHECK(&core.process_manager() != nullptr && &core.time_manager() != nullptr);
    VMP_CHECK(nt_success(core.NtProtectVirtualMemory(g_hook_target, 16, 0x40, nullptr)));
    VMP_CHECK(nt_success(core.NtClose(0x77)));
    core.HookAPIs();
    VMP_CHECK(core.hook_manager().count() == 13);
    core.UnhookAPIs();
    const char* image_path = std::getenv("VMP311_IMAGE");
    if (image_path && *image_path) {
        std::ifstream f(image_path, std::ios::binary | std::ios::ate);
        if (f) {
            const std::streamoff n = f.tellg();
            f.seekg(0);
            std::vector<std::uint8_t> image(static_cast<std::size_t>(n));
            if (n > 0) f.read(reinterpret_cast<char*>(image.data()), n);
            VMP_CHECK(image.size() == kImageSize);
            VMP_CHECK(verify_evidence(image.data(), image.size(), &err));
            std::size_t full_checked = 0;
            VMP_CHECK(verify_hidden_import_hashes(image.data(), image.size(),
                                                  &full_checked, &err));
            VMP_CHECK(full_checked == hidden_import_count());
            for (std::size_t i = 0; i < absent_name_count(); ++i) {
                const std::string needle = std::string(absent_name_at(i)) + '\0';
                const int first = static_cast<unsigned char>(needle[0]);
                bool hit = false;
                const std::uint8_t* p = image.data();
                std::size_t left = image.size();
                while (left > 0 && !hit) {
                    const void* q = std::memchr(p, first, left);
                    if (!q) break;
                    const std::size_t off = static_cast<std::size_t>(
                        static_cast<const std::uint8_t*>(q) - image.data());
                    if (off + needle.size() <= image.size() &&
                        (off == 0 || (!std::isalnum(image[off - 1]) && image[off - 1] != '_')) &&
                        std::memcmp(image.data() + off, needle.data(), needle.size()) == 0)
                        hit = true;
                    const std::size_t pos = off + 1;
                    if (pos >= image.size()) break;
                    p = image.data() + pos;
                    left = image.size() - pos;
                }
                VMP_CHECK(!hit);
            }
        }
    }
    if (g_failures == 0) std::printf("os_layer selftest: PASS (%d checks, %d failures)\n", g_checks, g_failures);
    else std::fprintf(stderr, "os_layer selftest: FAIL (%d checks, %d failures)\n", g_checks, g_failures);
    return g_failures == 0;
}
}
}
#if defined(VMP311_OSLAYER_SELFTEST_MAIN)
#ifndef VMP311_NO_MAIN
int main() { return vmp311::os_layer::selftest() ? 0 : 1; }
#endif
#endif
