#include "v312_walker.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <set>
#include <sstream>
#include <string>
#include <vector>
namespace v312 {
namespace {
std::string hex_width(std::uint32_t value, unsigned digits) {
std::ostringstream out;
out << std::hex << std::setfill('0') << std::setw(static_cast<int>(digits)) << value;
return out.str();
}
std::string hex8u(std::uint32_t value) {
return hex_width(value, 8u);
}
std::string hex2u(unsigned int value) {
return hex_width(value, 2u);
}
std::string base_mnemonic(std::uint8_t opcode, std::uint8_t length) {
const char* tag = x03_semantic_tag(opcode);
if (tag != nullptr) return tag;
if (length == 1u) return "VOP";
return "VOP_IMM" + std::to_string(static_cast<unsigned int>(length - 1u) * 8u);
}
bool in_table_band(const V312Table& table, std::uint32_t rva) noexcept {
return table.interp == 2 ? rva_in_vmp2(rva) : rva_in_vmp0(rva);
}
}
bool is_control_op(std::uint8_t opcode) noexcept {
return opcode == 0x33u || opcode == 0x37u || opcode == 0x69u ||
opcode == 0x77u || opcode == 0x90u || opcode == 0xf4u;
}
const char* x03_semantic_tag(std::uint8_t opcode) noexcept {
switch (opcode) {
case 0x33u: return "VM_BRANCH_IND";
case 0x37u: return "VM_EXIT_OR_RETURN";
case 0x69u: return "VM_EXIT_OR_RETURN";
case 0x77u: return "VM_EXIT_OR_RETURN";
case 0x90u: return "VM_EXIT_OR_RETURN";
case 0xf4u: return "VM_CONTROL_IMM8";
case 0x25u: return "VLOAD32 [vsp]";
case 0x0du: return "VIDIV32";
case 0x5au: return "VIDIV32";
case 0x82u: return "VIDIV32";
case 0xb8u: return "VIDIV32";
default: return nullptr;
}
}
std::string x03_listing_line(const V312DecodedInsn& insn) {
std::ostringstream out;
out << hex8u(insn.bc_rva) << ": " << insn.mnemonic;
if (insn.length > 1u) {
const unsigned digits = static_cast<unsigned>(insn.length - 1u) * 2u;
const std::string arg = " 0x" + hex_width(insn.imm, digits);
out << std::left << std::setw(10) << arg << std::right;
}
out << "  [op=" << hex2u(insn.opcode) << " len=" << static_cast<unsigned>(insn.length)
<< " handler=" << hex8u(insn.handler_rva) << " "
<< (insn.flow.empty() ? "static" : insn.flow) << "]";
return out.str();
}
bool decode_insn(const MaterializedImage& image, const V312Table& table,
const V312LengthMap& lengths, std::uint32_t bc_rva,
V312DecodedInsn* out, std::string* error) {
if (out == nullptr) {
if (error != nullptr) *error = "null decode target";
return false;
}
if (!table.loaded) {
if (error != nullptr) *error = "no opcode table supplied";
return false;
}
if (!lengths.loaded()) {
if (error != nullptr) *error = "no 3.12 length map loaded";
return false;
}
if (static_cast<std::size_t>(bc_rva) >= image.bytes.size()) {
if (error != nullptr) *error = "bytecode RVA " + hex8u(bc_rva) + " outside image";
return false;
}
const std::uint8_t opcode = image.bytes[bc_rva];
if (!lengths.known(opcode)) {
if (error != nullptr) *error = "no recovered operand length for opcode " + hex2u(opcode) + " at bc RVA " + hex8u(bc_rva);
return false;
}
const std::uint8_t length = lengths.length(opcode);
if (length < 1u || length > 5u) {
if (error != nullptr) *error = "invalid decoded length";
return false;
}
if (static_cast<std::uint64_t>(bc_rva) + length > image.bytes.size()) {
if (error != nullptr) *error = "instruction crosses image boundary at bc RVA " + hex8u(bc_rva);
return false;
}
const std::uint32_t handler = table.handler_rva(opcode);
if (handler == 0u) {
if (error != nullptr) *error = "unresolved handler for opcode " + hex2u(opcode) + " (no handler is fabricated)";
return false;
}
V312DecodedInsn insn;
insn.bc_rva = bc_rva;
insn.opcode = opcode;
insn.length = length;
insn.operand_size = static_cast<std::uint8_t>(length - 1u);
std::ostringstream bytes;
bytes << std::hex << std::setfill('0');
for (std::uint8_t i = 0u; i < length; ++i) {
const std::uint8_t b = image.bytes[bc_rva + i];
bytes << std::setw(2) << static_cast<unsigned>(b);
if (i > 0u && i <= insn.operand_size) insn.operand[static_cast<std::size_t>(i - 1u)] = b;
}
insn.bytes_hex = bytes.str();
if (insn.operand_size == 1u || insn.operand_size == 2u || insn.operand_size == 4u) {
insn.has_imm = true;
std::uint32_t imm = 0u;
for (std::uint8_t i = 0u; i < insn.operand_size; ++i) {
imm |= static_cast<std::uint32_t>(insn.operand[i]) << (8u * i);
}
insn.imm = imm;
}
insn.handler_rva = handler;
insn.section = section_of_rva(bc_rva);
insn.mnemonic = base_mnemonic(opcode, length);
const char* tag = x03_semantic_tag(opcode);
insn.tag = tag != nullptr ? tag : "";
*out = std::move(insn);
return true;
}
bool walk_static(const MaterializedImage& image, const V312Table& table,
const V312LengthMap& lengths, std::uint32_t head_rva,
std::size_t max_insns, StaticWalkResult* out, std::string* error) {
if (out == nullptr) {
if (error != nullptr) *error = "null walk result";
return false;
}
*out = StaticWalkResult{};
if (!table.loaded) {
if (error != nullptr) *error = "no opcode table supplied";
return false;
}
if (!lengths.loaded()) {
if (error != nullptr) *error = "no 3.12 length map loaded";
return false;
}
if (max_insns == 0u) {
if (error != nullptr) *error = "max instructions must be positive";
return false;
}
out->head_rva = head_rva;
std::uint32_t rva = head_rva;
std::set<std::uint32_t> seen;
bool stopped = false;
for (std::size_t count = 0u; count < max_insns; ++count) {
if (!in_table_band(table, rva)) {
out->stop_reason = std::string(table.interp == 2 ? "left_vmp2_at_" : "left_vmp0_at_") + hex8u(rva);
stopped = true;
break;
}
if (seen.find(rva) != seen.end()) {
out->stop_reason = "loop_at_" + hex8u(rva);
stopped = true;
break;
}
V312DecodedInsn insn;
const std::uint8_t opcode = image.bytes[rva];
const bool length_ok = lengths.known(opcode) &&
static_cast<std::uint64_t>(rva) + lengths.length(opcode) <= image.bytes.size();
if (!length_ok) {
out->stop_reason = "decode_fail_at_" + hex8u(rva);
stopped = true;
break;
}
if (!decode_insn(image, table, lengths, rva, &insn, error)) {
out->stop_reason = "decode_fail_at_" + hex8u(rva);
stopped = true;
break;
}
out->insns.push_back(insn);
seen.insert(rva);
rva += insn.length;
if (is_control_op(insn.opcode)) {
out->stop_reason = "control_op_" + hex2u(insn.opcode) + "_at_" + hex8u(insn.bc_rva);
stopped = true;
break;
}
}
if (!stopped) out->stop_reason = "max_insns";
out->count = out->insns.size();
return true;
}
bool decode_trace(const MaterializedImage& image, const V312Table& table,
const V312LengthMap& lengths, const std::vector<TraceRecord>& sequence,
TraceResult* out, std::string* error) {
if (out == nullptr) {
if (error != nullptr) *error = "null trace result";
return false;
}
*out = TraceResult{};
if (!table.loaded) {
if (error != nullptr) *error = "no opcode table supplied";
return false;
}
if (!lengths.loaded()) {
if (error != nullptr) *error = "no 3.12 length map loaded";
return false;
}
if (sequence.empty()) {
if (error != nullptr) *error = "empty trace sequence";
return false;
}
out->insns.reserve(sequence.size());
for (std::size_t i = 0u; i < sequence.size(); ++i) {
const TraceRecord& rec = sequence[i];
V312DecodedInsn insn;
std::string decode_error;
if (!decode_insn(image, table, lengths, rec.rva, &insn, &decode_error)) {
++out->flow.decode_fail;
continue;
}
if (insn.opcode != rec.opcode) ++out->flow.opcode_mismatch;
if (i + 1u == sequence.size()) {
insn.flow = "last";
++out->flow.last_count;
} else {
const std::uint32_t next = sequence[i + 1u].rva;
if (next == insn.bc_rva + insn.length) {
insn.flow = "fallthrough";
++out->flow.fallthrough_count;
} else {
insn.flow = "branch";
++out->flow.branch_count;
}
}
out->insns.push_back(std::move(insn));
}
out->count = out->insns.size();
std::set<std::uint32_t> rvas;
std::set<std::uint32_t> handlers;
std::array<bool, 256u> opcodes{};
opcodes.fill(false);
for (const V312DecodedInsn& insn : out->insns) {
rvas.insert(insn.bc_rva);
handlers.insert(insn.handler_rva);
opcodes[insn.opcode] = true;
}
out->distinct_bytecode_rvas = rvas.size();
out->distinct_handlers = handlers.size();
std::size_t distinct_ops = 0u;
for (const bool present : opcodes) {
if (present) ++distinct_ops;
}
out->distinct_opcodes = distinct_ops;
return true;
}
bool read_trace_file(const std::string& path, std::vector<TraceRecord>* out,
std::string* error) {
if (out == nullptr) {
if (error != nullptr) *error = "null trace target";
return false;
}
out->clear();
std::ifstream in(path, std::ios::binary);
if (!in) {
if (error != nullptr) *error = "cannot open trace file: " + path;
return false;
}
in.seekg(0, std::ios::end);
const std::streamoff end = in.tellg();
if (end < 0) {
if (error != nullptr) *error = "cannot size trace file: " + path;
return false;
}
if (static_cast<std::uint64_t>(end) == 0u || static_cast<std::uint64_t>(end) % 5u != 0u) {
if (error != nullptr) *error = "trace file size must be a positive multiple of 5 bytes";
return false;
}
const std::uint64_t count = static_cast<std::uint64_t>(end) / 5u;
if (count > 2000000u) {
if (error != nullptr) *error = "trace file record count exceeds bound";
return false;
}
in.seekg(0, std::ios::beg);
std::vector<std::uint8_t> bytes(static_cast<std::size_t>(end), 0u);
in.read(reinterpret_cast<char*>(bytes.data()), end);
if (!in) {
if (error != nullptr) *error = "cannot read trace file: " + path;
return false;
}
out->reserve(static_cast<std::size_t>(count));
for (std::size_t i = 0u; i < bytes.size(); i += 5u) {
TraceRecord rec;
rec.rva = static_cast<std::uint32_t>(bytes[i]) |
(static_cast<std::uint32_t>(bytes[i + 1u]) << 8u) |
(static_cast<std::uint32_t>(bytes[i + 2u]) << 16u) |
(static_cast<std::uint32_t>(bytes[i + 3u]) << 24u);
rec.opcode = bytes[i + 4u];
out->push_back(rec);
}
return true;
}
}
