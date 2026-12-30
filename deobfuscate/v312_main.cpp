#include "v312_main.hpp"
#include "v312_evidence.hpp"
#include "v312_lengths.hpp"
#include "v312_lifter.hpp"
#include "v312_tables.hpp"
#include "v312_walker.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
namespace {
struct Options {
std::string input;
std::string output;
std::string listing;
std::string report;
std::string semantics;
std::string lengths;
std::string tables_out;
std::string flat_out;
std::vector<std::uint32_t> heads;
std::vector<std::string> traces;
std::size_t max_insns = 100000u;
};
struct StaticOut {
std::string name;
std::uint32_t head = 0u;
v312::StaticWalkResult walk;
v312::V312LiftStats lift{};
std::string lift_path;
std::vector<std::string> first16;
};
struct TraceOut {
std::string name;
std::string path;
v312::TraceResult result;
std::vector<std::string> first16;
};
void usage() {
std::cerr
<< "usage: deobfuscate312 --input <out_TestApp.exe> [options]\n"
<< "  --head 0xRRRRRR      bytecode head RVA (repeatable; default: 4 X03 heads)\n"
<< "  --max-insns N        bound per static walk (default 100000)\n"
<< "  --output <out.c>     lift output (per-head files when multiple heads)\n"
<< "  --listing <path>     decoded instruction stream listing\n"
<< "  --report <json>      machine-verifiable decode report\n"
<< "  --trace <path>       raw fetch trace: repeated 5-byte records (LE u32 rva, u8 opcode)\n"
<< "  --semantics <json>   override embedded X01 handler_semantics.json dataset\n"
<< "  --lengths <json>     X03 length_table.json cross-check against embedded 256 map\n"
<< "  --tables-out <json>  extracted tables and artifact evidence JSON\n"
<< "  --flat-out <path>    materialized flat image output\n";
}
bool parse_u32(const std::string& text, std::uint32_t* out) {
if (text.empty()) return false;
std::size_t pos = 0u;
int base = 10;
if (text.size() > 2u && text[0] == '0' && (text[1] == 'x' || text[1] == 'X')) {
base = 16;
pos = 2u;
}
if (pos >= text.size()) return false;
unsigned long long value = 0ull;
for (; pos < text.size(); ++pos) {
const char c = text[pos];
unsigned int digit = 0u;
if (c >= '0' && c <= '9') digit = static_cast<unsigned int>(c - '0');
else if (c >= 'a' && c <= 'f') digit = static_cast<unsigned int>(c - 'a' + 10);
else if (c >= 'A' && c <= 'F') digit = static_cast<unsigned int>(c - 'A' + 10);
else return false;
if (digit >= static_cast<unsigned int>(base)) return false;
value = value * static_cast<unsigned long long>(base) + digit;
if (value > 0xffffffffULL) return false;
}
*out = static_cast<std::uint32_t>(value);
return true;
}
bool parse_args(int argc, char** argv, Options* options, std::string* error) {
for (int i = 1; i < argc; ++i) {
const std::string arg = argv[i];
auto take = [&](std::string& target) -> bool {
if (i + 1 >= argc) {
*error = "missing value for " + arg;
return false;
}
target = argv[++i];
return true;
};
if (arg == "--input") {
if (!take(options->input)) return false;
} else if (arg == "--output") {
if (!take(options->output)) return false;
} else if (arg == "--listing") {
if (!take(options->listing)) return false;
} else if (arg == "--report") {
if (!take(options->report)) return false;
} else if (arg == "--semantics") {
if (!take(options->semantics)) return false;
} else if (arg == "--lengths") {
if (!take(options->lengths)) return false;
} else if (arg == "--tables-out") {
if (!take(options->tables_out)) return false;
} else if (arg == "--flat-out") {
if (!take(options->flat_out)) return false;
} else if (arg == "--trace") {
std::string value;
if (!take(value)) return false;
options->traces.push_back(value);
} else if (arg == "--head") {
std::string value;
if (!take(value)) return false;
std::uint32_t head = 0u;
if (!parse_u32(value, &head)) {
*error = "bad --head value: " + value;
return false;
}
options->heads.push_back(head);
} else if (arg == "--max-insns") {
std::string value;
if (!take(value)) return false;
std::uint32_t parsed = 0u;
if (!parse_u32(value, &parsed) || parsed == 0u || parsed > 1000000u) {
*error = "bad --max-insns value: " + value;
return false;
}
options->max_insns = parsed;
} else if (arg == "--help" || arg == "-h") {
usage();
std::exit(0);
} else {
*error = "unknown argument: " + arg;
return false;
}
}
if (options->input.empty()) {
*error = "--input is required";
return false;
}
return true;
}
std::string hex32(std::uint32_t value) {
std::ostringstream out;
out << "0x" << std::hex << std::setfill('0') << std::setw(8) << value;
return out.str();
}
std::string json_string(const std::string& value) {
std::ostringstream out;
out << '"';
for (const char c : value) {
switch (c) {
case '\\': out << "\\\\"; break;
case '"': out << "\\\""; break;
case '\n': out << "\\n"; break;
case '\r': out << "\\r"; break;
case '\t': out << "\\t"; break;
default:
if (static_cast<unsigned char>(c) < 0x20u) {
out << "\\u00" << std::hex << std::setfill('0') << std::setw(2)
<< static_cast<unsigned int>(static_cast<unsigned char>(c)) << std::dec;
} else {
out << c;
}
}
}
out << '"';
return out.str();
}
bool write_text(const std::string& path, const std::string& content, std::string* error) {
std::ofstream stream(path, std::ios::binary | std::ios::trunc);
if (!stream) {
*error = "cannot write " + path;
return false;
}
stream.write(content.data(), static_cast<std::streamsize>(content.size()));
if (!stream.good()) {
*error = "write failed: " + path;
return false;
}
return true;
}
bool write_bytes(const std::string& path, const std::vector<std::uint8_t>& bytes, std::string* error) {
std::ofstream stream(path, std::ios::binary | std::ios::trunc);
if (!stream) {
*error = "cannot write " + path;
return false;
}
if (!bytes.empty()) {
stream.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
}
if (!stream.good()) {
*error = "write failed: " + path;
return false;
}
return true;
}
std::string head_name(std::uint32_t head) {
for (std::uint32_t i = 0u; i < v312::kStaticHeadCount; ++i) {
if (v312::kStaticHeads[i].head_rva == head) return v312::kStaticHeads[i].name;
}
return "head_" + hex32(head);
}
std::string trace_name_from_path(const std::string& path) {
std::size_t start = path.find_last_of("/\\");
start = start == std::string::npos ? 0u : start + 1u;
std::string base = path.substr(start);
const std::size_t dot = base.find('.');
if (dot != std::string::npos) base.resize(dot);
if (base.empty()) base = "trace";
return base;
}
std::string suffix_output(const std::string& base, std::uint32_t head) {
const std::size_t dot = base.rfind('.');
if (dot == std::string::npos) return base + "_" + hex32(head) + ".c";
return base.substr(0u, dot) + "_" + hex32(head) + base.substr(dot);
}
std::string tables_json(const v312::MaterializedImage& img, const v312::TableSet& set) {
std::ostringstream out;
out << "{\n";
out << "  \"artifact\": {\"disk_size\": " << img.disk_size
<< ", \"disk_sha256\": " << json_string(img.disk_sha256)
<< ", \"flat_size\": " << img.bytes.size()
<< ", \"flat_sha256\": " << json_string(img.flat_sha256)
<< ", \"live_flat_sha256_evidence\": " << json_string(v312::kOutTestAppLiveFlatSha256)
<< ", \"relocs_applied\": " << img.relocs_applied << ", \"streams\": [";
for (std::uint32_t i = 0u; i < v312::kStreamCount; ++i) {
if (i != 0u) out << ", ";
out << "{\"name\": " << json_string(v312::kStreams[i].name)
<< ", \"stream_rva\": " << json_string(hex32(v312::kStreams[i].stream_rva))
<< ", \"file_off\": " << json_string(hex32(v312::kStreams[i].file_off))
<< ", \"out_len\": " << img.stream_out_len[i]
<< ", \"consumed\": " << img.stream_consumed[i] << "}";
}
out << "]},\n";
out << "  \"scan_candidates\": [";
for (std::size_t i = 0u; i < set.scan_candidates.size(); ++i) {
if (i != 0u) out << ", ";
out << json_string(hex32(set.scan_candidates[i]));
}
out << "],\n";
out << "  \"tables\": [\n";
for (std::size_t t = 0u; t < set.tables.size(); ++t) {
const v312::V312Table& table = set.tables[t];
out << "    {\"interp\": " << table.interp
<< ", \"table_rva\": " << json_string(hex32(table.table_rva))
<< ", \"section\": " << json_string(table.section)
<< ", \"entries\": " << v312::kSelectorCount
<< ", \"distinct_handlers\": " << table.distinct_handlers
<< ", \"null_entries\": " << table.null_entries
<< ", \"sections\": {\".text\": " << table.handler_sections[0u]
<< ", \".vmp0\": " << table.handler_sections[1u]
<< ", \".vmp2\": " << table.handler_sections[2u]
<< ", \"other\": " << table.handler_sections[3u] << "}"
<< ", \"sha256\": " << json_string(table.sha256)
<< ", \"evidence_matched\": " << (table.evidence_matched ? "true" : "false")
<< ", \"handlers\": [";
for (std::size_t i = 0u; i < v312::kSelectorCount; ++i) {
if (i != 0u) out << ", ";
out << json_string(hex32(table.handlers[i]));
}
out << "]}" << (t + 1u < set.tables.size() ? "," : "") << "\n";
}
out << "  ]\n}\n";
return out.str();
}
}
namespace deob {
int b312_main(int argc, char** argv) {
Options options;
std::string error;
if (!parse_args(argc, argv, &options, &error)) {
std::cerr << "deobfuscate312: " << error << "\n";
usage();
return 2;
}
v312::MaterializedImage image;
if (!v312::materialize_out_testapp(options.input, &image, &error)) {
std::cerr << "deobfuscate312: materialize failed: " << error << "\n";
return 1;
}
std::cout << "artifact: " << options.input << " disk=" << image.disk_size
<< " sha256=" << image.disk_sha256 << " flat=" << image.bytes.size()
<< " sha256=" << image.flat_sha256 << " relocs=" << image.relocs_applied << "\n";
v312::TableSet tables;
if (!v312::extract_tables_v312(image, &tables, &error)) {
std::cerr << "deobfuscate312: table extraction failed: " << error << "\n";
return 1;
}
std::cout << "tables: " << tables.tables.size() << " entries=" << tables.total_entries
<< " scanned=" << hex32(tables.scan_candidates[0u]) << "," << hex32(tables.scan_candidates[1u]) << "\n";
for (const v312::V312Table& table : tables.tables) {
std::cout << "table" << table.interp << ": base=" << hex32(table.table_rva)
<< " section=" << table.section << " handlers=256 distinct=" << table.distinct_handlers
<< " null=" << table.null_entries << " text=" << table.handler_sections[0u]
<< " vmp0=" << table.handler_sections[1u] << " vmp2=" << table.handler_sections[2u]
<< " sha256=" << table.sha256 << "\n";
}
v312::V312LengthMap lengths;
lengths.load_embedded();
if (!lengths.loaded()) {
std::cerr << "deobfuscate312: embedded length map failed to load\n";
return 1;
}
if (!options.lengths.empty()) {
v312::V312LengthMap supplied;
if (!supplied.load_x03_json(options.lengths, &error)) {
std::cerr << "deobfuscate312: length map validation failed: " << error << "\n";
return 1;
}
for (std::size_t i = 0u; i < 256u; ++i) {
if (supplied.length(static_cast<std::uint8_t>(i)) != lengths.length(static_cast<std::uint8_t>(i))) {
std::cerr << "deobfuscate312: supplied length map differs from embedded map\n";
return 1;
}
}
}
const std::array<std::size_t, 6u> hist = lengths.histogram();
std::cout << "lengths: 256/256 histogram 1:" << hist[1u] << " 2:" << hist[2u]
<< " 3:" << hist[3u] << " 4:" << hist[4u] << " 5:" << hist[5u]
<< " source=" << lengths.source() << "\n";
v312::V312Lifter lifter;
if (!options.semantics.empty()) {
if (!lifter.load_x01_semantics(options.semantics, &error)) {
std::cerr << "deobfuscate312: semantics load failed: " << error << "\n";
return 1;
}
}
if (lifter.total_loaded() == 0u || lifter.proven_loaded() == 0u) {
std::cerr << "deobfuscate312: embedded semantics dataset failed to load\n";
return 1;
}
std::cout << "semantics: total_loaded=" << lifter.total_loaded()
<< " proven_loaded=" << lifter.proven_loaded()
<< " provisional_loaded=" << lifter.provisional_loaded()
<< " unknown_loaded=" << lifter.unknown_loaded()
<< " source=" << lifter.source() << "\n";
std::vector<std::uint32_t> heads = options.heads;
if (heads.empty()) {
for (std::uint32_t i = 0u; i < v312::kStaticHeadCount; ++i) heads.push_back(v312::kStaticHeads[i].head_rva);
}
std::ofstream listing_stream;
if (!options.listing.empty()) {
listing_stream.open(options.listing, std::ios::binary | std::ios::trunc);
if (!listing_stream) {
std::cerr << "deobfuscate312: cannot write " << options.listing << "\n";
return 1;
}
}
std::vector<StaticOut> static_outs;
std::size_t total_static = 0u;
std::size_t total_resolved = 0u;
std::size_t total_unresolved = 0u;
for (std::size_t index = 0u; index < heads.size(); ++index) {
StaticOut entry;
entry.head = heads[index];
entry.name = head_name(entry.head);
const v312::V312Table& table = (entry.head >= 0x121000u && v312::rva_in_vmp2(entry.head)) ? tables.tables[1u] : tables.tables[0u];
if (!v312::walk_static(image, table, lengths, entry.head, options.max_insns, &entry.walk, &error)) {
std::cerr << "deobfuscate312: decode failed at head " << hex32(entry.head) << ": " << error << "\n";
return 1;
}
std::string lift_source;
if (!lifter.lift_stream(options.input, table, entry.head, entry.walk.insns, lift_source, entry.lift, &error)) {
std::cerr << "deobfuscate312: lift failed at head " << hex32(entry.head) << ": " << error << "\n";
return 1;
}
if (!options.output.empty()) {
entry.lift_path = index == 0u ? options.output : suffix_output(options.output, entry.head);
if (!write_text(entry.lift_path, lift_source, &error)) {
std::cerr << "deobfuscate312: " << error << "\n";
return 1;
}
}
for (std::size_t i = 0u; i < entry.walk.insns.size() && i < 16u; ++i) {
entry.first16.push_back(v312::x03_listing_line(entry.walk.insns[i]));
}
if (listing_stream) {
listing_stream << "### static " << entry.name << " " << hex32(entry.head)
<< " count=" << entry.walk.count << " stop=" << entry.walk.stop_reason << "\n";
for (const v312::V312DecodedInsn& insn : entry.walk.insns) {
listing_stream << v312::x03_listing_line(insn) << "\n";
}
}
std::cout << "head " << entry.name << " " << hex32(entry.head) << ": count=" << entry.walk.count
<< " stop=" << entry.walk.stop_reason << " resolved=" << entry.lift.resolved
<< " unresolved=" << entry.lift.unresolved;
if (!entry.lift_path.empty()) std::cout << " -> " << entry.lift_path;
std::cout << "\n";
total_static += entry.walk.count;
total_resolved += entry.lift.resolved;
total_unresolved += entry.lift.unresolved;
static_outs.push_back(std::move(entry));
}
std::vector<TraceOut> trace_outs;
std::size_t total_trace = 0u;
bool trace_failed = false;
for (std::size_t t = 0u; t < options.traces.size(); ++t) {
TraceOut entry;
entry.path = options.traces[t];
entry.name = trace_name_from_path(entry.path);
if (entry.name.empty()) entry.name = "trace_" + std::to_string(t);
std::vector<v312::TraceRecord> records;
if (!v312::read_trace_file(entry.path, &records, &error)) {
std::cerr << "deobfuscate312: trace load failed: " << error << "\n";
return 1;
}
if (!v312::decode_trace(image, tables.tables[0u], lengths, records, &entry.result, &error)) {
std::cerr << "deobfuscate312: trace decode failed: " << error << "\n";
return 1;
}
for (std::size_t i = 0u; i < entry.result.insns.size() && i < 16u; ++i) {
entry.first16.push_back(v312::x03_listing_line(entry.result.insns[i]));
}
if (listing_stream) {
listing_stream << "### trace " << entry.name << " count=" << entry.result.count
<< " fallthrough=" << entry.result.flow.fallthrough_count
<< " branch=" << entry.result.flow.branch_count
<< " last=" << entry.result.flow.last_count << "\n";
for (const v312::V312DecodedInsn& insn : entry.result.insns) {
listing_stream << v312::x03_listing_line(insn) << "\n";
}
}
std::cout << "trace " << entry.name << ": count=" << entry.result.count
<< " distinct_rvas=" << entry.result.distinct_bytecode_rvas
<< " distinct_opcodes=" << entry.result.distinct_opcodes
<< " distinct_handlers=" << entry.result.distinct_handlers
<< " flow=" << entry.result.flow.fallthrough_count << "/"
<< entry.result.flow.branch_count << "/" << entry.result.flow.last_count
<< " opcode_mismatch=" << entry.result.flow.opcode_mismatch
<< " decode_fail=" << entry.result.flow.decode_fail << "\n";
if (entry.result.flow.opcode_mismatch != 0u || entry.result.flow.decode_fail != 0u) trace_failed = true;
total_trace += entry.result.count;
trace_outs.push_back(std::move(entry));
}
if (listing_stream) {
listing_stream.flush();
if (!listing_stream.good()) {
std::cerr << "deobfuscate312: write failed: " << options.listing << "\n";
return 1;
}
}
if (!options.flat_out.empty()) {
if (!write_bytes(options.flat_out, image.bytes, &error)) {
std::cerr << "deobfuscate312: " << error << "\n";
return 1;
}
}
if (!options.tables_out.empty()) {
if (!write_text(options.tables_out, tables_json(image, tables), &error)) {
std::cerr << "deobfuscate312: " << error << "\n";
return 1;
}
}
if (!options.report.empty()) {
std::ostringstream report;
report << "{\n";
report << "  \"slot\": \"V312-D1\",\n";
report << "  \"input\": " << json_string(options.input) << ",\n";
report << "  \"artifact\": {\"disk_size\": " << image.disk_size
<< ", \"disk_sha256\": " << json_string(image.disk_sha256)
<< ", \"flat_size\": " << image.bytes.size()
<< ", \"flat_sha256\": " << json_string(image.flat_sha256)
<< ", \"live_flat_sha256_evidence\": " << json_string(v312::kOutTestAppLiveFlatSha256)
<< ", \"relocs_applied\": " << image.relocs_applied << "},\n";
report << "  \"tables\": {\"count\": " << tables.tables.size()
<< ", \"total_entries\": " << tables.total_entries
<< ", \"script\": \"vm312_decoder.py\", \"scan_candidates\": ["
<< json_string(hex32(tables.scan_candidates[0u])) << ", "
<< json_string(hex32(tables.scan_candidates[1u])) << "],\n";
for (std::size_t t = 0u; t < tables.tables.size(); ++t) {
const v312::V312Table& table = tables.tables[t];
report << "    \"table" << table.interp << "\": {\"table_rva\": " << json_string(hex32(table.table_rva))
<< ", \"section\": " << json_string(table.section)
<< ", \"entries\": " << v312::kSelectorCount
<< ", \"distinct_handlers\": " << table.distinct_handlers
<< ", \"null_entries\": " << table.null_entries
<< ", \"text_handlers\": " << table.handler_sections[0u]
<< ", \"vmp0_handlers\": " << table.handler_sections[1u]
<< ", \"vmp2_handlers\": " << table.handler_sections[2u]
<< ", \"sha256\": " << json_string(table.sha256)
<< ", \"evidence_matched\": " << (table.evidence_matched ? "true" : "false") << "}"
<< (t + 1u < tables.tables.size() ? "," : "") << "\n";
}
report << "  },\n";
report << "  \"lengths\": {\"entries\": 256, \"histogram\": {\"1\": " << hist[1u]
<< ", \"2\": " << hist[2u] << ", \"3\": " << hist[3u]
<< ", \"5\": " << hist[5u] << "}, \"source\": " << json_string(lengths.source()) << "},\n";
report << "  \"semantics\": {\"total_loaded\": " << lifter.total_loaded()
<< ", \"proven_loaded\": " << lifter.proven_loaded()
<< ", \"provisional_loaded\": " << lifter.provisional_loaded()
<< ", \"unknown_loaded\": " << lifter.unknown_loaded()
<< ", \"source\": " << json_string(lifter.source()) << "},\n";
report << "  \"static_blocks\": [\n";
for (std::size_t i = 0u; i < static_outs.size(); ++i) {
const StaticOut& s = static_outs[i];
report << "    {\"name\": " << json_string(s.name)
<< ", \"head\": " << json_string(hex32(s.head))
<< ", \"count\": " << s.walk.count
<< ", \"stop_reason\": " << json_string(s.walk.stop_reason)
<< ", \"resolved\": " << s.lift.resolved
<< ", \"unresolved\": " << s.lift.unresolved
<< ", \"lift\": " << json_string(s.lift_path)
<< ", \"first16\": [";
for (std::size_t k = 0u; k < s.first16.size(); ++k) {
if (k != 0u) report << ", ";
report << json_string(s.first16[k]);
}
report << "]}" << (i + 1u < static_outs.size() ? "," : "") << "\n";
}
report << "  ],\n";
report << "  \"traces\": [\n";
for (std::size_t i = 0u; i < trace_outs.size(); ++i) {
const TraceOut& t = trace_outs[i];
report << "    {\"name\": " << json_string(t.name)
<< ", \"count\": " << t.result.count
<< ", \"distinct_bytecode_rvas\": " << t.result.distinct_bytecode_rvas
<< ", \"distinct_opcodes\": " << t.result.distinct_opcodes
<< ", \"distinct_handlers\": " << t.result.distinct_handlers
<< ", \"flow\": {\"fallthrough\": " << t.result.flow.fallthrough_count
<< ", \"branch\": " << t.result.flow.branch_count
<< ", \"last\": " << t.result.flow.last_count
<< "}, \"opcode_mismatch\": " << t.result.flow.opcode_mismatch
<< ", \"decode_fail\": " << t.result.flow.decode_fail
<< ", \"first16\": [";
for (std::size_t k = 0u; k < t.first16.size(); ++k) {
if (k != 0u) report << ", ";
report << json_string(t.first16[k]);
}
report << "]}" << (i + 1u < trace_outs.size() ? "," : "") << "\n";
}
report << "  ],\n";
report << "  \"totals\": {\"static_insns\": " << total_static
<< ", \"trace_insns\": " << total_trace
<< ", \"lift_resolved\": " << total_resolved
<< ", \"lift_unresolved\": " << total_unresolved << "}\n";
report << "}\n";
if (!write_text(options.report, report.str(), &error)) {
std::cerr << "deobfuscate312: " << error << "\n";
return 1;
}
}
if (trace_failed) {
std::cerr << "deobfuscate312: trace verification failed\n";
return 1;
}
std::cout << "done: static=" << total_static << " trace=" << total_trace
<< " resolved=" << total_resolved << " unresolved=" << total_unresolved << "\n";
return 0;
}
}
