#include <string>
#include "resources.hpp"
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <limits>
#include <sstream>
namespace vmp312 {
namespace resources {
namespace {
std::uint16_t rd16(const std::uint8_t* p, std::size_t o) noexcept {
    return static_cast<std::uint16_t>(p[o]) |
           static_cast<std::uint16_t>(static_cast<std::uint16_t>(p[o + 1u]) << 8u);
}
std::uint32_t rd32(const std::uint8_t* p, std::size_t o) noexcept {
    return static_cast<std::uint32_t>(p[o]) |
           (static_cast<std::uint32_t>(p[o + 1u]) << 8u) |
           (static_cast<std::uint32_t>(p[o + 2u]) << 16u) |
           (static_cast<std::uint32_t>(p[o + 3u]) << 24u);
}
std::string hex32(std::uint32_t v) {
    static const char kDigits[] = "0123456789abcdef";
    std::string s(8u, '0');
    for (int i = 7; i >= 0; --i) {
        s[static_cast<std::size_t>(i)] = kDigits[v & 0xFu];
        v >>= 4u;
    }
    return s;
}
std::string hex_min(std::uint32_t v) {
    static const char kDigits[] = "0123456789abcdef";
    std::string s;
    do {
        s.push_back(kDigits[v & 0xFu]);
        v >>= 4u;
    } while (v != 0u);
    std::reverse(s.begin(), s.end());
    return s;
}
bool parse_hex32(const std::string& s, std::uint32_t& out) noexcept {
    if (s.empty() || s.size() > 8u) return false;
    std::uint32_t v = 0u;
    for (char c : s) {
        unsigned d = 0u;
        if (c >= '0' && c <= '9') d = static_cast<unsigned>(c - '0');
        else if (c >= 'a' && c <= 'f') d = static_cast<unsigned>(c - 'a') + 10u;
        else if (c >= 'A' && c <= 'F') d = static_cast<unsigned>(c - 'A') + 10u;
        else return false;
        v = (v << 4u) | d;
    }
    out = v;
    return true;
}
int hex_nibble(char c) noexcept {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
void replace_all(std::string& s, const std::string& from, const std::string& to) {
    if (from.empty()) return;
    std::size_t at = 0u;
    while ((at = s.find(from, at)) != std::string::npos) {
        s.replace(at, from.size(), to);
        at += to.size();
    }
}
bool walk_tree(const std::uint8_t* blob, std::size_t blob_size,
               std::uint32_t base_rva, std::size_t dir_offset,
               std::uint32_t inherited_type, std::uint32_t inherited_name,
               int depth, std::vector<ResourceLeaf>& out, std::size_t& visited) {
    if (depth > 3 || visited > 4096u || dir_offset + 16u > blob_size) return false;
    ++visited;
    const std::uint16_t named = rd16(blob, dir_offset + 12u);
    const std::uint16_t ids = rd16(blob, dir_offset + 14u);
    const std::size_t total = static_cast<std::size_t>(named) + ids;
    if (total > 8192u || dir_offset + 16u + total * 8u > blob_size) return false;
    for (std::size_t i = 0u; i < total; ++i) {
        const std::size_t entry = dir_offset + 16u + i * 8u;
        const std::uint32_t name = rd32(blob, entry);
        const std::uint32_t target = rd32(blob, entry + 4u);
        const std::uint32_t id = (name & 0x80000000u) != 0u ? 0xFFFFu : (name & 0xFFFFu);
        const std::uint32_t type = depth == 0 ? id : inherited_type;
        if ((target & 0x80000000u) != 0u) {
            if (!walk_tree(blob, blob_size, base_rva, target & 0x7FFFFFFFu,
                           type, (depth == 1) ? id : inherited_name,
                           depth + 1, out, visited)) return false;
            continue;
        }
        if (target + 16u > blob_size) return false;
        const std::uint32_t data_rva = rd32(blob, target);
        const std::uint32_t size = rd32(blob, target + 4u);
        if (data_rva < base_rva || size > blob_size) return false;
        const std::uint32_t rel = data_rva - base_rva;
        if (rel > blob_size || size > blob_size - rel) return false;
        ResourceLeaf leaf{};
        leaf.type = type;
        leaf.name = inherited_name;
        leaf.size = size;
        leaf.data_rva = data_rva;
        leaf.sha256 = "";
        leaf.head_hex = "";
        out.push_back(leaf);
    }
    return true;
}
}
const char* confidence_name(Confidence c) noexcept {
    switch (c) {
        case Confidence::Observed: return "observed";
        case Confidence::Inferred: return "inferred";
        case Confidence::Clone: return "clone";
        case Confidence::Unresolved: return "unresolved";
    }
    return "unknown";
}
const std::vector<Evidence>& evidence_catalog() {
    static const std::vector<Evidence> kEvidence = {
        {"E-PE-001", "image:0x80", 0x80u, "50450000",
         "PE signature of the decrypted GUI x86 image", Confidence::Observed},
        {"E-RSRC-DIR", "image:0x57F2000", 0x57F2000u,
         "0000000000000000000000000000040003000000300000800e000000d000008010000000f80000801800000010010080",
         "resource directory: 0 named, 4 id entries (3,14,16,24)",
         Confidence::Observed},
        {"E-RSRC-01", "image:0x57F24C0", 0x57F24C0u,
         "89504e470d0a1a0a", "RT_ICON 1 begins with PNG signature",
         Confidence::Observed},
        {"E-RSRC-02", "image:0x57F4B4C", 0x57F4B4Cu,
         "2800000080000000", "RT_ICON 2 BITMAPINFOHEADER", Confidence::Observed},
        {"E-RSRC-14", "image:0x0584659C", 0x0584659Cu,
         "00000100060000000000010020", "RT_GROUP_ICON 1 GRPICONDIR",
         Confidence::Observed},
        {"E-RSRC-16", "image:0x058466B0", 0x058466B0u,
         "c00234000000560053005f00560045005200530049004f004e00",
         "RT_VERSION 1 VS_VERSION_INFO", Confidence::Observed},
        {"E-RSRC-24", "image:0x05846970", 0x05846970u,
         "3c3f786d6c2076657273696f6e3d27312e302720656e636f64696e673d275554462d3827",
         "RT_MANIFEST 1 XML declaration", Confidence::Observed},
        {"E-W02-001", "wave2 w08_res", 0u,
         "6be31688413506a3c7ba69c9d9ff20f4958a60d6e6228cbe0c5e1f297279030e",
         "all four original EXEs share identical resource SHA-256 sets; "
         "23 leaves, types 3/14/16/24 only", Confidence::Observed},
        {"E-W10-001", "wave10 ee01_res", 0u,
         "4008c88000000000030000000000cb001a000000000056004d00500072006f007400650063007400",
         "RT_RCDATA(5)/101/1049 'VMProtect test' leaf unchanged in "
         "input, oracle and clone", Confidence::Observed},
        {"E-W10-002", "wave10 ee01_res", 0u,
         "3c617373656d626c7920786d6c6e733d2275726e3a736368656d61732d6d6963726f736f66742d636f6d3a61736d2e76",
         "RT_MANIFEST(24)/1/1033 preserved", Confidence::Observed},
        {"E-PM11-001", "SHIPPED EVIDENCE R024", 0u, "5265736f757263652050726f74656374696f6e",
         "'Resource Protection -- encrypt resources, except icons, manifest "
         "and some other system types'; available, not active here",
         Confidence::Inferred},
        {"E-UI-RES", "image:0xCC03A4", 0xCC03A4u,
         "5265736f757263652050726f74656374696f6e", "UI label Resource Protection",
         Confidence::Observed},
        {"E-UI-STRIPDBG", "image:0xCC0668", 0xCC0668u,
         "537472697020446562756720496e666f726d6174696f6e",
         "UI label Strip Debug Information", Confidence::Observed},
        {"E-UI-STRIPREL", "image:0xCC0680", 0xCC0680u,
         "53747269702052656c6f636174696f6e732028666f72204558452066696c6573206f6e6c7929",
         "UI label Strip Relocations (for EXE files only)", Confidence::Observed},
        {"E-UI-STK", "image:0xCC062C", 0xCC062Cu, "537461636b205472616365",
         "UI label Stack Trace", Confidence::Observed},
        {"E-UI-STKDEC", "image:0xCC0638", 0xCC0638u,
         "537461636b205472616365204465636f64657220666f72202e4e4554",
         "UI label Stack Trace Decoder for .NET", Confidence::Observed},
        {"E-UI-CET", "image:0xCC05EC", 0xCC05ECu,
         "536861646f7720537461636b20436f6d70617469626c65",
         "UI label Shadow Stack Compatible", Confidence::Observed},
        {"E-UI-WM", "image:0xCBE894", 0xCBE894u, "57617465726d61726b",
         "string-table entry Watermark", Confidence::Observed},
        {"E-UI-WMS", "image:0xCBE888", 0xCBE888u, "57617465726d61726b73",
         "string-table entry Watermarks", Confidence::Observed},
        {"E-UI-WMADD", "image:0xCBF104", 0xCBF104u, "4164642057617465726d61726b",
         "string-table entry Add Watermark", Confidence::Observed},
        {"E-UI-WMDEL", "image:0xCBF620", 0xCBF620u, "44656c6574652077617465726d61726b",
         "string-table entry Delete watermark", Confidence::Observed},
        {"E-UI-WMHELP", "image:0xCC0920", 0xCC0920u,
         "557365207468652064726f702d646f776e206c69737420746f2073656c65637420746865206e65636573736172792077617465726d61726b20696e206f7264657220746f20696e636c75646520697420696e207468652070726f7465637465642066696c652e",
         "watermark drop-down help text", Confidence::Observed},
        {"E-WM-DIS", "image:0xCC0988", 0xCC0988u,
         "57617465726d61726b20222573222069732064697361626c656420666f72207573616765",
         "WatermarkIsDisabled message template", Confidence::Observed},
        {"E-WM-USED", "image:0xCC09B0", 0xCC09B0u,
         "57617465726d61726b2022257322206973207573656420696e2070726f7465637465642066696c6573",
         "WatermarkIsUsed message template", Confidence::Observed},
        {"E-WM-NOTFOUND", "image:0xCC09DC", 0xCC09DCu,
         "57617465726d61726b2022257322206e6f7420666f756e64",
         "WatermarkNotFound message template", Confidence::Observed},
        {"E-KEY-WMNAME", "image:0xCBEBBC", 0xCBEBBCu, "57617465724d61726b4e616d65",
         "WaterMarkName config key", Confidence::Observed},
        {"E-KEY-WMADD", "image:0xCC133C", 0xCC133Cu, "41646457617465726d61726b",
         "AddWatermark localization key", Confidence::Observed},
        {"E-KEY-WMDEL", "image:0xCC14B0", 0xCC14B0u, "44656c65746557617465726d61726b",
         "DeleteWatermark localization key", Confidence::Observed},
        {"E-KEY-WMHELP", "image:0xCC1DDC", 0xCC1DDCu, "57617465726d61726b48656c70",
         "WatermarkHelp localization key", Confidence::Observed},
        {"E-KEY-WMDIS", "image:0xCC1DEC", 0xCC1DECu, "57617465726d61726b497344697361626c6564",
         "WatermarkIsDisabled localization key", Confidence::Observed},
        {"E-KEY-WMUSED", "image:0xCC1E00", 0xCC1E00u, "57617465726d61726b497355736564",
         "WatermarkIsUsed localization key", Confidence::Observed},
        {"E-KEY-WMNF", "image:0xCC1E10", 0xCC1E10u, "57617465726d61726b4e6f74466f756e64",
         "WatermarkNotFound localization key", Confidence::Observed},
        {"E-SDK-DECA", "image:0xCC2D8C", 0xCC2D8Cu,
         "564d50726f7465637444656372797074537472696e6741",
         "SDK marker VMProtectDecryptStringA", Confidence::Observed},
        {"E-SDK-DECW", "image:0xCC2DA4", 0xCC2DA4u,
         "564d50726f7465637444656372797074537472696e6757",
         "SDK marker VMProtectDecryptStringW", Confidence::Observed},
        {"E-SDK-FREE", "image:0xCC2DBC", 0xCC2DBCu,
         "564d50726f7465637446726565537472696e67",
         "SDK marker VMProtectFreeString", Confidence::Observed},
        {"E-UI-VSEG", "image:0xCC0818", 0xCC0818u,
         "4164646974696f6e616c207365676d656e74732077696c6c20626520616464656420746f207468652066696c6520647572696e6720636f6d70696c6174696f6e2e20446174612077696c6c206265207772697474656e20746f207468657365207365676d656e747320287669727475616c697a656420636f64652c206d75746174656420636f64652c20564d20696e746572707265746572732c2077617465726d61726b732c20657463292e",
         "watermarks are written into added VM segments", Confidence::Observed},
        {"E-WMK-001", "wave18 C2C14 Project1.vmp:.vwmk", 0u,
         "56434c4f4e452d574d4b0a6f7074733d3078383030300a73657269616c4c6f636b3d300a6877696442696e643d300a001700000057415445524d41524b0a564d50726f74656374c56f3801",
         "512-byte .vwmk sidecar; 0x17 = 10 + 9 + 4 byte record",
         Confidence::Clone},
        {"E-WMK-002", "SHIPPED EVIDENCE WMK-002", 0u,
         "57617465726d61726b2022564d50726f7465637422206973207573656420696e2070726f7465637465642066696c6573",
         "diagnostic: Watermark VMProtect is used in protected files",
         Confidence::Clone},
        {"E-WMK-003", "SHIPPED EVIDENCE WMK-003", 0u,
         "77617465726d61726b2073746f726520636f6e74656e74732f6c6f6f6b757020554e5245534f4c5645443a20553133",
         "U13: vendor watermark store contents and lookup are unresolved",
         Confidence::Unresolved},
        {"E-RES-ENC", "shipped image band", 0u,
         "73797374656d207479706573207072657365727665643a2049434f4e2833292047524f55505f49434f4e283134292056455253494f4e28313629204d414e4946455354283234",
         "build-time resource encryption contract; system types preserved",
         Confidence::Clone},
    };
    return kEvidence;
}
const Evidence* find_evidence(const char* id) noexcept {
    if (id == nullptr) return nullptr;
    for (const Evidence& e : evidence_catalog()) {
        if (std::strcmp(e.id, id) == 0) return &e;
    }
    return nullptr;
}
std::size_t evidence_count() noexcept { return evidence_catalog().size(); }
std::string evidence_summary() {
    std::ostringstream os;
    os << "r024 evidence records=" << evidence_count() << " resources=23"
       << " rsrc=" << "0x" << hex32(kRsrcRva) << "/" << kRsrcSize
       << " reloc=" << "0x" << hex32(kRelocRva) << "/" << kRelocSize
       << " watermark_store=EXPECTED_UNRESOLVED(U13)";
    return os.str();
}
const char* resource_type_name(std::uint32_t type) noexcept {
    switch (type) {
        case kRtIcon: return "RT_ICON";
        case kRtGroupIcon: return "RT_GROUP_ICON";
        case kRtVersion: return "RT_VERSION";
        case kRtManifest: return "RT_MANIFEST";
        case kRtRdata: return "RT_RCDATA";
        default: return "RT_UNKNOWN";
    }
}
bool is_system_resource_type(std::uint32_t type) noexcept {
    return type == kRtIcon || type == kRtGroupIcon ||
           type == kRtVersion || type == kRtManifest;
}
bool parse_resource_tree(const std::uint8_t* blob, std::size_t blob_size,
                         std::uint32_t base_rva, std::vector<ResourceLeaf>& out,
                         std::string* err) {
    out.clear();
    if (blob == nullptr || blob_size < 16u) {
        if (err != nullptr) *err = "resource blob too small";
        return false;
    }
    std::size_t visited = 0u;
    if (!walk_tree(blob, blob_size, base_rva, 0u, 0u, 0u, 0, out, visited) || out.empty()) {
        if (err != nullptr) *err = "malformed or empty resource tree";
        out.clear();
        return false;
    }
    return true;
}
const std::vector<ResourceLeaf>& gui_x86_resource_leaves() {
    static const std::vector<ResourceLeaf> kLeaves = {
        {3u, 1u, 9866u, 0x057F24C0u,
         "6be31688413506a3c7ba69c9d9ff20f4958a60d6e6228cbe0c5e1f297279030e",
         "89504e470d0a1a0a0000000d49484452000001000000010008060000005c72a866"},
        {3u, 2u, 67624u, 0x057F4B4Cu,
         "ed4843c8856999c225285ce665dba7b9972edfed57f8a45912dda69e881a4d01",
         "280000008000000000010000010020000000000000080100000000000000000000"},
        {3u, 3u, 16936u, 0x05805374u,
         "9a0e7fda2e6ef4df8e8cc11968410d9d58674fa5df34487c2f8a4448e682e4ff",
         "280000004000000080000000010020000000000000420000000000000000000000"},
        {3u, 4u, 9640u, 0x0580959Cu,
         "8238027d13c1e0a442292dba2710fd03123b1aea9e7a2da4c570e3ef3d49828e",
         "280000003000000060000000010020000000000080250000000000000000000000"},
        {3u, 5u, 4264u, 0x0580BB44u,
         "95187bd4c2e0fed53488cbe5347b68a0532efa3e2ee79a227e553f72a9be7bdb",
         "280000002000000040000000010020000000000080100000000000000000000000"},
        {3u, 6u, 1128u, 0x0580CBECu,
         "a11a6c27fc485a095e66e97fb02ac943ef427b32b01743095a29b9b38b7990fb",
         "280000001000000020000000010020000000000040040000000000000000000000"},
        {3u, 7u, 14057u, 0x0580D054u,
         "096749e73195c2144972e6023b62493430180f07fe581f34264dd2de08d5948e",
         "89504e470d0a1a0a0000000d49484452000001000000010008060000005c72a866"},
        {3u, 8u, 67624u, 0x05810740u,
         "caed8b5bd15fc7ec79258a0cf0fd5fda033a4b5974f6e3058523e0656d1f0696",
         "280000008000000000010000010020000000000000080100000000000000000000"},
        {3u, 9u, 16936u, 0x05820F68u,
         "cff972e1a7e331e9173b48db81c561adbfd222a78d78fb6e500cf962203ea3b1",
         "280000004000000080000000010020000000000000420000000000000000000000"},
        {3u, 10u, 9640u, 0x05825190u,
         "d8c548b1d5e9081452d5500794aec2960815f1f11c50b6b49c6dd06ab34f42a8",
         "280000003000000060000000010020000000000080250000000000000000000000"},
        {3u, 11u, 4264u, 0x05827738u,
         "f73ad1122fbcae7254e521131fef5c77d6ec029838c2f60e08862171c8a45af9",
         "280000002000000040000000010020000000000080100000000000000000000000"},
        {3u, 12u, 1128u, 0x058287E0u,
         "c2e5e80afa53457f243f072b1edecd06a43df020915db9eb75ba2182580f9ea8",
         "280000001000000020000000010020000000000040040000000000000000000000"},
        {3u, 13u, 21580u, 0x05828C48u,
         "5276b61299b7302710c2c5f0e542e46d802a5a57ab6c410c815ff48856eb9310",
         "89504e470d0a1a0a0000000d49484452000001000000010008060000005c72a866"},
        {3u, 14u, 67624u, 0x0582E094u,
         "9edfd8b1df6c623903c55b2897850e3935c4f76a2c368fad49b15091a7591707",
         "280000008000000000010000010020000000000000080100000000000000000000"},
        {3u, 15u, 16936u, 0x0583E8BCu,
         "86a87bf6e9686a6566cb5d51edd4136c16dbec2a72d87017830eab757e5b29af",
         "280000004000000080000000010020000000000000420000000000000000000000"},
        {3u, 16u, 9640u, 0x05842AE4u,
         "1f0e7e8608faa34af27fd6d460fea8a7fa349bfe83527d354d2762df168eda41",
         "280000003000000060000000010020000000000080250000000000000000000000"},
        {3u, 17u, 4264u, 0x0584508Cu,
         "26e541fcc284bb7975b5c7d7fa551a9ccedd224dd533a898a69f6a78bd5c5069",
         "280000002000000040000000010020000000000080100000000000000000000000"},
        {3u, 18u, 1128u, 0x05846134u,
         "01c9b685dca0d8cc58356ebe364e829db4aeeab001b2007df6c21782582913d8",
         "280000001000000020000000010020000000000040040000000000000000000000"},
        {14u, 1u, 90u, 0x0584659Cu,
         "6cbb3cd74ac6c9ba1300048f6a5e5a2427698b042646a0f17326bf7d91260d1e",
         "00000100060000000000010020008a2600000100808000000100200028080100"},
        {14u, 2u, 90u, 0x058465F8u,
         "d2e3f0aa237c320ee9050d50acb437e9221a5f28894ae210e7e7d061d0cf59ac",
         "0000010006000000000001002000e93600000700808000000100200028080100"},
        {14u, 3u, 90u, 0x05846654u,
         "c359d979be014f1c56a2ff643a95806ac328d92acdbf7ef6c22ebbef90edee49",
         "00000100060000000000010020004c5400000d00808000000100200028080100"},
        {16u, 1u, 704u, 0x058466B0u,
         "f99b1aba417c9aaa8edd79d50b1d1a328144d9a14d8f81e4e847ee46d615ce2c",
         "c00234000000560053005f00560045005200530049004f004e0049004e004600"},
        {24u, 1u, 381u, 0x05846970u,
         "4bb79dcea0a901f7d9eac5aa05728ae92acb42e0cb22e5dd14134f4421a3d8df",
         "3c3f786d6c2076657273696f6e3d27312e302720656e636f64696e673d275554"},
    };
    return kLeaves;
}
ResourceTreeInfo gui_x86_resource_tree() {
    ResourceTreeInfo info{};
    info.directory_rva = kRsrcRva;
    info.directory_size = kRsrcSize;
    info.leaves = gui_x86_resource_leaves();
    return info;
}
std::size_t count_system_leaves(const std::vector<ResourceLeaf>& leaves) noexcept {
    std::size_t n = 0u;
    for (const ResourceLeaf& l : leaves) {
        if (is_system_resource_type(l.type)) ++n;
    }
    return n;
}
bool resource_sets_equal(const std::vector<ResourceLeaf>& a,
                         const std::vector<ResourceLeaf>& b) noexcept {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0u; i < a.size(); ++i) {
        if (a[i].type != b[i].type || a[i].name != b[i].name ||
            a[i].size != b[i].size ||
            std::strcmp(a[i].sha256, b[i].sha256) != 0) return false;
    }
    return true;
}
std::uint32_t resource_stream_key(std::uint32_t key, std::uint32_t type,
                                  std::size_t offset) noexcept {
    return key ^ (type * 0x01000193u) ^
           (static_cast<std::uint32_t>(offset) << 8u);
}
std::uint8_t resource_stream_byte(std::uint32_t key, std::uint32_t type,
                                  std::size_t offset, std::size_t index) noexcept {
    const std::uint32_t stream = resource_stream_key(key, type, offset) ^
        static_cast<std::uint32_t>(index * 0x9E3779B9u);
    return static_cast<std::uint8_t>(stream >> 13u);
}
bool transform_resource_data(std::vector<std::uint8_t>& rsrc,
                             std::uint32_t rsrc_va, std::uint32_t key,
                             std::vector<ResourceChange>& changes,
                             std::string* err) {
    changes.clear();
    std::vector<ResourceLeaf> leaves;
    if (!parse_resource_tree(rsrc.data(), rsrc.size(), rsrc_va, leaves, err)) {
        return false;
    }
    for (const ResourceLeaf& leaf : leaves) {
        if (is_system_resource_type(leaf.type) || leaf.size == 0u) continue;
        const std::uint32_t rel = leaf.data_rva - rsrc_va;
        for (std::uint32_t j = 0u; j < leaf.size; ++j) {
            rsrc[static_cast<std::size_t>(rel) + j] ^=
                resource_stream_byte(key, leaf.type, rel, j);
        }
        changes.push_back({leaf.type, leaf.name, rel, leaf.size});
    }
    return true;
}
std::vector<std::uint8_t> encode_resource_flag(std::uint32_t key) {
    const std::string tag = "VCLONE-RSC ENC=1 KEY=" + hex32(key) + "\n";
    return std::vector<std::uint8_t>(tag.begin(), tag.end());
}
bool read_resource_flag(const std::uint8_t* tail, std::size_t n,
                        std::uint32_t& key) noexcept {
    static const char kPrefix[] = "VCLONE-RSC ENC=1 KEY=";
    const std::size_t p = std::strlen(kPrefix);
    if (tail == nullptr || n < p + 8u) return false;
    if (std::memcmp(tail, kPrefix, p) != 0) return false;
    std::string s;
    s.reserve(8u);
    for (std::size_t i = 0u; i < 8u; ++i) s.push_back(static_cast<char>(tail[p + i]));
    return parse_hex32(s, key);
}
const char* watermark_state_name(WatermarkState s) noexcept {
    switch (s) {
        case WatermarkState::Absent: return "absent";
        case WatermarkState::Disabled: return "disabled";
        case WatermarkState::Used: return "used";
        case WatermarkState::NotFound: return "not-found";
    }
    return "unknown";
}
std::string format_watermark_message(WatermarkState state,
                                     const std::string& name) {
    const char* tmpl = "";
    switch (state) {
        case WatermarkState::Absent: return std::string();
        case WatermarkState::Disabled: tmpl = kMsgWatermarkDisabled; break;
        case WatermarkState::Used: tmpl = kMsgWatermarkUsed; break;
        case WatermarkState::NotFound: tmpl = kMsgWatermarkNotFound; break;
    }
    std::string out(tmpl);
    replace_all(out, "%s", name);
    return out;
}
WatermarkResolution resolve_watermark(const WatermarkCatalog& catalog,
                                      const std::string& requested_name,
                                      bool edition_allows) {
    WatermarkResolution r{};
    r.state = WatermarkState::Absent;
    r.name = requested_name;
    r.entry = nullptr;
    if (requested_name.empty()) return r;
    if (!edition_allows) {
        r.state = WatermarkState::Disabled;
    } else {
        for (const WatermarkEntry& e : catalog.entries) {
            if (e.name == requested_name) {
                r.entry = &e;
                r.state = e.enabled ? WatermarkState::Used : WatermarkState::Disabled;
                break;
            }
        }
        if (r.entry == nullptr) r.state = WatermarkState::NotFound;
    }
    r.message = format_watermark_message(r.state, requested_name);
    return r;
}
bool watermark_symbols_match(char a, char b) noexcept {
    if (a == '?' || b == '?') return true;
    const unsigned char ca = static_cast<unsigned char>(a);
    const unsigned char cb = static_cast<unsigned char>(b);
    return std::toupper(ca) == std::toupper(cb);
}
bool watermarks_similar(const std::string& a, const std::string& b) {
    if (a.size() > b.size()) return watermarks_similar(b, a);
    if (a.empty()) return false;
    for (std::size_t shift = 0u; shift + a.size() <= b.size(); ++shift) {
        bool ok = true;
        for (std::size_t i = 0u; i < a.size(); ++i) {
            if (!watermark_symbols_match(a[i], b[shift + i])) { ok = false; break; }
        }
        if (ok) return true;
    }
    return false;
}
std::string compile_watermark_pattern(const std::string& value, unsigned filler) {
    static const char kDigits[] = "0123456789abcdef";
    std::string out;
    out.reserve(value.size());
    for (char c : value) {
        const int n = hex_nibble(c);
        if (n >= 0) out.push_back(kDigits[static_cast<std::size_t>(n)]);
        else if (c == '?') out.push_back('?');
        else out.push_back(kDigits[filler & 0xFu]);
    }
    return out;
}
WatermarkPattern make_watermark_pattern(const std::string& value, unsigned filler) {
    const std::string compiled = compile_watermark_pattern(value, filler);
    WatermarkPattern p;
    p.data.reserve((compiled.size() + 1u) / 2u);
    p.mask.reserve((compiled.size() + 1u) / 2u);
    for (std::size_t i = 0u; i < compiled.size(); i += 2u) {
        const int hi = hex_nibble(compiled[i]);
        const int lo = (i + 1u < compiled.size()) ? hex_nibble(compiled[i + 1u]) : 0;
        const bool hi_wild = compiled[i] == '?';
        const bool lo_wild = (i + 1u >= compiled.size()) || compiled[i + 1u] == '?';
        const std::uint8_t db = static_cast<std::uint8_t>(
            ((hi < 0 ? 0 : hi) << 4) | (lo < 0 ? 0 : lo));
        std::uint8_t mb = 0u;
        if (!hi_wild) mb = static_cast<std::uint8_t>(mb | 0xF0u);
        if (!lo_wild) mb = static_cast<std::uint8_t>(mb | 0x0Fu);
        p.data.push_back(db);
        p.mask.push_back(mb);
    }
    return p;
}
bool scan_bytes_for_watermark(const std::uint8_t* bytes, std::size_t n,
                              const WatermarkPattern& pattern) noexcept {
    if (bytes == nullptr || pattern.data.empty() ||
        pattern.data.size() != pattern.mask.size() || n < pattern.data.size()) {
        return false;
    }
    for (std::size_t start = 0u; start + pattern.data.size() <= n; ++start) {
        bool ok = true;
        for (std::size_t i = 0u; i < pattern.data.size(); ++i) {
            if ((bytes[start + i] & pattern.mask[i]) !=
                (pattern.data[i] & pattern.mask[i])) { ok = false; break; }
        }
        if (ok) return true;
    }
    return false;
}
std::vector<std::uint8_t> encode_watermark_sidecar(const WatermarkSidecar& w) {
    std::string s = "VCLONE-WMK\n";
    s += "opts=0x" + hex_min(w.options) + "\n";
    s += std::string("serialLock=") + (w.serial_lock ? "1" : "0") + "\n";
    s += std::string("hwidBind=") + (w.hwid_bind ? "1" : "0") + "\n";
    s.push_back('\0');
    const std::uint32_t record_size = static_cast<std::uint32_t>(
        10u + w.name.size() + 4u);
    std::vector<std::uint8_t> out(s.begin(), s.end());
    out.push_back(static_cast<std::uint8_t>(record_size));
    out.push_back(static_cast<std::uint8_t>(record_size >> 8u));
    out.push_back(static_cast<std::uint8_t>(record_size >> 16u));
    out.push_back(static_cast<std::uint8_t>(record_size >> 24u));
    const std::string label = "WATERMARK\n" + w.name;
    out.insert(out.end(), label.begin(), label.end());
    out.push_back(static_cast<std::uint8_t>(w.key));
    out.push_back(static_cast<std::uint8_t>(w.key >> 8u));
    out.push_back(static_cast<std::uint8_t>(w.key >> 16u));
    out.push_back(static_cast<std::uint8_t>(w.key >> 24u));
    out.resize(512u, 0u);
    return out;
}
bool decode_watermark_sidecar(const std::uint8_t* blob, std::size_t n,
                              WatermarkSidecar& out, std::string* err) {
    static const char kHeader[] = "VCLONE-WMK\n";
    const std::size_t h = std::strlen(kHeader);
    const auto fail = [err](const char* why) {
        if (err != nullptr) *err = why;
        return false;
    };
    if (blob == nullptr || n < h || std::memcmp(blob, kHeader, h) != 0) {
        return fail("bad VCLONE-WMK header");
    }
    std::string text;
    for (std::size_t i = h; i < n && blob[i] != 0u; ++i) {
        text.push_back(static_cast<char>(blob[i]));
    }
    std::istringstream in(text);
    std::string line;
    if (!std::getline(in, line) || line.rfind("opts=0x", 0u) != 0u) {
        return fail("missing opts");
    }
    if (!parse_hex32(line.substr(7u), out.options)) return fail("bad opts");
    if (!std::getline(in, line) ||
        (line != "serialLock=0" && line != "serialLock=1")) {
        return fail("missing serialLock");
    }
    out.serial_lock = (line.back() == '1');
    if (!std::getline(in, line) ||
        (line != "hwidBind=0" && line != "hwidBind=1")) {
        return fail("missing hwidBind");
    }
    out.hwid_bind = (line.back() == '1');
    const std::size_t nul = h + text.size();
    if (nul + 5u > n) return fail("missing record header");
    const std::uint32_t record = rd32(blob, nul + 1u);
    const std::size_t record_at = nul + 5u;
    if (record < 14u || record > n - record_at) return fail("bad record size");
    const std::size_t payload = record_at + static_cast<std::size_t>(record) - 4u;
    if (payload < record_at || payload > n) return fail("bad record bounds");
    static const char kLabel[] = "WATERMARK\n";
    const std::size_t l = std::strlen(kLabel);
    if (payload < record_at + l ||
        std::memcmp(blob + record_at, kLabel, l) != 0) {
        return fail("bad watermark label");
    }
    out.name.assign(reinterpret_cast<const char*>(blob + record_at + l),
                    payload - record_at - l);
    out.key = rd32(blob, payload);
    return true;
}
MetadataOptions decode_metadata_options(std::uint32_t raw) noexcept {
    MetadataOptions o{};
    o.raw = raw;
    o.strip_debug = (raw & kOptStripDebug) != 0u;
    o.strip_relocs = (raw & kOptStripRelocs) != 0u;
    o.resource_protection = (raw & kOptResourceProtect) != 0u;
    o.shadow_stack = (raw & kOptShadowStack) != 0u;
    o.stack_trace = (raw & kOptStackTrace) != 0u;
    return o;
}
const char* metadata_option_name(std::uint32_t bit) noexcept {
    switch (bit) {
        case kOptStripDebug: return "StripDebugInfo";
        case kOptStripRelocs: return "StripRelocations";
        case kOptResourceProtect: return "ResourceProtection";
        case kOptShadowStack: return "ShadowStackCompatible";
        case kOptStackTrace: return "StackTrace";
        default: return "Unknown";
    }
}
const std::vector<MetadataString>& metadata_strings() {
    static const std::vector<MetadataString> kStrings = {
        {"ResourceProtection", "Resource Protection", 0xCC03A4u, Confidence::Observed},
        {"StripDebugInfo", "Strip Debug Information", 0xCC0668u, Confidence::Observed},
        {"StripRelocations", "Strip Relocations (for EXE files only)", 0xCC0680u, Confidence::Observed},
        {"ShadowStackCompatible", "Shadow Stack Compatible", 0xCC05ECu, Confidence::Observed},
        {"StackTrace", "Stack Trace", 0xCC062Cu, Confidence::Observed},
        {"StackTraceDecoder", "Stack Trace Decoder for .NET", 0xCC0638u, Confidence::Observed},
        {"Watermark", "Watermark", 0xCBE894u, Confidence::Observed},
        {"Watermarks", "Watermarks", 0xCBE888u, Confidence::Observed},
        {"AddWatermark", "Add Watermark", 0xCBF104u, Confidence::Observed},
        {"DeleteWatermark", "Delete watermark", 0xCBF620u, Confidence::Observed},
        {"WatermarkHelp", "Use the drop-down list to select the necessary watermark in order to include it in the protected file.", 0xCC0920u, Confidence::Observed},
        {"WatermarkIsDisabled", kMsgWatermarkDisabled, 0xCC0988u, Confidence::Observed},
        {"WatermarkIsUsed", kMsgWatermarkUsed, 0xCC09B0u, Confidence::Observed},
        {"WatermarkNotFound", kMsgWatermarkNotFound, 0xCC09DCu, Confidence::Observed},
        {"WaterMarkName", "WaterMarkName", 0xCBEBBCu, Confidence::Observed},
        {"VMSegmentsHelp", "Additional segments will be added to the file during compilation. Data will be written to these segments (virtualized code, mutated code, VM interpreters, watermarks, etc).", 0xCC0818u, Confidence::Observed},
        {"VMProtectDecryptStringA", "VMProtectDecryptStringA", 0xCC2D8Cu, Confidence::Observed},
        {"VMProtectDecryptStringW", "VMProtectDecryptStringW", 0xCC2DA4u, Confidence::Observed},
        {"VMProtectFreeString", "VMProtectFreeString", 0xCC2DBCu, Confidence::Observed},
        {"AddWatermarkKey", "AddWatermark", 0xCC133Cu, Confidence::Observed},
        {"DeleteWatermarkKey", "DeleteWatermark", 0xCC14B0u, Confidence::Observed},
        {"WatermarkHelpKey", "WatermarkHelp", 0xCC1DDCu, Confidence::Observed},
        {"WatermarkIsDisabledKey", "WatermarkIsDisabled", 0xCC1DECu, Confidence::Observed},
        {"WatermarkIsUsedKey", "WatermarkIsUsed", 0xCC1E00u, Confidence::Observed},
        {"WatermarkNotFoundKey", "WatermarkNotFound", 0xCC1E10u, Confidence::Observed},
    };
    return kStrings;
}
const MetadataString* find_metadata_string(const char* key) noexcept {
    if (key == nullptr) return nullptr;
    for (const MetadataString& s : metadata_strings()) {
        if (std::strcmp(s.key, key) == 0) return &s;
    }
    return nullptr;
}
std::size_t metadata_string_count() noexcept { return metadata_strings().size(); }
std::vector<const char*> emitted_sidecar_sections(const MetadataOptions& o,
                                                  bool watermark_used) {
    std::vector<const char*> v;
    if (o.resource_protection) v.push_back(".vrsc");
    if (watermark_used) v.push_back(".vwmk");
    if (o.stack_trace) v.push_back(".vstk");
    if (o.shadow_stack) v.push_back(".CET");
    return v;
}
std::string resource_manifest_text(const MetadataOptions& o, std::uint32_t key) {
    std::string s = "ENCRYPTED-RESOURCES\n";
    s += hex32(key) + "\n";
    s += "system types preserved: ICON(3) GROUP_ICON(14) VERSION(16) MANIFEST(24)\n";
    s += "non-system resource data XOR-encrypted in .rsrc";
    s += "\nENCFLAG=";
    s += o.resource_protection ? "1" : "0";
    s += "\nRSRC-KEY=" + hex32(key) + "\n";
    return s;
}
bool strip_relocations_permitted(bool is_exe, const RelocationFacts& facts) {
    return is_exe && facts.section_present && facts.rva != 0u && facts.size != 0u;
}
std::string metadata_summary() {
    const MetadataOptions all = decode_metadata_options(0xFFFFFFFFu);
    std::ostringstream os;
    os << "metadata strings=" << metadata_string_count()
       << " evidence=" << evidence_count()
       << " bits=" << metadata_option_name(kOptResourceProtect) << "/"
       << metadata_option_name(kOptStripDebug) << "/"
       << metadata_option_name(kOptStripRelocs) << "/"
       << metadata_option_name(kOptStackTrace) << "/"
       << metadata_option_name(kOptShadowStack)
       << " allset=" << (all.resource_protection && all.strip_debug &&
                         all.strip_relocs && all.stack_trace && all.shadow_stack)
       << " reloc=0x" << hex32(kRelocRva) << "/" << kRelocSize
       << " debug=0";
    return os.str();
}
}
}
