#include <string>
#include "pe_parser.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>
namespace vmpfile {
namespace {
const std::uint32_t kMaxSections = 4096;
const std::uint32_t kMaxDirectories = 16;
const std::uint32_t kMaxImports = 4096;
const std::uint32_t kMaxThunks = 1u << 20;
const std::uint32_t kMaxResources = 65536;
}
std::uint64_t PeParser::crc32_bytes(const std::uint8_t *p, std::size_t n) {
    std::uint32_t crc = 0xffffffffu;
    for (std::size_t i = 0; i < n; ++i) {
        crc ^= p[i];
        for (int k = 0; k < 8; ++k)
            crc = (crc >> 1) ^ (0xedb88320u & (0u - (crc & 1u)));
    }
    return static_cast<std::uint64_t>(crc ^ 0xffffffffu);
}
bool PeParser::parse() {
    if (image_.size() < 0x40 || image_.u16(0) != 0x5a4d)
        return false;
    pe_offset_ = image_.u32(0x3c);
    if (pe_offset_ < 0x40 || pe_offset_ > image_.size() - 4)
        return false;
    if (image_.u32(pe_offset_) != 0x00004550u)
        return false;
    const std::uint32_t coff = coff_offset();
    if (coff > image_.size() - 20)
        return false;
    machine_             = image_.u16(coff + 0);
    number_of_sections_  = image_.u16(coff + 2);
    time_date_stamp_     = image_.u32(coff + 4);
    symbol_table_offset_ = image_.u32(coff + 8);
    symbol_count_        = image_.u32(coff + 12);
    optional_size_       = image_.u16(coff + 16);
    characteristics_     = image_.u16(coff + 18);
    if (number_of_sections_ == 0 || number_of_sections_ > kMaxSections)
        return false;
    if (optional_size_ < 2 || optional_offset() > image_.size() - optional_size_)
        return false;
    const std::uint32_t opt = optional_offset();
    magic_ = image_.u16(opt);
    if (magic_ != 0x10b && magic_ != 0x20b)
        return false;
    entry_point_ = image_.u32(opt + 16);
    base_of_code_ = image_.u32(opt + 20);
    if (is_pe32()) {
        base_of_data_ = image_.u32(opt + 24);
        image_base_   = image_.u32(opt + 28);
    } else {
        image_base_   = image_.u64(opt + 24);
    }
    section_alignment_ = image_.u32(opt + 32);
    file_alignment_    = image_.u32(opt + 36);
    size_of_image_     = image_.u32(opt + 56);
    size_of_headers_   = image_.u32(opt + 60);
    check_sum_         = image_.u32(opt + 64);
    subsystem_         = image_.u16(opt + 68);
    dll_characteristics_ = image_.u16(opt + 70);
    std::uint32_t dirs_off = 0;
    if (is_pe32()) {
        directory_count_ = image_.u32(opt + 92);
        dirs_off = opt + 96;
    } else {
        directory_count_ = image_.u32(opt + 108);
        dirs_off = opt + 112;
    }
    directory_count_ = std::min(directory_count_, kMaxDirectories);
    if (dirs_off > image_.size())
        return false;
    for (std::uint32_t i = 0; i < directory_count_; ++i) {
        PeDataDirectory d;
        d.rva  = image_.u32(dirs_off + i * 8 + 0);
        d.size = image_.u32(dirs_off + i * 8 + 4);
        directories_.push_back(d);
    }
    const std::uint32_t sec_table = opt + optional_size_;
    if (sec_table > image_.size() ||
        static_cast<std::uint64_t>(number_of_sections_) * 40 > image_.size() - sec_table)
        return false;
    for (std::uint32_t i = 0; i < number_of_sections_; ++i) {
        const std::uint32_t o = sec_table + i * 40;
        PeSection s;
        char raw[9] = {};
        for (int k = 0; k < 8; ++k) raw[k] = static_cast<char>(image_.u8(o + k));
        s.name = std::string(raw);
        if (!s.name.empty() && s.name[0] == '/') {
            const std::string num = s.name.substr(1);
            try {
                const unsigned long long v = std::stoull(num);
                const std::uint32_t stroff = symbol_table_offset_ + symbol_count_ * 18 +
                                             static_cast<std::uint32_t>(v);
                if (stroff < image_.size())
                    s.name = image_.cstr(stroff);
            } catch (const std::exception &) {
            }
        }
        s.virtual_size     = image_.u32(o + 8);
        s.virtual_address  = image_.u32(o + 12);
        s.raw_size         = image_.u32(o + 16);
        s.raw_offset       = image_.u32(o + 20);
        s.reloc_offset     = image_.u32(o + 24);
        s.line_offset      = image_.u32(o + 28);
        s.reloc_count      = image_.u16(o + 32);
        s.line_count       = image_.u16(o + 34);
        s.characteristics  = image_.u32(o + 36);
        if (s.raw_offset < image_.size() && s.raw_size > 0) {
            const std::size_t n = static_cast<std::size_t>(
                std::min<std::uint64_t>(s.raw_size, image_.size() - s.raw_offset));
            s.hash = crc32_bytes(image_.ptr() + s.raw_offset, n);
        }
        sections_.push_back(s);
    }
    return true;
}
const PeSection *PeParser::section_by_address(std::uint32_t rva) const {
    for (std::size_t i = 0; i < sections_.size(); ++i) {
        const PeSection &s = sections_[i];
        const std::uint64_t span = std::max(s.virtual_size, s.raw_size);
        if (rva >= s.virtual_address &&
            static_cast<std::uint64_t>(rva) - s.virtual_address < span)
            return &sections_[i];
    }
    return nullptr;
}
const PeSection *PeParser::section_by_offset(std::uint32_t file_offset) const {
    for (std::size_t i = 0; i < sections_.size(); ++i) {
        const PeSection &s = sections_[i];
        if (s.raw_size != 0 && file_offset >= s.raw_offset &&
            file_offset - s.raw_offset < s.raw_size)
            return &sections_[i];
    }
    return nullptr;
}
const PeSection *PeParser::section_by_name(const std::string &name) const {
    for (std::size_t i = 0; i < sections_.size(); ++i)
        if (sections_[i].name == name) return &sections_[i];
    return nullptr;
}
bool PeParser::valid_rva(std::uint32_t rva) const {
    if (rva == 0) return false;
    if (rva < size_of_headers_ && rva < image_.size()) return true;
    const PeSection *s = section_by_address(rva);
    if (!s) return false;
    const std::uint32_t delta = rva - s->virtual_address;
    return delta < s->raw_size && s->raw_offset <= image_.size() &&
           delta <= image_.size() - s->raw_offset;
}
std::uint32_t PeParser::rva_to_offset(std::uint32_t rva) const {
    if (rva < size_of_headers_ && rva < image_.size())
        return rva;
    const PeSection *s = section_by_address(rva);
    if (!s) throw ParseError("RVA not mapped to a section");
    const std::uint32_t delta = rva - s->virtual_address;
    if (delta >= s->raw_size) throw ParseError("RVA in zero-filled part of section");
    const std::uint64_t off = static_cast<std::uint64_t>(s->raw_offset) + delta;
    if (off >= image_.size()) throw ParseError("RVA beyond end of file");
    return static_cast<std::uint32_t>(off);
}
std::uint32_t PeParser::offset_to_rva(std::uint32_t offset) const {
    if (offset < size_of_headers_) return offset;
    const PeSection *s = section_by_offset(offset);
    if (!s) throw ParseError("file offset not in a section");
    return s->virtual_address + (offset - s->raw_offset);
}
std::string PeParser::read_cstr_rva(std::uint32_t rva, std::size_t max) const {
    return image_.cstr(rva_to_offset(rva), max);
}
View PeParser::view_rva(std::uint32_t rva, std::uint32_t size) const {
    const std::uint32_t off = rva_to_offset(rva);
    image_.need(off, size);
    return image_.slice(off, size);
}
std::vector<PeImport> PeParser::parse_imports() const {
    std::vector<PeImport> out;
    const PeDataDirectory dir = directory(kDirImport);
    if (dir.rva == 0 || dir.size < 20 || !valid_rva(dir.rva)) return out;
    for (std::uint32_t i = 0; i < kMaxImports; ++i) {
        const std::uint32_t off = rva_to_offset(dir.rva + i * 20);
        if (off > image_.size() - 20) break;
        PeImport imp;
        imp.original_first_thunk = image_.u32(off + 0);
        imp.time_date_stamp      = image_.u32(off + 4);
        imp.forwarder_chain      = image_.u32(off + 8);
        imp.name_rva             = image_.u32(off + 12);
        imp.first_thunk          = image_.u32(off + 16);
        if (imp.original_first_thunk == 0 && imp.name_rva == 0 && imp.first_thunk == 0)
            break;
        if (imp.name_rva) imp.dll = read_cstr_rva(imp.name_rva);
        const std::uint32_t thunk_rva = imp.original_first_thunk ? imp.original_first_thunk
                                                                 : imp.first_thunk;
        if (thunk_rva) {
            const std::uint32_t width = is_pe32() ? 4 : 8;
            for (std::uint32_t t = 0; t < kMaxThunks; ++t) {
                const std::uint32_t to = rva_to_offset(thunk_rva + t * width);
                if (to > image_.size() - width) break;
                const std::uint64_t value = is_pe32() ? image_.u32(to)
                                                      : image_.u64(to);
                if (value == 0) break;
                PeImportFunction fn;
                fn.thunk_address = rva_to_va(thunk_rva + t * width);
                const std::uint64_t ordinal_flag = is_pe32()
                    ? 0x80000000ull : 0x8000000000000000ull;
                if (value & ordinal_flag) {
                    fn.by_ordinal = true;
                    fn.ordinal = static_cast<std::uint16_t>(value & 0xffffu);
                } else {
                    const std::uint32_t hint_name_rva = static_cast<std::uint32_t>(value);
                    const std::uint32_t hno = rva_to_offset(hint_name_rva);
                    fn.hint = image_.u16(hno);
                    fn.name = image_.cstr(hno + 2);
                }
                imp.functions.push_back(fn);
            }
        }
        out.push_back(imp);
    }
    return out;
}
std::vector<PeDelayImport> PeParser::parse_delay_imports() const {
    std::vector<PeDelayImport> out;
    const PeDataDirectory dir = directory(kDirDelayImport);
    if (dir.rva == 0 || dir.size < 32 || !valid_rva(dir.rva)) return out;
    for (std::uint32_t i = 0; i < kMaxImports; ++i) {
        const std::uint32_t off = rva_to_offset(dir.rva + i * 32);
        if (off > image_.size() - 32) break;
        PeDelayImport d;
        d.attributes         = image_.u32(off + 0);
        d.name_rva           = image_.u32(off + 4);
        d.module_handle_rva  = image_.u32(off + 8);
        d.iat_rva            = image_.u32(off + 12);
        d.int_rva            = image_.u32(off + 16);
        d.bound_iat_rva      = image_.u32(off + 20);
        d.unload_iat_rva     = image_.u32(off + 24);
        d.time_date_stamp    = image_.u32(off + 28);
        if (d.name_rva == 0 && d.iat_rva == 0) break;
        if (d.name_rva) d.dll = read_cstr_rva(d.name_rva);
        out.push_back(d);
    }
    return out;
}
PeExport PeParser::parse_exports() const {
    PeExport ex;
    const PeDataDirectory dir = directory(kDirExport);
    if (dir.rva == 0 || dir.size < 40 || !valid_rva(dir.rva)) return ex;
    const std::uint32_t off = rva_to_offset(dir.rva);
    ex.characteristics    = image_.u32(off + 0);
    ex.time_date_stamp    = image_.u32(off + 4);
    ex.major_version      = image_.u16(off + 8);
    ex.minor_version      = image_.u16(off + 10);
    ex.name_rva           = image_.u32(off + 12);
    ex.ordinal_base       = image_.u32(off + 16);
    ex.address_table_rva  = image_.u32(off + 20);
    ex.name_pointer_rva   = image_.u32(off + 24);
    ex.ordinal_table_rva  = image_.u32(off + 28);
    if (ex.name_rva) ex.dll_name = read_cstr_rva(ex.name_rva);
    if (!ex.address_table_rva || !ex.ordinal_table_rva) return ex;
    std::map<std::uint32_t, std::string> names;
    if (ex.name_pointer_rva) {
        for (std::uint32_t i = 0; i < kMaxImports; ++i) {
            const std::uint32_t no = rva_to_offset(ex.name_pointer_rva + i * 4);
            const std::uint32_t nrva = image_.u32(no);
            if (nrva == 0) break;
            names[i] = read_cstr_rva(nrva);
        }
    }
    const std::uint64_t count = std::min<std::uint64_t>(dir.size / 4, kMaxThunks);
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint32_t ao = rva_to_offset(ex.address_table_rva + i * 4);
        const std::uint32_t ordinal_index = image_.u16(rva_to_offset(ex.ordinal_table_rva + i * 2));
        const std::uint32_t rva = image_.u32(ao);
        if (rva == 0) continue;
        PeExportEntry e;
        e.rva = rva;
        e.ordinal = ex.ordinal_base + ordinal_index;
        std::map<std::uint32_t, std::string>::const_iterator it = names.find(ordinal_index);
        if (it != names.end()) e.name = it->second;
        if (rva >= dir.rva && rva < dir.rva + dir.size) {
            e.forwarder_rva = rva;
            e.forwarder = read_cstr_rva(rva);
        }
        ex.entries.push_back(e);
    }
    return ex;
}
std::vector<PeRelocation> PeParser::parse_relocations() const {
    std::vector<PeRelocation> out;
    const PeDataDirectory dir = directory(kDirBaseReloc);
    if (dir.rva == 0 || dir.size < 8 || !valid_rva(dir.rva)) return out;
    std::uint32_t pos = 0;
    while (pos + 8 <= dir.size && out.size() < kMaxImports) {
        const std::uint32_t off = rva_to_offset(dir.rva + pos);
        PeRelocation r;
        r.page_rva  = image_.u32(off + 0);
        r.block_size = image_.u32(off + 4);
        if (r.block_size < 8 || r.block_size > dir.size - pos) break;
        for (std::uint32_t k = 8; k + 2 <= r.block_size; k += 2) {
            const std::uint16_t entry = image_.u16(off + k);
            if (entry == 0) continue;
            r.entries.push_back(std::make_pair(static_cast<std::uint8_t>(entry >> 12),
                                               static_cast<std::uint16_t>(entry & 0x0fff)));
        }
        out.push_back(r);
        pos += r.block_size;
    }
    return out;
}
std::vector<PeDebugEntry> PeParser::parse_debug_directory() const {
    std::vector<PeDebugEntry> out;
    const PeDataDirectory dir = directory(kDirDebug);
    if (dir.rva == 0 || dir.size < 28 || !valid_rva(dir.rva)) return out;
    const std::uint32_t count = std::min(dir.size / 28, kMaxImports);
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint32_t off = rva_to_offset(dir.rva + i * 28);
        PeDebugEntry d;
        d.characteristics     = image_.u32(off + 0);
        d.time_date_stamp     = image_.u32(off + 4);
        d.major_version       = image_.u16(off + 8);
        d.minor_version       = image_.u16(off + 10);
        d.type                = image_.u32(off + 12);
        d.size_of_data        = image_.u32(off + 16);
        d.address_of_raw_data = image_.u32(off + 20);
        d.pointer_to_raw_data = image_.u32(off + 24);
        if (d.type == 2 && d.size_of_data >= 24 &&
            d.pointer_to_raw_data < image_.size() &&
            image_.u32(d.pointer_to_raw_data) == 0x53445352u) {
            d.pdb_file_name = image_.cstr(d.pointer_to_raw_data + 24, 1024);
        }
        out.push_back(d);
    }
    return out;
}
PeLoadConfig PeParser::parse_load_config() const {
    PeLoadConfig c;
    const PeDataDirectory dir = directory(kDirLoadConfig);
    if (dir.rva == 0 || !valid_rva(dir.rva)) return c;
    const std::uint32_t off = rva_to_offset(dir.rva);
    c.size = image_.u32(off + 0);
    if (c.size < 4) return c;
    c.time_date_stamp = image_.u32(off + 4);
    c.major_version = image_.u16(off + 8);
    c.minor_version = image_.u16(off + 10);
    c.global_flags_clear = image_.u32(off + 12);
    c.global_flags_set = image_.u32(off + 16);
    c.critical_section_default_timeout = image_.u32(off + 20);
    const std::uint32_t u64_pos = is_pe32() ? 24 : 24;
    c.de_commit_free_block_threshold = is_pe32() ? image_.u32(off + u64_pos)
                                                   : image_.u64(off + u64_pos);
    const std::uint32_t w1 = is_pe32() ? 4 : 8;
    c.de_commit_total_free_threshold = is_pe32() ? image_.u32(off + u64_pos + w1)
                                                   : image_.u64(off + u64_pos + w1);
    c.lock_prefix_table = is_pe32() ? image_.u32(off + u64_pos + 2 * w1)
                                     : image_.u64(off + u64_pos + 2 * w1);
    c.maximum_allocation_size = is_pe32() ? image_.u32(off + u64_pos + 3 * w1)
                                           : image_.u64(off + u64_pos + 3 * w1);
    c.virtual_memory_threshold = is_pe32() ? image_.u32(off + u64_pos + 4 * w1)
                                            : image_.u64(off + u64_pos + 4 * w1);
    if (is_pe32()) {
        c.process_affinity_mask = image_.u32(off + 44);
        c.process_heap_flags = image_.u32(off + 40);
        c.csd_version = image_.u16(off + 48);
        c.dependent_load_flags = image_.u16(off + 50);
        c.edit_list = image_.u32(off + 52);
        c.security_cookie = image_.u32(off + 56);
        c.se_handler_table = image_.u32(off + 60);
        c.se_handler_count = image_.u32(off + 64);
        c.guard_cf_check_function_pointer = image_.u32(off + 68);
        c.guard_cf_dispatch_function_pointer = image_.u32(off + 72);
        c.guard_cf_function_table = image_.u32(off + 76);
        c.guard_cf_function_count = image_.u32(off + 80);
        c.guard_flags = image_.u32(off + 84);
        c.code_integrity_flags = image_.u16(off + 88);
    } else {
        c.process_affinity_mask = image_.u64(off + 64);
        c.process_heap_flags = image_.u32(off + 72);
        c.csd_version = image_.u16(off + 76);
        c.dependent_load_flags = image_.u16(off + 78);
        c.edit_list = image_.u64(off + 80);
        c.security_cookie = image_.u64(off + 88);
        c.se_handler_table = image_.u64(off + 96);
        c.se_handler_count = image_.u64(off + 104);
        c.guard_cf_check_function_pointer = image_.u64(off + 112);
        c.guard_cf_dispatch_function_pointer = image_.u64(off + 120);
        c.guard_cf_function_table = image_.u64(off + 128);
        c.guard_cf_function_count = image_.u64(off + 136);
        c.guard_flags = image_.u32(off + 144);
        c.code_integrity_flags = image_.u16(off + 148);
    }
    return c;
}
PeResourceEntry PeParser::parse_resource_node(std::uint32_t rva, unsigned depth) const {
    PeResourceEntry node;
    if (depth > 3) return node;
    const std::uint32_t off = rva_to_offset(rva);
    node.id = image_.u32(off + 0);
    node.named = (node.id & 0x80000000u) != 0;
    if (node.named && valid_rva(rva + (node.id & 0x7fffffffu))) {
        const std::uint32_t no = rva_to_offset(rva + (node.id & 0x7fffffffu));
        std::uint16_t len = image_.u16(no);
        std::string wide;
        for (std::uint32_t k = 0; k < len && k < 256; ++k)
            wide.push_back(static_cast<char>(image_.u16(no + 2 + k * 2) & 0xff));
        node.name = wide;
    }
    const std::uint16_t named_count = image_.u16(off + 12);
    const std::uint16_t id_count    = image_.u16(off + 14);
    const std::uint32_t total = static_cast<std::uint32_t>(named_count) + id_count;
    if (total > kMaxResources) return node;
    for (std::uint32_t i = 0; i < total; ++i) {
        const std::uint32_t eo = off + 16 + i * 8;
        PeResourceEntry child;
        const std::uint32_t name_id = image_.u32(eo + 0);
        child.named = (name_id & 0x80000000u) != 0;
        if (child.named && valid_rva(rva + (name_id & 0x7fffffffu))) {
            const std::uint32_t no = rva_to_offset(rva + (name_id & 0x7fffffffu));
            const std::uint16_t len = image_.u16(no);
            for (std::uint32_t k = 0; k < len && k < 256; ++k)
                child.name.push_back(static_cast<char>(image_.u16(no + 2 + k * 2) & 0xff));
            child.id = name_id;
        } else {
            child.id = name_id & 0xffffu;
        }
        const std::uint32_t dir_or_data = image_.u32(eo + 4);
        if (dir_or_data & 0x80000000u) {
            const std::uint32_t sub_rva = rva + (dir_or_data & 0x7fffffffu);
            if (!valid_rva(sub_rva)) continue;
            child = parse_resource_node(sub_rva, depth + 1);
            child.id = name_id & 0xffffu;
            child.named = (name_id & 0x80000000u) != 0;
            if (child.named && valid_rva(rva + (name_id & 0x7fffffffu))) {
                const std::uint32_t no = rva_to_offset(rva + (name_id & 0x7fffffffu));
                const std::uint16_t len = image_.u16(no);
                child.name.clear();
                for (std::uint32_t k = 0; k < len && k < 256; ++k)
                    child.name.push_back(static_cast<char>(image_.u16(no + 2 + k * 2) & 0xff));
            }
        } else {
            std::uint32_t data_rva = dir_or_data;
            if (!valid_rva(data_rva)) data_rva = rva + dir_or_data;
            if (!valid_rva(data_rva)) continue;
            const std::uint32_t dobj = rva_to_offset(data_rva);
            child.data_rva = image_.u32(dobj + 0);
            child.data_size = image_.u32(dobj + 4);
            child.code_page = image_.u32(dobj + 8);
        }
        node.children.push_back(child);
    }
    return node;
}
std::vector<PeResourceEntry> PeParser::parse_resources() const {
    std::vector<PeResourceEntry> out;
    const PeDataDirectory dir = directory(kDirResource);
    if (dir.rva == 0 || !valid_rva(dir.rva)) return out;
    PeResourceEntry root = parse_resource_node(dir.rva, 0);
    out = root.children;
    return out;
}
PeTlsDirectory PeParser::parse_tls() const {
    PeTlsDirectory t;
    const PeDataDirectory dir = directory(kDirTLS);
    if (dir.rva == 0 || !valid_rva(dir.rva)) return t;
    const std::uint32_t off = rva_to_offset(dir.rva);
    const bool wide = is_pe32plus();
    const std::uint32_t w = wide ? 8 : 4;
    t.start_address_of_raw_data = wide ? image_.u64(off + 0) : image_.u32(off + 0);
    t.end_address_of_raw_data   = wide ? image_.u64(off + w) : image_.u32(off + w);
    t.address_of_index          = wide ? image_.u64(off + 2 * w) : image_.u32(off + 2 * w);
    t.address_of_callbacks      = wide ? image_.u64(off + 3 * w) : image_.u32(off + 3 * w);
    t.size_of_zero_fill         = image_.u32(off + 4 * w);
    t.characteristics           = image_.u32(off + 4 * w + 4);
    return t;
}
std::vector<PeCoffSymbol> PeParser::parse_coff_symbols() const {
    std::vector<PeCoffSymbol> out;
    if (symbol_table_offset_ == 0 || symbol_count_ == 0) return out;
    const std::uint64_t bytes = static_cast<std::uint64_t>(symbol_count_) * 18;
    if (static_cast<std::uint64_t>(symbol_table_offset_) + bytes > image_.size())
        return out;
    const std::uint32_t string_table = symbol_table_offset_ + static_cast<std::uint32_t>(bytes);
    for (std::uint32_t i = 0; i < symbol_count_ && out.size() < kMaxImports;) {
        const std::uint32_t o = symbol_table_offset_ + i * 18;
        PeCoffSymbol sym;
        if (image_.u32(o) == 0) {
            const std::uint32_t so = image_.u32(o + 4);
            sym.name = so < image_.size() ? image_.cstr(string_table + so) : "";
        } else {
            char raw[9] = {};
            for (int k = 0; k < 8; ++k) raw[k] = static_cast<char>(image_.u8(o + k));
            sym.name = std::string(raw);
        }
        sym.value = image_.u32(o + 8);
        sym.section_number = image_.i16(o + 12);
        sym.type = image_.u16(o + 14);
        sym.storage_class = image_.u8(o + 16);
        sym.number_of_aux_symbols = image_.u8(o + 17);
        out.push_back(sym);
        i += 1 + sym.number_of_aux_symbols;
    }
    return out;
}
std::vector<std::uint32_t> PeParser::parse_exception_table() const {
    std::vector<std::uint32_t> out;
    const PeDataDirectory dir = directory(kDirException);
    if (dir.rva == 0 || dir.size < 4 || !valid_rva(dir.rva)) return out;
    const std::uint32_t count = std::min(dir.size / 4, kMaxImports);
    for (std::uint32_t i = 0; i < count; ++i)
        out.push_back(image_.u32(rva_to_offset(dir.rva + i * 4)));
    return out;
}
std::vector<std::uint64_t> PeParser::parse_cfg_table() const {
    std::vector<std::uint64_t> out;
    const PeLoadConfig lc = parse_load_config();
    if (lc.guard_cf_function_table == 0 || lc.guard_cf_function_count == 0) return out;
    if (!valid_rva(va_to_rva(lc.guard_cf_function_table))) return out;
    const std::uint32_t count = static_cast<std::uint32_t>(
        std::min<std::uint64_t>(lc.guard_cf_function_count, kMaxImports));
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint64_t va = lc.guard_cf_function_table +
            static_cast<std::uint64_t>(i) * (is_pe32() ? 4 : 8);
        const std::uint32_t rva = va_to_rva(va);
        const std::uint32_t o = rva_to_offset(rva);
        out.push_back(is_pe32() ? image_.u32(o) : image_.u64(o));
    }
    return out;
}
std::uint32_t PeParser::compute_checksum(View image, std::uint32_t field_offset) {
    std::uint64_t sum = 0;
    const std::size_t n = image.size();
    for (std::size_t i = 0; i + 1 < n; i += 2) {
        if (i >= field_offset && i < field_offset + 4) continue;
        sum += image.u16(i);
        sum = (sum & 0xffffu) + (sum >> 16);
    }
    if (n & 1) {
        sum += image.u8(n - 1);
        sum = (sum & 0xffffu) + (sum >> 16);
    }
    sum = (sum & 0xffffu) + (sum >> 16);
    return static_cast<std::uint32_t>(sum & 0xffffu);
}
void PeParser::write_checksum(std::vector<std::uint8_t> &image) const {
    if (pe_offset_ == 0 || magic_ == 0) return;
    const std::uint32_t field = optional_offset() + 64;
    if (field + 4 > image.size()) return;
    const std::uint32_t value = compute_checksum(View(image.data(), image.size()), field);
    for (int i = 0; i < 4; ++i)
        image[field + static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(value >> (8 * i));
}
}
