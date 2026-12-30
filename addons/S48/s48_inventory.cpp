#include "s48_inventory.hpp"
#include <cstring>
namespace vmp311 {
namespace s48 {
namespace {
#include "ev_gen.inc"
constexpr std::uint32_t kBase = 0x007C0000u;
constexpr std::uint32_t kRvaUnwind = 0x18CBD78u;
constexpr std::uint32_t kRvaMarkerTable = 0xCC2D00u;
constexpr std::uint32_t kRvaIdTable = 0xCC2AC0u;
constexpr std::uint32_t kRvaCrcTable0 = 0xB24508u;
constexpr std::uint32_t kStatusInvalidHandle = 0xC0000008u;
constexpr std::uint32_t kStatusAccessViolation = 0xC0000005u;
constexpr std::uint32_t kStatusBreakpoint = 0x80000003u;
constexpr std::uint32_t kStatusSingleStep = 0x80000004u;
constexpr std::uint32_t kStatusWx86SingleStep = 0x4000001Eu;
constexpr std::uint32_t kStatusWx86Breakpoint = 0x4000001Fu;
constexpr std::uint32_t kStatusGuardPage = 0x80000001u;
const Row kRows[] = {
{"S48-D01a","IsDebuggerPresent",0xCC2D5D,kIsdbg_a,kIsdbg_aLen,Verdict::Confirmed,"plaintext hidden import"},
{"S48-D01b","IsDebuggerPresent",0xCCA540,kIsdbg_b,kIsdbg_bLen,Verdict::Confirmed,"second name copy"},
{"S48-D01c","IsDebuggerPresent",0x1C54E48,kIsdbg_sdk,kIsdbg_sdkLen,Verdict::Confirmed,"compiled SDK method signature"},
{"S48-D01d","IsDebuggerPresent",0xCC2D54,kMarker_isdbg,kMarker_isdbgLen,Verdict::Confirmed,"SDK marker table entry"},
{"S48-D02a","IsDebuggerPresent",0x560E543,kTeb_fs,kTeb_fsLen,Verdict::Confirmed,"FS segment read in mutated chain"},
{"S48-D02b","IsDebuggerPresent",0x98FAAD,kNtglobalflag,kNtglobalflagLen,Verdict::Unresolved,"CRT region reads PEB+0x68 bit 8"},
{"S48-D09","IsDebuggerPresent",kRvaUnwind,kUnwind,kUnwindLen,Verdict::Unresolved,"runtime symbol only"},
{"S48-D11","IsDebuggerPresent",0u,nullptr,0u,Verdict::Behavioral,"console x86 post-EP freeze"},
{"S48-D03","NtQueryInformationProcess",0x1D2E5D0,kQip,kQipLen,Verdict::Confirmed,"hidden import name"},
{"S48-D04","NtQueryInformationProcess",0x1D2E580,kSetthread,kSetthreadLen,Verdict::Confirmed,"hide-from-debugger primitive"},
{"S48-D05a","NtQueryInformationProcess",0x1D2E598,kQithread,kQithreadLen,Verdict::Confirmed,"hidden-thread confirmation"},
{"S48-D05b","NtQueryInformationProcess",0x1D2E5B4,kQsysinfo,kQsysinfoLen,Verdict::Confirmed,"kernel debugger query primitive"},
{"S48-D07","NtQueryInformationProcess",0x1D2E5EC,kNtclose,kNtcloseLen,Verdict::Confirmed,"invalid-handle trap"},
{"S48-D10a","NtQueryInformationProcess",0xCBF4A4,kDebugmode,kDebugmodeLen,Verdict::Confirmed,"Debug Mode option key"},
{"S48-D10b","NtQueryInformationProcess",0xCBF4B0,kDebugmode_help,kDebugmode_helpLen,Verdict::Confirmed,"help text names INT 03"},
{"S48-D12","NtQueryInformationProcess",0u,nullptr,0u,Verdict::Behavioral,"WOW64 event and context layout"},
{"S48-D08c","DR read",0u,nullptr,0u,Verdict::Absent,"no context API name in image"},
{"S48-DR01","DR read",0x2D41449,kDr0pat,kDr0patLen,Verdict::Unresolved,"DR0 read-shaped byte run"},
{"S48-DR02","DR read",0x2DC9800,kDr7pat,kDr7patLen,Verdict::Unresolved,"DR7 read-shaped byte run"},
{"S48-DR03","DR read",0xA10A57,kDr6pat,kDr6patLen,Verdict::Unresolved,"DR6 read-shaped byte run"},
{"S48-DR04","DR read",0u,nullptr,0u,Verdict::Behavioral,"aggregate over DR0 to DR3"},
{"S48-HF01","heap flags",0x98FAAD,kNtglobalflag,kNtglobalflagLen,Verdict::Unresolved,"generic NtGlobalFlag read"},
{"S48-HF02","heap flags",0u,nullptr,0u,Verdict::Unresolved,"PEB heap offsets only"},
{"S48-HF03","heap flags",0u,nullptr,0u,Verdict::Unresolved,"WOW64 PEB offsets only"},
{"S48-HF04","heap flags",0u,nullptr,0u,Verdict::Behavioral,"scrub values outside image"},
{"S48-T01a","timing",0xB21F90,kTickcount,kTickcountLen,Verdict::Confirmed,"wall-clock API name"},
{"S48-T01b","timing",0x1D364F0,kSysprecise,kSyspreciseLen,Verdict::Confirmed,"high-resolution API name"},
{"S48-T01c","timing",0x2D44068,kSystime,kSystimeLen,Verdict::Confirmed,"IAT trailing name pointer"},
{"S48-T01d","timing",0xA7A8A0,kSleep,kSleepLen,Verdict::Confirmed,"delay API name"},
{"S48-T02","timing",0x88F3D,kRdtsc1,kRdtsc1Len,Verdict::Unresolved,"opcode inside call displacement"},
{"S48-T03","timing",0x15634D,kRdtsc2,kRdtsc2Len,Verdict::Unresolved,"opcode inside call displacement"},
{"S48-T04","timing",0x2FEA3D2,kRdtsc3,kRdtsc3Len,Verdict::Unresolved,"opcode in XUT data"},
{"S48-T05","timing",0x31FC68,kCpuid,kCpuidLen,Verdict::Unresolved,"SSE2 feature probe"},
{"S48-INT01","INT3 and INT2D",0xCBF4B0,kDebugmode_help,kDebugmode_helpLen,Verdict::Confirmed,"INT 03 replaces original code"},
{"S48-INT02","INT3 and INT2D",0u,nullptr,0u,Verdict::Absent,"no INT 2D literal"},
{"S48-INT03","INT3 and INT2D",0u,nullptr,0u,Verdict::Behavioral,"first-chance routing by code"},
{"S48-FW01","FindWindow",0u,nullptr,0u,Verdict::Absent,"no window search API name"},
{"S48-VM01","virtualization artifacts",0xCC1D60,kVmkey,kVmkeyLen,Verdict::Confirmed,"project key"},
{"S48-VM02","virtualization artifacts",0xCC1D70,kVmtools,kVmtoolsLen,Verdict::Confirmed,"project key"},
{"S48-VM03","virtualization artifacts",0xCC1D84,kVmtoolsfound,kVmtoolsfoundLen,Verdict::Confirmed,"result key"},
{"S48-VM04","virtualization artifacts",0xCC0770,kVmtoolsui,kVmtoolsuiLen,Verdict::Confirmed,"UI result string"},
{"S48-VM05","virtualization artifacts",0xCC0790,kVmhelp,kVmhelpLen,Verdict::Confirmed,"help text names four environments"},
{"S48-VM06","virtualization artifacts",0x1C54E18,kSdk_isvm,kSdk_isvmLen,Verdict::Confirmed,"compiled SDK signature"},
{"S48-VM07","virtualization artifacts",0x1D2E6B4,kDeviceioctl,kDeviceioctlLen,Verdict::Confirmed,"I/O-control primitive"},
{"S48-VM08","virtualization artifacts",0x1D2E6CC,kQueryvm,kQueryvmLen,Verdict::Confirmed,"virtual memory query primitive"},
{"S48-RP01","virtualization artifacts",0xC5F6D,kRp01,kRp01Len,Verdict::Unresolved,"embedded call displacement"},
{"S48-RP02","virtualization artifacts",0x260F61,kRp02,kRp02Len,Verdict::Unresolved,"embedded immediate and live mutation"},
{"S48-RP03","virtualization artifacts",0x31FC68,kRp03,kRp03Len,Verdict::Unresolved,"CPUID leaf helper"},
{"S48-RP04","virtualization artifacts",0x938C32,kRp04,kRp04Len,Verdict::Unresolved,"mutation data band"},
{"S48-RP05","virtualization artifacts",0x93FCBA,kRp05,kRp05Len,Verdict::Unresolved,"opcode-pattern data band"},
{"S48-RP06","virtualization artifacts",0x88F3D,kRp06,kRp06Len,Verdict::Unresolved,"embedded call displacement"},
{"S48-RP07","virtualization artifacts",0x15634D,kRp07,kRp07Len,Verdict::Unresolved,"embedded call displacement"},
{"S48-RP08","virtualization artifacts",0x931AC6,kRp08,kRp08Len,Verdict::Unresolved,"junk before function prologue"},
{"S48-RP09","virtualization artifacts",0x44F9DF6,kRp09,kRp09Len,Verdict::Unresolved,"XUT bytecode data"},
{"S48-RP10","virtualization artifacts",0x2FEA3D2,kRp10,kRp10Len,Verdict::Unresolved,"XUT bytecode data"},
{"S48-VM09","virtualization artifacts",0u,nullptr,0u,Verdict::Absent,"no guest magic in image"},
{"S48-I01","CRC and integrity",0xCC2D70,kCrc_marker,kCrc_markerLen,Verdict::Confirmed,"SDK marker"},
{"S48-I02","CRC and integrity",0x1C54E74,kCrc_sdk,kCrc_sdkLen,Verdict::Confirmed,"compiled SDK signature"},
{"S48-I03","CRC and integrity",0xCC2AC0,kId_table,kId_tableLen,Verdict::Confirmed,"ID and pointer table"},
{"S48-I03b","CRC and integrity",0xCC2D00,kMarker_table,kMarker_tableLen,Verdict::Confirmed,"SDK marker table"},
{"S48-I04","CRC and integrity",0x3307B0,kCrc_head,kCrc_headLen,Verdict::Confirmed,"slicing-by-4 head"},
{"S48-I05","CRC and integrity",0x330A30,kCrc_tail,kCrc_tailLen,Verdict::Confirmed,"slicing-by-4 tail"},
{"S48-I06","CRC and integrity",0x330A50,kCrc_wrapper,kCrc_wrapperLen,Verdict::Confirmed,"zero-length wrapper"},
{"S48-I07","CRC and integrity",0x76AE90,kCrc_bytewise,kCrc_bytewiseLen,Verdict::Confirmed,"byte-at-a-time CRC32"},
{"S48-I08","CRC and integrity",0xB24508,kCrc_table,kCrc_tableLen,Verdict::Confirmed,"standard reflected CRC32 table"},
{"S48-I09","CRC and integrity",0xCBF784,kFile_corrupted,kFile_corruptedLen,Verdict::Confirmed,"integrity UI string"},
{"S48-I10","CRC and integrity",0xCC08D0,kFile_modified,kFile_modifiedLen,Verdict::Confirmed,"integrity UI message"},
{"S48-I11","CRC and integrity",0xCC0900,kReload,kReloadLen,Verdict::Confirmed,"integrity UI prompt"},
{"S48-I12","CRC and integrity",0xCBFEE8,kBad_ts,kBad_tsLen,Verdict::Confirmed,"timestamp UI message"},
{"S48-I13","CRC and integrity",0xCBEC88,kExcluded,kExcludedLen,Verdict::Confirmed,"memory protection config key"},
{"S48-I14","CRC and integrity",0xCBFF58,kMemprot,kMemprotLen,Verdict::Confirmed,"memory protection UI label"},
{"S48-I15","CRC and integrity",0u,nullptr,0u,Verdict::Unresolved,"native image CRC site not located"},
{"S48-X01","target arrival",0x44B7A77,kDispatch,kDispatchLen,Verdict::Confirmed,"dispatcher byte run"},
{"S48-X02","target arrival",0x53D8BF4,kEntry,kEntryLen,Verdict::Confirmed,"entry stub byte run"}
};
const Negative kNegatives[] = {
{"S48-D08a","CheckRemoteDebuggerPresent",25},
{"S48-D08b","OutputDebugString",17},
{"S48-D08c","GetThreadContext",16},
{"S48-D08d","NtGetContextThread",18},
{"S48-D08e","SetThreadContext",16},
{"S48-D08f","NtSetContextThread",18},
{"S48-INT02","INT 2D",6},
{"S48-FW01","FindWindow",10},
{"S48-VM09","VMXh",4},
{"S48-VM10","VMwareVMware",12},
{"S48-VM11","Microsoft Hv",12}
};
const RedPill kRedPills[] = {
{"RP01",0xC5F6D,0u,false},
{"RP02",0x260F61,0u,false},
{"RP03",0x31FC68,1u,true},
{"RP04",0x938C32,0u,false},
{"RP05",0x93FCBA,0u,false},
{"RP06",0x88F3D,0u,false},
{"RP07",0x15634D,0u,false},
{"RP08",0x931AC6,0u,false},
{"RP09",0x44F9DF6,2u,false},
{"RP10",0x2FEA3D2,2u,false}
};
const char* const kStartupSteps[17] = {
"PEB BeingDebugged",
"clear instrumentation callback",
"TitanHide unhide",
"ProcessDebugPort",
"ProcessDebugObjectHandle",
"unaligned debug object query",
"debug object counters",
"hide from debugger",
"confirm hidden",
"kernel debugger",
"ProcessDebugPort again",
"hide thread again",
"invalid-handle trap",
"timing and DR read",
"DR aggregate",
"DbgUiRemoteBreakin hook",
"continue to original entry"
};
struct TimingRow { const char* api; std::uint32_t rva; };
const TimingRow kTimingRows[] = {
{"GetTickCount64",0xB21F90},
{"GetTickCount64",0x1D364A4},
{"GetSystemTimePreciseAsFileTime",0x1D364F0},
{"GetSystemTimeAsFileTime",0x2D44068},
{"Sleep",0xA7A8A0}
};
const std::uint32_t kIdTableIds[8] = {0x21u,0x03u,0x04u,0x05u,0x06u,0x07u,0x08u,0x0Du};
const char* const kIdTableNames[8] = {
"VMProtectIsProtected",
"VMProtectIsVirtualMachinePresent",
"VMProtectIsDebuggerPresent",
"VMProtectIsValidImageCRC",
"VMProtectDecryptStringA",
"VMProtectDecryptStringW",
"VMProtectFreeString",
"VMProtectSetSerialNumber"
};
std::uint32_t read_le32(const std::uint8_t* p) {
    return static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) |
           (static_cast<std::uint32_t>(p[3]) << 24);
}
bool read_u32(const std::uint8_t* image, std::size_t size, std::uint32_t rva, std::uint32_t* out) {
    if (out == nullptr || rva > size || size - rva < 4u) return false;
    *out = read_le32(image + rva);
    return true;
}
bool read_cstring(const std::uint8_t* image, std::size_t size, std::uint32_t rva, char* out, std::size_t cap) {
    if (image == nullptr || out == nullptr || cap == 0u || rva >= size) return false;
    const std::size_t limit = (cap - 1u < size - rva) ? (cap - 1u) : (size - rva);
    for (std::size_t i = 0u; i < limit; ++i) {
        const std::uint8_t c = image[rva + i];
        if (c == 0u) { out[i] = '\0'; return true; }
        out[i] = static_cast<char>(c);
    }
    out[limit] = '\0';
    return false;
}
std::array<std::uint32_t, 256> crc_table() {
    std::array<std::uint32_t, 256> t{};
    for (std::uint32_t i = 0u; i < 256u; ++i) {
        std::uint32_t c = i;
        for (unsigned k = 0u; k < 8u; ++k) {
            c = (c & 1u) ? ((c >> 1) ^ 0xEDB88320u) : (c >> 1);
        }
        t[i] = c;
    }
    return t;
}
std::array<std::uint32_t, 256> crc_slice(const std::array<std::uint32_t, 256>& base,
                                          const std::array<std::uint32_t, 256>& t0) {
    std::array<std::uint32_t, 256> out{};
    for (std::size_t i = 0u; i < out.size(); ++i) {
        out[i] = (base[i] >> 8) ^ t0[base[i] & 0xFFu];
    }
    return out;
}
bool table_matches(const std::uint8_t* image, std::size_t size,
                   std::uint32_t rva, const std::array<std::uint32_t, 256>& t) {
    if (rva > size || size - rva < 1024u) return false;
    for (std::size_t i = 0u; i < t.size(); ++i) {
        if (read_le32(image + rva + i * 4u) != t[i]) return false;
    }
    return true;
}
const Negative* find_negative(const char* id) {
    for (const Negative& n : kNegatives) {
        if (std::strcmp(n.id, id) == 0) return &n;
    }
    return nullptr;
}
}
const std::vector<Row>& rows() {
    static const std::vector<Row> v(kRows, kRows + sizeof(kRows) / sizeof(kRows[0]));
    return v;
}
const std::vector<Negative>& negatives() {
    static const std::vector<Negative> v(kNegatives, kNegatives + sizeof(kNegatives) / sizeof(kNegatives[0]));
    return v;
}
std::size_t row_count() { return sizeof(kRows) / sizeof(kRows[0]); }
const Row* find_row(const char* id) {
    if (id == nullptr) return nullptr;
    for (const Row& r : kRows) {
        if (std::strcmp(r.id, id) == 0) return &r;
    }
    return nullptr;
}
bool image_eq(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, const std::uint8_t* expected, std::size_t len) {
    if (image == nullptr || expected == nullptr) return false;
    const std::size_t at = static_cast<std::size_t>(rva);
    if (at > image_size || len > image_size - at) return false;
    return len == 0u || std::memcmp(image + at, expected, len) == 0;
}
std::size_t scan_count(const std::uint8_t* image, std::size_t image_size,
                       const std::uint8_t* needle, std::size_t len) {
    if (image == nullptr || needle == nullptr || len == 0u || len > image_size) return 0u;
    std::size_t found = 0u;
    for (std::size_t i = 0u; i + len <= image_size; ++i) {
        if (std::memcmp(image + i, needle, len) == 0) ++found;
    }
    return found;
}
bool verify_all(const std::uint8_t* image, std::size_t image_size,
                std::vector<Result>* out, std::string* err) {
    if (out == nullptr || err == nullptr) return false;
    out->clear();
    bool ok = true;
    for (const Row& r : kRows) {
        bool present = true;
        if (r.bytes != nullptr && r.len != 0u) {
            present = image_eq(image, image_size, r.rva, r.bytes, r.len);
        }
        const Negative* n = find_negative(r.id);
        if (n != nullptr) {
            present = (scan_count(image, image_size,
                      reinterpret_cast<const std::uint8_t*>(n->needle), n->len) == 0u);
        }
        if (!present && err->empty()) *err = std::string(r.id) + " byte evidence";
        ok = ok && present;
        out->push_back(Result{r.id, r.family, r.verdict, present});
    }
    return ok;
}
bool dr_slot_enabled(std::uint32_t dr7, unsigned slot) {
    if (slot >= 4u) return false;
    const std::uint32_t bit = 1u << (2u * slot);
    return (dr7 & (bit | (bit << 1u))) != 0u;
}
std::uint32_t dr_aggregate(const std::array<std::uint32_t, 4>& dr, std::uint32_t dr7) {
    std::uint32_t value = 0u;
    for (unsigned i = 0u; i < 4u; ++i) {
        if (dr_slot_enabled(dr7, i)) value |= dr[i];
    }
    return value;
}
std::uint32_t dr7_clear_slot_mask(unsigned slot) {
    if (slot >= 4u) return 0u;
    return 3u << (2u * slot);
}
bool wow64_layout(std::uint32_t* eip, std::uint32_t* esp, std::uint32_t* size) {
    if (eip != nullptr) *eip = 184u;
    if (esp != nullptr) *esp = 196u;
    if (size != nullptr) *size = 716u;
    return true;
}
bool verify_dr_model() {
    const std::array<std::uint32_t, 4> dr{{0x1000u,0x2000u,0x3000u,0x4000u}};
    if (dr_aggregate(dr, 0u) != 0u) return false;
    if (dr_aggregate(dr, 0x55u) != 0x7000u) return false;
    if (dr_aggregate(dr, 0x01u) != 0x1000u) return false;
    if (!dr_slot_enabled(0x55u, 3u) || dr_slot_enabled(0x55u, 4u)) return false;
    if (!dr_slot_enabled(0x02u, 0u)) return false;
    if (dr7_clear_slot_mask(0u) != 0x3u || dr7_clear_slot_mask(2u) != 0x30u) return false;
    std::uint32_t eip = 0u, esp = 0u, size = 0u;
    if (!wow64_layout(&eip, &esp, &size)) return false;
    return eip == 184u && esp == 196u && size == 716u;
}
bool heap_offsets(HeapOffsets* out) {
    if (out == nullptr) return false;
    out->being_debugged = 0x02u;
    out->nt_global_flag = 0x68u;
    out->process_heap = 0x18u;
    out->heap_flags = 0x40u;
    out->heap_force_flags = 0x44u;
    out->nt_global_flag64 = 0xBCu;
    out->process_heap64 = 0x30u;
    return true;
}
bool verify_heap_offsets() {
    HeapOffsets h{};
    if (!heap_offsets(&h)) return false;
    return h.being_debugged == 2u && h.nt_global_flag == 0x68u &&
           h.process_heap == 0x18u && h.heap_flags == 0x40u &&
           h.heap_force_flags == 0x44u && h.nt_global_flag64 == 0xBCu &&
           h.process_heap64 == 0x30u;
}
Action exception_action(std::uint32_t code) {
    switch (code) {
        case kStatusGuardPage: return Action::HandleContinue;
        case kStatusBreakpoint: return Action::HandleContinue;
        case kStatusWx86Breakpoint: return Action::Forward;
        case kStatusSingleStep: return Action::SpoofReturn;
        case kStatusWx86SingleStep: return Action::SpoofReturn;
        case kStatusInvalidHandle: return Action::Forward;
        case kStatusAccessViolation: return Action::Forward;
        default: return Action::Forward;
    }
}
bool verify_exception_policy() {
    if (exception_action(kStatusInvalidHandle) != Action::Forward) return false;
    if (exception_action(kStatusWx86Breakpoint) != Action::Forward) return false;
    if (exception_action(kStatusBreakpoint) != Action::HandleContinue) return false;
    if (exception_action(kStatusGuardPage) != Action::HandleContinue) return false;
    if (exception_action(kStatusSingleStep) != Action::SpoofReturn) return false;
    if (exception_action(kStatusWx86SingleStep) != Action::SpoofReturn) return false;
    return kStatusInvalidHandle == 0xC0000008u && kStatusWx86Breakpoint == 0x4000001Fu;
}
std::size_t timing_source_count() { return sizeof(kTimingRows) / sizeof(kTimingRows[0]); }
bool verify_timing_sources() {
    if (timing_source_count() != 5u) return false;
    return kTimingRows[0].rva == 0xB21F90u && kTimingRows[1].rva == 0x1D364A4u &&
           kTimingRows[2].rva == 0x1D364F0u && kTimingRows[3].rva == 0x2D44068u &&
           kTimingRows[4].rva == 0xA7A8A0u;
}
std::size_t redpill_count() { return sizeof(kRedPills) / sizeof(kRedPills[0]); }
const RedPill* redpill_at(std::size_t index) {
    if (index >= redpill_count()) return nullptr;
    return &kRedPills[index];
}
bool verify_redpill_model() {
    if (redpill_count() != 10u) return false;
    unsigned embedded = 0u, feature = 0u, xut = 0u, executed = 0u;
    for (const RedPill& p : kRedPills) {
        if (p.kind == 0u) ++embedded;
        else if (p.kind == 1u) ++feature;
        else if (p.kind == 2u) ++xut;
        if (p.executed) ++executed;
        if (p.rva == 0u) return false;
    }
    return embedded == 7u && feature == 1u && xut == 2u && executed == 1u;
}
std::size_t startup_step_count() { return 17u; }
bool verify_startup_tree() {
    for (std::size_t i = 0u; i < 17u; ++i) {
        if (kStartupSteps[i] == nullptr || kStartupSteps[i][0] == '\0') return false;
    }
    return std::strcmp(kStartupSteps[0], "PEB BeingDebugged") == 0 &&
           std::strcmp(kStartupSteps[13], "timing and DR read") == 0 &&
           std::strcmp(kStartupSteps[16], "continue to original entry") == 0;
}
std::uint32_t crc32_entry(std::uint32_t index) {
    std::uint32_t c = index;
    for (unsigned k = 0u; k < 8u; ++k) {
        c = (c & 1u) ? ((c >> 1) ^ 0xEDB88320u) : (c >> 1);
    }
    return c;
}
bool verify_crc_tables(const std::uint8_t* image, std::size_t image_size) {
    const std::array<std::uint32_t, 256> t0 = crc_table();
    const std::array<std::uint32_t, 256> t1 = crc_slice(t0, t0);
    const std::array<std::uint32_t, 256> t2 = crc_slice(t1, t0);
    const std::array<std::uint32_t, 256> t3 = crc_slice(t2, t0);
    return table_matches(image, image_size, kRvaCrcTable0, t0) &&
           table_matches(image, image_size, kRvaCrcTable0 + 0x400u, t1) &&
           table_matches(image, image_size, kRvaCrcTable0 + 0x800u, t2) &&
           table_matches(image, image_size, kRvaCrcTable0 + 0xC00u, t3);
}
bool verify_id_table(const std::uint8_t* image, std::size_t image_size) {
    if (image == nullptr || image_size < kRvaIdTable + 128u) return false;
    for (unsigned i = 0u; i < 8u; ++i) {
        const std::uint32_t at = kRvaIdTable + 16u * i;
        std::uint32_t id = 0u, va = 0u, zero = 0u, tail = 0u;
        if (!read_u32(image, image_size, at, &id) ||
            !read_u32(image, image_size, at + 4u, &va) ||
            !read_u32(image, image_size, at + 8u, &zero) ||
            !read_u32(image, image_size, at + 12u, &tail)) return false;
        if (id != kIdTableIds[i] || zero != 0u || tail != 0xFFu) return false;
        if (va < kBase) return false;
        const std::uint32_t target = va - kBase;
        char name[64]{};
        if (!read_cstring(image, image_size, target, name, sizeof(name))) return false;
        if (std::strcmp(name, kIdTableNames[i]) != 0) return false;
    }
    return true;
}
bool verify_integrity(const std::uint8_t* image, std::size_t image_size) {
    if (crc32_entry(0u) != 0u || crc32_entry(1u) != 0x77073096u) return false;
    if (!verify_crc_tables(image, image_size)) return false;
    return verify_id_table(image, image_size);
}
}
}
