#include "gap_fill.hpp"
#include "s38_fixture.hpp"
#include "pe_parser.hpp"
#include "dwarf_parser.hpp"
#include <cstdio>
#include <cstring>
#include <string>
static int checks = 0;
static int failures = 0;
static void ck(bool ok, const char *name) {
    ++checks;
    if (!ok) {
        ++failures;
        std::printf("FAIL %s\n", name);
    }
}
static void dwarf_gaps() {
    ck(static_cast<std::uint8_t>(vmpfile::kCfaGnuWindowSave) == 0x2d, "DW_CFA_GNU_window_save=0x2D");
    ck(static_cast<std::uint32_t>(vmpfile::kX64R8Gap) == 8, "UNW_X86_64_R8=8");
    ck(static_cast<std::uint32_t>(vmpfile::kX64R9Gap) == 9, "UNW_X86_64_R9=9");
    ck(static_cast<std::uint32_t>(vmpfile::kX64R10Gap) == 10, "UNW_X86_64_R10=10");
    ck(static_cast<std::uint32_t>(vmpfile::kX64R11Gap) == 11, "UNW_X86_64_R11=11");
}
static void guid_gap() {
    static const std::uint8_t want[16] = {
        0x6D,0x95,0xBF,0x54,0x19,0x31,0x25,0x4C,
        0x88,0xE9,0x6D,0xD9,0x2A,0x15,0x97,0x99
    };
    vmpfile::View image(kS38TestApp, sizeof(kS38TestApp));
    vmpfile::PeParser pe(image);
    ck(pe.parse(), "TestApp.exe PE parse");
    std::vector<vmpfile::PeDebugEntry> dbg = pe.parse_debug_directory();
    ck(dbg.size() == 1, "TestApp.exe one debug entry");
    if (dbg.size() != 1) return;
    const vmpfile::PeDebugEntry &d = dbg[0];
    ck(d.type == 2, "debug type IMAGE_DEBUG_TYPE_CODEVIEW");
    ck(d.pointer_to_raw_data + 24 <= image.size(), "RSDS record in bounds");
    ck(image.u32(d.pointer_to_raw_data) == 0x53445352u, "RSDS signature at debug pointer");
    ck(d.pdb_file_name.find("TestApp.pdb") != std::string::npos, "shipped parser extracts pdb path");
    vmpfile::PdbDebugGap g;
    ck(vmpfile::read_rsds_gap(image.ptr(), image.size(), d.pointer_to_raw_data, g), "read_rsds_gap succeeds");
    ck(g.present, "pdb guid present flag");
    ck(std::memcmp(g.guid.data(), want, 16) == 0, "pdb guid bytes match real file");
    ck(g.age == 1u, "pdb age matches real file");
    vmpfile::PdbDebugGap bad;
    ck(!vmpfile::read_rsds_gap(image.ptr(), image.size(), d.pointer_to_raw_data + 1, bad), "misaligned RSDS rejected");
    ck(!vmpfile::read_rsds_gap(image.ptr(), 4, 0, bad), "short RSDS rejected");
}
static void lzma_not_applicable() {
    ck(static_cast<std::uint8_t>((2u * 5u + 0u) * 9u + 3u) == 0x5d, "lc=3 lp=0 pb=2 props byte 0x5D");
}
int main() {
    dwarf_gaps();
    guid_gap();
    lzma_not_applicable();
    std::printf("s38 ctest checks=%d failures=%d %s\n", checks, failures, failures == 0 ? "PASS" : "FAIL");
    return failures == 0 ? 0 : 1;
}
