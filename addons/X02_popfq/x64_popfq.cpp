#include "x64_popfq.hpp"
namespace vmp312 {
namespace x64 {
namespace {
std::int64_t sign_extend8(std::uint8_t v) noexcept {
    return (v & 0x80u) != 0u ? static_cast<std::int64_t>(v) - 256 : static_cast<std::int64_t>(v);
}
bool in_range(std::uint64_t address, std::uint64_t base, std::size_t bytes) noexcept {
    if (address < base) return false;
    const std::uint64_t offset = address - base;
    return offset <= static_cast<std::uint64_t>(kMemoryBytes) &&
           static_cast<std::uint64_t>(kMemoryBytes) - offset >= static_cast<std::uint64_t>(bytes);
}
}
const std::uint8_t kConPopfqEvidence[kConPopfqEvidenceBytes] = {
    0x68,0x0a,0xe3,0x16,0x6f,0xe8,0xcd,0x0a,0x19,0x01,0x0f,0x05,0xe8,0x2b,0x82,0x22,
    0x01,0x48,0x8b,0x54,0x24,0x10,0x48,0xc7,0x44,0x24,0x10,0x30,0x4c,0x85,0x4e,0xff,
    0x74,0x24,0x08,0x9d,0x48,0x8d,0x64,0x24,0x10,0xe8,0x58,0x0e,0x8a,0xfe,0xbe,0x44,
    0xea,0x95,0x69,0x2f,0x9f,0x1f,0x7b,0x0b,0xf7,0x2b,0x43,0x93,0xc7,0x0f,0xf7,0xcf,
    0xff,0xaf,0x77,0x7f,0x37,0x67,0x06,0x5d,0x35,0x3f,0xa1,0x84,0xde,0x8d,0xce,0x8d,
    0x07,0x7d,0xe0,0x53,0x67,0x39,0x72,0x31,0x76,0x77,0xfa,0x60,0xb6,0x7e,0xa0,0x9f
};
const std::uint8_t kGuiPopfqEvidence[kGuiPopfqEvidenceBytes] = {
    0x31,0x57,0xbc,0x48,0xc7,0x44,0x24,0x10,0x6f,0xca,0x4c,0xe7,0xff,0x74,0x24,0x00,
    0x9d,0x48,0x8d,0x64,0x24,0x10,0xe8,0x7b,0x99,0x7f,0xfe,0xb5,0x16,0xa7,0xa1,0x11
};
bool X64VmContext::read64(std::uint64_t address, std::uint64_t& value) const noexcept {
    if (!in_range(address, memory_base, 8u)) return false;
    const std::size_t offset = static_cast<std::size_t>(address - memory_base);
    std::uint64_t result = 0ULL;
    for (std::size_t i = 0u; i < 8u; ++i)
        result |= static_cast<std::uint64_t>(memory[offset + i]) << (i * 8u);
    value = result;
    return true;
}
bool X64VmContext::write64(std::uint64_t address, std::uint64_t value) noexcept {
    if (!in_range(address, memory_base, 8u)) return false;
    const std::size_t offset = static_cast<std::size_t>(address - memory_base);
    for (std::size_t i = 0u; i < 8u; ++i)
        memory[offset + i] = static_cast<std::uint8_t>(value >> (i * 8u));
    return true;
}
bool decode_popfq_opcode(const std::uint8_t* p, std::size_t n, PopfqInsn& out) noexcept {
    out = PopfqInsn();
    if (p == nullptr || n < 1u || p[0u] != 0x9du) return false;
    out.op = PopfqOp::Popfq;
    out.length = 1u;
    out.disp = 0;
    return true;
}
bool decode_popfq_sequence(const std::uint8_t* p, std::size_t n, PopfqSequence& out) noexcept {
    out = PopfqSequence();
    if (p == nullptr || n < 10u) return false;
    if (p[0u] != 0xffu || p[1u] != 0x74u || p[2u] != 0x24u) return false;
    if (p[4u] != 0x9du) return false;
    if (p[5u] != 0x48u || p[6u] != 0x8du || p[7u] != 0x64u || p[8u] != 0x24u) return false;
    out.insn[0u] = PopfqInsn{PopfqOp::PushRsp, 4u, sign_extend8(p[3u])};
    out.insn[1u] = PopfqInsn{PopfqOp::Popfq, 1u, 0};
    out.insn[2u] = PopfqInsn{PopfqOp::LeaRsp, 5u, sign_extend8(p[9u])};
    out.count = 3u;
    return true;
}
bool apply_popfq_sequence(const std::uint8_t* p, std::size_t n, X64VmContext& ctx, PopfqTrace& trace) noexcept {
    PopfqSequence seq;
    if (!decode_popfq_sequence(p, n, seq)) return false;
    X64VmContext work = ctx;
    const std::uint64_t rsp_before = work.gpr[kRspIndex];
    const std::uint64_t source_address = rsp_before + static_cast<std::uint64_t>(seq.insn[0u].disp);
    std::uint64_t saved = 0ULL;
    if (!work.read64(source_address, saved)) return false;
    const std::uint64_t rsp_after_push = rsp_before - 8u;
    if (!work.write64(rsp_after_push, saved)) return false;
    work.gpr[kRspIndex] = rsp_after_push;
    work.rip += static_cast<std::uint64_t>(seq.insn[0u].length);
    std::uint64_t flags_raw = 0ULL;
    if (!work.read64(work.gpr[kRspIndex], flags_raw)) return false;
    const std::uint64_t flags_applied = (flags_raw & kRflagsWritableMask) | kRflagsFixedBit;
    work.rflags = flags_applied;
    work.gpr[kRspIndex] += 8u;
    work.rip += static_cast<std::uint64_t>(seq.insn[1u].length);
    const std::uint64_t rsp_after_popfq = work.gpr[kRspIndex];
    work.gpr[kRspIndex] += static_cast<std::uint64_t>(seq.insn[2u].disp);
    work.rip += static_cast<std::uint64_t>(seq.insn[2u].length);
    trace = PopfqTrace();
    trace.rsp_before = rsp_before;
    trace.source_address = source_address;
    trace.flags_raw = flags_raw;
    trace.flags_applied = flags_applied;
    trace.rsp_after_push = rsp_after_push;
    trace.rsp_after_popfq = rsp_after_popfq;
    trace.rsp_after_cleanup = work.gpr[kRspIndex];
    trace.rip_delta = static_cast<std::uint64_t>(seq.insn[0u].length) +
                      static_cast<std::uint64_t>(seq.insn[1u].length) +
                      static_cast<std::uint64_t>(seq.insn[2u].length);
    ctx = work;
    return true;
}
const char* popfq_op_name(PopfqOp op) noexcept {
    switch (op) {
        case PopfqOp::PushRsp: return "push [rsp+disp8]";
        case PopfqOp::Popfq: return "popfq";
        case PopfqOp::LeaRsp: return "lea rsp,[rsp+imm8]";
        case PopfqOp::None: return "none";
    }
    return "none";
}
}
}
