#include "d01_table_extract.hpp"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
namespace {
struct Options {
    std::string image;
    std::string output;
    std::string output_dir;
    std::string verify;
    std::string map;
    std::string maps;
    std::string xut_key;
    std::string xut_manifest;
    std::string materialize_out;
    std::uint32_t base = 0u;
    std::uint32_t image_base = 0u;
    bool has_base = false;
    bool has_image_base = false;
    bool auto_mode = false;
};
void usage() {
    std::cerr
        << "usage: deobfuscate extract --image <image.bin|protected.exe> "
           "[--base <rbva>] --output <table.json>\n"
        << "       deobfuscate extract --image <path> --output-dir <dir>\n"
        << "       deobfuscate extract --image <path> --verify <bulk_map.json> "
           "[--output <table.json>]\n"
        << "       deobfuscate extract --auto --image <path> --maps <map_dir> "
           "[--output <table.json>]\n"
        << "       deobfuscate extract --auto --image <path> --map <bulk_map.json> "
           "[--output <table.json>]\n"
        << "  materialize a protected EXE first:\n"
        << "       deobfuscate extract --image <path> --xut-key <key.bin> "
           "--xut-manifest <key_manifest.json> [--image-base <va>] "
           "[--materialize-out <path>]\n";
}
bool parse_u32(const std::string& token, std::uint32_t* out) {
    if (token.empty()) return false;
    std::size_t pos = 0u;
    int base = 10;
    if (token.size() > 2u && token[0u] == '0' &&
        (token[1u] == 'x' || token[1u] == 'X')) {
        base = 16;
        pos = 2u;
    }
    if (pos >= token.size()) return false;
    unsigned long long value = 0ULL;
    for (; pos < token.size(); ++pos) {
        const char c = token[pos];
        int digit = 0;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'f') digit = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') digit = c - 'A' + 10;
        else return false;
        if (digit >= base) return false;
        value = value * static_cast<unsigned long long>(base) +
                static_cast<unsigned long long>(digit);
        if (value > 0xFFFFFFFFULL) return false;
    }
    *out = static_cast<std::uint32_t>(value);
    return true;
}
bool parse_args(int argc, char** argv, Options* o, std::string* error) {
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--auto") {
            o->auto_mode = true;
        } else if (arg == "--image" || arg == "--output" || arg == "--output-dir" ||
                   arg == "--verify" || arg == "--map" || arg == "--maps" ||
                   arg == "--xut-key" || arg == "--xut-manifest" ||
                   arg == "--materialize-out" || arg == "--base" || arg == "--image-base") {
            if (i + 1 >= argc) {
                *error = "missing value for " + arg;
                return false;
            }
            const std::string value = argv[++i];
            if (arg == "--image") o->image = value;
            else if (arg == "--output") o->output = value;
            else if (arg == "--output-dir") o->output_dir = value;
            else if (arg == "--verify") o->verify = value;
            else if (arg == "--map") o->map = value;
            else if (arg == "--maps") o->maps = value;
            else if (arg == "--xut-key") o->xut_key = value;
            else if (arg == "--xut-manifest") o->xut_manifest = value;
            else if (arg == "--materialize-out") o->materialize_out = value;
            else if (arg == "--image-base") {
                if (!parse_u32(value, &o->image_base)) {
                    *error = "bad --image-base value: " + value;
                    return false;
                }
                o->has_image_base = true;
            } else {
                if (!parse_u32(value, &o->base)) {
                    *error = "bad --base value: " + value;
                    return false;
                }
                o->has_base = true;
            }
        } else if (arg == "-h" || arg == "--help") {
            usage();
            std::exit(0);
        } else {
            *error = "unknown argument: " + arg;
            return false;
        }
    }
    if (o->image.empty()) {
        *error = "--image is required";
        return false;
    }
    if ((o->xut_key.empty()) != (o->xut_manifest.empty())) {
        *error = "--xut-key and --xut-manifest must be supplied together";
        return false;
    }
    return true;
}
std::uint32_t rd32v(const std::vector<std::uint8_t>& d, std::size_t o) {
    return static_cast<std::uint32_t>(d[o]) |
           (static_cast<std::uint32_t>(d[o + 1u]) << 8u) |
           (static_cast<std::uint32_t>(d[o + 2u]) << 16u) |
           (static_cast<std::uint32_t>(d[o + 3u]) << 24u);
}
void wr32v(std::vector<std::uint8_t>* d, std::size_t o, std::uint32_t v) {
    for (int i = 0; i < 4; ++i)
        (*d)[o + static_cast<std::size_t>(i)] =
            static_cast<std::uint8_t>((v >> (8u * static_cast<unsigned>(i))) & 0xFFu);
}
std::string hex32(std::uint32_t v) {
    std::ostringstream os;
    os << "0x" << std::hex << v;
    return os.str();
}
}
namespace deob {
int b02_main(int argc, char** argv) {
    Options options;
    std::string error;
    if (!parse_args(argc, argv, &options, &error)) {
        std::cerr << "table_extract: " << error << "\n";
        usage();
        return 2;
    }
    const bool no_manual_selection = !options.has_base && options.verify.empty() &&
                                     options.map.empty() && options.maps.empty() &&
                                     options.output_dir.empty() && options.output.empty();
    if (options.auto_mode || no_manual_selection) {
        std::vector<std::string> args;
        args.push_back("--image");
        args.push_back(options.image);
        if (!options.map.empty()) {
            args.push_back("--map");
            args.push_back(options.map);
        } else if (!options.maps.empty()) {
            args.push_back("--maps");
            args.push_back(options.maps);
        } else if (!options.verify.empty()) {
            args.push_back("--map");
            args.push_back(options.verify);
        }
        if (!options.output.empty()) {
            args.push_back("--output");
            args.push_back(options.output);
        }
        if (!options.output_dir.empty()) {
            args.push_back("--output-dir");
            args.push_back(options.output_dir);
        }
        std::string out_text;
        std::string err_text;
        const int rc = te::auto_cli(args, &out_text, &err_text);
        std::cout << out_text;
        std::cerr << err_text;
        return rc;
    }
    te::PEImage image;
    if (!options.xut_key.empty()) {
        te::PEImage protected_image;
        if (!protected_image.load_file(options.image, &error)) {
            std::cerr << "table_extract: " << error << "\n";
            return 1;
        }
        std::vector<std::uint8_t> keystream;
        if (!te::read_binary_file(options.xut_key, &keystream, &error)) {
            std::cerr << "table_extract: " << error << "\n";
            return 1;
        }
        te::XutManifest manifest;
        if (!te::load_xut_manifest(options.xut_manifest, &manifest, &error)) {
            std::cerr << "table_extract: " << error << "\n";
            return 1;
        }
        std::vector<std::uint8_t> materialized;
        if (!te::materialize_xut(protected_image.bytes(), keystream, manifest,
                                 protected_image, &materialized, &error)) {
            std::cerr << "table_extract: " << error << "\n";
            return 1;
        }
        if (options.has_image_base && materialized.size() >= 0x40u) {
            const std::uint32_t pe_off = rd32v(materialized, 0x38u);
            if (static_cast<std::size_t>(pe_off) + 56u <= materialized.size())
                wr32v(&materialized, static_cast<std::size_t>(pe_off) + 52u,
                      options.image_base);
        }
        if (!options.materialize_out.empty() &&
            !te::write_binary_file(options.materialize_out, materialized, &error)) {
            std::cerr << "table_extract: " << error << "\n";
            return 1;
        }
        if (!image.adopt(std::move(materialized), &error)) {
            std::cerr << "table_extract: materialized image invalid: " << error << "\n";
            return 1;
        }
        std::cout << "materialized: " << options.image << " with XUT keystream ("
                  << manifest.sections.size() << " sections)\n";
    } else {
        if (!image.load_file(options.image, &error)) {
            std::cerr << "table_extract: " << error << "\n";
            return 1;
        }
    }
    if (options.has_image_base) {
        image.override_image_base(options.image_base);
        std::cout << "imagebase override: " << hex32(options.image_base) << "\n";
    }
    std::vector<te::Candidate> tables;
    if (!te::extract_tables(image, &tables, &error)) {
        std::cerr << "table_extract: " << error << "\n";
        return 1;
    }
    std::cout << "image: " << options.image
              << " (imagebase " << hex32(image.image_base())
              << ", " << image.sections().size() << " sections, "
              << (image.memory_layout() ? "memory-mapped" : "on-disk PE")
              << ")\n";
    std::cout << "tables: " << tables.size() << " complete (256/256, 256 distinct, 0 NULL)\n";
    for (const te::Candidate& c : tables) {
        std::cout << "  base " << hex32(c.base_rva)
                  << "  first " << hex32(c.handlers[0u])
                  << "  " << (c.idiom_backed ? "idiom+structural" : "structural")
                  << "\n";
    }
    if (!options.verify.empty()) {
        std::uint32_t expected_base = 0u;
        std::array<std::uint32_t, te::kSelectorCount> expected{};
        if (!te::load_map_expectation(options.verify, &expected_base, &expected, &error)) {
            std::cerr << "table_extract: " << error << "\n";
            return 1;
        }
        const te::Candidate* selected = nullptr;
        if (options.has_base) selected = te::select_base(tables, options.base);
        else selected = te::select_base(tables, expected_base);
        if (selected == nullptr) {
            std::cerr << "table_extract: no extracted table at expected base "
                      << hex32(expected_base) << "\n";
            return 1;
        }
        const te::VerifyReport report =
            te::compare_table(*selected, expected_base, expected);
        std::cout << "verify map: " << options.verify << "\n";
        std::cout << "  expected base " << hex32(expected_base)
                  << " / extracted base " << hex32(selected->base_rva) << "\n";
        std::cout << "  order-exact: " << report.order_matches << "/" << report.compared
                  << "  set-equal: " << report.set_matches << "/" << report.compared
                  << "  mismatches: " << report.mismatches << "\n";
        for (const auto& diff : report.first_diffs) {
            std::cout << "    selector " << diff.first << ": got "
                      << hex32(diff.second.first) << " expected "
                      << hex32(diff.second.second) << "\n";
        }
        if (!options.output.empty() &&
            !te::write_text_file(options.output, te::to_canonical_json(*selected), &error)) {
            std::cerr << "table_extract: " << error << "\n";
            return 1;
        }
        const bool ok = report.base_match && report.order_matches == te::kSelectorCount &&
                        report.set_matches == te::kSelectorCount;
        std::cout << (ok ? "VERIFY PASS" : "VERIFY FAIL") << "\n";
        return ok ? 0 : 1;
    }
    if (!options.output_dir.empty()) {
        if (!te::write_table_directory(tables, options.output_dir, &error)) {
            std::cerr << "table_extract: " << error << "\n";
            return 1;
        }
        std::cout << "wrote " << tables.size() << " tables to " << options.output_dir << "\n";
        return 0;
    }
    if (!options.output.empty()) {
        const te::Candidate* selected = nullptr;
        if (options.has_base) {
            selected = te::select_base(tables, options.base);
            if (selected == nullptr) {
                std::cerr << "table_extract: no table at requested base "
                          << hex32(options.base) << "\n";
                return 1;
            }
        } else if (tables.size() == 1u) {
            selected = &tables[0u];
        } else {
            std::cerr << "table_extract: ambiguous -- " << tables.size()
                      << " distinct tables found; use --base or --output-dir\n";
            return 1;
        }
        if (!te::write_text_file(options.output, te::to_canonical_json(*selected), &error)) {
            std::cerr << "table_extract: " << error << "\n";
            return 1;
        }
        std::cout << "wrote " << options.output << " (base " << hex32(selected->base_rva)
                  << ", 256 entries)\n";
    }
    return 0;
}
}
