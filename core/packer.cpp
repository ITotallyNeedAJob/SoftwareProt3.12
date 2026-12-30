#include <string>
#include "packer.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <limits>
#include <utility>
namespace vmp312::packer {
namespace {
void put32(std::uint8_t* p, std::uint32_t v) {
    p[0] = static_cast<std::uint8_t>(v & 0xffu);
    p[1] = static_cast<std::uint8_t>((v >> 8u) & 0xffu);
    p[2] = static_cast<std::uint8_t>((v >> 16u) & 0xffu);
    p[3] = static_cast<std::uint8_t>(v >> 24u);
}
std::uint16_t get16(const std::uint8_t* p) {
    return static_cast<std::uint16_t>(p[0] | (static_cast<std::uint16_t>(p[1]) << 8u));
}
std::uint32_t get32(const std::uint8_t* p) {
    return static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8u) |
           (static_cast<std::uint32_t>(p[2]) << 16u) |
           (static_cast<std::uint32_t>(p[3]) << 24u);
}
std::uint64_t get64(const std::uint8_t* p) {
    return static_cast<std::uint64_t>(get32(p)) |
           (static_cast<std::uint64_t>(get32(p + 4)) << 32u);
}
void put64(std::uint8_t* p, std::uint64_t v) {
    put32(p, static_cast<std::uint32_t>(v & 0xffffffffu));
    put32(p + 4, static_cast<std::uint32_t>(v >> 32u));
}
int hex_nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
std::string hex_offset(std::uint64_t v) {
    static const char* kDigits = "0123456789abcdef";
    char buf[19] = {};
    buf[0] = '0';
    buf[1] = 'x';
    int pos = 17;
    if (v == 0u) {
        buf[2] = '0';
        pos = 2;
    } else {
        while (v != 0u) {
            buf[pos--] = kDigits[v & 0xfu];
            v >>= 4u;
        }
    }
    return std::string(buf, static_cast<std::size_t>(pos + 1));
}
bool range_ok(std::size_t total, std::uint64_t off, std::uint64_t len) {
    return off <= total && len <= static_cast<std::uint64_t>(total) - off;
}
const SectionSpec kGuiX86Sections[] = {
    {".text",    0x001000u, 0x00a35d11u, 0x00000000u, 0x00000000u, 0x68000020u},
    {".rdata",   0x00a37000u, 0x013c9cf8u, 0x00000000u, 0x00000000u, 0x48000040u},
    {".data",    0x01e01000u, 0x0002839cu, 0x00000000u, 0x00000000u, 0xc0000040u},
    {".qtmetad", 0x01e2a000u, 0x00000110u, 0x00000000u, 0x00000000u, 0x58000040u},
    {"_RDATA",   0x01e2b000u, 0x00000124u, 0x00000000u, 0x00000000u, 0x48000040u},
    {".S#;",     0x01e2c000u, 0x00edc26bu, 0x00000000u, 0x00000000u, 0x68000020u},
    {".c4-",     0x02d09000u, 0x0000008cu, 0x00000200u, 0x00000400u, 0xc0000040u},
    {".XUT",     0x02d0a000u, 0x02ae73c0u, 0x02ae7400u, 0x00000600u, 0x68000020u},
    {".rsrc",    0x057f2000u, 0x00054aedu, 0x00054c00u, 0x02ae7a00u, 0x40000040u},
    {".reloc",   0x05847000u, 0x00000854u, 0x00000a00u, 0x02b3c600u, 0x42000040u},
};
const SectionSpec kGuiX64Sections[] = {
    {".text",    0x001000u, 0x00bf7012u, 0x00000000u, 0x00000000u, 0x68000020u},
    {".rdata",   0x00bf9000u, 0x015196e4u, 0x00000000u, 0x00000000u, 0x48000040u},
    {".data",    0x02113000u, 0x00038bfcu, 0x00000000u, 0x00000000u, 0xc0000040u},
    {".pdata",   0x0214c000u, 0x0008ecb0u, 0x00000000u, 0x00000000u, 0x48000040u},
    {".qtmetad", 0x021db000u, 0x00000110u, 0x00000000u, 0x00000000u, 0x58000040u},
    {"_RDATA",   0x021dc000u, 0x00000110u, 0x00000000u, 0x00000000u, 0x48000040u},
    {".CON",     0x021dd000u, 0x11e8c3cu, 0x00000000u, 0x00000000u, 0x68000020u},
    {".N:z",     0x033c6000u, 0x00000110u, 0x00000200u, 0x00000400u, 0xc0000040u},
    {".#d;",     0x033c7000u, 0x2ed7378u, 0x2ed7400u, 0x00000600u, 0x68000060u},
    {".rsrc",    0x0629f000u, 0x00054b05u, 0x00054c00u, 0x02ed7a00u, 0x40000040u},
    {".reloc",   0x062f4000u, 0x000000a4u, 0x00000200u, 0x02f2c600u, 0x42000040u},
};
const SectionSpec kConX86Sections[] = {
    {".text",    0x001000u, 0x00309f4au, 0x00000000u, 0x00000000u, 0x68000020u},
    {".rdata",   0x0030b000u, 0x010bcea0u, 0x00000000u, 0x00000000u, 0x48000040u},
    {".data",    0x013c8000u, 0x000112ecu, 0x00000000u, 0x00000000u, 0xc0000040u},
    {".;kf",     0x013da000u, 0x00d37237u, 0x00000000u, 0x00000000u, 0x68000020u},
    {".:'X",     0x02112000u, 0x00000040u, 0x00000200u, 0x00000400u, 0xc0000040u},
    {".99U",     0x02113000u, 0x02439120u, 0x02439200u, 0x00000600u, 0x68000020u},
    {".rsrc",    0x0454d000u, 0x00054aedu, 0x00054c00u, 0x02439800u, 0x40000040u},
    {".reloc",   0x045a2000u, 0x000007a8u, 0x00000800u, 0x0248e400u, 0x42000040u},
};
const SectionSpec kConX64Sections[] = {
    {".text",    0x001000u, 0x00361580u, 0x00000000u, 0x00000000u, 0x68000020u},
    {".rdata",   0x00363000u, 0x01120788u, 0x00000000u, 0x00000000u, 0x48000040u},
    {".data",    0x01484000u, 0x000189d8u, 0x00000000u, 0x00000000u, 0xc0000040u},
    {".pdata",   0x0149d000u, 0x0001db2cu, 0x00000000u, 0x00000000u, 0x48000040u},
    {".;CG",     0x014bb000u, 0x1306305u, 0x00000000u, 0x00000000u, 0x68000020u},
    {".f{<",     0x027c2000u, 0x00000078u, 0x00000200u, 0x00000400u, 0xc0000040u},
    {".O$0",     0x027c3000u, 0x2b077ecu, 0x2b07800u, 0x00000600u, 0x68000060u},
    {".rsrc",    0x052cb000u, 0x00054b05u, 0x00054c00u, 0x02b07e00u, 0x40000040u},
    {".reloc",   0x05320000u, 0x000000a4u, 0x00000200u, 0x02b5ca00u, 0x42000040u},
};
const VariantSpec kSpecs[] = {
    {Variant::GuiX86, "CAP-GUI-X86", "gui_x86",
     0x014cu, 0x00400000u, 0x053d8bf4u, 0x026cf1f4u, 0x00000178u,
     0x05848000u, 0x400u, 0x1000u, 0x200u,
     0x05424560u, 0x104u, 0x02d09000u, 0x64u, 0x02ebd7c0u, 0x18u,
     0x05847000u, 0x854u, 10u, kGuiX86Sections, ".XUT", ".c4-", ".reloc"},
    {Variant::GuiX64, "CAP-GUI-X64", "gui_x64",
     0x8664u, 0x140000000ULL, 0x03ae6d50u, 0x00720350u, 0x00000188u,
     0x062f5000u, 0x400u, 0x1000u, 0x200u,
     0x04bd70c0u, 0x104u, 0x033c6000u, 0xc8u, 0x0506c460u, 0x28u,
     0x062f4000u, 0xa4u, 11u, kGuiX64Sections, ".#d;", ".N:z", ".reloc"},
    {Variant::ConX86, "CAP-CON-X86", "con_x86",
     0x014cu, 0x00400000u, 0x0211fd4du, 0x0000d34du, 0x00000178u,
     0x045a3000u, 0x400u, 0x1000u, 0x200u,
     0x02121ce8u, 0x50u, 0x02112000u, 0x1cu, 0x033472dcu, 0x18u,
     0x045a2000u, 0x7a8u, 8u, kConX86Sections, ".99U", ".:'X", ".reloc"},
    {Variant::ConX64, "CAP-CON-X64", "con_x64",
     0x8664u, 0x140000000ULL, 0x03f57e74u, 0x01795474u, 0x00000188u,
     0x05321000u, 0x400u, 0x1000u, 0x200u,
     0x050fa958u, 0x50u, 0x027c2000u, 0x38u, 0x050ea2f8u, 0x28u,
     0x05320000u, 0xa4u, 9u, kConX64Sections, ".O$0", ".f{<", ".reloc"},
};
static_assert(sizeof(kSpecs) / sizeof(kSpecs[0]) == 4u, "four observed variants");
std::size_t index_of(Variant v) {
    return static_cast<std::size_t>(static_cast<unsigned>(v)) < 4u
               ? static_cast<std::size_t>(static_cast<unsigned>(v))
               : 0u;
}
const char* kStubHex[] = {
    "579cbf1e51379d66f7dfe8b77d0eff48c74424000ba5b6a248c744240882ad8804"
    "4881c3b7641c624c33dbe9db79bcfd68223e8a10f7d2c14c2400eef7dae91c5d13"
    "ff81d601000000f6d268b61a2e1bc044240166f6d00f83a713b5fd4981ef",
    "e80362ffff5531048f5132865e5296363602267ef69e124e9e4232efeb9ac3d546"
    "2276296f553e595473396a6e553e59ce68ffe924e9e5c5aa6160abb6f742ef3259"
    "35d8ab3feb7f124d71b86146553e597c86e5aa79b2afcaf3b095e9e378ae",
    "e84f4d250151f7da66c1e0c7f79c0c4300ffff0fbbc18d9402262e00fd661da4e9"
    "c1ca030fcaff8c0c4f00ffff0fc0e00f9bc04233da8994393d00ffff8b944c8e00"
    "feff2b840c4f00ffff66d3e88dbc393d00ffffd2e2d3bc0c4600ffff6687",
    "680ae3166fe8cd0a19010f05e82b822201488b54241048c7442410304c854eff74"
    "24089d488d642410e8580e8afebe44ea95692f9f1f7b0bf72b4393c70ff7cfffaf"
    "777f3767065d353fa184de8dce8d077de053673972317677fa60b67ea09f",
};
const char* kEntryFieldHex[] = {
    "f48b3d05", "506dae03", "4dfd1102", "747ef503",
};
const char* kPayloadHeadHex[] = {
    "89bc0c44e8a9c5c210008bac35605d67dd4881ef1e6597e8574389ac153d9178",
    "53bb963238d555488d1cdd2a8e34ee53e90000000048897c2400415051e80000",
    "0fbec8d0c232da8d642404b884a424720fa3c08db4067b5bdb8d8bc80fb68430",
    "4153e80000000048897424006889d01fdb4c894c2400e90000000041b9293808",
};
struct RawRun {
    const char* source;
    const char* where;
    std::uint64_t offset;
    const char* hex;
};
const RawRun kGuiX86Runs[] = {
    {"CAP-GUI-X86", "file:0x80 PE signature/COFF", 0x80,
     "504500004c010a002985c76a0000000000000000e00002010b010e10005ea300"},
    {"CAP-GUI-X86", "file:0xa8 entry point field", 0xa8, "f48b3d05"},
    {"CAP-GUI-X86", "file:0xb4 image base 0x400000", 0xb4, "00004000"},
    {"CAP-GUI-X86", "file:0x178 .text header", 0x178,
     "2e74657874000000115da3000010000000000000000000000000000000000000"
     "0000000020000068"},
    {"CAP-GUI-X86", "file:0x240 .S#; header", 0x240,
     "2e53233b000000006bc2ed0000c0e20100000000000000000000000000000000"
     "0000000020000068"},
    {"CAP-GUI-X86", "file:0x268 .c4- header", 0x268,
     "2e63342d000000008c0000000090d00200020000000400000000000000000000"
     "00000000400000c0"},
    {"CAP-GUI-X86", "file:0x290 .XUT header", 0x290,
     "2e58555400000000c073ae0200a0d0020074ae02000600000000000000000000"
     "0000000020000068"},
    {"CAP-GUI-X86", "file:0x2b8 .rsrc header", 0x2b8,
     "2e72737263000000ed4a050000207f05004c0500007aae020000000000000000"
     "0000000040000040"},
    {"CAP-GUI-X86", "file:0x2e0 .reloc header", 0x2e0,
     "2e72656c6f6300005408000000708405000a000000c6b3020000000000000000"
     "0000000040000042"},
    {"CAP-GUI-X86", "file:0x400 unresolved IAT thunks", 0x400,
     "5ed9fd02000000001ceafd02000000004aad0003000000006500008000000000"
     "dacb430500000000ca41eb02000000005e90ff0200000000e4c64d0400000000"},
    {"CAP-GUI-X86", "file:0x600 .XUT head", 0x600,
     "89bc0c44e8a9c5c210008bac35605d67dd4881ef1e6597e8574389ac153d9178"},
    {"CAP-GUI-X86", "file:0x1b3dc0 TLS directory", 0x1b3dc0,
     "6490100370901003d4862202000000000000000000003000"},
    {"CAP-GUI-X86", "file:0x26cf1f4 startup stub", 0x26cf1f4,
     kStubHex[0]},
    {"CAP-GUI-X86", "file:0x271ab60 import descriptors", 0x271ab60,
     "6446420500000000000000007ef43c030090d0026c4642050000000000000000"},
    {"CAP-GUI-X86", "file:0x2b3c600 .reloc head", 0x2b3c600,
     "0090d0020c0000007030000000c0d3020c000000a83f000f00d0eb0210000000"},
    {"CAP-GUI-X86", "file:0x2b3d000 WIN_CERTIFICATE", 0x2b3d000,
     "382f00000002020030822f2606092a864886f70d010702a0822f1730822f1302"},
    {"image", "RVA:0xb4 rewritten image base", 0xb4, "00007c00"},
    {"image", "RVA:0x1000 materialised .text", 0x1000,
     "6a1168449b1f01e8a44429006830471f01a340b25d02e871f9970083c40cc3cc"},
    {"image", "RVA:0xa37000 materialised .rdata", 0xa37000,
     "b0c0af0259514403feef2e033af85b02224ed6028254b9024d93b002403ccd02"},
    {"image", "RVA:0x1e2c000 materialised .S#;", 0x1e2c000,
     "558bec538b5d08568bf15733ff8bc3893e897e04897e08897e0c8d50028d4900"},
    {"image", "RVA:0x2d09000 resolved IAT", 0x2d09000,
     "7049db7000000000c051557500000000c0a871670000000000898f7500000000"
     "00d4ee75000000008090d0750000000070b3bc7500000000b03dac7500000000"},
    {"image", "RVA:0x2d09060 hidden thunk slot", 0x2d09060, "6640d402"},
    {"image", "RVA:0x2d09064 TLS raw data", 0x2d09064,
     "000000000000000000000080"},
    {"image", "RVA:0x2d0a000 .XUT head", 0x2d0a000,
     "89bc0c44e8a9c5c210008bac35605d67dd4881ef1e6597e8574389ac153d9178"},
    {"image", "RVA:0x2d3cfa8 relocated pointer", 0x2d3cfa8,
     "90b7e605"},
    {"image", "RVA:0x2d44066 hidden import name", 0x2d44066,
     "000047657453797374656d54696d65417346696c6554696d6500d3f74c89b444"},
    {"image", "RVA:0x2ebd7c0 relocated TLS directory", 0x2ebd7c0,
     "64904c0370904c03d4865e02000000000000000000003000"},
    {"image", "RVA:0x5424560 import descriptor head", 0x5424560,
     "6446420500000000000000007ef43c030090d0026c4642050000000000000000"},
    {"image", "RVA:0x5847000 .reloc head", 0x5847000,
     "0090d0020c0000007030000000c0d3020c000000a83f000f00d0eb0210000000"},
    {"image", "RVA:0x5847400 .reloc tail", 0x5847400,
     "0c000000dd310001008053050c0000002c30000000e053050c0000006b340004"},
    {"image", "RVA:0x53d8bf4 startup stub", 0x53d8bf4, kStubHex[0]},
};
const std::uint32_t kRelocHighLow[4] = {228u, 0u, 210u, 0u};
const std::uint32_t kRelocDir64[4] = {0u, 27u, 0u, 27u};
}
const VariantSpec& spec(Variant v) { return kSpecs[index_of(v)]; }
const char* variant_name(Variant v) {
    switch (v) {
        case Variant::GuiX86: return "gui_x86";
        case Variant::GuiX64: return "gui_x64";
        case Variant::ConX86: return "con_x86";
        case Variant::ConX64: return "con_x64";
    }
    return "unknown";
}
std::array<std::uint8_t, 40u> encode_section_header(const SectionSpec& s) {
    std::array<std::uint8_t, 40u> out{};
    const std::size_t n = std::strlen(s.name);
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
std::array<std::uint8_t, 4u> encode_entry_point(std::uint32_t rva) {
    std::array<std::uint8_t, 4u> out{};
    put32(out.data(), rva);
    return out;
}
std::array<std::uint8_t, 8u> encode_image_base(std::uint64_t base, bool pe32_plus) {
    std::array<std::uint8_t, 8u> out{};
    if (pe32_plus) {
        put64(out.data(), base);
    } else {
        put32(out.data(), static_cast<std::uint32_t>(base));
    }
    return out;
}
std::vector<std::array<std::uint8_t, 40u>> emit_section_headers(Variant v) {
    const VariantSpec& s = spec(v);
    std::vector<std::array<std::uint8_t, 40u>> out;
    out.reserve(s.section_count);
    for (std::uint32_t i = 0u; i < s.section_count; ++i) {
        out.push_back(encode_section_header(s.sections[i]));
    }
    return out;
}
std::uint32_t file_offset_for_rva(const VariantSpec& s, std::uint32_t rva) {
    for (std::uint32_t i = 0u; i < s.section_count; ++i) {
        const SectionSpec& sec = s.sections[i];
        const std::uint64_t span = std::max(sec.virtual_size, sec.raw_size);
        if (static_cast<std::uint64_t>(rva) >= sec.rva &&
            static_cast<std::uint64_t>(rva) < static_cast<std::uint64_t>(sec.rva) + span &&
            static_cast<std::uint64_t>(rva) < static_cast<std::uint64_t>(sec.rva) + sec.raw_size) {
            return sec.raw_ptr + (rva - sec.rva);
        }
    }
    return 0u;
}
bool rva_in_section(const VariantSpec& s, const char* name, std::uint32_t rva) {
    const SectionSpec* sec = find_section(s, name);
    if (sec == nullptr) return false;
    const std::uint64_t span = std::max(sec->virtual_size, sec->raw_size);
    return static_cast<std::uint64_t>(rva) >= sec->rva &&
           static_cast<std::uint64_t>(rva) < static_cast<std::uint64_t>(sec->rva) + span;
}
const SectionSpec* find_section(const VariantSpec& s, const char* name) {
    for (std::uint32_t i = 0u; i < s.section_count; ++i) {
        if (std::strcmp(s.sections[i].name, name) == 0) return &s.sections[i];
    }
    return nullptr;
}
bool entry_inside_payload(Variant v) {
    const VariantSpec& s = spec(v);
    return rva_in_section(s, s.payload_name, s.entry_rva);
}
std::vector<std::uint8_t> decode_hex(const char* hex) {
    std::vector<std::uint8_t> out;
    if (hex == nullptr) return out;
    const std::size_t n = std::strlen(hex);
    if ((n & 1u) != 0u) return out;
    out.reserve(n / 2u);
    for (std::size_t i = 0u; i < n; i += 2u) {
        const int hi = hex_nibble(hex[i]);
        const int lo = hex_nibble(hex[i + 1u]);
        if (hi < 0 || lo < 0) {
            out.clear();
            return out;
        }
        out.push_back(static_cast<std::uint8_t>((hi << 4) | lo));
    }
    return out;
}
std::vector<ByteRun> byte_runs(Variant v) {
    const VariantSpec& s = spec(v);
    std::vector<ByteRun> out;
    const std::vector<std::array<std::uint8_t, 40u>> headers = emit_section_headers(v);
    for (std::uint32_t i = 0u; i < s.section_count; ++i) {
        const std::uint64_t off = static_cast<std::uint64_t>(s.section_table_offset) + 40u * i;
        const std::string where = std::string("file:") + hex_offset(off) + " " + s.sections[i].name;
        out.push_back(ByteRun{s.file_name, where, off,
                              std::vector<std::uint8_t>(headers[i].begin(), headers[i].end())});
    }
    const std::vector<std::uint8_t> ep = decode_hex(kEntryFieldHex[index_of(v)]);
    out.push_back(ByteRun{s.file_name, "file:0xa8 EP field", 0xa8u, ep});
    const SectionSpec* payload = find_section(s, s.payload_name);
    out.push_back(ByteRun{s.file_name, "payload head", payload->raw_ptr,
                          decode_hex(kPayloadHeadHex[index_of(v)])});
    out.push_back(ByteRun{s.file_name, "startup stub", s.entry_file_offset,
                          decode_hex(kStubHex[index_of(v)])});
    return out;
}
std::vector<ByteRun> gui_x86_layout_runs() {
    std::vector<ByteRun> out;
    out.reserve(sizeof(kGuiX86Runs) / sizeof(kGuiX86Runs[0]));
    for (const RawRun& r : kGuiX86Runs) {
        out.push_back(ByteRun{r.source, r.where, r.offset, decode_hex(r.hex)});
    }
    return out;
}
ByteTransform identity_transform() {
    return [](std::uint8_t b, std::size_t) { return b; };
}
ByteTransform xor_transform(std::uint8_t key) {
    return [key](std::uint8_t b, std::size_t) { return static_cast<std::uint8_t>(b ^ key); };
}
bool payload_region_valid(const VariantSpec& s, const PayloadRegion& r) {
    const SectionSpec* payload = find_section(s, s.payload_name);
    if (payload == nullptr || r.file_offset < payload->raw_ptr ||
        static_cast<std::uint64_t>(r.file_offset) + r.bytes.size() >
            static_cast<std::uint64_t>(payload->raw_ptr) + payload->raw_size) {
        return false;
    }
    if (r.kind != RegionKind::Encrypted) return true;
    for (std::uint32_t i = 0u; i < s.section_count; ++i) {
        const SectionSpec& sec = s.sections[i];
        if (sec.raw_size != 0u) continue;
        if (r.dest_rva >= sec.rva &&
            static_cast<std::uint64_t>(r.dest_rva) + r.bytes.size() <=
                static_cast<std::uint64_t>(sec.rva) + sec.virtual_size) {
            return true;
        }
    }
    return false;
}
bool emit_payload(std::vector<std::uint8_t>& packed, const VariantSpec& s,
                  const std::vector<PayloadRegion>& regions,
                  const ByteTransform& enc, std::string* err) {
    for (const PayloadRegion& r : regions) {
        if (!range_ok(packed.size(), r.file_offset, r.bytes.size()) ||
            !payload_region_valid(s, r)) {
            if (err != nullptr) *err = "payload region outside .XUT or target section";
            return false;
        }
        if (r.kind == RegionKind::Encrypted && !enc) {
            if (err != nullptr) *err = "missing payload transform";
            return false;
        }
        for (std::size_t i = 0u; i < r.bytes.size(); ++i) {
            packed[static_cast<std::size_t>(r.file_offset) + i] =
                r.kind == RegionKind::Encrypted ? enc(r.bytes[i], i) : r.bytes[i];
        }
    }
    return true;
}
bool materialize_sections(const std::vector<std::uint8_t>& packed,
                          const VariantSpec& s,
                          const std::vector<PayloadRegion>& regions,
                          const ByteTransform& dec,
                          std::vector<std::uint8_t>& image, std::string* err) {
    if (!dec) {
        if (err != nullptr) *err = "missing payload inverse transform";
        return false;
    }
    for (const PayloadRegion& r : regions) {
        if (r.kind != RegionKind::Encrypted) continue;
        if (!payload_region_valid(s, r) ||
            !range_ok(packed.size(), r.file_offset, r.bytes.size()) ||
            !range_ok(image.size(), r.dest_rva, r.bytes.size())) {
            if (err != nullptr) *err = "materialisation range outside image";
            return false;
        }
        for (std::size_t i = 0u; i < r.bytes.size(); ++i) {
            image[static_cast<std::size_t>(r.dest_rva) + i] =
                dec(packed[static_cast<std::size_t>(r.file_offset) + i], i);
        }
    }
    return true;
}
const std::vector<XutSection>& xut_sections() {
    static const std::vector<XutSection> kSections = {
        {".text",    0x001000u, 0x00313ecau, 0x00000000u,
         0x00a35d11u, 0xb8u, 0x6au, 0xd2u, true,
         "6a75d44969889183553ba54d0a600f212b199b658c7b4bbd0a61fd8a0c03c626"},
        {".rdata",   0x00a37000u, 0x0071dd1bu, 0x00a35d11u,
         0x013c9cf8u, 0x22u, 0xb0u, 0x92u, true,
         "052c3d931fb47733a2144770baeb438f116fbf1bf08e2f050d179cba1131f340"},
        {".data",    0x01e01000u, 0x026a075bu, 0x01dffa09u,
         0x0002839cu, 0x50u, 0xffu, 0xafu, true,
         "7ab183a4082228a75edfbc0a73d9600d6913c3717e9e2dffe76c6de6fbf8d050"},
        {".qtmetad", 0x01e2a000u, 0x0265a993u, 0x01e27da5u,
         0x00000110u, 0x97u, 0x51u, 0xc6u, true,
         "b99fa4213f3055b83ac23e2c2d5c375718a480c7b78e7d6f5b28ee3fc3d693a2"},
        {"_RDATA",   0x01e2b000u, 0u, 0u, 0x00000124u,
         0u, 0u, 0u, false, nullptr},
        {".S#;",     0x01e2c000u, 0x01807749u, 0x01e27eb5u,
         0x00edc26bu, 0x34u, 0x55u, 0x61u, true,
         "ec7766a891299912f5e119bac0ff76e849262db8a7982b90ae656338e51f9901"},
    };
    return kSections;
}
bool load_xut_keystream(const std::filesystem::path& path,
                        std::vector<std::uint8_t>& key, std::string* err) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) {
        if (err != nullptr) *err = "cannot open keystream: " + path.string();
        return false;
    }
    const std::streamoff n = f.tellg();
    if (n < 0 || static_cast<std::uint64_t>(n) != kXutKeystreamBytes) {
        if (err != nullptr) *err = "keystream size is not 47,202,592 bytes";
        return false;
    }
    f.seekg(0, std::ios::beg);
    key.assign(static_cast<std::size_t>(n), 0u);
    f.read(reinterpret_cast<char*>(key.data()), n);
    if (!f || static_cast<std::streamoff>(f.gcount()) != n) {
        key.clear();
        if (err != nullptr) *err = "short keystream read";
        return false;
    }
    return true;
}
bool xut_decrypt(const std::vector<std::uint8_t>& on_disk,
                 const std::vector<std::uint8_t>& key,
                 const std::vector<XutSection>& sections,
                 std::vector<XutSectionResult>& out, std::string* err) {
    out.clear();
    out.reserve(sections.size());
    for (const XutSection& s : sections) {
        XutSectionResult r{&s, {}};
        if (!s.recovered) {
            out.push_back(std::move(r));
            continue;
        }
        const std::uint64_t co = s.cipher_file_offset;
        const std::uint64_t ko = s.key_offset;
        const std::uint64_t n = s.size;
        if (!range_ok(key.size(), ko, n) || !range_ok(on_disk.size(), co, n)) {
            if (err != nullptr) *err = std::string("xut_decrypt: range outside buffer for ") + s.name;
            out.clear();
            return false;
        }
        const std::uint8_t c0 = on_disk[static_cast<std::size_t>(co)];
        const std::uint8_t k0 = key[static_cast<std::size_t>(ko)];
        if (c0 != s.cipher_anchor || k0 != s.key_anchor ||
            static_cast<std::uint8_t>(c0 ^ k0) != s.plain_anchor) {
            if (err != nullptr) *err = std::string("xut_decrypt: anchor mismatch for ") + s.name;
            out.clear();
            return false;
        }
        r.bytes.resize(static_cast<std::size_t>(n));
        for (std::uint64_t i = 0u; i < n; ++i) {
            r.bytes[static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(
                on_disk[static_cast<std::size_t>(co + i)] ^
                key[static_cast<std::size_t>(ko + i)]);
        }
        out.push_back(std::move(r));
    }
    return true;
}
double shannon_entropy(const std::uint8_t* p, std::size_t n) {
    if (p == nullptr || n == 0u) return 0.0;
    std::uint64_t freq[256] = {};
    for (std::size_t i = 0u; i < n; ++i) ++freq[p[i]];
    double h = 0.0;
    const double total = static_cast<double>(n);
    for (std::uint32_t i = 0u; i < 256u; ++i) {
        if (freq[i] == 0u) continue;
        const double p_i = static_cast<double>(freq[i]) / total;
        h -= p_i * std::log2(p_i);
    }
    return h;
}
StubEvidence startup_stub(Variant v) {
    const VariantSpec& s = spec(v);
    return StubEvidence{v, s.entry_rva, s.entry_file_offset, kStubHex[index_of(v)]};
}
bool emit_startup_stub(std::vector<std::uint8_t>& image, Variant v, std::string* err) {
    const StubEvidence stub = startup_stub(v);
    const std::vector<std::uint8_t> bytes = decode_hex(stub.hex);
    if (bytes.empty() || !range_ok(image.size(), stub.entry_rva, bytes.size())) {
        if (err != nullptr) *err = "startup stub outside image";
        return false;
    }
    std::copy(bytes.begin(), bytes.end(), image.begin() + stub.entry_rva);
    return true;
}
const std::vector<ImportSlot>& gui_x86_imports() {
    static const std::vector<ImportSlot> kSlots = {
        {"WINMM.dll", "PlaySoundW", 0x02fdd95eu, 0x02d09000u, false, 0x70db4970u},
        {"IMM32.dll", "ImmReleaseContext", 0x02fdea1cu, 0x02d09008u, false, 0x755551c0u},
        {"OPENGL32.dll", "glClear", 0x0300ad4au, 0x02d09010u, false, 0x6771a8c0u},
        {"WS2_32.dll", "ordinal 101 (WSAAsyncSelect)", 0x80000065u, 0x02d09018u, true, 0x758f8900u},
        {"KERNEL32.dll", "GetSystemTime", 0x0543cbDau, 0x02d09020u, false, 0x75eed400u},
        {"USER32.dll", "IsIconic", 0x02eb41cau, 0x02d09028u, false, 0x75d09080u},
        {"GDI32.dll", "GetGlyphOutlineW", 0x02ff905eu, 0x02d09030u, false, 0x75bcb370u},
        {"ADVAPI32.dll", "CryptAcquireContextW", 0x044dc6e4u, 0x02d09038u, false, 0x75ac3db0u},
        {"SHELL32.dll", "SHGetFolderPathW", 0x02f63c9eu, 0x02d09040u, false, 0x77092f60u},
        {"ole32.dll", "OleSetClipboard", 0x05344574u, 0x02d09048u, false, 0x76508540u},
        {"OLEAUT32.dll", "ordinal 2 (SysAllocString)", 0x80000002u, 0x02d09050u, true, 0x76290940u},
        {"PSAPI.DLL", "GetModuleFileNameExW", 0x02fb0c4cu, 0x02d09058u, false, 0x75bf14d0u},
    };
    return kSlots;
}
const std::vector<ImportSlot>& gui_x86_on_disk_thunks() {
    static const std::vector<ImportSlot> kSlots = [] {
        std::vector<ImportSlot> v = gui_x86_imports();
        for (ImportSlot& s : v) s.resolved_va = s.name_or_ordinal;
        return v;
    }();
    return kSlots;
}
std::uint32_t hidden_import_name_rva() { return 0x02d44066u; }
bool rewrite_iat(std::vector<std::uint8_t>& image,
                 const std::vector<ImportSlot>& slots, std::string* err) {
    for (std::size_t i = 0u; i < slots.size(); ++i) {
        const std::uint64_t off = static_cast<std::uint64_t>(slots[i].iat_rva);
        if (!range_ok(image.size(), off, 8u)) {
            if (err != nullptr) *err = "IAT slot outside image";
            return false;
        }
        put32(image.data() + off, slots[i].resolved_va);
        put32(image.data() + off + 4u, 0u);
    }
    return true;
}
bool destroy_import_directory(std::vector<std::uint8_t>& image, Variant v,
                              std::uint8_t fill, std::string* err) {
    const VariantSpec& s = spec(v);
    if (!range_ok(image.size(), s.import_rva, s.import_size)) {
        if (err != nullptr) *err = "import directory outside image";
        return false;
    }
    std::fill_n(image.begin() + s.import_rva, s.import_size, fill);
    return true;
}
bool parse_relocations(const std::uint8_t* p, std::size_t n,
                       RelocStats& stats, std::string* err) {
    stats = RelocStats{};
    std::size_t pos = 0u;
    while (pos < n) {
        if (n - pos < 8u) {
            if (err != nullptr) *err = "truncated relocation block header";
            return false;
        }
        const std::uint32_t block_size = get32(p + pos + 4u);
        if (block_size < 8u || (block_size & 1u) != 0u ||
            static_cast<std::uint64_t>(block_size) > static_cast<std::uint64_t>(n - pos)) {
            if (err != nullptr) *err = "malformed relocation block size";
            return false;
        }
        const std::uint32_t count = (block_size - 8u) / 2u;
        for (std::uint32_t i = 0u; i < count; ++i) {
            const std::uint16_t word = get16(p + pos + 8u + 2u * i);
            const std::uint16_t type = static_cast<std::uint16_t>(word >> 12u);
            ++stats.entries;
            if (type == 0u) ++stats.absolute;
            else if (type == 3u) ++stats.highlow;
            else if (type == 10u) ++stats.dir64;
            else ++stats.other;
        }
        ++stats.blocks;
        stats.consumed += block_size;
        pos += block_size;
    }
    return true;
}
std::uint32_t apply_highlow(std::uint32_t value, std::uint64_t old_base,
                            std::uint64_t new_base) noexcept {
    return value + static_cast<std::uint32_t>(new_base - old_base);
}
bool apply_relocations(std::vector<std::uint8_t>& image, Variant v,
                       std::uint64_t old_base, std::uint64_t new_base,
                       std::string* err, RelocStats* stats) {
    const VariantSpec& s = spec(v);
    if (!range_ok(image.size(), s.reloc_rva, s.reloc_size)) {
        if (err != nullptr) *err = "relocation directory outside image";
        return false;
    }
    RelocStats parsed{};
    if (!parse_relocations(image.data() + s.reloc_rva, s.reloc_size, parsed, err)) return false;
    if (parsed.other != 0u) {
        if (err != nullptr) *err = "unsupported relocation type";
        return false;
    }
    const std::uint8_t* table = image.data() + s.reloc_rva;
    std::size_t pos = 0u;
    while (pos < s.reloc_size) {
        const std::uint32_t page = get32(table + pos);
        const std::uint32_t block_size = get32(table + pos + 4u);
        const std::uint32_t count = (block_size - 8u) / 2u;
        for (std::uint32_t i = 0u; i < count; ++i) {
            const std::uint16_t word = get16(table + pos + 8u + 2u * i);
            const std::uint16_t type = static_cast<std::uint16_t>(word >> 12u);
            const std::uint32_t target = page + (word & 0x0fffu);
            const std::size_t width = type == 10u ? 8u : 4u;
            if (type != 3u && type != 10u) continue;
            if (!range_ok(image.size(), target, width)) {
                if (err != nullptr) *err = "relocation target outside image";
                return false;
            }
            if (type == 3u) {
                put32(image.data() + target,
                      apply_highlow(get32(image.data() + target), old_base, new_base));
            } else {
                put64(image.data() + target,
                      get64(image.data() + target) +
                          static_cast<std::uint64_t>(new_base) -
                          static_cast<std::uint64_t>(old_base));
            }
        }
        pos += block_size;
    }
    if (stats != nullptr) *stats = parsed;
    return true;
}
bool read_tls(const std::uint8_t* p, std::size_t n, bool pe32_plus,
              TlsFields& out, std::string* err) {
    const std::size_t need = pe32_plus ? 40u : 24u;
    if (p == nullptr || n < need) {
        if (err != nullptr) *err = "TLS directory too short";
        return false;
    }
    if (pe32_plus) {
        out = TlsFields{get64(p), get64(p + 8u), get64(p + 16u), get64(p + 24u),
                        get32(p + 32u), get32(p + 36u)};
    } else {
        out = TlsFields{get32(p), get32(p + 4u), get32(p + 8u), get32(p + 12u),
                        get32(p + 16u), get32(p + 20u)};
    }
    return true;
}
std::vector<std::uint8_t> encode_tls(const TlsFields& t, bool pe32_plus) {
    std::vector<std::uint8_t> out(pe32_plus ? 40u : 24u, 0u);
    if (pe32_plus) {
        put64(out.data(), t.start_address);
        put64(out.data() + 8u, t.end_address);
        put64(out.data() + 16u, t.address_of_index);
        put64(out.data() + 24u, t.address_of_callbacks);
        put32(out.data() + 32u, t.size_of_zero_fill);
        put32(out.data() + 36u, t.characteristics);
    } else {
        put32(out.data(), static_cast<std::uint32_t>(t.start_address));
        put32(out.data() + 4u, static_cast<std::uint32_t>(t.end_address));
        put32(out.data() + 8u, static_cast<std::uint32_t>(t.address_of_index));
        put32(out.data() + 12u, static_cast<std::uint32_t>(t.address_of_callbacks));
        put32(out.data() + 16u, t.size_of_zero_fill);
        put32(out.data() + 20u, t.characteristics);
    }
    return out;
}
bool rewrite_tls(std::vector<std::uint8_t>& image, Variant v,
                 std::uint64_t old_base, std::uint64_t new_base,
                 std::string* err) {
    const VariantSpec& s = spec(v);
    const bool pe32_plus = s.machine == 0x8664u;
    const std::size_t need = pe32_plus ? 40u : 24u;
    if (!range_ok(image.size(), s.tls_rva, need)) {
        if (err != nullptr) *err = "TLS directory outside image";
        return false;
    }
    TlsFields t{};
    if (!read_tls(image.data() + s.tls_rva, need, pe32_plus, t, err)) return false;
    if (!pe32_plus &&
        (t.start_address < old_base || t.end_address < old_base ||
         t.address_of_index < old_base ||
         t.start_address - old_base != 0x02d09064u ||
         t.end_address - old_base != 0x02d09070u ||
         t.address_of_index - old_base != 0x01e286d4u)) {
        if (err != nullptr) *err = "unexpected TLS VA layout";
        return false;
    }
    const std::uint64_t delta = new_base - old_base;
    if (t.start_address != 0u) t.start_address += delta;
    if (t.end_address != 0u) t.end_address += delta;
    if (t.address_of_index != 0u) t.address_of_index += delta;
    if (t.address_of_callbacks != 0u) t.address_of_callbacks += delta;
    t.size_of_zero_fill = 0u;
    t.characteristics = 0x00300000u;
    const std::vector<std::uint8_t> bytes = encode_tls(t, pe32_plus);
    std::copy(bytes.begin(), bytes.end(), image.begin() + s.tls_rva);
    return true;
}
UnpackPlan unpack_plan(Variant v) {
    const VariantSpec& s = spec(v);
    std::uint64_t materialized = 0u;
    for (std::uint32_t i = 0u; i < s.section_count; ++i) {
        if (s.sections[i].raw_size == 0u) materialized += s.sections[i].virtual_size;
    }
    const std::uint32_t slots = s.import_size >= 20u ? s.import_size / 20u - 1u : 0u;
    const std::uint32_t tls_vas = s.tls_size == 0x28u ? 4u : (s.tls_size / 8u);
    return UnpackPlan{v, s.payload_name, static_cast<std::uint32_t>(materialized),
                      kRelocHighLow[index_of(v)], kRelocDir64[index_of(v)],
                      slots, tls_vas, {"EP stub", ".rsrc", ".reloc"}};
}
std::string summary(Variant v) {
    const VariantSpec& s = spec(v);
    const UnpackPlan p = unpack_plan(v);
    return std::string(variant_name(v)) + ": payload=" + s.payload_name +
           " ep=0x" + hex_offset(s.entry_rva).substr(2u) +
           " iat=" + hex_offset(s.iat_rva) +
           " tlslots=" + std::to_string(p.tls_vas) +
           " highlow=" + std::to_string(p.highlow_fixups) +
           " dir64=" + std::to_string(p.dir64_fixups);
}
}
