#pragma once
#include "parser_common.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp {
namespace peprotect {
struct Options {
    bool mutation = false;
    bool virtualize = false;
    bool pack = false;
    bool section_names = false;
    std::uint32_t seed = 0u;
};
struct StageReport {
    const char* id;
    const char* symbol;
    bool available;
    bool ran;
    std::string reason;
};
bool validate_pe(const vmpfile::View& view, std::string* err);
std::vector<std::uint8_t> mutate_to_fit(const std::vector<std::uint8_t>& body, std::uint32_t seed, std::size_t capacity);
bool protect_pe(std::vector<std::uint8_t>& image, const Options& options, std::vector<StageReport>& report, std::string* err);
bool protect_pe(std::vector<std::uint8_t>& image, std::string* stage, std::string* err);
}
}
