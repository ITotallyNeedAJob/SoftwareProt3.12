#include "iretq_gate.hpp"
namespace x08 {
namespace {
const std::uint64_t kFlagsMask = 0x00000000FFFD7FD7ULL;
std::uint32_t u32(const std::uint8_t* p) noexcept {
    return static_cast<std::uint32_t>(p[0u]) | (static_cast<std::uint32_t>(p[1u]) << 8u) | (static_cast<std::uint32_t>(p[2u]) << 16u) | (static_cast<std::uint32_t>(p[3u]) << 24u);
}
std::uint64_t u64(const std::uint8_t* p) noexcept {
    std::uint64_t v = 0u;
    for (std::size_t i = 0u; i < 8u; ++i) v |= static_cast<std::uint64_t>(p[i]) << (8u * i);
    return v;
}
enum class InsnClass : std::uint8_t { Unknown, Good, Truncated };
InsnClass classify(const std::uint8_t* p, std::size_t n, std::uint64_t address, GateInsn& out) noexcept {
    out = GateInsn{};
    out.address = address;
    if (n == 0u) return InsnClass::Unknown;
    const std::uint8_t b = p[0u];
    if (b == 0x48u) {
        if (n >= 2u && p[1u] == 0xcfu) { out.op = GateOp::Iretq; out.length = 2u; return InsnClass::Good; }
        if (n >= 7u && p[1u] == 0x81u && p[2u] == 0xd1u) { out.op = GateOp::AdcRcxImm32; out.length = 7u; out.imm = u32(p + 3u); return InsnClass::Good; }
        if (n == 1u) return InsnClass::Truncated;
        if (n < 7u && p[1u] == 0x81u) return InsnClass::Truncated;
        return InsnClass::Unknown;
    }
    if (b == 0x02u) {
        if (n >= 2u && p[1u] == 0xd8u) { out.op = GateOp::AddBlAl; out.length = 2u; return InsnClass::Good; }
        return n == 1u ? InsnClass::Truncated : InsnClass::Unknown;
    }
    if (b == 0xfcu) { out.op = GateOp::Cld; out.length = 1u; return InsnClass::Good; }
    if (b == 0x80u) {
        if (n >= 3u && p[1u] == 0xf2u) { out.op = GateOp::XorDlImm8; out.length = 3u; out.imm = p[2u]; return InsnClass::Good; }
        return n < 3u ? InsnClass::Truncated : InsnClass::Unknown;
    }
    if (b == 0x59u) { out.op = GateOp::PopRcx; out.length = 1u; return InsnClass::Good; }
    if (b == 0xffu) {
        if (n >= 2u && p[1u] == 0xe1u) { out.op = GateOp::JmpRcx; out.length = 2u; return InsnClass::Good; }
        return n == 1u ? InsnClass::Truncated : InsnClass::Unknown;
    }
    if (b == 0x41u) {
        if (n >= 3u && p[1u] == 0xfeu && p[2u] == 0xcb) { out.op = GateOp::DecR11b; out.length = 3u; return InsnClass::Good; }
        if (n >= 4u && p[1u] == 0xc1u && p[2u] == 0xc8) { out.op = GateOp::RorR8dImm8; out.length = 4u; out.imm = p[3u]; return InsnClass::Good; }
        if (n < 3u) return InsnClass::Truncated;
        if (n == 3u && p[1u] == 0xc1u) return InsnClass::Truncated;
        return InsnClass::Unknown;
    }
    return InsnClass::Unknown;
}
}
const std::uint8_t kGateBytes[25u] = {
    0x48u, 0xcfu, 0x02u, 0xd8u, 0xfcu, 0x80u, 0xf2u, 0x11u, 0x59u, 0x48u, 0x81u, 0xd1u,
    0x32u, 0x00u, 0x00u, 0x00u, 0xffu, 0xe1u, 0x41u, 0xfeu, 0xcbu, 0x41u, 0xc1u, 0xc8u, 0x03u
};
const std::uint64_t kGateFileOffset = 0x49ff12ULL;
const std::size_t kFrameBytes = 40u;
DecodeStatus decode_iretq_gate(const std::uint8_t* p, std::size_t n, std::uint64_t address, GateDecode& out) noexcept {
    out = GateDecode{};
    if (p == nullptr) return DecodeStatus::NullPtr;
    if (n < 2u) return DecodeStatus::ShortInput;
    if (p[0u] != 0x48u || p[1u] != 0xcfu) return DecodeStatus::NotIretq;
    out.status = DecodeStatus::Ok;
    out.address = address;
    std::size_t off = 0u;
    std::uint64_t addr = address;
    while (off < n && out.count < out.insns.size()) {
        GateInsn ins{};
        const InsnClass cls = classify(p + off, n - off, addr, ins);
        if (cls == InsnClass::Truncated) { out.status = DecodeStatus::TruncatedInsn; return out.status; }
        if (cls == InsnClass::Unknown) break;
        out.insns[out.count++] = ins;
        off += ins.length;
        addr += ins.length;
    }
    return out.status;
}
FrameStatus load_frame(const std::uint8_t* p, std::size_t n, IretqFrame& out) noexcept {
    out = IretqFrame{};
    if (p == nullptr) return FrameStatus::NullPtr;
    if (n < kFrameBytes) return FrameStatus::ShortFrame;
    out.rip = u64(p);
    out.cs = u64(p + 8u);
    out.rflags = u64(p + 16u);
    out.rsp = u64(p + 24u);
    out.ss = u64(p + 32u);
    return FrameStatus::Ok;
}
ExecResult execute_iretq(const IretqFrame& frame, std::uint64_t old_rsp, std::uint16_t old_ss, std::uint8_t cpl) noexcept {
    ExecResult r{};
    if ((frame.cs & 0xFFFFFFFFFFFF0000ULL) != 0u) { r.status = ExecStatus::BadCsReserved; return r; }
    const std::uint8_t rpl = static_cast<std::uint8_t>(frame.cs & 3u);
    if (rpl < cpl) { r.status = ExecStatus::BadCsRpl; return r; }
    if ((frame.rflags & (1ULL << 17u)) != 0u) { r.status = ExecStatus::VmFlagSet; return r; }
    if (rpl > cpl && (frame.ss & 0xFFFFFFFFFFFF0000ULL) != 0u) { r.status = ExecStatus::BadSsReserved; return r; }
    r.status = ExecStatus::Ok;
    r.state.rip = frame.rip;
    r.state.cs = static_cast<std::uint16_t>(frame.cs);
    r.state.rflags = frame.rflags & kFlagsMask;
    r.state.cpl = rpl;
    if (rpl > cpl) {
        r.state.rsp = frame.rsp;
        r.state.ss = static_cast<std::uint16_t>(frame.ss);
    } else {
        r.state.rsp = old_rsp + 24u;
        r.state.ss = old_ss;
    }
    return r;
}
TailResult execute_tail(const GateDecode& gate, std::uint64_t popped, std::uint8_t carry_in) noexcept {
    TailResult r{};
    r.carry = static_cast<std::uint8_t>(carry_in & 1u);
    if (gate.status != DecodeStatus::Ok || gate.count < 7u) return r;
    r.ok = true;
    for (std::size_t i = 0u; i < gate.count; ++i) {
        const GateOp op = gate.insns[i].op;
        if (op == GateOp::XorDlImm8) {
            r.carry = 0u;
        } else if (op == GateOp::PopRcx) {
            r.rcx = popped;
        } else if (op == GateOp::AdcRcxImm32) {
            const std::uint64_t sum = r.rcx + static_cast<std::uint64_t>(gate.insns[i].imm) + static_cast<std::uint64_t>(r.carry);
            r.carry = static_cast<std::uint8_t>(sum < r.rcx ? 1u : 0u);
            r.rcx = sum;
        } else if (op == GateOp::JmpRcx) {
            r.target = r.rcx;
        }
    }
    return r;
}
const char* decode_status_name(DecodeStatus s) noexcept {
    switch (s) {
        case DecodeStatus::Ok: return "ok";
        case DecodeStatus::NullPtr: return "null";
        case DecodeStatus::ShortInput: return "short";
        case DecodeStatus::NotIretq: return "not-iretq";
        case DecodeStatus::TruncatedInsn: return "truncated";
    }
    return "none";
}
const char* exec_status_name(ExecStatus s) noexcept {
    switch (s) {
        case ExecStatus::Ok: return "ok";
        case ExecStatus::BadCsReserved: return "cs-reserved";
        case ExecStatus::BadSsReserved: return "ss-reserved";
        case ExecStatus::BadCsRpl: return "cs-rpl";
        case ExecStatus::VmFlagSet: return "vm-flag";
    }
    return "none";
}
const char* gate_op_name(GateOp op) noexcept {
    switch (op) {
        case GateOp::Iretq: return "iretq";
        case GateOp::AddBlAl: return "add-bl-al";
        case GateOp::Cld: return "cld";
        case GateOp::XorDlImm8: return "xor-dl-imm8";
        case GateOp::PopRcx: return "pop-rcx";
        case GateOp::AdcRcxImm32: return "adc-rcx-imm32";
        case GateOp::JmpRcx: return "jmp-rcx";
        case GateOp::DecR11b: return "dec-r11b";
        case GateOp::RorR8dImm8: return "ror-r8d-imm8";
    }
    return "none";
}
}
