#include "x05_decode.hpp"
#include <cstdint>
namespace x05 {
namespace {
const char* const kRegisters[16u] = {
    "RAX", "RCX", "RDX", "RBX", "RSP", "RBP", "RSI", "RDI",
    "R8", "R9", "R10", "R11", "R12", "R13", "R14", "R15"
};
std::int64_t displacement_value(const std::uint8_t* p, std::uint8_t mod) noexcept {
    if (mod == 0u) return 0;
    if (mod == 1u) return static_cast<std::int64_t>(static_cast<std::int8_t>(p[0u]));
    std::uint32_t raw = static_cast<std::uint32_t>(p[0u]) |
                        (static_cast<std::uint32_t>(p[1u]) << 8u) |
                        (static_cast<std::uint32_t>(p[2u]) << 16u) |
                        (static_cast<std::uint32_t>(p[3u]) << 24u);
    return static_cast<std::int64_t>(static_cast<std::int32_t>(raw));
}
}
bool decode_slot_store(const std::uint8_t* p, std::size_t n, slot_access& out) noexcept {
    if (p == nullptr || n < 4u) return false;
    out = slot_access();
    const std::uint8_t rex = p[0u];
    if ((rex & 0x40u) == 0u || (rex & 0x08u) == 0u) return false;
    if (p[1u] != 0x89u) return false;
    const std::uint8_t modrm = p[2u];
    const std::uint8_t mod = static_cast<std::uint8_t>((modrm >> 6u) & 3u);
    const std::uint8_t reg = static_cast<std::uint8_t>(((modrm >> 3u) & 7u) |
        (((rex & 0x04u) != 0u) ? 8u : 0u));
    const std::uint8_t rm = static_cast<std::uint8_t>(modrm & 7u);
    if (mod > 2u || rm != 4u) return false;
    const std::size_t disp_bytes = (mod == 1u) ? 1u : ((mod == 2u) ? 4u : 0u);
    if (n < 4u + disp_bytes) return false;
    const std::uint8_t sib = p[3u];
    const std::uint8_t scale = static_cast<std::uint8_t>((sib >> 6u) & 3u);
    const std::uint8_t index = static_cast<std::uint8_t>(((sib >> 3u) & 7u) |
        (((rex & 0x02u) != 0u) ? 8u : 0u));
    const std::uint8_t base = static_cast<std::uint8_t>((sib & 7u) |
        (((rex & 0x01u) != 0u) ? 8u : 0u));
    if (scale != 0u || index != 4u || base != kContextBaseRegister) return false;
    if (reg >= 16u) return false;
    const std::int64_t disp = displacement_value(p + 4u, mod);
    if (disp < 0 || (disp % static_cast<std::int64_t>(kSlotBytes)) != 0) return false;
    const std::uint64_t slot64 = static_cast<std::uint64_t>(disp) / kSlotBytes;
    if (slot64 >= kSlotCount) return false;
    out.rex = rex;
    out.opcode = p[1u];
    out.modrm = modrm;
    out.sib = sib;
    out.mod = mod;
    out.reg = reg;
    out.base = base;
    out.index = index;
    out.scale = scale;
    out.slot = static_cast<std::uint8_t>(slot64);
    out.size_bytes = kSlotBytes;
    out.length = static_cast<std::uint8_t>(4u + disp_bytes);
    out.displacement = static_cast<std::uint32_t>(disp);
    out.source = kRegisters[reg];
    out.base_register = kRegisters[base];
    if (out.slot == 0u && reg == 1u) out.role = slot_role::context_slot0_rcx;
    else if (out.slot == 1u && reg == 2u) out.role = slot_role::context_slot1_rdx;
    else out.role = slot_role::context_slot_generic;
    return true;
}
const char* role_name(slot_role role) noexcept {
    switch (role) {
        case slot_role::none: return "none";
        case slot_role::context_slot0_rcx: return "context-slot0-rcx";
        case slot_role::context_slot1_rdx: return "context-slot1-rdx";
        case slot_role::context_slot_generic: return "context-slot";
    }
    return "none";
}
std::uint64_t slot_address(std::uint64_t context_base, std::uint8_t slot) noexcept {
    if (slot >= kSlotCount) return 0ULL;
    return context_base + static_cast<std::uint64_t>(slot) * kSlotBytes;
}
std::uint8_t slot_offset(std::uint8_t slot) noexcept {
    if (slot >= kSlotCount) return 0u;
    return static_cast<std::uint8_t>(static_cast<std::uint8_t>(slot) * kSlotBytes);
}
}
