#include "bytecode_walker.hpp"
#include "json_util.hpp"
#include "lifter.hpp"
#include "table_source.hpp"
#include "ir.hpp"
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
    std::string table;
    std::string output;
    std::string lengths;
    std::string semantics;
    std::string report;
    std::string ir;
    std::string ir_c;
    std::vector<std::uint32_t> heads;
    std::size_t max_insns = 900u;
};
void usage() {
    std::cerr
        << "usage: deobfuscate --input <protected.exe> --table <table.json> "
           "--output <out.c>\n"
        << "  --head 0xRRRRRR      bytecode head RVA (repeatable; required)\n"
        << "  --lengths <json>     recovered opcode->length map (default: r037 C2A10)\n"
        << "  --semantics <json>   recovered handler/opcode->mnemonic map\n"
        << "  --max-insns N        instructions to decode per head (default 900)\n"
        << "  --report <json>      machine-verifiable decode report\n"
        << "  --ir <path>          emit typed three-address IR text (d04)\n"
        << "  --ir-c <path>        emit C pretty-printed from the IR\n";
}
bool parse_u32_arg(const std::string& text, std::uint32_t& out) {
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
        if (c >= '0' && c <= '9') {
            digit = static_cast<unsigned int>(c - '0');
        } else if (c >= 'a' && c <= 'f') {
            digit = static_cast<unsigned int>(c - 'a' + 10);
        } else if (c >= 'A' && c <= 'F') {
            digit = static_cast<unsigned int>(c - 'A' + 10);
        } else {
            return false;
        }
        if (digit >= static_cast<unsigned int>(base)) return false;
        value = value * static_cast<unsigned long long>(base) + digit;
        if (value > 0xffffffffULL) return false;
    }
    out = static_cast<std::uint32_t>(value);
    return true;
}
bool parse_args(int argc, char** argv, Options& options, std::string* error) {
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
            if (!take(options.input)) return false;
        } else if (arg == "--table") {
            if (!take(options.table)) return false;
        } else if (arg == "--output") {
            if (!take(options.output)) return false;
        } else if (arg == "--lengths") {
            if (!take(options.lengths)) return false;
        } else if (arg == "--semantics") {
            if (!take(options.semantics)) return false;
        } else if (arg == "--report") {
            if (!take(options.report)) return false;
        } else if (arg == "--ir") {
            if (!take(options.ir)) return false;
        } else if (arg == "--ir-c") {
            if (!take(options.ir_c)) return false;
        } else if (arg == "--head") {
            std::string value;
            if (!take(value)) return false;
            std::uint32_t head = 0u;
            if (!parse_u32_arg(value, head)) {
                *error = "bad --head value: " + value;
                return false;
            }
            options.heads.push_back(head);
        } else if (arg == "--max-insns") {
            std::string value;
            if (!take(value)) return false;
            unsigned long long count = 0ull;
            try {
                count = std::stoull(value);
            } catch (...) {
                *error = "bad --max-insns value: " + value;
                return false;
            }
            if (count == 0ull || count > 1000000ull) {
                *error = "--max-insns out of range";
                return false;
            }
            options.max_insns = static_cast<std::size_t>(count);
        } else if (arg == "--help" || arg == "-h") {
            usage();
            std::exit(0);
        } else {
            *error = "unknown argument: " + arg;
            return false;
        }
    }
    if (options.input.empty() || options.output.empty()) {
        *error = "--input and --output are required";
        return false;
    }
    if (options.table.empty()) {
        *error = "NO TABLE SUPPLIED: --table <json> is required. "
                 "No opcode permutation is fabricated by this tool.";
        return false;
    }
    if (options.heads.empty()) {
        *error = "at least one --head <rva> is required (bytecode head from "
                 "r037 seed unfolding or capture evidence)";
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
                        << static_cast<unsigned int>(static_cast<unsigned char>(c))
                        << std::dec;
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
}
int main(int argc, char** argv) {
    Options options;
    std::string error;
    if (!parse_args(argc, argv, options, &error)) {
        std::cerr << "deobfuscate: " << error << "\n";
        usage();
        return 2;
    }
    b01::OpcodeTableSource table;
    if (!table.load_table(options.table, &error)) {
        std::cerr << "deobfuscate: table load failed: " << error << "\n";
        return 1;
    }
    std::cout << "table: " << table.format() << " from " << table.source_path()
              << " (256 handlers, base " << hex32(table.base_rva()) << ")\n";
    b01::BytecodeWalker walker;
    if (!walker.load_image(options.input, &error)) {
        std::cerr << "deobfuscate: image load failed: " << error << "\n";
        return 1;
    }
    if (!walker.set_table(table, &error)) {
        std::cerr << "deobfuscate: " << error << "\n";
        return 1;
    }
    b01::LengthMap lengths;
    if (!options.lengths.empty()) {
        if (!lengths.load(options.lengths, &error)) {
            std::cerr << "deobfuscate: length map load failed: " << error << "\n";
            return 1;
        }
    } else {
        lengths.load_c2a10();
    }
    walker.set_lengths(lengths);
    std::cout << "image: " << options.input << " (machine 0x" << std::hex
              << walker.image().machine << std::dec << ", "
              << walker.image().sections.size() << " sections), lengths "
              << lengths.source() << "\n";
    b01::Lifter lifter;
    if (!options.semantics.empty()) {
        if (!lifter.load_semantics(options.semantics, &error)) {
            std::cerr << "deobfuscate: semantics load failed: " << error << "\n";
            return 1;
        }
    }
    std::ostringstream report;
    report << "{\n  \"input\": " << json_string(options.input) << ",\n"
           << "  \"table\": " << json_string(options.table) << ",\n"
           << "  \"lengths\": " << json_string(lengths.source()) << ",\n"
           << "  \"streams\": [\n";
    for (std::size_t index = 0u; index < options.heads.size(); ++index) {
        const std::uint32_t head = options.heads[index];
        std::vector<b01::DecodedInsn> insns;
        if (!walker.decode(head, options.max_insns, insns, &error)) {
            std::cerr << "deobfuscate: decode failed at head " << hex32(head)
                      << ": " << error << "\n";
            return 1;
        }
        std::string source;
        b01::LiftStats stats;
        if (!lifter.lift(options.input, table, head, insns, source, stats, &error)) {
            std::cerr << "deobfuscate: lift failed at head " << hex32(head)
                      << ": " << error << "\n";
            return 1;
        }
        std::string target = options.output;
        if (index != 0u) {
            const std::size_t dot = options.output.rfind('.');
            target = (dot == std::string::npos ? options.output
                                               : options.output.substr(0u, dot)) +
                     "_" + hex32(head) + ".c";
        }
        if (!write_text(target, source, &error)) {
            std::cerr << "deobfuscate: " << error << "\n";
            return 1;
        }
        if (!options.ir.empty() || !options.ir_c.empty()) {
            std::vector<d04::SourceInsn> sis;
            std::vector<d04::SemEntry> ses;
            sis.reserve(insns.size());
            ses.reserve(insns.size());
            for (const b01::DecodedInsn& in : insns) {
                d04::SourceInsn si;
                si.bc_rva = in.bc_rva;
                si.opcode = in.opcode;
                si.operand_size = in.operand_size;
                si.operand = in.operand;
                si.handler_rva = in.handler_rva;
                sis.push_back(si);
                d04::SemEntry se;
                se.mnemonic = lifter.mnemonic_for(in);
                ses.push_back(se);
            }
            std::size_t bad = 0u;
            d04::Module module = d04::emit_module("vm_stream_" + hex32(head), options.input, sis, ses, "b01", &bad);
            const auto ir_target = [&options, head, index](const std::string& base) {
                if (index == 0u) return base;
                const std::size_t dot = base.rfind('.');
                return (dot == std::string::npos ? base : base.substr(0u, dot)) + "_" + hex32(head) + ".ir";
            };
            if (!options.ir.empty() && !write_text(ir_target(options.ir), d04::print_ir(module), &error)) {
                std::cerr << "deobfuscate: " << error << "\n";
                return 1;
            }
            if (!options.ir_c.empty() && !write_text(ir_target(options.ir_c), d04::print_c(module), &error)) {
                std::cerr << "deobfuscate: " << error << "\n";
                return 1;
            }
            std::cout << "head " << hex32(head) << ": IR " << module.insns.size()
                      << " ops, unresolved " << bad << "\n";
        }
        std::cout << "head " << hex32(head) << ": " << insns.size()
                  << " instructions -> " << target << " (unresolved "
                  << stats.unresolved << ")\n";
        report << "    {\"head\": \"" << hex32(head) << "\", "
               << "\"count\": " << stats.instruction_count << ", "
               << "\"opcodes\": [";
        for (std::size_t i = 0u; i < stats.opcodes.size(); ++i) {
            if (i != 0u) report << ", ";
            report << static_cast<unsigned int>(stats.opcodes[i]);
        }
        report << "], \"handler_rvas\": [";
        for (std::size_t i = 0u; i < stats.handler_rvas.size(); ++i) {
            if (i != 0u) report << ", ";
            report << stats.handler_rvas[i];
        }
        report << "]}" << (index + 1u < options.heads.size() ? "," : "") << "\n";
    }
    report << "  ]\n}\n";
    if (!options.report.empty() && !write_text(options.report, report.str(), &error)) {
        std::cerr << "deobfuscate: " << error << "\n";
        return 1;
    }
    std::cout << "done.\n";
    return 0;
}
