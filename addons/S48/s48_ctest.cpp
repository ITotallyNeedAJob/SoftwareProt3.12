#include "s48_inventory.hpp"
#include <array>
#include <cstdio>
#include <fstream>
#include <cstring>
using namespace vmp311::s48;
namespace {
int g_bad = 0;
void check(bool condition, const char* what) {
    if (!condition) { std::printf("bad: %s\n", what); ++g_bad; }
}
void put(std::vector<std::uint8_t>& image, std::uint32_t rva,
         const std::uint8_t* bytes, std::size_t len) {
    const std::size_t at = static_cast<std::size_t>(rva);
    if (at <= image.size() && len <= image.size() - at) {
        std::memcpy(image.data() + at, bytes, len);
    }
}
void put_u32(std::vector<std::uint8_t>& image, std::uint32_t rva, std::uint32_t value) {
    const std::size_t at = static_cast<std::size_t>(rva);
    if (at + 4u > image.size()) return;
    for (unsigned i = 0u; i < 4u; ++i) {
        image[at + i] = static_cast<std::uint8_t>(value >> (8u * i));
    }
}
std::array<std::uint32_t, 256> slice_table(const std::array<std::uint32_t, 256>& base,
                                           const std::array<std::uint32_t, 256>& t0) {
    std::array<std::uint32_t, 256> out{};
    for (std::size_t i = 0u; i < out.size(); ++i) {
        out[i] = (base[i] >> 8) ^ t0[base[i] & 0xFFu];
    }
    return out;
}
void fill_crc_tables(std::vector<std::uint8_t>& image) {
    std::array<std::uint32_t, 256> t0{};
    for (std::uint32_t i = 0u; i < 256u; ++i) t0[i] = crc32_entry(i);
    const std::array<std::uint32_t, 256> t1 = slice_table(t0, t0);
    const std::array<std::uint32_t, 256> t2 = slice_table(t1, t0);
    const std::array<std::uint32_t, 256> t3 = slice_table(t2, t0);
    const std::array<std::array<std::uint32_t, 256>, 4> all{{t0, t1, t2, t3}};
    for (unsigned k = 0u; k < 4u; ++k) {
        const std::uint32_t base = 0xB24508u + 0x400u * k;
        for (std::size_t i = 0u; i < 256u; ++i) {
            put_u32(image, base + static_cast<std::uint32_t>(4u * i), all[k][i]);
        }
    }
}
std::vector<std::uint8_t> make_image() {
    std::vector<std::uint8_t> image(0x05610000u, 0u);
    for (const Row& r : rows()) {
        if (r.bytes != nullptr && r.len != 0u) put(image, r.rva, r.bytes, r.len);
    }
    fill_crc_tables(image);
    return image;
}
std::size_t dr_pattern_count(const std::uint8_t* image, std::size_t size) {
    std::size_t found = 0u;
    for (std::size_t i = 0u; i + 3u <= size; ++i) {
        if (image[i] == 0x0Fu && (image[i + 1u] == 0x21u || image[i + 1u] == 0x23u) &&
            image[i + 2u] >= 0xC0u) ++found;
    }
    return found;
}
void verify_real(const std::vector<std::uint8_t>& image) {
    std::vector<Result> results;
    std::string err;
    check(verify_all(image.data(), image.size(), &results, &err), ("real verify: " + err).c_str());
    check(results.size() == row_count(), "real result count");
    check(verify_integrity(image.data(), image.size()), "real integrity model");
    check(dr_pattern_count(image.data(), image.size()) == 608u, "S16 DR pattern count");
    const char* const absent[] = {
        "CheckRemoteDebuggerPresent", "OutputDebugString", "GetThreadContext",
        "NtGetContextThread", "SetThreadContext", "NtSetContextThread",
        "INT 2D", "FindWindow", "VMXh", "VMwareVMware", "Microsoft Hv"
    };
    for (const char* needle : absent) {
        check(scan_count(image.data(), image.size(),
              reinterpret_cast<const std::uint8_t*>(needle), std::strlen(needle)) == 0u,
              needle);
    }
}
}
int main(int argc, char** argv) {
    const std::vector<std::uint8_t> image = make_image();
    check(row_count() == 74u, "74 inventory rows");
    check(negatives().size() == 11u, "11 negative checks");
    std::vector<Result> results;
    std::string err;
    check(verify_all(image.data(), image.size(), &results, &err), ("synthetic verify: " + err).c_str());
    check(results.size() == row_count(), "synthetic result count");
    unsigned confirmed = 0u, absent = 0u, unresolved = 0u, behavioral = 0u;
    for (const Result& r : results) {
        if (r.verdict == Verdict::Confirmed) ++confirmed;
        else if (r.verdict == Verdict::Absent) ++absent;
        else if (r.verdict == Verdict::Unresolved) ++unresolved;
        else ++behavioral;
        check(r.present, r.id);
    }
    check(confirmed == 42u, "42 confirmed");
    check(absent == 4u, "4 absent");
    check(unresolved == 23u, "23 unresolved");
    check(behavioral == 5u, "5 behavioral");
    const char* const families[] = {
        "IsDebuggerPresent", "NtQueryInformationProcess", "DR read", "heap flags",
        "timing", "INT3 and INT2D", "FindWindow", "virtualization artifacts",
        "CRC and integrity", "target arrival"
    };
    for (const char* family : families) {
        bool seen = false;
        for (const Result& r : results) {
            if (std::strcmp(r.family, family) == 0) seen = true;
        }
        check(seen, family);
    }
    check(find_row("S48-D01a") != nullptr, "D01a present");
    check(find_row("S48-FW01")->verdict == Verdict::Absent, "FindWindow absent");
    check(find_row("S48-RP03")->verdict == Verdict::Unresolved, "RP03 unresolved");
    check(find_row("S48-I15")->verdict == Verdict::Unresolved, "native CRC unresolved");
    check(find_row("missing") == nullptr, "unknown row rejected");
    check(verify_dr_model(), "DR model");
    check(verify_heap_offsets(), "heap offsets");
    check(verify_exception_policy(), "exception policy");
    check(verify_timing_sources(), "timing sources");
    check(verify_redpill_model(), "red-pill model");
    check(verify_startup_tree(), "startup tree");
    check(verify_integrity(image.data(), image.size()), "synthetic integrity model");
    std::vector<Result> truncated;
    check(!verify_all(image.data(), 0x1000u, &truncated, &err), "truncated image rejected");
    check(image_eq(image.data(), image.size(), 0u, image.data(), 0u), "zero-length match");
    if (argc > 1) {
        std::ifstream file(argv[1], std::ios::binary);
        if (file.good()) {
            file.seekg(0, std::ios::end);
            const std::streamoff raw = file.tellg();
            if (raw > 0) {
                file.seekg(0, std::ios::beg);
                std::vector<std::uint8_t> real(static_cast<std::size_t>(raw));
                file.read(reinterpret_cast<char*>(real.data()), static_cast<std::streamsize>(real.size()));
                if (static_cast<std::size_t>(file.gcount()) == real.size()) verify_real(real);
                else check(false, "read image");
            } else {
                check(false, "image size");
            }
        } else {
            check(false, "open image");
        }
    }
    std::printf("s48: %d failure(s)\n", g_bad);
    return g_bad == 0 ? 0 : 1;
}
