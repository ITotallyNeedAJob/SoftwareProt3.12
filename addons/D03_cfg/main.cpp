#include "cfg.hpp"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
namespace {
struct Options {
std::string trace;
std::string semantics;
std::string table;
std::string cfg;
std::string cfg_text;
std::size_t max_blocks{4096u};
};
void usage() {
std::cerr << "usage: deobfuscate --trace <trace.json> --semantics <json> --cfg <out.json>\n"
<< "  --table <json>       verify control handler IDs against the opcode table\n"
<< "  --cfg-text <out.txt> write the text projection of the CFG\n"
<< "  --max-blocks N       traversal cap (default 4096)\n";
}
bool parse_count(const std::string& text, std::size_t& out) {
if (text.empty()) return false;
unsigned long long value = 0ULL;
for (const char c : text) {
if (c < '0' || c > '9') return false;
value = value * 10ULL + static_cast<unsigned long long>(c - '0');
if (value > 1000000ULL) return false;
}
if (value == 0ULL) return false;
out = static_cast<std::size_t>(value);
return true;
}
bool parse_args(int argc, char** argv, Options& options, std::string* error) {
for (int i = 1; i < argc; ++i) {
const std::string arg = argv[i];
auto take = [&](std::string& target) -> bool {
if (i + 1 >= argc) { *error = "missing value for " + arg; return false; }
target = argv[++i];
return true;
};
if (arg == "--trace") { if (!take(options.trace)) return false; }
else if (arg == "--semantics") { if (!take(options.semantics)) return false; }
else if (arg == "--table") { if (!take(options.table)) return false; }
else if (arg == "--cfg") { if (!take(options.cfg)) return false; }
else if (arg == "--cfg-text") { if (!take(options.cfg_text)) return false; }
else if (arg == "--max-blocks") {
std::string value;
if (!take(value)) return false;
if (!parse_count(value, options.max_blocks)) { *error = "bad --max-blocks value"; return false; }
} else if (arg == "--head") {
std::string value;
if (!take(value)) return false;
std::uint32_t parsed = 0u;
if (!d03::parse_hex_u32(value, parsed)) { *error = "bad --head value"; return false; }
} else if (arg == "--help" || arg == "-h") { usage(); std::exit(0); }
else { *error = "unknown argument: " + arg; return false; }
}
if (options.trace.empty() || options.semantics.empty() || options.cfg.empty()) {
*error = "--trace, --semantics and --cfg are required";
return false;
}
return true;
}
bool write_text(const std::string& path, const std::string& content, std::string* error) {
std::ofstream stream(path, std::ios::binary | std::ios::trunc);
if (!stream) { *error = "cannot write " + path; return false; }
stream.write(content.data(), static_cast<std::streamsize>(content.size()));
if (!stream.good()) { *error = "write failed for " + path; return false; }
return true;
}
}
int main(int argc, char** argv) {
Options options;
std::string error;
if (!parse_args(argc, argv, options, &error)) {
std::cerr << "deobfuscate: " << error << "\n";
usage();
return 2;
}
std::vector<d03::Fetch> fetches;
if (!d03::load_fetches(options.trace, fetches, &error)) {
std::cerr << "deobfuscate: trace load failed: " << error << "\n";
return 1;
}
std::vector<d03::ControlId> controls;
if (!d03::load_controls(options.semantics, controls, &error)) {
std::cerr << "deobfuscate: semantics load failed: " << error << "\n";
return 1;
}
if (!options.table.empty() && !d03::check_table(options.table, controls, &error)) {
std::cerr << "deobfuscate: table check failed: " << error << "\n";
return 1;
}
d03::Cfg cfg;
if (!d03::build_cfg(fetches, controls, options.max_blocks, cfg, &error)) {
std::cerr << "deobfuscate: CFG build failed: " << error << "\n";
return 1;
}
if (!write_text(options.cfg, d03::cfg_to_json(cfg), &error)) {
std::cerr << "deobfuscate: " << error << "\n";
return 1;
}
if (!options.cfg_text.empty() && !write_text(options.cfg_text, d03::cfg_to_text(cfg), &error)) {
std::cerr << "deobfuscate: " << error << "\n";
return 1;
}
std::cout << d03::cfg_to_text(cfg);
std::cout << "cfg " << options.cfg << "\n";
return 0;
}
