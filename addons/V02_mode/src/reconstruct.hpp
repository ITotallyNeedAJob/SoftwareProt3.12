#ifndef V02_RECONSTRUCT_HPP
#define V02_RECONSTRUCT_HPP
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace v02 {
struct PeInfo {
std::size_t pe_off;
std::uint16_t section_count;
std::size_t opt_size;
std::size_t section_off;
std::size_t header_end;
std::uint16_t magic;
};
struct Status {
int exit_code;
int mode;
bool transformed;
std::string state;
std::string executed;
std::string unavailable;
std::string diagnostic;
};
bool parse_pe(const std::vector<std::uint8_t>& image, PeInfo* info, std::string* err);
bool append_section(std::vector<std::uint8_t>& image, std::string* err);
Status execute(int mode, std::vector<std::uint8_t>& image, const std::string& out_path, bool emit_output, std::string* err);
bool write_status(const std::string& path, const Status& status);
}
#endif
