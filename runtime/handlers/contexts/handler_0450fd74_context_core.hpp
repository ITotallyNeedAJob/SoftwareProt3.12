#ifndef R016_CTX_H08_W208_H450FD74_INCLUDED
#define R016_CTX_H08_W208_H450FD74_INCLUDED
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
namespace devirt {
namespace vmctx {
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
    DataStack(std::uint32_t base_address = 0u) noexcept
        : base_(base_address) {}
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
        return from_top < cells_.size() ? cells_[cells_.size() - 1u - from_top] : 0u;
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
    CF = 1u << 0u,
    PF = 1u << 2u,
    AF = 1u << 4u,
    ZF = 1u << 6u,
    SF = 1u << 7u,
    TF = 1u << 8u,
    IF = 1u << 9u,
    DF = 1u << 10u,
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
            case Gpr::Eax: return eax;
            case Gpr::Ebx: return ebx;
            case Gpr::Ecx: return ecx;
            case Gpr::Edx: return edx;
            case Gpr::Esi: return esi;
            case Gpr::Edi: return edi;
            case Gpr::Ebp: return ebp;
            case Gpr::Esp: return esp;
        }
        return 0u;
    }
    void set_gpr(Gpr r, std::uint32_t v) {
        switch (r) {
            case Gpr::Eax: eax = v; break;
            case Gpr::Ebx: ebx = v; break;
            case Gpr::Ecx: ecx = v; break;
            case Gpr::Edx: edx = v; break;
            case Gpr::Esi: esi = v; break;
            case Gpr::Edi: edi = v; break;
            case Gpr::Ebp: ebp = v; break;
            case Gpr::Esp: esp = v; break;
        }
    }
    bool flag(Flag f) const noexcept {
        return (eflags & static_cast<std::uint32_t>(f)) != 0u;
    }
    void set_flag(Flag f, bool on) noexcept {
        const auto mask = static_cast<std::uint32_t>(f);
        if (on) eflags |= mask;
        else    eflags &= ~mask;
        vm_eflags = eflags;
    }
    bool vm_flag(Flag f) const noexcept {
        return (vm_eflags & static_cast<std::uint32_t>(f)) != 0u;
    }
    void set_vm_flag(Flag f, bool on) noexcept {
        const auto mask = static_cast<std::uint32_t>(f);
        if (on) vm_eflags |= mask;
        else    vm_eflags &= ~mask;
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
            last_error = VmStatus::BadRegisterIndex;
            return 0u;
        }
        last_error = VmStatus::Ok;
        return xmm[reg][byte];
    }
    std::uint32_t read_xmm32(std::size_t reg, std::size_t lane) const {
        if (!valid_xmm(reg) || lane >= 4u) {
            last_error = VmStatus::BadRegisterIndex;
            return 0u;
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
            last_error = VmStatus::BadRegisterIndex;
            return false;
        }
        xmm[reg][byte] = value;
        last_error = VmStatus::Ok;
        return true;
    }
    bool write_xmm32(std::size_t reg, std::size_t lane, std::uint32_t value) {
        if (!valid_xmm(reg) || lane >= 4u) {
            last_error = VmStatus::BadRegisterIndex;
            return false;
        }
        auto& b = xmm[reg];
        const std::size_t o = lane * 4u;
        for (std::size_t k = 0u; k < 4u; ++k) {
            b[o + k] = static_cast<std::uint8_t>(value >> (8u * k));
        }
        last_error = VmStatus::Ok;
        return true;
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
        std::uint8_t b[2]{
            static_cast<std::uint8_t>(v),
            static_cast<std::uint8_t>(v >> 8u)};
        return write_bytes(addr, b, sizeof(b));
    }
    bool write_u32(std::uint32_t addr, std::uint32_t v) {
        std::uint8_t b[4]{
            static_cast<std::uint8_t>(v),
            static_cast<std::uint8_t>(v >> 8u),
            static_cast<std::uint8_t>(v >> 16u),
            static_cast<std::uint8_t>(v >> 24u)};
        return write_bytes(addr, b, sizeof(b));
    }
    bool vm_push(std::uint32_t value) {
        if (!stack.push(value)) {
            last_error = VmStatus::StackOverflow;
            return false;
        }
        const std::uint32_t addr = stack.top_address();
        if (!memory.write(addr, &value, sizeof(value))) {
            last_error = VmStatus::InvalidWrite;
            return false;
        }
        vm_esp = addr;
        esp = addr;
        last_error = VmStatus::Ok;
        return true;
    }
    bool vm_pop(std::uint32_t& out) {
        if (!stack.pop(out)) {
            last_error = VmStatus::StackUnderflow;
            return false;
        }
        vm_esp = stack.top_address();
        esp = vm_esp;
        last_error = VmStatus::Ok;
        return true;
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
    out.eax = legacy.eax;
    out.ebx = legacy.ebx;
    out.ecx = legacy.ecx;
    out.edx = legacy.edx;
    out.esi = legacy.esi;
    out.edi = legacy.edi;
    out.ebp = legacy.ebp;
    out.esp = legacy.esp;
    out.vm_esp = legacy.esp;
    out.vm_ebp = legacy.ebp;
    return out;
}
template <class Legacy>
Legacy from_full(const FullVmContext& ctx) {
    Legacy out{};
    out.eax = ctx.eax;
    out.ebx = ctx.ebx;
    out.ecx = ctx.ecx;
    out.edx = ctx.edx;
    out.esi = ctx.esi;
    out.edi = ctx.edi;
    out.ebp = ctx.ebp;
    out.esp = ctx.esp;
    return out;
}
template <class Legacy>
void from_full(const FullVmContext& ctx, Legacy& out) {
    out = from_full<Legacy>(ctx);
}
bool load_from_capture(FullVmContext& out,
                       const std::string& capture_dir,
                       std::uint32_t index,
                       std::string* error = nullptr);
struct LoadSummary {
    std::size_t discovered{0u};
    std::size_t loaded{0u};
    std::size_t failed{0u};
    std::size_t total_pages{0u};
    std::size_t total_warnings{0u};
    std::vector<std::uint32_t> failed_indices;
};
LoadSummary load_all_captures(const std::string& capture_dir,
                              std::vector<FullVmContext>& out,
                              std::string* first_error = nullptr);
}
}
#endif
