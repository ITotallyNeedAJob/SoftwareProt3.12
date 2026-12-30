#include "x86_to_r008.hpp"
namespace s19 {
namespace {
u8 width_code_for(const intel::DecodedInsn& in) {
    switch (in.size) {
    case intel::osByte: return 0u;
    case intel::osWord: return 1u;
    case intel::osDWord: return 2u;
    case intel::osQWord: return 3u;
    default: return 0xFFu;
    }
}
u8 reg_for(const intel::DecodedInsn& in) {
    for (u32 i = 0u; i < in.op_count && i < 3u; ++i) {
        if ((in.op[i].type & intel::otRegistr) != 0u)
            return static_cast<u8>(in.op[i].registr & 0x0Fu);
    }
    return 0u;
}
bool assign(u16 cmd, u16& out, const char*& cls, const char*& src,
            const char* c, const char* s) {
    u8 dummy_cls = 0u;
    u32 dummy_target = 0u;
    if (!r008::command_class(cmd, dummy_cls, dummy_target)) return false;
    out = cmd;
    cls = c;
    src = s;
    return true;
}
}
bool map_instruction(const intel::DecodedInsn& in, r008::DecodedInsn& out, MapEvidence& ev) {
    out = r008::DecodedInsn{};
    ev = MapEvidence{};
    u16 cmd = 0u;
    const char* cls = "";
    const char* src = "";
    bool mapped = false;
    switch (in.opcode) {
    case 0x00u: case 0x01u: case 0x02u: case 0x03u: case 0x04u: case 0x05u:
        mapped = assign(0x0004u, cmd, cls, src, "ADD", "r008:VC-10"); break;
    case 0x08u: case 0x09u: case 0x0Au: case 0x0Bu: case 0x0Cu: case 0x0Du:
        mapped = assign(0x0041u, cmd, cls, src, "OR", "r008:VC-10"); break;
    case 0x20u: case 0x21u: case 0x22u: case 0x23u: case 0x24u: case 0x25u:
        mapped = assign(0x0006u, cmd, cls, src, "AND", "r008:VC-10"); break;
    case 0x28u: case 0x29u: case 0x2Au: case 0x2Bu: case 0x2Cu: case 0x2Du:
        mapped = assign(0x0013u, cmd, cls, src, "SUB", "r008:VC-10"); break;
    case 0x30u: case 0x31u: case 0x32u: case 0x33u: case 0x34u: case 0x35u:
        mapped = assign(0x0005u, cmd, cls, src, "XOR", "r008:VC-10"); break;
    case 0x83u:
        switch (in.reg3) {
        case 0u: mapped = assign(0x0004u, cmd, cls, src, "ADD-imm8", "r008:VC-10+G1"); break;
        case 1u: mapped = assign(0x0041u, cmd, cls, src, "OR-imm8", "r008:VC-10+G1"); break;
        case 4u: mapped = assign(0x0006u, cmd, cls, src, "AND-imm8", "r008:VC-10+G1"); break;
        case 5u: mapped = assign(0x0013u, cmd, cls, src, "SUB-imm8", "r008:VC-10+G1"); break;
        case 6u: mapped = assign(0x0005u, cmd, cls, src, "XOR-imm8", "r008:VC-10+G1"); break;
        default: return false;
        }
        break;
    case 0xC0u: case 0xC1u: case 0xD0u: case 0xD1u: case 0xD2u: case 0xD3u:
        switch (in.reg3) {
        case 4u: mapped = assign(0x001Cu, cmd, cls, src, "SHL", "r008:VC-10"); break;
        case 5u: mapped = assign(0x001Du, cmd, cls, src, "SHR", "r008:VC-10"); break;
        default: return false;
        }
        break;
    case 0xF6u: case 0xF7u:
        switch (in.reg3) {
        case 0u: mapped = assign(0x0006u, cmd, cls, src, "TEST", "opcode:G3-/0"); break;
        case 2u: mapped = assign(0x003Bu, cmd, cls, src, "NOT", "r008:VC-10+G3"); break;
        case 3u: mapped = assign(0x003Cu, cmd, cls, src, "NEG", "r008:VC-10+G3"); break;
        case 4u: mapped = assign(0x0040u, cmd, cls, src, "MUL", "opcode:G3-/4"); break;
        case 5u: mapped = assign(0x003Eu, cmd, cls, src, "IMUL", "opcode:G3-/5"); break;
        case 6u: mapped = assign(0x003Du, cmd, cls, src, "DIV", "opcode:G3-/6"); break;
        case 7u: mapped = assign(0x003Fu, cmd, cls, src, "IDIV", "opcode:G3-/7"); break;
        default: return false;
        }
        break;
    case 0xFEu: case 0xFFu:
        switch (in.reg3) {
        case 0u: mapped = assign(0x0008u, cmd, cls, src, "INC", "opcode:G5-/0"); break;
        case 1u: mapped = assign(0x0009u, cmd, cls, src, "DEC", "opcode:G5-/1"); break;
        case 2u: mapped = assign(0x004Cu, cmd, cls, src, "CALL-indirect", "opcode:G5-/2"); break;
        case 4u: mapped = assign(0x004Du, cmd, cls, src, "JMP-indirect", "opcode:G5-/4"); break;
        case 5u: mapped = assign(0x004Du, cmd, cls, src, "JMP-far", "opcode:G5-/5"); break;
        default: return false;
        }
        break;
    case 0xC6u: case 0xC7u:
        if (in.reg3 == 0u)
            mapped = assign(0x0003u, cmd, cls, src, "MOV-imm", "opcode:C6C7-/0");
        break;
    default:
        if (in.map == 1u && in.opcode >= 0xC8u && in.opcode <= 0xCFu)
            mapped = assign(0x0010u, cmd, cls, src, "BSWAP", "r008:VC-10");
        break;
    }
    if (!mapped) return false;
    const u8 wc = width_code_for(in);
    if (wc == 0xFFu) return false;
    out.command_id = cmd;
    out.operand_flags = static_cast<u16>((in.prefixes & 0x0Fu) | (in.reg3 << 4u));
    out.reg = reg_for(in);
    out.width_code = wc;
    out.has_immediate = in.imm_size != 0u;
    out.immediate = out.has_immediate ? in.imm : 0u;
    ev.command_id = cmd;
    ev.opcode_class = cls;
    ev.source = src;
    ev.confidence = "evidence-backed";
    return true;
}
FrontendResult map_bytes(const std::vector<u8>& bytes, u64 base, intel::CpuMode mode) {
    FrontendResult result{};
    result.ok = false;
    result.consumed = 0u;
    result.rejected_opcode = 0u;
    result.rejected_type = 0u;
    intel::IntelEngine engine(mode);
    std::size_t pos = 0u;
    while (pos < bytes.size()) {
        intel::DecodedInsn ins;
        if (engine.decode(bytes.data() + pos, bytes.size() - pos, base + pos, ins) != intel::DecodeError::Ok) {
            result.commands.clear();
            result.evidence.clear();
            result.addresses.clear();
            result.consumed = 0u;
            result.rejected_opcode = bytes[pos];
            result.rejected_type = 0xFFFFu;
            return result;
        }
        r008::DecodedInsn out;
        MapEvidence ev;
        if (!map_instruction(ins, out, ev)) {
            result.commands.clear();
            result.evidence.clear();
            result.addresses.clear();
            result.consumed = 0u;
            result.rejected_opcode = ins.opcode;
            result.rejected_type = static_cast<u16>(ins.type);
            return result;
        }
        result.commands.push_back(out);
        result.evidence.push_back(ev);
        result.addresses.push_back(base + pos);
        pos += ins.length();
        if (pos <= result.consumed) {
            result.commands.clear();
            result.evidence.clear();
            result.addresses.clear();
            result.consumed = 0u;
            result.rejected_opcode = bytes[pos - 1u];
            result.rejected_type = 0xFFFEu;
            return result;
        }
        result.consumed = pos;
    }
    result.ok = !result.commands.empty();
    return result;
}
}
