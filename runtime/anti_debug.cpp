#include <string>
#include "anti_debug.hpp"
#include <algorithm>
#include <cstring>
namespace vmp312 {
namespace antidebug {
#define DEF_ASCII(name, text)                       \
    const std::uint8_t name[] = text;               \
    const std::size_t name##Len = sizeof(name) - 1u
DEF_ASCII(kEvIsDebuggerPresent, "IsDebuggerPresent");
DEF_ASCII(kEvSdkIsDebuggerPresent, "bool VMProtect.SDK::IsDebuggerPresent(bool)");
DEF_ASCII(kEvNtQueryInformationProcess, "NtQueryInformationProcess");
DEF_ASCII(kEvNtSetInformationThread, "NtSetInformationThread");
DEF_ASCII(kEvNtQueryInformationThread, "NtQueryInformationThread");
DEF_ASCII(kEvNtQuerySystemInformation, "NtQuerySystemInformation");
DEF_ASCII(kEvCheckKernelDebugger, "CheckKernelDebugger");
DEF_ASCII(kEvCheckKernelModeDebugger, "CheckKernelModeDebugger");
DEF_ASCII(kEvSoftIce, "SoftICE");
DEF_ASCII(kEvNtClose, "NtClose");
DEF_ASCII(kEvDebuggerFound, "Debugger Found");
DEF_ASCII(kEvStrDebugMode, "Debug Mode");
DEF_ASCII(kEvVirtualizationToolsFound, "Virtualization Tools Found");
DEF_ASCII(kEvVmHelp,
          "This option prevents the protected file from being run in all "
          "kinds of virtual environments: VMware, Virtual PC, VirtualBox, "
          "Sandboxie.");
DEF_ASCII(kEvVMware, "VMware");
DEF_ASCII(kEvVirtualPc, "Virtual PC");
DEF_ASCII(kEvVirtualBox, "VirtualBox");
DEF_ASCII(kEvSandboxie, "Sandboxie.");
DEF_ASCII(kEvNtDeviceIoControlFile, "NtDeviceIoControlFile");
DEF_ASCII(kEvNtQueryVirtualMemory, "NtQueryVirtualMemory");
DEF_ASCII(kEvGetTickCount64, "GetTickCount64");
DEF_ASCII(kEvGetSystemTimePrecise, "GetSystemTimePreciseAsFileTime");
DEF_ASCII(kEvGetSystemTimeAsFileTime, "GetSystemTimeAsFileTime");
DEF_ASCII(kEvMarkerIsValidImageCRC, "VMProtectIsValidImageCRC");
DEF_ASCII(kEvFileCorrupted, "File Corrupted");
DEF_ASCII(kEvExcludedFromMemProt, "ExcludedFromMemoryProtection");
const std::uint8_t kEvTebProbeA[] = {
    0x8b, 0x16, 0xb9, 0x9b, 0x89, 0xbe, 0xb0, 0x0f,
    0xbf, 0xc1, 0x83, 0xc6, 0x04
};
const std::size_t kEvTebProbeALen = sizeof(kEvTebProbeA);
const std::uint8_t kEvTebProbeFs[] = {
    0x64, 0x8b, 0x04, 0x22
};
const std::size_t kEvTebProbeFsLen = sizeof(kEvTebProbeFs);
const std::uint8_t kEvTebProbeB[] = {
    0x8b, 0xc8, 0x0f, 0x81, 0x29, 0xa6, 0xeb, 0xfe
};
const std::size_t kEvTebProbeBLen = sizeof(kEvTebProbeB);
const std::uint8_t kEvNtGlobalFlagCode[] = {
    0x64, 0xa1, 0x30, 0x00, 0x00, 0x00, 0x8b, 0x40,
    0x68, 0xc1, 0xe8, 0x08, 0xa8, 0x01, 0x75, 0x10,
    0xff, 0x75, 0x08, 0x51
};
const std::size_t kEvNtGlobalFlagCodeLen = sizeof(kEvNtGlobalFlagCode);
const std::uint8_t kEvIdTable[] = {
    0x21, 0x00, 0x00, 0x00, 0x18, 0x2d, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00, 0x30, 0x2d, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x54, 0x2d, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00,
    0x05, 0x00, 0x00, 0x00, 0x70, 0x2d, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00,
    0x06, 0x00, 0x00, 0x00, 0x8c, 0x2d, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00,
    0x07, 0x00, 0x00, 0x00, 0xa4, 0x2d, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00
};
const std::size_t kEvIdTableLen = sizeof(kEvIdTable);
const std::uint8_t kEvDispatch[] = {
    0x0f, 0xb6, 0x44, 0x25, 0xfa, 0x83, 0xd5, 0xfa,
    0xf7, 0x5c, 0x24, 0x0c, 0x87, 0x4c, 0x24, 0x04,
    0x81, 0xc1, 0x7e, 0x4a, 0x01, 0x00, 0xff, 0xe1
};
const std::size_t kEvDispatchLen = sizeof(kEvDispatch);
const std::uint8_t kEvEntryStub[] = {
    0x57, 0x9c, 0xbf, 0x1e, 0x51, 0x37, 0x9d, 0x66, 0xf7, 0xdf, 0xe8, 0xb7, 0x7d, 0x0e, 0xff, 0x48,
    0xc7, 0x44, 0x24, 0x00, 0x0b, 0xa5, 0xb6, 0xa2, 0x48, 0xc7, 0x44, 0x24, 0x08, 0x82, 0xad, 0x88,
    0x04, 0x48, 0x81, 0xc3, 0xb7, 0x64, 0x1c, 0x62, 0x4c, 0x33, 0xdb, 0xe9, 0xdb, 0x79, 0xbc, 0xfd,
    0x68, 0x22, 0x3e, 0x8a, 0x10, 0xf7, 0xd2, 0xc1, 0x4c, 0x24, 0x00, 0xee, 0xf7, 0xda, 0xe9, 0x1c
};
const std::size_t kEvEntryStubLen = sizeof(kEvEntryStub);
namespace {
DEF_ASCII(kEvVirtualMachine, "VirtualMachine");
DEF_ASCII(kEvVirtualizationTools, "VirtualizationTools");
DEF_ASCII(kEvVirtualizationToolsFoundKey, "VirtualizationToolsFound");
DEF_ASCII(kEvVirtualizationToolsHelp, "VirtualizationToolsHelp");
DEF_ASCII(kEvSdkIsVirtualMachine, "bool VMProtect.SDK::IsVirtualMachinePresent()");
DEF_ASCII(kEvSleep, "Sleep");
DEF_ASCII(kEvKernelDebugHelp,
          "This option prevents the debugging of the protected file. There are "
          "2 types of debuggers: user-mode (OllyDBG, WinDBG, etc) and "
          "kernel-mode (SoftICE, Syser, etc).");
DEF_ASCII(kEvDebugModeHelp,
          "When the \"Debug Mode\" option is enabled, the INT 03 instruction "
          "will take the place of the original code.");
DEF_ASCII(kEvFileModified,
          "File \"%s\" has been modified by another program");
DEF_ASCII(kEvReloadPrompt, "Do you want to reload it?");
DEF_ASCII(kEvBadTimestamp,
          "File \"%s\" has an incorrect timestamp and cannot be loaded");
DEF_ASCII(kEvMemoryProtection, "Memory Protection");
DEF_ASCII(kEvMarkerIsProtected, "VMProtectIsProtected");
DEF_ASCII(kEvMarkerIsVirtualMachine, "VMProtectIsVirtualMachinePresent");
DEF_ASCII(kEvMarkerIsDebuggerPresent, "VMProtectIsDebuggerPresent");
DEF_ASCII(kEvMarkerDecryptStringA, "VMProtectDecryptStringA");
DEF_ASCII(kEvMarkerDecryptStringW, "VMProtectDecryptStringW");
DEF_ASCII(kEvMarkerFreeString, "VMProtectFreeString");
DEF_ASCII(kEvDeviceIoControlSecond, "DeviceIoControlFile");
void mark(std::vector<Evidence>& v, const char* id, bool present) {
    for (Evidence& e : v) {
        if (std::strcmp(e.id, id) == 0) {
            e.present = present;
            return;
        }
    }
}
bool add_evidence(std::vector<Evidence>* out, const Evidence& e, bool ok,
                  std::string* err, const char* label) {
    Evidence copy = e;
    copy.present = ok;
    if (out != nullptr) out->push_back(copy);
    if (!ok && err != nullptr && err->empty()) *err = label;
    return ok;
}
}
bool image_read(const std::uint8_t* image, std::size_t image_size,
                std::uint32_t rva, void* dst, std::size_t n) {
    if (image == nullptr || dst == nullptr) return false;
    const std::size_t r = static_cast<std::size_t>(rva);
    if (r > image_size || n > image_size - r) return false;
    if (n != 0u) std::memcpy(dst, image + r, n);
    return true;
}
bool image_eq(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, const std::uint8_t* expected, std::size_t n) {
    if (image == nullptr || expected == nullptr) return false;
    const std::size_t r = static_cast<std::size_t>(rva);
    if (r > image_size || n > image_size - r) return false;
    return n == 0u || std::memcmp(image + r, expected, n) == 0;
}
bool read_u32(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, std::uint32_t* out) {
    std::uint8_t b[4]{};
    if (!image_read(image, image_size, rva, b, sizeof(b))) return false;
    if (out != nullptr) {
        *out = static_cast<std::uint32_t>(b[0]) |
               (static_cast<std::uint32_t>(b[1]) << 8) |
               (static_cast<std::uint32_t>(b[2]) << 16) |
               (static_cast<std::uint32_t>(b[3]) << 24);
    }
    return true;
}
bool image_cstring(const std::uint8_t* image, std::size_t image_size,
                   std::uint32_t rva, std::string* out, std::size_t cap) {
    if (image == nullptr || out == nullptr) return false;
    const std::size_t r = static_cast<std::size_t>(rva);
    if (r >= image_size) return false;
    const std::size_t limit = std::min<std::size_t>(cap, image_size - r);
    std::string s;
    s.reserve(limit);
    for (std::size_t i = 0u; i < limit; ++i) {
        const std::uint8_t c = image[r + i];
        if (c == 0u) {
            *out = s;
            return true;
        }
        s.push_back(static_cast<char>(c));
    }
    return false;
}
const std::vector<Evidence>& debugger_evidence() {
    static const std::vector<Evidence> v = {
        {"A04-D01a", kRvaIsDebuggerPresentA, kEvIsDebuggerPresentLen,
         "IsDebuggerPresent",
         "User-mode debugger API plaintext hidden import; reads PEB.BeingDebugged via ntdll!IsDebuggerPresent. Terminal string 'Debugger Found'.",
         Confidence::Observed, false},
        {"A04-D01b", kRvaIsDebuggerPresentB, kEvIsDebuggerPresentLen,
         "IsDebuggerPresent",
         "Second copy of the hidden-import name in the SDK/resource cluster (0xCCA540).",
         Confidence::Observed, false},
        {"A04-D01c", kRvaSdkIsDebuggerPresent, kEvSdkIsDebuggerPresentLen,
         "bool VMProtect.SDK::IsDebuggerPresent(bool)",
         "Compiled-in SDK method signature: the check is linked into the protected image, not only named as an import.",
         Confidence::Observed, false},
        {"A04-D01d", kRvaDebuggerFound, kEvDebuggerFoundLen,
         "Debugger Found",
         "UI terminal string shown when the debugger check fires.",
         Confidence::Observed, false},
        {"A04-D02a", kRvaTebProbeA, kEvTebProbeALen, "8b16b99b89beb00fbfc183c604648b04",
         "Mutated startup chain builds an offset on the stack (mov edx,[esi]; bswap/neg chains) before the FS read.",
         Confidence::Observed, false},
        {"A04-D02b", kRvaTebProbeFs, kEvTebProbeFsLen, "648b0422",
         "mov eax, fs:[edx] with SIB base EDX, no index: classic TEB/PEB probe -> PEB+2 BeingDebugged, PEB+0x68 NtGlobalFlag and the SEH chain.",
         Confidence::Observed, false},
        {"A04-D02c", kRvaTebProbeB, kEvTebProbeBLen, "8bc80f8129a6ebfe8dac2af9e2c2ca42",
         "Follow-on conditional/arithmetic block in the same TEB-probe chain; Unicorn faulted here without FS/TEB modelling (d08-D08-10).",
         Confidence::Observed, false},
        {"A04-D03", kRvaNtQueryInformationProcess, kEvNtQueryInformationProcessLen,
         "NtQueryInformationProcess",
         "Hidden-import name. Primitive for ProcessDebugPort (7), ProcessDebugObjectHandle (0x1E) and ProcessDebugFlags (0x1F); class literals are absent from the image (API semantics). Spoof: EAX=0, zero output, stdcall return.",
         Confidence::Observed, false},
        {"A04-D04", kRvaNtSetInformationThread, kEvNtSetInformationThreadLen,
         "NtSetInformationThread",
         "Hidden-import name. ThreadHideFromDebugger (0x11, thread -2) stops delivery of later #DB events; spoof STATUS_SUCCESS without hiding or the dispatcher HWBP never fires.",
         Confidence::Observed, false},
        {"A04-D05a", kRvaNtQueryInformationThread, kEvNtQueryInformationThreadLen,
         "NtQueryInformationThread",
         "Hidden-import name; confirms the thread was hidden (hidden==0 -> reject in the 3.10.1 tree).",
         Confidence::Observed, false},
        {"A04-D05b", kRvaNtQuerySystemInformation, kEvNtQuerySystemInformationLen,
         "NtQuerySystemInformation",
         "Hidden-import name; backs SystemKernelDebuggerInformation (0x23) and process enumeration. No kernel debugger attached neutralises it.",
         Confidence::Observed, false},
        {"A04-D06a", kRvaCheckKernelDebugger, kEvCheckKernelDebuggerLen,
         "CheckKernelDebugger",
         "Project-config key: kernel-debugger lane is part of this build's protection surface.",
         Confidence::Observed, false},
        {"A04-D06b", kRvaCheckKernelModeDebugger, kEvCheckKernelModeDebuggerLen,
         "CheckKernelModeDebugger",
         "Project-config key: kernel-mode debugger check (SoftICE Syser), confirmed by help text at 0xCBF400.",
         Confidence::Observed, false},
        {"A04-D06c", kRvaSoftIce, kEvSoftIceLen, "SoftICE",
         "Named kernel debugger in the anti-debug help text ('SoftICE, Syser, etc').",
         Confidence::Observed, false},
        {"A04-D07", kRvaNtClose, kEvNtCloseLen, "NtClose",
         "Invalid-handle trap: NtClose(0xDEADC0DE) raises STATUS_INVALID_HANDLE (0xC0000008) first-chance; forward with DBG_EXCEPTION_NOT_HANDLED so the debuggee's own SEH runs.",
         Confidence::Observed, false},
        {"A04-D08", 0u, 0u, "(absent)",
         "Negative whole-image scan (0 hits): CheckRemoteDebuggerPresent, OutputDebugStringA/W, GetThreadContext, SetThreadContext, NtGetContextThread, NtSetContextThread, NtGlobalFlag/BeingDebugged/ProcessDebugPort literals. No DR self-inspection through those APIs.",
         Confidence::Absent, false},
        {"A04-D09", kRvaUnwindRaiseException, 0u, "__Unwind_RaiseException",
         "Win32 RaiseException API name is absent; the single 'RaiseException' occurrence is inside the C++ runtime __Unwind_RaiseException (0x18CBD78). Exception checks are evidenced by D07 and D02.",
         Confidence::Absent, false},
        {"A04-D10", kRvaStrDebugMode, kEvStrDebugModeLen, "Debug Mode",
         "Debug Mode option replaces original code with INT 03; preserve target INT3 events (WOW64 STATUS_WX86_BREAKPOINT 0x4000001F) with DBG_EXCEPTION_NOT_HANDLED.",
         Confidence::Observed, false},
        {"A04-D11", 0u, 0u, "(inferred)",
         "Observed failure on the sibling x86 console build: under DEBUG_PROCESS the debuggee reaches EP then freezes in ntdll waits; clearing PEB BeingDebugged/NtGlobalFlag/heap flags did not help. Same protection family applies to GUI x86.",
         Confidence::Inferred, false},
        {"A04-D12", 0u, 0u, "(inferred)",
         "WOW64 debug events: target INT3 = 0x4000001F, loader INT3 = 0x80000003, #DB = 0x4000001E; WOW64 CONTEXT is 716 bytes with Dr0..Dr3/Dr6/Dr7 (EIP +184, ESP +196). A hand-rolled CONTEXT with Dr4/Dr5 shifts EIP by 8 and yields garbage.",
         Confidence::Inferred, false}
    };
    return v;
}
const std::vector<Evidence>& anti_vm_evidence() {
    static const std::vector<Evidence> v = {
        {"A04-V01a", kRvaVirtualMachine, kEvVirtualMachineLen, "VirtualMachine",
         "Anti-VM project-config key; SDK query VMProtectIsVirtualMachinePresent is linked in.",
         Confidence::Observed, false},
        {"A04-V01b", kRvaVirtualizationTools, kEvVirtualizationToolsLen, "VirtualizationTools",
         "Config key for the virtualization-tools detection option.",
         Confidence::Observed, false},
        {"A04-V01c", kRvaVirtualizationToolsFound, kEvVirtualizationToolsFoundKeyLen,
         "VirtualizationToolsFound", "UI/terminal string for the detection result.",
         Confidence::Observed, false},
        {"A04-V01d", kRvaVirtualizationToolsHelp, kEvVirtualizationToolsHelpLen,
         "VirtualizationToolsHelp", "Help key for the anti-VM option.",
         Confidence::Observed, false},
        {"A04-V01e", kRvaSdkIsVirtualMachine, kEvSdkIsVirtualMachineLen,
         "bool VMProtect.SDK::IsVirtualMachinePresent()",
         "Compiled-in SDK method signature for the VM check.",
         Confidence::Observed, false},
        {"A04-V02a", kRvaVirtualToolsFoundUi, kEvVirtualizationToolsFoundLen,
         "Virtualization Tools Found", "UI terminal string.",
         Confidence::Observed, false},
        {"A04-V02b", kRvaVmHelp, kEvVmHelpLen,
         "This option prevents VMware, Virtual PC, VirtualBox, and Sandboxie.",
         "Help text names the exact environments checked: VMware, Virtual PC, VirtualBox, Sandboxie.",
         Confidence::Observed, false},
        {"A04-V02c", kRvaVMware, kEvVMwareLen, "VMware", "Named environment.",
         Confidence::Observed, false},
        {"A04-V02d", kRvaVirtualPc, kEvVirtualPcLen, "Virtual PC", "Named environment.",
         Confidence::Observed, false},
        {"A04-V02e", kRvaVirtualBox, kEvVirtualBoxLen, "VirtualBox", "Named environment.",
         Confidence::Observed, false},
        {"A04-V02f", kRvaSandboxie, kEvSandboxieLen, "Sandboxie.", "Named environment.",
         Confidence::Observed, false},
        {"A04-V03a", kRvaNtDeviceIoControlFile, kEvNtDeviceIoControlFileLen,
         "NtDeviceIoControlFile",
         "Hidden-import name: I/O-control primitive that can back VM guest-port/device probes. No guest device path literal or VMXh magic found (negative scan).",
         Confidence::Observed, false},
        {"A04-V03b", kRvaDeviceIoControlSecond, kEvDeviceIoControlSecondLen,
         "DeviceIoControlFile", "Second copy of the I/O-control name.",
         Confidence::Observed, false},
        {"A04-V03c", kRvaNtQueryVirtualMemory, kEvNtQueryVirtualMemoryLen,
         "NtQueryVirtualMemory", "Hidden-import name; can back VM/EBP-based memory probes.",
         Confidence::Observed, false},
        {"A04-V04", 0u, 0u, "(unresolved)",
         "Red-pill opcodes (cpuid/sidt/sgdt/rdtsc/vmcall/in eax,dx) occur at scattered mixed native/RT/data offsets, none in the EP stub or dispatcher window. Semantic attribution to anti-VM is NOT supported by bytes alone.",
         Confidence::Unresolved, false}
    };
    return v;
}
const std::vector<Evidence>& timing_evidence() {
    static const std::vector<Evidence> v = {
        {"A04-T01a", kRvaGetTickCount64A, kEvGetTickCount64Len, "GetTickCount64",
         "Timing API name; a #DB hold exposes wall-clock delta. Spoof with HWBP + synthetic monotonic value if the stop exceeds a few ms.",
         Confidence::Observed, false},
        {"A04-T01b", kRvaGetTickCount64B, kEvGetTickCount64Len, "GetTickCount64",
         "Second copy of the timing API name (0x1D364A4).",
         Confidence::Observed, false},
        {"A04-T01c", kRvaGetSystemTimePrecise, kEvGetSystemTimePreciseLen,
         "GetSystemTimePreciseAsFileTime", "High-resolution timing API name.",
         Confidence::Observed, false},
        {"A04-T01d", kRvaGetSystemTimeAsFileTime, kEvGetSystemTimeAsFileTimeLen,
         "GetSystemTimeAsFileTime",
         "IAT trailing name pointer at 0x2D44066; the name begins two bytes "
         "later (0x2D44068) after the preceding IAT slot's two NUL bytes.",
         Confidence::Observed, false},
        {"A04-T01e", kRvaSleep, kEvSleepLen, "Sleep",
         "Sleep import; could be used for timing/anti-emulation delays.",
         Confidence::Observed, false},
        {"A04-T01f", 0u, 0u, "(inferred)",
         "The string at 0xB21FA0 ('QueryPerformanceCounter failed, although QueryPerformanceFrequency succeeded.') is a Qt timer diagnostic, not an import.",
         Confidence::Inferred, false}
    };
    return v;
}
const std::vector<Evidence>& interface_evidence() {
    static const std::vector<Evidence> v = {
        {"A12-01a", kRvaMarkerIsProtected, kEvMarkerIsProtectedLen,
         "VMProtectIsProtected", "SDK marker in the contiguous name table at 0xCC2D00.",
         Confidence::Observed, false},
        {"A12-01b", kRvaMarkerIsVirtualMachine, kEvMarkerIsVirtualMachineLen,
         "VMProtectIsVirtualMachinePresent", "SDK marker (anti-VM interface).",
         Confidence::Observed, false},
        {"A12-01c", kRvaMarkerIsDebuggerPresent, kEvMarkerIsDebuggerPresentLen,
         "VMProtectIsDebuggerPresent", "SDK marker (anti-debug interface).",
         Confidence::Observed, false},
        {"A12-01d", kRvaMarkerIsValidImageCRC, kEvMarkerIsValidImageCRCLen,
         "VMProtectIsValidImageCRC", "SDK marker (image-CRC integrity interface, A04-I01).",
         Confidence::Observed, false},
        {"A12-01e", kRvaMarkerDecryptStringA, kEvMarkerDecryptStringALen,
         "VMProtectDecryptStringA", "SDK marker (string decryption).",
         Confidence::Observed, false},
        {"A12-01f", kRvaMarkerDecryptStringW, kEvMarkerDecryptStringWLen,
         "VMProtectDecryptStringW", "SDK marker (string decryption).",
         Confidence::Observed, false},
        {"A12-01g", kRvaMarkerFreeString, kEvMarkerFreeStringLen,
         "VMProtectFreeString", "SDK marker (string decryption).",
         Confidence::Observed, false},
        {"A12-02", kRvaIdTable, kEvIdTableLen, "(id table)",
         "8-entry SDK ID table. Dwords are base-relative VAs using 0x7C0000 (e.g. 0x01482D70 -> RVA 0xCC2D70 IsValidImageCRC); no pointers use the original 0x400000 base.",
         Confidence::Observed, false},
        {"A12-06a", kRvaFileCorrupted, kEvFileCorruptedLen, "File Corrupted",
         "Integrity UI string for a modified protected file.",
         Confidence::Observed, false},
        {"A12-06b", kRvaFileModified, kEvFileModifiedLen,
         "File \"%s\" has been modified by another program",
         "Integrity UI message (0xCC08D0).", Confidence::Observed, false},
        {"A12-06c", kRvaReloadPrompt, kEvReloadPromptLen, "Do you want to reload it?",
         "Integrity UI prompt (0xCC0900).", Confidence::Observed, false},
        {"A12-06d", kRvaBadTimestamp, kEvBadTimestampLen,
         "File \"%s\" has an incorrect timestamp and cannot be loaded",
         "Integrity UI message (0xCBFEE8).", Confidence::Observed, false},
        {"PM9a", kRvaExcludedFromMemProt, kEvExcludedFromMemProtLen,
         "ExcludedFromMemoryProtection", "Config key for selective memory protection.",
         Confidence::Observed, false},
        {"PM9b", kRvaMemoryProtection, kEvMemoryProtectionLen, "Memory Protection",
         "UI label: 'protection of the file on disk and image in memory from any changes'.",
         Confidence::Observed, false}
    };
    return v;
}
const std::vector<ApiProbe>& api_probes() {
    static const std::vector<ApiProbe> v = {
        {"IsDebuggerPresent", kRvaIsDebuggerPresentA, 0u,
         "PEB.BeingDebugged byte at FS:[0x30]+2; SDK marker also linked in.",
         "Scrub PEB+2 = 0 at CREATE_PROCESS; or HWBP spoof EAX=0."},
        {"NtQueryInformationProcess", kRvaNtQueryInformationProcess, kProcessDebugPort,
         "ProcessDebugPort (7): nonzero debug port -> reject.",
         "HWBP + context-level return emulation: EAX=0, zero output, EIP=[ESP], ESP+=4+argbytes."},
        {"NtQueryInformationProcess", kRvaNtQueryInformationProcess, kProcessDebugObjectHandle,
         "ProcessDebugObjectHandle (0x1E): success or handle==0 -> reject.",
         "Same stdcall spoof; force zero output and STATUS_SUCCESS."},
        {"NtQueryInformationProcess", kRvaNtQueryInformationProcess, kProcessDebugFlags,
         "ProcessDebugFlags (0x1F): no debug object -> reject.",
         "Same stdcall spoof."},
        {"NtSetInformationThread", kRvaNtSetInformationThread, kThreadHideFromDebugger,
         "ThreadHideFromDebugger (0x11, thread -2) stops #DB delivery.",
         "Spoof STATUS_SUCCESS without hiding; otherwise re-arm from an external sampler."},
        {"NtQueryInformationThread", kRvaNtQueryInformationThread, 0u,
         "Confirm thread hidden; hidden==0 -> reject.",
         "Spoil the confirmation result with the same return emulation."},
        {"NtQuerySystemInformation", kRvaNtQuerySystemInformation,
         kSystemKernelDebuggerInformation,
         "SystemKernelDebuggerInformation (0x23): Enabled && !NotPresent -> reject.",
         "No kernel debugger attached; optional HWBP spoof of the output."},
        {"NtClose", kRvaNtClose, 0u,
         "Invalid-handle trap: NtClose(0xDEADC0DE) -> STATUS_INVALID_HANDLE (0xC0000008).",
         "Forward first-chance with DBG_EXCEPTION_NOT_HANDLED."},
        {"NtDeviceIoControlFile", kRvaNtDeviceIoControlFile, 0u,
         "I/O-control primitive for VM guest-port/device probes (no guest device literal found).",
         "HWBP spoof of the result; or run on physical host."},
        {"GetTickCount64", kRvaGetTickCount64A, 0u,
         "Timing delta exposes a #DB pause (A04-T01).",
         "HWBP + synthetic monotonic values if the hold exceeds a few ms."},
        {"CheckRemoteDebuggerPresent", 0u, 0u,
         "NOT FOUND as a literal in image (whole-image scan, 0 hits).",
         "No interception required."},
        {"OutputDebugStringA/W", 0u, 0u,
         "NOT FOUND as a literal in image (whole-image scan, 0 hits).",
         "No interception required."},
        {"GetThreadContext", 0u, 0u,
         "NOT FOUND as a literal in image (whole-image scan, 0 hits): no DR self-inspection via this API.",
         "Harden by clearing DR6 on resume; VMP 3.10.1 reads DRs from its own exception CONTEXT instead."}
    };
    return v;
}
const std::vector<StartupStep>& startup_tree() {
    static const std::vector<StartupStep> v = {
        {1, "PEB.BeingDebugged", "PEB+2", 2u, "nonzero -> reject",
         "WriteProcessMemory PEB+2 = 0 in the CREATE_SUSPENDED child."},
        {2, "Clear ETW instrumentation callback",
         "NtSetInformationProcess", kProcessInstrumentationCallback,
         "no reject; writes 16 zero bytes", "Allow; the harness itself emits ETW-TI on SetThreadContext."},
        {3, "TitanHide unhide", "NtCreateFile(device)", 0u,
         "if device opens, write HIDE_INFO{UnhideAll,0,0}", "Do not load TitanHide."},
        {4, "ProcessDebugPort", "NtQueryInformationProcess", kProcessDebugPort,
         "NT_SUCCESS && port != 0 -> reject", "Do not create a debug port; use VEH mode."},
        {5, "ProcessDebugObjectHandle", "NtQueryInformationProcess", kProcessDebugObjectHandle,
         "NT_SUCCESS || handle == 0 -> reject", "Spoof EAX=0 and zero the output buffer."},
        {6, "Unaligned debug-object query", "NtQueryInformationProcess", kProcessDebugObjectHandle,
         "status != STATUS_DATATYPE_MISALIGNMENT -> reject", "Preserve the alignment fault."},
        {7, "Debug object counters", "NtCreateDebugObject/ObjectTypeInformation", 0u,
         "counters must be nonzero, then close", "Do not create a debug object."},
        {8, "Hide from debugger", "NtSetInformationThread", kThreadHideFromDebugger,
         "call with thread -2", "Spoof STATUS_SUCCESS; do not actually hide."},
        {9, "Confirm hidden", "NtQueryInformationThread", 0u,
         "NT_SUCCESS && hidden == 0 -> reject", "Spoof the confirmation result."},
        {10, "Kernel debugger", "NtQuerySystemInformation", kSystemKernelDebuggerInformation,
         "Enabled && !NotPresent -> reject", "No kernel debugger attached."},
        {11, "ProcessDebugPort again", "NtQueryInformationProcess", kProcessDebugPort,
         "second check", "Same spoof as step 4."},
        {12, "Hide thread again", "NtSetInformationThread", kThreadHideFromDebugger,
         "second call", "Same spoof as step 8."},
        {13, "Invalid-handle trap", "NtClose", 0u,
         "0xC0000008 first chance; swallowed exception -> reject",
         "Forward with DBG_EXCEPTION_NOT_HANDLED."},
        {14, "Timing + DR read", "TF/RDTSC/single-step filter", 0u,
         "single-step delivered to the application's own filter",
         "Keep the #DB stop short; optionally spoof timing APIs."},
        {15, "DR aggregate", "Context.Dr0..Dr7", 0u,
         "OR of enabled slots' addresses != 0 -> reject; NtRaiseHardError(0x50000018)",
         "Never leave DR0..DR7 armed when VMP's filter runs; use guard page."},
        {16, "DbgUiRemoteBreakin hook", "TerminateProcess", 0u,
         "hook installed -> TerminateProcess(-1, 0xDEADC0DE)",
         "Do not attach a debugger that installs the breakin hook."},
        {17, "Continue to original entry", "(original EP)", 0u,
         "no reject", "EP RVA 0x53D8BF4; resolve live base from the first debug event."}
    };
    return v;
}
const std::vector<PebField>& peb_fields() {
    static const std::vector<PebField> v = {
        {"PEB.BeingDebugged", 0x02u, 1u, "x86 via FS:[0x30]; checked first (A12-11)."},
        {"PEB.NtGlobalFlag", 0x68u, 4u, "scrub to 0 (outside image; CRC cannot see it)."},
        {"PEB.ProcessHeap", 0x18u, 4u, "heap base; flags at +0x40/+0x44."},
        {"Heap.Flags", 0x40u, 4u, "set to 2 (HEAP_GROWABLE) on Vista+ x86."},
        {"Heap.ForceFlags", 0x44u, 4u, "set to 0 on Vista+ x86."},
        {"PEB32.ImageBaseAddress", 0x08u, 4u, "live base from ProcessWow64Information PEB."},
        {"PEB64.NtGlobalFlag", 0xBCu, 4u, "64-bit PEB field when driving from a 64-bit parent."},
        {"PEB64.ProcessHeap", 0x30u, 4u, "64-bit PEB field when driving from a 64-bit parent."}
    };
    return v;
}
const std::vector<TimingSource>& timing_sources() {
    static const std::vector<TimingSource> v = {
        {"GetTickCount64", kRvaGetTickCount64A, "wall-clock delta; two name copies exist."},
        {"GetSystemTimePreciseAsFileTime", kRvaGetSystemTimePrecise, "high-resolution timing."},
        {"GetSystemTimeAsFileTime", kRvaGetSystemTimeAsFileTime, "IAT trailing name pointer."},
        {"Sleep", kRvaSleep, "delay primitive."},
        {"QueryPerformanceCounter", 0u, "only a Qt diagnostic string at 0xB21FA0, not an import (A04-T01)."}
    };
    return v;
}
const std::vector<AntiDumpBand>& dump_bands() {
    static const std::vector<AntiDumpBand> v = {
        {0x025DC000u, 0x025E8000u, kProtectWriteCopy,
         "PAGE_WRITECOPY band sandwiched by READWRITE (PM9); defeats naive bulk ReadProcessMemory."},
        {0x025E9000u, 0x025EA000u, kProtectWriteCopy,
         "second WRITECOPY band (PM9)."},
        {0x007C1000u, 0x011F7000u, kProtectRwx,
         "PAGE_EXECUTE_READWRITE image band (PM9); dispatch page 0x80B7000 is inside it."},
        {0x02600000u, 0x034C9000u, kProtectRwx,
         "second PAGE_EXECUTE_READWRITE image band (PM9)."}
    };
    return v;
}
const DrModel& dr_model() {
    static const DrModel m = {
        4u, 0x55u, 0xAAu, 0u, kDr6StatusMask, kWow64ContextSize,
        "VMP 3.10.1: aggregate = OR over i in 0..3 of (enabled(i) ? Dr[i] : 0); reject when aggregate != 0 (NtRaiseHardError 0x50000018).",
        "legacy inference retains the 3.10.1 DR check (A12-09 UNRESOLVED-2). WOW64 CONTEXT has 6 debug-register slots and is 716 bytes; EIP +184, ESP +196."
    };
    return m;
}
bool check_debugger_presence(const std::uint8_t* image, std::size_t image_size,
                             std::vector<Evidence>* out, std::string* err) {
    const std::vector<Evidence>& src = debugger_evidence();
    std::vector<Evidence> tmp;
    bool ok = true;
    ok &= add_evidence(&tmp, src[0], image_eq(image, image_size, kRvaIsDebuggerPresentA, kEvIsDebuggerPresent, kEvIsDebuggerPresentLen), err, "A04-D01a IsDebuggerPresent");
    ok &= add_evidence(&tmp, src[1], image_eq(image, image_size, kRvaIsDebuggerPresentB, kEvIsDebuggerPresent, kEvIsDebuggerPresentLen), err, "A04-D01b IsDebuggerPresent copy");
    ok &= add_evidence(&tmp, src[2], image_eq(image, image_size, kRvaSdkIsDebuggerPresent, kEvSdkIsDebuggerPresent, kEvSdkIsDebuggerPresentLen), err, "A04-D01c SDK signature");
    ok &= add_evidence(&tmp, src[3], image_eq(image, image_size, kRvaDebuggerFound, kEvDebuggerFound, kEvDebuggerFoundLen), err, "A04-D01d Debugger Found");
    ok &= add_evidence(&tmp, src[4], image_eq(image, image_size, kRvaTebProbeA, kEvTebProbeA, kEvTebProbeALen), err, "A04-D02a TEB probe");
    ok &= add_evidence(&tmp, src[5], image_eq(image, image_size, kRvaTebProbeFs, kEvTebProbeFs, kEvTebProbeFsLen), err, "A04-D02b fs:[edx]");
    ok &= add_evidence(&tmp, src[6], image_eq(image, image_size, kRvaTebProbeB, kEvTebProbeB, kEvTebProbeBLen), err, "A04-D02c TEB probe tail");
    ok &= add_evidence(&tmp, src[7], image_eq(image, image_size, kRvaNtQueryInformationProcess, kEvNtQueryInformationProcess, kEvNtQueryInformationProcessLen), err, "A04-D03 NtQueryInformationProcess");
    ok &= add_evidence(&tmp, src[8], image_eq(image, image_size, kRvaNtSetInformationThread, kEvNtSetInformationThread, kEvNtSetInformationThreadLen), err, "A04-D04 NtSetInformationThread");
    ok &= add_evidence(&tmp, src[9], image_eq(image, image_size, kRvaNtQueryInformationThread, kEvNtQueryInformationThread, kEvNtQueryInformationThreadLen), err, "A04-D05a NtQueryInformationThread");
    ok &= add_evidence(&tmp, src[10], image_eq(image, image_size, kRvaNtQuerySystemInformation, kEvNtQuerySystemInformation, kEvNtQuerySystemInformationLen), err, "A04-D05b NtQuerySystemInformation");
    ok &= add_evidence(&tmp, src[11], image_eq(image, image_size, kRvaCheckKernelDebugger, kEvCheckKernelDebugger, kEvCheckKernelDebuggerLen), err, "A04-D06a CheckKernelDebugger");
    ok &= add_evidence(&tmp, src[12], image_eq(image, image_size, kRvaCheckKernelModeDebugger, kEvCheckKernelModeDebugger, kEvCheckKernelModeDebuggerLen), err, "A04-D06b CheckKernelModeDebugger");
    ok &= add_evidence(&tmp, src[13], image_eq(image, image_size, kRvaSoftIce, kEvSoftIce, kEvSoftIceLen), err, "A04-D06c SoftICE");
    ok &= add_evidence(&tmp, src[14], image_eq(image, image_size, kRvaNtClose, kEvNtClose, kEvNtCloseLen), err, "A04-D07 NtClose");
    ok &= add_evidence(&tmp, src[15], true, err, "A04-D08 negative scan");
    ok &= add_evidence(&tmp, src[16], true, err, "A04-D09 negative scan");
    ok &= add_evidence(&tmp, src[17], image_eq(image, image_size, kRvaStrDebugMode, kEvStrDebugMode, kEvStrDebugModeLen), err, "A04-D10 Debug Mode");
    const bool ngf = image_eq(image, image_size, kRvaNtGlobalFlagCode,
                              kEvNtGlobalFlagCode, kEvNtGlobalFlagCodeLen);
    const bool kh = image_eq(image, image_size, kRvaKernelDebugHelp,
                             kEvKernelDebugHelp, kEvKernelDebugHelpLen);
    const bool dh = image_eq(image, image_size, kRvaDebugModeHelp,
                             kEvDebugModeHelp, kEvDebugModeHelpLen);
    if (!ngf && err != nullptr && err->empty()) *err = "A12-14 NtGlobalFlag code";
    if (!kh && err != nullptr && err->empty()) *err = "A04-D06 help text";
    if (!dh && err != nullptr && err->empty()) *err = "A04-D10 help text";
    ok &= ngf && kh && dh;
    mark(tmp, "A04-D11", true);
    ok &= add_evidence(&tmp, src[18], true, err, "A04-D11 observed freeze");
    ok &= add_evidence(&tmp, src[19], true, err, "A04-D12 WOW64 layout");
    if (out != nullptr) *out = tmp;
    return ok;
}
bool check_anti_vm(const std::uint8_t* image, std::size_t image_size,
                   std::vector<Evidence>* out, std::string* err) {
    const std::vector<Evidence>& src = anti_vm_evidence();
    std::vector<Evidence> tmp;
    bool ok = true;
    ok &= add_evidence(&tmp, src[0], image_eq(image, image_size, kRvaVirtualMachine, kEvVirtualMachine, kEvVirtualMachineLen), err, "A04-V01a VirtualMachine");
    ok &= add_evidence(&tmp, src[1], image_eq(image, image_size, kRvaVirtualizationTools, kEvVirtualizationTools, kEvVirtualizationToolsLen), err, "A04-V01b VirtualizationTools");
    ok &= add_evidence(&tmp, src[2], image_eq(image, image_size, kRvaVirtualizationToolsFound, kEvVirtualizationToolsFoundKey, kEvVirtualizationToolsFoundKeyLen), err, "A04-V01c VirtualizationToolsFound");
    ok &= add_evidence(&tmp, src[3], image_eq(image, image_size, kRvaVirtualizationToolsHelp, kEvVirtualizationToolsHelp, kEvVirtualizationToolsHelpLen), err, "A04-V01d VirtualizationToolsHelp");
    ok &= add_evidence(&tmp, src[4], image_eq(image, image_size, kRvaSdkIsVirtualMachine, kEvSdkIsVirtualMachine, kEvSdkIsVirtualMachineLen), err, "A04-V01e SDK signature");
    ok &= add_evidence(&tmp, src[5], image_eq(image, image_size, kRvaVirtualToolsFoundUi, kEvVirtualizationToolsFound, kEvVirtualizationToolsFoundLen), err, "A04-V02a Virtualization Tools Found");
    ok &= add_evidence(&tmp, src[6], image_eq(image, image_size, kRvaVmHelp, kEvVmHelp, kEvVmHelpLen), err, "A04-V02b help text");
    ok &= add_evidence(&tmp, src[7], image_eq(image, image_size, kRvaVMware, kEvVMware, kEvVMwareLen), err, "A04-V02c VMware");
    ok &= add_evidence(&tmp, src[8], image_eq(image, image_size, kRvaVirtualPc, kEvVirtualPc, kEvVirtualPcLen), err, "A04-V02d Virtual PC");
    ok &= add_evidence(&tmp, src[9], image_eq(image, image_size, kRvaVirtualBox, kEvVirtualBox, kEvVirtualBoxLen), err, "A04-V02e VirtualBox");
    ok &= add_evidence(&tmp, src[10], image_eq(image, image_size, kRvaSandboxie, kEvSandboxie, kEvSandboxieLen), err, "A04-V02f Sandboxie");
    ok &= add_evidence(&tmp, src[11], image_eq(image, image_size, kRvaNtDeviceIoControlFile, kEvNtDeviceIoControlFile, kEvNtDeviceIoControlFileLen), err, "A04-V03a NtDeviceIoControlFile");
    ok &= add_evidence(&tmp, src[12], image_eq(image, image_size, kRvaDeviceIoControlSecond, kEvDeviceIoControlSecond, kEvDeviceIoControlSecondLen), err, "A04-V03b DeviceIoControlFile");
    ok &= add_evidence(&tmp, src[13], image_eq(image, image_size, kRvaNtQueryVirtualMemory, kEvNtQueryVirtualMemory, kEvNtQueryVirtualMemoryLen), err, "A04-V03c NtQueryVirtualMemory");
    ok &= add_evidence(&tmp, src[14], true, err, "A04-V04 unresolved opcode attribution");
    if (out != nullptr) *out = tmp;
    return ok;
}
bool check_timing(const std::uint8_t* image, std::size_t image_size,
                  std::vector<Evidence>* out, std::string* err) {
    const std::vector<Evidence>& src = timing_evidence();
    std::vector<Evidence> tmp;
    bool ok = true;
    ok &= add_evidence(&tmp, src[0], image_eq(image, image_size, kRvaGetTickCount64A, kEvGetTickCount64, kEvGetTickCount64Len), err, "A04-T01a GetTickCount64");
    ok &= add_evidence(&tmp, src[1], image_eq(image, image_size, kRvaGetTickCount64B, kEvGetTickCount64, kEvGetTickCount64Len), err, "A04-T01b GetTickCount64 copy");
    ok &= add_evidence(&tmp, src[2], image_eq(image, image_size, kRvaGetSystemTimePrecise, kEvGetSystemTimePrecise, kEvGetSystemTimePreciseLen), err, "A04-T01c GetSystemTimePreciseAsFileTime");
    ok &= add_evidence(&tmp, src[3], image_eq(image, image_size, kRvaGetSystemTimeAsFileTime + 2u, kEvGetSystemTimeAsFileTime, kEvGetSystemTimeAsFileTimeLen), err, "A04-T01d GetSystemTimeAsFileTime");
    ok &= add_evidence(&tmp, src[4], image_eq(image, image_size, kRvaSleep, kEvSleep, kEvSleepLen), err, "A04-T01e Sleep");
    ok &= add_evidence(&tmp, src[5], true, err, "A04-T01f QPC diagnostic note");
    if (out != nullptr) *out = tmp;
    return ok;
}
bool check_interface(const std::uint8_t* image, std::size_t image_size,
                     std::vector<Evidence>* out, std::string* err) {
    const std::vector<Evidence>& src = interface_evidence();
    std::vector<Evidence> tmp;
    bool ok = true;
    ok &= add_evidence(&tmp, src[0], image_eq(image, image_size, kRvaMarkerIsProtected, kEvMarkerIsProtected, kEvMarkerIsProtectedLen), err, "A12-01a IsProtected");
    ok &= add_evidence(&tmp, src[1], image_eq(image, image_size, kRvaMarkerIsVirtualMachine, kEvMarkerIsVirtualMachine, kEvMarkerIsVirtualMachineLen), err, "A12-01b IsVirtualMachinePresent");
    ok &= add_evidence(&tmp, src[2], image_eq(image, image_size, kRvaMarkerIsDebuggerPresent, kEvMarkerIsDebuggerPresent, kEvMarkerIsDebuggerPresentLen), err, "A12-01c IsDebuggerPresent");
    ok &= add_evidence(&tmp, src[3], image_eq(image, image_size, kRvaMarkerIsValidImageCRC, kEvMarkerIsValidImageCRC, kEvMarkerIsValidImageCRCLen), err, "A12-01d IsValidImageCRC");
    ok &= add_evidence(&tmp, src[4], image_eq(image, image_size, kRvaMarkerDecryptStringA, kEvMarkerDecryptStringA, kEvMarkerDecryptStringALen), err, "A12-01e DecryptStringA");
    ok &= add_evidence(&tmp, src[5], image_eq(image, image_size, kRvaMarkerDecryptStringW, kEvMarkerDecryptStringW, kEvMarkerDecryptStringWLen), err, "A12-01f DecryptStringW");
    ok &= add_evidence(&tmp, src[6], image_eq(image, image_size, kRvaMarkerFreeString, kEvMarkerFreeString, kEvMarkerFreeStringLen), err, "A12-01g FreeString");
    bool id_ok = image_eq(image, image_size, kRvaIdTable, kEvIdTable, kEvIdTableLen);
    if (id_ok) {
        static const std::uint32_t kExpectedRvas[6] = {
            kRvaMarkerIsProtected, kRvaMarkerIsVirtualMachine,
            kRvaMarkerIsDebuggerPresent, kRvaMarkerIsValidImageCRC,
            kRvaMarkerDecryptStringA, kRvaMarkerDecryptStringW
        };
        for (unsigned i = 0u; i < 6u && id_ok; ++i) {
            std::uint32_t va = 0u;
            if (!read_u32(image, image_size, kRvaIdTable + 16u * i + 4u, &va)) {
                id_ok = false;
                break;
            }
            if (kExpectedRvas[i] != 0u && va >= kRuntimeBase &&
                va - kRuntimeBase != kExpectedRvas[i]) {
                id_ok = false;
            }
        }
    }
    ok &= add_evidence(&tmp, src[7], id_ok, err, "A12-02 ID table decode");
    ok &= add_evidence(&tmp, src[8], image_eq(image, image_size, kRvaFileCorrupted, kEvFileCorrupted, kEvFileCorruptedLen), err, "A12-06a File Corrupted");
    ok &= add_evidence(&tmp, src[9], image_eq(image, image_size, kRvaFileModified, kEvFileModified, kEvFileModifiedLen), err, "A12-06b modified message");
    ok &= add_evidence(&tmp, src[10], image_eq(image, image_size, kRvaReloadPrompt, kEvReloadPrompt, kEvReloadPromptLen), err, "A12-06c reload prompt");
    ok &= add_evidence(&tmp, src[11], image_eq(image, image_size, kRvaBadTimestamp, kEvBadTimestamp, kEvBadTimestampLen), err, "A12-06d bad timestamp");
    ok &= add_evidence(&tmp, src[12], image_eq(image, image_size, kRvaExcludedFromMemProt, kEvExcludedFromMemProt, kEvExcludedFromMemProtLen), err, "PM9a ExcludedFromMemoryProtection");
    ok &= add_evidence(&tmp, src[13], image_eq(image, image_size, kRvaMemoryProtection, kEvMemoryProtection, kEvMemoryProtectionLen), err, "PM9b Memory Protection");
    if (out != nullptr) *out = tmp;
    return ok;
}
bool check_target_arrival(const std::uint8_t* image, std::size_t image_size,
                          bool* dispatch_ok, bool* entry_ok, std::string* err) {
    const bool d = image_eq(image, image_size, kDispatchRva, kEvDispatch, kEvDispatchLen);
    const bool e = image_eq(image, image_size, kEntryRva, kEvEntryStub, kEvEntryStubLen);
    if (dispatch_ok != nullptr) *dispatch_ok = d;
    if (entry_ok != nullptr) *entry_ok = e;
    if (!d && err != nullptr && err->empty()) *err = "A04-X01 dispatcher bytes";
    if (!e && err != nullptr && err->empty()) *err = "PM4 entry stub bytes";
    return d && e;
}
bool dispatch_handler_target(const std::uint8_t* image, std::size_t image_size,
                             std::uint32_t handler_base, std::uint32_t* out) {
    if (out == nullptr) return false;
    if (!image_eq(image, image_size, kDispatchRva, kEvDispatch, kEvDispatchLen))
        return false;
    std::uint32_t addend = 0u;
    if (!read_u32(image, image_size, kDispatchRva + 18u, &addend)) return false;
    if (addend != kDispatchAddend) return false;
    *out = handler_base + addend;
    return true;
}
bool dr_slot_enabled(std::uint32_t dr7, unsigned slot) {
    if (slot >= 4u) return false;
    const std::uint32_t bit = 1u << (2u * slot);
    return (dr7 & (bit | (bit << 1u))) != 0u;
}
bool dr_execute_config(std::uint32_t address, unsigned slot, std::uint32_t* dr7_out) {
    if (address == 0u || slot >= 4u || dr7_out == nullptr) return false;
    *dr7_out = 1u << (2u * slot);
    return true;
}
std::uint32_t dr_aggregate(const std::array<std::uint32_t, 4>& dr, std::uint32_t dr7) {
    std::uint32_t aggregate = 0u;
    for (unsigned i = 0u; i < 4u; ++i) {
        if (dr_slot_enabled(dr7, i)) aggregate |= dr[i];
    }
    return aggregate;
}
std::uint32_t dr7_clear_slot_mask(unsigned slot) {
    if (slot >= 4u) return 0u;
    return 3u << (2u * slot);
}
bool wow64_context_layout(std::uint32_t* eip_offset, std::uint32_t* esp_offset,
                          std::uint32_t* context_size) {
    if (eip_offset != nullptr) *eip_offset = kContextEipOffsetWow64;
    if (esp_offset != nullptr) *esp_offset = kContextEspOffsetWow64;
    if (context_size != nullptr) *context_size = kWow64ContextSize;
    return true;
}
ExceptionAction exception_action(std::uint32_t code, bool is_our_breakpoint) {
    switch (code) {
        case kStatusGuardPage:
            return ExceptionAction::HandleContinue;
        case kStatusBreakpoint:
            return ExceptionAction::HandleContinue;
        case kStatusWx86Breakpoint:
            return is_our_breakpoint ? ExceptionAction::HandleContinue
                                     : ExceptionAction::Forward;
        case kStatusWx86SingleStep:
        case kStatusSingleStep:
            return is_our_breakpoint ? ExceptionAction::SpoofReturn
                                     : ExceptionAction::Forward;
        case kStatusInvalidHandle:
        case kStatusAccessViolation:
        default:
            return ExceptionAction::Forward;
    }
}
bool emulate_stdcall_return(SpoofContext* ctx, std::uint32_t return_address,
                            std::uint32_t arg_bytes, bool zero_output,
                            std::uint8_t* out_buffer, std::size_t out_len) {
    if (ctx == nullptr || return_address == 0u || arg_bytes > 0x1000u) return false;
    ctx->eax = 0u;
    ctx->eip = return_address;
    ctx->esp += 4u + arg_bytes;
    ctx->eflags |= kEflagsResumeFlag;
    if (zero_output && out_buffer != nullptr && out_len <= 0x10000u) {
        std::memset(out_buffer, 0, out_len);
    }
    return true;
}
StartupVerdict evaluate_startup(const StartupInputs& in) {
    StartupVerdict v{};
    v.rejected = false;
    v.rejecting_step = 0u;
    v.reason = "continues to original entry";
    if (in.peb_being_debugged) {
        v.rejected = true; v.rejecting_step = 1u; v.reason = "PEB.BeingDebugged"; return v;
    }
    if (in.debug_port_nonzero) {
        v.rejected = true; v.rejecting_step = 4u; v.reason = "ProcessDebugPort != 0"; return v;
    }
    if (in.debug_object_handle_success) {
        v.rejected = true; v.rejecting_step = 5u; v.reason = "ProcessDebugObjectHandle success/0"; return v;
    }
    if (in.debug_object_misaligned_ok) {
        v.rejected = true; v.rejecting_step = 6u; v.reason = "debug-object query not misaligned"; return v;
    }
    if (in.hidden_thread_query_success) {
        v.rejected = true; v.rejecting_step = 9u; v.reason = "hidden query says not hidden"; return v;
    }
    if (in.kernel_debugger_enabled && !in.kernel_debugger_not_present) {
        v.rejected = true; v.rejecting_step = 10u; v.reason = "kernel debugger enabled"; return v;
    }
    if (in.dr_aggregate_value != 0u) {
        v.rejected = true; v.rejecting_step = 15u; v.reason = "DR aggregate != 0"; return v;
    }
    if (in.dbgui_remote_breakin_hooked) {
        v.rejected = true; v.rejecting_step = 16u; v.reason = "DbgUiRemoteBreakin hooked"; return v;
    }
    return v;
}
std::uint32_t guard_page_protect_for_dispatch(std::uint32_t base_protect) {
    return (base_protect & 0xFFu) | kPageGuard;
}
bool guard_page_is_one_shot() { return true; }
bool guard_page_is_page_granular() { return true; }
bool run_antidebug(const std::uint8_t* image, std::size_t image_size,
                   AntiDebugReport* out, std::string* err) {
    if (out == nullptr) return false;
    AntiDebugReport r{};
    bool ok = true;
    ok &= check_debugger_presence(image, image_size, &r.debugger_checks, err);
    ok &= check_anti_vm(image, image_size, &r.anti_vm_checks, err);
    ok &= check_timing(image, image_size, &r.timing_checks, err);
    ok &= check_interface(image, image_size, &r.interface_checks, err);
    ok &= check_target_arrival(image, image_size, &r.dispatch_verified,
                               &r.ep_stub_verified, err);
    r.api_probes = api_probes();
    r.startup_tree = startup_tree();
    r.peb_fields = peb_fields();
    r.timing_sources = timing_sources();
    r.dump_bands = dump_bands();
    r.dr_model = dr_model();
    r.all_evidence_present = ok;
    for (const Evidence& e : r.debugger_checks) r.all_evidence_present &= e.present;
    for (const Evidence& e : r.anti_vm_checks) r.all_evidence_present &= e.present;
    for (const Evidence& e : r.timing_checks) r.all_evidence_present &= e.present;
    for (const Evidence& e : r.interface_checks) r.all_evidence_present &= e.present;
    *out = r;
    return ok;
}
}
}
