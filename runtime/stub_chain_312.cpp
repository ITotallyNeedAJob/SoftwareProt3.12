#include "stub_chain_312.hpp"
namespace vmp312 {
namespace {
bool legacy_prefix(std::uint8_t b) noexcept {
    return b == 0x26u || b == 0x2Eu || b == 0x36u || b == 0x3Eu ||
           b == 0x64u || b == 0x65u || b == 0x66u || b == 0x67u ||
           b == 0xF0u || b == 0xF2u || b == 0xF3u;
}
bool rex_prefix(std::uint8_t b) noexcept {
    return b >= 0x40u && b <= 0x4Fu;
}
std::uint32_t read_u32_le(const std::uint8_t* p) noexcept {
    return static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8u) |
           (static_cast<std::uint32_t>(p[2]) << 16u) |
           (static_cast<std::uint32_t>(p[3]) << 24u);
}
bool reg_from_code(std::uint8_t code, Reg312& out) noexcept {
    if (code == 4u || code >= static_cast<std::uint8_t>(Reg312::Count)) return false;
    out = static_cast<Reg312>(code);
    return true;
}
void consume_prefixes(const std::uint8_t* bytes, std::size_t size,
                      std::size_t& pos, std::uint8_t& rex, bool& seen) noexcept {
    while (pos < size) {
        const std::uint8_t b = bytes[pos];
        if (legacy_prefix(b)) {
            ++pos;
            seen = true;
            continue;
        }
        if (rex_prefix(b)) {
            rex = b;
            ++pos;
            seen = true;
            continue;
        }
        break;
    }
}
bool hex_nibble(char c, std::uint8_t& out) noexcept {
    if (c >= '0' && c <= '9') {
        out = static_cast<std::uint8_t>(c - '0');
        return true;
    }
    if (c >= 'a' && c <= 'f') {
        out = static_cast<std::uint8_t>(c - 'a' + 10);
        return true;
    }
    if (c >= 'A' && c <= 'F') {
        out = static_cast<std::uint8_t>(c - 'A' + 10);
        return true;
    }
    return false;
}
}
std::int32_t imm_signed_312(std::uint32_t imm_u) noexcept {
    std::int64_t value = static_cast<std::int64_t>(imm_u);
    if (value >= 0x80000000LL) value -= 0x100000000LL;
    return static_cast<std::int32_t>(value);
}
std::uint64_t sign_extend_delta64_312(std::uint32_t imm_u) noexcept {
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(imm_signed_312(imm_u)));
}
std::uint32_t resolve_call_trampoline_rva(std::uint32_t call_end_rva, std::uint32_t imm_u) noexcept {
    return static_cast<std::uint32_t>(call_end_rva + imm_u);
}
std::uint64_t resolve_call_trampoline_va(std::uint64_t call_end_va, std::uint32_t imm_u) noexcept {
    return call_end_va + sign_extend_delta64_312(imm_u);
}
bool decode_hex_312(const char* hex, std::size_t hex_len, std::uint8_t* out,
                    std::size_t cap, std::size_t& out_len) noexcept {
    out_len = 0u;
    if (hex == nullptr || (hex_len & 1u) != 0u) return false;
    const std::size_t bytes = hex_len / 2u;
    if (bytes > cap) return false;
    if (bytes != 0u && out == nullptr) return false;
    for (std::size_t i = 0u; i < bytes; ++i) {
        std::uint8_t hi = 0u;
        std::uint8_t lo = 0u;
        if (!hex_nibble(hex[i * 2u], hi) || !hex_nibble(hex[i * 2u + 1u], lo)) return false;
        out[i] = static_cast<std::uint8_t>((hi << 4u) | lo);
    }
    out_len = bytes;
    return true;
}
bool decode_stub_312(const std::uint8_t* bytes, std::size_t size, DecodedStub312& out) noexcept {
    if (bytes == nullptr || size < 4u) return false;
    DecodedStub312 d;
    std::size_t pos = 0u;
    std::uint8_t rex = 0u;
    bool seen = false;
    consume_prefixes(bytes, size, pos, rex, seen);
    if (pos >= size) return false;
    std::uint8_t op = bytes[pos];
    if (op >= 0x58u && op <= 0x5Fu) {
        const std::uint8_t code = static_cast<std::uint8_t>(
            static_cast<std::uint8_t>(op - 0x58u) | ((rex & 1u) ? 8u : 0u));
        Reg312 r = Reg312::Rax;
        if (!reg_from_code(code, r)) return false;
        d.stage = StageKind312::Pop;
        d.reg = r;
        pos += 1u;
        d.stage_len = static_cast<std::uint8_t>(pos);
    } else if (op == 0x8Bu || op == 0x87u || op == 0x03u || op == 0x33u ||
               op == 0x0Bu || op == 0x13u) {
        if (pos + 4u > size) return false;
        const std::uint8_t modrm = bytes[pos + 1u];
        const std::uint8_t sib = bytes[pos + 2u];
        const std::uint8_t disp = bytes[pos + 3u];
        if ((modrm & 0xC0u) != 0x40u || (modrm & 0x07u) != 0x04u || sib != 0x24u) return false;
        const std::uint8_t code = static_cast<std::uint8_t>(
            ((modrm >> 3u) & 0x07u) | ((rex & 0x04u) ? 8u : 0u));
        Reg312 r = Reg312::Rax;
        if (!reg_from_code(code, r)) return false;
        d.reg = r;
        d.disp = disp;
        if (op == 0x8Bu) {
            d.stage = StageKind312::MovRsp;
        } else if (op == 0x87u) {
            d.stage = StageKind312::XchgRsp;
        } else {
            d.stage = StageKind312::AluRsp;
            if (op == 0x03u) d.alu = AluOp312::Add;
            else if (op == 0x33u) d.alu = AluOp312::Xor;
            else if (op == 0x0Bu) d.alu = AluOp312::Or;
            else d.alu = AluOp312::Adc;
        }
        pos += 4u;
        d.stage_len = static_cast<std::uint8_t>(pos);
    } else {
        return false;
    }
    const std::size_t add_start = pos;
    rex = 0u;
    consume_prefixes(bytes, size, pos, rex, seen);
    if (pos >= size) return false;
    op = bytes[pos];
    if (op == 0x81u) {
        if (pos + 6u > size) return false;
        const std::uint8_t modrm = bytes[pos + 1u];
        if ((modrm & 0xF8u) != 0xC0u) return false;
        const std::uint8_t code = static_cast<std::uint8_t>(
            (modrm & 0x07u) | ((rex & 0x01u) ? 8u : 0u));
        Reg312 add_reg = Reg312::Rax;
        if (!reg_from_code(code, add_reg) || add_reg != d.reg) return false;
        d.family = StubFamily312::AddR64Imm32;
        d.imm_u = read_u32_le(bytes + pos + 2u);
        pos += 6u;
        d.add_len = static_cast<std::uint8_t>(pos - add_start);
    } else if (op == 0x05u) {
        if (pos + 5u > size) return false;
        if (d.reg != Reg312::Rax) return false;
        d.family = StubFamily312::AddRaxR8Imm32;
        d.imm_u = read_u32_le(bytes + pos + 1u);
        pos += 5u;
        d.add_len = static_cast<std::uint8_t>(pos - add_start);
    } else {
        return false;
    }
    const std::size_t jmp_start = pos;
    rex = 0u;
    consume_prefixes(bytes, size, pos, rex, seen);
    if (pos + 2u > size) return false;
    if (bytes[pos] != 0xFFu) return false;
    const std::uint8_t modrm = bytes[pos + 1u];
    if ((modrm & 0xF8u) != 0xE0u) return false;
    const std::uint8_t code = static_cast<std::uint8_t>(
        (modrm & 0x07u) | ((rex & 0x01u) ? 8u : 0u));
    Reg312 jmp_reg = Reg312::Rax;
    if (!reg_from_code(code, jmp_reg) || jmp_reg != d.reg) return false;
    pos += 2u;
    d.jmp_len = static_cast<std::uint8_t>(pos - jmp_start);
    if (pos != size) return false;
    d.total_len = static_cast<std::uint8_t>(pos);
    d.prefix_present = seen;
    out = d;
    return true;
}
bool verify_resolved_312(const ResolvedRecord312& record, DecodedStub312* decoded_out) noexcept {
    if (record.entry_len == 0u || record.entry_len > 12u) return false;
    DecodedStub312 d;
    if (!decode_stub_312(record.bytes, record.entry_len, d)) return false;
    if (d.stage != StageKind312::Pop) return false;
    if (static_cast<std::uint8_t>(d.family) != record.family) return false;
    if (static_cast<std::uint8_t>(d.reg) != record.reg) return false;
    if (d.imm_u != record.imm_u) return false;
    if (record.add_rva != record.entry_rva + d.stage_len) return false;
    if (record.jmp_rva != record.add_rva + d.add_len) return false;
    if (record.end_rva != record.jmp_rva + d.jmp_len) return false;
    if (record.call_end_rva != record.caller_rva + 5u) return false;
    if (resolve_call_trampoline_rva(record.call_end_rva, record.imm_u) != record.target_rva) return false;
    if (decoded_out != nullptr) *decoded_out = d;
    return true;
}
}
