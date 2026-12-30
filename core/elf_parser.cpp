#include <string>
#include "elf_parser.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
namespace vmpfile {
namespace {
const std::uint32_t kMaxSections = 65535;
const std::uint32_t kMaxSymbols = 1u << 22;
const std::uint32_t kMaxDynEntries = 1u << 20;
const std::uint32_t kMaxRelocs = 1u << 22;
}
bool ElfParser::parse() {
    if (image_.size() < 52) return false;
    if (image_.u8(0) != 0x7f || image_.u8(1) != 'E' ||
        image_.u8(2) != 'L' || image_.u8(3) != 'F')
        return false;
    for (int i = 0; i < 16; ++i) ident_[i] = image_.u8(i);
    if (ident_[4] == 1)      is64_ = false;
    else if (ident_[4] == 2) is64_ = true;
    else return false;
    little_ = ident_[5] == 1;
    if (!little_ && ident_[5] != 2) return false;
    if (is64_ && image_.size() < 64) return false;
    type_    = image_.u16(16, little_);
    machine_ = image_.u16(18, little_);
    version_ = image_.u32(20, little_);
    if (is64_) {
        entry_ = image_.u64(24, little_);
        phoff_ = image_.u64(32, little_);
        shoff_ = image_.u64(40, little_);
        flags_ = image_.u32(48, little_);
        header_size_   = image_.u16(52, little_);
        ph_entry_size_ = image_.u16(54, little_);
        ph_count_      = image_.u16(56, little_);
        sh_entry_size_ = image_.u16(58, little_);
        sh_count_      = image_.u16(60, little_);
        shstrndx_      = image_.u16(62, little_);
    } else {
        entry_ = image_.u32(24, little_);
        phoff_ = image_.u32(28, little_);
        shoff_ = image_.u32(32, little_);
        flags_ = image_.u32(36, little_);
        header_size_   = image_.u16(40, little_);
        ph_entry_size_ = image_.u16(42, little_);
        ph_count_      = image_.u16(44, little_);
        sh_entry_size_ = image_.u16(46, little_);
        sh_count_      = image_.u16(48, little_);
        shstrndx_      = image_.u16(50, little_);
    }
    if (sh_count_ > kMaxSections || ph_count_ > kMaxSections) return false;
    const std::uint32_t ph_min = is64_ ? 56 : 32;
    if (ph_count_ && ph_entry_size_ >= ph_min &&
        phoff_ <= image_.size() &&
        static_cast<std::uint64_t>(ph_count_) * ph_entry_size_ <= image_.size() - phoff_) {
        for (std::uint32_t i = 0; i < ph_count_; ++i) {
            const std::uint64_t o = phoff_ + static_cast<std::uint64_t>(i) * ph_entry_size_;
            ElfSegment s;
            s.type = image_.u32(o + 0, little_);
            if (is64_) {
                s.flags = image_.u32(o + 4, little_);
                s.offset = image_.u64(o + 8, little_);
                s.virtual_address = image_.u64(o + 16, little_);
                s.physical_address = image_.u64(o + 24, little_);
                s.file_size = image_.u64(o + 32, little_);
                s.memory_size = image_.u64(o + 40, little_);
                s.align = image_.u64(o + 48, little_);
            } else {
                s.offset = image_.u32(o + 4, little_);
                s.virtual_address = image_.u32(o + 8, little_);
                s.physical_address = image_.u32(o + 12, little_);
                s.file_size = image_.u32(o + 16, little_);
                s.memory_size = image_.u32(o + 20, little_);
                s.flags = image_.u32(o + 24, little_);
                s.align = image_.u32(o + 28, little_);
            }
            segments_.push_back(s);
        }
    }
    const std::uint32_t sh_min = is64_ ? 64 : 40;
    if (!sh_count_ || sh_entry_size_ < sh_min || shoff_ > image_.size() ||
        static_cast<std::uint64_t>(sh_count_) * sh_entry_size_ > image_.size() - shoff_)
        return true;
    for (std::uint32_t i = 0; i < sh_count_; ++i) {
        const std::uint64_t o = shoff_ + static_cast<std::uint64_t>(i) * sh_entry_size_;
        ElfSection s;
        s.name_offset = image_.u32(o + 0, little_);
        s.type = image_.u32(o + 4, little_);
        if (is64_) {
            s.flags = image_.u64(o + 8, little_);
            s.address = image_.u64(o + 16, little_);
            s.offset = image_.u64(o + 24, little_);
            s.size = image_.u64(o + 32, little_);
            s.link = image_.u32(o + 40, little_);
            s.info = image_.u32(o + 44, little_);
            s.address_align = image_.u64(o + 48, little_);
            s.entry_size = image_.u64(o + 56, little_);
        } else {
            s.flags = image_.u32(o + 8, little_);
            s.address = image_.u32(o + 12, little_);
            s.offset = image_.u32(o + 16, little_);
            s.size = image_.u32(o + 20, little_);
            s.link = image_.u32(o + 24, little_);
            s.info = image_.u32(o + 28, little_);
            s.address_align = image_.u32(o + 32, little_);
            s.entry_size = image_.u32(o + 36, little_);
        }
        s.index = i;
        s.needs_parse = s.type == kShtSymtab || s.type == kShtDynsym ||
                        s.type == kShtRel || s.type == kShtRela;
        sections_.push_back(s);
    }
    if (shstrndx_ < sections_.size()) {
        const ElfSection &strings = sections_[shstrndx_];
        for (std::size_t i = 0; i < sections_.size(); ++i) {
            if (strings.offset + sections_[i].name_offset >= image_.size()) continue;
            sections_[i].name = section_string(strings, sections_[i].name_offset);
        }
    }
    return true;
}
const ElfSection *ElfParser::section_by_name(const std::string &name) const {
    for (std::size_t i = 0; i < sections_.size(); ++i)
        if (sections_[i].name == name) return &sections_[i];
    return nullptr;
}
const ElfSection *ElfParser::section_by_address(std::uint64_t a) const {
    for (std::size_t i = 0; i < sections_.size(); ++i) {
        const ElfSection &s = sections_[i];
        if (s.type == kShtNobits || s.size == 0) continue;
        if (a >= s.address && a - s.address < s.size) return &sections_[i];
    }
    return nullptr;
}
const ElfSection *ElfParser::section_by_offset(std::uint64_t o) const {
    for (std::size_t i = 0; i < sections_.size(); ++i) {
        const ElfSection &s = sections_[i];
        if (s.type == kShtNobits || s.size == 0) continue;
        if (o >= s.offset && o - s.offset < s.size) return &sections_[i];
    }
    return nullptr;
}
const ElfSection *ElfParser::section_by_type(std::uint32_t t) const {
    for (std::size_t i = 0; i < sections_.size(); ++i)
        if (sections_[i].type == t) return &sections_[i];
    return nullptr;
}
std::uint32_t ElfParser::memory_type(const ElfSection &s) const {
    std::uint32_t r = mtReadable;
    if (s.flags & 0x1) r |= mtWritable;
    if (s.flags & 0x4) r |= mtExecutable;
    if (s.flags & 0x2) r |= mtNotDiscardable;
    return r;
}
std::uint32_t ElfParser::prot(const ElfSegment &s) const {
    std::uint32_t r = 0;
    if (s.flags & 1) r |= 1;
    if (s.flags & 2) r |= 2;
    if (s.flags & 4) r |= 4;
    return r;
}
std::uint64_t ElfParser::address_to_offset(std::uint64_t address) const {
    for (std::size_t i = 0; i < segments_.size(); ++i) {
        const ElfSegment &s = segments_[i];
        if (s.type != kPtLoad) continue;
        if (address >= s.virtual_address && address - s.virtual_address < s.file_size)
            return s.offset + (address - s.virtual_address);
    }
    const ElfSection *sec = section_by_address(address);
    if (sec) return sec->offset + (address - sec->address);
    throw ParseError("ELF address not mapped");
}
std::string ElfParser::get_string(std::uint64_t offset, std::size_t max) const {
    if (offset >= image_.size()) throw ParseError("ELF string offset out of range");
    return image_.cstr(static_cast<std::size_t>(offset), max);
}
std::string ElfParser::section_string(const ElfSection &table, std::uint32_t offset) const {
    if (table.offset + offset >= image_.size()) return std::string();
    return image_.cstr(static_cast<std::size_t>(table.offset + offset));
}
const ElfSection *ElfParser::dynamic_strings() const {
    for (std::size_t i = 0; i < sections_.size(); ++i) {
        const ElfSection &s = sections_[i];
        if (s.type == kShtStrtab && (s.link != 0 || s.name == ".dynstr")) return &sections_[i];
    }
    return section_by_name(".dynstr");
}
std::vector<ElfSymbol> ElfParser::parse_symbols(const ElfSection &table) const {
    std::vector<ElfSymbol> out;
    if ((table.type != kShtSymtab && table.type != kShtDynsym) || table.entry_size == 0)
        return out;
    const std::uint64_t step = table.entry_size;
    const std::uint64_t count = std::min<std::uint64_t>(table.size / step, kMaxSymbols);
    const ElfSection *strings = table.link < sections_.size() ? &sections_[table.link] : nullptr;
    for (std::uint64_t i = 0; i < count; ++i) {
        const std::uint64_t o = table.offset + i * step;
        if (o > image_.size() || step > image_.size() - o) break;
        ElfSymbol sym;
        sym.name_offset = image_.u32(o + 0, little_);
        if (is64_) {
            sym.info = image_.u8(o + 4);
            sym.other = image_.u8(o + 5);
            sym.section_index = image_.u16(o + 6, little_);
            sym.value = image_.u64(o + 8, little_);
            sym.size = image_.u64(o + 16, little_);
        } else {
            sym.value = image_.u32(o + 4, little_);
            sym.size = image_.u32(o + 8, little_);
            sym.info = image_.u8(o + 12);
            sym.other = image_.u8(o + 13);
            sym.section_index = image_.u16(o + 14, little_);
        }
        if (strings && sym.name_offset < strings->size)
            sym.name = section_string(*strings, sym.name_offset);
        out.push_back(sym);
    }
    return out;
}
std::vector<ElfSymbol> ElfParser::parse_dynamic_symbols() const {
    const ElfSection *s = section_by_type(kShtDynsym);
    return s ? parse_symbols(*s) : std::vector<ElfSymbol>();
}
std::vector<ElfDynamic> ElfParser::parse_dynamic() const {
    std::vector<ElfDynamic> out;
    const ElfSection *s = section_by_type(kShtDynamic);
    if (!s) {
        for (std::size_t i = 0; i < segments_.size(); ++i)
            if (segments_[i].type == kPtDynamic) {
                const ElfSegment &seg = segments_[i];
                const std::uint64_t step = is64_ ? 16 : 8;
                const std::uint64_t count = std::min(seg.file_size / step,
                                                     static_cast<std::uint64_t>(kMaxDynEntries));
                for (std::uint64_t k = 0; k < count; ++k) {
                    const std::uint64_t o = seg.offset + k * step;
                    if (o > image_.size() || step > image_.size() - o) break;
                    ElfDynamic d;
                    d.tag = is64_ ? image_.i64(o, little_) : image_.i32(o, little_);
                    d.value = is64_ ? image_.u64(o + 8, little_) : image_.u32(o + 4, little_);
                    if (d.tag == 0) break;
                    out.push_back(d);
                }
                return out;
            }
        return out;
    }
    const std::uint64_t step = is64_ ? 16 : 8;
    const std::uint64_t count = std::min<std::uint64_t>(s->size / step, kMaxDynEntries);
    for (std::uint64_t i = 0; i < count; ++i) {
        const std::uint64_t o = s->offset + i * step;
        if (o > image_.size() || step > image_.size() - o) break;
        ElfDynamic d;
        d.tag = is64_ ? image_.i64(o, little_) : image_.i32(o, little_);
        d.value = is64_ ? image_.u64(o + 8, little_) : image_.u32(o + 4, little_);
        if (d.tag == 0) break;
        out.push_back(d);
    }
    return out;
}
std::vector<ElfRelocation> ElfParser::parse_relocations(const ElfSection &table) const {
    std::vector<ElfRelocation> out;
    if (table.type != kShtRel && table.type != kShtRela) return out;
    const std::uint64_t step = is64_
        ? (table.type == kShtRela ? 24 : 16)
        : (table.type == kShtRela ? 12 : 8);
    const std::uint64_t used = table.entry_size ? table.entry_size : step;
    const std::uint64_t count = std::min<std::uint64_t>(table.size / used, kMaxRelocs);
    for (std::uint64_t i = 0; i < count; ++i) {
        const std::uint64_t o = table.offset + i * used;
        if (o > image_.size() || step > image_.size() - o) break;
        ElfRelocation r;
        r.is64bit_ = is64_;
        if (is64_) {
            r.offset = image_.u64(o + 0, little_);
            r.info = image_.u64(o + 8, little_);
            if (table.type == kShtRela)
                r.addend = image_.i64(o + 16, little_);
        } else {
            r.offset = image_.u32(o + 0, little_);
            r.info = image_.u32(o + 4, little_);
            if (table.type == kShtRela)
                r.addend = image_.i32(o + 8, little_);
        }
        out.push_back(r);
    }
    return out;
}
std::vector<ElfVerdef> ElfParser::parse_verdef() const {
    std::vector<ElfVerdef> out;
    const ElfSection *s = section_by_type(kShtGnuVerdef);
    if (!s) return out;
    std::uint64_t pos = 0;
    while (pos + 20 <= s->size && out.size() < kMaxRelocs) {
        const std::uint64_t o = s->offset + pos;
        if (o > image_.size() || 20 > image_.size() - o) break;
        ElfVerdef v;
        v.version = image_.u16(o + 0, little_);
        v.flags = image_.u16(o + 2, little_);
        v.index = image_.u16(o + 4, little_);
        v.count = image_.u16(o + 6, little_);
        v.hash = image_.u32(o + 8, little_);
        v.aux_offset = image_.u32(o + 12, little_);
        v.next_offset = image_.u32(o + 16, little_);
        if (v.aux_offset && o + v.aux_offset + 8 <= image_.size()) {
            const std::uint64_t a = o + v.aux_offset;
            const std::uint32_t name_off = image_.u32(a, little_);
            const ElfSection *strs = s->link < sections_.size() ? &sections_[s->link] : nullptr;
            if (strs && name_off < strs->size) v.name = section_string(*strs, name_off);
        }
        out.push_back(v);
        if (v.next_offset == 0) break;
        pos += v.next_offset;
    }
    return out;
}
std::vector<ElfVerneed> ElfParser::parse_verneed() const {
    std::vector<ElfVerneed> out;
    const ElfSection *s = section_by_type(kShtGnuVerneed);
    if (!s) return out;
    std::uint64_t pos = 0;
    while (pos + 16 <= s->size && out.size() < kMaxRelocs) {
        const std::uint64_t o = s->offset + pos;
        if (o > image_.size() || 16 > image_.size() - o) break;
        ElfVerneed v;
        v.version = image_.u16(o + 0, little_);
        v.count = image_.u16(o + 2, little_);
        v.file_offset = image_.u32(o + 4, little_);
        v.aux_offset = image_.u32(o + 8, little_);
        v.next_offset = image_.u32(o + 12, little_);
        const ElfSection *strs = s->link < sections_.size() ? &sections_[s->link] : nullptr;
        if (strs && v.file_offset < strs->size) v.file = section_string(*strs, v.file_offset);
        for (std::uint32_t k = 0; k < v.count && k < 4096; ++k) {
            const std::uint64_t a = o + v.aux_offset + static_cast<std::uint64_t>(k) * 16;
            if (a > image_.size() || 16 > image_.size() - a) break;
            const std::uint32_t name_off = image_.u32(a + 0, little_);
            const std::uint16_t other = image_.u16(a + 8, little_);
            std::string name;
            if (strs && name_off < strs->size) name = section_string(*strs, name_off);
            v.aux.push_back(std::make_pair(name, other));
        }
        out.push_back(v);
        if (v.next_offset == 0) break;
        pos += v.next_offset;
    }
    return out;
}
std::vector<std::uint16_t> ElfParser::parse_versym() const {
    std::vector<std::uint16_t> out;
    const ElfSection *s = section_by_type(kShtGnuVersym);
    if (!s) return out;
    const std::uint64_t count = std::min<std::uint64_t>(s->size / 2, kMaxSymbols);
    for (std::uint64_t i = 0; i < count; ++i)
        out.push_back(image_.u16(static_cast<std::size_t>(s->offset + i * 2), little_));
    return out;
}
std::vector<std::uint8_t> ElfParser::build_hash_table(const std::vector<ElfSymbol> &symbols,
                                                      bool is64, bool little) {
    (void)is64;
    const std::uint32_t n = static_cast<std::uint32_t>(symbols.size());
    std::uint32_t nbucket = n ? n : 1;
    std::vector<std::uint32_t> buckets(nbucket, 0), chain(n, 0);
    for (std::uint32_t i = 1; i < n; ++i) {
        std::uint32_t h = 0;
        const std::string &name = symbols[i].name;
        for (std::size_t k = 0; k < name.size(); ++k) {
            h = (h << 4) + static_cast<unsigned char>(name[k]);
            const std::uint32_t g = h & 0xf0000000u;
            if (g) h ^= g >> 24;
            h &= ~g;
        }
        const std::uint32_t b = h % nbucket;
        chain[i] = buckets[b];
        buckets[b] = i;
    }
    std::vector<std::uint8_t> out;
    auto push = [&](std::uint32_t v) {
        for (int k = 0; k < 4; ++k)
            out.push_back(static_cast<std::uint8_t>(v >> (little ? 8 * k : 8 * (3 - k))));
    };
    push(nbucket); push(n);
    for (std::uint32_t v : buckets) push(v);
    for (std::uint32_t v : chain) push(v);
    return out;
}
std::vector<std::uint8_t> ElfParser::build_gnu_hash_table(const std::vector<ElfSymbol> &symbols,
                                                          bool is64, bool little) {
    (void)is64;
    std::uint32_t nbuckets = 1, symoffset = 1, bloom_size = 1;
    std::uint32_t bloom_shift = 6;
    for (std::size_t i = 1; i < symbols.size(); ++i) {
        std::uint32_t h = 5381;
        for (std::size_t k = 0; k < symbols[i].name.size(); ++k)
            h = h * 33 + static_cast<unsigned char>(symbols[i].name[k]);
        if (h % nbuckets == 0) ++nbuckets;
    }
    std::vector<std::uint32_t> buckets(nbuckets, 0), chain(symbols.size(), 0);
    for (std::size_t i = 1; i < symbols.size(); ++i) {
        std::uint32_t h = 5381;
        for (std::size_t k = 0; k < symbols[i].name.size(); ++k)
            h = h * 33 + static_cast<unsigned char>(symbols[i].name[k]);
        const std::uint32_t b = h % nbuckets;
        if (buckets[b] == 0) buckets[b] = static_cast<std::uint32_t>(i);
        chain[i] = h & ~1u;
        if ((i + 1) % nbuckets == 0) chain[i] |= 1u;
    }
    std::vector<std::uint64_t> bloom(bloom_size, ~0ull);
    std::vector<std::uint8_t> out;
    auto p32 = [&](std::uint32_t v) {
        for (int k = 0; k < 4; ++k)
            out.push_back(static_cast<std::uint8_t>(v >> (little ? 8 * k : 8 * (3 - k))));
    };
    auto p64 = [&](std::uint64_t v) {
        for (int k = 0; k < 8; ++k)
            out.push_back(static_cast<std::uint8_t>(v >> (little ? 8 * k : 8 * (7 - k))));
    };
    p32(nbuckets); p32(symoffset); p32(bloom_size); p32(bloom_shift);
    for (std::uint64_t v : bloom) p64(v);
    for (std::uint32_t v : buckets) p32(v);
    for (std::uint32_t v : chain) p32(v);
    return out;
}
std::vector<std::uint8_t> ElfParser::build_versym(const std::vector<std::uint16_t> &versions,
                                                  bool little) {
    std::vector<std::uint8_t> out;
    for (std::uint16_t v : versions) {
        out.push_back(static_cast<std::uint8_t>(little ? v & 0xff : v >> 8));
        out.push_back(static_cast<std::uint8_t>(little ? v >> 8 : v & 0xff));
    }
    return out;
}
}
