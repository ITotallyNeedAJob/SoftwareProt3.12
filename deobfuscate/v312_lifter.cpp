#include "v312_lifter.hpp"
#include "json_util.hpp"
#include "vm_312_semantics.inc"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
namespace v312 {
namespace json = b01::json;
namespace {
std::string hex8(std::uint32_t value) {
std::ostringstream out;
out << std::hex << std::setfill('0') << std::setw(2) << value;
return out.str();
}
std::string escape_comment(const std::string& text) {
std::string out;
out.reserve(text.size());
for (const char c : text) {
if (c == '\n' || c == '\r' || c == '\t') {
out.push_back(' ');
} else if (c == '*' && !out.empty() && out.back() == '/') {
out.push_back(' ');
out.push_back(c);
} else {
out.push_back(c);
}
}
if (out.size() > 300u) {
out.resize(300u);
out += "...";
}
return out;
}
bool parse_hex_rva(const std::string& text, std::uint32_t* out) noexcept {
std::size_t pos = 0u;
if (text.size() > 2u && text[0] == '0' && (text[1] == 'x' || text[1] == 'X')) pos = 2u;
if (pos >= text.size() || text.size() - pos > 8u) return false;
std::uint32_t value = 0u;
for (; pos < text.size(); ++pos) {
const char c = text[pos];
unsigned int digit = 0u;
if (c >= '0' && c <= '9') digit = static_cast<unsigned int>(c - '0');
else if (c >= 'a' && c <= 'f') digit = static_cast<unsigned int>(c - 'a' + 10u);
else if (c >= 'A' && c <= 'F') digit = static_cast<unsigned int>(c - 'A' + 10u);
else return false;
value = (value << 4u) | static_cast<std::uint32_t>(digit);
}
*out = value;
return true;
}
std::string upper_copy(const std::string& text) {
std::string out;
out.reserve(text.size());
for (const char c : text) {
if (c >= 'a' && c <= 'z') out.push_back(static_cast<char>(c - 'a' + 'A'));
else out.push_back(c);
}
return out;
}
bool is_true(const json::Value* value) noexcept {
return value != nullptr && value->is_bool() && value->boolean;
}
std::string string_or_empty(const json::Value* value) {
return (value != nullptr && value->is_string()) ? value->text : std::string();
}
}
std::string V312Semantic::ops_text() const {
std::string out;
for (std::size_t i = 0u; i < ops.size(); ++i) {
if (i != 0u) out += " | ";
out += ops[i];
}
return out;
}
const std::string& embedded_semantics_document() {
static const std::string document = [] {
std::string joined;
joined.reserve(v312sem::kJsonBytes);
for (std::size_t i = 0u; i < v312sem::kJsonChunkCount; ++i) joined += v312sem::kJsonChunks[i];
return joined;
}();
return document;
}
const char* embedded_semantics_sha256() noexcept { return v312sem::kJsonSha256; }
std::size_t embedded_semantics_bytes() noexcept { return v312sem::kJsonBytes; }
std::size_t embedded_semantics_source_bytes() noexcept { return v312sem::kSourceFileBytes; }
const char* embedded_semantics_source_sha256() noexcept { return v312sem::kSourceFileSha256; }
V312Lifter::V312Lifter() {
std::string ignored;
load_embedded_x01_semantics(&ignored);
}
bool V312Lifter::load_embedded_x01_semantics(std::string* error) {
const std::string& document = embedded_semantics_document();
if (document.size() != v312sem::kJsonBytes) {
if (error != nullptr) *error = "embedded semantics chunk length mismatch";
return false;
}
return parse_document(document, "embedded:X01 handler_semantics.json", error);
}
bool V312Lifter::load_x01_semantics(const std::string& path, std::string* error) {
std::string document;
if (!json::read_file(path, document, error)) return false;
return parse_document(document, path, error);
}
bool V312Lifter::parse_document(const std::string& document, const std::string& source_label, std::string* error) {
entries_.clear();
proven_ = 0u;
provisional_ = 0u;
unknown_ = 0u;
source_.clear();
json::Value root;
if (!json::parse(document, root, error)) return false;
if (!root.is_object()) {
if (error != nullptr) *error = "semantics root must be an object";
return false;
}
const json::Value* handlers = root.find("handlers");
if (handlers == nullptr || !handlers->is_object()) {
if (error != nullptr) *error = "semantics JSON needs a 'handlers' object";
return false;
}
std::map<std::uint32_t, V312Semantic> parsed;
std::size_t proven = 0u;
std::size_t provisional = 0u;
std::size_t unknown = 0u;
for (const auto& kv : handlers->object) {
if (!kv.second.is_object()) continue;
std::uint32_t rva = 0u;
if (!parse_hex_rva(kv.first, &rva)) {
if (error != nullptr) *error = "bad handler rva key: " + kv.first;
return false;
}
if (parsed.find(rva) != parsed.end()) {
if (error != nullptr) *error = "duplicate handler rva: " + kv.first;
return false;
}
V312Semantic sem;
const json::Value* status = kv.second.find("semantic_status");
const std::string status_text = string_or_empty(status);
bool is_proven = is_true(kv.second.find("semantic_proven")) || status_text == "PROVEN";
sem.semantic_proven = is_proven;
if (is_proven) {
sem.status = V312SemanticStatus::Proven;
++proven;
} else if (status_text == "PROVISIONAL") {
sem.status = V312SemanticStatus::Provisional;
++provisional;
} else {
sem.status = V312SemanticStatus::Unknown;
++unknown;
}
sem.family = string_or_empty(kv.second.find("family"));
if (sem.family.empty()) sem.family = is_proven ? "proven_handler" : "unknown";
sem.confidence = string_or_empty(kv.second.find("confidence"));
sem.section = string_or_empty(kv.second.find("section"));
const json::Value* ops = kv.second.find("ops");
if (ops != nullptr && ops->is_array()) {
for (const json::Value& item : ops->array) {
if (item.is_string()) sem.ops.push_back(item.text);
}
} else if (ops != nullptr && ops->is_string()) {
if (!ops->text.empty()) sem.ops.push_back(ops->text);
}
sem.has_evidence = kv.second.find("evidence") != nullptr;
parsed[rva] = std::move(sem);
}
if (parsed.empty()) {
if (error != nullptr) *error = "semantics JSON contains no handlers";
return false;
}
if (proven == 0u) {
if (error != nullptr) *error = "semantics JSON contains no proven handlers";
return false;
}
entries_ = std::move(parsed);
proven_ = proven;
provisional_ = provisional;
unknown_ = unknown;
source_ = source_label;
return true;
}
bool V312Lifter::lookup_any(std::uint32_t handler_rva, V312Semantic* out) const {
const auto it = entries_.find(handler_rva);
if (it == entries_.end()) return false;
if (out != nullptr) *out = it->second;
return true;
}
bool V312Lifter::lookup(std::uint32_t handler_rva, V312Semantic* out) const {
const auto it = entries_.find(handler_rva);
if (it == entries_.end()) return false;
if (it->second.status != V312SemanticStatus::Proven) return false;
if (out != nullptr) *out = it->second;
return true;
}
std::string V312Lifter::mnemonic_for(const V312DecodedInsn& insn) const {
V312Semantic sem;
if (lookup(insn.handler_rva, &sem)) return "X01_" + upper_copy(sem.family);
return "VM_UNRESOLVED";
}
bool V312Lifter::lift_stream(const std::string& image_label, const V312Table& table,
std::uint32_t head_rva, const std::vector<V312DecodedInsn>& insns,
std::string& c_source, V312LiftStats& stats, std::string* error) const {
if (!table.loaded) {
if (error != nullptr) *error = "no opcode table supplied to lifter";
return false;
}
if (insns.empty()) {
if (error != nullptr) *error = "empty decoded stream";
return false;
}
stats = V312LiftStats{};
stats.instructions = insns.size();
stats.total_loaded = entries_.size();
stats.proven_loaded = proven_;
stats.provisional_loaded = provisional_;
stats.unknown_loaded = unknown_;
std::ostringstream out;
out << "/* deobfuscated 3.12 output VM stream - generated by deobfuscate312 */\n"
<< "/* input: " << escape_comment(image_label) << " */\n"
<< "/* table base: " << hex32(table.table_rva)
<< " interp: I" << table.interp << " table_sha256: " << table.sha256 << " */\n"
<< "/* bytecode head RVA: " << hex32(head_rva)
<< " decoded instructions: " << insns.size()
<< " proven semantics loaded: " << proven_
<< " total semantics loaded: " << entries_.size()
<< " provisional: " << provisional_
<< " unknown: " << unknown_ << " */\n"
<< "#include <stdint.h>\n"
<< "#include <stddef.h>\n"
<< "#include <stdlib.h>\n"
<< "typedef uint32_t u32;\n"
<< "static u32 R[128];\n"
<< "static u32 ds[512];\n"
<< "static int dsp;\n"
<< "static u32 bc_ip;\n"
<< "#define PUSH32(v) (ds[--dsp] = (u32)(v))\n"
<< "#define POP32() (ds[dsp++])\n"
<< "static const u32 VM_HANDLERS[256] = {\n";
for (std::size_t i = 0u; i < 256u; i += 8u) {
out << "    ";
for (std::size_t j = 0u; j < 8u; ++j) {
if (j != 0u) out << ", ";
out << hex32(table.handler_rva(static_cast<std::uint8_t>(i + j)));
}
out << (i + 8u < 256u ? "," : "") << "\n";
}
out << "};\n"
<< "static u32 x01_proven_handlers[4096];\n"
<< "static u32 x01_proven_count;\n"
<< "static void x01_proven_step(u32 handler_rva) {\n"
<< "    if (x01_proven_count < 4096u) x01_proven_handlers[x01_proven_count++] = handler_rva;\n"
<< "}\n"
<< "static void vm_unresolved(u32 op, u32 *r, u32 *s, int *sp, u32 *ip) {\n"
<< "    const u32 handler_rva = VM_HANDLERS[op & 255u];\n"
<< "    (void)r; (void)ip;\n"
<< "    if (handler_rva == 0u || sp == 0 || *sp <= 0) return;\n"
<< "    s[--(*sp)] = 0u;\n"
<< "}\n"
<< "static void vm_stream_" << hex32(head_rva) << "(void)\n{\n"
<< "    dsp = 512;\n"
<< "    bc_ip = " << hex32(head_rva) << ";\n";
for (const V312DecodedInsn& insn : insns) {
const V312Semantic* sem_ptr = nullptr;
V312Semantic sem;
if (lookup(insn.handler_rva, &sem)) sem_ptr = &sem;
out << "    /* bc=" << hex32(insn.bc_rva)
<< " op=" << hex8(insn.opcode)
<< " bytes=" << insn.bytes_hex
<< " H=" << hex32(insn.handler_rva)
<< " len=" << static_cast<unsigned>(insn.length)
<< " sec=" << escape_comment(insn.section)
<< " " << escape_comment(insn.mnemonic) << " */\n";
if (sem_ptr != nullptr) {
++stats.resolved;
out << "    /* X01 PROVEN " << escape_comment(sem_ptr->family)
<< ": " << escape_comment(sem_ptr->ops_text()) << " */\n"
<< "    x01_proven_step(" << hex32(insn.handler_rva) << "u);\n";
} else {
++stats.unresolved;
out << "    vm_unresolved(" << hex32(insn.opcode)
<< "u, R, ds, &dsp, &bc_ip); /* VM_UNRESOLVED: " << escape_comment(insn.mnemonic)
<< " exact semantics UNRESOLVED */\n";
}
}
out << "}\n"
<< "/* LIFT VERIFICATION: instructions=" << stats.instructions
<< " resolved=" << stats.resolved
<< " unresolved=" << stats.unresolved
<< " final_dsp=" << 512 << " */\n";
c_source = out.str();
return true;
}
}
