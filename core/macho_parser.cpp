#include <string>
#include "macho_parser.hpp"
#include <algorithm>
#include <cstring>
namespace vmpfile {
namespace {
const std::uint32_t kMaxCommands = 65535;
const std::uint32_t kMaxSections = 65535;
const std::uint32_t kMaxSymbols = 1u << 22;
const std::uint32_t kMaxOps = 1u << 22;
const std::uint32_t kMaxDylibs = 4096;
std::uint64_t uleb(const View &v, std::uint32_t offset, std::uint32_t *used) {
    std::uint64_t result = 0;
    unsigned shift = 0;
    std::uint32_t pos = offset;
    for (;;) {
        const std::uint8_t b = v.u8(pos++);
        if (shift < 64) result |= static_cast<std::uint64_t>(b & 0x7fu) << shift;
        shift += 7;
        if (!(b & 0x80u)) break;
        if (shift >= 70) throw ParseError("ULEB128 too large");
    }
    if (used) *used = pos - offset;
    return result;
}
std::int64_t sleb(const View &v, std::uint32_t offset, std::uint32_t *used) {
    std::uint64_t result = 0;
    unsigned shift = 0;
    std::uint32_t pos = offset;
    std::uint8_t b = 0;
    for (;;) {
        b = v.u8(pos++);
        if (shift < 64) result |= static_cast<std::uint64_t>(b & 0x7fu) << shift;
        shift += 7;
        if (!(b & 0x80u)) break;
        if (shift >= 70) throw ParseError("SLEB128 too large");
    }
    if ((b & 0x40u) && shift < 64) result |= ~0ull << shift;
    if (used) *used = pos - offset;
    return static_cast<std::int64_t>(result);
}
}
bool MachParser::parse() {
    active_ = image_;
    return parse_header_and_commands();
}
bool MachParser::parse_fat(std::uint32_t architecture_index) {
    if (image_.size() < 8) return false;
    const std::uint32_t raw = image_.u32(0);
    const bool fat64 = raw == 0xcafebabfu || raw == 0xbfbafecau;
    const bool fat = raw == 0xbebafecau || raw == 0xcafebabfu || fat64;
    if (!fat) return false;
    const bool fat_little = raw == 0xbebafecau;
    const std::uint32_t count = image_.u32(4, fat_little);
    if (count == 0 || count > 64 || architecture_index >= count) return false;
    const std::uint32_t entry_size = fat64 ? 32 : 20;
    const std::uint64_t entry = 8ull + static_cast<std::uint64_t>(architecture_index) * entry_size;
    if (entry > image_.size() || entry_size > image_.size() - entry) return false;
    std::uint64_t off, size;
    if (fat64) {
        off = image_.u64(entry + 0, fat_little);
        size = image_.u64(entry + 8, fat_little);
    } else {
        off = image_.u32(entry + 0, fat_little);
        size = image_.u32(entry + 4, fat_little);
    }
    if (off > image_.size() || size > image_.size() - off) return false;
    active_ = image_.slice(static_cast<std::size_t>(off), static_cast<std::size_t>(size));
    return parse_header_and_commands();
}
bool MachParser::parse_header_and_commands() {
    if (active_.size() < 28) return false;
    magic_ = active_.u32(0);
    if (magic_ == 0xfeedfaceu || magic_ == 0xfeedfacfu) {
        little_ = true;
        is64_ = magic_ == 0xfeedfacfu;
    } else if (magic_ == 0xcefaedfeu || magic_ == 0xcffaedfeu) {
        little_ = false;
        is64_ = magic_ == 0xcffaedfeu;
    } else {
        return false;
    }
    cpu_type_    = static_cast<std::int32_t>(active_.u32(4, little_));
    cpu_subtype_ = static_cast<std::int32_t>(active_.u32(8, little_));
    file_type_   = active_.u32(12, little_);
    load_command_count_ = active_.u32(16, little_);
    load_commands_size_ = active_.u32(20, little_);
    flags_       = active_.u32(24, little_);
    if (load_command_count_ > kMaxCommands) return false;
    const std::uint64_t header_size = is64_ ? 32 : 28;
    if (header_size + load_commands_size_ > active_.size()) return false;
    std::uint64_t pos = header_size;
    const std::uint64_t end = header_size + load_commands_size_;
    for (std::uint32_t i = 0; i < load_command_count_; ++i) {
        if (pos + 8 > end) return false;
        MachLoadCommandInfo info;
        info.command = active_.u32(static_cast<std::size_t>(pos), little_);
        info.size = active_.u32(static_cast<std::size_t>(pos + 4), little_);
        info.offset = pos;
        if (info.size < 8 || info.size > end - pos) return false;
        commands_.push_back(info);
        switch (info.command) {
        case kLcSegment:
        case kLcSegment64: parse_segment(info); break;
        case kLcSymtab:    parse_symtab_command(info); break;
        case kLcDysymtab:  parse_dysymtab_command(info); break;
        case kLcLoadDylib:
        case kLcIdDylib:
        case kLcLoadWeakDylib:
        case kLcReexportDylib: parse_dylib_command(info); break;
        case kLcDyldInfo:
        case kLcDyldInfoOnly: parse_dyld_info_command(info); break;
        case kLcUuid: {
            if (info.size >= 24) {
                has_uuid_ = true;
                uuid_ = active_.bytes(static_cast<std::size_t>(pos + 8), 16);
            }
            break;
        }
        case kLcMain: {
            if (info.size >= 24) {
                has_entry_point_ = true;
                entry_point_ = active_.u64(static_cast<std::size_t>(pos + 8), little_);
            }
            break;
        }
        default: break;
        }
        pos += info.size;
    }
    return true;
}
void MachParser::parse_segment(const MachLoadCommandInfo &cmd) {
    MachSegment seg;
    const std::uint64_t o = cmd.offset;
    char raw[17] = {};
    for (int k = 0; k < 16; ++k)
        raw[k] = static_cast<char>(active_.u8(static_cast<std::size_t>(o + 8 + k)));
    seg.name = std::string(raw);
    const std::uint32_t count_offset = cmd.command == kLcSegment64 ? 64 : 48;
    if (cmd.command == kLcSegment64) {
        seg.vm_address = active_.u64(static_cast<std::size_t>(o + 24), little_);
        seg.vm_size = active_.u64(static_cast<std::size_t>(o + 32), little_);
        seg.file_offset = active_.u64(static_cast<std::size_t>(o + 40), little_);
        seg.file_size = active_.u64(static_cast<std::size_t>(o + 48), little_);
        seg.max_protection = static_cast<std::int32_t>(
            active_.u32(static_cast<std::size_t>(o + 56), little_));
        seg.init_protection = static_cast<std::int32_t>(
            active_.u32(static_cast<std::size_t>(o + 60), little_));
        seg.section_count = active_.u32(static_cast<std::size_t>(o + 64), little_);
        seg.flags = active_.u32(static_cast<std::size_t>(o + 68), little_);
    } else {
        seg.vm_address = active_.u32(static_cast<std::size_t>(o + 24), little_);
        seg.vm_size = active_.u32(static_cast<std::size_t>(o + 28), little_);
        seg.file_offset = active_.u32(static_cast<std::size_t>(o + 32), little_);
        seg.file_size = active_.u32(static_cast<std::size_t>(o + 36), little_);
        seg.max_protection = static_cast<std::int32_t>(
            active_.u32(static_cast<std::size_t>(o + 40), little_));
        seg.init_protection = static_cast<std::int32_t>(
            active_.u32(static_cast<std::size_t>(o + 44), little_));
        seg.section_count = active_.u32(static_cast<std::size_t>(o + 48), little_);
        seg.flags = active_.u32(static_cast<std::size_t>(o + 52), little_);
    }
    const std::uint32_t sec_size = cmd.command == kLcSegment64 ? 80 : 68;
    seg.section_count = std::min(seg.section_count, kMaxSections);
    if (static_cast<std::uint64_t>(count_offset + 8) +
        static_cast<std::uint64_t>(seg.section_count) * sec_size > cmd.size)
        seg.section_count = 0;
    for (std::uint32_t i = 0; i < seg.section_count; ++i) {
        const std::uint64_t s = o + count_offset + 8 + static_cast<std::uint64_t>(i) * sec_size;
        MachSection sec;
        char sn[17] = {}, gn[17] = {};
        for (int k = 0; k < 16; ++k) {
            sn[k] = static_cast<char>(active_.u8(static_cast<std::size_t>(s + k)));
            gn[k] = static_cast<char>(active_.u8(static_cast<std::size_t>(s + 16 + k)));
        }
        sec.section_name = std::string(sn);
        sec.segment_name = std::string(gn);
        if (cmd.command == kLcSegment64) {
            sec.address = active_.u64(static_cast<std::size_t>(s + 32), little_);
            sec.size = active_.u64(static_cast<std::size_t>(s + 40), little_);
            sec.offset = active_.u32(static_cast<std::size_t>(s + 48), little_);
            sec.align = active_.u32(static_cast<std::size_t>(s + 52), little_);
            sec.reloc_offset = active_.u32(static_cast<std::size_t>(s + 56), little_);
            sec.reloc_count = active_.u32(static_cast<std::size_t>(s + 60), little_);
            sec.flags = active_.u32(static_cast<std::size_t>(s + 64), little_);
            sec.reserved1 = active_.u32(static_cast<std::size_t>(s + 68), little_);
            sec.reserved2 = active_.u32(static_cast<std::size_t>(s + 72), little_);
            sec.reserved3 = active_.u32(static_cast<std::size_t>(s + 76), little_);
        } else {
            sec.address = active_.u32(static_cast<std::size_t>(s + 32), little_);
            sec.size = active_.u32(static_cast<std::size_t>(s + 36), little_);
            sec.offset = active_.u32(static_cast<std::size_t>(s + 40), little_);
            sec.align = active_.u32(static_cast<std::size_t>(s + 44), little_);
            sec.reloc_offset = active_.u32(static_cast<std::size_t>(s + 48), little_);
            sec.reloc_count = active_.u32(static_cast<std::size_t>(s + 52), little_);
            sec.flags = active_.u32(static_cast<std::size_t>(s + 56), little_);
            sec.reserved1 = active_.u32(static_cast<std::size_t>(s + 60), little_);
            sec.reserved2 = active_.u32(static_cast<std::size_t>(s + 64), little_);
        }
        seg.sections.push_back(sec);
    }
    segments_.push_back(seg);
}
void MachParser::parse_symtab_command(const MachLoadCommandInfo &cmd) {
    const std::uint64_t o = cmd.offset;
    symbol_offset_ = active_.u32(static_cast<std::size_t>(o + 8), little_);
    symbol_count_ = active_.u32(static_cast<std::size_t>(o + 12), little_);
    string_offset_ = active_.u32(static_cast<std::size_t>(o + 16), little_);
    string_size_ = active_.u32(static_cast<std::size_t>(o + 20), little_);
}
void MachParser::parse_dysymtab_command(const MachLoadCommandInfo &cmd) {
    const std::uint64_t o = cmd.offset;
    indirect_offset_ = active_.u32(static_cast<std::size_t>(o + 56), little_);
    indirect_count_ = active_.u32(static_cast<std::size_t>(o + 60), little_);
}
void MachParser::parse_dylib_command(const MachLoadCommandInfo &cmd) {
    const std::uint64_t o = cmd.offset;
    MachDylib lib;
    const std::uint32_t name_offset = active_.u32(static_cast<std::size_t>(o + 8), little_);
    lib.timestamp = active_.u32(static_cast<std::size_t>(o + 12), little_);
    lib.current_version = active_.u32(static_cast<std::size_t>(o + 16), little_);
    lib.compatibility_version = active_.u32(static_cast<std::size_t>(o + 20), little_);
    if (name_offset < cmd.size && name_offset + 8 <= active_.size())
        lib.name = active_.cstr(static_cast<std::size_t>(o + name_offset));
    dylibs_.push_back(lib);
}
void MachParser::parse_dyld_info_command(const MachLoadCommandInfo &cmd) {
    const std::uint64_t o = cmd.offset;
    dyld_info_ = true;
    dyld_info_value_.rebase_offset = active_.u32(static_cast<std::size_t>(o + 8), little_);
    dyld_info_value_.rebase_size = active_.u32(static_cast<std::size_t>(o + 12), little_);
    dyld_info_value_.bind_offset = active_.u32(static_cast<std::size_t>(o + 16), little_);
    dyld_info_value_.bind_size = active_.u32(static_cast<std::size_t>(o + 20), little_);
    dyld_info_value_.weak_bind_offset = active_.u32(static_cast<std::size_t>(o + 24), little_);
    dyld_info_value_.weak_bind_size = active_.u32(static_cast<std::size_t>(o + 28), little_);
    dyld_info_value_.lazy_bind_offset = active_.u32(static_cast<std::size_t>(o + 32), little_);
    dyld_info_value_.lazy_bind_size = active_.u32(static_cast<std::size_t>(o + 36), little_);
    dyld_info_value_.export_offset = active_.u32(static_cast<std::size_t>(o + 40), little_);
    dyld_info_value_.export_size = active_.u32(static_cast<std::size_t>(o + 44), little_);
}
const MachSegment *MachParser::segment_by_name(const std::string &name) const {
    for (std::size_t i = 0; i < segments_.size(); ++i)
        if (segments_[i].name == name) return &segments_[i];
    return nullptr;
}
const MachSection *MachParser::section_by_name(const std::string &seg,
                                               const std::string &sect) const {
    for (std::size_t i = 0; i < segments_.size(); ++i)
        for (std::size_t k = 0; k < segments_[i].sections.size(); ++k) {
            const MachSection &s = segments_[i].sections[k];
            if (s.segment_name == seg && s.section_name == sect)
                return &segments_[i].sections[k];
        }
    return nullptr;
}
const MachSection *MachParser::section_by_address(std::uint64_t address) const {
    for (std::size_t i = 0; i < segments_.size(); ++i)
        for (std::size_t k = 0; k < segments_[i].sections.size(); ++k) {
            const MachSection &s = segments_[i].sections[k];
            if (s.size && address >= s.address && address - s.address < s.size)
                return &segments_[i].sections[k];
        }
    return nullptr;
}
std::uint64_t MachParser::address_to_offset(std::uint64_t address) const {
    const MachSection *s = section_by_address(address);
    if (s) return s->offset + (address - s->address);
    for (std::size_t i = 0; i < segments_.size(); ++i) {
        const MachSegment &g = segments_[i];
        if (g.file_size && address >= g.vm_address && address - g.vm_address < g.file_size)
            return g.file_offset + (address - g.vm_address);
    }
    throw ParseError("Mach-O address not mapped");
}
std::string MachParser::get_string(std::uint32_t offset) const {
    if (offset >= string_size_) return std::string();
    return active_.cstr(static_cast<std::size_t>(string_offset_ + offset));
}
std::uint32_t MachParser::memory_type(const MachSection &s) const {
    std::uint32_t r = mtReadable;
    const std::uint32_t t = s.type();
    if (t == 0x1 || t == 0x80000001u) r |= mtExecutable;
    if (t == 0x2 || t == 0x4 || t == 0x6 || t == 0x7 || t == 0x9)
        r |= mtWritable;
    if (s.flags & 0x80000000u) r |= mtNotDiscardable;
    if (s.segment_name == "__TEXT") r |= mtExecutable;
    return r;
}
std::vector<MachSymbol> MachParser::parse_symbols() const {
    std::vector<MachSymbol> out;
    const std::uint32_t step = is64_ ? 16 : 12;
    const std::uint32_t count = std::min(symbol_count_, kMaxSymbols);
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint64_t o = static_cast<std::uint64_t>(symbol_offset_) + i * step;
        if (o > active_.size() || step > active_.size() - o) break;
        MachSymbol sym;
        const std::uint32_t strx = active_.u32(static_cast<std::size_t>(o), little_);
        sym.string_index = strx;
        sym.name = (strx & 0x80000000u) ? std::string() : get_string(strx);
        sym.type = active_.u8(static_cast<std::size_t>(o + 4));
        sym.section = active_.u8(static_cast<std::size_t>(o + 5));
        sym.description = static_cast<std::int16_t>(
            active_.u16(static_cast<std::size_t>(o + 6), little_));
        sym.value = is64_ ? active_.u64(static_cast<std::size_t>(o + 8), little_)
                          : active_.u32(static_cast<std::size_t>(o + 8), little_);
        out.push_back(sym);
    }
    return out;
}
std::vector<std::uint32_t> MachParser::parse_indirect_symbols() const {
    std::vector<std::uint32_t> out;
    const std::uint32_t count = std::min(indirect_count_, kMaxSymbols);
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint64_t o = static_cast<std::uint64_t>(indirect_offset_) + i * 4;
        if (o > active_.size() || 4 > active_.size() - o) break;
        out.push_back(active_.u32(static_cast<std::size_t>(o), little_));
    }
    return out;
}
std::vector<MachRelocation> MachParser::parse_relocations(std::uint32_t offset,
                                                          std::uint32_t count) const {
    std::vector<MachRelocation> out;
    const std::uint32_t n = std::min(count, kMaxSymbols);
    for (std::uint32_t i = 0; i < n; ++i) {
        const std::uint64_t o = static_cast<std::uint64_t>(offset) + i * 8;
        if (o > active_.size() || 8 > active_.size() - o) break;
        const std::uint32_t info = active_.u32(static_cast<std::size_t>(o + 4), little_);
        MachRelocation r;
        r.address = static_cast<std::int32_t>(
            active_.u32(static_cast<std::size_t>(o), little_));
        r.symbol_number = info & 0x00ffffffu;
        r.pc_relative = (info & 0x01000000u) != 0;
        r.length = (info >> 25) & 3u;
        r.external = (info & 0x08000000u) != 0;
        r.type = (info >> 28) & 0xfu;
        out.push_back(r);
    }
    return out;
}
std::vector<MachRebaseOp> MachParser::parse_rebase_info() const {
    std::vector<MachRebaseOp> out;
    if (!dyld_info_ || dyld_info_value_.rebase_size == 0) return out;
    const std::uint32_t off = dyld_info_value_.rebase_offset;
    const std::uint32_t size = dyld_info_value_.rebase_size;
    if (off > active_.size() || size > active_.size() - off) return out;
    const View stream = active_.slice(off, size);
    std::uint32_t pos = 0;
    std::uint32_t seg_index = 0;
    std::uint64_t seg_offset = 0;
    std::uint32_t type = 1;
    while (pos < size && out.size() < kMaxOps) {
        const std::uint8_t opcode = stream.u8(pos++);
        const std::uint32_t immediate = opcode & 0x0fu;
        switch (opcode & 0xf0u) {
        case 0x00:
            pos = size; break;
        case 0x10: type = immediate; break;
        case 0x20: {
            std::uint32_t used = 0;
            seg_index = immediate;
            seg_offset = uleb(stream, pos, &used);
            pos += used;
            break;
        }
        case 0x30: {
            std::uint32_t used = 0;
            seg_offset += uleb(stream, pos, &used);
            pos += used;
            break;
        }
        case 0x40:
            seg_offset += static_cast<std::uint64_t>(immediate) * (is64_ ? 8 : 4);
            break;
        case 0x50:
            for (std::uint32_t i = 0; i < immediate; ++i) {
                MachRebaseOp op;
                op.segment_index = seg_index;
                op.segment_offset = seg_offset;
                op.type = type;
                out.push_back(op);
                seg_offset += is64_ ? 8 : 4;
            }
            break;
        case 0x60: {
            std::uint32_t used = 0;
            const std::uint64_t times = uleb(stream, pos, &used);
            pos += used;
            for (std::uint64_t i = 0; i < times && out.size() < kMaxOps; ++i) {
                MachRebaseOp op;
                op.segment_index = seg_index;
                op.segment_offset = seg_offset;
                op.type = type;
                out.push_back(op);
                seg_offset += is64_ ? 8 : 4;
            }
            break;
        }
        case 0x70: {
            std::uint32_t used = 0;
            seg_offset += uleb(stream, pos, &used);
            pos += used;
            MachRebaseOp op;
            op.segment_index = seg_index;
            op.segment_offset = seg_offset;
            op.type = type;
            out.push_back(op);
            break;
        }
        case 0x80: {
            std::uint32_t u1 = 0, u2 = 0;
            const std::uint64_t times = uleb(stream, pos, &u1);
            const std::uint64_t skip = uleb(stream, pos + u1, &u2);
            pos += u1 + u2;
            for (std::uint64_t i = 0; i < times && out.size() < kMaxOps; ++i) {
                MachRebaseOp op;
                op.segment_index = seg_index;
                op.segment_offset = seg_offset;
                op.type = type;
                out.push_back(op);
                seg_offset += skip + (is64_ ? 8 : 4);
            }
            break;
        }
        default: pos = size; break;
        }
    }
    return out;
}
std::vector<MachBindOp> MachParser::parse_bind_info(bool lazy) const {
    std::vector<MachBindOp> out;
    if (!dyld_info_) return out;
    const std::uint32_t off = lazy ? dyld_info_value_.lazy_bind_offset
                                   : dyld_info_value_.bind_offset;
    const std::uint32_t size = lazy ? dyld_info_value_.lazy_bind_size
                                    : dyld_info_value_.bind_size;
    if (size == 0 || off > active_.size() || size > active_.size() - off) return out;
    const View stream = active_.slice(off, size);
    std::uint32_t pos = 0;
    std::uint32_t seg_index = 0;
    std::uint64_t seg_offset = 0;
    std::string symbol, library;
    bool weak = false;
    std::uint32_t type = 0;
    std::int64_t addend = 0;
    const std::uint8_t opcode_mask = 0xf0;
    const std::uint8_t immediate_mask = 0x0f;
    while (pos < size && out.size() < kMaxOps) {
        const std::uint8_t byte = stream.u8(pos++);
        if ((byte & opcode_mask) == 0x00) {
            if (byte == 0) break;
            continue;
        }
        const std::uint8_t imm = byte & immediate_mask;
        const std::uint8_t op = byte & opcode_mask;
        if (op == 0x10) {
            library.clear();
            (void)imm;
        } else if (op == 0x20) {
            std::uint32_t used = 0;
            uleb(stream, pos, &used);
            library.clear();
            pos += used;
        } else if (op == 0x30) {
            weak = imm != 0;
        } else if (op == 0x40) {
            std::uint32_t used = 0;
            (void)uleb(stream, pos, &used);
            pos += used;
            symbol = stream.cstr(pos);
            pos += static_cast<std::uint32_t>(symbol.size()) + 1;
        } else if (op == 0x50) {
            type = imm;
        } else if (op == 0x60) {
            std::uint32_t used = 0;
            addend = sleb(stream, pos, &used);
            pos += used;
        } else if (op == 0x70) {
            std::uint32_t used = 0;
            seg_index = imm;
            seg_offset = uleb(stream, pos, &used);
            pos += used;
        } else if (op == 0x80) {
            std::uint32_t used = 0;
            seg_offset += uleb(stream, pos, &used);
            pos += used;
        } else if (op == 0x90) {
            MachBindOp bind;
            bind.segment_index = seg_index;
            bind.segment_offset = seg_offset;
            bind.symbol_name = symbol;
            bind.library_name = library;
            bind.weak = weak;
            bind.type = type;
            bind.addend = addend;
            out.push_back(bind);
            seg_offset += is64_ ? 8 : 4;
        } else if (op == 0xa0) {
            std::uint32_t used = 0;
            MachBindOp bind;
            bind.segment_index = seg_index;
            bind.segment_offset = seg_offset;
            bind.symbol_name = symbol;
            bind.library_name = library;
            bind.weak = weak;
            bind.type = type;
            bind.addend = addend;
            out.push_back(bind);
            seg_offset += uleb(stream, pos, &used) + (is64_ ? 8 : 4);
            pos += used;
        } else if (op == 0xb0 || op == 0xc0) {
            std::uint64_t times = 1, skip = 0;
            if (op == 0xc0) {
                std::uint32_t u1 = 0, u2 = 0;
                times = uleb(stream, pos, &u1);
                skip = uleb(stream, pos + u1, &u2);
                pos += u1 + u2;
            } else {
                skip = static_cast<std::uint64_t>(imm) * (is64_ ? 8 : 4);
            }
            for (std::uint64_t i = 0; i < times && out.size() < kMaxOps; ++i) {
                MachBindOp bind;
                bind.segment_index = seg_index;
                bind.segment_offset = seg_offset;
                bind.symbol_name = symbol;
                bind.library_name = library;
                bind.weak = weak;
                bind.type = type;
                bind.addend = addend;
                out.push_back(bind);
                seg_offset += skip + (is64_ ? 8 : 4);
            }
        } else {
            break;
        }
    }
    return out;
}
std::vector<std::pair<std::uint64_t, std::uint32_t> > MachParser::parse_compact_info() const {
    std::vector<std::pair<std::uint64_t, std::uint32_t> > out;
    const MachSection *s = section_by_name("__TEXT", "__unwind_info");
    if (!s || s->size < 8) return out;
    if (s->offset > active_.size() || s->size > active_.size() - s->offset) return out;
    const View v = active_.slice(s->offset, static_cast<std::size_t>(s->size));
    const std::uint32_t version = v.u32(0, little_);
    if (version != 1 && version != 2) return out;
    const std::uint32_t page_count = v.u32(8, little_);
    for (std::uint32_t page = 0; page < page_count && out.size() < kMaxOps; ++page) {
        const std::uint32_t entry = v.u32(12 + page * 8, little_);
        const std::uint32_t page_offset = entry & 0x00ffffffu;
        const std::uint32_t page_entries = entry >> 24;
        std::uint64_t p = page_offset;
        for (std::uint32_t k = 0; k < page_entries && out.size() < kMaxOps; ++k) {
            if (p + 16 > v.size()) break;
            const std::uint32_t function_offset = v.u32(static_cast<std::size_t>(p), little_);
            const std::uint32_t encoding = v.u32(static_cast<std::size_t>(p + 12), little_);
            out.push_back(std::make_pair(function_offset, encoding));
            p += 16;
        }
    }
    return out;
}
std::vector<std::uint8_t> MachParser::read_dwarf_section(const std::string &segment,
                                                         const std::string &section) const {
    const MachSection *s = section_by_name(segment, section);
    if (!s || s->size == 0) return std::vector<std::uint8_t>();
    if (s->offset > active_.size() || s->size > active_.size() - s->offset)
        return std::vector<std::uint8_t>();
    return active_.bytes(s->offset, static_cast<std::size_t>(s->size));
}
std::vector<MachRuntimeFunction> MachParser::read_borland_info(std::uint64_t address) const {
    std::vector<MachRuntimeFunction> out;
    std::uint32_t off;
    try { off = static_cast<std::uint32_t>(address_to_offset(address)); }
    catch (const ParseError &) { return out; }
    if (off > active_.size() || 12 > active_.size() - off) return out;
    const std::uint32_t magic = active_.u32(off + 0, little_);
    const std::uint32_t delta = active_.u32(off + 4, little_);
    const std::uint32_t count = active_.u32(off + 8, little_);
    if (magic != 0x0FBDE0007u) return out;
    const std::uint64_t base = address - delta;
    std::uint32_t pos = off + 12;
    for (std::uint32_t i = 0; i < count && i < kMaxOps; ++i) {
        if (pos > active_.size() || 16 > active_.size() - pos) break;
        const std::uint32_t begin = active_.u32(pos + 0, little_);
        const std::uint32_t end = active_.u32(pos + 4, little_);
        const std::uint32_t ninfo = active_.u32(pos + 8, little_);
        const std::uint32_t ioffset = active_.u32(pos + 12, little_);
        pos += 16;
        if (end <= begin || ninfo == 0) continue;
        std::uint32_t info_off;
        try { info_off = static_cast<std::uint32_t>(address_to_offset(address + ioffset)); }
        catch (const ParseError &) { continue; }
        for (std::uint32_t j = 0; j < ninfo && j < kMaxOps; ++j) {
            if (info_off > active_.size() || 8 > active_.size() - info_off) break;
            MachRuntimeFunction fn;
            const std::uint32_t ibegin = active_.u32(info_off + 0, little_);
            const std::uint32_t iend = active_.u32(info_off + 4, little_);
            fn.start = base + ibegin;
            fn.end = base + iend;
            fn.unwind = fn.end - 30;
            out.push_back(fn);
            info_off += 8;
        }
    }
    return out;
}
}
