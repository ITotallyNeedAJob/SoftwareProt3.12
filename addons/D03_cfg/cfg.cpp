#include "cfg.hpp"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <queue>
#include <set>
#include <tuple>
#include <utility>
namespace d03 {
namespace {
struct JValue {
enum class Kind : std::uint8_t { Null, Bool, Number, String, Array, Object };
Kind kind{Kind::Null};
bool boolean{false};
double number{0.0};
unsigned long long integer{0ULL};
std::string text;
std::vector<JValue> array;
std::vector<std::pair<std::string, JValue>> object;
const JValue* find(const std::string& key) const noexcept {
for (const auto& item : object) if (item.first == key) return &item.second;
return nullptr;
}
};
class JParser {
public:
JParser(const std::string& document, std::string* error) : doc_(document), err_(error) {}
bool parse(JValue& out) {
ws();
if (!value(out)) return false;
ws();
if (pos_ != doc_.size()) return fail("trailing JSON content");
return true;
}
private:
const std::string& doc_;
std::size_t pos_{0u};
std::string* err_;
bool fail(const char* message) {
if (err_ != nullptr) *err_ = message;
return false;
}
void ws() noexcept {
while (pos_ < doc_.size()) {
const char c = doc_[pos_];
if (c == ' ' || c == '\n' || c == '\r' || c == '\t') ++pos_;
else break;
}
}
bool literal(const char* token) noexcept {
const std::size_t n = std::strlen(token);
if (doc_.size() - pos_ < n) return false;
if (doc_.compare(pos_, n, token) != 0) return false;
pos_ += n;
return true;
}
static int hex_digit(char c) noexcept {
if (c >= '0' && c <= '9') return c - '0';
if (c >= 'a' && c <= 'f') return c - 'a' + 10;
if (c >= 'A' && c <= 'F') return c - 'A' + 10;
return -1;
}
bool string(std::string& out) {
if (pos_ >= doc_.size() || doc_[pos_] != '"') return fail("expected JSON string");
++pos_;
out.clear();
while (pos_ < doc_.size()) {
const unsigned char c = static_cast<unsigned char>(doc_[pos_++]);
if (c == '"') return true;
if (c != '\\') {
out.push_back(static_cast<char>(c));
continue;
}
if (pos_ >= doc_.size()) return fail("truncated JSON escape");
const char e = doc_[pos_++];
switch (e) {
case '"': out.push_back('"'); break;
case '\\': out.push_back('\\'); break;
case '/': out.push_back('/'); break;
case 'b': out.push_back('\b'); break;
case 'f': out.push_back('\f'); break;
case 'n': out.push_back('\n'); break;
case 'r': out.push_back('\r'); break;
case 't': out.push_back('\t'); break;
case 'u': {
if (doc_.size() - pos_ < 4u) return fail("truncated unicode escape");
unsigned int cp = 0u;
for (int i = 0; i < 4; ++i) {
const int d = hex_digit(doc_[pos_ + static_cast<std::size_t>(i)]);
if (d < 0) return fail("bad unicode escape");
cp = cp * 16u + static_cast<unsigned int>(d);
}
pos_ += 4u;
if (cp < 0x80u) out.push_back(static_cast<char>(cp));
else if (cp < 0x800u) {
out.push_back(static_cast<char>(0xC0u | (cp >> 6u)));
out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
} else {
out.push_back(static_cast<char>(0xE0u | (cp >> 12u)));
out.push_back(static_cast<char>(0x80u | ((cp >> 6u) & 0x3Fu)));
out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
}
break;
}
default: return fail("bad JSON escape");
}
}
return fail("unterminated JSON string");
}
bool number(JValue& out) {
const std::size_t start = pos_;
while (pos_ < doc_.size()) {
const char c = doc_[pos_];
if ((c >= '0' && c <= '9') || c == '-' || c == '+' || c == '.' || c == 'e' || c == 'E') ++pos_;
else break;
}
if (pos_ == start) return fail("expected JSON number");
const std::string token = doc_.substr(start, pos_ - start);
if (token.find_first_of(".eE") != std::string::npos) {
out.kind = JValue::Kind::Number;
out.number = std::strtod(token.c_str(), nullptr);
out.integer = static_cast<unsigned long long>(out.number);
return true;
}
out.kind = JValue::Kind::Number;
out.integer = std::strtoull(token.c_str(), nullptr, 10);
out.number = static_cast<double>(out.integer);
return true;
}
bool value(JValue& out) {
ws();
if (pos_ >= doc_.size()) return fail("unexpected end of JSON");
const char c = doc_[pos_];
if (c == '{') {
++pos_;
out = JValue{};
out.kind = JValue::Kind::Object;
ws();
if (pos_ < doc_.size() && doc_[pos_] == '}') { ++pos_; return true; }
while (true) {
ws();
std::string key;
if (!string(key)) return false;
ws();
if (pos_ >= doc_.size() || doc_[pos_] != ':') return fail("expected colon");
++pos_;
JValue item;
if (!value(item)) return false;
out.object.emplace_back(std::move(key), std::move(item));
ws();
if (pos_ >= doc_.size()) return fail("unterminated JSON object");
if (doc_[pos_] == '}') { ++pos_; return true; }
if (doc_[pos_] != ',') return fail("expected comma in JSON object");
++pos_;
}
}
if (c == '[') {
++pos_;
out = JValue{};
out.kind = JValue::Kind::Array;
ws();
if (pos_ < doc_.size() && doc_[pos_] == ']') { ++pos_; return true; }
while (true) {
JValue item;
if (!value(item)) return false;
out.array.push_back(std::move(item));
ws();
if (pos_ >= doc_.size()) return fail("unterminated JSON array");
if (doc_[pos_] == ']') { ++pos_; return true; }
if (doc_[pos_] != ',') return fail("expected comma in JSON array");
++pos_;
}
}
if (c == '"') {
out = JValue{};
out.kind = JValue::Kind::String;
return string(out.text);
}
if (c == 't') {
if (!literal("true")) return fail("bad JSON literal");
out = JValue{};
out.kind = JValue::Kind::Bool;
out.boolean = true;
return true;
}
if (c == 'f') {
if (!literal("false")) return fail("bad JSON literal");
out = JValue{};
out.kind = JValue::Kind::Bool;
out.boolean = false;
return true;
}
if (c == 'n') {
if (!literal("null")) return fail("bad JSON literal");
out = JValue{};
out.kind = JValue::Kind::Null;
return true;
}
return number(out);
}
};
bool parse_document(const std::string& document, JValue& out, std::string* error) {
if (document.size() > 67108864u) {
if (error != nullptr) *error = "JSON document too large";
return false;
}
JParser parser(document, error);
return parser.parse(out);
}
bool u32_of(const JValue* value, std::uint32_t& out) {
if (value == nullptr || value->kind != JValue::Kind::Number) return false;
if (value->integer > 0xffffffffULL) return false;
out = static_cast<std::uint32_t>(value->integer);
return true;
}
std::string hex32(std::uint32_t value) {
char buffer[16];
std::snprintf(buffer, sizeof(buffer), "0x%08x", value);
return std::string(buffer);
}
std::string quote(const std::string& text) {
std::string out = "\"";
for (const char c : text) {
switch (c) {
case '\\': out += "\\\\"; break;
case '"': out += "\\\""; break;
case '\n': out += "\\n"; break;
case '\r': out += "\\r"; break;
case '\t': out += "\\t"; break;
default:
if (static_cast<unsigned char>(c) < 0x20u) {
char buffer[8];
std::snprintf(buffer, sizeof(buffer), "\\u%04x", static_cast<unsigned int>(static_cast<unsigned char>(c)));
out += buffer;
} else out.push_back(c);
}
}
out.push_back('"');
return out;
}
enum class Reason : std::uint8_t { Entry = 0u, Jmp = 1u, Exit = 2u, Discontinuity = 3u };
struct Slice {
std::uint32_t head{0u};
Reason reason{Reason::Entry};
std::size_t begin{0u};
std::size_t end{0u};
};
CtrlKind kind_of(const Fetch& fetch, const std::map<std::uint32_t, CtrlKind>& by_handler) noexcept {
const auto it = by_handler.find(fetch.handler_rva);
return it == by_handler.end() ? CtrlKind::None : it->second;
}
bool is_declared_control(const Fetch& fetch, const std::map<std::uint8_t, CtrlKind>& by_opcode) noexcept {
const auto it = by_opcode.find(fetch.opcode);
return it != by_opcode.end() && it->second != CtrlKind::None;
}
}
bool read_file(const std::string& path, std::string& data, std::string* error) {
std::ifstream stream(path, std::ios::binary);
if (!stream) {
if (error != nullptr) *error = "cannot open " + path;
return false;
}
stream.seekg(0, std::ios::end);
const std::streamoff size = stream.tellg();
if (size < 0 || size > 67108864) {
if (error != nullptr) *error = "bad file size for " + path;
return false;
}
stream.seekg(0, std::ios::beg);
data.resize(static_cast<std::size_t>(size));
if (size > 0 && !stream.read(&data[0], size)) {
if (error != nullptr) *error = "short read for " + path;
return false;
}
return true;
}
bool parse_hex_u32(const std::string& text, std::uint32_t& value) {
std::size_t pos = 0u;
if (text.size() > 2u && text[0] == '0' && (text[1] == 'x' || text[1] == 'X')) pos = 2u;
if (pos >= text.size() || text.size() - pos > 8u) return false;
unsigned long long result = 0ULL;
for (; pos < text.size(); ++pos) {
const char c = text[pos];
int digit = 0;
if (c >= '0' && c <= '9') digit = c - '0';
else if (c >= 'a' && c <= 'f') digit = c - 'a' + 10;
else if (c >= 'A' && c <= 'F') digit = c - 'A' + 10;
else return false;
result = result * 16ULL + static_cast<unsigned long long>(digit);
if (result > 0xffffffffULL) return false;
}
value = static_cast<std::uint32_t>(result);
return true;
}
bool load_fetches(const std::string& path, std::vector<Fetch>& out, std::string* error) {
out.clear();
std::string document;
if (!read_file(path, document, error)) return false;
JValue root;
if (!parse_document(document, root, error)) return false;
const JValue* fetches = root.find("fetches");
if (fetches == nullptr || fetches->kind != JValue::Kind::Array) {
if (error != nullptr) *error = "trace lacks a fetches array";
return false;
}
if (fetches->array.empty() || fetches->array.size() > 4000000u) {
if (error != nullptr) *error = "trace fetch count out of range";
return false;
}
out.reserve(fetches->array.size());
for (const JValue& item : fetches->array) {
Fetch fetch;
if (!u32_of(item.find("bc_rva"), fetch.bc_rva)) {
if (error != nullptr) *error = "fetch lacks bc_rva";
return false;
}
std::uint32_t length = 0u;
if (!u32_of(item.find("ln"), length) && !u32_of(item.find("length"), length)) {
if (error != nullptr) *error = "fetch lacks length";
return false;
}
if (length < 1u || length > 5u) {
if (error != nullptr) *error = "fetch length out of range";
return false;
}
fetch.length = static_cast<std::uint8_t>(length);
std::uint32_t opcode = 0u;
if (!u32_of(item.find("opcode"), opcode) || opcode > 255u) {
if (error != nullptr) *error = "fetch opcode out of range";
return false;
}
fetch.opcode = static_cast<std::uint8_t>(opcode);
if (!u32_of(item.find("handler_rva"), fetch.handler_rva)) {
if (error != nullptr) *error = "fetch lacks handler_rva";
return false;
}
const JValue* section = item.find("section");
if (section != nullptr && section->kind == JValue::Kind::String) fetch.section = section->text;
out.push_back(std::move(fetch));
}
return true;
}
bool load_controls(const std::string& path, std::vector<ControlId>& out, std::string* error) {
out.clear();
std::string document;
if (!read_file(path, document, error)) return false;
JValue root;
if (!parse_document(document, root, error)) return false;
if (root.kind != JValue::Kind::Object) {
if (error != nullptr) *error = "semantics root must be an object";
return false;
}
auto add = [&out](const std::string& name, std::uint8_t opcode, std::uint32_t handler) {
CtrlKind kind = CtrlKind::None;
if (name == "VM_JMP") kind = CtrlKind::Jmp;
else if (name == "VM_EXIT") kind = CtrlKind::Exit;
if (kind == CtrlKind::None || handler == 0u) return;
for (const ControlId& existing : out) {
if (existing.handler_rva == handler && existing.kind == kind) return;
}
out.push_back(ControlId{opcode, handler, kind});
};
if (const JValue* opcodes = root.find("opcodes"); opcodes != nullptr) {
if (opcodes->kind != JValue::Kind::Object) {
if (error != nullptr) *error = "semantics opcodes must be an object";
return false;
}
for (const auto& entry : opcodes->object) {
std::uint32_t opcode = 0u;
if (!parse_hex_u32(entry.first, opcode) || opcode > 255u) continue;
const JValue* mnemonic = entry.second.find("mnemonic");
if (mnemonic == nullptr || mnemonic->kind != JValue::Kind::String) continue;
const JValue* handler = entry.second.find("handler_rva");
if (handler == nullptr || handler->kind != JValue::Kind::String) continue;
std::uint32_t rva = 0u;
if (!parse_hex_u32(handler->text, rva)) continue;
add(mnemonic->text, static_cast<std::uint8_t>(opcode), rva);
}
}
if (const JValue* handlers = root.find("handlers"); handlers != nullptr) {
if (handlers->kind != JValue::Kind::Object) {
if (error != nullptr) *error = "semantics handlers must be an object";
return false;
}
for (const auto& entry : handlers->object) {
std::uint32_t rva = 0u;
if (!parse_hex_u32(entry.first, rva)) continue;
const JValue* mnemonic = entry.second.find("mnemonic");
if (mnemonic == nullptr || mnemonic->kind != JValue::Kind::String) continue;
std::uint8_t opcode = 0u;
const JValue* op = entry.second.find("opcode");
if (op != nullptr && op->kind == JValue::Kind::String) {
std::uint32_t parsed = 0u;
if (parse_hex_u32(op->text, parsed) && parsed <= 255u) opcode = static_cast<std::uint8_t>(parsed);
}
add(mnemonic->text, opcode, rva);
}
}
if (out.empty()) {
if (error != nullptr) *error = "no VM_JMP or VM_EXIT handler IDs in semantics";
return false;
}
std::sort(out.begin(), out.end(), [](const ControlId& a, const ControlId& b) {
return std::tie(a.kind, a.handler_rva, a.opcode) < std::tie(b.kind, b.handler_rva, b.opcode);
});
return true;
}
bool check_table(const std::string& path, const std::vector<ControlId>& controls, std::string* error) {
std::string document;
if (!read_file(path, document, error)) return false;
JValue root;
if (!parse_document(document, root, error)) return false;
std::array<std::uint32_t, 256u> table{};
std::size_t filled = 0u;
if (root.kind == JValue::Kind::Array) {
if (root.array.size() != 256u) {
if (error != nullptr) *error = "legacy table needs 256 entries";
return false;
}
for (std::size_t i = 0u; i < 256u; ++i) {
if (!u32_of(&root.array[i], table[i])) {
if (error != nullptr) *error = "legacy table entry is not a number";
return false;
}
++filled;
}
} else if (root.kind == JValue::Kind::Object) {
const JValue* entries = root.find("entries");
if (entries == nullptr || entries->kind != JValue::Kind::Array || entries->array.size() != 256u) {
if (error != nullptr) *error = "canonical table needs 256 entries";
return false;
}
for (const JValue& entry : entries->array) {
std::uint32_t selector = 0u;
const JValue* handler = entry.find("handler_rva");
if (!u32_of(entry.find("selector"), selector) || selector > 255u) {
if (error != nullptr) *error = "bad selector in table";
return false;
}
if (handler == nullptr || handler->kind != JValue::Kind::String ||
    !parse_hex_u32(handler->text, table[selector])) {
if (error != nullptr) *error = "bad handler RVA in table";
return false;
}
++filled;
}
} else {
if (error != nullptr) *error = "table must be an array or an object";
return false;
}
if (filled != 256u) {
if (error != nullptr) *error = "incomplete table";
return false;
}
std::size_t matched = 0u;
for (const ControlId& control : controls) {
if (control.opcode == 0u && control.handler_rva == 0u) continue;
if (table[control.opcode] != control.handler_rva) {
if (error != nullptr) *error = "control handler ID disagrees with table at opcode " + std::to_string(control.opcode);
return false;
}
++matched;
}
if (matched == 0u) {
if (error != nullptr) *error = "no control handler IDs matched the table";
return false;
}
return true;
}
bool build_cfg(const std::vector<Fetch>& fetches, const std::vector<ControlId>& controls, std::size_t max_blocks, Cfg& out, std::string* error) {
out = Cfg{};
out.fetch_count = fetches.size();
if (fetches.empty()) {
if (error != nullptr) *error = "empty fetch trace";
return false;
}
if (max_blocks == 0u || max_blocks > 1000000u) {
if (error != nullptr) *error = "block cap out of range";
return false;
}
std::map<std::uint32_t, CtrlKind> by_handler;
std::map<std::uint8_t, CtrlKind> by_opcode;
for (const ControlId& control : controls) {
const auto prior = by_handler.find(control.handler_rva);
if (prior != by_handler.end() && prior->second != control.kind) {
if (error != nullptr) *error = "conflicting control handler ID";
return false;
}
by_handler[control.handler_rva] = control.kind;
by_opcode[control.opcode] = control.kind;
}
std::vector<Slice> slices;
for (std::size_t i = 0u; i < fetches.size(); ++i) {
bool start = i == 0u;
Reason reason = Reason::Entry;
if (i > 0u) {
const Fetch& prev = fetches[i - 1u];
const Fetch& current = fetches[i];
const CtrlKind previous_kind = kind_of(prev, by_handler);
const bool discontinuous = current.bc_rva != prev.bc_rva + static_cast<std::uint32_t>(prev.length);
if (previous_kind == CtrlKind::Jmp) { start = true; reason = Reason::Jmp; }
else if (previous_kind == CtrlKind::Exit) { start = true; reason = Reason::Exit; }
else if (discontinuous || is_declared_control(prev, by_opcode)) { start = true; reason = Reason::Discontinuity; }
}
if (start) slices.push_back(Slice{fetches[i].bc_rva, reason, i, i + 1u});
else slices.back().end = i + 1u;
}
std::map<std::uint32_t, std::size_t> head_index;
for (const Slice& slice : slices) {
const std::size_t length = slice.end - slice.begin;
const auto found = head_index.find(slice.head);
if (found == head_index.end()) {
Block block;
block.head = slice.head;
block.count = length;
const Fetch& last = fetches[slice.end - 1u];
block.end_opcode = last.opcode;
block.end_kind = kind_of(last, by_handler);
head_index[slice.head] = out.blocks.size();
out.blocks.push_back(std::move(block));
} else if (length > out.blocks[found->second].count) {
Block& block = out.blocks[found->second];
block.count = length;
const Fetch& last = fetches[slice.end - 1u];
block.end_opcode = last.opcode;
block.end_kind = kind_of(last, by_handler);
}
}
std::set<std::tuple<std::uint32_t, std::uint32_t, std::string>> unique_edges;
std::uint32_t unresolved = 0u;
for (std::size_t i = 0u; i < slices.size(); ++i) {
const Slice& slice = slices[i];
const Fetch& last = fetches[slice.end - 1u];
const CtrlKind kind = kind_of(last, by_handler);
if (is_declared_control(last, by_opcode) && kind == CtrlKind::None) {
++unresolved;
continue;
}
if (kind == CtrlKind::Jmp) {
if (i + 1u < slices.size()) unique_edges.emplace(slice.head, slices[i + 1u].head, std::string("jmp"));
else ++unresolved;
} else if (kind == CtrlKind::Exit) {
if (i + 1u < slices.size()) unique_edges.emplace(slice.head, slices[i + 1u].head, std::string("reentry"));
} else if (slice.reason == Reason::Discontinuity && i > 0u) {
++unresolved;
}
}
for (const auto& item : unique_edges) {
Edge edge;
edge.from = std::get<0>(item);
edge.to = std::get<1>(item);
edge.kind = std::get<2>(item) == "jmp" ? "jmp" : "reentry";
out.edges.push_back(edge);
}
out.block_count = out.blocks.size();
out.edge_count = out.edges.size();
if (unresolved != 0u) {
out.unresolved_branches = static_cast<std::size_t>(unresolved);
if (error != nullptr) *error = "unknown branch: " + std::to_string(unresolved) + " control transfer without a resolved target";
return false;
}
std::map<std::uint32_t, std::vector<std::uint32_t>> adjacency;
for (const Edge& edge : out.edges) adjacency[edge.from].push_back(edge.to);
for (auto& item : adjacency) {
std::sort(item.second.begin(), item.second.end());
item.second.erase(std::unique(item.second.begin(), item.second.end()), item.second.end());
}
for (Block& block : out.blocks) {
const auto it = adjacency.find(block.head);
if (it != adjacency.end()) block.successors = it->second;
}
out.entry = fetches.front().bc_rva;
std::set<std::uint32_t> visited;
std::queue<std::uint32_t> pending;
visited.insert(out.entry);
pending.push(out.entry);
while (!pending.empty()) {
const std::uint32_t head = pending.front();
pending.pop();
if (visited.size() > max_blocks) {
out.capped = true;
out.visited = visited.size();
if (error != nullptr) *error = "traversal cap exceeded at " + std::to_string(max_blocks) + " blocks";
return false;
}
const auto it = adjacency.find(head);
if (it == adjacency.end()) continue;
for (const std::uint32_t to : it->second) {
if (visited.insert(to).second) pending.push(to);
}
}
out.visited = visited.size();
std::map<std::uint32_t, int> color;
std::vector<std::pair<std::uint32_t, std::size_t>> stack;
color[out.entry] = 1;
stack.emplace_back(out.entry, 0u);
std::set<std::pair<std::uint32_t, std::uint32_t>> unique_back;
while (!stack.empty()) {
const std::uint32_t node = stack.back().first;
const std::size_t index = stack.back().second;
const auto it = adjacency.find(node);
if (it == adjacency.end() || index >= it->second.size()) {
color[node] = 2;
stack.pop_back();
continue;
}
++stack.back().second;
const std::uint32_t to = it->second[index];
if (color[to] == 1) unique_back.emplace(node, to);
else if (color[to] == 0) {
color[to] = 1;
stack.emplace_back(to, 0u);
}
}
for (const auto& item : unique_back) out.back_edges.push_back(BackEdge{item.first, item.second});
out.loop_count = out.back_edges.size();
return true;
}
std::string cfg_to_json(const Cfg& cfg) {
std::string out = "{\n";
out += "  \"entry\": " + quote(hex32(cfg.entry)) + ",\n";
out += "  \"fetch_count\": " + std::to_string(cfg.fetch_count) + ",\n";
out += "  \"block_count\": " + std::to_string(cfg.block_count) + ",\n";
out += "  \"edge_count\": " + std::to_string(cfg.edge_count) + ",\n";
out += "  \"loop_count\": " + std::to_string(cfg.loop_count) + ",\n";
out += "  \"unresolved_branches\": " + std::to_string(cfg.unresolved_branches) + ",\n";
out += "  \"visited\": " + std::to_string(cfg.visited) + ",\n";
out += std::string("  \"capped\": ") + (cfg.capped ? "true" : "false") + ",\n";
out += "  \"blocks\": [\n";
for (std::size_t i = 0u; i < cfg.blocks.size(); ++i) {
const Block& block = cfg.blocks[i];
out += "    {\"head\": " + quote(hex32(block.head)) + ", \"count\": " + std::to_string(block.count);
out += ", \"end_opcode\": " + quote(hex32(block.end_opcode)) + ", \"successors\": [";
for (std::size_t j = 0u; j < block.successors.size(); ++j) {
if (j != 0u) out += ", ";
out += quote(hex32(block.successors[j]));
}
out += "]}";
out += (i + 1u < cfg.blocks.size() ? "," : "");
out += "\n";
}
out += "  ],\n";
out += "  \"edges\": [\n";
for (std::size_t i = 0u; i < cfg.edges.size(); ++i) {
const Edge& edge = cfg.edges[i];
out += "    {\"from\": " + quote(hex32(edge.from)) + ", \"to\": " + quote(hex32(edge.to)) + ", \"kind\": " + quote(edge.kind) + "}";
out += (i + 1u < cfg.edges.size() ? "," : "");
out += "\n";
}
out += "  ],\n";
out += "  \"back_edges\": [\n";
for (std::size_t i = 0u; i < cfg.back_edges.size(); ++i) {
const BackEdge& edge = cfg.back_edges[i];
out += "    {\"from\": " + quote(hex32(edge.from)) + ", \"to\": " + quote(hex32(edge.to)) + "}";
out += (i + 1u < cfg.back_edges.size() ? "," : "");
out += "\n";
}
out += "  ]\n}\n";
return out;
}
std::string cfg_to_text(const Cfg& cfg) {
std::string out = "entry " + hex32(cfg.entry) + "\n";
out += "fetches " + std::to_string(cfg.fetch_count) + " blocks " + std::to_string(cfg.block_count);
out += " edges " + std::to_string(cfg.edge_count) + " loops " + std::to_string(cfg.loop_count);
out += " unresolved " + std::to_string(cfg.unresolved_branches) + " visited " + std::to_string(cfg.visited);
out += " capped ";
out += (cfg.capped ? "1" : "0");
out += "\n";
for (const Block& block : cfg.blocks) {
out += "block " + hex32(block.head) + " count " + std::to_string(block.count) + " succ";
for (const std::uint32_t to : block.successors) out += " " + hex32(to);
out += "\n";
}
for (const Edge& edge : cfg.edges) out += "edge " + hex32(edge.from) + " -> " + hex32(edge.to) + " " + edge.kind + "\n";
for (const BackEdge& edge : cfg.back_edges) out += "back " + hex32(edge.from) + " -> " + hex32(edge.to) + "\n";
return out;
}
}
