#ifndef VMP312_ALLOCATOR_HPP
#define VMP312_ALLOCATOR_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace vmp312 {
namespace allocator {
constexpr std::uint32_t kRuntimeBase        = 0x007C0000u;
constexpr std::uint32_t kOriginalBase       = 0x00400000u;
constexpr std::uint32_t kImageSize          = 0x05848000u;
constexpr std::uint32_t kNewThunkRva        = 0x1E47574u;
constexpr std::uint32_t kNewCoreRva         = 0x1E48045u;
constexpr std::uint32_t kNewCoreTarget      = 0x1E48045u;
constexpr std::uint32_t kDeleteThunkRva     = 0x1E478E5u;
constexpr std::uint32_t kDeleteCoreRva      = 0x1E4940Cu;
constexpr std::uint32_t kMemcpyRva          = 0x1E47580u;
constexpr std::uint32_t kMallocRva          = 0x1E4B9DBu;
constexpr std::uint32_t kFreeRva            = 0x1E4BAB4u;
constexpr std::uint32_t kReallocRva         = 0x1E5142Bu;
constexpr std::uint32_t kHeapAllocShadowVa  = 0x261406Cu;
constexpr std::uint32_t kHeapFreeShadowVa   = 0x2614070u;
constexpr std::uint32_t kHeapHandleVa       = 0x261D5DCu;
constexpr std::uint32_t kHeapModeVa         = 0x261EF00u;
constexpr std::uint32_t kInitFlagVa         = 0x261D398u;
constexpr std::uint32_t kPebHeapStubRva     = 0x57C94F5u;
constexpr std::uint32_t kNtGlobalFlagRva    = 0x098FAADu;
constexpr std::uint32_t kHiddenIatRva       = 0x2D09070u;
constexpr std::uint32_t kHiddenIatVa        = kRuntimeBase + kHiddenIatRva;
constexpr std::uint32_t kNewCallSiteRva     = 0x1E2F99Au;
constexpr std::uint32_t kSlotGetModuleHandleA = 0x04u;
constexpr std::uint32_t kSlotLoadLibraryA     = 0x08u;
constexpr std::uint32_t kSlotGetProcAddress   = 0x0Cu;
constexpr std::uint32_t kSlotRtlAllocateHeap  = 0x10u;
constexpr std::uint32_t kSlotHeapFree         = 0x14u;
constexpr std::uint32_t kSlotExitProcess      = 0x18u;
constexpr std::uint32_t kApiGetModuleHandleA  = 0x75EED640u;
constexpr std::uint32_t kApiLoadLibraryA      = 0x75F02640u;
constexpr std::uint32_t kApiGetProcAddress    = 0x75EE6780u;
constexpr std::uint32_t kApiRtlAllocateHeap   = 0x7768DBA0u;
constexpr std::uint32_t kApiHeapFree          = 0x75EE41B0u;
constexpr std::uint32_t kApiExitProcess       = 0x75EFBA30u;
constexpr std::uint32_t kPebOffset           = 0x30u;
constexpr std::uint32_t kPebProcessHeap      = 0x18u;
constexpr std::uint32_t kPebNtGlobalFlag     = 0x68u;
constexpr std::uint32_t kHeapFlagsOffset     = 0x40u;
constexpr std::uint32_t kHeapForceFlagsOffset= 0x44u;
constexpr std::uint32_t kNtGlobalFlagDebugBit= 0x100u;
constexpr std::uint32_t kHeapNoSerialize     = 0x01u;
constexpr std::uint32_t kHeapGrowable        = 0x02u;
constexpr std::uint32_t kHeapGenerateExceptions = 0x04u;
constexpr std::uint32_t kHeapZeroMemory      = 0x08u;
constexpr std::uint32_t kHeapReallocInPlace  = 0x10u;
constexpr std::uint32_t kHeapFlagsNormal     = kHeapGrowable;
constexpr std::uint32_t kHeapForceFlagsNormal= 0u;
constexpr std::uint32_t kPageNoAccess        = 0x01u;
constexpr std::uint32_t kPageReadOnly        = 0x02u;
constexpr std::uint32_t kPageReadWrite       = 0x04u;
constexpr std::uint32_t kPageWriteCopy       = 0x08u;
constexpr std::uint32_t kPageExecuteRead     = 0x20u;
constexpr std::uint32_t kPageExecuteReadWrite= 0x40u;
constexpr std::uint32_t kPageGuard           = 0x100u;
constexpr std::uint32_t kPageGuardRw         = kPageReadWrite | kPageGuard;
constexpr std::uint32_t kObserverGuardProtect = kPageExecuteReadWrite | kPageGuard;
constexpr std::uint32_t kMemCommit           = 0x1000u;
constexpr std::uint32_t kMemReserve          = 0x2000u;
constexpr std::uint32_t kMemPrivate          = 0x20000u;
constexpr std::uint32_t kMemImage            = 0x1000000u;
constexpr std::uint32_t kVaExReserveSize     = 0x100000u;
constexpr std::uint32_t kHeapZeroAllocSize   = 0x41C4u;
enum class HeapFlags : std::uint32_t {
    none            = 0u,
    growable        = kHeapGrowable,
    zero_memory     = kHeapZeroMemory,
    realloc_in_place= kHeapReallocInPlace,
};
inline HeapFlags operator|(HeapFlags a, HeapFlags b) {
    return static_cast<HeapFlags>(static_cast<std::uint32_t>(a) |
                                  static_cast<std::uint32_t>(b));
}
inline HeapFlags operator&(HeapFlags a, HeapFlags b) {
    return static_cast<HeapFlags>(static_cast<std::uint32_t>(a) &
                                  static_cast<std::uint32_t>(b));
}
inline bool has_flag(HeapFlags value, HeapFlags bit) {
    return (static_cast<std::uint32_t>(value) & static_cast<std::uint32_t>(bit)) != 0u;
}
struct EvidenceRecord {
    const char*        name;
    std::uint32_t      rva;
    const std::uint8_t* bytes;
    std::size_t        length;
    const char*        note;
};
struct ApiEvidence {
    const char* name;
    std::uint32_t file_offset;
    const char* bytes;
    std::uint32_t api_va;
    std::uint32_t iat_slot;
};
struct HiddenIat {
    std::uint32_t guard;
    std::uint32_t relocated_const;
    std::array<std::uint32_t, 6> apis{};
};
struct GuardRegion {
    std::uint32_t base;
    std::uint32_t size;
    std::uint32_t protect;
    std::uint32_t type;
    bool          full_read;
};
enum class RegionKind {
    other,
    guard_page,
    write_copy,
    execute_read_write,
    execute_read,
};
struct Verification {
    std::size_t evidence_checked = 0u;
    std::size_t api_names_checked = 0u;
    std::size_t hidden_iat_matches = 0u;
    bool peb_stub_ok = false;
    bool nt_global_flag_stub_ok = false;
    bool heap_call_sites_ok = false;
};
struct VersionDelta {
    const char* feature;
    const char* legacy_source;
    const char* legacy_evidence;
};
const EvidenceRecord* evidence_table();
std::size_t            evidence_count();
const ApiEvidence*     api_evidence_table();
std::size_t            api_evidence_count();
const VersionDelta*    version_delta_table();
std::size_t            version_delta_count();
extern const GuardRegion kGuiGuard[];
extern const std::size_t kGuiGuardLen;
extern const GuardRegion kConGuard[];
extern const std::size_t kConGuardLen;
extern const GuardRegion kGuiWriteCopy[];
extern const std::size_t kGuiWriteCopyLen;
extern const GuardRegion kConWriteCopy[];
extern const std::size_t kConWriteCopyLen;
extern const GuardRegion kGuiRwx[];
extern const std::size_t kGuiRwxLen;
extern const GuardRegion kConRwx[];
extern const std::size_t kConRwxLen;
std::uint32_t round_up_heap(std::uint32_t size);
std::uint32_t round_up_small_block(std::uint32_t size);
std::uint32_t heap_header_size(std::uint32_t logical_size);
std::uint32_t logical_size_from_header(std::uint32_t header);
std::uint32_t copy_length(std::uint32_t old_logical, std::uint32_t new_size);
class Heap {
public:
    Heap();
    ~Heap();
    Heap(const Heap&) = delete;
    Heap& operator=(const Heap&) = delete;
    void*  alloc(std::uint32_t size, HeapFlags flags = HeapFlags::none);
    void   free(void* ptr);
    void*  realloc(void* ptr, std::uint32_t size);
    std::uint32_t size_of(const void* ptr) const;
    bool   owns(const void* ptr) const;
    std::size_t live_blocks() const;
    std::uint32_t total_live_bytes() const;
private:
    struct Block {
        std::unique_ptr<std::uint8_t[]> storage;
        std::uint8_t* user = nullptr;
        std::uint32_t capacity = 0u;
        std::uint32_t logical = 0u;
    };
    std::vector<Block> blocks_;
};
bool decode_hidden_iat(const std::uint8_t* image, std::size_t size, HiddenIat* out);
bool decode_peb_heap_stub(const std::uint8_t* image, std::size_t size);
bool decode_ntglobalflag_stub(const std::uint8_t* image, std::size_t size);
bool decode_heap_call_sites(const std::uint8_t* image, std::size_t size);
bool verify_image_bytes(const std::uint8_t* image, std::size_t size, Verification* out);
bool verify_fullmem_api_names(const std::uint8_t* mem, std::size_t size,
                              std::size_t* matched);
RegionKind classify_region(std::uint32_t protect, std::uint32_t type);
bool is_guard(const GuardRegion& region);
bool is_write_copy(const GuardRegion& region);
bool is_execute_read_write(const GuardRegion& region);
std::uint64_t guard_total(const GuardRegion* regions, std::size_t count);
std::uint32_t guard_size_mask();
const std::uint32_t* observer_guard_rvas();
std::size_t           observer_guard_count();
const char* heap_flag_name(std::uint32_t bit);
const char* region_kind_name(RegionKind kind);
}
}
#endif
