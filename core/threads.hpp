#ifndef VMP_RECOVER_THREADS_HPP
#define VMP_RECOVER_THREADS_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp {
namespace threads {
namespace constants {
constexpr uint32_t kCreateSuspended          = 0x00000004u;
constexpr uint32_t kCreateUnicodeEnvironment = 0x00000400u;
constexpr uint32_t kDebugProcess             = 0x00000001u;
constexpr uint32_t kDebugOnlyThisProcess     = 0x00000002u;
constexpr uint32_t kProcessAllAccess         = 0x001F03FFu;
constexpr uint32_t kTh32csSnapThread  = 0x00000004u;
constexpr uint32_t kTh32csSnapModule  = 0x00000008u;
constexpr uint32_t kTh32csSnapModule32= 0x00000010u;
constexpr uint32_t kThreadGetContext  = 0x0008u;
constexpr uint32_t kThreadSetContext  = 0x0010u;
constexpr uint32_t kMemCommit        = 0x1000u;
constexpr uint32_t kMemReserve       = 0x2000u;
constexpr uint32_t kMemRelease       = 0x8000u;
constexpr uint32_t kPageReadwrite    = 0x04u;
constexpr uint32_t kPageGuardExecuteRw = 0x140u;
constexpr uint32_t kContextDebugRegisters    = 0x00010000u;
constexpr uint32_t kContextDebugRegistersX86 = 0x00010010u;
constexpr uint32_t kContextDebugRegistersX64 = 0x00100010u;
constexpr uint32_t kContextFull           = 0x0000000Bu;
constexpr uint32_t kWow64ContextAll       = 0x0001003Fu;
constexpr uint32_t kContextAllX64         = 0x0010001Fu;
constexpr uint32_t kExceptionBreakpoint      = 0x80000003u;
constexpr uint32_t kExceptionSingleStep      = 0x80000004u;
constexpr uint32_t kWow64SingleStep          = 0x4000001Eu;
constexpr uint32_t kWow64Breakpoint          = 0x4000001Fu;
constexpr uint32_t kStatusGuardPageViolation = 0x80000001u;
constexpr uint32_t kStatusInvalidHandle      = 0xC0000008u;
constexpr uint32_t kThreadHideFromDebugger        = 0x11u;
constexpr uint32_t kProcessBasicInformation       = 0u;
constexpr uint32_t kProcessWow64Information       = 26u;
constexpr uint32_t kProcessDebugPort              = 7u;
constexpr uint32_t kProcessDebugObjectHandle      = 30u;
constexpr uint32_t kProcessDebugFlags             = 31u;
constexpr uint32_t kSystemKernelDebuggerInformation= 0x23u;
constexpr uint64_t kEflagsTrapFlag   = 0x00000100ull;
constexpr uint64_t kEflagsResumeFlag = 0x00010000ull;
constexpr std::size_t kWow64ContextSize = 716u;
constexpr std::size_t kWow64EipOffset   = 184u;
constexpr std::size_t kWow64EspOffset   = 196u;
constexpr uint16_t kMachineX86        = 0x014cu;
constexpr uint16_t kMachineX64        = 0x8664u;
constexpr uint32_t kOriginalImageBase = 0x00400000u;
constexpr uint32_t kDumpImageBase     = 0x007C0000u;
constexpr uint32_t kEntryPointRva     = 0x053D8BF4u;
constexpr uint32_t kDispatcherRva     = 0x044B7A77u;
constexpr uint32_t kOpcodeLookupRva   = 0x044188A0u;
constexpr uint32_t kDataDirectoryOffsetX86 = 96u;
constexpr uint32_t kDataDirectoryOffsetX64 = 112u;
constexpr uint32_t kPebBeingDebuggedOffset = 0x02u;
constexpr uint32_t kPebNtGlobalFlagX86    = 0x68u;
constexpr uint32_t kPebNtGlobalFlagX64    = 0xBCu;
constexpr uint32_t kPebProcessHeapX86     = 0x18u;
constexpr uint32_t kPebProcessHeapX64     = 0x30u;
constexpr uint32_t kHeapDebugBits         = 0x40000060u;
constexpr uint32_t kHeapPlausibleMask     = 0x4007FFFFu;
constexpr uint32_t kHeapForceFlagsOffset  = 0x04u;
constexpr uint32_t kPebLdrOffset       = 0x0Cu;
constexpr uint32_t kLdrLoadOrderOffset = 0x0Cu;
constexpr uint32_t kLdrDllBaseOffset   = 0x18u;
constexpr uint32_t kLdrSizeOfImageOffset=0x20u;
constexpr uint32_t kLdrNameLenOffset   = 0x2Cu;
constexpr uint32_t kLdrNameBufOffset   = 0x30u;
constexpr std::size_t kModuleWalkCap   = 512u;
constexpr std::size_t kMaxDebugRegisters = 4u;
constexpr std::size_t kMaxArmedBps       = 4u;
constexpr uint32_t kLoadLibraryTimeoutMs = 15000u;
constexpr uint32_t kLoaderInt3           = 0x80000003u;
}
enum class Arch : uint8_t { x86, x64, wow64 };
enum class BpKind : uint8_t {
    target                    = 0,
    set_information_thread    = 1,
    query_information_process = 2
};
struct ThreadEntry {
    uint32_t pid = 0;
    uint32_t tid = 0;
};
struct ModuleEntry {
    uint32_t pid  = 0;
    uint64_t base = 0;
    uint64_t size = 0;
    std::wstring name;
};
struct RegPair {
    const char* name = nullptr;
    uint64_t value   = 0;
};
struct Snap {
    std::string arch;
    uint64_t ip = 0, sp = 0, bp = 0, di = 0, flags = 0;
    uint64_t dr[8]{};
    uint32_t ctxFlags = 0;
    bool ok = false;
    std::string error;
    std::vector<RegPair> gpr;
    std::vector<RegPair> seg;
};
struct ProcessInfo {
    void* process    = nullptr;
    void* thread     = nullptr;
    uint32_t pid     = 0;
    uint32_t tid     = 0;
    uint64_t imageBase=0;
    Arch arch        = Arch::x86;
};
struct InjectResult {
    void* remotePath = nullptr;
    void* thread     = nullptr;
    uint32_t moduleBase = 0;
};
struct MemWindow {
    uint64_t requestedBase = 0;
    std::size_t requestedLen = 0;
    std::vector<uint8_t> bytes;
    std::vector<std::pair<uint64_t, std::size_t>> ranges;
    std::size_t total_read() const noexcept;
};
struct PebOffsets {
    uint32_t beingDebugged = constants::kPebBeingDebuggedOffset;
    uint32_t ntGlobalFlag  = constants::kPebNtGlobalFlagX86;
    uint32_t processHeap   = constants::kPebProcessHeapX86;
    std::array<uint32_t, 4> heapFlagCandidates{{0x0Cu, 0x10u, 0x40u, 0u}};
    std::size_t heapFlagCount = 3u;
};
struct EvidenceByte {
    const char* id = nullptr;
    const char* source = nullptr;
    uint64_t rva = 0;
    const char* bytes = nullptr;
};
uint32_t dr7_for_count(std::size_t n) noexcept;
uint32_t dr7_for_slots_bf14(std::size_t n) noexcept;
bool     dr7_slot_enabled(uint32_t dr7, unsigned slot) noexcept;
unsigned dr7_slot_rw(uint32_t dr7, unsigned slot) noexcept;
unsigned dr7_slot_len(uint32_t dr7, unsigned slot) noexcept;
int match_debug_target(uint64_t eip, const uint64_t* targets, std::size_t n,
                       int64_t tolerance) noexcept;
uint64_t eflags_with_rf(uint64_t flags) noexcept;
uint64_t eflags_with_tf(uint64_t flags) noexcept;
uint64_t eflags_clear(uint64_t flags, uint64_t mask) noexcept;
bool is_single_step_exception(uint32_t code) noexcept;
bool is_wow64_breakpoint(uint32_t code) noexcept;
bool is_loader_breakpoint(uint32_t code) noexcept;
bool is_guard_page_violation(uint32_t code) noexcept;
bool is_invalid_handle_exception(uint32_t code) noexcept;
bool spoof_class_matches(BpKind kind, uint32_t informationClass) noexcept;
uint32_t stdcall_arg_bytes(BpKind kind) noexcept;
uint32_t emulate_stdcall_esp(uint32_t esp, BpKind kind) noexcept;
const char* arch_name(Arch arch) noexcept;
PebOffsets peb_offsets(Arch arch) noexcept;
std::string hex64(uint64_t value, int digits = 0);
std::string json_escape(const std::string& text);
std::string narrow(const wchar_t* text);
std::wstring widen(const std::string& text);
std::string format_context(const Snap& snap);
void apply_debug_regs_from_guard_hit(Snap& snap, uint64_t targetVa) noexcept;
void clear_debug_registers_in_snapshot(Snap& snap) noexcept;
void apply_single_step_resume(Snap& snap) noexcept;
bool parse_rva_list(const std::string& text, std::vector<uint64_t>& out);
bool parse_targets(const std::string& text, uint64_t imageBase,
                   std::vector<uint64_t>& out);
const std::vector<EvidenceByte>& evidence_table();
const EvidenceByte* find_evidence(const char* id);
#if defined(_WIN32)
bool query_wow64_process(void* process, bool& wow, std::string& err);
bool query_peb_address(void* process, Arch arch, uint64_t& peb, std::string& err);
bool enumerate_threads(uint32_t pid, std::vector<ThreadEntry>& out, std::string& err);
bool enumerate_modules(uint32_t pid, std::vector<ModuleEntry>& out, std::string& err);
uint64_t module_base(uint32_t pid, const wchar_t* name);
bool enumerate_modules_wow64(void* process, std::vector<ModuleEntry>& out,
                             std::string& err);
uint64_t module_base_wow64(void* process, const wchar_t* name);
bool read_pe_machine(const std::wstring& path, uint16_t& machine);
std::vector<wchar_t> build_environment(
    const std::vector<std::pair<std::wstring, std::wstring>>& additions);
bool write_file(const std::wstring& path, const void* data, std::size_t length);
bool append_file(const std::wstring& path, const std::string& text);
bool write_file_raw(const std::wstring& path, const void* data, std::size_t length);
bool read_local_window(uint64_t base, std::size_t length, std::vector<uint8_t>& out);
bool get_thread_context(void* thread, Arch arch, Snap& snap, std::string& err);
bool set_debug_registers(void* thread, Arch arch,
                         const std::array<uint64_t, constants::kMaxDebugRegisters>& addrs,
                         bool clear, std::string& err);
bool arm_debug_registers(uint32_t pid, const std::vector<uint64_t>& addrs,
                         uint32_t excludeTid, std::string& err);
bool clear_debug_registers(uint32_t pid, uint32_t excludeTid, std::string& err);
bool set_trap_flag_all(uint32_t pid, bool enable, uint32_t excludeTid,
                       std::string& err);
bool create_process(const std::wstring& executable, const std::wstring& commandLine,
                    const std::vector<wchar_t>* environment, uint32_t flags,
                    const wchar_t* cwd, ProcessInfo& pi, std::string& err);
bool inject_dll(void* process, const std::wstring& dllPath,
                InjectResult& result, std::string& err);
bool wait_thread(void* thread, uint32_t milliseconds, uint32_t& exitCode);
bool suspend_thread(void* thread);
bool resume_thread(void* thread);
bool terminate_process(void* process, uint32_t exitCode);
bool patch_peb(void* process, Arch arch, std::vector<std::string>& lines);
bool read_u32(void* process, uint64_t address, uint32_t& value);
bool read_u8 (void* process, uint64_t address, uint8_t& value);
bool write_u32(void* process, uint64_t address, uint32_t value);
bool write_u8 (void* process, uint64_t address, uint8_t value);
MemWindow read_window(void* process, uint64_t base, std::size_t length);
uint64_t resolve_export(void* process, uint64_t moduleBase, const char* name);
bool set_guard_pages(void* process, uint64_t imageBase,
                     const uint32_t* rvas, std::size_t count,
                     std::vector<uint32_t>& oldProtection, std::string& err);
bool emulate_api_at_breakpoint(void* process, void* thread, Arch arch,
                               BpKind kind, uint64_t apiVa,
                               std::vector<std::string>& lines,
                               std::string& err);
#endif
}
}
#endif
