#include <string>
#include "section_rng.hpp"
#include <algorithm>
#include <cstring>
namespace vmp311 {
namespace section_rng {
const char kAlnum62[] =
    "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
namespace {
constexpr std::uint32_t mask32(std::uint64_t v) noexcept {
    return static_cast<std::uint32_t>(v & 0xffffffffull);
}
constexpr std::uint32_t inverse_mul(std::uint32_t a) noexcept {
    std::uint32_t x = 1u;
    for (int i = 0; i < 5; ++i) x = x * (2u - a * x);
    return x;
}
constexpr std::uint32_t kLcgMulInv = inverse_mul(kLcgMul);
}
std::uint16_t MsvcLcg::next15() noexcept {
    state = mask32(static_cast<std::uint64_t>(state) * kLcgMul + kLcgAdd);
    return static_cast<std::uint16_t>((state >> 16) & 0x7fffu);
}
std::uint32_t MsvcLcg::next32() noexcept {
    state = mask32(static_cast<std::uint64_t>(state) * kLcgMul + kLcgAdd);
    return state;
}
std::string make_dot3_from(MsvcLcg& rng) {
    std::string out;
    out.reserve(4);
    out.push_back('.');
    for (std::size_t i = 0; i < kDot3Chars; ++i) {
        const unsigned v = rng.next15() % 94u;
        out.push_back(static_cast<char>(kCharLo + v));
    }
    return out;
}
std::string make_dot3(std::uint32_t tick) {
    MsvcLcg rng(seed_from_tick_count(tick));
    return make_dot3_from(rng);
}
std::array<std::string, 3> make_vm_names(const std::array<std::uint32_t, 3>& seeds) {
    return {{ make_dot3(seeds[0]), make_dot3(seeds[1]), make_dot3(seeds[2]) }};
}
std::string make_alphanum(std::uint32_t tick) {
    MsvcLcg rng(seed_from_tick_count(tick));
    std::string out;
    out.reserve(4);
    out.push_back('.');
    for (std::size_t i = 0; i < kDot3Chars; ++i)
        out.push_back(kAlnum62[rng.next15() % 62u]);
    return out;
}
std::string make_script_name(std::uint32_t seed) {
    MsvcLcg rng(seed);
    std::string out;
    out.reserve(kRaw8Chars);
    for (std::size_t i = 0; i < kRaw8Chars; ++i) {
        const unsigned v = 1u + rng.next15() % 90u;
        out.push_back(static_cast<char>(32u + v));
    }
    return out;
}
std::vector<std::uint32_t> recover_dot3_seeds(const std::string& name) {
    std::vector<std::uint32_t> result;
    if (name.size() != 4 || name[0] != '.') return result;
    const int d[3] = {
        static_cast<unsigned char>(name[1]) - kCharLo,
        static_cast<unsigned char>(name[2]) - kCharLo,
        static_cast<unsigned char>(name[3]) - kCharLo,
    };
    for (int i = 0; i < 3; ++i)
        if (d[i] < 0 || d[i] >= 94) return result;
    for (int k = 0; d[0] + 94 * k <= 0x7fff; ++k) {
        const std::uint32_t r0 = static_cast<std::uint32_t>(d[0] + 94 * k);
        const std::uint32_t base = r0 << 16;
        for (std::uint32_t lo = 0; lo < 0x10000u; ++lo) {
            std::uint32_t s1 = base | lo;
            const std::uint32_t r1 = mask32(
                static_cast<std::uint64_t>(s1) * kLcgMul + kLcgAdd);
            if (((r1 >> 16) & 0x7fffu) % 94u != static_cast<std::uint32_t>(d[1]))
                continue;
            const std::uint32_t r2 = mask32(
                static_cast<std::uint64_t>(r1) * kLcgMul + kLcgAdd);
            if (((r2 >> 16) & 0x7fffu) % 94u != static_cast<std::uint32_t>(d[2]))
                continue;
            const std::uint32_t s0 = mask32((s1 - kLcgAdd) * kLcgMulInv);
            result.push_back(s0);
            result.push_back(s0 ^ 0x80000000u);
        }
    }
    return result;
}
namespace {
const ObservedName kObserved[] = {
    {"C2A10", ".wkK", true},  {"C2A10", ".Fj^", true},  {"C2A10", ".A\"O", true},
    {"C2A11", ".j\"-", true}, {"C2A11", ".#u_", true},  {"C2A11", ".!:2", true},
    {"C2A13", ".;6\"", true}, {"C2A13", ".$sh", true},  {"C2A13", ".hjo", true},
    {"C2A22", ".&Og", true},  {"C2A22", ".^1v", true},  {"C2A22", ".{1)", true},
    {"C2B01", ".vmp0", false},{"C2B01", ".vmp1", false},{"C2B01", ".vmp2", false},
    {"C2B07", ".\"t\"", true},{"C2B07", ".kE'", true},  {"C2B07", ".BH^", true},
    {"C2B08", ".$5Z", true},  {"C2B08", ".cOn", true},  {"C2B08", ".H~)", true},
    {"C2B09", ".aJ6", true},  {"C2B09", ".?(<", true},  {"C2B09", ".rXS", true},
    {"C2B09", ".-%K", true},  {"C2B09", ".F*4", true},
    {"C2B11", "pLrF_njD", true},{"C2B11", "t3VW<lJ7", true},
    {"C2B11", "us>c9s\"$", true},{"C2B11", "]\\/NT-]K", true},
    {"C2B11", "@fqF`FC^", true},{"C2B11", "hz4wn[':", true},
    {"C2B12", "./Q*", true},  {"C2B12", ".+g%", true},  {"C2B12", ".C4w", true},
    {"C2B13", ".pOW", true},  {"C2B13", ".!@?", true},  {"C2B13", ".`YJ", true},
    {"C2B14", ".GN8", true},  {"C2B14", ".WM}", true},  {"C2B14", "._e,", true},
    {"C2B15", ".sdU", true},  {"C2B15", ".cYZ", true},  {"C2B15", ".k[.", true},
    {"C2B16", ".V5C", true},  {"C2B16", ".T$g", true},  {"C2B16", ".JG*", true},
};
}
std::size_t observed_name_count() noexcept {
    return sizeof(kObserved) / sizeof(kObserved[0]);
}
const ObservedName& observed_name(std::size_t i) noexcept {
    static const ObservedName kFallback = {"", "", false};
    return i < observed_name_count() ? kObserved[i] : kFallback;
}
}
}
