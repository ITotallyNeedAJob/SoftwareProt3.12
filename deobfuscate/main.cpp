#include "bytecode_walker.hpp"
#include <cstdio>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
namespace deob {
int b01_main(int argc, char** argv);
int b02_main(int argc, char** argv);
int b312_main(int argc, char** argv);
}
namespace {
bool malformed_pe_selftest() {
    const std::string path =
        (std::filesystem::temp_directory_path() /
         "vmp311_selftest_malformed_pe.bin").string();
    std::string bytes(0x40u, '\0');
    bytes[0u] = 'M';
    bytes[1u] = 'Z';
    const std::uint32_t bad_lfanew = 0xFFFFFFF0u;
    for (unsigned int i = 0u; i < 4u; ++i) {
        bytes[0x3cu + i] = static_cast<char>((bad_lfanew >> (8u * i)) & 0xFFu);
    }
    {
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        if (!out) return false;
        out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        if (!out.good()) return false;
    }
    bool rejected = false;
    bool bounded_error = false;
    try {
        std::string error;
        b01::BytecodeWalker walker;
        rejected = !walker.load_image(path, &error);
        bounded_error = error == "missing PE signature" && error.size() < 128u;
    } catch (...) {
        std::remove(path.c_str());
        return false;
    }
    std::remove(path.c_str());
    return rejected && bounded_error;
}
}
int main(int argc, char** argv) {
    if (argc >= 2 && std::string(argv[1]) == "--selftest") {
        const bool ok = malformed_pe_selftest();
        std::printf("malformed-pe selftest: e_lfanew=0xFFFFFFF0 %s\n",
                    ok ? "clean-failure" : "FAILED");
        return ok ? 0 : 1;
    }
    if (argc < 2) {
        std::cerr << "usage: deobfuscate <decode|extract|deobfuscate312|--selftest> [options]\n";
        return 2;
    }
    const std::string command = argv[1];
    if (command == "decode") return deob::b01_main(argc - 1, argv + 1);
    if (command == "extract") return deob::b02_main(argc - 1, argv + 1);
    if (command == "deobfuscate312") return deob::b312_main(argc - 1, argv + 1);
    std::cerr << "deobfuscate: unknown subcommand: " << command << "\n";
    return 2;
}
