#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp312 {
namespace section_rng {
constexpr std::uint8_t  kCharLo  = 0x21;
constexpr std::uint8_t  kCharHi  = 0x7e;
constexpr std::uint8_t  kScriptLo = 0x21;
constexpr std::uint8_t  kScriptHi = 0x7a;
constexpr std::size_t   kDot3Chars = 3;
constexpr std::size_t   kRaw8Chars = 8;
constexpr std::uint32_t kLcgMul = 0x343fdu;
constexpr std::uint32_t kLcgAdd = 0x269ec3u;
struct MsvcLcg {
    std::uint32_t state;
    constexpr explicit MsvcLcg(std::uint32_t seed = 0) noexcept
        : state(seed == 0u ? 1u : seed) {}
    std::uint16_t next15() noexcept;
    std::uint32_t next32() noexcept;
};
constexpr std::uint32_t seed_from_tick_count(std::uint32_t tick) noexcept {
    return tick;
}
std::string make_dot3(std::uint32_t tick);
std::string make_dot3_from(MsvcLcg& rng);
std::array<std::string, 3> make_vm_names(const std::array<std::uint32_t, 3>& seeds);
extern const char kAlnum62[];
std::string make_alphanum(std::uint32_t tick);
std::string make_script_name(std::uint32_t seed);
std::vector<std::uint32_t> recover_dot3_seeds(const std::string& name);
struct ObservedName {
    const char* artifact;
    const char* name;
    bool generated;
};
std::size_t observed_name_count() noexcept;
const ObservedName& observed_name(std::size_t i) noexcept;
}
}
