#ifndef R014_VM_CONTEXT_HPP_INCLUDED
#define R014_VM_CONTEXT_HPP_INCLUDED
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
namespace devirt {
namespace vmctx {
struct VmConst {
    static constexpr std::uint32_t kCtxBias       = 0x5A1E4780u;
    static constexpr std::uint32_t kFoldA         = 0x07E4DB66u;
    static constexpr std::uint32_t kFoldB         = 0x52396C1Eu;
    static constexpr std::uint32_t kFoldSum       = kFoldA + kFoldB;
    static constexpr std::uint32_t kTableDisp     = 0x0000001Fu;
    static constexpr std::uint32_t kCtxMagic      = 0xBDB14F3Eu;
    static constexpr std::uint32_t kRekeyBias     = 0x67F0BCDBu;
    static constexpr std::uint32_t kKeySbb        = 0x1DA3D11Au;
    static constexpr std::uint32_t kEaxAdd1       = 0x1D20CAB5u;
    static constexpr std::uint32_t kEspBias       = 0x51265F8Du;
    static constexpr std::uint32_t kEaxSub        = 0x79993BA5u;
    static constexpr std::uint32_t kEaxMul9       = 0x3D862D37u;
    static constexpr std::uint32_t kGuiAddend     = 0x00014A7Eu;
    static constexpr std::uint32_t kGuiDispatchRva = 0x044B7A77u;
    static constexpr std::uint32_t kGuiStubRva     = 0x044B7A83u;
    static constexpr std::uint32_t kGuiLookupRva   = 0x044EF065u;
    static constexpr std::uint32_t kGuiReadRva     = 0x044EF074u;
    static constexpr std::uint32_t kGuiRekeyRva    = 0x044EF089u;
    static constexpr std::uint32_t kGuiMirrorRva   = 0x02021D36u;
    static constexpr std::uint32_t kConDispatchRva = 0x0435FEEDu;
    static constexpr std::uint32_t kConIretdRva    = 0x044B576Eu;
    static constexpr std::uint32_t kVmBandLo       = 0x044A0000u;
    static constexpr std::uint32_t kVmBandHi       = 0x044F8000u;
    static constexpr std::size_t kCtxRawSpanBytes  = 13u;
    static constexpr std::size_t kCtxBytes         = 12u;
    static constexpr std::size_t kCtxFootprint     = 32u;
    static constexpr std::size_t kStreamBytes      = 259u;
    static constexpr std::size_t kSelectorSlots    = 256u;
};
struct NativeContextLayout {
    static constexpr std::size_t kSize = 716u;
    static constexpr std::size_t ContextFlags = 0x000u;
    static constexpr std::size_t Dr0          = 0x004u;
    static constexpr std::size_t Dr1          = 0x008u;
    static constexpr std::size_t Dr2          = 0x00Cu;
    static constexpr std::size_t Dr3          = 0x010u;
    static constexpr std::size_t Dr6          = 0x014u;
    static constexpr std::size_t Dr7          = 0x018u;
    static constexpr std::size_t FloatSave    = 0x01Cu;
    static constexpr std::size_t SegGs        = 0x08Cu;
    static constexpr std::size_t SegFs        = 0x090u;
    static constexpr std::size_t SegEs        = 0x094u;
    static constexpr std::size_t SegDs        = 0x098u;
    static constexpr std::size_t Edi          = 0x09Cu;
    static constexpr std::size_t Esi          = 0x0A0u;
    static constexpr std::size_t Ebx          = 0x0A4u;
    static constexpr std::size_t Edx          = 0x0A8u;
    static constexpr std::size_t Ecx          = 0x0ACu;
    static constexpr std::size_t Eax          = 0x0B0u;
    static constexpr std::size_t Ebp          = 0x0B4u;
    static constexpr std::size_t Eip          = 0x0B8u;
    static constexpr std::size_t SegCs        = 0x0BCu;
    static constexpr std::size_t EFlags       = 0x0C0u;
    static constexpr std::size_t Esp          = 0x0C4u;
    static constexpr std::size_t SegSs        = 0x0C8u;
    static constexpr std::size_t Extended     = 0x0CCu;
    static bool u32(const std::uint8_t* raw, std::size_t size,
                    std::size_t off, std::uint32_t& out) noexcept {
        if (raw == nullptr || off > size || size - off < 4u) return false;
        out = static_cast<std::uint32_t>(raw[off]) |
              (static_cast<std::uint32_t>(raw[off + 1u]) << 8u) |
              (static_cast<std::uint32_t>(raw[off + 2u]) << 16u) |
              (static_cast<std::uint32_t>(raw[off + 3u]) << 24u);
        return true;
    }
};
enum class TupleSlot : std::size_t {
    Ebp = 0u, Eax = 1u, Ebx = 2u, Ecx = 3u, Edx = 4u,
    Esi = 5u, Edi = 6u, Esp = 7u, EFlags = 8u,
    EspMem0 = 9u, EspMem4 = 10u,
    EdiMem0 = 11u, EdiMem4 = 12u, EdiMem8 = 13u, EdiMemC = 14u,
};
inline constexpr std::size_t kTupleSlots = 15u;
enum class VmStatus : std::uint32_t {
    Ok                 = 0u,
    UnmappedRead       = 1u,
    InvalidRead        = 2u,
    InvalidWrite       = 3u,
    StackOverflow      = 4u,
    StackUnderflow     = 5u,
    BadRegisterIndex   = 6u,
    PageLimitReached   = 7u,
    CaptureParseError  = 8u,
    CaptureFileMissing = 9u,
    CaptureShortRead   = 10u,
    GuardPageInvalid   = 11u,
    SelectorInvalid    = 12u,
    KeyStateInvalid    = 13u,
    LayoutInvalid      = 14u,
};
inline const char* status_name(VmStatus s) noexcept {
    switch (s) {
        case VmStatus::Ok:                 return "ok";
        case VmStatus::UnmappedRead:       return "unmapped-read";
        case VmStatus::InvalidRead:        return "invalid-read";
        case VmStatus::InvalidWrite:       return "invalid-write";
        case VmStatus::StackOverflow:      return "stack-overflow";
        case VmStatus::StackUnderflow:     return "stack-underflow";
        case VmStatus::BadRegisterIndex:   return "bad-register-index";
        case VmStatus::PageLimitReached:   return "page-limit-reached";
        case VmStatus::CaptureParseError:  return "capture-parse-error";
        case VmStatus::CaptureFileMissing: return "capture-file-missing";
        case VmStatus::CaptureShortRead:   return "capture-short-read";
        case VmStatus::GuardPageInvalid:   return "guard-page-invalid";
        case VmStatus::SelectorInvalid:    return "selector-invalid";
        case VmStatus::KeyStateInvalid:    return "key-state-invalid";
        case VmStatus::LayoutInvalid:      return "layout-invalid";
    }
    return "unknown";
}
class VmMemory {
public:
    static constexpr std::uint32_t kPageShift = 12u;
    static constexpr std::uint32_t kPageSize  = 1u << kPageShift;
    static constexpr std::size_t   kMaxPages  = 1u << 20u;
    using Page = std::array<std::uint8_t, kPageSize>;
    std::size_t page_count() const noexcept { return pages_.size(); }
    bool empty() const noexcept { return pages_.empty(); }
    bool is_mapped(std::uint32_t addr) const noexcept {
        return pages_.find(addr >> kPageShift) != pages_.end();
    }
    void clear() noexcept { pages_.clear(); }
    bool map(std::uint32_t base, const std::uint8_t* data, std::size_t len) {
        if (len == 0u) return true;
        if (data == nullptr) return false;
        if (!range_ok(base, len)) return false;
        std::size_t needed = 0u;
        std::uint32_t last_page = 0xffffffffu;
        for (std::size_t i = 0u; i < len; ++i) {
            const std::uint32_t p = page_of(static_cast<std::uint32_t>(
                static_cast<std::uint64_t>(base) + static_cast<std::uint64_t>(i)));
            if (p != last_page) {
                last_page = p;
                if (pages_.find(p) == pages_.end()) ++needed;
            }
        }
        if (pages_.size() + needed > kMaxPages) return false;
        for (std::size_t i = 0u; i < len; ++i) {
            const std::uint64_t a = static_cast<std::uint64_t>(base) +
                                    static_cast<std::uint64_t>(i);
            const std::uint32_t p = page_of(static_cast<std::uint32_t>(a));
            const std::uint32_t o = offset_of(static_cast<std::uint32_t>(a));
            pages_[p][o] = data[i];
        }
        return true;
    }
    bool read(std::uint32_t addr, void* dst, std::size_t len) const {
        if (len == 0u) return true;
        if (dst == nullptr) return false;
        if (!range_ok(addr, len)) return false;
        auto* out = static_cast<std::uint8_t*>(dst);
        for (std::size_t i = 0u; i < len; ++i) {
            const std::uint64_t a = static_cast<std::uint64_t>(addr) +
                                    static_cast<std::uint64_t>(i);
            const auto it = pages_.find(page_of(static_cast<std::uint32_t>(a)));
            if (it == pages_.end()) return false;
            out[i] = it->second[offset_of(static_cast<std::uint32_t>(a))];
        }
        return true;
    }
    bool write(std::uint32_t addr, const void* src, std::size_t len) {
        if (len == 0u) return true;
        if (src == nullptr) return false;
        if (!range_ok(addr, len)) return false;
        std::size_t needed = 0u;
        std::uint32_t last_page = 0xffffffffu;
        for (std::size_t i = 0u; i < len; ++i) {
            const std::uint32_t p = page_of(static_cast<std::uint32_t>(
                static_cast<std::uint64_t>(addr) + static_cast<std::uint64_t>(i)));
            if (p != last_page) {
                last_page = p;
                if (pages_.find(p) == pages_.end()) ++needed;
            }
        }
        if (pages_.size() + needed > kMaxPages) return false;
        const auto* in = static_cast<const std::uint8_t*>(src);
        for (std::size_t i = 0u; i < len; ++i) {
            const std::uint64_t a = static_cast<std::uint64_t>(addr) +
                                    static_cast<std::uint64_t>(i);
            const std::uint32_t p = page_of(static_cast<std::uint32_t>(a));
            const std::uint32_t o = offset_of(static_cast<std::uint32_t>(a));
            pages_[p][o] = in[i];
        }
        return true;
    }
    static constexpr std::uint32_t page_of(std::uint32_t addr) noexcept {
        return addr >> kPageShift;
    }
    static constexpr std::uint32_t offset_of(std::uint32_t addr) noexcept {
        return addr & (kPageSize - 1u);
    }
private:
    static bool range_ok(std::uint32_t base, std::size_t len) noexcept {
        const std::uint64_t end = static_cast<std::uint64_t>(base) +
                                  static_cast<std::uint64_t>(len);
        return end <= 0x100000000ull;
    }
    std::unordered_map<std::uint32_t, Page> pages_;
};
class DataStack {
public:
    static constexpr std::size_t kMaxDepth = 4096u;
    DataStack(std::uint32_t base_address = 0u) noexcept : base_(base_address) {}
    bool push(std::uint32_t value) {
        if (cells_.size() >= kMaxDepth) return false;
        cells_.push_back(value);
        return true;
    }
    bool pop(std::uint32_t& out) {
        if (cells_.empty()) return false;
        out = cells_.back();
        cells_.pop_back();
        return true;
    }
    std::uint32_t top() const noexcept {
        return cells_.empty() ? 0u : cells_.back();
    }
    std::uint32_t at(std::size_t from_top) const {
        return from_top < cells_.size()
             ? cells_[cells_.size() - 1u - from_top] : 0u;
    }
    std::size_t depth() const noexcept { return cells_.size(); }
    bool empty() const noexcept { return cells_.empty(); }
    void clear() noexcept { cells_.clear(); }
    std::uint32_t base() const noexcept { return base_; }
    void set_base(std::uint32_t b) noexcept { base_ = b; }
    std::uint32_t top_address() const noexcept {
        return base_ - static_cast<std::uint32_t>(cells_.size() * 4u);
    }
    const std::vector<std::uint32_t>& cells() const noexcept { return cells_; }
private:
    std::uint32_t base_;
    std::vector<std::uint32_t> cells_;
};
enum class Gpr : std::size_t {
    Eax = 0u, Ebx = 1u, Ecx = 2u, Edx = 3u,
    Esi = 4u, Edi = 5u, Ebp = 6u, Esp = 7u,
};
inline constexpr std::size_t kGprCount = 8u;
enum class Flag : std::uint32_t {
    CF = 1u << 0u, PF = 1u << 2u, AF = 1u << 4u, ZF = 1u << 6u,
    SF = 1u << 7u, TF = 1u << 8u, IF = 1u << 9u, DF = 1u << 10u,
    OF = 1u << 11u,
};
inline constexpr std::size_t kVirtRegCount = 16u;
inline constexpr std::size_t kXmmCount     = 8u;
inline constexpr std::size_t kXmmBytes     = 16u;
inline constexpr std::size_t kWindowBytes  = 12u;
struct FullVmContext {
    std::uint32_t eax{0u}, ebx{0u}, ecx{0u}, edx{0u};
    std::uint32_t esi{0u}, edi{0u}, ebp{0u}, esp{0u};
    std::uint32_t eip{0u}, eflags{0u};
    std::uint16_t cs{0u}, ss{0u}, ds{0u}, es{0u}, fs{0u}, gs{0u};
    std::uint32_t dr0{0u}, dr1{0u}, dr2{0u}, dr3{0u};
    std::uint32_t dr6{0u}, dr7{0u};
    std::uint32_t hit_va{0u};
    std::uint32_t exception_code{0u};
    std::uint32_t context_flags{0u};
    std::uint32_t capture_index{0u};
    std::uint32_t vm_eip{0u};
    std::uint32_t vm_eflags{0u};
    std::uint32_t vm_esp{0u};
    std::uint32_t vm_ebp{0u};
    std::array<std::uint32_t, kVirtRegCount> vregs{};
    std::uint32_t vreg_base{0u};
    std::array<std::array<std::uint8_t, kXmmBytes>, kXmmCount> xmm{};
    std::array<std::uint8_t, kWindowBytes> vm_context_window{};
    std::uint32_t vm_context_window_address{0u};
    VmMemory memory;
    DataStack stack;
    mutable VmStatus last_error{VmStatus::Ok};
    std::uint32_t sentinel_windows{0u};
    std::uint32_t crosscheck_mismatches{0u};
    std::uint32_t warnings{0u};
    std::uint32_t gpr(Gpr r) const {
        switch (r) {
            case Gpr::Eax: return eax; case Gpr::Ebx: return ebx;
            case Gpr::Ecx: return ecx; case Gpr::Edx: return edx;
            case Gpr::Esi: return esi; case Gpr::Edi: return edi;
            case Gpr::Ebp: return ebp; case Gpr::Esp: return esp;
        }
        return 0u;
    }
    void set_gpr(Gpr r, std::uint32_t v) {
        switch (r) {
            case Gpr::Eax: eax = v; break; case Gpr::Ebx: ebx = v; break;
            case Gpr::Ecx: ecx = v; break; case Gpr::Edx: edx = v; break;
            case Gpr::Esi: esi = v; break; case Gpr::Edi: edi = v; break;
            case Gpr::Ebp: ebp = v; break; case Gpr::Esp: esp = v; break;
        }
    }
    bool flag(Flag f) const noexcept {
        return (eflags & static_cast<std::uint32_t>(f)) != 0u;
    }
    void set_flag(Flag f, bool on) noexcept {
        const auto mask = static_cast<std::uint32_t>(f);
        if (on) eflags |= mask; else eflags &= ~mask;
        vm_eflags = eflags;
    }
    bool vm_flag(Flag f) const noexcept {
        return (vm_eflags & static_cast<std::uint32_t>(f)) != 0u;
    }
    void set_vm_flag(Flag f, bool on) noexcept {
        const auto mask = static_cast<std::uint32_t>(f);
        if (on) vm_eflags |= mask; else vm_eflags &= ~mask;
    }
    bool valid_vreg(std::size_t i) const noexcept { return i < kVirtRegCount; }
    std::uint32_t read_vreg(std::size_t i) const {
        if (!valid_vreg(i)) { last_error = VmStatus::BadRegisterIndex; return 0u; }
        last_error = VmStatus::Ok;
        return vregs[i];
    }
    bool write_vreg(std::size_t i, std::uint32_t value) {
        if (!valid_vreg(i)) { last_error = VmStatus::BadRegisterIndex; return false; }
        vregs[i] = value;
        if (!memory.write(vreg_address(i), &value, sizeof(value))) {
            last_error = VmStatus::InvalidWrite;
            return false;
        }
        last_error = VmStatus::Ok;
        return true;
    }
    std::uint32_t vreg_address(std::size_t i) const noexcept {
        return vreg_base + static_cast<std::uint32_t>(i * 4u);
    }
    bool valid_xmm(std::size_t i) const noexcept { return i < kXmmCount; }
    std::uint8_t read_xmm8(std::size_t reg, std::size_t byte) const {
        if (!valid_xmm(reg) || byte >= kXmmBytes) {
            last_error = VmStatus::BadRegisterIndex; return 0u;
        }
        last_error = VmStatus::Ok;
        return xmm[reg][byte];
    }
    std::uint32_t read_xmm32(std::size_t reg, std::size_t lane) const {
        if (!valid_xmm(reg) || lane >= 4u) {
            last_error = VmStatus::BadRegisterIndex; return 0u;
        }
        last_error = VmStatus::Ok;
        const auto& b = xmm[reg];
        const std::size_t o = lane * 4u;
        return static_cast<std::uint32_t>(b[o]) |
               (static_cast<std::uint32_t>(b[o + 1u]) << 8u) |
               (static_cast<std::uint32_t>(b[o + 2u]) << 16u) |
               (static_cast<std::uint32_t>(b[o + 3u]) << 24u);
    }
    bool write_xmm8(std::size_t reg, std::size_t byte, std::uint8_t value) {
        if (!valid_xmm(reg) || byte >= kXmmBytes) {
            last_error = VmStatus::BadRegisterIndex; return false;
        }
        xmm[reg][byte] = value; last_error = VmStatus::Ok; return true;
    }
    bool write_xmm32(std::size_t reg, std::size_t lane, std::uint32_t value) {
        if (!valid_xmm(reg) || lane >= 4u) {
            last_error = VmStatus::BadRegisterIndex; return false;
        }
        auto& b = xmm[reg];
        const std::size_t o = lane * 4u;
        for (std::size_t k = 0u; k < 4u; ++k)
            b[o + k] = static_cast<std::uint8_t>(value >> (8u * k));
        last_error = VmStatus::Ok; return true;
    }
    bool read_bytes(std::uint32_t addr, void* dst, std::size_t len) const {
        const bool ok = memory.read(addr, dst, len);
        last_error = ok ? VmStatus::Ok : VmStatus::UnmappedRead;
        return ok;
    }
    bool write_bytes(std::uint32_t addr, const void* src, std::size_t len) {
        const bool ok = memory.write(addr, src, len);
        last_error = ok ? VmStatus::Ok : VmStatus::InvalidWrite;
        return ok;
    }
    std::uint8_t read_u8(std::uint32_t addr) const {
        std::uint8_t b = 0u;
        if (!read_bytes(addr, &b, sizeof(b))) return 0u;
        return b;
    }
    std::uint16_t read_u16(std::uint32_t addr) const {
        std::uint8_t b[2]{};
        if (!read_bytes(addr, b, sizeof(b))) return 0u;
        return static_cast<std::uint16_t>(static_cast<std::uint16_t>(b[0]) |
               (static_cast<std::uint16_t>(b[1]) << 8u));
    }
    std::uint32_t read_u32(std::uint32_t addr) const {
        std::uint8_t b[4]{};
        if (!read_bytes(addr, b, sizeof(b))) return 0u;
        return static_cast<std::uint32_t>(b[0]) |
               (static_cast<std::uint32_t>(b[1]) << 8u) |
               (static_cast<std::uint32_t>(b[2]) << 16u) |
               (static_cast<std::uint32_t>(b[3]) << 24u);
    }
    bool write_u8(std::uint32_t addr, std::uint8_t v) {
        return write_bytes(addr, &v, sizeof(v));
    }
    bool write_u16(std::uint32_t addr, std::uint16_t v) {
        std::uint8_t b[2]{static_cast<std::uint8_t>(v),
                          static_cast<std::uint8_t>(v >> 8u)};
        return write_bytes(addr, b, sizeof(b));
    }
    bool write_u32(std::uint32_t addr, std::uint32_t v) {
        std::uint8_t b[4]{static_cast<std::uint8_t>(v),
                          static_cast<std::uint8_t>(v >> 8u),
                          static_cast<std::uint8_t>(v >> 16u),
                          static_cast<std::uint8_t>(v >> 24u)};
        return write_bytes(addr, b, sizeof(b));
    }
    bool vm_push(std::uint32_t value) {
        if (!stack.push(value)) { last_error = VmStatus::StackOverflow; return false; }
        const std::uint32_t addr = stack.top_address();
        if (!memory.write(addr, &value, sizeof(value))) {
            last_error = VmStatus::InvalidWrite; return false;
        }
        vm_esp = addr; esp = addr; last_error = VmStatus::Ok; return true;
    }
    bool vm_pop(std::uint32_t& out) {
        if (!stack.pop(out)) { last_error = VmStatus::StackUnderflow; return false; }
        vm_esp = stack.top_address(); esp = vm_esp;
        last_error = VmStatus::Ok; return true;
    }
    void clear_error() noexcept { last_error = VmStatus::Ok; }
    const char* error_name() const noexcept { return status_name(last_error); }
};
struct LegacyX86Context {
    std::uint32_t eax{0u}, ebx{0u}, ecx{0u}, edx{0u};
    std::uint32_t esi{0u}, edi{0u}, ebp{0u}, esp{0u};
};
template <class Legacy>
FullVmContext to_full(const Legacy& legacy) {
    FullVmContext out;
    out.eax = legacy.eax; out.ebx = legacy.ebx;
    out.ecx = legacy.ecx; out.edx = legacy.edx;
    out.esi = legacy.esi; out.edi = legacy.edi;
    out.ebp = legacy.ebp; out.esp = legacy.esp;
    out.vm_esp = legacy.esp; out.vm_ebp = legacy.ebp;
    return out;
}
template <class Legacy>
Legacy from_full(const FullVmContext& ctx) {
    Legacy out{};
    out.eax = ctx.eax; out.ebx = ctx.ebx; out.ecx = ctx.ecx; out.edx = ctx.edx;
    out.esi = ctx.esi; out.edi = ctx.edi; out.ebp = ctx.ebp; out.esp = ctx.esp;
    return out;
}
template <class Legacy>
void from_full(const FullVmContext& ctx, Legacy& out) { out = from_full<Legacy>(ctx); }
struct GuardPage {
    std::uint32_t base_va{0u};
    std::uint32_t size{0u};
    std::uint32_t protect{0u};
    std::uint32_t type{0u};
    bool          full_read{false};
    bool          bytes_captured{false};
    std::array<std::uint8_t, 4> sha_prefix{};
};
struct GuardPageSet {
    static constexpr std::size_t  kCount = 8u;
    static constexpr std::uint32_t kProtect = 0x104u;
    static constexpr std::uint32_t kType    = 0x20000u;
    static constexpr std::uint32_t kPageSizeSmall = 0x2000u;
    static constexpr std::uint32_t kPageSizeLarge = 0x3000u;
    static constexpr std::uint32_t kTotalBytes =
        4u * kPageSizeLarge + 4u * kPageSizeSmall;
    std::array<GuardPage, kCount> pages{};
    std::uint32_t capture_index{0u};
    bool valid() const noexcept {
        std::uint32_t small = 0u, large = 0u, total = 0u;
        for (const GuardPage& p : pages) {
            if ((p.base_va & 0xFFFu) != 0u) return false;
            if (p.protect != kProtect || p.type != kType) return false;
            if (p.size == kPageSizeSmall) ++small;
            else if (p.size == kPageSizeLarge) ++large;
            else return false;
            total += p.size;
        }
        return small == 4u && large == 4u && total == kTotalBytes;
    }
    std::size_t readable_count() const noexcept {
        std::size_t n = 0u;
        for (const GuardPage& p : pages) if (p.bytes_captured) ++n;
        return n;
    }
};
enum class CaptureKind : std::uint8_t {
    W1aVeh = 0u,
    W1cPrimary = 1u,
    W1cWide = 2u,
    VmHit = 3u,
    GuiHit = 4u,
    Fm06Gui = 5u,
    Fm06Con = 6u,
};
inline GuardPageSet known_guard_set(CaptureKind kind) noexcept {
    GuardPageSet set;
    const std::uint32_t* bases = nullptr;
    static const std::uint32_t vmhit[8] = {
        0x04B75000u, 0x04EFB000u, 0x05145000u, 0x0545D000u,
        0x05495000u, 0x0559D000u, 0x055D5000u, 0x056DD000u};
    static const std::uint32_t guihit[8] = {
        0x05995000u, 0x05CFB000u, 0x06045000u, 0x0626C000u,
        0x062A5000u, 0x063AC000u, 0x063E5000u, 0x064EC000u};
    static const std::uint32_t fm06gui[8] = {
        0x063E5000u, 0x066FB000u, 0x069B5000u, 0x069F5000u,
        0x06CDC000u, 0x06DDB000u, 0x06E15000u, 0x06F1C000u};
    static const std::uint32_t fm06con[8] = {
        0x05635000u, 0x0573B000u, 0x05BD5000u, 0x05CDD000u,
        0x05D15000u, 0x05E1C000u, 0x05E55000u, 0x05F5C000u};
    switch (kind) {
        case CaptureKind::VmHit:   bases = vmhit;   break;
        case CaptureKind::GuiHit:  bases = guihit;  break;
        case CaptureKind::Fm06Gui: bases = fm06gui; break;
        case CaptureKind::Fm06Con: bases = fm06con; break;
        default: return set;
    }
    for (std::size_t i = 0u; i < 8u; ++i) {
        set.pages[i].base_va = bases[i];
        set.pages[i].size = (i % 2u == 0u) ? GuardPageSet::kPageSizeLarge
                                            : GuardPageSet::kPageSizeSmall;
        set.pages[i].protect = GuardPageSet::kProtect;
        set.pages[i].type = GuardPageSet::kType;
        set.pages[i].full_read = false;
    }
    return set;
}
enum class CtxField : std::size_t {
    Magic          = 0x0u,
    NegWord        = 0x3u,
    XorByte        = 0x4u,
    StagedDword    = 0x5u,
    XaddByte       = 0x7u,
    NextSelector   = 0x8u,
    Selector       = 0x9u,
    SlotA          = 0xAu,
    EndDword       = 0xCu,
};
struct ContextWindowLayout {
    static constexpr std::uint32_t kBias = VmConst::kCtxBias;
    static constexpr std::uint32_t context_address(std::uint32_t esp,
                                                    std::uint32_t esi) noexcept {
        return esp + esi - kBias;
    }
    static constexpr std::uint32_t disp32(std::size_t offset) noexcept {
        return 0xA5E1B880u + static_cast<std::uint32_t>(offset);
    }
    static constexpr std::uint8_t drifted_offset(std::size_t offset) noexcept {
        if (offset == static_cast<std::size_t>(CtxField::Selector)) return 0x0Bu;
        if (offset == static_cast<std::size_t>(CtxField::StagedDword)) return 0x07u;
        return static_cast<std::uint8_t>(offset);
    }
    static constexpr bool valid_offset(std::size_t offset) noexcept {
        return offset < VmConst::kCtxFootprint;
    }
};
inline const std::uint8_t kCapturedCtxWindow[VmConst::kCtxFootprint] = {
    0x00, 0x00, 0x13, 0x00, 0x41, 0x00, 0x00, 0x00,
    0x64, 0x07, 0x00, 0x00, 0xe0, 0xec, 0xef, 0x04,
    0x02, 0x02, 0x00, 0x00, 0x5a, 0x77, 0x4f, 0x70,
    0x01, 0xe4, 0x09, 0x07, 0x64, 0x07, 0x00, 0x00,
};
struct SelectorWindow {
    std::array<std::uint8_t, VmConst::kCtxFootprint> bytes{};
    std::uint32_t address{0u};
    bool          captured{false};
    std::uint32_t u32(std::size_t off) const noexcept {
        if (!ContextWindowLayout::valid_offset(off) || off + 4u > bytes.size())
            return 0u;
        return static_cast<std::uint32_t>(bytes[off]) |
               (static_cast<std::uint32_t>(bytes[off + 1u]) << 8u) |
               (static_cast<std::uint32_t>(bytes[off + 2u]) << 16u) |
               (static_cast<std::uint32_t>(bytes[off + 3u]) << 24u);
    }
    std::uint16_t u16(std::size_t off) const noexcept {
        if (!ContextWindowLayout::valid_offset(off) || off + 2u > bytes.size())
            return 0u;
        return static_cast<std::uint16_t>(
            static_cast<std::uint16_t>(bytes[off]) |
            (static_cast<std::uint16_t>(bytes[off + 1u]) << 8u));
    }
    std::uint8_t u8(std::size_t off) const noexcept {
        return ContextWindowLayout::valid_offset(off) ? bytes[off] : 0u;
    }
    std::uint32_t magic() const noexcept {
        return u32(static_cast<std::size_t>(CtxField::Magic));
    }
    std::uint32_t staged_word() const noexcept {
        return u32(static_cast<std::size_t>(CtxField::StagedDword));
    }
    std::uint32_t raw_next() const noexcept {
        return u32(static_cast<std::size_t>(CtxField::NextSelector));
    }
    std::uint8_t selector() const noexcept {
        return u8(static_cast<std::size_t>(CtxField::Selector));
    }
    std::uint8_t selector_drifted() const noexcept {
        return u8(ContextWindowLayout::drifted_offset(
            static_cast<std::size_t>(CtxField::Selector)));
    }
    std::uint32_t selector_index() const noexcept {
        return static_cast<std::uint32_t>(selector()) - 1u;
    }
    std::uint32_t next_selector() const noexcept {
        return (0u - raw_next()) & 0xFFu;
    }
    std::uint32_t end_dword() const noexcept {
        return u32(static_cast<std::size_t>(CtxField::EndDword));
    }
    bool valid() const noexcept {
        return captured && address != 0u &&
               (selector() != 0u || raw_next() != 0u);
    }
};
struct KeyState {
    std::uint32_t esi0{0u};
    std::uint32_t edi0{0u};
    std::uint32_t edi_after_lea{0u};
    std::uint32_t ebx0{0u};
    std::uint32_t ebx_live{0u};
    std::uint32_t handler_base{0u};
    std::uint32_t table_dword{0u};
    std::uint32_t key_after_lea{0u};
    std::uint32_t key_after_sbb{0u};
    std::uint32_t key_final{0u};
    std::uint32_t selector_update{0u};
    std::uint32_t esi_final{0u};
    bool          cf_after_neg{false};
    bool          of_in{false};
    static constexpr std::uint32_t edi_after_fold(std::uint32_t edi0,
                                                   std::uint32_t esi) noexcept {
        return edi0 + esi - VmConst::kFoldSum;
    }
    static constexpr std::uint32_t selector_dword_address(std::uint32_t edi_table,
                                                           std::uint8_t s) noexcept {
        return edi_table + static_cast<std::uint32_t>(s) - 1u - VmConst::kTableDisp;
    }
    static constexpr std::uint32_t mix(std::uint32_t ebp) noexcept {
        return ebp * 9u + VmConst::kEaxMul9;
    }
    static constexpr std::uint32_t rekey(std::uint32_t ecx,
                                         std::uint32_t edx) noexcept {
        return ecx + 2u * edx - VmConst::kRekeyBias;
    }
    bool valid() const noexcept {
        return esi0 == VmConst::kCtxBias &&
               edi_after_lea == edi_after_fold(edi0, esi0);
    }
};
struct WindowSpec {
    const char* prefix;
    std::uint32_t size;
    std::int64_t  base_from;
    std::uint8_t  reg;
};
struct CaptureLayout {
    static constexpr std::size_t kW1aBlockTextLines = 22u;
    static constexpr std::size_t kW1aBlocks = 229u;
    static constexpr std::size_t kW1aLoaded = 229u;
    static constexpr std::size_t kW1aPages = 952u;
    static constexpr std::size_t kW1aWarnings = 63u;
    static constexpr std::size_t kW1aSentinelZero = 55u;
    static constexpr std::size_t kW1aSentinelFf = 8u;
    static constexpr std::size_t kW1aCrosscheckMismatches = 0u;
    static constexpr std::size_t kW1cPrimaryRows = 4096u;
    static constexpr std::size_t kW1cPrimaryHandlers = 40u;
    static constexpr std::size_t kW1cPrimaryHits = 6079u;
    static constexpr std::size_t kW1cWideRows = 493u;
    static constexpr std::size_t kW1cWideHandlers = 60u;
    static constexpr std::size_t kW1cWideVisits = 35765u;
    static constexpr std::uint32_t kW1aEdiWindow = 1024u;
    static constexpr std::uint32_t kW1aEspWindow = 1024u;
    static constexpr std::uint32_t kW1aEdiPrefix = 259u;
    static constexpr std::uint32_t kW1aEdiBack = 32u;
    static constexpr std::uint32_t kW1aVmctx = 12u;
    static constexpr std::uint32_t kW1cContextBin = 716u;
    static constexpr std::uint32_t kW1cEdi400 = 1024u;
    static constexpr std::uint32_t kW1cEsp400 = 1024u;
    static constexpr std::uint32_t kW1cEbp400 = 1024u;
    static constexpr std::uint32_t kW1cWin259 = 259u;
    static constexpr std::uint32_t kW1cVmctx12 = 12u;
    static constexpr std::uint32_t kW1cImg64k = 69632u;
    static constexpr std::uint32_t w1a_window_base(std::uint32_t reg_value,
                                                    std::size_t spec_index) noexcept {
        switch (spec_index) {
            case 0u: return reg_value;
            case 1u: return reg_value - kW1aEdiBack;
            case 2u: return 0u;
            case 3u: return reg_value - 6u;
            default: return 0u;
        }
    }
};
struct RuntimeState311 {
    std::array<std::uint8_t, NativeContextLayout::kSize> native_raw{};
    bool native_raw_valid{false};
    GuardPageSet guards;
    SelectorWindow selector;
    KeyState keys;
    CaptureKind kind{CaptureKind::W1aVeh};
    std::uint32_t image_base{0u};
    std::uint32_t dispatch_rva{0u};
    std::uint32_t handler_target_rva{0u};
    std::uint64_t calling_context_hash{0u};
    std::uint32_t tid{0u};
    std::array<std::uint32_t, kTupleSlots> tuple{};
    std::size_t   tuple_count{0u};
    std::uint32_t validation_checks{0u};
    std::uint32_t validation_failures{0u};
};
struct VmContext311 {
    FullVmContext    core;
    RuntimeState311  runtime;
    std::uint32_t gpr(Gpr r) const { return core.gpr(r); }
    void set_gpr(Gpr r, std::uint32_t v) { core.set_gpr(r, v); }
    std::uint32_t read_u32(std::uint32_t a) const { return core.read_u32(a); }
    bool write_u32(std::uint32_t a, std::uint32_t v) { return core.write_u32(a, v); }
    VmStatus last_error() const noexcept { return core.last_error; }
};
static_assert(sizeof(std::uint32_t) == 4u, "x86-32 guest words");
static_assert(sizeof(std::uint16_t) == 2u, "x86-32 segments");
static_assert(offsetof(RuntimeState311, native_raw) == 0u, "raw CONTEXT at 0");
static_assert(offsetof(RuntimeState311, native_raw_valid) == 716u, "raw CONTEXT flag");
static_assert(offsetof(RuntimeState311, guards) == 720u, "guard set offset stable");
static_assert(offsetof(RuntimeState311, selector) == 916u, "CTX selector window");
static_assert(offsetof(RuntimeState311, keys) == 956u, "rolling key state");
static_assert(offsetof(RuntimeState311, kind) == 1008u, "capture kind");
static_assert(offsetof(RuntimeState311, image_base) == 1012u, "image base");
static_assert(offsetof(RuntimeState311, dispatch_rva) == 1016u, "dispatch RVA");
static_assert(offsetof(RuntimeState311, handler_target_rva) == 1020u, "handler RVA");
static_assert(offsetof(RuntimeState311, calling_context_hash) == 1024u, "dedupe hash");
static_assert(offsetof(RuntimeState311, tid) == 1032u, "thread id");
static_assert(offsetof(RuntimeState311, tuple) == 1036u, "15-dword tuple");
static_assert(sizeof(GuardPageSet::pages) == 8u * sizeof(GuardPage),
              "eight guard pages, contiguous");
static_assert(VmConst::kCtxBias == 0x5A1E4780u, "ESI_0 fold constant");
static_assert(VmConst::kFoldSum == 0x5A1E4784u, "fold LEA sum");
static_assert(ContextWindowLayout::disp32(9u) == 0xA5E1B889u,
              "selector disp32 encoding");
static_assert(ContextWindowLayout::drifted_offset(9u) == 0x0Bu, "X11 selector drift");
static_assert(GuardPageSet::kTotalBytes == 81920u, "8 guard pages total");
static_assert(NativeContextLayout::Edi == 0x09Cu, "raw CONTEXT Edi offset");
static_assert(NativeContextLayout::Esp == 0x0C4u, "raw CONTEXT Esp offset");
static_assert(NativeContextLayout::kSize == 716u, "raw CONTEXT size");
static_assert(kTupleSlots == 15u, "W1C dedupe tuple width");
static_assert(VmConst::kStreamBytes == 259u, "byte-strided stream width");
struct CheckReport {
    std::size_t checks{0u};
    std::size_t failures{0u};
    std::string first_failure;
    void expect(bool condition, const char* what) noexcept {
        ++checks;
        if (!condition && failures == 0u) {
            ++failures;
            first_failure = what;
        } else if (!condition) {
            ++failures;
        }
    }
    bool ok() const noexcept { return failures == 0u; }
};
inline void validate_context_offsets(CheckReport& r) {
    FullVmContext c;
    const auto* p = reinterpret_cast<const std::uint8_t*>(&c);
    const auto off = [p](const void* field) noexcept -> std::size_t {
        return static_cast<std::size_t>(
            static_cast<const std::uint8_t*>(field) - p);
    };
    r.expect(off(&c.eax) == 0u, "offset GPR EAX == 0");
    r.expect(off(&c.esp) == 28u, "offset GPR ESP == 28");
    r.expect(off(&c.eip) == 32u, "offset EIP == 32");
    r.expect(off(&c.eflags) == 36u, "offset EFLAGS == 36");
    r.expect(off(&c.cs) == 40u, "offset CS == 40");
    r.expect(off(&c.gs) == 50u, "offset GS == 50");
    r.expect(off(&c.dr0) == 52u, "offset DR0 == 52");
    r.expect(off(&c.dr7) == 72u, "offset DR7 == 72");
    r.expect(off(&c.hit_va) == 76u, "offset hit_va == 76");
    r.expect(off(&c.capture_index) == 88u, "offset capture_index == 88");
    r.expect(off(&c.vm_eip) == 92u, "offset vm_eip == 92");
    r.expect(off(&c.vm_esp) == 100u, "offset vm_esp == 100");
    r.expect(off(&c.vm_ebp) == 104u, "offset vm_ebp == 104");
    r.expect(off(&c.vregs) == 108u, "offset vregs == 108");
    r.expect(off(&c.vreg_base) == 172u, "offset vreg_base == 172");
    r.expect(off(&c.xmm) == 176u, "offset xmm == 176");
    r.expect(off(&c.vm_context_window) == 304u, "offset EBP-6 window == 304");
    r.expect(off(&c.vm_context_window_address) == 316u,
             "offset EBP-6 window VA == 316");
    r.expect(off(&c.memory) == 320u, "offset VM memory == 320");
    r.expect(off(&c.stack) >= off(&c.memory) + sizeof(VmMemory),
             "VM stack follows memory");
    r.expect(off(&c.last_error) >= off(&c.stack) + sizeof(DataStack),
             "last_error follows stack");
    VmContext311 whole;
    r.expect(reinterpret_cast<const std::uint8_t*>(&whole.core) ==
                 reinterpret_cast<const std::uint8_t*>(&whole),
             "complete context embeds W1A core at offset 0");
    const std::size_t guards_off = static_cast<std::size_t>(
        reinterpret_cast<const std::uint8_t*>(&whole.runtime.guards) -
        reinterpret_cast<const std::uint8_t*>(&whole.runtime));
    r.expect(guards_off == 720u, "runtime guard pages at fixed offset");
}
struct W1aCaptureGroundTruth {
    std::uint32_t index{1u};
    std::uint32_t eax{0x048BA553u}, ebx{0x1AE6C3C7u}, ecx{0x0000002Du};
    std::uint32_t edx{0x152C1B2Du}, esi{0x04CFFD00u}, edi{0x036C1553u};
    std::uint32_t ebp{0x047A8652u}, esp{0x04CFFC18u};
    std::uint32_t eip{0x047A8652u}, eflags{0x00000212u};
    std::uint16_t cs{0x0023u}, ss{0x002Bu}, ds{0x002Bu};
    std::uint16_t es{0x002Bu}, fs{0x0053u}, gs{0x002Bu};
    std::uint32_t hit_va{0x047A8652u}, exception_code{0x80000004u};
    std::uint32_t context_flags{0x0001007Fu};
    std::uint32_t esp0{0x00000000u}, esp4{0xFFF90000u};
    std::array<std::uint8_t, 12u> window = {
        0x92u, 0xE9u, 0xDBu, 0xC4u, 0xF2u, 0xFFu,
        0x0Fu, 0xB6u, 0x4Fu, 0xFFu, 0x83u, 0xC7u};
};
inline void validate_w1a_ground_truth(CheckReport& r) {
    const W1aCaptureGroundTruth g;
    r.expect(g.index == 1u, "w1a capture index 1");
    r.expect(g.eax == 0x048BA553u, "w1a capture1 EAX");
    r.expect(g.ebx == 0x1AE6C3C7u, "w1a capture1 EBX");
    r.expect(g.esp == 0x04CFFC18u, "w1a capture1 ESP");
    r.expect(g.eip == 0x047A8652u, "w1a capture1 EIP");
    r.expect(g.eflags == 0x00000212u, "w1a capture1 EFLAGS");
    r.expect(g.cs == 0x23u && g.fs == 0x53u, "w1a capture1 segments");
    r.expect(g.hit_va == g.eip, "w1a capture1 hit_va == EIP");
    r.expect(g.exception_code == 0x80000004u, "w1a exception code");
    r.expect(g.context_flags == 0x0001007Fu, "w1a context flags");
    r.expect(g.esp0 == 0u && g.esp4 == 0xFFF90000u, "w1a capture1 stack dwords");
    bool win = true;
    static const std::uint8_t expected[12] = {
        0x92u, 0xE9u, 0xDBu, 0xC4u, 0xF2u, 0xFFu,
        0x0Fu, 0xB6u, 0x4Fu, 0xFFu, 0x83u, 0xC7u};
    for (std::size_t i = 0u; i < 12u; ++i) win = win && g.window[i] == expected[i];
    r.expect(win, "w1a capture1 EBP-6 window bytes");
    r.expect(CaptureLayout::kW1aBlocks == 229u, "w1a 229 blocks");
    r.expect(CaptureLayout::kW1aLoaded == 229u, "w1a 229 loaded");
    r.expect(CaptureLayout::kW1aPages == 952u, "w1a 952 pages");
    r.expect(CaptureLayout::kW1aWarnings == 63u, "w1a 63 warnings");
    r.expect(CaptureLayout::kW1aSentinelZero +
             CaptureLayout::kW1aSentinelFf == CaptureLayout::kW1aWarnings,
             "w1a 55+8 sentinels == 63 warnings");
    r.expect(CaptureLayout::kW1aCrosscheckMismatches == 0u,
             "w1a zero text/bin window mismatches");
}
struct W1cRowGroundTruth {
    std::uint32_t idx{1u};
    std::uint32_t eax{0x050DA553u}, ebx{0xFC8AA8EBu}, ecx{0x0000002Du};
    std::uint32_t edx{0x152C1B2Du}, esi{0x054FFF10u}, edi{0x03EE1566u};
    std::uint32_t ebp{0x04E34B13u}, esp{0x054FFE1Cu};
    std::uint32_t eip{0x04F0FEEDu}, eflags{0x00000206u};
    std::uint16_t cs{0x23u}, ss{0x2Bu}, ds{0x2Bu};
    std::uint16_t es{0x2Bu}, fs{0x53u}, gs{0x2Bu};
    std::uint32_t dr0{0x04F0FEEDu}, dr6{0xFFFF0FF1u}, dr7{0x00000001u};
    std::uint32_t context_flags{0x0001007Fu}, exception{0x80000004u};
    std::uint32_t image_base{0x00BB0000u};
    std::uint32_t dispatch_rva{0x0435FEEDu};
    std::uint32_t handler_rva{0x04284B13u};
    std::uint64_t hash{0xA1A75E0CF53887EFull};
    std::array<std::uint32_t, kTupleSlots> tuple = {{
        82004755u, 84780371u, 4236945643u, 45u, 355212077u,
        89128720u, 65934694u, 89128476u, 518u, 0u, 8060928u,
        133359631u, 451479836u, 994030220u, 1130833707u}};
};
inline void validate_w1c_ground_truth(CheckReport& r) {
    const W1cRowGroundTruth g;
    r.expect(g.eip == 0x04F0FEEDu, "w1c row1 EIP == dispatch VA");
    r.expect(g.eip - g.image_base == g.dispatch_rva, "w1c dispatch VA - base == RVA");
    r.expect(g.esp == g.tuple[static_cast<std::size_t>(TupleSlot::Esp)],
             "w1c tuple ESP matches GPR");
    r.expect(g.eflags == g.tuple[static_cast<std::size_t>(TupleSlot::EFlags)],
             "w1c tuple EFLAGS matches GPR");
    r.expect(g.tuple[static_cast<std::size_t>(TupleSlot::EspMem0)] == 0u,
             "w1c tuple [esp] == 0");
    r.expect(g.tuple[static_cast<std::size_t>(TupleSlot::EspMem4)] == 8060928u,
             "w1c tuple [esp+4] == 0x007B0000");
    r.expect(g.context_flags == 0x0001007Fu, "w1c context flags");
    r.expect(g.exception == 0x80000004u, "w1c exception code");
    r.expect(g.dr0 == g.eip, "w1c DR0 == dispatch VA");
    r.expect(g.hash == 0xA1A75E0CF53887EFull, "w1c row1 hash");
    r.expect(CaptureLayout::kW1cPrimaryRows == 4096u, "w1c primary 4096 rows");
    r.expect(CaptureLayout::kW1cPrimaryHandlers == 40u, "w1c primary 40 handlers");
    r.expect(CaptureLayout::kW1cWideRows == 493u, "w1c wide 493 rows");
    r.expect(CaptureLayout::kW1cWideHandlers == 60u, "w1c wide 60 handlers");
    r.expect(NativeContextLayout::kSize == 716u, "w1c raw CONTEXT 716 bytes");
}
inline void validate_selector_and_keys(CheckReport& r) {
    SelectorWindow sw;
    for (std::size_t i = 0u; i < VmConst::kCtxFootprint; ++i)
        sw.bytes[i] = kCapturedCtxWindow[i];
    sw.address = 0x04EFE964u;
    sw.captured = true;
    r.expect(sw.valid(), "captured CTX window valid");
    r.expect(sw.magic() == 0x00130000u, "CTX+0 magic consumed at hit");
    r.expect(sw.u16(3u) == 0x4100u, "CTX+3 neg word bytes 00 41");
    r.expect(sw.u8(4u) == 0x41u, "CTX+4 xor byte");
    r.expect(sw.staged_word() == 0x64000000u, "CTX+5 staged dword");
    r.expect(sw.raw_next() == 0x00000764u, "CTX+8 raw next-selector dword");
    r.expect(sw.selector() == 0x07u, "CTX+9 selector S == 7");
    r.expect(sw.selector_drifted() == 0x00u, "X11 drifted selector byte at CTX+0xB");
    r.expect(sw.selector_index() == 6u, "selector index S-1");
    r.expect(sw.next_selector() == 0x9Cu, "next selector = (-0x764)&0xFF");
    r.expect(sw.end_dword() == 0x04EFECE0u, "CTX+0xC sign-extend byte source");
    KeyState k;
    k.esi0 = VmConst::kCtxBias;
    k.edi0 = 0x0445F221u;
    k.edi_after_lea = KeyState::edi_after_fold(k.edi0, k.esi0);
    k.ebx_live = 0xDC5C812Bu;
    r.expect(k.valid(), "key state fold valid");
    r.expect(k.edi_after_lea == k.edi0 - 4u, "EDI fold = EDI0-4 under ESI_0");
    r.expect(KeyState::selector_dword_address(k.edi_after_lea, 0x07u) ==
             k.edi_after_lea + 6u - VmConst::kTableDisp,
             "selector dword address formula");
    const std::uint32_t ebp = 0x09009006u;
    r.expect(KeyState::mix(ebp) == ebp * 9u + VmConst::kEaxMul9,
             "context-selector mix formula");
    r.expect(KeyState::rekey(0x33333333u, 0x00500000u) ==
             0x33333333u + 0x00A00000u - VmConst::kRekeyBias,
             "rolling key LEA formula");
    r.expect(VmConst::kCtxMagic == 0xBDB14F3Eu, "entry magic");
    r.expect(VmConst::kGuiAddend == 0x14A7Eu, "GUI dispatch addend");
}
inline void validate_guard_pages(CheckReport& r) {
    const GuardPageSet vm = known_guard_set(CaptureKind::VmHit);
    const GuardPageSet gi = known_guard_set(CaptureKind::GuiHit);
    const GuardPageSet fg = known_guard_set(CaptureKind::Fm06Gui);
    const GuardPageSet fc = known_guard_set(CaptureKind::Fm06Con);
    r.expect(vm.valid(), "vmhit 8 guard pages valid");
    r.expect(gi.valid(), "guihit 8 guard pages valid");
    r.expect(fg.valid(), "fm06 GUI 8 guard pages valid");
    r.expect(fc.valid(), "fm06 CON 8 guard pages valid");
    r.expect(vm.pages[0].base_va == 0x04B75000u, "vmhit guard 0 base");
    r.expect(vm.pages[7].base_va == 0x056DD000u, "vmhit guard 7 base");
    r.expect(gi.pages[0].base_va == 0x05995000u, "guihit guard 0 base");
    r.expect(gi.pages[7].base_va == 0x064EC000u, "guihit guard 7 base");
    r.expect(vm.pages[0].protect == 0x104u, "guard protect PAGE_GUARD|RW");
    r.expect(vm.pages[0].type == 0x20000u, "guard type MEM_PRIVATE");
    r.expect(vm.pages[0].full_read == false, "guard pages full_read=false");
    r.expect(vm.readable_count() == 0u, "no guard-page bytes in these manifests");
    GuardPageSet broken = vm;
    broken.pages[3].size = 0x1000u;
    r.expect(!broken.valid(), "malformed guard set rejected");
}
inline void validate_memory_and_status(CheckReport& r) {
    FullVmContext c;
    r.expect(c.memory.page_count() == 0u, "memory starts empty");
    const std::uint8_t payload[6] = {0x11u,0x22u,0x33u,0x44u,0x55u,0x66u};
    r.expect(c.memory.map(0x00000FFEu, payload, sizeof(payload)),
             "cross-page map succeeds");
    r.expect(c.memory.page_count() == 2u, "cross-page map allocates 2 pages");
    std::uint8_t out[6]{};
    r.expect(c.memory.read(0x00000FFEu, out, sizeof(out)) &&
             c.memory.read(0x00000FFEu, out, sizeof(out)) &&
             out[0] == 0x11u && out[5] == 0x66u, "cross-page read round-trips");
    std::uint8_t unmapped[4]{};
    r.expect(!c.read_bytes(0xDEAD0000u, unmapped, 4u) &&
             c.last_error == VmStatus::UnmappedRead,
             "unmapped read fails closed with status");
    r.expect(c.stack.push(0xAAAAAAAAu) && c.stack.push(0xBBBBBBBBu),
             "stack push two dwords");
    std::uint32_t top = 0u;
    r.expect(c.vm_pop(top) && top == 0xBBBBBBBBu, "stack LIFO pop");
    r.expect(c.vm_pop(top) && top == 0xAAAAAAAAu, "stack second pop");
    r.expect(!c.vm_pop(top) && c.last_error == VmStatus::StackUnderflow,
             "stack underflow fail-closed");
    r.expect(c.write_vreg(3u, 0x12345678u) &&
             c.read_u32(c.vreg_address(3u)) == 0x12345678u,
             "vreg mirrors into [esp+disp] memory");
    r.expect(!c.write_vreg(16u, 1u) &&
             c.last_error == VmStatus::BadRegisterIndex,
             "bad vreg index rejected");
    r.expect(c.write_xmm32(2u, 1u, 0xDEADBEEFu) &&
             c.read_xmm32(2u, 1u) == 0xDEADBEEFu, "XMM lane round-trip");
    c.set_flag(Flag::ZF, true);
    r.expect(c.flag(Flag::ZF) && c.vm_flag(Flag::ZF), "set_flag mirrors vm_eflags");
    const LegacyX86Context legacy = from_full<LegacyX86Context>(c);
    const FullVmContext back = to_full(legacy);
    r.expect(back.eax == c.eax && back.esp == c.esp, "legacy shim round-trip");
}
inline bool file_bytes(const std::string& path, std::vector<std::uint8_t>& out) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) return false;
    in.seekg(0u, std::ios::end);
    const std::streamoff n = in.tellg();
    if (n < 0) return false;
    out.resize(static_cast<std::size_t>(n));
    in.seekg(0u, std::ios::beg);
    if (n > 0) {
        in.read(reinterpret_cast<char*>(out.data()), n);
        if (in.gcount() != n) return false;
    }
    return true;
}
inline bool contains(const std::string& hay, const char* needle) {
    return hay.find(needle) != std::string::npos;
}
inline bool validate_w1a_directory(const std::string& dir, CheckReport& r) {
    std::vector<std::uint8_t> raw;
    if (!file_bytes(dir + "/capture_events", raw)) return false;
    const std::string text(reinterpret_cast<const char*>(raw.data()), raw.size());
    std::size_t cursor = 0u, blocks = 0u, zero = 0u, ff = 0u;
    while (true) {
        const std::size_t b = text.find("=== SWARM VEH CAPTURE", cursor);
        if (b == std::string::npos) break;
        const std::size_t e = text.find("=== END CAPTURE ===", b);
        if (e == std::string::npos) return false;
        const std::string block = text.substr(b, e - b);
        ++blocks;
        if (contains(block, "[esp]=0x00000000")) ++zero;
        if (contains(block, "[esp]=0xffffffff")) ++ff;
        cursor = e + 19u;
    }
    r.expect(blocks == CaptureLayout::kW1aBlocks, "on-disk W1A 229 text blocks");
    r.expect(zero == CaptureLayout::kW1aSentinelZero, "on-disk 55 zero sentinels");
    r.expect(ff == CaptureLayout::kW1aSentinelFf, "on-disk 8 0xffffffff sentinels");
    static const char* prefixes[4] = {
        "veh_vmctx_", "veh_edi_0x400_", "veh_esp_ptr_0x400_",
        "veh_edi_window_259_"};
    static const std::uint32_t sizes[4] = {12u, 1024u, 1024u, 259u};
    for (std::uint32_t i = 1u; i <= 229u; ++i) {
        char suffix[16];
        std::snprintf(suffix, sizeof(suffix), "%04u", i);
        for (std::size_t p = 0u; p < 4u; ++p) {
            std::vector<std::uint8_t> b;
            if (!file_bytes(dir + "/" + prefixes[p] + suffix + ".bin", b) ||
                b.size() != sizes[p]) {
                r.expect(false, "on-disk W1A bin window missing/wrong size");
                return true;
            }
        }
    }
    r.expect(true, "on-disk W1A 4x229 bin windows exact sizes");
    return true;
}
inline bool hex_after(const std::string& s, const std::string& key,
                      std::uint32_t& out) noexcept {
    const std::size_t at = s.find("\"" + key + "\":");
    if (at == std::string::npos) return false;
    std::size_t p = at + key.size() + 3u;
    while (p < s.size() && (s[p] == ' ' || s[p] == '"')) ++p;
    bool hex = false;
    if (p + 1u < s.size() && s[p] == '0' && (s[p + 1u] == 'x' || s[p + 1u] == 'X')) {
        hex = true; p += 2u;
    }
    std::uint32_t v = 0u;
    std::size_t digits = 0u;
    while (p < s.size()) {
        const char c = s[p];
        std::uint32_t d = 0u;
        if (c >= '0' && c <= '9') d = static_cast<std::uint32_t>(c - '0');
        else if (hex && c >= 'a' && c <= 'f') d = static_cast<std::uint32_t>(c - 'a' + 10);
        else if (hex && c >= 'A' && c <= 'F') d = static_cast<std::uint32_t>(c - 'A' + 10);
        else break;
        v = (hex ? v * 16u : v * 10u) + d;
        ++digits; ++p;
    }
    if (digits == 0u) return false;
    out = v;
    return true;
}
inline bool validate_w1c_directory(const std::string& dir, bool wide,
                                   CheckReport& r) {
    std::vector<std::uint8_t> raw;
    if (!file_bytes(dir + "/capture_index", raw)) return false;
    std::string text(reinterpret_cast<const char*>(raw.data()), raw.size());
    const std::size_t nl = text.find('\n');
    if (nl == std::string::npos) return false;
    const std::string row = text.substr(0u, nl);
    std::uint32_t eax = 0u, eip = 0u, base = 0u, drva = 0u, hrva = 0u;
    r.expect(hex_after(row, "eax", eax) && eax == 0x050DA553u,
             "on-disk W1C row1 EAX");
    r.expect(hex_after(row, "eip", eip) && eip == 0x04F0FEEDu,
             "on-disk W1C row1 EIP");
    r.expect(hex_after(row, "image_base", base) && base == 0x00BB0000u,
             "on-disk W1C image base");
    r.expect(hex_after(row, "dispatch_rva", drva) && drva == 0x0435FEEDu,
             "on-disk W1C dispatch RVA");
    r.expect(hex_after(row, "handler_target_rva", hrva) && hrva == 0x04284B13u,
             "on-disk W1C row1 handler RVA");
    r.expect(contains(text, "cap_0001_context") &&
             contains(text, "cap_0001_win259") &&
             contains(text, "cap_0001_vmctx12"),
             "on-disk W1C row1 window files named");
    std::vector<std::uint8_t> ctx;
    if (!file_bytes(dir + "cap_0001_context", ctx)) return false;
    r.expect(ctx.size() == NativeContextLayout::kSize,
             "on-disk W1C raw CONTEXT 716 bytes");
    std::uint32_t v = 0u;
    bool ok = NativeContextLayout::u32(ctx.data(), ctx.size(),
                                        NativeContextLayout::Eax, v) &&
              v == 0x050DA553u;
    ok = ok && NativeContextLayout::u32(ctx.data(), ctx.size(),
                                        NativeContextLayout::Eip, v) &&
              v == 0x04F0FEEDu;
    ok = ok && NativeContextLayout::u32(ctx.data(), ctx.size(),
                                        NativeContextLayout::Esp, v) &&
              v == (wide ? 0x0077F89Cu : 0x054FFE1Cu);
    ok = ok && NativeContextLayout::u32(ctx.data(), ctx.size(),
                                        NativeContextLayout::SegFs, v) &&
              v == 0x53u;
    r.expect(ok, "on-disk raw CONTEXT offsets Edi..Esp decode to row1 GPRs");
    std::vector<std::uint8_t> m;
    if (file_bytes(dir + "manifest", m)) {
        const std::string man(reinterpret_cast<const char*>(m.data()), m.size());
        if (wide) {
            r.expect(contains(man, "\"distinct_captures\": 493"),
                     "on-disk W1C wide manifest 493 captures");
            r.expect(contains(man, "\"distinct_handler_rvas\": 60"),
                     "on-disk W1C wide manifest 60 handlers");
            r.expect(contains(man, "\"reason\": \"gate_stop\""),
                     "on-disk W1C wide stop reason gate_stop");
        } else {
            r.expect(contains(man, "\"distinct_captures\":4096"),
                     "on-disk W1C manifest 4096 captures");
            r.expect(contains(man, "\"distinct_handler_rvas\":40"),
                     "on-disk W1C manifest 40 handlers");
            r.expect(contains(man, "\"reason\":\"cap\""),
                     "on-disk W1C primary stop reason cap");
        }
    }
    return true;
}
inline CheckReport validate_all_embedded() {
    CheckReport r;
    validate_context_offsets(r);
    validate_w1a_ground_truth(r);
    validate_w1c_ground_truth(r);
    validate_selector_and_keys(r);
    validate_guard_pages(r);
    validate_memory_and_status(r);
    return r;
}
}
}
#endif
