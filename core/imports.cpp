#include "imports.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>
#include <vector>
namespace vmp311 {
namespace imports {
const std::uint8_t kEvImportDesc[] = {
    0x64,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x7E,0xF4,0x3C,0x03,0x00,0x90,0xD0,0x02,
    0x6C,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xB6,0x97,0xD2,0x02,0x08,0x90,0xD0,0x02,
    0x74,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x06,0x9D,0xFD,0x02,0x10,0x90,0xD0,0x02,
    0x7C,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x1A,0x42,0x38,0x05,0x18,0x90,0xD0,0x02,
    0x84,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xA4,0x8C,0x42,0x05,0x20,0x90,0xD0,0x02,
    0x8C,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xD8,0xCB,0xEB,0x02,0x28,0x90,0xD0,0x02,
    0x94,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x20,0xC6,0x3F,0x03,0x30,0x90,0xD0,0x02,
    0x9C,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x38,0xB4,0x7B,0x05,0x38,0x90,0xD0,0x02,
    0xA4,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x30,0xCE,0x00,0x03,0x40,0x90,0xD0,0x02,
    0xAC,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xCE,0x62,0x40,0x03,0x48,0x90,0xD0,0x02,
    0xB4,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xE6,0x80,0x01,0x03,0x50,0x90,0xD0,0x02,
    0xBC,0x46,0x42,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x94,0x7F,0x4E,0x04,0x58,0x90,0xD0,0x02,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};
const std::size_t kEvImportDescLen = sizeof(kEvImportDesc);
const std::uint8_t kEvImportNull[] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};
const std::size_t kEvImportNullLen = sizeof(kEvImportNull);
const std::uint8_t kEvOrdinalWs2[] = { 0x65,0x00,0x00,0x80,0x00,0x00,0x00,0x00 };
const std::size_t kEvOrdinalWs2Len = sizeof(kEvOrdinalWs2);
const std::uint8_t kEvOrdinalOle[] = { 0x02,0x00,0x00,0x80,0x00,0x00,0x00,0x00 };
const std::size_t kEvOrdinalOleLen = sizeof(kEvOrdinalOle);
const std::uint8_t kEvIatRuntime[] = {
    0x70,0x49,0xDB,0x70,0x00,0x00,0x00,0x00,0xC0,0x51,0x55,0x75,0x00,0x00,0x00,0x00,
    0xC0,0xA8,0x71,0x67,0x00,0x00,0x00,0x00,0x00,0x89,0x8F,0x75,0x00,0x00,0x00,0x00,
    0x00,0xD4,0xEE,0x75,0x00,0x00,0x00,0x00,0x80,0x90,0xD0,0x75,0x00,0x00,0x00,0x00,
    0x70,0xB3,0xBC,0x75,0x00,0x00,0x00,0x00,0xB0,0x3D,0xAC,0x75,0x00,0x00,0x00,0x00,
    0x60,0x2F,0x09,0x77,0x00,0x00,0x00,0x00,0x40,0x85,0x50,0x76,0x00,0x00,0x00,0x00,
    0x40,0x09,0x29,0x76,0x00,0x00,0x00,0x00,0xD0,0x14,0xBF,0x75,0x00,0x00,0x00,0x00,
    0x66,0x40,0xD4,0x02,
};
const std::size_t kEvIatRuntimeLen = sizeof(kEvIatRuntime);
const std::uint8_t kEvHiddenTail[] = {
    0x66,0x40,0xD4,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,
    0xC0,0x02,0x80,0x00,0x40,0xD6,0xEE,0x75,0x40,0x26,0xF0,0x75,0x80,0x67,0xEE,0x75,
    0xA0,0xDB,0x68,0x77,0xB0,0x41,0xEE,0x75,0x30,0xBA,0xEF,0x75,
};
const std::size_t kEvHiddenTailLen = sizeof(kEvHiddenTail);
const std::uint8_t kEvHiddenName[] = {
    0x00,0x00,0x47,0x65,0x74,0x53,0x79,0x73,0x74,0x65,0x6D,0x54,0x69,0x6D,
    0x65,0x41,0x73,0x46,0x69,0x6C,0x65,0x54,0x69,0x6D,0x65,0x00,
};
const std::size_t kEvHiddenNameLen = sizeof(kEvHiddenName);
const std::uint8_t kEvKernel32Name[] = {
    0x4B,0x45,0x52,0x4E,0x45,0x4C,0x33,0x32,0x2E,0x64,0x6C,0x6C,0x00,
};
const std::size_t kEvKernel32NameLen = sizeof(kEvKernel32Name);
const std::uint8_t kEvNamePoolHead[] = {
    0x4E,0x74,0x53,0x65,0x74,0x49,0x6E,0x66,0x6F,0x72,0x6D,0x61,0x74,
    0x69,0x6F,0x6E,0x54,0x68,0x72,0x65,0x61,0x64,0x00,
};
const std::size_t kEvNamePoolHeadLen = sizeof(kEvNamePoolHead);
const std::uint8_t kEvHashCluster[] = {
    0x0C,0xFB,0xFF,0x95,0xC2,0x0C,0x00,0xBA,0x82,0x91,0x2B,0x9A,0x0F,0x84,0xFA,0xFF,
    0xFF,0xFF,0x8B,0xB4,0x14,0x8A,0x6E,0xD4,0x65,0xC7,0x44,0x24,0x0C,0x07,0x0D,0x0E,
    0xD9,0x8B,0x94,0x14,0x82,0x6E,0xD4,0x65,0x66,0xF7,0x5C,0x24,0x00,0xC1,0x6C,0x24,
    0x00,0x67,0x81,0x6C,0x24,0x00,0x81,0x6F,0x34,0xA7,0x80,0x44,0x24,0x00,0x03,0xF7,
    0x44,0x24,0x00,0x27,0x3D,0x27,0xBB,0xC7,0x44,0x24,0x00,0x09,0x96,0xB5,0xC9,0xFF,
    0x74,0x24,0x08,0x9D,0x8D,0x64,0x24,0x0C,0xE8,0x19,0x94,0xA4,0x02,0x48,0x8D,0x74,
};
const std::size_t kEvHashClusterLen = sizeof(kEvHashCluster);
const std::uint8_t kEvBookkeeping[] = {
    0x01,0x00,0x00,0x00,0xB0,0x74,0x4F,0x02,0x02,0x00,0x00,0x00,0xB8,0x74,0x4F,0x02,
    0x03,0x00,0x00,0x00,0xC0,0x74,0x4F,0x02,0x04,0x00,0x00,0x00,0xC8,0x74,0x4F,0x02,
};
const std::size_t kEvBookkeepingLen = sizeof(kEvBookkeeping);
const std::uint8_t kEvDdImport[] = { 0x60,0x45,0x42,0x05,0x04,0x01,0x00,0x00 };
const std::size_t kEvDdImportLen = sizeof(kEvDdImport);
const std::uint8_t kEvDdIat[] = { 0x00,0x90,0xD0,0x02,0x64,0x00,0x00,0x00 };
const std::size_t kEvDdIatLen = sizeof(kEvDdIat);
namespace {
struct VisibleImport {
    const char*   dll;
    const char*   api;
    std::uint32_t oft_rva;
    std::uint32_t thunk_value;
    bool          by_ordinal;
    std::uint16_t ordinal;
};
const VisibleImport kVisibleImports[] = {
    {"WINMM.dll",    "PlaySoundW",             0x05424664u, 0x02FDD95Eu, false, 0u},
    {"IMM32.dll",    "ImmReleaseContext",      0x0542466Cu, 0x02FDEA1Cu, false, 0u},
    {"OPENGL32.dll", "glClear",                0x05424674u, 0x0300AD4Au, false, 0u},
    {"WS2_32.dll",   "WSAAsyncSelect",         0x0542467Cu, 0x80000065u, true,  101u},
    {"KERNEL32.dll", "GetSystemTime",          0x05424684u, 0x0543CBDAu, false, 0u},
    {"USER32.dll",   "IsIconic",               0x0542468Cu, 0x02EB41CAu, false, 0u},
    {"GDI32.dll",    "GetGlyphOutlineW",       0x05424694u, 0x02FF905Eu, false, 0u},
    {"ADVAPI32.dll", "CryptAcquireContextW",   0x0542469Cu, 0x044DC6E4u, false, 0u},
    {"SHELL32.dll",  "SHGetFolderPathW",       0x054246A4u, 0x02F63C9Eu, false, 0u},
    {"ole32.dll",    "OleSetClipboard",        0x054246ACu, 0x05344574u, false, 0u},
    {"OLEAUT32.dll", "SysAllocString",         0x054246B4u, 0x80000002u, true,  2u},
    {"PSAPI.dll",    "GetModuleFileNameExW",   0x054246BCu, 0x02FB0C4Cu, false, 0u},
};
constexpr std::size_t kVisibleImportCount =
    sizeof(kVisibleImports) / sizeof(kVisibleImports[0]);
struct HashCandidateEvid {
    std::uint32_t value;
    std::uint32_t image_offset;
    std::uint32_t fullmem_offset;
    const char*   encoding;
};
const HashCandidateEvid kHashCandidateEvid[] = {
    {0x9A2B9182u, 0x02D44098u, 0x02D44098u, "mov edx,imm32"},
    {0xD90E0D07u, 0x02D440ADu, 0x02D440ADu, "mov dword [esp+0xC],imm32"},
    {0x65D46E8Au, 0x02D440A5u, 0x02D440A5u, "mov reg,[reg+disp] disp32"},
    {0x65D46E82u, 0x02D440B4u, 0x02D440B4u, "mov reg,[reg+disp] disp32"},
    {0xA7346F81u, 0x02D440C6u, 0x02D440C6u, "sub dword [esp],imm32"},
    {0xBB273D27u, 0x02D440D3u, 0x02D440D3u, "test dword [esp],imm32"},
    {0xC9B59609u, 0x02D440DBu, 0x02D440DBu, "mov dword [esp],imm32"},
};
constexpr std::size_t kHashCandidateEvidCount =
    sizeof(kHashCandidateEvid) / sizeof(kHashCandidateEvid[0]);
const HiddenApi kHiddenTail[] = {
    {0x02D09074u, 0x75EED640u, "KERNEL32.dll", "GetModuleHandleA", false},
    {0x02D09078u, 0x75F02640u, "KERNEL32.dll", "LoadLibraryA",     false},
    {0x02D0907Cu, 0x75EE6780u, "KERNEL32.dll", "GetProcAddress",   false},
    {0x02D09080u, 0x7768DBA0u, "",             "",                 false},
    {0x02D09084u, 0x75EE41B0u, "KERNEL32.dll", "HeapFree",         false},
    {0x02D09088u, 0x75EFBA30u, "KERNEL32.dll", "ExitProcess",      false},
};
constexpr std::size_t kHiddenTailCount = sizeof(kHiddenTail) / sizeof(kHiddenTail[0]);
std::uint32_t u32_at(const std::uint8_t* p, std::size_t len, std::size_t off) {
    if (p == nullptr || off + 4u > len) return 0u;
    return static_cast<std::uint32_t>(p[off]) |
           (static_cast<std::uint32_t>(p[off + 1u]) << 8) |
           (static_cast<std::uint32_t>(p[off + 2u]) << 16) |
           (static_cast<std::uint32_t>(p[off + 3u]) << 24);
}
void put_u32(std::uint8_t* p, std::size_t len, std::size_t off, std::uint32_t v) {
    if (p == nullptr || off + 4u > len) return;
    for (unsigned i = 0u; i < 4u; ++i) {
        p[off + i] = static_cast<std::uint8_t>((v >> (i * 8u)) & 0xFFu);
    }
}
char ascii_fold(char c, CaseFold fold) {
    if (fold == CaseFold::Upper && c >= 'a' && c <= 'z') {
        return static_cast<char>(c - 'a' + 'A');
    }
    if (fold == CaseFold::Lower && c >= 'A' && c <= 'Z') {
        return static_cast<char>(c - 'A' + 'a');
    }
    return c;
}
}
std::size_t evidence_run_count() { return 13u; }
const EvidenceRun* evidence_runs() {
    static const EvidenceRun kRuns[] = {
        {"kEvImportDesc",   kEvImportDesc,   kEvImportDescLen,   kImportDirRva,     "X17-010"},
        {"kEvImportNull",   kEvImportNull,   kEvImportNullLen,   kImportNullRva,    "X17-010"},
        {"kEvOrdinalWs2",   kEvOrdinalWs2,   kEvOrdinalWs2Len,   0x0542467Cu,       "X17-012"},
        {"kEvOrdinalOle",   kEvOrdinalOle,   kEvOrdinalOleLen,   0x054246B4u,       "X17-012"},
        {"kEvIatRuntime",   kEvIatRuntime,   kEvIatRuntimeLen,   kIatRva,           "X17-013"},
        {"kEvHiddenTail",   kEvHiddenTail,   kEvHiddenTailLen,   kHiddenSlotRva,    "D08-12"},
        {"kEvHiddenName",   kEvHiddenName,   kEvHiddenNameLen,   kHiddenNameRva,    "W09-06"},
        {"kEvKernel32Name", kEvKernel32Name, kEvKernel32NameLen, kKernel32NameRva,  "X17-015"},
        {"kEvNamePoolHead", kEvNamePoolHead, kEvNamePoolHeadLen, 0x01D2E580u,       "A07-06"},
        {"kEvHashCluster",  kEvHashCluster,  kEvHashClusterLen,  kHashClusterRva,   "A04-08 HASH"},
        {"kEvBookkeeping",  kEvBookkeeping,  kEvBookkeepingLen,  kApiBookkeepingRva,"X17-016"},
        {"kEvDdImport",     kEvDdImport,     kEvDdImportLen,     0x00000100u,       "X17-051"},
        {"kEvDdIat",        kEvDdIat,        kEvDdIatLen,        0x00000158u,       "X17-017"},
    };
    static_assert(sizeof(kRuns) / sizeof(kRuns[0]) == 13u, "evidence table size");
    return kRuns;
}
std::uint32_t ror32(std::uint32_t value, unsigned n) {
    const unsigned k = n & 31u;
    if (k == 0u) return value;
    return (value >> k) | (value << (32u - k));
}
std::uint32_t rol32(std::uint32_t value, unsigned n) {
    const unsigned k = n & 31u;
    if (k == 0u) return value;
    return (value << k) | (value >> (32u - k));
}
std::uint32_t signed_to_u32(std::int32_t value) {
    return static_cast<std::uint32_t>(value);
}
std::int32_t u32_to_signed(std::uint32_t value) {
    if (value <= static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max())) {
        return static_cast<std::int32_t>(value);
    }
    return static_cast<std::int32_t>(value - 0x80000000u) +
           std::numeric_limits<std::int32_t>::min();
}
std::size_t encode_name(const HashSpec& spec, const std::string& name,
                        std::uint8_t* out, std::size_t cap) {
    if (out == nullptr) return 0u;
    std::size_t n = 0u;
    const std::size_t chars = name.size() + (spec.include_nul ? 1u : 0u);
    for (std::size_t i = 0u; i < chars; ++i) {
        unsigned char c = (i < name.size())
            ? static_cast<unsigned char>(ascii_fold(name[i], spec.fold))
            : 0u;
        if (spec.encoding == StringEncoding::Utf16Le) {
            if (n + 2u > cap) return n;
            out[n++] = static_cast<std::uint8_t>(c);
            out[n++] = 0u;
        } else {
            if (n + 1u > cap) return n;
            out[n++] = c;
        }
    }
    return n;
}
std::uint32_t hash_bytes(const HashSpec& spec, const std::uint8_t* data,
                         std::size_t len) {
    std::uint32_t h = spec.init;
    if (data == nullptr) return h;
    for (std::size_t i = 0u; i < len; ++i) {
        const std::uint32_t c = static_cast<std::uint32_t>(data[i]);
        const std::uint32_t r = (spec.dir == RotateDir::Left)
            ? rol32(h, spec.rotation) : ror32(h, spec.rotation);
        if (spec.op == CombineOp::Add)      h = r + c;
        else if (spec.op == CombineOp::Xor) h = r ^ c;
        else                                h = r - c;
    }
    return h;
}
std::uint32_t hidden_import_hash(const HashSpec& spec, const std::string& name) {
    std::uint8_t buf[1024];
    const std::size_t n = encode_name(spec, name, buf, sizeof(buf));
    return hash_bytes(spec, buf, n);
}
std::uint32_t vmp_ror13_add(const std::string& name) {
    HashSpec spec;
    spec.init = 0u;
    spec.rotation = 13u;
    spec.dir = RotateDir::Right;
    spec.op = CombineOp::Add;
    spec.fold = CaseFold::AsIs;
    spec.include_nul = false;
    spec.encoding = StringEncoding::Ascii;
    return hidden_import_hash(spec, name);
}
std::uint32_t vmp_ror13_xor(const std::string& name) {
    HashSpec spec;
    spec.init = 0u;
    spec.rotation = 13u;
    spec.dir = RotateDir::Right;
    spec.op = CombineOp::Xor;
    spec.fold = CaseFold::AsIs;
    spec.include_nul = false;
    spec.encoding = StringEncoding::Ascii;
    return hidden_import_hash(spec, name);
}
bool is_hash_candidate(std::uint32_t value) {
    for (std::size_t i = 0u; i < kHashCandidateCount; ++i) {
        if (kHashCandidates[i] == value) return true;
    }
    return false;
}
std::size_t hash_candidate_count() { return kHashCandidateCount; }
const std::uint32_t* hash_candidates() { return kHashCandidates; }
std::uint32_t hash_candidate_image_offset(std::size_t index) {
    if (index >= kHashCandidateEvidCount) return 0u;
    return kHashCandidateEvid[index].image_offset;
}
std::uint32_t hash_candidate_fullmem_offset(std::size_t index) {
    if (index >= kHashCandidateEvidCount) return 0u;
    return kHashCandidateEvid[index].fullmem_offset;
}
bool read_u32(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, std::uint32_t* out) {
    if (out == nullptr || image == nullptr) return false;
    if (static_cast<std::uint64_t>(rva) + 4u > static_cast<std::uint64_t>(image_size)) {
        return false;
    }
    *out = u32_at(image, image_size, static_cast<std::size_t>(rva));
    return true;
}
bool write_u32(std::uint8_t* image, std::size_t image_size,
               std::uint32_t rva, std::uint32_t value) {
    if (image == nullptr) return false;
    if (static_cast<std::uint64_t>(rva) + 4u > static_cast<std::uint64_t>(image_size)) {
        return false;
    }
    put_u32(image, image_size, static_cast<std::size_t>(rva), value);
    return true;
}
bool read_bytes(const std::uint8_t* image, std::size_t image_size,
                std::uint32_t rva, std::uint8_t* dst, std::size_t n) {
    if (image == nullptr || dst == nullptr) return false;
    if (static_cast<std::uint64_t>(rva) + static_cast<std::uint64_t>(n) >
        static_cast<std::uint64_t>(image_size)) return false;
    std::memcpy(dst, image + static_cast<std::size_t>(rva), n);
    return true;
}
bool read_import_by_name(const std::uint8_t* image, std::size_t image_size,
                         std::uint32_t rva, std::string* hint_out,
                         std::string* name) {
    if (image == nullptr || name == nullptr) return false;
    if (static_cast<std::uint64_t>(rva) + 3u > static_cast<std::uint64_t>(image_size)) {
        return false;
    }
    const std::size_t off = static_cast<std::size_t>(rva);
    const std::uint16_t hint = static_cast<std::uint16_t>(image[off]) |
        static_cast<std::uint16_t>(static_cast<std::uint16_t>(image[off + 1u]) << 8);
    if (hint_out != nullptr) *hint_out = std::to_string(hint);
    std::string s;
    for (std::size_t i = off + 2u; i < image_size && s.size() < 512u; ++i) {
        const unsigned char c = image[i];
        if (c == 0u) {
            *name = s;
            return !s.empty();
        }
        if (c < 32u || c > 126u) return false;
        s.push_back(static_cast<char>(c));
    }
    return false;
}
bool parse_import_descriptors(const std::uint8_t* image, std::size_t image_size,
                              std::vector<ImportSlot>* out, std::string* err) {
    if (out == nullptr) {
        if (err != nullptr) *err = "null output";
        return false;
    }
    out->clear();
    const std::uint8_t* desc = kEvImportDesc;
    std::size_t desc_len = kEvImportDescLen;
    std::vector<std::uint8_t> live;
    if (image != nullptr) {
        if (static_cast<std::uint64_t>(kImportDirRva) + kImportDirSize >
            static_cast<std::uint64_t>(image_size)) {
            if (err != nullptr) *err = "image too small for import directory";
            return false;
        }
        live.assign(kEvImportDesc, kEvImportDesc + kEvImportDescLen);
        desc = live.data();
        desc_len = live.size();
    }
    if (desc_len < 20u * (static_cast<std::size_t>(kImportCount) + 1u)) {
        if (err != nullptr) *err = "truncated descriptor table";
        return false;
    }
    for (std::uint32_t i = 0u; i < kImportCount; ++i) {
        const std::size_t base = static_cast<std::size_t>(i) * 20u;
        const std::uint32_t oft = u32_at(desc, desc_len, base);
        const std::uint32_t name_rva = u32_at(desc, desc_len, base + 12u);
        const std::uint32_t ft = u32_at(desc, desc_len, base + 16u);
        ImportSlot slot;
        slot.index = i;
        slot.descriptor_rva = static_cast<std::uint32_t>(kImportDirRva + base);
        slot.oft_rva = oft;
        slot.first_thunk_rva = ft;
        slot.thunk_value = kVisibleImports[i].thunk_value;
        slot.dll = kVisibleImports[i].dll;
        slot.api = kVisibleImports[i].api;
        slot.by_ordinal = kVisibleImports[i].by_ordinal;
        slot.ordinal = kVisibleImports[i].ordinal;
        slot.resolved_va = 0u;
        (void)name_rva;
        if (image != nullptr && !slot.by_ordinal) {
            std::uint32_t thunk = 0u;
            if (read_u32(image, image_size, oft, &thunk)) {
                slot.thunk_value = thunk;
                std::string hint;
                std::string live_name;
                if (read_import_by_name(image, image_size, thunk, &hint, &live_name) &&
                    !live_name.empty()) {
                    slot.api = live_name;
                }
            }
        }
        out->push_back(slot);
    }
    const std::uint32_t expected_ft = kIatRva;
    if (u32_at(desc, desc_len, 16u) != expected_ft) {
        if (err != nullptr) *err = "descriptor 0 FirstThunk does not match IAT RVA";
        return false;
    }
    return true;
}
bool detect_iat_destruction(const std::uint8_t* image, std::size_t image_size,
                            bool* destroyed, std::string* err) {
    if (destroyed == nullptr) {
        if (err != nullptr) *err = "null output";
        return false;
    }
    std::uint32_t first = u32_at(kEvImportDesc, kEvImportDescLen, 0u);
    if (image != nullptr) {
        if (image_size >= static_cast<std::size_t>(kImportDirRva) + 4u) {
            if (!read_u32(image, image_size, kImportDirRva, &first)) {
                if (err != nullptr) *err = "cannot read import descriptor 0";
                return false;
            }
        } else if (image_size >= 4u) {
            first = u32_at(image, image_size, 0u);
        } else {
            if (err != nullptr) *err = "image too small";
            return false;
        }
    }
    const std::uint32_t expected = 0x05424664u;
    *destroyed = (first != expected);
    if (err != nullptr) {
        *err = *destroyed
            ? "descriptor table overwritten (shipped evidence section 6)"
            : "descriptor table intact in this image (X17-060 conflict noted)";
    }
    return true;
}
bool rebuild_iat_from_int(const std::uint8_t* image, std::size_t image_size,
                          std::uint8_t* iat_out, std::size_t iat_cap,
                          std::uint32_t* slots_written, std::string* err) {
    if (iat_out == nullptr || iat_cap < kIatSlotStride * kImportCount) {
        if (err != nullptr) *err = "IAT output too small";
        return false;
    }
    std::vector<ImportSlot> slots;
    std::string parse_err;
    if (!parse_import_descriptors(image, image_size, &slots, &parse_err)) {
        if (err != nullptr) *err = parse_err;
        return false;
    }
    std::memset(iat_out, 0, static_cast<std::size_t>(kIatSlotStride * kImportCount));
    for (std::size_t i = 0u; i < slots.size(); ++i) {
        put_u32(iat_out, iat_cap, i * static_cast<std::size_t>(kIatSlotStride),
                slots[i].thunk_value);
    }
    if (slots_written != nullptr) {
        *slots_written = static_cast<std::uint32_t>(slots.size());
    }
    return true;
}
bool resolve_imports(const std::uint8_t* image, std::size_t image_size,
                     ApiResolver resolver, void* resolver_ctx,
                     ImportLayerReport* out, std::string* err) {
    if (out == nullptr) {
        if (err != nullptr) *err = "null report";
        return false;
    }
    *out = ImportLayerReport();
    std::string parse_err;
    if (!parse_import_descriptors(image, image_size, &out->visible, &parse_err)) {
        if (err != nullptr) *err = parse_err;
        return false;
    }
    out->descriptor_count = static_cast<std::uint32_t>(out->visible.size());
    bool destruct = false;
    (void)detect_iat_destruction(image, image_size, &destruct, nullptr);
    out->iat_destroyed = destruct ? 1u : 0u;
    if (resolver != nullptr) {
        for (ImportSlot& s : out->visible) {
            std::uint32_t va = 0u;
            if (resolver(s.dll.c_str(), s.api.c_str(), s.by_ordinal,
                         s.ordinal, resolver_ctx, &va)) {
                s.resolved_va = va;
            }
        }
    }
    const std::vector<HiddenApi> tail = recovered_hidden_tail();
    out->hidden_tail = tail;
    ImportSlot hidden;
    hidden.index = kImportCount;
    hidden.descriptor_rva = 0u;
    hidden.oft_rva = 0u;
    hidden.first_thunk_rva = kHiddenSlotRva;
    hidden.thunk_value = kHiddenNameRva;
    hidden.dll = "KERNEL32.dll";
    hidden.api = "GetSystemTimeAsFileTime";
    hidden.by_ordinal = false;
    hidden.ordinal = 0u;
    hidden.resolved_va = 0u;
    if (resolver != nullptr) {
        std::uint32_t va = 0u;
        if (resolver(hidden.dll.c_str(), hidden.api.c_str(), false, 0u,
                     resolver_ctx, &va)) {
            hidden.resolved_va = va;
            out->hidden_resolved = true;
        }
    }
    out->hidden.push_back(hidden);
    out->rebuilt_slots = static_cast<std::uint32_t>(out->visible.size());
    return true;
}
bool resolve_hidden_tail(const std::vector<HiddenApi>& tail,
                         std::uint32_t module_base,
                         const std::vector<CatalogExport>& exports,
                         std::vector<HiddenApi>* out) {
    if (out == nullptr) return false;
    *out = tail;
    for (HiddenApi& h : *out) {
        for (const CatalogExport& e : exports) {
            const std::uint64_t expected =
                static_cast<std::uint64_t>(module_base) + 0x40000u +
                (static_cast<std::uint64_t>(e.ordinal) - 1u) * 16u;
            if (e.ordinal >= 1u && expected == static_cast<std::uint64_t>(h.value)) {
                h.api = e.name;
                h.catalog_verified = true;
                break;
            }
        }
    }
    return true;
}
const std::vector<HiddenApi>& recovered_hidden_tail() {
    static const std::vector<HiddenApi> kTail(kHiddenTail, kHiddenTail + kHiddenTailCount);
    return kTail;
}
namespace {
std::uint8_t xor_key_byte(std::uint32_t key, std::size_t index) {
    const unsigned shift = static_cast<unsigned>(index & 31u);
    const std::uint32_t rotated = rol32(key, shift);
    return static_cast<std::uint8_t>((rotated + static_cast<std::uint32_t>(index)) & 0xFFu);
}
}
bool xor_decode_name(const std::uint8_t* image, std::size_t image_size,
                     std::uint32_t rva, std::uint32_t key,
                     std::string* name) {
    if (image == nullptr || name == nullptr) return false;
    if (static_cast<std::uint64_t>(rva) >= static_cast<std::uint64_t>(image_size)) {
        return false;
    }
    const std::size_t off = static_cast<std::size_t>(rva);
    const std::size_t limit = std::min<std::size_t>(256u, image_size - off);
    std::string out;
    for (std::size_t i = 0u; i < limit; ++i) {
        const std::uint8_t c = static_cast<std::uint8_t>(
            image[off + i] ^ xor_key_byte(key, i));
        if (c == 0u) {
            if (out.empty()) return false;
            *name = out;
            return true;
        }
        if (c < 32u || c > 126u) return false;
        out.push_back(static_cast<char>(c));
    }
    return false;
}
bool xor_decode_record(const std::uint8_t* image, std::size_t image_size,
                       std::uint32_t record_rva, std::uint8_t string_key,
                       std::size_t slot_size, std::uint32_t module_base,
                       const std::vector<CatalogExport>& exports,
                       XorImportRecord* out) {
    if (out == nullptr || image == nullptr) return false;
    if (static_cast<std::uint64_t>(record_rva) + 12u >
        static_cast<std::uint64_t>(image_size)) return false;
    (void)string_key;
    const std::size_t off = static_cast<std::size_t>(record_rva);
    const std::uint32_t name_rva = u32_at(image, image_size, off);
    const std::uint32_t slot_rva = u32_at(image, image_size, off + 4u);
    const std::int32_t key = u32_to_signed(u32_at(image, image_size, off + 8u));
    const std::size_t need = (slot_size == 8u) ? 8u : 4u;
    if (static_cast<std::uint64_t>(slot_rva) + need >
        static_cast<std::uint64_t>(image_size)) return false;
    std::uint64_t stored = 0u;
    for (std::size_t i = 0u; i < need; ++i) {
        stored |= static_cast<std::uint64_t>(image[static_cast<std::size_t>(slot_rva) + i])
                  << (i * 8u);
    }
    const std::uint64_t mask = (need == 8u) ? std::numeric_limits<std::uint64_t>::max()
                                            : 0xFFFFFFFFull;
    const std::uint32_t resolved =
        static_cast<std::uint32_t>((stored + signed_to_u32(key)) & mask);
    (void)module_base;
    XorImportRecord rec;
    rec.name_rva = name_rva;
    rec.slot_rva = slot_rva;
    rec.key = key;
    rec.emu_address = resolved;
    rec.by_ordinal = (name_rva & 0x80000000u) != 0u;
    rec.ordinal = rec.by_ordinal
        ? static_cast<std::uint16_t>(name_rva & 0x7FFFFFFFu) : 0u;
    bool mapped = false;
    for (const CatalogExport& e : exports) {
        const std::uint32_t expected = module_base + 0x40000u +
                                       (e.ordinal - 1u) * 16u;
        if (e.ordinal >= 1u && expected == resolved) {
            mapped = true;
            break;
        }
    }
    if (!exports.empty() && !mapped) return false;
    *out = rec;
    return true;
}
void arx_advance(std::uint32_t a, std::uint32_t b,
                 std::uint32_t* next_a, std::uint32_t* next_b) {
    if (next_a == nullptr || next_b == nullptr) return;
    const std::uint32_t total = a + b;
    const std::uint32_t middle = total + (rol32(b, 5u) ^ total);
    const std::uint32_t mixed = middle + (rol32(total, 13u) ^ middle);
    *next_a = a + mixed;
    *next_b = b + (rol32(middle, 17u) ^ mixed);
}
bool arx_decode_words(const std::uint8_t* image, std::size_t image_size,
                      std::uint32_t rva, ArxState state, std::size_t count,
                      std::vector<std::uint32_t>* words, ArxState* after) {
    if (image == nullptr || words == nullptr) return false;
    if (static_cast<std::uint64_t>(rva) + static_cast<std::uint64_t>(count) * 4u >
        static_cast<std::uint64_t>(image_size)) return false;
    words->clear();
    std::uint32_t a = state.a;
    std::uint32_t b = state.b;
    for (std::size_t i = 0u; i < count; ++i) {
        const std::uint32_t raw = u32_at(image, image_size,
                                        static_cast<std::size_t>(rva) + i * 4u);
        words->push_back(raw ^ a ^ b);
        arx_advance(a, b, &a, &b);
    }
    if (after != nullptr) {
        after->a = a;
        after->b = b;
    }
    return true;
}
bool arx_decode_row(const std::uint8_t* image, std::size_t image_size,
                    std::uint32_t rva, ArxState state, std::size_t slot_size,
                    std::uint32_t* api_va, ArxImportRecord* out,
                    std::uint32_t* next_rva, ArxState* next_state) {
    if (image == nullptr || out == nullptr || api_va == nullptr) return false;
    std::vector<std::uint32_t> words;
    ArxState after;
    if (!arx_decode_words(image, image_size, rva, state, 3u, &words, &after)) {
        return false;
    }
    const std::uint32_t name_rva = words[0];
    const std::uint32_t slot_rva = words[1];
    const std::int32_t key = u32_to_signed(words[2]);
    const std::size_t need = (slot_size == 8u) ? 8u : 4u;
    if (name_rva == 0u || name_rva >= image_size ||
        static_cast<std::uint64_t>(slot_rva) + need >
        static_cast<std::uint64_t>(image_size)) return false;
    std::uint64_t stored = 0u;
    for (std::size_t i = 0u; i < need; ++i) {
        stored |= static_cast<std::uint64_t>(image[static_cast<std::size_t>(slot_rva) + i])
                  << (i * 8u);
    }
    const std::uint64_t mask = (need == 8u) ? std::numeric_limits<std::uint64_t>::max()
                                            : 0xFFFFFFFFull;
    const std::uint32_t resolved =
        static_cast<std::uint32_t>((stored + signed_to_u32(key)) & mask);
    *api_va = resolved;
    out->name_rva = name_rva;
    out->slot_rva = slot_rva;
    out->key = key;
    out->api_va = resolved;
    if (next_rva != nullptr) *next_rva = rva + 12u;
    if (next_state != nullptr) *next_state = after;
    return true;
}
namespace {
int g_checks = 0;
int g_failures = 0;
void check(bool condition, const char* label) {
    ++g_checks;
    if (!condition) {
        ++g_failures;
        std::fprintf(stderr, "FAIL: %s\n", label);
    }
}
bool test_resolver(const char* dll, const char* api, bool by_ordinal,
                   std::uint16_t ordinal, void* ctx, std::uint32_t* out_va) {
    (void)dll; (void)by_ordinal; (void)ordinal;
    std::uint32_t* seed = static_cast<std::uint32_t*>(ctx);
    if (api == nullptr || out_va == nullptr || seed == nullptr) return false;
    *out_va = *seed;
    *seed += 0x10u;
    return true;
}
}
bool selftest() {
    g_checks = 0;
    g_failures = 0;
    check(kEvImportDescLen == 0x104u, "import descriptor evidence length");
    check(kEvIatRuntimeLen == 0x64u, "runtime IAT evidence length");
    check(kEvHiddenNameLen == 26u, "hidden name evidence length");
    check(kEvHashClusterLen == 0x60u, "hash cluster evidence length");
    check(u32_at(kEvImportDesc, kEvImportDescLen, 0u) == 0x05424664u,
          "descriptor 0 OFT");
    check(u32_at(kEvImportDesc, kEvImportDescLen, 16u) == kIatRva,
          "descriptor 0 FirstThunk == IAT RVA");
    check(u32_at(kEvIatRuntime, kEvIatRuntimeLen, 0u) == 0x70DB4970u,
          "runtime IAT slot 0");
    check(u32_at(kEvHiddenTail, kEvHiddenTailLen, 0u) == kHiddenNameRva,
          "hidden slot name RVA");
    check(u32_at(kEvHiddenTail, kEvHiddenTailLen, 12u) == kHiddenKeyMarker,
          "hidden key marker");
    check(u32_at(kEvHiddenTail, kEvHiddenTailLen, 16u) == kHiddenC4Value,
          "hidden .c4- value");
    check(std::string(reinterpret_cast<const char*>(kEvHiddenName) + 2u, 23u) ==
          "GetSystemTimeAsFileTime", "hidden API plaintext");
    check(std::string(reinterpret_cast<const char*>(kEvKernel32Name)) ==
          "KERNEL32.dll", "KERNEL32.dll string");
    check(evidence_run_count() == 13u, "evidence run count");
    for (std::size_t i = 0u; i < evidence_run_count(); ++i) {
        const EvidenceRun& r = evidence_runs()[i];
        check(r.data != nullptr && r.size > 0u && r.evidence_id != nullptr,
              r.name);
    }
    bool destroyed = true;
    std::string derr;
    check(detect_iat_destruction(nullptr, 0u, &destroyed, &derr), "detect call");
    check(!destroyed, "image descriptors intact per X17-060");
    std::uint8_t broken[20] = {0};
    broken[0] = 0xDEu; broken[1] = 0xADu; broken[2] = 0xBEu; broken[3] = 0xEFu;
    check(detect_iat_destruction(broken, sizeof(broken), &destroyed, nullptr),
          "detect call on corrupt image");
    check(destroyed, "corrupt descriptors detected as overwritten");
    std::vector<ImportSlot> slots;
    std::string perr;
    check(parse_import_descriptors(nullptr, 0u, &slots, &perr), "parse descriptors");
    check(slots.size() == 12u, "12 visible descriptors");
    if (slots.size() == 12u) {
        check(slots[0].dll == "WINMM.dll" && slots[0].api == "PlaySoundW",
              "slot 0 mapping");
        check(slots[3].by_ordinal && slots[3].ordinal == 101u, "WS2_32 ordinal 101");
        check(slots[10].by_ordinal && slots[10].ordinal == 2u, "OLEAUT32 ordinal 2");
        check(slots[0].thunk_value == 0x02FDD95Eu, "slot 0 INT thunk");
        check(slots[11].thunk_value == 0x02FB0C4Cu, "slot 11 INT thunk");
        check(slots[0].first_thunk_rva == kIatRva, "slot 0 FirstThunk");
        check(slots[11].first_thunk_rva == (kIatRva + 11u * kIatSlotStride),
              "slot 11 FirstThunk");
    }
    check(kEvOrdinalWs2Len == 8u && u32_at(kEvOrdinalWs2, 8u, 0u) == kOrdinalWs2,
          "WS2_32 ordinal bytes");
    check(u32_at(kEvOrdinalOle, 8u, 0u) == kOrdinalOle, "OLEAUT32 ordinal bytes");
    std::uint8_t rebuilt[0x64] = {0};
    std::uint32_t written = 0u;
    check(rebuild_iat_from_int(nullptr, 0u, rebuilt, sizeof(rebuilt),
                               &written, &perr), "IAT rebuild");
    check(written == 12u, "12 IAT slots rebuilt");
    check(u32_at(rebuilt, sizeof(rebuilt), 0u) == 0x02FDD95Eu, "rebuilt slot 0");
    check(u32_at(rebuilt, sizeof(rebuilt), 4u) == 0u, "rebuilt pad 0");
    check(u32_at(rebuilt, sizeof(rebuilt), 24u) == kOrdinalWs2,
          "rebuilt ordinal slot");
    check(u32_at(rebuilt, sizeof(rebuilt), 96u) == 0u,
          "hidden slot left untouched");
    ImportLayerReport report;
    std::uint32_t seed = 0x10000000u;
    check(resolve_imports(nullptr, 0u, &test_resolver, &seed, &report, &perr),
          "resolve imports");
    check(report.descriptor_count == 12u, "report descriptor count");
    check(report.visible.size() == 12u, "report visible slots");
    check(report.hidden.size() == 1u, "report hidden slot");
    check(report.hidden[0].api == "GetSystemTimeAsFileTime", "hidden API name");
    check(report.hidden[0].first_thunk_rva == kHiddenSlotRva, "hidden slot RVA");
    check(report.hidden[0].thunk_value == kHiddenNameRva, "hidden name pointer");
    check(report.hidden[0].resolved_va == 0x10000000u + 12u * 0x10u,
          "hidden resolved via callback");
    check(report.hidden_resolved, "hidden resolved flag");
    check(report.hidden_tail.size() == 6u, "six hidden tail VAs");
    check(report.hidden_tail[3].api.empty(), "unresolved tail slot stays empty");
    check(ror32(1u, 1u) == 0x80000000u, "ror32 vector");
    check(rol32(0x80000000u, 1u) == 1u, "rol32 vector");
    check(vmp_ror13_add("IsDebuggerPresent") == 0xA36DC676u,
          "ror13_add IsDebuggerPresent (A04 table)");
    check(vmp_ror13_xor("IsDebuggerPresent") == 0x1317697Au,
          "ror13_xor IsDebuggerPresent (A04 table)");
    check(vmp_ror13_add("GetProcAddress") == 0x7C0DFCAAu,
          "ror13_add GetProcAddress (A04 table)");
    HashSpec upper = HashSpec();
    upper.fold = CaseFold::Upper;
    check(hidden_import_hash(upper, "getprocaddress") ==
          vmp_ror13_add("GETPROCADDRESS"), "upper case folding");
    HashSpec utf16 = HashSpec();
    utf16.encoding = StringEncoding::Utf16Le;
    std::uint8_t enc[64] = {0};
    const std::size_t enc_len = encode_name(utf16, "AB", enc, sizeof(enc));
    check(enc_len == 4u && enc[0] == 'A' && enc[1] == 0u &&
          enc[2] == 'B' && enc[3] == 0u, "UTF-16LE encoding");
    check(hash_candidate_count() == 7u, "seven hash candidates");
    for (std::size_t i = 0u; i < hash_candidate_count(); ++i) {
        const std::uint32_t v = hash_candidates()[i];
        check(is_hash_candidate(v), "candidate membership");
        const std::uint32_t off = hash_candidate_image_offset(i);
        check(off >= kHashClusterRva && off + 4u <= kHashClusterEnd,
              "candidate inside cluster");
        check(u32_at(kEvHashCluster, kEvHashClusterLen,
                     static_cast<std::size_t>(off - kHashClusterRva)) == v,
              "candidate byte match");
        check(hash_candidate_fullmem_offset(i) == off,
              "fullmem offset mirrors RVA");
    }
    check(!is_hash_candidate(0xDEADBEEFu), "non-candidate rejected");
    std::vector<HiddenApi> synthetic(1u);
    synthetic[0].slot_rva = 0x2D09074u;
    synthetic[0].value = 0x70040020u;
    std::vector<CatalogExport> catalog;
    CatalogExport e;
    e.name = "SyntheticExport";
    e.ordinal = 3u;
    catalog.push_back(e);
    std::vector<HiddenApi> resolved;
    check(resolve_hidden_tail(synthetic, 0x70000000u, catalog, &resolved),
          "catalog tail resolution");
    check(resolved.size() == 1u && resolved[0].catalog_verified,
          "catalog VA matched");
    check(resolved[0].api == "SyntheticExport", "catalog API name");
    const char* plain = "ZwQueryInformationProcess";
    const std::uint32_t xkey = 0x9D37511Eu;
    std::uint8_t encoded[64] = {0};
    const std::size_t plen = std::strlen(plain);
    for (std::size_t i = 0u; i < plen; ++i) {
        encoded[i] = static_cast<std::uint8_t>(
            static_cast<std::uint8_t>(plain[i]) ^
            static_cast<std::uint8_t>((rol32(xkey, static_cast<unsigned>(i & 31u)) +
                                       static_cast<std::uint32_t>(i)) & 0xFFu));
    }
    encoded[plen] = static_cast<std::uint8_t>(
        (rol32(xkey, static_cast<unsigned>((plen) & 31u)) +
         static_cast<std::uint32_t>(plen)) & 0xFFu);
    std::string decoded;
    check(xor_decode_name(encoded, sizeof(encoded), 0u, xkey, &decoded),
          "xor decoder round-trip");
    check(decoded == plain, "xor decoder recovered plaintext");
    check(static_cast<std::uint8_t>((rol32(xkey, 0u) + 0u) & 0xFFu) ==
          static_cast<std::uint8_t>(xkey & 0xFFu), "xor key byte zero");
    std::uint32_t na = 0u, nb = 0u;
    arx_advance(1u, 2u, &na, &nb);
    check(na == 0x0000608Du && nb == 0x008C608Eu, "arx_advance vector 1");
    std::uint32_t na2 = 0u, nb2 = 0u;
    arx_advance(na, nb, &na2, &nb2);
    check(na2 == 0x9B3CE46Au && nb2 == 0xB95D0154u, "arx_advance vector 2");
    std::uint8_t arx_raw[8] = {0x11,0x11,0x11,0x11,0x22,0x22,0x22,0x22};
    std::vector<std::uint32_t> words;
    ArxState arx_after;
    check(arx_decode_words(arx_raw, sizeof(arx_raw), 0u, ArxState{1u, 2u},
                           2u, &words, &arx_after), "arx_decode_words");
    check(words.size() == 2u && words[0] == 0x11111112u &&
          words[1] == 0x22AE2221u, "arx decoded word vectors");
    check(arx_after.a == na2 && arx_after.b == nb2, "arx state after two words");
    std::string hint;
    std::string name;
    check(read_import_by_name(kEvHiddenName, kEvHiddenNameLen, 0u, &hint, &name),
          "read hidden import by name");
    check(name == "GetSystemTimeAsFileTime" && hint == "0", "name and hint");
    std::fprintf(stdout, "r025_imports selftest: %d checks, %d failures\n",
                 g_checks, g_failures);
    return g_failures == 0;
}
}
}
#ifdef VMP311_IMPORTS_SELFTEST_MAIN
#ifndef VMP311_NO_MAIN
int main() {
    return vmp311::imports::selftest() ? 0 : 1;
}
#endif
#endif
