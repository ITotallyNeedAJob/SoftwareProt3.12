#include "pack.hpp"
#include <algorithm>
#include <cstring>
#include <fstream>
#include <limits>
namespace vmp312::packer {
namespace {
std::uint16_t get16(const std::vector<std::uint8_t>& d, std::size_t o) {
    return static_cast<std::uint16_t>(d[o]) | static_cast<std::uint16_t>(static_cast<std::uint16_t>(d[o + 1u]) << 8u);
}
std::uint32_t get32(const std::vector<std::uint8_t>& d, std::size_t o) {
    return static_cast<std::uint32_t>(d[o]) | (static_cast<std::uint32_t>(d[o + 1u]) << 8u) | (static_cast<std::uint32_t>(d[o + 2u]) << 16u) | (static_cast<std::uint32_t>(d[o + 3u]) << 24u);
}
std::uint64_t get64(const std::vector<std::uint8_t>& d, std::size_t o) {
    return static_cast<std::uint64_t>(get32(d, o)) | (static_cast<std::uint64_t>(get32(d, o + 4u)) << 32u);
}
void put16(std::uint8_t* p, std::uint16_t v) {
    p[0] = static_cast<std::uint8_t>(v & 0xffu);
    p[1] = static_cast<std::uint8_t>((v >> 8u) & 0xffu);
}
void put32(std::uint8_t* p, std::uint32_t v) {
    p[0] = static_cast<std::uint8_t>(v & 0xffu);
    p[1] = static_cast<std::uint8_t>((v >> 8u) & 0xffu);
    p[2] = static_cast<std::uint8_t>((v >> 16u) & 0xffu);
    p[3] = static_cast<std::uint8_t>((v >> 24u) & 0xffu);
}
bool range_ok(std::size_t total, std::uint64_t off, std::uint64_t len) {
    return off <= total && len <= static_cast<std::uint64_t>(total) - off;
}
bool align_up(std::uint64_t v, std::uint32_t a, std::uint64_t& out) {
    if (a == 0u) return false;
    const std::uint64_t r = v % static_cast<std::uint64_t>(a);
    const std::uint64_t add = r == 0u ? 0u : static_cast<std::uint64_t>(a) - r;
    if (v > std::numeric_limits<std::uint64_t>::max() - add) return false;
    out = v + add;
    return true;
}
std::uint32_t rotr(std::uint32_t x, unsigned n) {
    return (x >> n) | (x << (32u - n));
}
void sha_block(std::uint32_t h[8u], const std::uint8_t* p) {
    static const std::uint32_t k[64u] = {
        0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
        0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
        0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
        0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
        0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
        0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
        0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
        0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u};
    std::uint32_t w[64u] = {};
    for (std::size_t i = 0u; i < 16u; ++i) {
        w[i] = (static_cast<std::uint32_t>(p[4u * i]) << 24u) | (static_cast<std::uint32_t>(p[4u * i + 1u]) << 16u) | (static_cast<std::uint32_t>(p[4u * i + 2u]) << 8u) | static_cast<std::uint32_t>(p[4u * i + 3u]);
    }
    for (std::size_t i = 16u; i < 64u; ++i) {
        const std::uint32_t s0 = rotr(w[i - 15u], 7u) ^ rotr(w[i - 15u], 18u) ^ (w[i - 15u] >> 3u);
        const std::uint32_t s1 = rotr(w[i - 2u], 17u) ^ rotr(w[i - 2u], 19u) ^ (w[i - 2u] >> 10u);
        w[i] = w[i - 16u] + s0 + w[i - 7u] + s1;
    }
    std::uint32_t a = h[0u], b = h[1u], c = h[2u], d = h[3u];
    std::uint32_t e = h[4u], f = h[5u], g = h[6u], hh = h[7u];
    for (std::size_t i = 0u; i < 64u; ++i) {
        const std::uint32_t s1 = rotr(e, 6u) ^ rotr(e, 11u) ^ rotr(e, 25u);
        const std::uint32_t ch = (e & f) ^ ((~e) & g);
        const std::uint32_t t1 = hh + s1 + ch + k[i] + w[i];
        const std::uint32_t s0 = rotr(a, 2u) ^ rotr(a, 13u) ^ rotr(a, 22u);
        const std::uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        const std::uint32_t t2 = s0 + maj;
        hh = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }
    h[0u] += a;
    h[1u] += b;
    h[2u] += c;
    h[3u] += d;
    h[4u] += e;
    h[5u] += f;
    h[6u] += g;
    h[7u] += hh;
}
std::array<std::uint8_t, 40u> encode_section_header(const SectionSpec& s) {
    std::array<std::uint8_t, 40u> out{};
    const std::size_t n = std::min<std::size_t>(s.name.size(), 8u);
    for (std::size_t i = 0u; i < 8u; ++i) {
        out[i] = i < n ? static_cast<std::uint8_t>(s.name[i]) : 0u;
    }
    put32(out.data() + 8u, s.virtual_size);
    put32(out.data() + 12u, s.rva);
    put32(out.data() + 16u, s.raw_size);
    put32(out.data() + 20u, s.raw_ptr);
    put32(out.data() + 36u, s.flags);
    return out;
}
bool rva_in_zero_raw(const VariantSpec& spec, std::uint32_t rva, std::size_t n) {
    for (std::uint32_t i = 0u; i < spec.section_count; ++i) {
        const SectionSpec& s = spec.sections[i];
        if (s.raw_size != 0u) continue;
        const std::uint64_t span = static_cast<std::uint64_t>(std::max(s.virtual_size, s.raw_size));
        if (static_cast<std::uint64_t>(rva) >= s.rva && static_cast<std::uint64_t>(rva) + n <= static_cast<std::uint64_t>(s.rva) + span) {
            return true;
        }
    }
    return false;
}
}
std::vector<XutAnchor> evidence_anchors() {
    return {
        {".text", 0x001000u, 0x00a35d11u, 0x00313ecau, 0x00000000u, 0xb8u, 0x6au, 0xd2u, "6a75d44969889183553ba54d0a600f212b199b658c7b4bbd0a61fd8a0c03c626"},
        {".rdata", 0x00a37000u, 0x013c9cf8u, 0x0071dd1bu, 0x00a35d11u, 0x22u, 0xb0u, 0x92u, "052c3d931fb47733a2144770baeb438f116fbf1bf08e2f050d179cba1131f340"},
        {".data", 0x01e01000u, 0x0002839cu, 0x026a075bu, 0x01dffa09u, 0x50u, 0xffu, 0xafu, "7ab183a4082228a75edfbc0a73d9600d6913c3717e9e2dffe76c6de6fbf8d050"},
        {".qtmetad", 0x01e2a000u, 0x00000110u, 0x0265a993u, 0x01e27da5u, 0x97u, 0x51u, 0xc6u, "b99fa4213f3055b83ac23e2c2d5c375718a480c7b78e7d6f5b28ee3fc3d693a2"},
        {".S#;", 0x01e2c000u, 0x00edc26bu, 0x01807749u, 0x01e27eb5u, 0x34u, 0x55u, 0x61u, "ec7766a891299912f5e119bac0ff76e849262db8a7982b90ae656338e51f9901"},
    };
}
std::uint32_t evidence_payload_raw_ptr() {
    return 0x00000600u;
}
std::uint64_t evidence_keystream_size() {
    return 0x02d04120ull;
}
bool load_file(const std::string& path, std::vector<std::uint8_t>& data, std::string* err) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) {
        if (err != nullptr) *err = "open failed";
        return false;
    }
    const std::streamoff n = f.tellg();
    if (n < 0) {
        if (err != nullptr) *err = "size failed";
        return false;
    }
    f.seekg(0, std::ios::beg);
    data.assign(static_cast<std::size_t>(n), 0u);
    f.read(reinterpret_cast<char*>(data.data()), n);
    if (!f || static_cast<std::streamoff>(f.gcount()) != n) {
        data.clear();
        if (err != nullptr) *err = "short read";
        return false;
    }
    return true;
}
bool parse_pe(const std::vector<std::uint8_t>& file, PeInfo& out, std::string* err) {
    if (file.size() < 0x40u) {
        if (err != nullptr) *err = "not a PE";
        return false;
    }
    const std::size_t pe = get32(file, 0x3cu);
    if (!range_ok(file.size(), pe, 24u) || file[pe] != 'P' || file[pe + 1u] != 'E' || file[pe + 2u] != 0u || file[pe + 3u] != 0u) {
        if (err != nullptr) *err = "bad PE signature";
        return false;
    }
    const std::uint16_t machine = get16(file, pe + 4u);
    const std::uint16_t count = get16(file, pe + 6u);
    const std::uint16_t optsz = get16(file, pe + 20u);
    const std::size_t opt = pe + 24u;
    if (count == 0u || optsz < 96u || !range_ok(file.size(), opt, optsz)) {
        if (err != nullptr) *err = "bad optional header";
        return false;
    }
    const std::uint16_t magic = get16(file, opt);
    std::uint64_t base = 0u;
    if (magic == 0x10bu) {
        base = get32(file, opt + 28u);
    } else if (magic == 0x20bu) {
        base = get64(file, opt + 24u);
    } else {
        if (err != nullptr) *err = "bad optional magic";
        return false;
    }
    const std::size_t table = opt + optsz;
    if (!range_ok(file.size(), table, static_cast<std::uint64_t>(count) * 40u)) {
        if (err != nullptr) *err = "section table outside file";
        return false;
    }
    const std::uint32_t sa = get32(file, opt + 32u);
    const std::uint32_t fa = get32(file, opt + 36u);
    if (sa == 0u || fa == 0u) {
        if (err != nullptr) *err = "bad alignments";
        return false;
    }
    out.machine = machine;
    out.magic = magic;
    out.image_base = base;
    out.entry_rva = get32(file, opt + 16u);
    out.pe_offset = static_cast<std::uint32_t>(pe);
    out.optional_offset = static_cast<std::uint32_t>(opt);
    out.optional_size = optsz;
    out.section_table_offset = static_cast<std::uint32_t>(table);
    out.size_of_image = get32(file, opt + 56u);
    out.size_of_headers = get32(file, opt + 60u);
    out.section_alignment = sa;
    out.file_alignment = fa;
    out.section_count = count;
    out.sections.clear();
    out.sections.reserve(count);
    for (std::uint32_t i = 0u; i < count; ++i) {
        const std::size_t h = table + static_cast<std::size_t>(i) * 40u;
        char name[9] = {};
        for (std::size_t j = 0u; j < 8u; ++j) {
            name[j] = static_cast<char>(file[h + j] == 0u ? ' ' : file[h + j]);
        }
        name[8] = '\0';
        std::string nm(name);
        while (!nm.empty() && nm.back() == ' ') nm.pop_back();
        const std::uint32_t vs = get32(file, h + 8u);
        const std::uint32_t rva = get32(file, h + 12u);
        const std::uint32_t rs = get32(file, h + 16u);
        const std::uint32_t rp = get32(file, h + 20u);
        const std::uint32_t fl = get32(file, h + 36u);
        const std::uint64_t span = static_cast<std::uint64_t>(rva) + static_cast<std::uint64_t>(std::max(vs, rs));
        if (span > std::numeric_limits<std::uint32_t>::max() || (rs != 0u && !range_ok(file.size(), rp, rs))) {
            if (err != nullptr) *err = "bad section bounds";
            return false;
        }
        out.sections.push_back(SectionSpec{nm, rva, vs, rs, rp, fl});
    }
    return true;
}
const SectionSpec* find_section(const VariantSpec& spec, const std::string& name) {
    for (std::uint32_t i = 0u; i < spec.section_count; ++i) {
        if (spec.sections[i].name == name) return &spec.sections[i];
    }
    return nullptr;
}
bool build_artifact_spec(const PeInfo& pe, VariantSpec& spec, std::vector<SectionSpec>& sections, std::string* err) {
    sections = pe.sections;
    spec.machine = pe.machine;
    spec.image_base = pe.image_base;
    spec.entry_rva = pe.entry_rva;
    spec.pe_offset = pe.pe_offset;
    spec.optional_offset = pe.optional_offset;
    spec.section_table_offset = pe.section_table_offset;
    spec.size_of_image = pe.size_of_image;
    spec.size_of_headers = pe.size_of_headers;
    spec.section_alignment = pe.section_alignment;
    spec.file_alignment = pe.file_alignment;
    spec.section_count = pe.section_count;
    spec.sections = sections.data();
    spec.payload_name = ".XUT";
    spec.label = "S20-ARTIFACT";
    for (std::uint32_t i = 0u; i < spec.section_count; ++i) {
        if (sections[i].name == spec.payload_name) {
            const SectionSpec& p = sections[i];
            for (const XutAnchor& a : evidence_anchors()) {
                if (a.cipher_file_offset < p.raw_ptr || !range_ok(p.raw_size, static_cast<std::uint64_t>(a.cipher_file_offset) - p.raw_ptr, a.size) || !rva_in_zero_raw(spec, a.plaintext_rva, a.size) || static_cast<std::uint64_t>(a.key_offset) + a.size > evidence_keystream_size()) {
                    if (err != nullptr) *err = "artifact evidence outside spec";
                    return false;
                }
            }
            return true;
        }
    }
    if (err != nullptr) *err = "payload section missing";
    return false;
}
bool build_arbitrary_spec(const PeInfo& pe, std::size_t plaintext_size, std::size_t compressed_size, std::size_t file_size, VariantSpec& spec, std::vector<SectionSpec>& sections, std::uint32_t& dest_rva, std::uint32_t& payload_raw_ptr, std::uint32_t& region_delta, std::string* err) {
    if (plaintext_size == 0u || compressed_size == 0u) {
        if (err != nullptr) *err = "empty region";
        return false;
    }
    const std::uint32_t payload_rp = evidence_payload_raw_ptr();
    const std::vector<XutAnchor> anchors = evidence_anchors();
    if (anchors[0].cipher_file_offset < payload_rp) {
        if (err != nullptr) *err = "bad evidence delta";
        return false;
    }
    region_delta = anchors[0].cipher_file_offset - payload_rp;
    std::uint64_t last_end = 0u;
    for (std::uint32_t i = 0u; i < pe.section_count; ++i) {
        const SectionSpec& s = pe.sections[i];
        const std::uint64_t end = static_cast<std::uint64_t>(s.rva) + static_cast<std::uint64_t>(std::max(s.virtual_size, s.raw_size));
        if (end > last_end) last_end = end;
    }
    std::uint64_t d = 0u;
    std::uint64_t dsz = 0u;
    std::uint64_t prp = 0u;
    std::uint64_t prs = 0u;
    std::uint64_t prv = 0u;
    std::uint64_t soi = 0u;
    if (!align_up(last_end, pe.section_alignment, d) || d > std::numeric_limits<std::uint32_t>::max() || !align_up(std::max(plaintext_size, compressed_size), pe.section_alignment, dsz) || dsz > std::numeric_limits<std::uint32_t>::max() || !align_up(file_size, pe.file_alignment, prp) || prp > std::numeric_limits<std::uint32_t>::max() || !align_up(static_cast<std::uint64_t>(region_delta) + compressed_size, pe.file_alignment, prs) || prs > std::numeric_limits<std::uint32_t>::max() || !align_up(d + dsz, pe.section_alignment, prv) || prv > std::numeric_limits<std::uint32_t>::max() || !align_up(prv + prs, pe.section_alignment, soi) || soi > std::numeric_limits<std::uint32_t>::max()) {
        if (err != nullptr) *err = "derived RVA overflow";
        return false;
    }
    dest_rva = static_cast<std::uint32_t>(d);
    payload_raw_ptr = static_cast<std::uint32_t>(prp);
    sections = pe.sections;
    sections.push_back(SectionSpec{".s20dst", dest_rva, static_cast<std::uint32_t>(dsz), 0u, 0u, 0x68000020u});
    sections.push_back(SectionSpec{".XUT", static_cast<std::uint32_t>(prv), static_cast<std::uint32_t>(std::max<std::uint64_t>(compressed_size, dsz)), static_cast<std::uint32_t>(prs), payload_raw_ptr, 0x68000020u});
    spec.machine = pe.machine;
    spec.image_base = pe.image_base;
    spec.entry_rva = pe.entry_rva;
    spec.pe_offset = pe.pe_offset;
    spec.optional_offset = pe.optional_offset;
    spec.section_table_offset = pe.section_table_offset;
    spec.size_of_image = static_cast<std::uint32_t>(soi);
    spec.size_of_headers = pe.size_of_headers;
    spec.section_alignment = pe.section_alignment;
    spec.file_alignment = pe.file_alignment;
    spec.section_count = static_cast<std::uint32_t>(sections.size());
    spec.sections = sections.data();
    spec.payload_name = ".XUT";
    spec.label = "S20-ARBITRARY";
    if (spec.section_table_offset + static_cast<std::uint64_t>(spec.section_count) * 40u > spec.size_of_headers) {
        if (err != nullptr) *err = "section table exceeds headers";
        return false;
    }
    return true;
}
bool apply_header_fixes(std::vector<std::uint8_t>& packed, const PeInfo& pe, const VariantSpec& spec, const std::vector<SectionSpec>& sections, std::string* err) {
    const std::uint64_t need = static_cast<std::uint64_t>(spec.section_table_offset) + static_cast<std::uint64_t>(spec.section_count) * 40u;
    if (!range_ok(packed.size(), need, 0u) || !range_ok(packed.size(), pe.pe_offset, 8u) || !range_ok(packed.size(), pe.optional_offset, 60u)) {
        if (err != nullptr) *err = "header fix outside file";
        return false;
    }
    put16(packed.data() + pe.pe_offset + 6u, static_cast<std::uint16_t>(spec.section_count));
    put32(packed.data() + pe.optional_offset + 56u, spec.size_of_image);
    for (std::uint32_t i = 0u; i < spec.section_count; ++i) {
        const std::array<std::uint8_t, 40u> h = encode_section_header(sections[i]);
        std::memcpy(packed.data() + spec.section_table_offset + static_cast<std::size_t>(i) * 40u, h.data(), h.size());
    }
    return true;
}
bool emit_payload(std::vector<std::uint8_t>& packed, const VariantSpec& spec, const std::vector<PayloadRegion>& regions, const std::vector<std::uint8_t>& key, std::string* err) {
    const SectionSpec* payload = find_section(spec, spec.payload_name);
    if (payload == nullptr) {
        if (err != nullptr) *err = "payload section missing";
        return false;
    }
    for (const PayloadRegion& r : regions) {
        const std::uint64_t begin = r.file_offset;
        const std::uint64_t end = begin + r.bytes.size();
        if (begin < payload->raw_ptr || end > static_cast<std::uint64_t>(payload->raw_ptr) + payload->raw_size || !range_ok(packed.size(), begin, r.bytes.size())) {
            if (err != nullptr) *err = "region outside payload";
            return false;
        }
        if (r.kind == RegionKind::Encrypted) {
            if (!range_ok(key.size(), r.key_offset, r.bytes.size()) || !rva_in_zero_raw(spec, r.dest_rva, r.bytes.size())) {
                if (err != nullptr) *err = "region lacks key or target";
                return false;
            }
            for (std::size_t i = 0u; i < r.bytes.size(); ++i) {
                packed[static_cast<std::size_t>(begin) + i] = static_cast<std::uint8_t>(r.bytes[i] ^ key[static_cast<std::size_t>(r.key_offset) + i]);
            }
        } else {
            for (std::size_t i = 0u; i < r.bytes.size(); ++i) {
                packed[static_cast<std::size_t>(begin) + i] = r.bytes[i];
            }
        }
    }
    return true;
}
bool materialize_sections(const std::vector<std::uint8_t>& packed, const VariantSpec& spec, const std::vector<PayloadRegion>& regions, const std::vector<std::uint8_t>& key, std::vector<std::uint8_t>& image, std::string* err) {
    for (const PayloadRegion& r : regions) {
        if (r.kind != RegionKind::Encrypted) continue;
        if (!range_ok(key.size(), r.key_offset, r.bytes.size()) || !range_ok(packed.size(), r.file_offset, r.bytes.size()) || !range_ok(image.size(), r.dest_rva, r.bytes.size()) || !rva_in_zero_raw(spec, r.dest_rva, r.bytes.size())) {
            if (err != nullptr) *err = "materialisation range outside image";
            return false;
        }
        for (std::size_t i = 0u; i < r.bytes.size(); ++i) {
            image[static_cast<std::size_t>(r.dest_rva) + i] = static_cast<std::uint8_t>(packed[static_cast<std::size_t>(r.file_offset) + i] ^ key[static_cast<std::size_t>(r.key_offset) + i]);
        }
    }
    return true;
}
std::vector<std::uint8_t> rle_compress(const std::vector<std::uint8_t>& input) {
    std::vector<std::uint8_t> out;
    const std::uint32_t n = static_cast<std::uint32_t>(input.size());
    out.push_back(static_cast<std::uint8_t>(n & 0xffu));
    out.push_back(static_cast<std::uint8_t>((n >> 8u) & 0xffu));
    out.push_back(static_cast<std::uint8_t>((n >> 16u) & 0xffu));
    out.push_back(static_cast<std::uint8_t>((n >> 24u) & 0xffu));
    std::size_t i = 0u;
    while (i < input.size()) {
        std::size_t run = 1u;
        while (run < 128u && i + run < input.size() && input[i + run] == input[i]) ++run;
        if (run >= 3u) {
            out.push_back(static_cast<std::uint8_t>(0x80u | static_cast<std::uint8_t>(run - 1u)));
            out.push_back(input[i]);
            i += run;
            continue;
        }
        std::vector<std::uint8_t> lit;
        while (i < input.size() && lit.size() < 128u) {
            if (!lit.empty() && i + 2u < input.size() && input[i] == input[i + 1u] && input[i] == input[i + 2u]) break;
            lit.push_back(input[i]);
            ++i;
        }
        out.push_back(static_cast<std::uint8_t>(lit.size() - 1u));
        out.insert(out.end(), lit.begin(), lit.end());
    }
    return out;
}
bool rle_decompress(const std::vector<std::uint8_t>& input, std::size_t expected, std::vector<std::uint8_t>& output, std::string* err) {
    if (input.size() < 4u) {
        if (err != nullptr) *err = "short stream";
        return false;
    }
    const std::uint32_t declared = static_cast<std::uint32_t>(input[0]) | (static_cast<std::uint32_t>(input[1]) << 8u) | (static_cast<std::uint32_t>(input[2]) << 16u) | (static_cast<std::uint32_t>(input[3]) << 24u);
    if (declared != expected) {
        if (err != nullptr) *err = "length mismatch";
        return false;
    }
    output.assign(expected, 0u);
    std::size_t pos = 0u;
    std::size_t i = 4u;
    while (pos < expected) {
        if (i >= input.size()) {
            if (err != nullptr) *err = "truncated token";
            return false;
        }
        const std::uint8_t c = input[i++];
        const std::size_t count = static_cast<std::size_t>(c & 0x7fu) + 1u;
        if ((c & 0x80u) != 0u) {
            if (i >= input.size() || pos + count > expected) {
                if (err != nullptr) *err = "bad repeat";
                return false;
            }
            const std::uint8_t b = input[i++];
            for (std::size_t j = 0u; j < count; ++j) output[pos + j] = b;
            pos += count;
        } else {
            if (i + count > input.size() || pos + count > expected) {
                if (err != nullptr) *err = "bad literal";
                return false;
            }
            for (std::size_t j = 0u; j < count; ++j) output[pos + j] = input[i + j];
            i += count;
            pos += count;
        }
    }
    return true;
}
bool sha256(const std::uint8_t* data, std::size_t size, std::array<std::uint8_t, 32u>& out) {
    std::uint32_t h[8u] = {0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au, 0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u};
    const std::size_t whole = size / 64u;
    for (std::size_t i = 0u; i < whole; ++i) sha_block(h, data + i * 64u);
    std::array<std::uint8_t, 128u> tail{};
    const std::size_t rem = size % 64u;
    for (std::size_t i = 0u; i < rem; ++i) tail[i] = data[whole * 64u + i];
    tail[rem] = 0x80u;
    const std::size_t end = rem < 56u ? 56u : 120u;
    const std::uint64_t bits = static_cast<std::uint64_t>(size) * 8u;
    for (std::size_t j = 0u; j < 8u; ++j) tail[end + j] = static_cast<std::uint8_t>(bits >> (56u - 8u * j));
    sha_block(h, tail.data());
    if (end == 120u) sha_block(h, tail.data() + 64u);
    for (std::size_t i = 0u; i < 8u; ++i) {
        out[4u * i] = static_cast<std::uint8_t>(h[i] >> 24u);
        out[4u * i + 1u] = static_cast<std::uint8_t>(h[i] >> 16u);
        out[4u * i + 2u] = static_cast<std::uint8_t>(h[i] >> 8u);
        out[4u * i + 3u] = static_cast<std::uint8_t>(h[i]);
    }
    return true;
}
std::string hex_string(const std::array<std::uint8_t, 32u>& hash) {
    static const char* digits = "0123456789abcdef";
    std::string s;
    s.reserve(64u);
    for (std::uint8_t b : hash) {
        s.push_back(digits[b >> 4u]);
        s.push_back(digits[b & 0x0fu]);
    }
    return s;
}
bool anchored_decrypt_ok(const std::vector<std::uint8_t>& cipher, const std::vector<std::uint8_t>& key, const XutAnchor& anchor, std::string* err) {
    if (!range_ok(cipher.size(), anchor.cipher_file_offset, anchor.size) || !range_ok(key.size(), anchor.key_offset, anchor.size)) {
        if (err != nullptr) *err = "anchor outside buffer";
        return false;
    }
    const std::uint8_t c0 = cipher[anchor.cipher_file_offset];
    const std::uint8_t k0 = key[anchor.key_offset];
    if (c0 != anchor.cipher_anchor || k0 != anchor.key_anchor || static_cast<std::uint8_t>(c0 ^ k0) != anchor.plain_anchor) {
        if (err != nullptr) *err = "anchor mismatch";
        return false;
    }
    return true;
}
}
