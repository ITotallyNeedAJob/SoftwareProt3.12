#ifndef A02_ANTIVM_HPP
#define A02_ANTIVM_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
namespace a02 {
enum class Verdict { EXPLICITLY_UNATTRIBUTED };
struct Site {
    const char* id;
    const char* mnemonic;
    std::uint32_t rva;
    std::array<std::uint8_t, 16u> bytes;
    std::size_t length;
    const char* evidence;
    Verdict verdict;
};
const std::vector<Site>& sites();
std::size_t site_count();
const char* verdict_text(Verdict v);
bool find_site(std::uint32_t rva, const Site** out);
bool bytes_match(const std::uint8_t* image, std::size_t image_size, const Site& s);
std::size_t verify_all(const std::uint8_t* image, std::size_t image_size, std::vector<std::uint32_t>* bad);
bool contiguous_ids();
bool evidence_present(const Site& s);
bool outside_excluded_windows(std::uint32_t rva);
bool opcode_prefix_ok(const Site& s);
}
#endif
