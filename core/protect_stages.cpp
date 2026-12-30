#include "protect_stages.hpp"
#include "pe_parser.hpp"
#include "pe_protect.hpp"
#include "x86_to_r008.hpp"
#include "protected_pe.hpp"
#include "vm_compiler.hpp"
#include <algorithm>
#include <cstring>
#define packer packer20
#include "../addons/S20/pack.cpp"
#undef packer
namespace vmp {
namespace peprotect {
namespace {
bool reject(const char* text, std::string* err, std::string* reason) {
    if (reason != nullptr) *reason = text;
    if (err != nullptr) *err = text;
    return false;
}
void put16(std::uint8_t* p, std::uint16_t v) {
    p[0u] = static_cast<std::uint8_t>(v);
    p[1u] = static_cast<std::uint8_t>(v >> 8u);
}
void put32(std::uint8_t* p, std::uint32_t v) {
    for (unsigned i = 0u; i < 4u; ++i) p[i] = static_cast<std::uint8_t>(v >> (8u * i));
}
std::uint32_t get32(const std::uint8_t* p) {
    std::uint32_t v = 0u;
    for (unsigned i = 0u; i < 4u; ++i) v |= static_cast<std::uint32_t>(p[i]) << (8u * i);
    return v;
}
bool named(const std::uint8_t* header, const char* name) {
    for (unsigned i = 0u; i < 7u; ++i) {
        if (name[i] == '\0') return header[i] == 0u;
        if (header[i] != static_cast<std::uint8_t>(name[i])) return false;
    }
    return header[7u] == 0u;
}
void section_header(std::uint8_t* p, const char* name, std::uint32_t vsize,
                    std::uint32_t rva, std::uint32_t rawsize,
                    std::uint32_t rawptr, std::uint32_t flags) {
    std::memset(p, 0, 40u);
    for (unsigned i = 0u; i < 7u && name[i] != '\0'; ++i)
        p[i] = static_cast<std::uint8_t>(name[i]);
    put32(p + 8u, vsize);
    put32(p + 12u, rva);
    put32(p + 16u, rawsize);
    put32(p + 20u, rawptr);
    put32(p + 36u, flags);
}
std::vector<std::uint8_t> keystream(std::uint32_t seed, std::size_t size) {
    std::vector<std::uint8_t> key(size);
    std::uint32_t state = seed ^ 0x5A17C0DEu;
    for (std::size_t i = 0u; i < size; ++i) {
        state ^= state << 13u;
        state ^= state >> 17u;
        state ^= state << 5u;
        key[i] = static_cast<std::uint8_t>(state >> 24u);
    }
    return key;
}
}
bool apply_virtualize(std::vector<std::uint8_t>& image, std::uint32_t seed,
                      std::string* err, std::string* reason) {
    vmpfile::PeParser parser(vmpfile::View(image.data(), image.size()));
    try {
        if (!parser.parse()) return reject("virtualize: invalid PE image", err, reason);
    } catch (...) {
        return reject("virtualize: invalid PE image", err, reason);
    }
    const vmpfile::PeSection* source = parser.section_by_name(".s19src");
    if (source == nullptr || source->raw_size < 22u ||
        static_cast<std::uint64_t>(source->raw_offset) + source->raw_size > image.size())
        return reject("virtualize: no .s19src section with a mappable code run", err, reason);
    std::vector<s19::u8> code(image.begin() + static_cast<std::ptrdiff_t>(source->raw_offset),
                              image.begin() + static_cast<std::ptrdiff_t>(source->raw_offset + source->raw_size));
    const std::uint64_t base = parser.image_base() + source->virtual_address;
    const intel::CpuMode mode = parser.is_pe32() ? intel::CpuMode::M32 : intel::CpuMode::M64;
    s19::FrontendResult mapped;
    constexpr std::size_t kWindow = 22u;
    constexpr std::size_t kCap = 8192u;
    bool found = false;
    for (std::size_t at = 0u; at + kWindow <= code.size() && at < kCap; ++at) {
        std::vector<s19::u8> window(code.begin() + static_cast<std::ptrdiff_t>(at),
                                    code.begin() + static_cast<std::ptrdiff_t>(at + kWindow));
        mapped = s19::map_bytes(window, base + at, mode);
        if (mapped.ok && !mapped.commands.empty()) { found = true; break; }
    }
    if (!found) return reject("virtualize: no instruction run maps to r008 commands", err, reason);
    r008::CompileOptions options;
    options.encrypt = true;
    options.seed = seed;
    options.table_rva = 0x5286Cu;
    r008::CompileResult compiled;
    r008::compile_function(mapped.commands, options, compiled);
    if (compiled.stub_pool.empty() || compiled.encrypted.empty())
        return reject("virtualize: compiler emitted no VM payload", err, reason);
    std::vector<s19::u8> protected_pe;
    if (!s19::build_protected_pe(compiled, protected_pe))
        return reject("virtualize: protected PE build failed", err, reason);
    const vmpfile::View pv(protected_pe.data(), protected_pe.size());
    const std::size_t ppe = pv.u32(0x3cu);
    if (ppe + 24u > protected_pe.size() || pv.u32(ppe) != 0x00004550u)
        return reject("virtualize: protected PE header invalid", err, reason);
    const std::uint16_t pnsec = pv.u16(ppe + 6u);
    const std::uint16_t popt = pv.u16(ppe + 20u);
    const std::size_t psec = ppe + 24u + popt;
    if (pnsec < 3u || psec + 40u * pnsec > protected_pe.size())
        return reject("virtualize: protected PE sections invalid", err, reason);
    const std::uint8_t* vmp0 = nullptr;
    const std::uint8_t* vmp1 = nullptr;
    std::uint32_t vmp0_vsize = 0u;
    std::uint32_t vmp1_vsize = 0u;
    std::uint32_t vmp0_rawsize = 0u;
    std::uint32_t vmp1_rawsize = 0u;
    std::uint32_t vmp0_rawptr = 0u;
    std::uint32_t vmp1_rawptr = 0u;
    for (std::uint16_t i = 0u; i < pnsec; ++i) {
        const std::uint8_t* h = protected_pe.data() + psec + 40u * i;
        if (named(h, ".vmp0")) {
            vmp0 = h;
            vmp0_vsize = get32(h + 8u);
            vmp0_rawsize = get32(h + 16u);
            vmp0_rawptr = get32(h + 20u);
        } else if (named(h, ".vmp1")) {
            vmp1 = h;
            vmp1_vsize = get32(h + 8u);
            vmp1_rawsize = get32(h + 16u);
            vmp1_rawptr = get32(h + 20u);
        }
    }
    if (vmp0 == nullptr || vmp1 == nullptr ||
        static_cast<std::uint64_t>(vmp0_rawptr) + vmp0_rawsize > protected_pe.size() ||
        static_cast<std::uint64_t>(vmp1_rawptr) + vmp1_rawsize > protected_pe.size())
        return reject("virtualize: VM sections missing from protected PE", err, reason);
    const std::uint32_t file_align = parser.file_alignment() != 0u ? parser.file_alignment() : 0x200u;
    const std::uint32_t section_align = parser.section_alignment() != 0u ? parser.section_alignment() : 0x1000u;
    std::uint64_t last_rva = 0u;
    for (const vmpfile::PeSection& section : parser.sections()) {
        const std::uint64_t end = static_cast<std::uint64_t>(section.virtual_address) +
                                  std::max(section.virtual_size, section.raw_size);
        if (end > last_rva) last_rva = end;
    }
    const std::uint64_t vm0_rva_raw = (last_rva + section_align - 1u) & ~(static_cast<std::uint64_t>(section_align) - 1u);
    const std::uint64_t vm1_rva_raw = (vm0_rva_raw + vmp0_vsize + section_align - 1u) & ~(static_cast<std::uint64_t>(section_align) - 1u);
    if (vm1_rva_raw + vmp1_vsize > 0xFFFFFFFFULL)
        return reject("virtualize: VM RVA overflow", err, reason);
    const std::uint64_t raw_base = (image.size() + file_align - 1u) & ~(static_cast<std::uint64_t>(file_align) - 1u);
    const std::uint64_t vm0_ptr = raw_base;
    const std::uint64_t vm1_ptr = (vm0_ptr + vmp0_rawsize + file_align - 1u) & ~(static_cast<std::uint64_t>(file_align) - 1u);
    const std::uint64_t total = vm1_ptr + vmp1_rawsize;
    if (total > 0xFFFFFFFFULL) return reject("virtualize: VM file offset overflow", err, reason);
    const std::size_t table = static_cast<std::size_t>(parser.pe_offset()) + 24u +
                              static_cast<std::size_t>(parser.size_of_optional_header());
    const std::uint16_t nsec = parser.number_of_sections();
    if (table + 40u * (static_cast<std::size_t>(nsec) + 2u) > parser.size_of_headers())
        return reject("virtualize: section table exceeds headers", err, reason);
    image.resize(static_cast<std::size_t>(total), 0u);
    std::memcpy(image.data() + vm0_ptr, protected_pe.data() + vmp0_rawptr, vmp0_rawsize);
    std::memcpy(image.data() + vm1_ptr, protected_pe.data() + vmp1_rawptr, vmp1_rawsize);
    section_header(image.data() + table + 40u * nsec, ".vmp0", vmp0_vsize,
                   static_cast<std::uint32_t>(vm0_rva_raw), vmp0_rawsize,
                   static_cast<std::uint32_t>(vm0_ptr), 0x60000020u);
    section_header(image.data() + table + 40u * (nsec + 1u), ".vmp1", vmp1_vsize,
                   static_cast<std::uint32_t>(vm1_rva_raw), vmp1_rawsize,
                   static_cast<std::uint32_t>(vm1_ptr), 0x40000040u);
    put16(image.data() + parser.pe_offset() + 6u, static_cast<std::uint16_t>(nsec + 2u));
    const std::uint32_t new_image_size = static_cast<std::uint32_t>(
        (vm1_rva_raw + vmp1_vsize + section_align - 1u) & ~(static_cast<std::uint64_t>(section_align) - 1u));
    put32(image.data() + parser.optional_offset() + 56u, new_image_size);
    std::uint32_t entry = parser.address_of_entry_point();
    std::uint32_t entry_offset = 0u;
    try { entry_offset = parser.rva_to_offset(entry); } catch (...) { entry_offset = 0u; }
    if (entry_offset == 0u) {
        entry = source->virtual_address;
        try { entry_offset = parser.rva_to_offset(entry); } catch (...) { entry_offset = 0u; }
    }
    if (entry == 0u || entry_offset == 0u ||
        static_cast<std::uint64_t>(entry_offset) + 5u > image.size())
        return reject("virtualize: entry point outside file", err, reason);
    put32(image.data() + parser.optional_offset() + 16u, entry);
    image[entry_offset] = 0xE9u;
    const std::int64_t rel = static_cast<std::int64_t>(vm0_rva_raw) -
                             static_cast<std::int64_t>(entry) - 5;
    put32(image.data() + entry_offset + 1u, static_cast<std::uint32_t>(static_cast<std::int32_t>(rel)));
    return true;
}
bool apply_pack(std::vector<std::uint8_t>& image, std::uint32_t seed,
                std::string* err, std::string* reason) {
    vmp311::packer20::PeInfo pe;
    if (!vmp311::packer20::parse_pe(image, pe, err))
        return reject("pack: invalid PE image", err, reason);
    const vmp311::packer20::SectionSpec* target = nullptr;
    for (std::uint32_t i = 0u; i < pe.section_count; ++i) {
        if (pe.sections[i].name == ".s20src" && pe.sections[i].raw_size != 0u &&
            pe.sections[i].virtual_size != 0u) {
            target = &pe.sections[i];
            break;
        }
    }
    if (target == nullptr || static_cast<std::uint64_t>(target->raw_ptr) + target->raw_size > image.size())
        return reject("pack: no .s20src section with packable bytes", err, reason);
    const std::vector<std::uint8_t> plaintext(
        image.begin() + static_cast<std::ptrdiff_t>(target->raw_ptr),
        image.begin() + static_cast<std::ptrdiff_t>(target->raw_ptr + target->raw_size));
    const std::vector<std::uint8_t> compressed = vmp311::packer20::rle_compress(plaintext);
    vmp311::packer20::VariantSpec spec;
    std::vector<vmp311::packer20::SectionSpec> sections;
    std::uint32_t dest = 0u;
    std::uint32_t payload_ptr = 0u;
    std::uint32_t delta = 0u;
    if (!vmp311::packer20::build_arbitrary_spec(pe, plaintext.size(), compressed.size(),
                                                 image.size(), spec, sections, dest,
                                                 payload_ptr, delta, err))
        return reject("pack: cannot build arbitrary section spec", err, reason);
    const vmp311::packer20::SectionSpec* payload = vmp311::packer20::find_section(spec, spec.payload_name);
    if (payload == nullptr) return reject("pack: payload section missing", err, reason);
    std::vector<std::uint8_t> packed = image;
    packed.resize(static_cast<std::size_t>(payload->raw_ptr) + payload->raw_size, 0u);
    if (!vmp311::packer20::apply_header_fixes(packed, pe, spec, sections, err))
        return reject("pack: header fixes failed", err, reason);
    const std::vector<vmp311::packer20::XutAnchor> anchors = vmp311::packer20::evidence_anchors();
    const std::uint64_t key_size = static_cast<std::uint64_t>(anchors[0u].key_offset) + compressed.size();
    const std::vector<std::uint8_t> key = keystream(seed, static_cast<std::size_t>(key_size));
    const std::vector<vmp311::packer20::PayloadRegion> regions = {
        vmp311::packer20::PayloadRegion{payload_ptr + delta, dest, anchors[0u].key_offset,
                                        vmp311::packer20::RegionKind::Encrypted, compressed}};
    if (!vmp311::packer20::emit_payload(packed, spec, regions, key, err))
        return reject("pack: payload emission failed", err, reason);
    std::vector<std::uint8_t> check(static_cast<std::size_t>(spec.size_of_image), 0u);
    if (!vmp311::packer20::materialize_sections(packed, spec, regions, key, check, err))
        return reject("pack: section round-trip failed", err, reason);
    image = std::move(packed);
    return true;
}
}
}
