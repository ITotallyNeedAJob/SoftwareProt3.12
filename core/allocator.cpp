#include "allocator.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
#include <utility>
namespace vmp311 {
namespace allocator {
#include "evidence_byte_arrays.inc"
#include "guard_region_bands.inc"
namespace {
const std::uint8_t* at(const std::uint8_t* image, std::size_t size,
                       std::uint32_t rva, std::size_t need) {
    if (image == nullptr) return nullptr;
    if (static_cast<std::uint64_t>(rva) + need > static_cast<std::uint64_t>(size))
        return nullptr;
    return image + rva;
}
std::uint32_t read_u32(const std::uint8_t* p) {
    std::uint32_t v = 0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
bool bytes_eq(const std::uint8_t* p, const std::uint8_t* want, std::size_t n) {
    return p != nullptr && std::memcmp(p, want, n) == 0;
}
const EvidenceRecord kEvidence[] = {
    {"kEvNewThunk",          kNewThunkRva,      kEvNewThunk,          sizeof(kEvNewThunk),          "W07-01: hotpatch pad + E9 to allocator core"},
    {"kEvAllocCoreHead",     kNewCoreRva,       kEvAllocCoreHead,     sizeof(kEvAllocCoreHead),     "W07-01: allocator core head"},
    {"kEvAllocCoreTail",     kNewCoreRva + 0x26,kEvAllocCoreTail,     sizeof(kEvAllocCoreTail),     "W07-01: lazy init + throw path"},
    {"kEvDeleteThunk",       kDeleteThunkRva,   kEvDeleteThunk,       sizeof(kEvDeleteThunk),       "NAMING: operator delete jmp chain"},
    {"kEvHeapFreeCall",      0x1E49468u,        kEvHeapFreeCall,      sizeof(kEvHeapFreeCall),      "HeapFree(_crtheap,0,ptr)"},
    {"kEvMallocShadow",      0x1E4B9EFu,        kEvMallocShadow,      sizeof(kEvMallocShadow),      "mov edi,[shadow_alloc]; call edi"},
    {"kEvMallocMode",        0x1E4BA16u,        kEvMallocMode,        sizeof(kEvMallocMode),        "mode 1 exact / mode 3 align16"},
    {"kEvMallocAlign",       0x1E4BA3Eu,        kEvMallocAlign,       sizeof(kEvMallocAlign),       "(size+15)&~15 before RtlAllocateHeap"},
    {"kEvHeapZeroAlloc",     0x1E4E59Cu,        kEvHeapZeroAlloc,     sizeof(kEvHeapZeroAlloc),     "RtlAllocateHeap(heap,8,0x41C4)"},
    {"kEvVirtualAllocEx",    0x1E4E5B6u,        kEvVirtualAllocEx,    sizeof(kEvVirtualAllocEx),    "VirtualAllocEx(0,0,0x100000,MEM_RESERVE,PAGE_READWRITE)"},
    {"kEvHeapFreeShadow",    0x1E4E5D0u,        kEvHeapFreeShadow,    sizeof(kEvHeapFreeShadow),    "rollback: HeapFree(heap,0,mem)"},
    {"kEvReallocPrologue",   kReallocRva,       kEvReallocPrologue,   sizeof(kEvReallocPrologue),   "realloc: null->malloc, size0->free"},
    {"kEvReallocHeader",     0x1E514C1u,        kEvReallocHeader,     sizeof(kEvReallocHeader),     "CRT header [ptr-4]-1, min(old,new), memcpy"},
    {"kEvReallocAlign",      0x1E514EDu,        kEvReallocAlign,      sizeof(kEvReallocAlign),      "realloc grow: align16 + RtlAllocateHeap(heap,0,size)"},
    {"kEvReallocFreeOld",    0x1E51529u,        kEvReallocFreeOld,    sizeof(kEvReallocFreeOld),    "realloc frees the old block"},
    {"kEvPebHeapStub",       kPebHeapStubRva,   kEvPebHeapStub,       sizeof(kEvPebHeapStub),       "PEB+0x18 -> hidden IAT +0x10, flags=0"},
    {"kEvNtGlobalFlag",      kNtGlobalFlagRva,  kEvNtGlobalFlag,      sizeof(kEvNtGlobalFlag),      "A12-14: NtGlobalFlag bit-8 test"},
    {"kEvHiddenIat",         kHiddenIatRva - 4u,kEvHiddenIat,        sizeof(kEvHiddenIat),         "guard + relocated const + 6 API VAs"},
    {"kEvHiddenIatFreeLoad", 0x3004B5Eu,        kEvHiddenIatFreeLoad, sizeof(kEvHiddenIatFreeLoad), "mutated stub reads IAT+0x14 (HeapFree)"},
    {"kEvNewCallSite",       kNewCallSiteRva,   kEvNewCallSite,       sizeof(kEvNewCallSite),       "push 8; call operator new"},
};
const ApiEvidence kApiEvidence[] = {
    {"GetModuleHandleA", 0x678B63Au, kEvApiGetModuleHandleA, kApiGetModuleHandleA, kSlotGetModuleHandleA},
    {"LoadLibraryA",     0x678D99Fu, kEvApiLoadLibraryA,     kApiLoadLibraryA,     kSlotLoadLibraryA},
    {"GetProcAddress",   0x678BD0Eu, kEvApiGetProcAddress,   kApiGetProcAddress,   kSlotGetProcAddress},
    {"RtlAllocateHeap",  0x7814DB7u, kEvApiRtlAllocateHeap,  kApiRtlAllocateHeap,  kSlotRtlAllocateHeap},
    {"HeapFree",         0x678CBF2u, kEvApiHeapFree,         kApiHeapFree,         kSlotHeapFree},
    {"ExitProcess",      0x6789AEDu, kEvApiExitProcess,      kApiExitProcess,      kSlotExitProcess},
};
const VersionDelta kVersionDelta[] = {
    {"section protection setup",
     "runtime file_manager:576-592 (VirtualProtect + PAGE_WRITECOPY for write-only sections)",
     "IMG 0x1E4E5B6 VirtualAllocEx RW reserve; MAN WRITECOPY 0x291C000/0x2929000 (GUI)"},
    {"executable scratch pages",
     "runtime hook_manager:662,667 (VirtualAlloc MEM_RESERVE|MEM_COMMIT + PAGE_EXECUTE_READWRITE)",
     "MAN GUI 0x2960000 size 0xEA9000 protect 0x40; CON 0x21DE000 size 0xD04000 protect 0x40"},
    {"allocator backend",
     "runtime core:29-61 (driver build ExAllocatePool ExFreePool wrappers)",
     "IMG 0x2D09080 ntdll!RtlAllocateHeap, 0x2D09084 kernel32!HeapFree"},
    {"guard pages",
     "runtime loader:2241,2274,2883,2917 (old_protect & PAGE_GUARD handling)",
     "MAN 8x protect 0x104 MEM_PRIVATE regions per capture, 81,920 B total"},
    {"new / delete and allocation header",
     "core invariant precompiled:5-70 (malloc(s+8), 4-byte guard pattern, 0x55 poison on free)",
     "IMG 0x1E47574 -> 0x1E48045; 0x1E514C1 reads [ptr-4]-1 as logical size"},
    {"self-modifying image",
     "runtime file_manager:579-580 (PAGE_EXECUTE_READWRITE when ERW section characteristics set)",
     "PM9: .text 0x7C1000-0x11F7000 and .S#; 0x2600000-0x34C9000 are RWX"},
};
constexpr std::uint8_t kZeroAllocPattern[] = {
    0x68, 0xC4, 0x41, 0x00, 0x00, 0x6A, 0x08, 0xFF, 0x35,
    0xDC, 0xD5, 0x61, 0x02, 0xFF, 0x15, 0x6C, 0x40, 0x61, 0x02};
constexpr std::uint8_t kVirtualAllocExPattern[] = {
    0x6A, 0x04, 0x68, 0x00, 0x20, 0x00, 0x00, 0x68,
    0x00, 0x00, 0x10, 0x00, 0x57, 0x57, 0xE8};
constexpr std::uint8_t kReallocHeaderPattern[] = {
    0x8B, 0x43, 0xFC, 0x48, 0x3B, 0xC6, 0x72, 0x02, 0x8B, 0xC6, 0x50};
constexpr std::uint8_t kMallocAlignPattern[] = {
    0x83, 0xC6, 0x0F, 0x83, 0xE6, 0xF0, 0x56, 0x6A, 0x00, 0xFF, 0x35,
    0xDC, 0xD5, 0x61, 0x02, 0xFF, 0xD7};
constexpr std::uint8_t kPebPattern[] = {
    0x64, 0xA1, 0x30, 0x00, 0x00, 0x00, 0xB2, 0x80, 0x8B, 0x50, 0x18};
constexpr std::uint8_t kPebIatLoad[] = {0xA1, 0x80, 0x90, 0x4C, 0x03};
constexpr std::uint8_t kNtGlobalFlagPattern[] = {
    0x64, 0xA1, 0x30, 0x00, 0x00, 0x00, 0x8B, 0x40, 0x68,
    0xC1, 0xE8, 0x08, 0xA8, 0x01, 0x75};
constexpr std::uint32_t kObserverGuardRvas[] = {
    0x4418000u, 0x4376000u, 0x3274000u, 0x1602000u, 0x2113000u};
constexpr std::uint8_t kFreePoison = 0x55u;
}
const EvidenceRecord* evidence_table() { return kEvidence; }
std::size_t evidence_count() { return sizeof(kEvidence) / sizeof(kEvidence[0]); }
const ApiEvidence* api_evidence_table() { return kApiEvidence; }
std::size_t api_evidence_count() { return sizeof(kApiEvidence) / sizeof(kApiEvidence[0]); }
const VersionDelta* version_delta_table() { return kVersionDelta; }
std::size_t version_delta_count() { return sizeof(kVersionDelta) / sizeof(kVersionDelta[0]); }
std::uint32_t round_up_heap(std::uint32_t size) {
    if (size > std::numeric_limits<std::uint32_t>::max() - 15u) return 0u;
    const std::uint32_t rounded = (size + 15u) & ~15u;
    return rounded == 0u ? 16u : rounded;
}
std::uint32_t round_up_small_block(std::uint32_t size) {
    if (size > std::numeric_limits<std::uint32_t>::max() - 23u) return 0u;
    const std::uint32_t rounded = (size + 23u) & ~15u;
    return rounded == 0u ? 16u : rounded;
}
std::uint32_t heap_header_size(std::uint32_t logical_size) {
    if (logical_size == std::numeric_limits<std::uint32_t>::max()) return 0u;
    return logical_size + 1u;
}
std::uint32_t logical_size_from_header(std::uint32_t header) {
    return header == 0u ? 0u : header - 1u;
}
std::uint32_t copy_length(std::uint32_t old_logical, std::uint32_t new_size) {
    return std::min(old_logical, new_size);
}
Heap::Heap() = default;
Heap::~Heap() = default;
void* Heap::alloc(std::uint32_t size, HeapFlags flags) {
    const std::uint32_t capacity = round_up_heap(size);
    if (capacity == 0u) return nullptr;
    const std::size_t storage_size = static_cast<std::size_t>(capacity) + 32u;
    auto storage = std::unique_ptr<std::uint8_t[]>(new std::uint8_t[storage_size]());
    const std::uintptr_t raw = reinterpret_cast<std::uintptr_t>(storage.get());
    const std::uintptr_t aligned = (raw + 4u + 15u) & ~static_cast<std::uintptr_t>(15u);
    std::uint8_t* user = reinterpret_cast<std::uint8_t*>(aligned);
    if (user < storage.get() + 4u || user + capacity > storage.get() + storage_size)
        return nullptr;
    const std::uint32_t header = heap_header_size(size);
    if (header == 0u) return nullptr;
    std::memcpy(user - 4, &header, sizeof(header));
    if (has_flag(flags, HeapFlags::zero_memory))
        std::memset(user, 0, capacity);
    Block block;
    block.storage = std::move(storage);
    block.user = user;
    block.capacity = capacity;
    block.logical = size;
    blocks_.push_back(std::move(block));
    return user;
}
void Heap::free(void* ptr) {
    if (ptr == nullptr) return;
    auto it = std::find_if(blocks_.begin(), blocks_.end(),
                           [ptr](const Block& b) { return b.user == ptr; });
    if (it == blocks_.end()) return;
    const std::uint32_t header = heap_header_size(it->logical);
    std::uint32_t observed = 0u;
    std::memcpy(&observed, static_cast<std::uint8_t*>(ptr) - 4, sizeof(observed));
    if (observed != header) return;
    std::memset(it->user, kFreePoison, it->capacity);
    blocks_.erase(it);
}
void* Heap::realloc(void* ptr, std::uint32_t size) {
    if (ptr == nullptr) return alloc(size);
    if (size == 0u) {
        free(ptr);
        return nullptr;
    }
    auto it = std::find_if(blocks_.begin(), blocks_.end(),
                           [ptr](const Block& b) { return b.user == ptr; });
    if (it == blocks_.end()) return nullptr;
    std::uint32_t observed = 0u;
    std::memcpy(&observed, static_cast<std::uint8_t*>(ptr) - 4, sizeof(observed));
    const std::uint32_t old_logical = logical_size_from_header(observed);
    if (old_logical != it->logical) return nullptr;
    if (size <= it->capacity) {
        it->logical = size;
        const std::uint32_t new_header = heap_header_size(size);
        std::memcpy(it->user - 4, &new_header, sizeof(new_header));
        return it->user;
    }
    void* fresh = alloc(size);
    if (fresh == nullptr) return nullptr;
    const std::uint32_t n = copy_length(old_logical, size);
    if (n != 0u) std::memcpy(fresh, ptr, n);
    free(ptr);
    return fresh;
}
std::uint32_t Heap::size_of(const void* ptr) const {
    if (ptr == nullptr) return 0u;
    auto it = std::find_if(blocks_.begin(), blocks_.end(),
                           [ptr](const Block& b) { return b.user == ptr; });
    if (it == blocks_.end()) return 0u;
    std::uint32_t observed = 0u;
    std::memcpy(&observed, static_cast<const std::uint8_t*>(ptr) - 4, sizeof(observed));
    return observed == heap_header_size(it->logical) ? it->logical : 0u;
}
bool Heap::owns(const void* ptr) const {
    if (ptr == nullptr) return false;
    return std::any_of(blocks_.begin(), blocks_.end(),
                       [ptr](const Block& b) { return b.user == ptr; });
}
std::size_t Heap::live_blocks() const { return blocks_.size(); }
std::uint32_t Heap::total_live_bytes() const {
    std::uint32_t sum = 0u;
    for (const Block& b : blocks_) {
        if (b.logical > std::numeric_limits<std::uint32_t>::max() - sum) return 0u;
        sum += b.logical;
    }
    return sum;
}
bool decode_hidden_iat(const std::uint8_t* image, std::size_t size, HiddenIat* out) {
    const std::uint8_t* p = at(image, size, kHiddenIatRva - 4u, 0x24u);
    if (p == nullptr || out == nullptr) return false;
    out->guard = read_u32(p);
    out->relocated_const = read_u32(p + 4u);
    std::array<std::uint32_t, 6> expected = {{
        kApiGetModuleHandleA, kApiLoadLibraryA, kApiGetProcAddress,
        kApiRtlAllocateHeap, kApiHeapFree, kApiExitProcess}};
    std::uint32_t matches = 0u;
    for (std::size_t i = 0u; i < 6u; ++i) {
        out->apis[i] = read_u32(p + 8u + i * 4u);
        if (out->apis[i] == expected[i]) ++matches;
    }
    return matches == 6u;
}
bool decode_peb_heap_stub(const std::uint8_t* image, std::size_t size) {
    const std::uint8_t* p = at(image, size, kPebHeapStubRva, 0x30u);
    if (p == nullptr) return false;
    if (!bytes_eq(p, kPebPattern, sizeof(kPebPattern))) return false;
    if (p[19] != 0x6A || p[20] != 0x00) return false;
    if (p[29] != 0x52) return false;
    return bytes_eq(p + 30u, kPebIatLoad, sizeof(kPebIatLoad));
}
bool decode_ntglobalflag_stub(const std::uint8_t* image, std::size_t size) {
    const std::uint8_t* p = at(image, size, kNtGlobalFlagRva, sizeof(kNtGlobalFlagPattern));
    return bytes_eq(p, kNtGlobalFlagPattern, sizeof(kNtGlobalFlagPattern));
}
bool decode_heap_call_sites(const std::uint8_t* image, std::size_t size) {
    const std::uint8_t* shadow = at(image, size, 0x1E4B9EFu, 6u);
    const std::uint8_t* heap_free = at(image, size, 0x1E4946Cu, 14u);
    const std::uint8_t* zero = at(image, size, 0x1E4E59Cu, sizeof(kZeroAllocPattern));
    const std::uint8_t* vaex = at(image, size, 0x1E4E5B6u, sizeof(kVirtualAllocExPattern));
    const std::uint8_t* header = at(image, size, 0x1E514C1u, sizeof(kReallocHeaderPattern));
    const std::uint8_t* align = at(image, size, 0x1E4BA43u, sizeof(kMallocAlignPattern));
    if (shadow == nullptr || heap_free == nullptr || zero == nullptr ||
        vaex == nullptr || header == nullptr || align == nullptr) return false;
    if (read_u32(shadow + 2u) != kHeapAllocShadowVa) return false;
    if (read_u32(heap_free + 4u) != kHeapHandleVa) return false;
    if (read_u32(heap_free + 10u) != kHeapFreeShadowVa) return false;
    if (!bytes_eq(zero, kZeroAllocPattern, sizeof(kZeroAllocPattern))) return false;
    if (!bytes_eq(vaex, kVirtualAllocExPattern, sizeof(kVirtualAllocExPattern))) return false;
    if (!bytes_eq(header, kReallocHeaderPattern, sizeof(kReallocHeaderPattern))) return false;
    if (!bytes_eq(align, kMallocAlignPattern, sizeof(kMallocAlignPattern))) return false;
    return true;
}
bool verify_image_bytes(const std::uint8_t* image, std::size_t size, Verification* out) {
    Verification local;
    bool all = true;
    for (std::size_t i = 0u; i < evidence_count(); ++i) {
        const EvidenceRecord& e = kEvidence[i];
        const std::uint8_t* p = at(image, size, e.rva, e.length);
        if (p != nullptr && std::memcmp(p, e.bytes, e.length) == 0) {
            ++local.evidence_checked;
        } else {
            all = false;
        }
    }
    HiddenIat iat;
    if (decode_hidden_iat(image, size, &iat)) {
        local.hidden_iat_matches = 6u;
    } else {
        all = false;
    }
    local.peb_stub_ok = decode_peb_heap_stub(image, size);
    local.nt_global_flag_stub_ok = decode_ntglobalflag_stub(image, size);
    local.heap_call_sites_ok = decode_heap_call_sites(image, size);
    if (!local.peb_stub_ok || !local.nt_global_flag_stub_ok || !local.heap_call_sites_ok)
        all = false;
    if (out != nullptr) *out = local;
    return all;
}
bool verify_fullmem_api_names(const std::uint8_t* mem, std::size_t size,
                              std::size_t* matched) {
    std::size_t count = 0u;
    for (std::size_t i = 0u; i < api_evidence_count(); ++i) {
        const ApiEvidence& e = kApiEvidence[i];
        const std::size_t n = std::strlen(e.bytes) + 1u;
        if (static_cast<std::uint64_t>(e.file_offset) + n > static_cast<std::uint64_t>(size))
            continue;
        if (std::memcmp(mem + e.file_offset, e.bytes, n) == 0) ++count;
    }
    if (matched != nullptr) *matched = count;
    return count == api_evidence_count();
}
RegionKind classify_region(std::uint32_t protect, std::uint32_t type) {
    if ((protect & kPageGuard) != 0u) return RegionKind::guard_page;
    if ((protect & 0x0Fu) == kPageWriteCopy) return RegionKind::write_copy;
    if (protect == kPageExecuteReadWrite) return RegionKind::execute_read_write;
    if (protect == kPageExecuteRead) return RegionKind::execute_read;
    (void)type;
    return RegionKind::other;
}
bool is_guard(const GuardRegion& region) {
    return region.protect == kPageGuardRw && region.type == kMemPrivate &&
           !region.full_read && region.size >= 0x1000u;
}
bool is_write_copy(const GuardRegion& region) {
    return classify_region(region.protect, region.type) == RegionKind::write_copy;
}
bool is_execute_read_write(const GuardRegion& region) {
    return classify_region(region.protect, region.type) == RegionKind::execute_read_write;
}
std::uint64_t guard_total(const GuardRegion* regions, std::size_t count) {
    if (regions == nullptr) return 0u;
    std::uint64_t sum = 0u;
    for (std::size_t i = 0u; i < count; ++i) sum += regions[i].size;
    return sum;
}
std::uint32_t guard_size_mask() { return 0x3000u; }
const std::uint32_t* observer_guard_rvas() { return kObserverGuardRvas; }
std::size_t observer_guard_count() {
    return sizeof(kObserverGuardRvas) / sizeof(kObserverGuardRvas[0]);
}
const char* heap_flag_name(std::uint32_t bit) {
    switch (bit) {
        case kHeapNoSerialize:        return "HEAP_NO_SERIALIZE";
        case kHeapGrowable:           return "HEAP_GROWABLE";
        case kHeapGenerateExceptions: return "HEAP_GENERATE_EXCEPTIONS";
        case kHeapZeroMemory:         return "HEAP_ZERO_MEMORY";
        case kHeapReallocInPlace:     return "HEAP_REALLOC_IN_PLACE_ONLY";
        default:                      return "unknown";
    }
}
const char* region_kind_name(RegionKind kind) {
    switch (kind) {
        case RegionKind::guard_page:          return "PAGE_GUARD";
        case RegionKind::write_copy:          return "PAGE_WRITECOPY";
        case RegionKind::execute_read_write:  return "PAGE_EXECUTE_READWRITE";
        case RegionKind::execute_read:        return "PAGE_EXECUTE_READ";
        case RegionKind::other:               return "other";
        default:                              return "unknown";
    }
}
}
}
