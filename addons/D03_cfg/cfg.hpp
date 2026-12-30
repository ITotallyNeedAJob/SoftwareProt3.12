#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace d03 {
enum class CtrlKind : std::uint8_t { None = 0u, Jmp = 1u, Exit = 2u };
struct Fetch {
std::uint32_t bc_rva{0u};
std::uint8_t length{0u};
std::uint8_t opcode{0u};
std::uint32_t handler_rva{0u};
std::string section;
};
struct ControlId {
std::uint8_t opcode{0u};
std::uint32_t handler_rva{0u};
CtrlKind kind{CtrlKind::None};
};
struct Block {
std::uint32_t head{0u};
std::size_t count{0u};
std::uint8_t end_opcode{0u};
CtrlKind end_kind{CtrlKind::None};
std::vector<std::uint32_t> successors;
};
struct Edge {
std::uint32_t from{0u};
std::uint32_t to{0u};
const char* kind{""};
};
struct BackEdge {
std::uint32_t from{0u};
std::uint32_t to{0u};
};
struct Cfg {
std::string source;
std::uint32_t entry{0u};
std::size_t fetch_count{0u};
std::size_t block_count{0u};
std::size_t edge_count{0u};
std::size_t loop_count{0u};
std::size_t unresolved_branches{0u};
std::size_t visited{0u};
bool capped{false};
std::vector<Block> blocks;
std::vector<Edge> edges;
std::vector<BackEdge> back_edges;
};
bool read_file(const std::string& path, std::string& data, std::string* error);
bool parse_hex_u32(const std::string& text, std::uint32_t& value);
bool load_fetches(const std::string& path, std::vector<Fetch>& out, std::string* error);
bool load_controls(const std::string& path, std::vector<ControlId>& out, std::string* error);
bool check_table(const std::string& path, const std::vector<ControlId>& controls, std::string* error);
bool build_cfg(const std::vector<Fetch>& fetches, const std::vector<ControlId>& controls, std::size_t max_blocks, Cfg& out, std::string* error);
std::string cfg_to_json(const Cfg& cfg);
std::string cfg_to_text(const Cfg& cfg);
}
