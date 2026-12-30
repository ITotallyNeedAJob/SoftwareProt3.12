#include "x04_stack_align.hpp"
namespace x04 {
namespace {
bool eq(const std::uint8_t* p, const std::uint8_t* pat, std::size_t n) noexcept {
    for (std::size_t i = 0u; i < n; ++i) {
        if (p[i] != pat[i]) return false;
    }
    return true;
}
std::uint32_t u32(const std::uint8_t* p) noexcept {
    return static_cast<std::uint32_t>(p[0u]) |
           (static_cast<std::uint32_t>(p[1u]) << 8u) |
           (static_cast<std::uint32_t>(p[2u]) << 16u) |
           (static_cast<std::uint32_t>(p[3u]) << 24u);
}
}
bool decode(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept {
    out = ControlOp{OpKind::None, 0u, 0, 0};
    if (p == nullptr || n == 0u) return false;
    static const std::uint8_t kAlign[3] = {0x48u, 0x81u, 0xe4u};
    static const std::uint8_t kCleanup[4] = {0x48u, 0x8du, 0x64u, 0x24u};
    if (n >= 7u && eq(p, kAlign, 3u)) {
        const std::int32_t imm = static_cast<std::int32_t>(u32(p + 3u));
        out = ControlOp{OpKind::Align, 7u, static_cast<std::int64_t>(imm), 0};
        return true;
    }
    if (n >= 5u && eq(p, kCleanup, 4u)) {
        const std::int8_t disp = static_cast<std::int8_t>(p[4u]);
        out = ControlOp{OpKind::Cleanup, 5u, 0, static_cast<std::int64_t>(disp)};
        return true;
    }
    if (n >= 5u && p[0u] == 0xe8u) {
        out = ControlOp{OpKind::CallRel32, 5u, 0, 0};
        return true;
    }
    if (p[0u] == 0x9du) {
        out = ControlOp{OpKind::Popfq, 1u, 0, 0};
        return true;
    }
    return false;
}
bool decode_sequence(const std::uint8_t* p, std::size_t n, ControlOp* out, std::size_t cap, std::size_t& count, std::size_t& consumed) noexcept {
    count = 0u;
    consumed = 0u;
    if (p == nullptr || out == nullptr) return false;
    while (consumed < n) {
        ControlOp op;
        if (!decode(p + consumed, n - consumed, op)) return false;
        if (count >= cap) return false;
        out[count++] = op;
        consumed += op.length;
    }
    return true;
}
std::uint64_t apply(const ControlOp& op, std::uint64_t rsp) noexcept {
    switch (op.kind) {
    case OpKind::Align: return rsp & static_cast<std::uint64_t>(op.mask);
    case OpKind::Cleanup: return rsp + static_cast<std::uint64_t>(op.disp);
    default: return rsp;
    }
}
std::uint64_t entry_rsp_mod16(std::uint64_t rsp) noexcept {
    return rsp & (kStackAlign - 1u);
}
}
