#ifndef VMP312_ERRORS_HPP
#define VMP312_ERRORS_HPP
#include <cstddef>
#include <cstdint>
namespace vmp312 {
namespace errors {
inline constexpr std::uint32_t kImageRuntimeBase = 0x7C0000u;
inline constexpr std::uint32_t kNoRva = 0xFFFFFFFFu;
struct ByteString {
    std::uint32_t rva;
    const char* text;
    const char* bytes;
};
inline constexpr std::size_t kLegacyGuiKeyCount = 159u;
inline constexpr std::size_t kLegacyGuiMessageCount = 170u;
inline constexpr std::size_t kLegacyDialogCount = 5u;
inline constexpr std::size_t kLegacyEmbeddedErrorNameCount = 978u;
inline constexpr std::size_t kLegacyMarkerCount = 18u;
inline constexpr std::size_t kLegacyStatusStringCount = 1487u;
extern const ByteString kLegacyStatusStrings[kLegacyStatusStringCount];
extern const ByteString kLegacyGuiKeys[kLegacyGuiKeyCount];
extern const ByteString kLegacyGuiMessages[kLegacyGuiMessageCount];
extern const ByteString kLegacyDialogs[kLegacyDialogCount];
extern const ByteString kLegacyEmbeddedErrorNames[kLegacyEmbeddedErrorNameCount];
extern const ByteString kLegacyMarkers[kLegacyMarkerCount];
enum SerialStateFlag : std::uint32_t {
    SERIAL_STATE_SUCCESS                = 0x00000000u,
    SERIAL_STATE_FLAG_CORRUPTED         = 0x00000001u,
    SERIAL_STATE_FLAG_INVALID           = 0x00000002u,
    SERIAL_STATE_FLAG_BLACKLISTED       = 0x00000004u,
    SERIAL_STATE_FLAG_DATE_EXPIRED      = 0x00000008u,
    SERIAL_STATE_FLAG_RUNNING_TIME_OVER = 0x00000010u,
    SERIAL_STATE_FLAG_BAD_HWID          = 0x00000020u,
    SERIAL_STATE_FLAG_MAX_BUILD_EXPIRED = 0x00000040u,
};
enum class ActivationStatus : int {
    Ok = 0, SmallBuffer = 1, NoConnection = 2, BadReply = 3, Banned = 4,
    Corrupted = 5, BadCode = 6, AlreadyUsed = 7, SerialUnknown = 8,
    Expired = 9, NotAvailable = 10
};
enum class LicenseError : int {
    AllRight = 0,
    UnsupportedAlgorithm = 1,
    UnsupportedNumberOfBits = 2,
    UserNameIsTooLong = 3,
    EmailIsTooLong = 4,
    UserDataIsTooLong = 5,
    HwidHasBadSize = 6,
    ProductCodeHasBadSize = 7,
    SerialNumberTooLong = 8,
    BadProductInfo = 9,
    BadSerialNumberInfo = 10,
    BadSerialNumberContainer = 11,
    NotEmptySerialNumberContainer = 12,
    BadPrivateExponent = 13,
    BadModulus = 14,
    HwidIsTooLong = 15,
    MalformedSerial = 16,
    ChecksumMismatch = 17,
    ProductCodeMismatch = 18,
    BadPublicExponent = 19,
    HwidMismatch = 20,
    SerialExpired = 21,
    RunningTimeOver = 22,
    MaxBuildExpired = 23,
    SerialBlacklisted = 24,
    BadActivationRequest = 25,
    BadActivationResponse = 26,
    ActivationCodeRejected = 27,
    BadConfig = 28,
};
inline constexpr int kLicenseErrorCount = 29;
enum class OpenStatus : int {
    Success = 0, OpenError = 1, UnknownFormat = 2, InvalidFormat = 3,
    UnsupportedCpu = 4, UnsupportedSubsystem = 5
};
enum class LoaderMessageType : int {
    InitializationError = 0, ProcNotFound = 1, OrdinalNotFound = 2,
    FileCorrupted = 3, DebuggerFound = 4, UnregisteredVersion = 5,
    VirtualMachineFound = 6
};
enum class RuntimeDialogId : int {
    DebuggerFound = 0, VirtualMachineFound = 1, FileCorrupted = 2,
    SerialNumberRequired = 3, HwidMismatched = 4
};
enum class CoreMessageType : int {
    Information = 0, Warning = 1, Error = 2, Added = 3, Changed = 4, Deleted = 5
};
enum class GuiNotificationType : int {
    Info = 0, Warning = 1, Error = 2, Progress = 3, Stage = 4
};
enum class VmStatus : std::uint32_t {
    Ok = 0u,
    UnmappedRead = 1u,
    InvalidRead = 2u,
    InvalidWrite = 3u,
    StackOverflow = 4u,
    StackUnderflow = 5u,
    BadRegisterIndex = 6u,
    PageLimitReached = 7u,
    CaptureParseError = 8u,
    CaptureFileMissing = 9u,
    CaptureShortRead = 10u,
    GuardPageInvalid = 11u,
    SelectorInvalid = 12u,
    KeyStateInvalid = 13u,
    LayoutInvalid = 14u,
};
enum class HardErrorResponse : int {
    ReturnToCaller = 0, NotHandled = 1, Abort = 2, Cancel = 3, Ignore = 4,
    No = 5, Ok = 6, Retry = 7, Yes = 8
};
enum class HardErrorButton : int {
    Ok = 0, OkCancel = 1, AbortRetryIgnore = 2, YesNoCancel = 3,
    YesNo = 4, RetryCancel = 5, CancelTryAgainContinue = 6
};
enum class HardErrorIcon : std::uint32_t {
    None = 0x00u, Error = 0x10u, Hand = 0x10u, Stop = 0x10u,
    Question = 0x20u, Warning = 0x30u, Exclamation = 0x30u,
    Information = 0x40u, Asterisk = 0x40u, UserIcon = 0x80u
};
enum class ExceptionDisposition : int {
    ContinueExecution = 0, ContinueSearch = 1, ExecuteHandler = 2,
    CollidedUnwind = 3
};
enum class ExceptionAction : int { Forward = 0, HandleContinue = 1, SpoofReturn = 2 };
inline constexpr std::uint32_t STATUS_SUCCESS                 = 0x00000000u;
inline constexpr std::uint32_t STATUS_ACCESS_VIOLATION        = 0xC0000005u;
inline constexpr std::uint32_t STATUS_INVALID_HANDLE          = 0xC0000008u;
inline constexpr std::uint32_t STATUS_GUARD_PAGE_VIOLATION    = 0x80000001u;
inline constexpr std::uint32_t STATUS_BREAKPOINT              = 0x80000003u;
inline constexpr std::uint32_t STATUS_SINGLE_STEP             = 0x80000004u;
inline constexpr std::uint32_t STATUS_WX86_SINGLE_STEP        = 0x4000001Eu;
inline constexpr std::uint32_t STATUS_WX86_BREAKPOINT         = 0x4000001Fu;
inline constexpr std::uint32_t STATUS_SERVICE_NOTIFICATION    = 0x40000018u;
inline constexpr std::uint32_t STATUS_PORT_NOT_SET            = 0xC0000353u;
inline constexpr std::uint32_t HARDERROR_OVERRIDE_ERRORMODE   = 0x10000000u;
inline constexpr std::uint32_t NT_HARD_ERROR_ANTI_DEBUG       = 0x50000018u;
inline constexpr std::uint32_t LOADER_HARD_ERROR_STATUS       = 0x50000018u;
inline constexpr std::uint32_t STATUS_DRIVER_INTERNAL_ERROR   = 0xC000000Eu;
inline constexpr std::uint32_t STATUS_BUFFER_TOO_SMALL        = 0xC0000023u;
inline constexpr std::uint32_t DBG_PRINTEXCEPTION_C           = 0x40010006u;
inline constexpr std::uint32_t DBG_PRINTEXCEPTION_WIDE_C      = 0x4001000Au;
inline constexpr std::uint32_t MSVC_CPP_EXCEPTION             = 0xE06D7363u;
inline bool nt_success(std::uint32_t status) noexcept { return status < 0x80000000u; }
inline constexpr std::uint32_t INVALID_HANDLE_TRAP          = 0xDEADC0DEu;
inline constexpr std::uint32_t CONTEXT_DEBUG_REGISTERS_FLAG = 0x00010000u;
inline constexpr std::uint32_t DR6_BREAKPOINT_STATUS_MASK   = 0x0000000Fu;
inline constexpr std::uint32_t EFLAGS_TRAP_FLAG             = 0x00000100u;
inline constexpr std::uint32_t EFLAGS_RESUME_FLAG           = 0x00010000u;
inline constexpr std::uint8_t  FILTER_NOP_BYTE              = 0x90u;
inline constexpr std::uint32_t CONTEXT_X86_SIZE             = 716u;
inline constexpr std::uint32_t CONTEXT_WOW64_SIZE           = 716u;
const char* serial_state_flag_name(std::uint32_t flag) noexcept;
const char* activation_status_name(ActivationStatus s) noexcept;
const char* license_error_name(LicenseError e) noexcept;
const char* open_status_name(OpenStatus s) noexcept;
const char* loader_message_name(LoaderMessageType t) noexcept;
const char* core_message_name(CoreMessageType t) noexcept;
const char* gui_notification_name(GuiNotificationType t) noexcept;
const char* vm_status_name(VmStatus s) noexcept;
const char* hard_error_response_name(HardErrorResponse r) noexcept;
const char* hard_error_button_name(HardErrorButton b) noexcept;
const char* hard_error_icon_name(HardErrorIcon i) noexcept;
const char* exception_disposition_name(ExceptionDisposition d) noexcept;
const char* exception_action_name(ExceptionAction a) noexcept;
const char* ntstatus_name(std::uint32_t code) noexcept;
enum class FilterId : int {
    InvalidHandleTrap = 0, SingleStepDrAggregate = 1, VirtualMachineNop = 2,
    VectoredContinueSearch = 3, GuardPageReArm = 4
};
struct ExceptionFilterRecord {
    FilterId id;
    const char* name;
    const char* filter_expression;
    const char* handler_action;
    const char* evidence;
};
inline constexpr std::size_t kExceptionFilterCount = 5u;
extern const ExceptionFilterRecord kExceptionFilters[kExceptionFilterCount];
bool filter_invalid_handle(std::uint32_t code) noexcept;
bool filter_debug_register_aggregate(std::uint32_t context_flags,
                                     std::uint32_t dr0, std::uint32_t dr1,
                                     std::uint32_t dr2, std::uint32_t dr3) noexcept;
bool filter_vm_detected(std::uint8_t byte_at_exception_address) noexcept;
ExceptionDisposition vectored_observer_disposition(std::uint32_t code,
                                                    std::uint32_t dr6_status) noexcept;
std::uint32_t loader_message_text_rva(LoaderMessageType t) noexcept;
std::uint32_t dialog_text_rva(RuntimeDialogId id) noexcept;
const char* runtime_dialog_name(RuntimeDialogId id) noexcept;
const char* filter_name(FilterId id) noexcept;
const ByteString* find_gui_key(std::uint32_t rva) noexcept;
const ByteString* find_gui_message(std::uint32_t rva) noexcept;
const ByteString* find_dialog(std::uint32_t rva) noexcept;
const ByteString* find_embedded_error_name(std::uint32_t rva) noexcept;
const ByteString* find_marker(std::uint32_t rva) noexcept;
const ByteString* find_any_string(std::uint32_t rva) noexcept;
const char* embedded_error_name(std::uint32_t rva) noexcept;
bool is_loader_message_rva(std::uint32_t rva) noexcept;
bool is_marker_rva(std::uint32_t rva) noexcept;
}
}
#endif
