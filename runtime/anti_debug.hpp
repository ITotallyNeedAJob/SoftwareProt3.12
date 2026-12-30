#ifndef VMP312_ANTI_DEBUG_HPP
#define VMP312_ANTI_DEBUG_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp312 {
namespace antidebug {
constexpr std::uint32_t kRuntimeBase     = 0x007C0000u;
constexpr std::uint32_t kOriginalBase    = 0x00400000u;
constexpr std::uint32_t kLoadDelta       = 0x003C0000u;
constexpr std::uint32_t kImageSize       = 0x05848000u;
constexpr std::uint32_t kEntryRva        = 0x053D8BF4u;
constexpr std::uint32_t kDispatchRva     = 0x044B7A77u;
constexpr std::uint32_t kDispatchPageRva = 0x044B7000u;
constexpr std::uint32_t kLookupRvaGui    = 0x044EF074u;
constexpr std::uint32_t kIretdRva        = 0x044B576Eu;
constexpr std::uint32_t kLookupRvaCon    = 0x044188A0u;
constexpr std::uint32_t kOpcodeSiteGui   = 0x044F2E11u;
constexpr std::uint32_t kDispatchAddend  = 0x00014A7Eu;
constexpr std::uint32_t kRvaIsDebuggerPresentA  = 0x00CC2D5Du;
constexpr std::uint32_t kRvaIsDebuggerPresentB  = 0x00CCA540u;
constexpr std::uint32_t kRvaSdkIsDebuggerPresent= 0x01C54E48u;
constexpr std::uint32_t kRvaDebuggerFound       = 0x00CBF3F0u;
constexpr std::uint32_t kRvaTebProbeA           = 0x00560E536u;
constexpr std::uint32_t kRvaTebProbeFs          = 0x00560E543u;
constexpr std::uint32_t kRvaTebProbeB           = 0x00560E550u;
constexpr std::uint32_t kRvaNtQueryInformationProcess = 0x01D2E5D0u;
constexpr std::uint32_t kRvaNtSetInformationThread    = 0x01D2E580u;
constexpr std::uint32_t kRvaNtQueryInformationThread  = 0x01D2E598u;
constexpr std::uint32_t kRvaNtQuerySystemInformation  = 0x01D2E5B4u;
constexpr std::uint32_t kRvaCheckKernelDebugger       = 0x00CBEB5Cu;
constexpr std::uint32_t kRvaCheckKernelModeDebugger   = 0x00CBED08u;
constexpr std::uint32_t kRvaKernelDebugHelp           = 0x00CBF400u;
constexpr std::uint32_t kRvaSoftIce                   = 0x00CBF48Cu;
constexpr std::uint32_t kRvaNtClose                   = 0x01D2E5ECu;
constexpr std::uint32_t kRvaUnwindRaiseException      = 0x018CBD81u;
constexpr std::uint32_t kRvaStrDebugMode              = 0x00CBF4A4u;
constexpr std::uint32_t kRvaDebugModeHelp             = 0x00CBF4B0u;
constexpr std::uint32_t kRvaNtGlobalFlagCode          = 0x0098FAADu;
constexpr std::uint32_t kRvaVirtualMachine           = 0x00CC1D60u;
constexpr std::uint32_t kRvaVirtualizationTools      = 0x00CC1D70u;
constexpr std::uint32_t kRvaVirtualizationToolsFound = 0x00CC1D84u;
constexpr std::uint32_t kRvaVirtualizationToolsHelp  = 0x00CC1DA0u;
constexpr std::uint32_t kRvaSdkIsVirtualMachine      = 0x01C54E18u;
constexpr std::uint32_t kRvaVirtualToolsFoundUi      = 0x00CC0770u;
constexpr std::uint32_t kRvaVmHelp                   = 0x00CC0790u;
constexpr std::uint32_t kRvaVMware                   = 0x00CC07EDu;
constexpr std::uint32_t kRvaVirtualPc                = 0x00CC07F5u;
constexpr std::uint32_t kRvaVirtualBox               = 0x00CC0801u;
constexpr std::uint32_t kRvaSandboxie                = 0x00CC080Du;
constexpr std::uint32_t kRvaNtDeviceIoControlFile    = 0x01D2E6B4u;
constexpr std::uint32_t kRvaDeviceIoControlSecond    = 0x01C594A6u;
constexpr std::uint32_t kRvaNtQueryVirtualMemory     = 0x01D2E6CCu;
constexpr std::uint32_t kRvaGetTickCount64A          = 0x00B21F90u;
constexpr std::uint32_t kRvaGetTickCount64B          = 0x01D364A4u;
constexpr std::uint32_t kRvaGetSystemTimePrecise     = 0x01D364F0u;
constexpr std::uint32_t kRvaGetSystemTimeAsFileTime  = 0x02D44066u;
constexpr std::uint32_t kRvaSleep                    = 0x00A7A8A0u;
constexpr std::uint32_t kRvaIdTable                  = 0x00CC2AC0u;
constexpr std::uint32_t kRvaMarkerTable              = 0x00CC2D00u;
constexpr std::uint32_t kRvaMarkerIsProtected        = 0x00CC2D18u;
constexpr std::uint32_t kRvaMarkerIsVirtualMachine   = 0x00CC2D30u;
constexpr std::uint32_t kRvaMarkerIsDebuggerPresent  = 0x00CC2D54u;
constexpr std::uint32_t kRvaMarkerIsValidImageCRC    = 0x00CC2D70u;
constexpr std::uint32_t kRvaMarkerDecryptStringA     = 0x00CC2D8Cu;
constexpr std::uint32_t kRvaMarkerDecryptStringW     = 0x00CC2DA4u;
constexpr std::uint32_t kRvaMarkerFreeString         = 0x00CC2DBCu;
constexpr std::uint32_t kRvaFileCorrupted            = 0x00CBF784u;
constexpr std::uint32_t kRvaFileModified             = 0x00CC08D0u;
constexpr std::uint32_t kRvaReloadPrompt             = 0x00CC0900u;
constexpr std::uint32_t kRvaBadTimestamp             = 0x00CBFEE8u;
constexpr std::uint32_t kRvaExcludedFromMemProt      = 0x00CBEC88u;
constexpr std::uint32_t kRvaMemoryProtection         = 0x00CBFF58u;
constexpr std::uint32_t kProtectWriteCopy  = 0x008u;
constexpr std::uint32_t kProtectRwx        = 0x040u;
constexpr std::uint32_t kPageGuard         = 0x100u;
constexpr std::uint32_t kProtectGuardRwx   = 0x140u;
constexpr std::uint32_t kProtectGuardRw    = 0x104u;
constexpr std::uint32_t kStatusInvalidHandle   = 0xC0000008u;
constexpr std::uint32_t kStatusAccessViolation = 0xC0000005u;
constexpr std::uint32_t kStatusGuardPage       = 0x80000001u;
constexpr std::uint32_t kStatusBreakpoint      = 0x80000003u;
constexpr std::uint32_t kStatusSingleStep      = 0x80000004u;
constexpr std::uint32_t kStatusWx86SingleStep  = 0x4000001Eu;
constexpr std::uint32_t kStatusWx86Breakpoint  = 0x4000001Fu;
constexpr std::uint32_t kNtHardErrorAntiDebug  = 0x50000018u;
constexpr std::uint32_t kInvalidHandleValue    = 0xDEADC0DEu;
constexpr std::uint32_t kProcessDebugPort            = 7u;
constexpr std::uint32_t kProcessDebugObjectHandle    = 0x1Eu;
constexpr std::uint32_t kProcessDebugFlags           = 0x1Fu;
constexpr std::uint32_t kProcessWow64Information     = 26u;
constexpr std::uint32_t kProcessInstrumentationCallback = 0x28u;
constexpr std::uint32_t kThreadHideFromDebugger      = 0x11u;
constexpr std::uint32_t kSystemKernelDebuggerInformation = 0x23u;
constexpr std::uint32_t kDr7OneLocalExecute  = 0x00000001u;
constexpr std::uint32_t kDr7FourLocalExecute = 0x00000055u;
constexpr std::uint32_t kDr7ThreeBothExecute = 0x0000003Fu;
constexpr std::uint32_t kDr6StatusMask       = 0x0000000Fu;
constexpr std::uint32_t kEflagsResumeFlag    = 0x00010000u;
constexpr std::uint32_t kEflagsTrapFlag      = 0x00000100u;
constexpr std::uint32_t kWow64ContextSize    = 716u;
constexpr std::uint32_t kContextEipOffsetWow64 = 184u;
constexpr std::uint32_t kContextEspOffsetWow64 = 196u;
enum class Confidence { Observed, Inferred, Unresolved, Absent };
struct Evidence {
    const char*   id;
    std::uint32_t rva;
    std::size_t   len;
    const char*   literal;
    const char*   behavior;
    Confidence    confidence;
    bool          present;
};
struct ApiProbe {
    const char*   api;
    std::uint32_t name_rva;
    std::uint32_t info_class;
    const char*   technique;
    const char*   spoof;
};
struct StartupStep {
    unsigned      index;
    const char*   name;
    const char*   api;
    std::uint32_t param;
    const char*   reject_condition;
    const char*   neutralize;
};
struct PebField {
    const char*   name;
    std::uint8_t  offset;
    std::uint8_t  width;
    const char*   note;
};
struct TimingSource {
    const char*   api;
    std::uint32_t rva;
    const char*   note;
};
struct AntiDumpBand {
    std::uint32_t va_start;
    std::uint32_t va_end;
    std::uint32_t protect;
    const char*   note;
};
struct DrModel {
    unsigned      slot_count;
    std::uint32_t local_enable_mask;
    std::uint32_t global_enable_mask;
    std::uint32_t execute_rw_len;
    std::uint32_t dr6_status_mask;
    std::uint32_t wow64_context_size;
    const char*   reject_rule;
    const char*   note;
};
struct AntiDebugReport {
    std::vector<Evidence>      debugger_checks;
    std::vector<Evidence>      anti_vm_checks;
    std::vector<Evidence>      timing_checks;
    std::vector<Evidence>      interface_checks;
    std::vector<ApiProbe>      api_probes;
    std::vector<StartupStep>   startup_tree;
    std::vector<PebField>      peb_fields;
    std::vector<TimingSource>  timing_sources;
    std::vector<AntiDumpBand>  dump_bands;
    DrModel                    dr_model;
    bool                       dispatch_verified;
    bool                       ep_stub_verified;
    bool                       all_evidence_present;
};
extern const std::uint8_t kEvIsDebuggerPresent[];      extern const std::size_t kEvIsDebuggerPresentLen;
extern const std::uint8_t kEvSdkIsDebuggerPresent[];   extern const std::size_t kEvSdkIsDebuggerPresentLen;
extern const std::uint8_t kEvTebProbeA[];              extern const std::size_t kEvTebProbeALen;
extern const std::uint8_t kEvTebProbeFs[];             extern const std::size_t kEvTebProbeFsLen;
extern const std::uint8_t kEvTebProbeB[];              extern const std::size_t kEvTebProbeBLen;
extern const std::uint8_t kEvNtQueryInformationProcess[];extern const std::size_t kEvNtQueryInformationProcessLen;
extern const std::uint8_t kEvNtSetInformationThread[]; extern const std::size_t kEvNtSetInformationThreadLen;
extern const std::uint8_t kEvNtQueryInformationThread[];extern const std::size_t kEvNtQueryInformationThreadLen;
extern const std::uint8_t kEvNtQuerySystemInformation[];extern const std::size_t kEvNtQuerySystemInformationLen;
extern const std::uint8_t kEvCheckKernelDebugger[];    extern const std::size_t kEvCheckKernelDebuggerLen;
extern const std::uint8_t kEvCheckKernelModeDebugger[];extern const std::size_t kEvCheckKernelModeDebuggerLen;
extern const std::uint8_t kEvSoftIce[];                extern const std::size_t kEvSoftIceLen;
extern const std::uint8_t kEvNtClose[];                extern const std::size_t kEvNtCloseLen;
extern const std::uint8_t kEvDebuggerFound[];          extern const std::size_t kEvDebuggerFoundLen;
extern const std::uint8_t kEvStrDebugMode[];           extern const std::size_t kEvStrDebugModeLen;
extern const std::uint8_t kEvNtGlobalFlagCode[];       extern const std::size_t kEvNtGlobalFlagCodeLen;
extern const std::uint8_t kEvVirtualizationToolsFound[];extern const std::size_t kEvVirtualizationToolsFoundLen;
extern const std::uint8_t kEvVmHelp[];                 extern const std::size_t kEvVmHelpLen;
extern const std::uint8_t kEvVMware[];                 extern const std::size_t kEvVMwareLen;
extern const std::uint8_t kEvVirtualPc[];              extern const std::size_t kEvVirtualPcLen;
extern const std::uint8_t kEvVirtualBox[];             extern const std::size_t kEvVirtualBoxLen;
extern const std::uint8_t kEvSandboxie[];              extern const std::size_t kEvSandboxieLen;
extern const std::uint8_t kEvNtDeviceIoControlFile[];  extern const std::size_t kEvNtDeviceIoControlFileLen;
extern const std::uint8_t kEvNtQueryVirtualMemory[];   extern const std::size_t kEvNtQueryVirtualMemoryLen;
extern const std::uint8_t kEvGetTickCount64[];         extern const std::size_t kEvGetTickCount64Len;
extern const std::uint8_t kEvGetSystemTimePrecise[];   extern const std::size_t kEvGetSystemTimePreciseLen;
extern const std::uint8_t kEvGetSystemTimeAsFileTime[];extern const std::size_t kEvGetSystemTimeAsFileTimeLen;
extern const std::uint8_t kEvIdTable[];                extern const std::size_t kEvIdTableLen;
extern const std::uint8_t kEvMarkerIsValidImageCRC[];  extern const std::size_t kEvMarkerIsValidImageCRCLen;
extern const std::uint8_t kEvFileCorrupted[];          extern const std::size_t kEvFileCorruptedLen;
extern const std::uint8_t kEvExcludedFromMemProt[];    extern const std::size_t kEvExcludedFromMemProtLen;
extern const std::uint8_t kEvDispatch[];               extern const std::size_t kEvDispatchLen;
extern const std::uint8_t kEvEntryStub[];              extern const std::size_t kEvEntryStubLen;
bool image_read(const std::uint8_t* image, std::size_t image_size,
                std::uint32_t rva, void* dst, std::size_t n);
bool image_eq(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, const std::uint8_t* expected, std::size_t n);
bool read_u32(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, std::uint32_t* out);
bool image_cstring(const std::uint8_t* image, std::size_t image_size,
                   std::uint32_t rva, std::string* out, std::size_t cap = 256u);
const std::vector<Evidence>&      debugger_evidence();
const std::vector<Evidence>&      anti_vm_evidence();
const std::vector<Evidence>&      timing_evidence();
const std::vector<Evidence>&      interface_evidence();
const std::vector<ApiProbe>&      api_probes();
const std::vector<StartupStep>&   startup_tree();
const std::vector<PebField>&      peb_fields();
const std::vector<TimingSource>&  timing_sources();
const std::vector<AntiDumpBand>&  dump_bands();
const DrModel&                    dr_model();
bool check_debugger_presence(const std::uint8_t* image, std::size_t image_size,
                             std::vector<Evidence>* out, std::string* err);
bool check_anti_vm(const std::uint8_t* image, std::size_t image_size,
                   std::vector<Evidence>* out, std::string* err);
bool check_timing(const std::uint8_t* image, std::size_t image_size,
                  std::vector<Evidence>* out, std::string* err);
bool check_interface(const std::uint8_t* image, std::size_t image_size,
                     std::vector<Evidence>* out, std::string* err);
bool check_target_arrival(const std::uint8_t* image, std::size_t image_size,
                          bool* dispatch_ok, bool* entry_ok, std::string* err);
bool dispatch_handler_target(const std::uint8_t* image, std::size_t image_size,
                             std::uint32_t handler_base, std::uint32_t* out);
bool dr_slot_enabled(std::uint32_t dr7, unsigned slot);
bool dr_execute_config(std::uint32_t address, unsigned slot, std::uint32_t* dr7_out);
std::uint32_t dr_aggregate(const std::array<std::uint32_t, 4>& dr, std::uint32_t dr7);
std::uint32_t dr7_clear_slot_mask(unsigned slot);
bool wow64_context_layout(std::uint32_t* eip_offset, std::uint32_t* esp_offset,
                          std::uint32_t* context_size);
enum class ExceptionAction { Forward, HandleContinue, SpoofReturn };
ExceptionAction exception_action(std::uint32_t code, bool is_our_breakpoint);
struct SpoofContext {
    std::uint32_t eax;
    std::uint32_t eip;
    std::uint32_t esp;
    std::uint32_t eflags;
};
bool emulate_stdcall_return(SpoofContext* ctx, std::uint32_t return_address,
                            std::uint32_t arg_bytes, bool zero_output,
                            std::uint8_t* out_buffer, std::size_t out_len);
struct StartupInputs {
    bool  peb_being_debugged;
    bool  titan_hide_present;
    bool  debug_port_nonzero;
    bool  debug_object_handle_success;
    bool  debug_object_misaligned_ok;
    bool  hidden_thread_query_success;
    bool  kernel_debugger_enabled;
    bool  kernel_debugger_not_present;
    std::uint32_t dr_aggregate_value;
    bool  dbgui_remote_breakin_hooked;
};
struct StartupVerdict {
    bool         rejected;
    unsigned     rejecting_step;
    const char*  reason;
};
StartupVerdict evaluate_startup(const StartupInputs& in);
std::uint32_t guard_page_protect_for_dispatch(std::uint32_t base_protect);
bool guard_page_is_one_shot();
bool guard_page_is_page_granular();
bool run_antidebug(const std::uint8_t* image, std::size_t image_size,
                   AntiDebugReport* out, std::string* err);
}
}
#endif
