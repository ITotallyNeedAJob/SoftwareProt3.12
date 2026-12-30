#include <algorithm>
#include <cstring>
#include "pe_protect.hpp"
#include "protect_stages.hpp"
#include "mutation.hpp"
#include "pe_parser.hpp"
#include "section_rng.hpp"
namespace vmp {
namespace peprotect {
namespace {
struct StageDef {
    const char* id;
    const char* symbol;
    bool available;
};
const StageDef kStageDefs[] = {
    {"validate_pe", "vmp::peprotect::validate_pe", true},
    {"mutate_function", "vmp::mutation::mutate_function", true},
    {"section_names", "vmp311::section_rng::make_dot3", true},
    {"checksum", "vmpfile::PeParser::write_checksum", true},
    {"virtualize", "r008::compile_function", true},
    {"pack", "vmp311::packer::emit_payload", false}
};
constexpr std::size_t kStageDefCount = sizeof(kStageDefs) / sizeof(kStageDefs[0]);
bool fail(const char* text, std::string* err) {
    if (err != nullptr) *err = text;
    return false;
}
std::size_t section_table_offset(const vmpfile::View& view) {
    const std::uint32_t lfa = view.u32(0x3cu);
    const std::uint16_t opt = view.u16(static_cast<std::size_t>(lfa) + 20u);
    return static_cast<std::size_t>(lfa) + 24u + opt;
}
bool parse_image(vmpfile::PeParser& parser) {
    try {
        return parser.parse();
    } catch (...) {
        return false;
    }
}
bool apply_mutation(std::vector<std::uint8_t>& image, std::uint32_t seed) {
    vmpfile::PeParser parser(vmpfile::View(image.data(), image.size()));
    if (!parse_image(parser)) return false;
    const vmpfile::PeSection* target = nullptr;
    for (const vmpfile::PeSection& section : parser.sections()) {
        if ((section.characteristics & 0x20000000u) == 0u) continue;
        if (section.raw_size < 32u) continue;
        if (static_cast<std::uint64_t>(section.raw_offset) + section.raw_size > image.size()) continue;
        target = &section;
    }
    if (target == nullptr) return false;
    const std::vector<std::uint8_t> body(
        image.begin() + static_cast<std::ptrdiff_t>(target->raw_offset),
        image.begin() + static_cast<std::ptrdiff_t>(target->raw_offset + target->raw_size));
    const std::vector<std::uint8_t> mutated = mutate_to_fit(body, seed, target->raw_size);
    if (mutated.empty()) return false;
    std::copy(mutated.begin(), mutated.end(),
              image.begin() + static_cast<std::ptrdiff_t>(target->raw_offset));
    return true;
}
bool apply_section_names(std::vector<std::uint8_t>& image, std::uint32_t seed) {
    vmpfile::PeParser parser(vmpfile::View(image.data(), image.size()));
    if (!parse_image(parser)) return false;
    const std::uint16_t nsec = parser.number_of_sections();
    if (nsec == 0u) return false;
    const std::string name = vmp311::section_rng::make_dot3(seed);
    if (name.size() > 8u) return false;
    const vmpfile::View view(image.data(), image.size());
    const std::size_t off =
        section_table_offset(view) + 40u * (static_cast<std::size_t>(nsec) - 1u);
    if (off + 8u > image.size()) return false;
    std::memset(image.data() + off, 0, 8u);
    std::memcpy(image.data() + off, name.data(), name.size());
    return true;
}
bool apply_checksum(std::vector<std::uint8_t>& image) {
    vmpfile::PeParser parser(vmpfile::View(image.data(), image.size()));
    if (!parse_image(parser)) return false;
    parser.write_checksum(image);
    return true;
}
bool any_stage(const Options& options) {
    return options.mutation || options.virtualize || options.pack ||
           options.section_names;
}
}
std::vector<std::uint8_t> mutate_to_fit(const std::vector<std::uint8_t>& body,
                                        std::uint32_t seed, std::size_t capacity) {
    std::size_t take = body.size();
    std::vector<std::uint8_t> mutated;
    for (unsigned attempt = 0u; attempt < 8u; ++attempt) {
        const std::vector<std::uint8_t> input(body.begin(), body.begin() + static_cast<std::ptrdiff_t>(take));
        mutated = mutation::mutate_function(input, seed);
        if (mutated.size() <= capacity) break;
        const std::size_t excess = mutated.size() - capacity;
        if (excess >= take) return {};
        take -= excess;
    }
    return mutated.size() <= capacity ? mutated : std::vector<std::uint8_t>{};
}
bool validate_pe(const vmpfile::View& view, std::string* err) {
    if (view.size() < 64u) return fail("file smaller than DOS header", err);
    if (view.u16(0u) != 0x5a4du) return fail("missing MZ signature", err);
    const std::uint32_t lfa = view.u32(0x3cu);
    if (lfa < 0x40u) return fail("e_lfanew below DOS header", err);
    if (static_cast<std::uint64_t>(lfa) + 24u > view.size())
        return fail("PE header out of bounds", err);
    if (view.u32(lfa) != 0x00004550u) return fail("missing PE signature", err);
    const std::uint16_t nsec = view.u16(static_cast<std::size_t>(lfa) + 6u);
    if (nsec == 0u || nsec > 96u) return fail("section count out of range", err);
    const std::uint16_t opt = view.u16(static_cast<std::size_t>(lfa) + 20u);
    if (opt < 2u || static_cast<std::uint64_t>(opt) + 24u > view.size() - lfa)
        return fail("optional header out of bounds", err);
    const std::uint16_t magic = view.u16(static_cast<std::size_t>(lfa) + 24u);
    if (magic != 0x010bu && magic != 0x020bu)
        return fail("unknown optional header magic", err);
    const std::uint16_t need = (magic == 0x020bu) ? 112u : 96u;
    if (opt < need) return fail("optional header too short", err);
    const std::uint64_t sec_off =
        static_cast<std::uint64_t>(lfa) + 24u + opt;
    if (sec_off > view.size() ||
        40u * nsec > view.size() - static_cast<std::size_t>(sec_off))
        return fail("section table out of bounds", err);
    bool named = false;
    for (std::uint16_t i = 0u; i < nsec; ++i) {
        const std::size_t off = static_cast<std::size_t>(sec_off) + 40u * i;
        if (view.u8(off) != 0u) { named = true; break; }
    }
    if (!named) return fail("no named section", err);
    const std::uint64_t header_end =
        static_cast<std::uint64_t>(lfa) + 24u + opt + 40u * nsec;
    if (header_end > view.size())
        return fail("header end out of bounds", err);
    return true;
}
bool protect_pe(std::vector<std::uint8_t>& image, const Options& options,
                std::vector<StageReport>& report, std::string* err) {
    const vmpfile::View view(image.data(), image.size());
    if (!validate_pe(view, err)) {
        report.clear();
        return false;
    }
    report.clear();
    for (std::size_t i = 0u; i < kStageDefCount; ++i) {
        const StageDef& def = kStageDefs[i];
        report.push_back({def.id, def.symbol, false, false, std::string()});
    }
    report[0u].available = true;
    report[0u].ran = true;
    report[3u].available = true;
    report[1u].available = options.mutation;
    report[2u].available = options.section_names;
    if (options.mutation) report[1u].ran = apply_mutation(image, options.seed);
    if (options.section_names) report[2u].ran = apply_section_names(image, options.seed);
    if (options.virtualize) {
        std::string reason;
        if (apply_virtualize(image, options.seed, nullptr, &reason)) {
            report[4u].available = true;
            report[4u].ran = true;
        } else {
            report[4u].reason = reason;
        }
    }
    if (options.pack) {
        std::string reason;
        if (apply_pack(image, options.seed, nullptr, &reason)) {
            report[5u].available = true;
            report[5u].ran = true;
        } else {
            report[5u].reason = reason;
        }
    }
    const bool changed = report[1u].ran || report[2u].ran ||
                         report[4u].ran || report[5u].ran;
    if (changed) report[3u].ran = apply_checksum(image);
    if (changed && !report[3u].ran) {
        if (err != nullptr) *err = "checksum stage failed";
        return false;
    }
    return true;
}
bool protect_pe(std::vector<std::uint8_t>& image, std::string* stage,
                std::string* err) {
    Options options;
    std::vector<StageReport> report;
    if (!protect_pe(image, options, report, err)) return false;
    if (stage != nullptr) {
        *stage = any_stage(options)
                     ? "protection pipeline complete"
                     : "no protection transformation available in this reconstruction";
    }
    return true;
}
}
}
