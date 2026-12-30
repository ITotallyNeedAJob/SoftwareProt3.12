#include <string>
#include "dwarf_parser.hpp"
#include <cstring>
#include <limits>
namespace vmpfile {
namespace {
EncodedData ed_from_view(View v, std::uint64_t address, unsigned pointer_size) {
    EncodedData ed(address, pointer_size);
    ed.assign(v.ptr(), v.ptr() + v.size());
    return ed;
}
}
void EncodedData::read(void *buf, std::size_t count, std::size_t *pos) const {
    if (*pos + count > size()) throw std::runtime_error("buffer index out of bounds");
    std::memcpy(buf, data() + *pos, count);
    *pos += count;
}
std::uint8_t EncodedData::read_byte(std::size_t *pos) const {
    std::uint8_t res; read(&res, sizeof(res), pos); return res;
}
std::uint16_t EncodedData::read_word(std::size_t *pos) const {
    std::uint16_t res; read(&res, sizeof(res), pos); return res;
}
std::uint32_t EncodedData::read_dword(std::size_t *pos) const {
    std::uint32_t res; read(&res, sizeof(res), pos); return res;
}
std::uint64_t EncodedData::read_qword(std::size_t *pos) const {
    std::uint64_t res; read(&res, sizeof(res), pos); return res;
}
std::uint64_t EncodedData::read_uleb128(std::size_t *pos) const {
    std::uint64_t result = 0, slice;
    int bit = 0;
    std::uint8_t byte;
    do {
        byte = read_byte(pos);
        slice = byte & 0x7f;
        if (bit > 63) throw std::runtime_error("uleb128 too big for uint64");
        result |= slice << bit;
        bit += 7;
    } while (byte & 0x80);
    return result;
}
std::int64_t EncodedData::read_sleb128(std::size_t *pos) const {
    std::int64_t result = 0;
    int bit = 0;
    std::uint8_t byte;
    do {
        byte = read_byte(pos);
        result |= static_cast<std::int64_t>(byte & 0x7f) << bit;
        bit += 7;
    } while (byte & 0x80);
    if ((byte & 0x40) != 0 && bit < 64)
        result |= static_cast<std::int64_t>(~0ull << bit);
    return result;
}
std::string EncodedData::read_string(std::size_t *pos) const {
    std::string res;
    for (;;) {
        const char c = static_cast<char>(read_byte(pos));
        if (c == '\0') break;
        res.push_back(c);
    }
    return res;
}
std::uint32_t EncodedData::read_unsigned(std::size_t *pos) const {
    static const std::uint32_t len_tab[0x10] = {
        1, 2, 1, 3, 1, 2, 1, 4, 1, 2, 1, 3, 1, 2, 1, 5
    };
    const std::uint8_t c = at(*pos) & 0xf;
    std::size_t size = len_tab[c];
    *pos += size;
    std::uint32_t res = 0;
    bool need_shift = true;
    if (size > 4) { size = 4; need_shift = false; }
    read(&res, size, pos);
    if (need_shift) res >>= len_tab[c];
    return res;
}
std::uint64_t EncodedData::read_encoding(std::uint8_t encoding, std::size_t *pos) const {
    std::uint64_t base = 0;
    switch (encoding & 0x70) {
    case kEhPePcrel: base = address_ + *pos; break;
    case kEhPeDatarel: base = address_; break;
    default: break;
    }
    switch (encoding & 0x0f) {
    case kEhPeAbsptr:
        if (pointer_size_ == 4) return base + static_cast<std::int32_t>(read_dword(pos));
        if (pointer_size_ == 8) return base + static_cast<std::int64_t>(read_qword(pos));
        break;
    case kEhPeUleb128: return base + read_uleb128(pos);
    case kEhPeSleb128: return base + read_sleb128(pos);
    case kEhPeUdata2: return base + read_word(pos);
    case kEhPeSdata2: return base + static_cast<std::int16_t>(read_word(pos));
    case kEhPeUdata4: return base + read_dword(pos);
    case kEhPeSdata4: return base + static_cast<std::int32_t>(read_dword(pos));
    case kEhPeUdata8: return base + read_qword(pos);
    case kEhPeSdata8: return base + static_cast<std::int64_t>(read_qword(pos));
    }
    throw std::runtime_error("Invalid encoding");
}
void EncodedData::write_uleb128(std::uint64_t value) {
    std::uint8_t byte;
    do {
        byte = static_cast<std::uint8_t>(value & 0x7f);
        value >>= 7;
        if (value) byte |= 0x80;
        push_back(byte);
    } while (byte & 0x80);
}
void EncodedData::write_sleb128(std::int64_t value) {
    const bool is_neg = value < 0;
    std::uint8_t byte;
    bool more;
    do {
        byte = static_cast<std::uint8_t>(value & 0x7f);
        value >>= 7;
        more = is_neg ? ((value != -1) || ((byte & 0x40) == 0))
                      : ((value != 0) || ((byte & 0x40) != 0));
        if (more) byte |= 0x80;
        push_back(byte);
    } while (more);
}
void EncodedData::write_string(const std::string &str) { write(str.c_str(), str.size() + 1); }
void EncodedData::write_byte(std::uint8_t value) { push_back(value); }
void EncodedData::write_word(std::uint16_t value) { write(&value, sizeof(value)); }
void EncodedData::write_dword(std::uint32_t value) { write(&value, sizeof(value)); }
void EncodedData::write_qword(std::uint64_t value) { write(&value, sizeof(value)); }
void EncodedData::write(const void *buf, std::size_t count) {
    const std::uint8_t *p = static_cast<const std::uint8_t *>(buf);
    insert(end(), p, p + count);
}
void EncodedData::write_encoding(std::uint8_t encoding, std::uint64_t value) {
    switch (encoding & 0x70) {
    case kEhPePcrel: value -= address_ + size(); break;
    case kEhPeDatarel: value -= address_; break;
    default: break;
    }
    switch (encoding & 0x0f) {
    case kEhPeAbsptr:
        if (pointer_size_ == 4) { write_dword(static_cast<std::uint32_t>(value)); return; }
        if (pointer_size_ == 8) { write_qword(value); return; }
        break;
    case kEhPeUleb128: write_uleb128(value); return;
    case kEhPeSleb128: write_sleb128(static_cast<std::int64_t>(value)); return;
    case kEhPeUdata2: case kEhPeSdata2: write_word(static_cast<std::uint16_t>(value)); return;
    case kEhPeUdata4: case kEhPeSdata4: write_dword(static_cast<std::uint32_t>(value)); return;
    case kEhPeUdata8: case kEhPeSdata8: write_qword(value); return;
    }
    throw std::runtime_error("Invalid encoding");
}
std::size_t EncodedData::encoding_size(std::uint8_t encoding) const {
    switch (encoding & 0x0f) {
    case kEhPeAbsptr: return pointer_size_ == 4 ? 4 : 8;
    case kEhPeUdata2: case kEhPeSdata2: return 2;
    case kEhPeUdata4: case kEhPeSdata4: return 4;
    case kEhPeUdata8: case kEhPeSdata8: return 8;
    }
    throw std::runtime_error("Invalid encoding");
}
EhFrame parse_eh_frame(View section, std::uint64_t section_address,
                       unsigned pointer_size, bool little, bool debug_frame) {
    EhFrame result;
    std::size_t pos = 0;
    while (pos + 4 <= section.size()) {
        const std::uint32_t length32 = section.u32(pos, little);
        std::uint64_t length = length32;
        std::size_t field_size = 4;
        std::size_t body = pos + 4;
        if (length32 == 0xffffffffu) {
            if (body + 8 > section.size()) break;
            length = section.u64(body, little);
            field_size = 8;
            body += 8;
        } else if (length32 == 0) {
            break;
        }
        if (length == 0 || length > section.size() - body) break;
        const std::size_t next = body + static_cast<std::size_t>(length);
        const std::uint64_t cie_id = field_size == 4
            ? section.u32(body, little) : section.u64(body, little);
        const std::uint64_t cie_marker = debug_frame ? 0xffffffffull : 0ull;
        if (cie_id == cie_marker) {
            std::size_t p = body + field_size;
            CommonInformationEntry cie;
            cie.version = section.u8(p++);
            if (cie.version != 1 && cie.version != 3 && cie.version != 4) { pos = next; continue; }
            cie.augmentation = section.cstr(p, 128);
            p += cie.augmentation.size() + 1;
            cie.code_alignment_factor = static_cast<std::uint64_t>(
                ed_from_view(section, 0, pointer_size)
                    .read_uleb128(&p));
            cie.data_alignment_factor = static_cast<std::uint64_t>(
                ed_from_view(section, 0, pointer_size)
                    .read_sleb128(&p));
            cie.return_address_register = section.u8(p++);
            if (!cie.augmentation.empty() && cie.augmentation[0] == 'z') {
                EncodedData ed = ed_from_view(section, 0, pointer_size);
                const std::uint64_t aug_len = ed.read_uleb128(&p);
                const std::size_t aug_end = p + static_cast<std::size_t>(aug_len);
                for (std::size_t k = 1; k < cie.augmentation.size() && p < aug_end; ++k) {
                    switch (cie.augmentation[k]) {
                    case 'L':
                        cie.lsda_encoding = section.u8(p++);
                        break;
                    case 'P': {
                        cie.personality_encoding = section.u8(p++);
                        EncodedData pe(section_address + p, pointer_size);
                        pe.assign(section.ptr() + p, section.ptr() + next);
                        std::size_t q = 0;
                        cie.personality_routine = pe.read_encoding(cie.personality_encoding, &q);
                        p += q;
                        break;
                    }
                    case 'R':
                        cie.fde_encoding = section.u8(p++);
                        break;
                    case 'S':
                        break;
                    default: break;
                    }
                }
                p = aug_end;
            }
            if (cie.version == 1) {
                cie.initial_instructions.assign(section.ptr() + p, section.ptr() + next);
            } else {
                EncodedData ed = ed_from_view(section, 0, pointer_size);
                const std::uint64_t count = ed.read_uleb128(&p);
                cie.initial_instructions.assign(section.ptr() + p, section.ptr() + next);
                (void)count;
            }
            result.cies.push_back(cie);
            result.cie_offsets.push_back(pos);
        } else {
            FrameDescriptionEntry fde;
            fde.cie = nullptr;
            if (cie_id <= body) {
                const std::size_t cie_pos = body - static_cast<std::size_t>(cie_id);
                for (std::size_t i = 0; i < result.cie_offsets.size(); ++i)
                    if (result.cie_offsets[i] == cie_pos) {
                        fde.cie = &result.cies[i];
                        break;
                    }
            }
            std::size_t p = body + field_size;
            EncodedData ed(section_address + p, pointer_size);
            ed.assign(section.ptr() + p, section.ptr() + next);
            std::size_t q = 0;
            const std::uint8_t enc = fde.cie ? fde.cie->fde_encoding : 0;
            fde.initial_location = ed.read_encoding(enc, &q);
            fde.address_range = ed.read_encoding(static_cast<std::uint8_t>(enc & 0x0f), &q);
            p += q;
            if (fde.cie && !fde.cie->augmentation.empty() &&
                fde.cie->augmentation[0] == 'z') {
                EncodedData la = ed_from_view(section, 0, pointer_size);
                const std::uint64_t aug_len = la.read_uleb128(&p);
                p += static_cast<std::size_t>(aug_len);
            }
            fde.instructions.assign(section.ptr() + p, section.ptr() + next);
            result.fdes.push_back(fde);
        }
        pos = next;
    }
    return result;
}
EhFrame clone_eh_frame(const EhFrame &src) {
    EhFrame out = src;
    return out;
}
void rebase_eh_frame(EhFrame &frame, std::uint64_t delta_base) {
    for (std::size_t i = 0; i < frame.cies.size(); ++i)
        frame.cies[i].rebase(delta_base);
}
bool DwarfParser::parse_instructions(const std::vector<std::uint8_t> &instructions,
                                     const CommonInformationEntry &cie,
                                     PrologInfo &info, std::size_t *end_pos) {
    EncodedData data;
    data.write(instructions.data(), instructions.size());
    std::uint64_t reg, reg2, length;
    std::uint64_t code_offset = 0;
    std::int64_t offset;
    const PrologInfo initial_state = info;
    std::size_t pos = 0;
    try {
        while (pos < data.size()) {
            const std::uint8_t opcode = data.read_byte(&pos);
            std::uint8_t operand;
            switch (opcode) {
            case kCfaNop: break;
            case kCfaSetLoc: code_offset = data.read_encoding(cie.fde_encoding, &pos); break;
            case kCfaAdvanceLoc1: code_offset += data.read_byte(&pos) * cie.code_alignment_factor; break;
            case kCfaAdvanceLoc2: code_offset += data.read_word(&pos) * cie.code_alignment_factor; break;
            case kCfaAdvanceLoc4: code_offset += data.read_dword(&pos) * cie.code_alignment_factor; break;
            case kCfaOffsetExtended:
                reg = data.read_uleb128(&pos);
                offset = static_cast<std::int64_t>(data.read_uleb128(&pos)) *
                         static_cast<std::int64_t>(cie.data_alignment_factor);
                if (reg >= kMaxRegisterNumber) return false;
                if (info.saved_registers[reg].location != kRegisterUnused)
                    info.register_saved_more_than_once = true;
                info.saved_registers[reg].location = kRegisterInCfa;
                info.saved_registers[reg].value = offset;
                break;
            case kCfaRestoreExtended:
                reg = data.read_uleb128(&pos);
                if (reg >= kMaxRegisterNumber) return false;
                info.saved_registers[reg] = initial_state.saved_registers[reg];
                break;
            case kCfaUndefined:
                reg = data.read_uleb128(&pos);
                if (reg >= kMaxRegisterNumber) return false;
                info.saved_registers[reg].location = kRegisterUnused;
                break;
            case kCfaSameValue:
                reg = data.read_uleb128(&pos);
                if (reg >= kMaxRegisterNumber) return false;
                info.saved_registers[reg].location = kRegisterUnused;
                info.same_value_used = true;
                break;
            case kCfaRegister:
                reg = data.read_uleb128(&pos);
                reg2 = data.read_uleb128(&pos);
                if (reg >= kMaxRegisterNumber || reg2 >= kMaxRegisterNumber) return false;
                info.saved_registers[reg].location = kRegisterInRegister;
                info.saved_registers[reg].value = static_cast<std::int64_t>(reg2);
                info.registers_in_other_registers = true;
                break;
            case kCfaRememberState: break;
            case kCfaRestoreState: break;
            case kCfaDefCfa:
                reg = data.read_uleb128(&pos);
                offset = static_cast<std::int64_t>(data.read_uleb128(&pos));
                if (reg >= kMaxRegisterNumber) return false;
                info.cfa_register = static_cast<std::uint32_t>(reg);
                info.cfa_register_offset = static_cast<std::int32_t>(offset);
                if (offset > 0x80000000) info.cfa_offset_was_negative = true;
                break;
            case kCfaDefCfaRegister:
                reg = data.read_uleb128(&pos);
                if (reg >= kMaxRegisterNumber) return false;
                info.cfa_register = static_cast<std::uint32_t>(reg);
                break;
            case kCfaDefCfaOffset:
                info.cfa_register_offset = static_cast<std::int32_t>(data.read_uleb128(&pos));
                info.code_offset_at_stack_decrement = static_cast<std::uint32_t>(code_offset);
                break;
            case kCfaDefCfaExpression:
                info.cfa_register = 0;
                info.cfa_expression = static_cast<std::int64_t>(pos);
                length = data.read_uleb128(&pos);
                pos += static_cast<std::size_t>(length);
                break;
            case kCfaExpression:
                reg = data.read_uleb128(&pos);
                if (reg >= kMaxRegisterNumber) return false;
                info.saved_registers[reg].location = kRegisterAtExpression;
                info.saved_registers[reg].value = static_cast<std::int64_t>(pos);
                length = data.read_uleb128(&pos);
                pos += static_cast<std::size_t>(length);
                break;
            case kCfaOffsetExtendedSf:
                reg = data.read_uleb128(&pos);
                offset = data.read_sleb128(&pos) *
                         static_cast<std::int64_t>(cie.data_alignment_factor);
                if (reg >= kMaxRegisterNumber) return false;
                if (info.saved_registers[reg].location != kRegisterUnused)
                    info.register_saved_more_than_once = true;
                info.saved_registers[reg].location = kRegisterInCfa;
                info.saved_registers[reg].value = offset;
                break;
            case kCfaDefCfaSf:
                reg = data.read_uleb128(&pos);
                offset = data.read_sleb128(&pos) *
                         static_cast<std::int64_t>(cie.data_alignment_factor);
                if (reg >= kMaxRegisterNumber) return false;
                info.cfa_register = static_cast<std::uint32_t>(reg);
                info.cfa_register_offset = static_cast<std::int32_t>(offset);
                break;
            case kCfaDefCfaOffsetSf:
                info.cfa_register_offset = static_cast<std::int32_t>(
                    data.read_sleb128(&pos) * static_cast<std::int64_t>(cie.data_alignment_factor));
                info.code_offset_at_stack_decrement = static_cast<std::uint32_t>(code_offset);
                break;
            case kCfaValOffset:
                reg = data.read_uleb128(&pos);
                offset = static_cast<std::int64_t>(data.read_uleb128(&pos)) *
                         static_cast<std::int64_t>(cie.data_alignment_factor);
                if (reg >= kMaxRegisterNumber) return false;
                info.saved_registers[reg].location = kRegisterOffsetFromCfa;
                info.saved_registers[reg].value = offset;
                break;
            case kCfaValOffsetSf:
                reg = data.read_uleb128(&pos);
                offset = data.read_sleb128(&pos) *
                         static_cast<std::int64_t>(cie.data_alignment_factor);
                if (reg >= kMaxRegisterNumber) return false;
                info.saved_registers[reg].location = kRegisterOffsetFromCfa;
                info.saved_registers[reg].value = offset;
                break;
            case kCfaValExpression:
                reg = data.read_uleb128(&pos);
                if (reg >= kMaxRegisterNumber) return false;
                info.saved_registers[reg].location = kRegisterIsExpression;
                info.saved_registers[reg].value = static_cast<std::int64_t>(pos);
                length = data.read_uleb128(&pos);
                pos += static_cast<std::size_t>(length);
                break;
            case kCfaGnuArgsSize:
                info.sp_extra_arg_size = static_cast<std::uint32_t>(data.read_uleb128(&pos));
                break;
            case kCfaGnuNegativeOffsetExtended:
                reg = data.read_uleb128(&pos);
                if (reg >= kMaxRegisterNumber) return false;
                offset = static_cast<std::int64_t>(data.read_uleb128(&pos)) *
                         static_cast<std::int64_t>(cie.data_alignment_factor);
                if (info.saved_registers[reg].location != kRegisterUnused)
                    info.register_saved_more_than_once = true;
                info.saved_registers[reg].location = kRegisterInCfa;
                info.saved_registers[reg].value = -offset;
                break;
            default:
                operand = opcode & 0x3f;
                switch (opcode & 0xc0) {
                case kCfaOffset:
                    if (operand >= kMaxRegisterNumber) return false;
                    offset = static_cast<std::int64_t>(data.read_uleb128(&pos)) *
                             static_cast<std::int64_t>(cie.data_alignment_factor);
                    info.saved_registers[operand].location = kRegisterInCfa;
                    info.saved_registers[operand].value = offset;
                    break;
                case kCfaAdvanceLoc:
                    code_offset += operand * cie.code_alignment_factor;
                    break;
                case kCfaRestore:
                    if (operand >= kMaxRegisterNumber) return false;
                    info.saved_registers[operand] = initial_state.saved_registers[operand];
                    break;
                default: return false;
                }
                break;
            }
        }
    } catch (const std::runtime_error &) {
        return false;
    }
    if (end_pos) *end_pos = pos;
    return true;
}
std::uint32_t DwarfParser::get_rbp_encoded_register(std::uint32_t reg,
                                                    std::int32_t delta, bool &failure) {
    if (delta < 0 || delta > 32) { failure = true; return 0; }
    const unsigned slot = static_cast<unsigned>(delta) / 8;
    switch (reg) {
    case kX64Rbx: return 1u << (slot * 3);
    case kX64R12: return 2u << (slot * 3);
    case kX64R13: return 3u << (slot * 3);
    case kX64R14: return 4u << (slot * 3);
    case kX64R15: return 5u << (slot * 3);
    default: failure = true; return 0;
    }
}
std::uint32_t DwarfParser::get_ebp_encoded_register(std::uint32_t reg,
                                                    std::int32_t delta, bool &failure) {
    if (delta < 0 || delta > 16) { failure = true; return 0; }
    const unsigned slot = static_cast<unsigned>(delta) / 4;
    switch (reg) {
    case kX86Ebx: return 1u << (slot * 3);
    case kX86Ecx: return 2u << (slot * 3);
    case kX86Edx: return 3u << (slot * 3);
    case kX86Edi: return 4u << (slot * 3);
    case kX86Esi: return 5u << (slot * 3);
    default: failure = true; return 0;
    }
}
std::uint32_t DwarfParser::create_compact_encoding(
    const CommonInformationEntry &cie,
    const std::vector<std::uint8_t> &fde_instructions,
    std::uint64_t start, unsigned pointer_size, bool little,
    const std::function<bool(std::uint64_t, std::uint32_t &)> &code_reader) {
    PrologInfo info;
    if (parse_instructions(cie.initial_instructions, cie, info) &&
        parse_instructions(fde_instructions, cie, info)) {
        return pointer_size == 4
            ? create_x32(cie, start, info, pointer_size, little, code_reader)
            : create_x64(cie, start, info, pointer_size, little, code_reader);
    }
    return kUnwindX8664Dwarf;
}
std::uint32_t DwarfParser::create_x64(const CommonInformationEntry &,
    std::uint64_t start, PrologInfo &p, unsigned, bool little,
    const std::function<bool(std::uint64_t, std::uint32_t &)> &code_reader) {
    if (p.register_saved_twice_in_cie == kX64RetAddr) return kUnwindX8664Dwarf;
    if (p.register_saved_more_than_once || p.cfa_offset_was_negative ||
        p.sp_extra_arg_size != 0 || p.same_value_used) return kUnwindX8664Dwarf;
    const bool rbp_frame = p.cfa_register == kX64Rbp && p.cfa_register_offset == 16 &&
        p.saved_registers[kX64Rbp].location == kRegisterInCfa &&
        p.saved_registers[kX64Rbp].value == -16;
    const bool rsp_frame = p.cfa_register == kX64Rsp;
    if (!rbp_frame && !rsp_frame) return kUnwindX8664Dwarf;
    int count = 0;
    bool saved[6] = {};
    for (std::uint32_t i = 0; i < 64; ++i) {
        if (p.saved_registers[i].location == kRegisterUnused) continue;
        if (p.saved_registers[i].location != kRegisterInCfa) return kUnwindX8664Dwarf;
        switch (i) {
        case kX64Rbx: saved[0] = true; ++count; break;
        case kX64R12: saved[1] = true; ++count; break;
        case kX64R13: saved[2] = true; ++count; break;
        case kX64R14: saved[3] = true; ++count; break;
        case kX64R15: saved[4] = true; ++count; break;
        case kX64Rbp: saved[5] = true; ++count; break;
        case kX64RetAddr: break;
        default: return kUnwindX8664Dwarf;
        }
    }
    const std::int64_t off[6] = {
        p.saved_registers[kX64Rbx].value, p.saved_registers[kX64R12].value,
        p.saved_registers[kX64R13].value, p.saved_registers[kX64R14].value,
        p.saved_registers[kX64R15].value, p.saved_registers[kX64Rbp].value
    };
    std::uint32_t encoding = 0;
    if (rbp_frame) {
        encoding = kUnwindX8664RbpFrame;
        std::int64_t furthest = 0;
        for (int i = 0; i < 6; ++i)
            if (saved[i] && off[i] < furthest) furthest = off[i];
        if (furthest == 0) return encoding;
        const std::int64_t encodedOffset = (furthest + 16) / -8;
        if (encodedOffset > 255) return kUnwindX8664Dwarf;
        encoding |= static_cast<std::uint32_t>(encodedOffset) << 16;
        bool failure = false;
        for (int i = 0; i < 5; ++i)
            if (saved[i])
                encoding |= get_rbp_encoded_register(kX64Rbx + i,
                    static_cast<std::int32_t>(off[i] - furthest), failure);
        return failure ? kUnwindX8664Dwarf : encoding;
    }
    encoding = kUnwindX8664StackImmd;
    std::uint64_t stack_value = static_cast<std::uint64_t>(p.cfa_register_offset) / 8;
    std::uint32_t stack_adjust = 0;
    if (stack_value > 0xffu) {
        if (p.code_offset_at_stack_decrement == 0) return kUnwindX8664Dwarf;
        const std::uint64_t ins = start + p.code_offset_at_stack_decrement - 4;
        std::uint32_t decrement = 0;
        if (!code_reader || !code_reader(ins, decrement)) return kUnwindX8664Dwarf;
        stack_adjust = static_cast<std::uint32_t>(
            (p.cfa_register_offset - static_cast<std::int32_t>(decrement)) / 8);
        stack_value = ins - start;
        if (stack_adjust > 7) return kUnwindX8664Dwarf;
        encoding = kUnwindX8664StackInd;
    }
    int registers[6] = {};
    const int order[6] = { kX64R15, kX64R14, kX64R13, kX64R12, kX64Rbx, kX64Rbp };
    for (int i = 0; i < 6; ++i) {
        const std::int64_t o = p.saved_registers[order[i]].value;
        if (p.saved_registers[order[i]].location == kRegisterUnused) continue;
        if (o < -56) return kUnwindX8664Dwarf;
        registers[(o + 56) / 8] = i + 1;
    }
    for (int i = 0; i < count; ++i)
        if (registers[5 - i] == 0) return kUnwindX8664Dwarf;
    int renum[6] = {};
    for (int i = 6 - count; i < 6; ++i) {
        int countless = 0;
        for (int j = 6 - count; j < i; ++j)
            if (registers[j] < registers[i]) ++countless;
        renum[i] = registers[i] - countless - 1;
    }
    std::uint32_t permutation = 0;
    switch (count) {
    case 6: permutation = 120u*renum[0] + 24u*renum[1] + 6u*renum[2] + 2u*renum[3] + renum[4]; break;
    case 5: permutation = 120u*renum[1] + 24u*renum[2] + 6u*renum[3] + 2u*renum[4] + renum[5]; break;
    case 4: permutation = 60u*renum[2] + 12u*renum[3] + 3u*renum[4] + renum[5]; break;
    case 3: permutation = 20u*renum[3] + 4u*renum[4] + renum[5]; break;
    case 2: permutation = 5u*renum[4] + renum[5]; break;
    case 1: permutation = static_cast<std::uint32_t>(renum[5]); break;
    default: break;
    }
    encoding |= static_cast<std::uint32_t>(stack_value) << 16;
    encoding |= stack_adjust << 13;
    encoding |= static_cast<std::uint32_t>(count) << 10;
    encoding |= permutation;
    (void)little;
    return encoding;
}
std::uint32_t DwarfParser::create_x32(const CommonInformationEntry &,
    std::uint64_t start, PrologInfo &p, unsigned, bool little,
    const std::function<bool(std::uint64_t, std::uint32_t &)> &code_reader) {
    if (p.register_saved_twice_in_cie == kX86RetAddr) return kUnwindX8664Dwarf;
    if (p.register_saved_more_than_once || p.sp_extra_arg_size != 0 ||
        p.same_value_used) return kUnwindX86Dwarf;
    const bool ebp_frame = p.cfa_register == kX86Ebp && p.cfa_register_offset == 8 &&
        p.saved_registers[kX86Ebp].location == kRegisterInCfa &&
        p.saved_registers[kX86Ebp].value == -8;
    const bool esp_frame = p.cfa_register == kX86Esp;
    if (!ebp_frame && !esp_frame) return kUnwindX86Dwarf;
    int count = 0;
    bool saved[6] = {};
    const int order[6] = { kX86Ebx, kX86Ecx, kX86Edx, kX86Esi, kX86Edi, kX86Ebp };
    for (std::uint32_t i = 0; i < 64; ++i) {
        if (p.saved_registers[i].location == kRegisterUnused) continue;
        if (p.saved_registers[i].location != kRegisterInCfa) return kUnwindX86Dwarf;
        bool ok = false;
        for (int k = 0; k < 6; ++k)
            if (i == static_cast<std::uint32_t>(order[k])) { saved[k] = true; ok = true; ++count; break; }
        if (!ok && i != kX86RetAddr) return kUnwindX86Dwarf;
    }
    const std::int32_t off[6] = {
        static_cast<std::int32_t>(p.saved_registers[kX86Ebx].value),
        static_cast<std::int32_t>(p.saved_registers[kX86Ecx].value),
        static_cast<std::int32_t>(p.saved_registers[kX86Edx].value),
        static_cast<std::int32_t>(p.saved_registers[kX86Esi].value),
        static_cast<std::int32_t>(p.saved_registers[kX86Edi].value),
        static_cast<std::int32_t>(p.saved_registers[kX86Ebp].value)
    };
    std::uint32_t encoding = 0;
    if (ebp_frame) {
        encoding = kUnwindX86EbpFrame;
        std::int32_t furthest = 0;
        for (int i = 0; i < 6; ++i)
            if (saved[i] && off[i] < furthest) furthest = off[i];
        if (furthest == 0) return encoding;
        const std::int32_t encodedOffset = (furthest + 8) / -4;
        if (encodedOffset > 255) return kUnwindX86Dwarf;
        encoding |= static_cast<std::uint32_t>(encodedOffset) << 16;
        bool failure = false;
        for (int i = 0; i < 5; ++i)
            if (saved[i])
                encoding |= get_ebp_encoded_register(order[i], off[i] - furthest, failure);
        return failure ? kUnwindX86Dwarf : encoding;
    }
    encoding = kUnwindX86StackImmd;
    std::uint64_t stack_value = static_cast<std::uint64_t>(p.cfa_register_offset) / 4;
    std::uint32_t stack_adjust = 0;
    if (stack_value > 0xffu) {
        const std::uint64_t ins = start + p.code_offset_at_stack_decrement - 4;
        std::uint32_t decrement = 0;
        if (!code_reader || !code_reader(ins, decrement)) return kUnwindX8664Dwarf;
        stack_adjust = static_cast<std::uint32_t>(
            (p.cfa_register_offset - static_cast<std::int32_t>(decrement)) / 4);
        stack_value = ins - start;
        if (stack_adjust > 7) return kUnwindX86Dwarf;
        encoding = kUnwindX86StackInd;
    }
    int registers[6] = {};
    const int x86_encoding[6] = { 1, 2, 3, 5, 4, 6 };
    for (int i = 0; i < 6; ++i) {
        if (!saved[i]) continue;
        if (off[i] < -28) return kUnwindX86Dwarf;
        registers[(off[i] + 28) / 4] = x86_encoding[i];
    }
    for (int i = 0; i < count; ++i)
        if (registers[5 - i] == 0) return kUnwindX86Dwarf;
    int renum[6] = {};
    for (int i = 6 - count; i < 6; ++i) {
        int countless = 0;
        for (int j = 6 - count; j < i; ++j)
            if (registers[j] < registers[i]) ++countless;
        renum[i] = registers[i] - countless - 1;
    }
    std::uint32_t permutation = 0;
    switch (count) {
    case 6: permutation = 120u*renum[0] + 24u*renum[1] + 6u*renum[2] + 2u*renum[3] + renum[4]; break;
    case 5: permutation = 120u*renum[1] + 24u*renum[2] + 6u*renum[3] + 2u*renum[4] + renum[5]; break;
    case 4: permutation = 60u*renum[2] + 12u*renum[3] + 3u*renum[4] + renum[5]; break;
    case 3: permutation = 20u*renum[3] + 4u*renum[4] + renum[5]; break;
    case 2: permutation = 5u*renum[4] + renum[5]; break;
    case 1: permutation = static_cast<std::uint32_t>(renum[5]); break;
    default: break;
    }
    encoding |= static_cast<std::uint32_t>(stack_value) << 16;
    encoding |= stack_adjust << 13;
    encoding |= static_cast<std::uint32_t>(count) << 10;
    encoding |= permutation;
    (void)little;
    return encoding;
}
}
