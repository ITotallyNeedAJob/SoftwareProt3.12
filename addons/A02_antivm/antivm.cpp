#include "antivm.hpp"
#include <cstring>
namespace a02 {
namespace {
constexpr std::uint32_t kEntryRva = 0x053D8BF4u;
constexpr std::uint32_t kEntryLength = 64u;
constexpr std::uint32_t kDispatchRva = 0x044B7A77u;
constexpr std::uint32_t kDispatchLength = 24u;
constexpr const char* kEvidence = "A04-V04|R012-NEG|IMG-BYTES|LIVE-DIS|PINA23|ANTIDBG-V04";
}
const std::vector<Site>& sites() {
    static const std::vector<Site> table = {
        {"A02-RP01", "cpuid", 0x000C5F6Du, {{0x0f, 0xa2, 0xfe, 0xff, 0x8b, 0xc8, 0xe8, 0x28, 0x0c, 0xfe, 0xff, 0x84, 0xc0, 0x74, 0x07, 0xc6}}, 16u, kEvidence, Verdict::EXPLICITLY_UNATTRIBUTED},
        {"A02-RP02", "cpuid", 0x00260F61u, {{0x0f, 0xa2, 0x00, 0x8b, 0xbe, 0xc4, 0x00, 0x00, 0x00, 0x39, 0x6e, 0x24, 0x7e, 0x3b, 0x53, 0x83}}, 16u, kEvidence, Verdict::EXPLICITLY_UNATTRIBUTED},
        {"A02-RP03", "cpuid", 0x0031FC68u, {{0x0f, 0xa2, 0x56, 0x8d, 0x74, 0x24, 0x1c, 0x89, 0x06, 0xb8, 0x01, 0x00, 0x00, 0x00, 0x89, 0x5e}}, 16u, kEvidence, Verdict::EXPLICITLY_UNATTRIBUTED},
        {"A02-RP04", "sidt", 0x00938C32u, {{0x0f, 0x01, 0x1d, 0x8c, 0x0f, 0x01, 0x00, 0x01, 0x02, 0x03, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}}, 16u, kEvidence, Verdict::EXPLICITLY_UNATTRIBUTED},
        {"A02-RP05", "sidt", 0x0093FCBAu, {{0x0f, 0x01, 0x1d, 0xe7, 0x0f, 0x01, 0x4e, 0xe7, 0x0f, 0x01, 0x57, 0xe7, 0x0f, 0x01, 0x63, 0xe7}}, 16u, kEvidence, Verdict::EXPLICITLY_UNATTRIBUTED},
        {"A02-RP06", "rdtsc", 0x00088F3Du, {{0x0f, 0x31, 0x38, 0x00, 0x89, 0x45, 0xc0, 0xeb, 0x07, 0xc7, 0x45, 0xc0, 0x00, 0x00, 0x00, 0x00}}, 16u, kEvidence, Verdict::EXPLICITLY_UNATTRIBUTED},
        {"A02-RP07", "rdtsc", 0x0015634Du, {{0x0f, 0x31, 0x01, 0x00, 0x84, 0xc0, 0x0f, 0x84, 0x23, 0x01, 0x00, 0x00, 0x8b, 0x43, 0x04, 0x89}}, 16u, kEvidence, Verdict::EXPLICITLY_UNATTRIBUTED},
        {"A02-RP08", "vmcall-shaped", 0x00931AC6u, {{0x0f, 0x01, 0xc1, 0x19, 0x0f, 0x01, 0xb5, 0x19, 0x0f, 0x01, 0x55, 0x8b, 0xec, 0x6a, 0xff, 0x68}}, 16u, kEvidence, Verdict::EXPLICITLY_UNATTRIBUTED},
        {"A02-RP09", "vmcall-shaped", 0x044F9DF6u, {{0x0f, 0x01, 0xc1, 0xea, 0xf1, 0xb8, 0x26, 0xb5, 0x08, 0x8d, 0x89, 0x8c, 0xd6, 0xe0, 0xfa, 0xfc}}, 16u, kEvidence, Verdict::EXPLICITLY_UNATTRIBUTED},
        {"A02-RP10", "rdtsc", 0x02FEA3D2u, {{0x0f, 0x31, 0x41, 0xbd, 0x8f, 0xe8, 0x1e, 0xfb, 0x41, 0x0f, 0xbe, 0xdd, 0x49, 0x8d, 0xac, 0x1d}}, 16u, kEvidence, Verdict::EXPLICITLY_UNATTRIBUTED}
    };
    return table;
}
std::size_t site_count() { return sites().size(); }
const char* verdict_text(Verdict v) {
    (void)v;
    return "EXPLICITLY_UNATTRIBUTED";
}
bool find_site(std::uint32_t rva, const Site** out) {
    for (const Site& s : sites()) {
        if (s.rva == rva) {
            if (out != nullptr) *out = &s;
            return true;
        }
    }
    return false;
}
bool bytes_match(const std::uint8_t* image, std::size_t image_size, const Site& s) {
    if (image == nullptr || s.length == 0u || s.length > s.bytes.size()) return false;
    const std::size_t r = static_cast<std::size_t>(s.rva);
    if (r > image_size || s.length > image_size - r) return false;
    return std::memcmp(image + r, s.bytes.data(), s.length) == 0;
}
std::size_t verify_all(const std::uint8_t* image, std::size_t image_size, std::vector<std::uint32_t>* bad) {
    std::size_t ok = 0u;
    for (const Site& s : sites()) {
        if (bytes_match(image, image_size, s)) {
            ++ok;
        } else if (bad != nullptr) {
            bad->push_back(s.rva);
        }
    }
    return ok;
}
bool contiguous_ids() {
    const std::vector<Site>& table = sites();
    for (std::size_t i = 0u; i < table.size(); ++i) {
        const char* id = table[i].id;
        if (id == nullptr || std::strlen(id) != 8u) return false;
        if (std::memcmp(id, "A02-RP", 6u) != 0) return false;
        if (id[6] < '0' || id[6] > '9' || id[7] < '0' || id[7] > '9') return false;
        const std::size_t number = static_cast<std::size_t>(id[6] - '0') * 10u + static_cast<std::size_t>(id[7] - '0');
        if (number != i + 1u) return false;
    }
    return true;
}
bool evidence_present(const Site& s) {
    if (s.id == nullptr || s.mnemonic == nullptr || s.evidence == nullptr) return false;
    if (s.id[0] == '\0' || s.mnemonic[0] == '\0' || s.evidence[0] == '\0') return false;
    return std::strstr(s.evidence, "A04-V04") != nullptr && std::strstr(s.evidence, "IMG-BYTES") != nullptr;
}
bool outside_excluded_windows(std::uint32_t rva) {
    if (rva >= kEntryRva && rva < kEntryRva + kEntryLength) return false;
    if (rva >= kDispatchRva && rva < kDispatchRva + kDispatchLength) return false;
    return true;
}
bool opcode_prefix_ok(const Site& s) {
    if (s.length < 3u) return false;
    const std::uint8_t* b = s.bytes.data();
    if (std::strcmp(s.mnemonic, "cpuid") == 0) return b[0] == 0x0fu && b[1] == 0xa2u;
    if (std::strcmp(s.mnemonic, "sidt") == 0) return b[0] == 0x0fu && b[1] == 0x01u && b[2] == 0x1du;
    if (std::strcmp(s.mnemonic, "rdtsc") == 0) return b[0] == 0x0fu && b[1] == 0x31u;
    if (std::strcmp(s.mnemonic, "vmcall-shaped") == 0) return b[0] == 0x0fu && b[1] == 0x01u && b[2] == 0xc1u;
    return false;
}
}
