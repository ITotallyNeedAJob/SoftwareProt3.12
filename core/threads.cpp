#include <string>
#include "threads.hpp"
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#endif
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <limits>
namespace vmp {
namespace threads {
namespace {
constexpr char kDispatcherBytes[] =
    "0fb64425fa83d5faf75c240c874c240481c17e4a0100ff";
constexpr char kEntryStubBytes[] =
    "579cbf1e51379d66f7dfe8b77d0eff48c74424000ba5b6a2";
constexpr char kNtSetInformationThreadName[] =
    "4e74536574496e666f726d6174696f6e546872656164";
constexpr char kNtQueryInformationProcessName[] =
    "4e745175657279496e666f726d6174696f6e50726f63657373";
constexpr char kNtQueryInformationThreadName[] =
    "4e745175657279496e666f726d6174696f6e5468726561";
constexpr char kNtQuerySystemInformationName[] =
    "4e74517565727953797374656d496e666f726d6174696f6e";
constexpr char kNtCloseName[] = "4e74436c6f736500";
constexpr char kValidImageCrcName[] =
    "564d50726f74656374497356616c6964496d61676543524300";
constexpr char kCrcTableHead[] = "00000000963007772c610eeeba510999";
constexpr char kPebProbeBytes[] = "64a1300000008b4068c1e808a8017510";
}
const std::vector<EvidenceByte>& evidence_table() {
    static const std::vector<EvidenceByte> table = {
        {"R048-E01", "SHIPPED EVIDENCE R048-E01", 0x044B7A77u, kDispatcherBytes},
        {"R048-E02", "SHIPPED EVIDENCE R048-E02", 0x053D8BF4u, kEntryStubBytes},
        {"R048-E03", "SHIPPED EVIDENCE R048-E03", 0x1D2E580u, kNtSetInformationThreadName},
        {"R048-E04", "SHIPPED EVIDENCE R048-E04", 0x1D2E5D0u, kNtQueryInformationProcessName},
        {"R048-E05", "SHIPPED EVIDENCE R048-E05", 0x1D2E598u, kNtQueryInformationThreadName},
        {"R048-E06", "SHIPPED EVIDENCE R048-E05", 0x1D2E5B4u, kNtQuerySystemInformationName},
        {"R048-E07", "SHIPPED EVIDENCE R048-E07", 0x1D2E5ECu, kNtCloseName},
        {"R048-E08", "swarm a12_integrity A12-01", 0x00CC2D70u, kValidImageCrcName},
        {"R048-E09", "swarm a12_integrity A12-02", 0x00CC2AC0u, nullptr},
        {"R048-E10", "swarm a12_integrity A12-04", 0x01E5A000u, kCrcTableHead},
        {"R048-E11", "swarm a12_integrity A12-14", 0x0098FAADu, kPebProbeBytes},
        {"R048-E12", "swarm capture selftest_out dbg64on32 capture", 0u, "0x0001003f"},
        {"R048-E13", "swarm capture capture:207 dr7_for_count", 0u, "1,5,15,55"},
        {"R048-E14", "SHIPPED EVIDENCE R048-E14", 0u, "55"},
        {"R048-E15", "swarm build report s2 failure", 0u, "targets=0,dr7=0"},
        {"R048-E16", "SHIPPED EVIDENCE R048-E16", 0x044188A0u, nullptr}
    };
    return table;
}
const EvidenceByte* find_evidence(const char* id) {
    if (!id) return nullptr;
    const auto& t = evidence_table();
    for (const auto& e : t) {
        if (e.id && std::strcmp(e.id, id) == 0) return &e;
    }
    return nullptr;
}
uint32_t dr7_for_count(std::size_t n) noexcept {
    uint32_t v = 0;
    for (std::size_t i = 0; i < n && i < constants::kMaxDebugRegisters; ++i)
        v |= (1u << (2u * static_cast<unsigned>(i)));
    return v;
}
uint32_t dr7_for_slots_bf14(std::size_t n) noexcept {
    if (n >= constants::kMaxDebugRegisters) return 0x55u;
    return (1u << (2u * static_cast<unsigned>(n))) - 1u;
}
bool dr7_slot_enabled(uint32_t dr7, unsigned slot) noexcept {
    if (slot >= constants::kMaxDebugRegisters) return false;
    const uint32_t mask = 3u << (2u * slot);
    return (dr7 & mask) != 0u;
}
unsigned dr7_slot_rw(uint32_t dr7, unsigned slot) noexcept {
    if (slot >= constants::kMaxDebugRegisters) return 0u;
    return static_cast<unsigned>((dr7 >> (16u + 4u * slot)) & 3u);
}
unsigned dr7_slot_len(uint32_t dr7, unsigned slot) noexcept {
    if (slot >= constants::kMaxDebugRegisters) return 0u;
    return static_cast<unsigned>((dr7 >> (18u + 4u * slot)) & 3u);
}
int match_debug_target(uint64_t eip, const uint64_t* targets, std::size_t n,
                       int64_t tolerance) noexcept {
    if (!targets) return -1;
    for (std::size_t i = 0; i < n; ++i) {
        int64_t d = static_cast<int64_t>(eip) - static_cast<int64_t>(targets[i]);
        if (d < 0) d = -d;
        if (d <= tolerance) return static_cast<int>(i);
    }
    return -1;
}
uint64_t eflags_with_rf(uint64_t flags) noexcept {
    return flags | constants::kEflagsResumeFlag;
}
uint64_t eflags_with_tf(uint64_t flags) noexcept {
    return flags | constants::kEflagsTrapFlag;
}
uint64_t eflags_clear(uint64_t flags, uint64_t mask) noexcept {
    return flags & ~mask;
}
bool is_single_step_exception(uint32_t code) noexcept {
    return code == constants::kExceptionSingleStep || code == constants::kWow64SingleStep;
}
bool is_wow64_breakpoint(uint32_t code) noexcept {
    return code == constants::kWow64Breakpoint;
}
bool is_loader_breakpoint(uint32_t code) noexcept {
    return code == constants::kExceptionBreakpoint ||
           code == constants::kWow64Breakpoint;
}
bool is_guard_page_violation(uint32_t code) noexcept {
    return code == constants::kStatusGuardPageViolation;
}
bool is_invalid_handle_exception(uint32_t code) noexcept {
    return code == constants::kStatusInvalidHandle;
}
bool spoof_class_matches(BpKind kind, uint32_t cls) noexcept {
    if (kind == BpKind::set_information_thread) return cls == constants::kThreadHideFromDebugger;
    if (kind == BpKind::query_information_process)
        return cls == constants::kProcessDebugPort ||
               cls == constants::kProcessDebugObjectHandle ||
               cls == constants::kProcessDebugFlags;
    return false;
}
uint32_t stdcall_arg_bytes(BpKind kind) noexcept {
    return kind == BpKind::query_information_process ? 20u : 16u;
}
uint32_t emulate_stdcall_esp(uint32_t esp, BpKind kind) noexcept {
    return esp + 4u + stdcall_arg_bytes(kind);
}
const char* arch_name(Arch arch) noexcept {
    switch (arch) {
        case Arch::x86:   return "x86";
        case Arch::x64:   return "x64";
        case Arch::wow64: return "x64-wow64";
    }
    return "unknown";
}
std::string hex64(uint64_t value, int digits) {
    char buf[32];
    if (digits > 0) std::snprintf(buf, sizeof buf, "%0*llx", digits,
                                  static_cast<unsigned long long>(value));
    else            std::snprintf(buf, sizeof buf, "%llx",
                                  static_cast<unsigned long long>(value));
    return std::string("0x") + buf;
}
std::string json_escape(const std::string& text) {
    std::string out;
    for (unsigned char c : text) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:
                if (c < 0x20) {
                    char b[8];
                    std::snprintf(b, sizeof b, "\\u%04x", c);
                    out += b;
                } else out += static_cast<char>(c);
        }
    }
    return out;
}
std::string narrow(const wchar_t* text) {
    if (!text) return {};
#if defined(_WIN32)
    const int n = WideCharToMultiByte(CP_UTF8, 0, text, -1, nullptr, 0, nullptr, nullptr);
    if (n <= 0) return {};
    std::string s(static_cast<std::size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text, -1, s.data(), n, nullptr, nullptr);
    s.resize(static_cast<std::size_t>(n - 1));
    return s;
#else
    std::string s;
    for (const wchar_t* p = text; *p; ++p) s.push_back(static_cast<char>(*p));
    return s;
#endif
}
std::wstring widen(const std::string& text) {
    if (text.empty()) return {};
#if defined(_WIN32)
    const int n = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
    if (n <= 0) return {};
    std::wstring w(static_cast<std::size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, w.data(), n);
    w.resize(static_cast<std::size_t>(n - 1));
    return w;
#else
    return std::wstring(text.begin(), text.end());
#endif
}
std::string format_context(const Snap& snap) {
    std::string s = "=== SWARM VEH CAPTURE (in-process, x86) ===\n";
    s += "context_flags=" + hex64(snap.ctxFlags, 8) + "\n\n[GPR -- full CONTEXT_ALL]\n";
    for (const auto& r : snap.gpr) s += std::string(r.name) + "=" +
                                       hex64(r.value, 8) + " ";
    s += "\n";
    for (const auto& r : snap.seg) s += std::string(r.name) + "=" +
                                       hex64(r.value, 4) + " ";
    s += "\n\n[DEBUG REGISTERS]\n";
    for (int i = 0; i < 4; ++i)
        s += "DR" + std::to_string(i) + "=" + hex64(snap.dr[i], 8) + " ";
    s += "\nDR6=" + hex64(snap.dr[6], 8) + " DR7=" + hex64(snap.dr[7], 8) + "\n";
    return s;
}
void apply_debug_regs_from_guard_hit(Snap& snap, uint64_t targetVa) noexcept {
    snap.dr[0] = targetVa;
    snap.dr[1] = 0;
    snap.dr[2] = 0;
    snap.dr[3] = 0;
    snap.dr[6] = 0;
    snap.dr[7] = 0x01u;
    snap.flags = eflags_with_rf(snap.flags);
}
void clear_debug_registers_in_snapshot(Snap& snap) noexcept {
    snap.dr[0] = snap.dr[1] = snap.dr[2] = snap.dr[3] = 0;
    snap.dr[6] = 0;
    snap.dr[7] = 0;
}
void apply_single_step_resume(Snap& snap) noexcept {
    snap.flags = eflags_with_rf(snap.flags);
    snap.dr[6] = 0;
}
PebOffsets peb_offsets(Arch arch) noexcept {
    PebOffsets p;
    if (arch == Arch::x64) {
        p.ntGlobalFlag = constants::kPebNtGlobalFlagX64;
        p.processHeap  = constants::kPebProcessHeapX64;
        p.heapFlagCandidates = {{0x14u, 0x18u, 0x1Cu, 0x40u}};
        p.heapFlagCount = 4u;
    } else {
        p.ntGlobalFlag = constants::kPebNtGlobalFlagX86;
        p.processHeap  = constants::kPebProcessHeapX86;
        p.heapFlagCandidates = {{0x0Cu, 0x10u, 0x40u, 0u}};
        p.heapFlagCount = 3u;
    }
    return p;
}
bool parse_rva_list(const std::string& text, std::vector<uint64_t>& out) {
    std::size_t pos = 0;
    while (pos <= text.size()) {
        const std::size_t comma = text.find(',', pos);
        std::string tok = text.substr(pos, comma == std::string::npos
                                              ? std::string::npos : comma - pos);
        if (!tok.empty()) {
            if (tok.rfind("0x", 0) == 0 || tok.rfind("0X", 0) == 0) tok = tok.substr(2);
            std::size_t used = 0;
            unsigned long long v = 0;
            try { v = std::stoull(tok, &used, 16); }
            catch (...) { return false; }
            if (used != tok.size()) return false;
            out.push_back(static_cast<uint64_t>(v));
        }
        if (comma == std::string::npos) break;
        pos = comma + 1;
    }
    return !out.empty();
}
bool parse_targets(const std::string& text, uint64_t imageBase,
                   std::vector<uint64_t>& out) {
    std::size_t pos = 0;
    while (pos <= text.size()) {
        const std::size_t comma = text.find(',', pos);
        std::string tok = text.substr(pos, comma == std::string::npos
                                              ? std::string::npos : comma - pos);
        if (!tok.empty()) {
            if (tok.rfind("0x", 0) == 0 || tok.rfind("0X", 0) == 0) tok = tok.substr(2);
            std::size_t used = 0;
            unsigned long long v = 0;
            try { v = std::stoull(tok, &used, 16); }
            catch (...) { return false; }
            if (used == tok.size() && out.size() < constants::kMaxArmedBps)
                out.push_back(imageBase + static_cast<uint64_t>(v));
        }
        if (comma == std::string::npos) break;
        pos = comma + 1;
    }
    return true;
}
std::size_t MemWindow::total_read() const noexcept {
    std::size_t n = 0;
    for (const auto& r : ranges) n += r.second;
    return n;
}
#if defined(_WIN32)
namespace {
using NtQueryInformationProcessFn = LONG (WINAPI *)(HANDLE, ULONG, PVOID, ULONG, PULONG);
struct ProcessBasicInformation {
    LONG ExitStatus;
    void* PebBaseAddress;
    ULONG_PTR AffinityMask;
    LONG BasePriority;
    ULONG_PTR UniqueProcessId;
    ULONG_PTR InheritedFromUniqueProcessId;
};
NtQueryInformationProcessFn nt_query_information_process() {
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (!ntdll) return nullptr;
    return reinterpret_cast<NtQueryInformationProcessFn>(
        reinterpret_cast<void*>(GetProcAddress(ntdll, "NtQueryInformationProcess")));
}
bool read_u64_as_u32_or_ptr(HANDLE proc, uint64_t address, bool wide, uint64_t& out) {
    SIZE_T got = 0;
    if (wide) {
        uint64_t v = 0;
        if (!ReadProcessMemory(proc, reinterpret_cast<LPCVOID>(address), &v, 8, &got) || got != 8)
            return false;
        out = v;
        return true;
    }
    uint32_t v = 0;
    if (!ReadProcessMemory(proc, reinterpret_cast<LPCVOID>(address), &v, 4, &got) || got != 4)
        return false;
    out = v;
    return true;
}
}
bool query_wow64_process(void* process, bool& wow, std::string& err) {
    wow = false;
#if defined(_WIN64)
    BOOL w = FALSE;
    if (!IsWow64Process(static_cast<HANDLE>(process), &w)) {
        err = "IsWow64Process failed: " + std::to_string(GetLastError());
        return false;
    }
    wow = (w != FALSE);
#else
    (void)process;
    (void)err;
#endif
    return true;
}
bool query_peb_address(void* process, Arch arch, uint64_t& peb, std::string& err) {
    auto fn = nt_query_information_process();
    if (!fn) { err = "NtQueryInformationProcess unavailable"; return false; }
    ULONG ret = 0;
    if (arch == Arch::wow64) {
#if defined(_WIN64)
        ULONG_PTR wow = 0;
        const LONG st = fn(static_cast<HANDLE>(process), constants::kProcessWow64Information,
                           &wow, sizeof wow, &ret);
        if (st < 0 || !wow) { err = "ProcessWow64Information failed/zero"; return false; }
        peb = static_cast<uint64_t>(wow);
        return true;
#else
        (void)process;
        err = "WOW64 query needs a 64-bit debugger";
        return false;
#endif
    }
    ProcessBasicInformation pbi{};
    const LONG st = fn(static_cast<HANDLE>(process), constants::kProcessBasicInformation,
                       &pbi, sizeof pbi, &ret);
    if (st < 0) { err = "NtQueryInformationProcess failed"; return false; }
    peb = reinterpret_cast<uint64_t>(pbi.PebBaseAddress);
    return true;
}
bool enumerate_threads(uint32_t pid, std::vector<ThreadEntry>& out, std::string& err) {
    out.clear();
    HANDLE snap = CreateToolhelp32Snapshot(constants::kTh32csSnapThread, 0);
    if (snap == INVALID_HANDLE_VALUE) {
        err = "CreateToolhelp32Snapshot(THREAD) failed: " + std::to_string(GetLastError());
        return false;
    }
    THREADENTRY32 te{};
    te.dwSize = static_cast<DWORD>(sizeof te);
    if (Thread32First(snap, &te)) {
        do {
            if (te.th32OwnerProcessID != pid) continue;
            ThreadEntry entry;
            entry.pid = te.th32OwnerProcessID;
            entry.tid = te.th32ThreadID;
            out.push_back(entry);
        } while (Thread32Next(snap, &te));
    }
    CloseHandle(snap);
    return true;
}
bool enumerate_modules(uint32_t pid, std::vector<ModuleEntry>& out, std::string& err) {
    out.clear();
    const DWORD flags = constants::kTh32csSnapModule | constants::kTh32csSnapModule32;
    HANDLE snap = CreateToolhelp32Snapshot(flags, pid);
    if (snap == INVALID_HANDLE_VALUE) {
        err = "CreateToolhelp32Snapshot(MODULE) failed: " + std::to_string(GetLastError());
        return false;
    }
    MODULEENTRY32W me{};
    me.dwSize = static_cast<DWORD>(sizeof me);
    if (Module32FirstW(snap, &me)) {
        do {
            ModuleEntry m;
            m.pid = me.th32ProcessID;
            m.base = reinterpret_cast<uint64_t>(me.modBaseAddr);
            m.size = me.modBaseSize;
            m.name = me.szModule;
            out.push_back(m);
        } while (Module32NextW(snap, &me));
    }
    CloseHandle(snap);
    return true;
}
uint64_t module_base(uint32_t pid, const wchar_t* name) {
    HANDLE snap = CreateToolhelp32Snapshot(constants::kTh32csSnapModule |
                                           constants::kTh32csSnapModule32, pid);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    MODULEENTRY32W me{};
    me.dwSize = static_cast<DWORD>(sizeof me);
    uint64_t base = 0;
    if (Module32FirstW(snap, &me)) {
        do {
            if (_wcsicmp(me.szModule, name) == 0) {
                base = reinterpret_cast<uint64_t>(me.modBaseAddr);
                break;
            }
        } while (Module32NextW(snap, &me));
    }
    CloseHandle(snap);
    return base;
}
bool enumerate_modules_wow64(void* process, std::vector<ModuleEntry>& out,
                             std::string& err) {
    out.clear();
    uint64_t peb = 0;
    if (!query_peb_address(process, Arch::wow64, peb, err)) return false;
    uint32_t ldr = 0, flink = 0;
    if (!read_u32(process, peb + constants::kPebLdrOffset, ldr) || ldr == 0 ||
        !read_u32(process, ldr + constants::kLdrLoadOrderOffset, flink)) {
        err = "PEB32 loader list unreadable";
        return false;
    }
    uint32_t cur = flink;
    std::vector<uint32_t> seen;
    for (std::size_t i = 0; i < constants::kModuleWalkCap; ++i) {
        if (cur == 0 || std::find(seen.begin(), seen.end(), cur) != seen.end()) break;
        seen.push_back(cur);
        ModuleEntry m;
        m.pid = 0;
        uint32_t base32 = 0;
        read_u32(process, cur + constants::kLdrDllBaseOffset, base32);
        m.base = base32;
        uint32_t size = 0;
        read_u32(process, cur + constants::kLdrSizeOfImageOffset, size);
        m.size = size;
        uint32_t nlen32 = 0;
        uint32_t nameBuf = 0;
        read_u32(process, cur + constants::kLdrNameLenOffset, nlen32);
        read_u32(process, cur + constants::kLdrNameBufOffset, nameBuf);
        if (nlen32 != 0 && nameBuf != 0) {
            const std::size_t chars = std::min<std::size_t>(
                static_cast<std::size_t>(nlen32) + 2u, 520u);
            std::vector<wchar_t> buf(chars, 0);
            SIZE_T got = 0;
            ReadProcessMemory(static_cast<HANDLE>(process),
                              reinterpret_cast<LPCVOID>(static_cast<std::uintptr_t>(nameBuf)),
                              buf.data(), (chars - 1u) * sizeof(wchar_t), &got);
            m.name.assign(buf.data());
        }
        out.push_back(m);
        uint32_t next = 0;
        if (!read_u32(process, cur, next) || next == flink) break;
        cur = next;
    }
    return !out.empty();
}
uint64_t module_base_wow64(void* process, const wchar_t* name) {
    std::vector<ModuleEntry> mods;
    std::string err;
    if (!enumerate_modules_wow64(process, mods, err)) return 0;
    for (const auto& m : mods) {
        if (_wcsicmp(m.name.c_str(), name) == 0) return m.base;
    }
    return 0;
}
bool read_pe_machine(const std::wstring& path, uint16_t& machine) {
    std::ifstream f(path.c_str(), std::ios::binary);
    if (!f) return false;
    unsigned char dos[0x40]{};
    f.read(reinterpret_cast<char*>(dos), sizeof dos);
    if (!f || dos[0] != 'M' || dos[1] != 'Z') return false;
    uint32_t off = 0;
    std::memcpy(&off, dos + 0x3c, 4);
    if (off > 0x100000u) return false;
    f.seekg(off);
    unsigned char sig[6]{};
    f.read(reinterpret_cast<char*>(sig), sizeof sig);
    if (!f || sig[0] != 'P' || sig[1] != 'E' || sig[2] || sig[3]) return false;
    machine = static_cast<uint16_t>(sig[4] | (sig[5] << 8));
    return true;
}
std::vector<wchar_t> build_environment(
    const std::vector<std::pair<std::wstring, std::wstring>>& additions) {
    std::vector<wchar_t> env;
    wchar_t* src = GetEnvironmentStringsW();
    if (src) {
        for (wchar_t* p = src; *p; ) {
            const std::size_t n = std::wcslen(p) + 1u;
            env.insert(env.end(), p, p + n);
            p += n;
        }
        FreeEnvironmentStringsW(src);
    }
    for (const auto& kv : additions) {
        const std::wstring s = kv.first + L"=" + kv.second;
        env.insert(env.end(), s.begin(), s.end());
        env.push_back(L'\0');
    }
    env.push_back(L'\0');
    return env;
}
bool write_file(const std::wstring& path, const void* data, std::size_t length) {
    std::ofstream f(path.c_str(), std::ios::binary | std::ios::trunc);
    if (!f) return false;
    if (length) f.write(static_cast<const char*>(data), static_cast<std::streamsize>(length));
    return f.good();
}
bool append_file(const std::wstring& path, const std::string& text) {
    HANDLE f = CreateFileW(path.c_str(), FILE_APPEND_DATA,
                           FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                           OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    SetFilePointer(f, 0, nullptr, FILE_END);
    DWORD written = 0;
    const BOOL ok = WriteFile(f, text.data(), static_cast<DWORD>(text.size()), &written, nullptr);
    CloseHandle(f);
    return ok != FALSE;
}
bool write_file_raw(const std::wstring& path, const void* data, std::size_t length) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    const BOOL ok = length == 0 ? TRUE
        : WriteFile(f, data, static_cast<DWORD>(length), &written, nullptr);
    CloseHandle(f);
    return ok != FALSE;
}
bool read_local_window(uint64_t base, std::size_t length, std::vector<uint8_t>& out) {
    out.assign(length, 0);
    std::vector<uint8_t> tmp(length);
    SIZE_T got = 0;
    if (ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<LPCVOID>(base),
                          tmp.data(), length, &got) && got == length) {
        out = std::move(tmp);
        return true;
    }
    const uint64_t start = base, end = base + static_cast<uint64_t>(length);
    for (uint64_t p = start & ~uint64_t(0xfff); p < end; p += 0x1000u) {
        const uint64_t lo = p > start ? p : start;
        const uint64_t hi = (p + 0x1000u) < end ? (p + 0x1000u) : end;
        if (lo >= hi) continue;
        const std::size_t n = static_cast<std::size_t>(hi - lo);
        SIZE_T g = 0;
        if (ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<LPCVOID>(lo),
                              out.data() + static_cast<std::size_t>(lo - start), n, &g) &&
            g > 0) {
        }
    }
    return true;
}
bool get_thread_context(void* thread, Arch arch, Snap& snap, std::string& err) {
    snap = Snap{};
    const HANDLE th = static_cast<HANDLE>(thread);
    if (arch == Arch::wow64) {
#if defined(_WIN64)
        WOW64_CONTEXT c{};
        c.ContextFlags = WOW64_CONTEXT_ALL;
        if (!Wow64GetThreadContext(th, &c)) {
            snap.error = "Wow64GetThreadContext failed: " + std::to_string(GetLastError());
            return false;
        }
        snap.arch = arch_name(arch);
        snap.ctxFlags = c.ContextFlags;
        snap.ip = c.Eip; snap.sp = c.Esp; snap.bp = c.Ebp; snap.di = c.Edi; snap.flags = c.EFlags;
        snap.dr[0] = c.Dr0; snap.dr[1] = c.Dr1; snap.dr[2] = c.Dr2; snap.dr[3] = c.Dr3;
        snap.dr[6] = c.Dr6; snap.dr[7] = c.Dr7;
        snap.gpr = {{"eax",c.Eax},{"ecx",c.Ecx},{"edx",c.Edx},{"ebx",c.Ebx},
                    {"esp",c.Esp},{"ebp",c.Ebp},{"esi",c.Esi},{"edi",c.Edi},
                    {"eip",c.Eip},{"eflags",c.EFlags}};
        snap.seg = {{"cs",c.SegCs},{"ss",c.SegSs},{"ds",c.SegDs},
                    {"es",c.SegEs},{"fs",c.SegFs},{"gs",c.SegGs}};
        snap.ok = true;
        return true;
#else
        snap.error = "Wow64GetThreadContext unavailable in a 32-bit debugger";
        return false;
#endif
    }
    if (arch == Arch::x64) {
#if defined(_WIN64)
        CONTEXT c{};
        c.ContextFlags = CONTEXT_ALL;
        if (!GetThreadContext(th, &c)) {
            snap.error = "GetThreadContext failed: " + std::to_string(GetLastError());
            return false;
        }
        snap.arch = arch_name(arch);
        snap.ctxFlags = c.ContextFlags;
        snap.ip = c.Rip; snap.sp = c.Rsp; snap.bp = c.Rbp; snap.di = c.Rdi; snap.flags = c.EFlags;
        snap.dr[0] = c.Dr0; snap.dr[1] = c.Dr1; snap.dr[2] = c.Dr2; snap.dr[3] = c.Dr3;
        snap.dr[6] = c.Dr6; snap.dr[7] = c.Dr7;
        snap.gpr = {{"rax",c.Rax},{"rcx",c.Rcx},{"rdx",c.Rdx},{"rbx",c.Rbx},
                    {"rsp",c.Rsp},{"rbp",c.Rbp},{"rsi",c.Rsi},{"rdi",c.Rdi},
                    {"r8",c.R8},{"r9",c.R9},{"r10",c.R10},{"r11",c.R11},
                    {"r12",c.R12},{"r13",c.R13},{"r14",c.R14},{"r15",c.R15},
                    {"rip",c.Rip},{"eflags",c.EFlags}};
        snap.seg = {{"cs",c.SegCs},{"ss",c.SegSs},{"ds",c.SegDs},
                    {"es",c.SegEs},{"fs",c.SegFs},{"gs",c.SegGs}};
        snap.ok = true;
        return true;
#else
        snap.error = "native x64 context needs a 64-bit debugger";
        return false;
#endif
    }
#if defined(_WIN64)
    snap.error = err = "32-bit target requires Wow64GetThreadContext from a 64-bit debugger";
    return false;
#else
    CONTEXT c{};
    c.ContextFlags = CONTEXT_ALL;
    if (!GetThreadContext(th, &c)) {
        snap.error = err = "GetThreadContext failed: " + std::to_string(GetLastError());
        return false;
    }
    snap.arch = arch_name(arch);
    snap.ctxFlags = c.ContextFlags;
    snap.ip = c.Eip; snap.sp = c.Esp; snap.bp = c.Ebp; snap.di = c.Edi; snap.flags = c.EFlags;
    snap.dr[0] = c.Dr0; snap.dr[1] = c.Dr1; snap.dr[2] = c.Dr2; snap.dr[3] = c.Dr3;
    snap.dr[6] = c.Dr6; snap.dr[7] = c.Dr7;
    snap.gpr = {{"eax",c.Eax},{"ecx",c.Ecx},{"edx",c.Edx},{"ebx",c.Ebx},
                {"esp",c.Esp},{"ebp",c.Ebp},{"esi",c.Esi},{"edi",c.Edi},
                {"eip",c.Eip},{"eflags",c.EFlags}};
    snap.seg = {{"cs",c.SegCs},{"ss",c.SegSs},{"ds",c.SegDs},
                {"es",c.SegEs},{"fs",c.SegFs},{"gs",c.SegGs}};
    snap.ok = true;
    return true;
#endif
}
bool set_debug_registers(void* thread, Arch arch,
                         const std::array<uint64_t, constants::kMaxDebugRegisters>& addrs,
                         bool clear, std::string& err) {
    const HANDLE th = static_cast<HANDLE>(thread);
    std::size_t active = 0;
    for (uint64_t a : addrs) if (a != 0) ++active;
    const uint32_t dr7 = clear ? 0u : dr7_for_count(active);
    if (arch == Arch::wow64) {
#if defined(_WIN64)
        WOW64_CONTEXT c{};
        c.ContextFlags = WOW64_CONTEXT_DEBUG_REGISTERS;
        if (!Wow64GetThreadContext(th, &c)) { err = "Wow64GetThreadContext(debug) failed"; return false; }
        c.Dr0 = (!clear && active > 0) ? static_cast<DWORD>(addrs[0]) : 0;
        c.Dr1 = (!clear && active > 1) ? static_cast<DWORD>(addrs[1]) : 0;
        c.Dr2 = (!clear && active > 2) ? static_cast<DWORD>(addrs[2]) : 0;
        c.Dr3 = (!clear && active > 3) ? static_cast<DWORD>(addrs[3]) : 0;
        c.Dr6 = 0;
        c.Dr7 = dr7;
        if (!Wow64SetThreadContext(th, &c)) {
            err = "Wow64SetThreadContext failed: " + std::to_string(GetLastError());
            return false;
        }
        return true;
#else
        (void)th; (void)dr7;
        err = "Wow64SetThreadContext unavailable in a 32-bit debugger";
        return false;
#endif
    }
    CONTEXT c{};
    c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
    if (!GetThreadContext(th, &c)) { err = "GetThreadContext(debug) failed"; return false; }
#if defined(_WIN64)
    if (arch == Arch::x64) {
        c.Dr0 = (!clear && active > 0) ? addrs[0] : 0;
        c.Dr1 = (!clear && active > 1) ? addrs[1] : 0;
        c.Dr2 = (!clear && active > 2) ? addrs[2] : 0;
        c.Dr3 = (!clear && active > 3) ? addrs[3] : 0;
    } else
#endif
    {
        c.Dr0 = (!clear && active > 0) ? static_cast<DWORD>(addrs[0]) : 0;
        c.Dr1 = (!clear && active > 1) ? static_cast<DWORD>(addrs[1]) : 0;
        c.Dr2 = (!clear && active > 2) ? static_cast<DWORD>(addrs[2]) : 0;
        c.Dr3 = (!clear && active > 3) ? static_cast<DWORD>(addrs[3]) : 0;
    }
    c.Dr6 = 0;
    c.Dr7 = dr7;
    if (!SetThreadContext(th, &c)) {
        err = "SetThreadContext failed: " + std::to_string(GetLastError());
        return false;
    }
    return true;
}
bool arm_debug_registers(uint32_t pid, const std::vector<uint64_t>& addrs,
                         uint32_t excludeTid, std::string& err) {
    std::vector<ThreadEntry> threads;
    if (!enumerate_threads(pid, threads, err)) return false;
    std::array<uint64_t, constants::kMaxDebugRegisters> dr{};
    for (std::size_t i = 0; i < addrs.size() && i < dr.size(); ++i) dr[i] = addrs[i];
    bool any = false;
    for (const auto& t : threads) {
        if (excludeTid != 0 && t.tid == excludeTid) continue;
        HANDLE th = OpenThread(constants::kThreadGetContext | constants::kThreadSetContext,
                               FALSE, t.tid);
        if (!th) continue;
        bool wow = false;
        std::string werr;
        HANDLE target = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, pid);
        if (target) {
            (void)query_wow64_process(static_cast<void*>(target), wow, werr);
            CloseHandle(target);
        }
        std::string derr;
        if (set_debug_registers(th, wow ? Arch::wow64 : Arch::x86, dr, false, derr)) any = true;
        CloseHandle(th);
    }
    if (!any) err = "no thread accepted debug registers";
    return any;
}
bool clear_debug_registers(uint32_t pid, uint32_t excludeTid, std::string& err) {
    std::vector<ThreadEntry> threads;
    if (!enumerate_threads(pid, threads, err)) return false;
    std::array<uint64_t, constants::kMaxDebugRegisters> zero{};
    bool any = false;
    for (const auto& t : threads) {
        if (excludeTid != 0 && t.tid == excludeTid) continue;
        HANDLE th = OpenThread(constants::kThreadGetContext | constants::kThreadSetContext,
                               FALSE, t.tid);
        if (!th) continue;
        if (set_debug_registers(th, Arch::x86, zero, true, err)) any = true;
        CloseHandle(th);
    }
    return any;
}
bool set_trap_flag_all(uint32_t pid, bool enable, uint32_t excludeTid, std::string& err) {
    std::vector<ThreadEntry> threads;
    if (!enumerate_threads(pid, threads, err)) return false;
    bool any = false;
    for (const auto& t : threads) {
        if (excludeTid != 0 && t.tid == excludeTid) continue;
        HANDLE th = OpenThread(constants::kThreadGetContext | constants::kThreadSetContext,
                               FALSE, t.tid);
        if (!th) continue;
        CONTEXT c{};
        c.ContextFlags = CONTEXT_FULL;
        if (GetThreadContext(th, &c)) {
            c.EFlags = static_cast<DWORD>(enable ? eflags_with_tf(c.EFlags)
                              : static_cast<DWORD>(eflags_clear(c.EFlags, constants::kEflagsTrapFlag)));
            if (SetThreadContext(th, &c)) any = true;
        }
        CloseHandle(th);
    }
    return any;
}
bool create_process(const std::wstring& executable, const std::wstring& commandLine,
                    const std::vector<wchar_t>* environment, uint32_t flags,
                    const wchar_t* cwd, ProcessInfo& pi, std::string& err) {
    std::vector<wchar_t> cmd(commandLine.begin(), commandLine.end());
    cmd.push_back(L'\0');
    STARTUPINFOW si{};
    si.cb = static_cast<DWORD>(sizeof si);
    PROCESS_INFORMATION raw{};
    wchar_t* env = environment && !environment->empty()
                 ? const_cast<wchar_t*>(environment->data()) : nullptr;
    if (!CreateProcessW(executable.c_str(), cmd.data(), nullptr, nullptr, FALSE,
                        flags, env, cwd, &si, &raw)) {
        err = "CreateProcessW failed: " + std::to_string(GetLastError());
        return false;
    }
    pi.process    = raw.hProcess;
    pi.thread     = raw.hThread;
    pi.pid        = raw.dwProcessId;
    pi.tid        = raw.dwThreadId;
    return true;
}
bool inject_dll(void* process, const std::wstring& dllPath,
                InjectResult& result, std::string& err) {
    const std::size_t len = (dllPath.size() + 1u) * sizeof(wchar_t);
    LPVOID remote = VirtualAllocEx(static_cast<HANDLE>(process), nullptr, len,
                                    constants::kMemCommit | constants::kMemReserve,
                                    constants::kPageReadwrite);
    if (!remote) { err = "VirtualAllocEx failed"; return false; }
    if (!WriteProcessMemory(static_cast<HANDLE>(process), remote, dllPath.c_str(), len, nullptr)) {
        err = "WriteProcessMemory(path) failed";
        VirtualFreeEx(static_cast<HANDLE>(process), remote, 0, constants::kMemRelease);
        return false;
    }
    FARPROC load = GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW");
    if (!load) {
        err = "LoadLibraryW not found";
        VirtualFreeEx(static_cast<HANDLE>(process), remote, 0, constants::kMemRelease);
        return false;
    }
    HANDLE th = CreateRemoteThread(static_cast<HANDLE>(process), nullptr, 0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(reinterpret_cast<void*>(load)),
        remote, 0, nullptr);
    if (!th) {
        err = "CreateRemoteThread failed: " + std::to_string(GetLastError());
        VirtualFreeEx(static_cast<HANDLE>(process), remote, 0, constants::kMemRelease);
        return false;
    }
    uint32_t code = 0;
    const bool waited = wait_thread(th, constants::kLoadLibraryTimeoutMs, code);
    result.remotePath = remote;
    result.thread = th;
    result.moduleBase = code;
    CloseHandle(th);
    VirtualFreeEx(static_cast<HANDLE>(process), remote, 0, constants::kMemRelease);
    if (!waited) { err = "LoadLibraryW thread did not signal"; return false; }
    if (code == 0 || code == 0xc0000000u) { err = "LoadLibraryW returned failure"; return false; }
    return true;
}
bool wait_thread(void* thread, uint32_t milliseconds, uint32_t& exitCode) {
    const DWORD r = WaitForSingleObject(static_cast<HANDLE>(thread), milliseconds);
    if (r == WAIT_OBJECT_0) return GetExitCodeThread(static_cast<HANDLE>(thread),
                                                     reinterpret_cast<LPDWORD>(&exitCode)) != FALSE;
    return false;
}
bool suspend_thread(void* thread) {
    return SuspendThread(static_cast<HANDLE>(thread)) != static_cast<DWORD>(-1);
}
bool resume_thread(void* thread) {
    return ResumeThread(static_cast<HANDLE>(thread)) != static_cast<DWORD>(-1);
}
bool terminate_process(void* process, uint32_t exitCode) {
    return TerminateProcess(static_cast<HANDLE>(process), exitCode) != FALSE;
}
bool read_u32(void* process, uint64_t address, uint32_t& value) {
    SIZE_T got = 0;
    return ReadProcessMemory(static_cast<HANDLE>(process), reinterpret_cast<LPCVOID>(address),
                             &value, 4, &got) && got == 4;
}
bool read_u8(void* process, uint64_t address, uint8_t& value) {
    SIZE_T got = 0;
    return ReadProcessMemory(static_cast<HANDLE>(process), reinterpret_cast<LPCVOID>(address),
                             &value, 1, &got) && got == 1;
}
bool write_u32(void* process, uint64_t address, uint32_t value) {
    SIZE_T got = 0;
    return WriteProcessMemory(static_cast<HANDLE>(process), reinterpret_cast<LPVOID>(address),
                              &value, 4, &got) && got == 4;
}
bool write_u8(void* process, uint64_t address, uint8_t value) {
    SIZE_T got = 0;
    return WriteProcessMemory(static_cast<HANDLE>(process), reinterpret_cast<LPVOID>(address),
                              &value, 1, &got) && got == 1;
}
MemWindow read_window(void* process, uint64_t base, std::size_t length) {
    MemWindow w;
    w.requestedBase = base;
    w.requestedLen = length;
    w.bytes.assign(length, 0);
    std::vector<uint8_t> tmp(length);
    SIZE_T got = 0;
    if (ReadProcessMemory(static_cast<HANDLE>(process), reinterpret_cast<LPCVOID>(base),
                          tmp.data(), length, &got) && got == length) {
        w.bytes = std::move(tmp);
        w.ranges.emplace_back(base, length);
        return w;
    }
    const uint64_t start = base, end = base + static_cast<uint64_t>(length);
    for (uint64_t p = start & ~uint64_t(0xfff); p < end; p += 0x1000u) {
        const uint64_t lo = p > start ? p : start;
        const uint64_t hi = (p + 0x1000u) < end ? (p + 0x1000u) : end;
        if (lo >= hi) continue;
        const std::size_t n = static_cast<std::size_t>(hi - lo);
        SIZE_T g = 0;
        std::vector<uint8_t> page(n);
        if (ReadProcessMemory(static_cast<HANDLE>(process), reinterpret_cast<LPCVOID>(lo),
                              page.data(), n, &g) && g > 0) {
            std::memcpy(w.bytes.data() + static_cast<std::size_t>(lo - start), page.data(), g);
            w.ranges.emplace_back(lo, static_cast<std::size_t>(g));
        }
    }
    return w;
}
bool patch_peb(void* process, Arch arch, std::vector<std::string>& lines) {
    uint64_t peb = 0;
    std::string err;
    if (!query_peb_address(process, arch, peb, err)) { lines.push_back(err); return false; }
    const PebOffsets off = peb_offsets(arch);
    const bool native64 = (arch == Arch::x64);
    char buf[192];
    std::snprintf(buf, sizeof buf, "PEB=%llx (%s)", static_cast<unsigned long long>(peb),
                  arch_name(arch));
    lines.push_back(buf);
    uint8_t bd = 0xff;
    if (read_u8(process, peb + off.beingDebugged, bd) &&
        write_u8(process, peb + off.beingDebugged, 0)) {
        std::snprintf(buf, sizeof buf, "BeingDebugged@+0x%x: 0x%02x -> 0x00",
                      off.beingDebugged, bd);
        lines.push_back(buf);
    } else lines.push_back("BeingDebugged patch failed");
    uint32_t ng = 0;
    if (read_u32(process, peb + off.ntGlobalFlag, ng) &&
        write_u32(process, peb + off.ntGlobalFlag, 0)) {
        std::snprintf(buf, sizeof buf, "NtGlobalFlag@+0x%x: %08x -> 00000000",
                      off.ntGlobalFlag, ng);
        lines.push_back(buf);
    } else lines.push_back("NtGlobalFlag patch failed");
    uint64_t heap = 0;
    if (!read_u64_as_u32_or_ptr(static_cast<HANDLE>(process), peb + off.processHeap,
                                native64, heap) || !heap) {
        lines.push_back("heap: ProcessHeap null/unreadable, skipped");
        return true;
    }
    for (std::size_t i = 0; i < off.heapFlagCount; ++i) {
        const uint32_t fo = off.heapFlagCandidates[i];
        uint32_t oldv = 0;
        if (!read_u32(process, heap + fo, oldv)) continue;
        if (!(oldv & 0x2u) || (oldv & ~constants::kHeapPlausibleMask)) continue;
        const uint32_t newv = oldv & ~constants::kHeapDebugBits;
        if (!write_u32(process, heap + fo, newv)) continue;
        std::snprintf(buf, sizeof buf, "heap.Flags@+0x%x: %08x -> %08x", fo, oldv, newv);
        lines.push_back(buf);
        const uint32_t ffo = fo + constants::kHeapForceFlagsOffset;
        uint32_t force = 0;
        if (read_u32(process, heap + ffo, force) && force != 0 &&
            (force & ~constants::kHeapPlausibleMask) == 0) {
            const uint32_t fnew = force & ~constants::kHeapDebugBits;
            if (write_u32(process, heap + ffo, fnew)) {
                std::snprintf(buf, sizeof buf, "heap.ForceFlags@+0x%x: %08x -> %08x",
                              ffo, force, fnew);
                lines.push_back(buf);
            }
        }
        return true;
    }
    lines.push_back("heap flags: no candidate passed plausibility check, skipped");
    return true;
}
uint64_t resolve_export(void* process, uint64_t moduleBase, const char* name) {
    unsigned char dos[0x40]{};
    SIZE_T g = 0;
    if (!ReadProcessMemory(static_cast<HANDLE>(process), reinterpret_cast<LPCVOID>(moduleBase),
                           dos, sizeof dos, &g) || g < 0x40) return 0;
    uint32_t lfa = 0;
    std::memcpy(&lfa, dos + 0x3c, 4);
    if (!lfa || lfa > 0x100000u) return 0;
    unsigned char coff[24]{};
    if (!ReadProcessMemory(static_cast<HANDLE>(process),
                           reinterpret_cast<LPCVOID>(moduleBase + lfa), coff, sizeof coff, &g))
        return 0;
    const uint16_t machine = static_cast<uint16_t>(coff[4] | (coff[5] << 8));
    const uint32_t ddOff = (machine == constants::kMachineX64)
                           ? constants::kDataDirectoryOffsetX64
                           : constants::kDataDirectoryOffsetX86;
    uint32_t expRva = 0;
    if (!read_u32(process, moduleBase + lfa + 24u + ddOff, expRva) || !expRva) return 0;
    uint32_t nFunc = 0, nNames = 0, aFunc = 0, aNames = 0, aOrd = 0;
    if (!read_u32(process, moduleBase + expRva + 20u, nFunc) ||
        !read_u32(process, moduleBase + expRva + 24u, nNames) ||
        !read_u32(process, moduleBase + expRva + 28u, aFunc)  ||
        !read_u32(process, moduleBase + expRva + 32u, aNames) ||
        !read_u32(process, moduleBase + expRva + 36u, aOrd)) return 0;
    if (nNames > 100000u) return 0;
    for (uint32_t i = 0; i < nNames; ++i) {
        uint32_t nr = 0;
        if (!read_u32(process, moduleBase + aNames + static_cast<uint64_t>(i) * 4u, nr)) continue;
        char nb[128]{};
        SIZE_T ng = 0;
        if (!ReadProcessMemory(static_cast<HANDLE>(process),
                               reinterpret_cast<LPCVOID>(moduleBase + nr), nb,
                               sizeof nb - 1u, &ng)) continue;
        if (std::strcmp(nb, name) != 0) continue;
        uint16_t ord = 0;
        SIZE_T og = 0;
        if (!ReadProcessMemory(static_cast<HANDLE>(process),
                               reinterpret_cast<LPCVOID>(moduleBase + aOrd +
                                   static_cast<uint64_t>(i) * 2u), &ord, 2, &og)) continue;
        uint32_t fr = 0;
        if (!read_u32(process, moduleBase + aFunc + static_cast<uint64_t>(ord) * 4u, fr)) continue;
        return moduleBase + fr;
    }
    return 0;
}
bool set_guard_pages(void* process, uint64_t imageBase, const uint32_t* rvas,
                     std::size_t count, std::vector<uint32_t>& oldProtection,
                     std::string& err) {
    oldProtection.clear();
    for (std::size_t i = 0; i < count; ++i) {
        DWORD old = 0;
        LPVOID va = reinterpret_cast<LPVOID>(imageBase + rvas[i]);
        const BOOL ok = VirtualProtectEx(static_cast<HANDLE>(process), va, 0x1000u,
                                         constants::kPageGuardExecuteRw, &old);
        if (!ok) { err = "VirtualProtectEx(PAGE_GUARD) failed: " +
                         std::to_string(GetLastError()); return false; }
        oldProtection.push_back(old);
    }
    return true;
}
bool emulate_api_at_breakpoint(void* process, void* thread, Arch arch, BpKind kind,
                               uint64_t apiVa, std::vector<std::string>& lines,
                               std::string& err) {
    (void)apiVa;
    uint32_t esp = 0, cls = 0, ret = 0;
    SIZE_T g = 0;
    const HANDLE proc = static_cast<HANDLE>(process);
    const HANDLE th = static_cast<HANDLE>(thread);
    if (arch == Arch::wow64) {
#if defined(_WIN64)
        WOW64_CONTEXT c{};
        c.ContextFlags = WOW64_CONTEXT_ALL;
        if (!Wow64GetThreadContext(th, &c)) { err = "Wow64GetThreadContext failed"; return false; }
        esp = c.Esp;
        if (!read_u32(proc, esp, ret) || !read_u32(proc, esp + 8u, cls)) return false;
        const bool fake = spoof_class_matches(kind, cls);
        char b[200];
        std::snprintf(b, sizeof b, "%s class=%u %s",
                      kind == BpKind::set_information_thread ? "NtSetInformationThread"
                                                             : "NtQueryInformationProcess",
                      cls, fake ? "(spoofed)" : "(passed through)");
        lines.push_back(b);
        c.EFlags = static_cast<DWORD>(eflags_with_rf(c.EFlags));
        if (!fake) return Wow64SetThreadContext(th, &c) != FALSE;
        if (kind == BpKind::query_information_process) {
            uint32_t outBuf = 0, outLen = 0;
            if (read_u32(proc, esp + 12u, outBuf) && read_u32(proc, esp + 16u, outLen) &&
                outBuf && outLen <= 0x10000u) {
                std::vector<uint8_t> zero(outLen, 0);
                WriteProcessMemory(proc, reinterpret_cast<LPVOID>(static_cast<std::uintptr_t>(outBuf)),
                                   zero.data(), zero.size(), &g);
            }
        }
        c.Eax = 0;
        c.Eip = ret;
        c.Esp = emulate_stdcall_esp(esp, kind);
        c.Dr6 = 0;
        return Wow64SetThreadContext(th, &c) != FALSE;
#else
        (void)g; (void)cls; (void)ret; (void)proc;
        err = "WOW64 emulation needs a 64-bit debugger";
        return false;
#endif
    }
    CONTEXT c{};
    c.ContextFlags = CONTEXT_ALL;
    if (!GetThreadContext(th, &c)) { err = "GetThreadContext failed"; return false; }
#if defined(_WIN64)
    if (arch == Arch::x64) {
        lines.push_back("api spoof: x64 native calling convention not emulated");
        return true;
    }
#endif
#if defined(_WIN64)
    esp = static_cast<uint32_t>(c.Rsp);
#else
    esp = c.Esp;
#endif
    if (!read_u32(proc, esp, ret) || !read_u32(proc, esp + 8u, cls)) return false;
    const bool fake = spoof_class_matches(kind, cls);
    char b[200];
    std::snprintf(b, sizeof b, "%s class=%u %s",
                  kind == BpKind::set_information_thread ? "NtSetInformationThread"
                                                         : "NtQueryInformationProcess",
                  cls, fake ? "(spoofed)" : "(passed through)");
    lines.push_back(b);
#if defined(_WIN64)
    c.EFlags = static_cast<DWORD>(eflags_with_rf(static_cast<uint64_t>(c.EFlags)));
#else
    c.EFlags = static_cast<DWORD>(eflags_with_rf(c.EFlags));
#endif
    if (!fake) return SetThreadContext(th, &c) != FALSE;
    if (kind == BpKind::query_information_process) {
        uint32_t outBuf = 0, outLen = 0;
        if (read_u32(proc, esp + 12u, outBuf) && read_u32(proc, esp + 16u, outLen) &&
            outBuf && outLen <= 0x10000u) {
            std::vector<uint8_t> zero(outLen, 0);
            WriteProcessMemory(proc, reinterpret_cast<LPVOID>(static_cast<std::uintptr_t>(outBuf)), zero.data(), zero.size(), &g);
        }
    }
#if defined(_WIN64)
    c.Rax = 0;
    c.Rip = ret;
    c.Rsp = emulate_stdcall_esp(esp, kind);
#else
    c.Eax = 0;
    c.Eip = ret;
    c.Esp = emulate_stdcall_esp(esp, kind);
#endif
    c.Dr6 = 0;
    return SetThreadContext(th, &c) != FALSE;
}
#endif
}
}
