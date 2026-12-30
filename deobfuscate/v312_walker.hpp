#pragma once
#include "v312_lengths.hpp"
#include "v312_tables.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace v312 {
struct V312DecodedInsn {
std::uint32_t bc_rva = 0u;
std::uint8_t opcode = 0u;
std::uint8_t length = 0u;
std::uint8_t operand_size = 0u;
std::array<std::uint8_t, 4u> operand{};
std::uint32_t imm = 0u;
bool has_imm = false;
std::uint32_t handler_rva = 0u;
std::string section;
std::string bytes_hex;
std::string flow;
std::string mnemonic;
std::string tag;
};
struct StaticWalkResult {
std::uint32_t head_rva = 0u;
std::size_t count = 0u;
std::string stop_reason;
std::vector<V312DecodedInsn> insns;
};
struct TraceRecord {
std::uint32_t rva = 0u;
std::uint8_t opcode = 0u;
};
struct TraceFlowStats {
std::size_t fallthrough_count = 0u;
std::size_t branch_count = 0u;
std::size_t last_count = 0u;
std::size_t decode_fail = 0u;
std::size_t opcode_mismatch = 0u;
};
struct TraceResult {
std::size_t count = 0u;
std::size_t distinct_bytecode_rvas = 0u;
std::size_t distinct_opcodes = 0u;
std::size_t distinct_handlers = 0u;
TraceFlowStats flow{};
std::vector<V312DecodedInsn> insns;
};
bool is_control_op(std::uint8_t opcode) noexcept;
const char* x03_semantic_tag(std::uint8_t opcode) noexcept;
std::string x03_listing_line(const V312DecodedInsn& insn);
bool decode_insn(const MaterializedImage& image, const V312Table& table,
const V312LengthMap& lengths, std::uint32_t bc_rva,
V312DecodedInsn* out, std::string* error);
bool walk_static(const MaterializedImage& image, const V312Table& table,
const V312LengthMap& lengths, std::uint32_t head_rva,
std::size_t max_insns, StaticWalkResult* out, std::string* error);
bool decode_trace(const MaterializedImage& image, const V312Table& table,
const V312LengthMap& lengths, const std::vector<TraceRecord>& sequence,
TraceResult* out, std::string* error);
bool read_trace_file(const std::string& path, std::vector<TraceRecord>* out,
std::string* error);
}
