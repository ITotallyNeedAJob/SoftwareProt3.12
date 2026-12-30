#include "pack.hpp"
#include "s20_fixtures.hpp"
#include <cstring>
#include <iostream>
using namespace vmp311::packer;
namespace {
int bad(const std::string& m) {
    std::cerr << "FAIL " << m << "\n";
    return 1;
}
std::vector<std::uint8_t> take(const std::vector<std::uint8_t>& v, std::uint64_t off, std::size_t n) {
    if (off > v.size() || n > v.size() - static_cast<std::size_t>(off)) return {};
    return std::vector<std::uint8_t>(v.begin() + static_cast<std::ptrdiff_t>(off), v.begin() + static_cast<std::ptrdiff_t>(off) + static_cast<std::ptrdiff_t>(n));
}
bool same(const std::vector<std::uint8_t>& a, const std::vector<std::uint8_t>& b) {
    return a.size() == b.size() && (a.empty() || std::memcmp(a.data(), b.data(), a.size()) == 0);
}
std::vector<std::uint8_t> decrypt_slice(const std::vector<std::uint8_t>& cipher, const std::vector<std::uint8_t>& key, std::uint64_t coff, std::uint64_t koff, std::size_t n) {
    std::vector<std::uint8_t> c = take(cipher, coff, n);
    std::vector<std::uint8_t> k = take(key, koff, n);
    if (c.size() != n || k.size() != n) return {};
    for (std::size_t i = 0u; i < n; ++i) c[i] = static_cast<std::uint8_t>(c[i] ^ k[i]);
    return c;
}
}
int main(int argc, char** argv) {
    if (argc < 2) return bad("missing test name");
    const std::string test = argv[1];
    std::string err;
    if (test == "artifact") {
        const std::vector<std::uint8_t>& exe = vmpfix::s20_exe();
        const std::vector<std::uint8_t>& key = vmpfix::s20_key();
        if (key.size() != evidence_keystream_size()) return bad("keystream size");
        PeInfo pe;
        if (!parse_pe(exe, pe, &err)) return bad(err);
        VariantSpec spec;
        std::vector<SectionSpec> sections;
        if (!build_artifact_spec(pe, spec, sections, &err)) return bad(err);
        const std::vector<XutAnchor> anchors = evidence_anchors();
        std::vector<PayloadRegion> regions;
        std::uint64_t total = 0u;
        for (const XutAnchor& a : anchors) {
            if (!anchored_decrypt_ok(exe, key, a, &err)) return bad(err);
            const std::vector<std::uint8_t> plaintext = decrypt_slice(exe, key, a.cipher_file_offset, a.key_offset, a.size);
            if (plaintext.size() != a.size) return bad("image slice");
            std::array<std::uint8_t, 32u> digest{};
            sha256(plaintext.data(), plaintext.size(), digest);
            if (hex_string(digest) != std::string(a.sha256)) return bad("plaintext digest");
            regions.push_back(PayloadRegion{a.cipher_file_offset, a.plaintext_rva, a.key_offset, RegionKind::Encrypted, plaintext});
            total += a.size;
        }
        std::vector<std::uint8_t> packed = exe;
        if (!emit_payload(packed, spec, regions, key, &err)) return bad(err);
        for (const PayloadRegion& r : regions) {
            const std::vector<std::uint8_t> original_cipher = take(exe, r.file_offset, r.bytes.size());
            const std::vector<std::uint8_t> emitted_cipher = take(packed, r.file_offset, r.bytes.size());
            if (!same(original_cipher, emitted_cipher)) return bad("cipher mismatch");
        }
        std::cout << "artifact_sections " << regions.size() << " encrypted_bytes " << total << " cipher_exact " << total << "\n";
        std::vector<std::uint8_t> image_out(static_cast<std::size_t>(spec.size_of_image), 0u);
        if (!materialize_sections(packed, spec, regions, key, image_out, &err)) return bad(err);
        std::uint64_t roundtrip = 0u;
        for (const PayloadRegion& r : regions) {
            const std::vector<std::uint8_t> recovered = take(image_out, r.dest_rva, r.bytes.size());
            if (!same(recovered, r.bytes)) return bad("roundtrip mismatch");
            std::array<std::uint8_t, 32u> digest{};
            sha256(recovered.data(), recovered.size(), digest);
            std::cout << "rva 0x" << std::hex << r.dest_rva << std::dec << " bytes " << r.bytes.size() << " sha256 " << hex_string(digest) << "\n";
            roundtrip += recovered.size();
        }
        std::cout << "artifact_roundtrip_bytes " << roundtrip << " PASS\n";
        return 0;
    }
    if (test == "arbitrary") {
        const std::vector<std::uint8_t>& input = vmpfix::s20_selftest();
        const std::vector<std::uint8_t>& key = vmpfix::s20_key();
        if (key.size() != evidence_keystream_size()) return bad("keystream size");
        PeInfo pe;
        if (!parse_pe(input, pe, &err)) return bad(err);
        const SectionSpec* target = nullptr;
        for (std::uint32_t i = 0u; i < pe.section_count; ++i) {
            if (pe.sections[i].raw_size != 0u && pe.sections[i].virtual_size != 0u) {
                target = &pe.sections[i];
                break;
            }
        }
        if (target == nullptr) return bad("no raw section to pack");
        const std::vector<std::uint8_t> plaintext = take(input, target->raw_ptr, target->raw_size);
        if (plaintext.size() != target->raw_size) return bad("plaintext slice");
        const std::vector<std::uint8_t> compressed = rle_compress(plaintext);
        VariantSpec spec;
        std::vector<SectionSpec> sections;
        std::uint32_t dest_rva = 0u;
        std::uint32_t payload_raw_ptr = 0u;
        std::uint32_t region_delta = 0u;
        if (!build_arbitrary_spec(pe, plaintext.size(), compressed.size(), input.size(), spec, sections, dest_rva, payload_raw_ptr, region_delta, &err)) return bad(err);
        const SectionSpec* payload = find_section(spec, spec.payload_name);
        if (payload == nullptr) return bad("payload missing");
        std::vector<std::uint8_t> packed = input;
        packed.resize(static_cast<std::size_t>(payload->raw_ptr) + payload->raw_size, 0u);
        if (!apply_header_fixes(packed, pe, spec, sections, &err)) return bad(err);
        const std::vector<XutAnchor> anchors = evidence_anchors();
        const std::vector<PayloadRegion> regions = {PayloadRegion{payload_raw_ptr + region_delta, dest_rva, anchors[0].key_offset, RegionKind::Encrypted, compressed}};
        if (!emit_payload(packed, spec, regions, key, &err)) return bad(err);
        PeInfo reparsed;
        if (!parse_pe(packed, reparsed, &err)) return bad(err);
        if (reparsed.section_count != pe.section_count + 2u) return bad("section count");
        if (reparsed.size_of_image != spec.size_of_image) return bad("size of image");
        if (payload->raw_ptr > packed.size() || payload->raw_size > packed.size() - payload->raw_ptr) return bad("payload bounds");
        std::vector<std::uint8_t> image_out(static_cast<std::size_t>(spec.size_of_image), 0u);
        if (!materialize_sections(packed, spec, regions, key, image_out, &err)) return bad(err);
        const std::vector<std::uint8_t> recovered_stream = take(image_out, dest_rva, compressed.size());
        std::vector<std::uint8_t> recovered;
        if (!rle_decompress(recovered_stream, plaintext.size(), recovered, &err)) return bad(err);
        if (!same(recovered, plaintext)) return bad("decompressed mismatch");
        std::array<std::uint8_t, 32u> a{};
        std::array<std::uint8_t, 32u> b{};
        sha256(plaintext.data(), plaintext.size(), a);
        sha256(recovered.data(), recovered.size(), b);
        std::cout << "input " << target->name << " plaintext_bytes " << plaintext.size() << " compressed_bytes " << compressed.size() << " key_offset 0x" << std::hex << anchors[0].key_offset << " region_delta 0x" << region_delta << " dest_rva 0x" << dest_rva << " payload_raw_ptr 0x" << payload_raw_ptr << std::dec << "\n";
        std::cout << "sections " << pe.section_count << " to " << reparsed.section_count << " size_of_image 0x" << std::hex << pe.size_of_image << " to 0x" << reparsed.size_of_image << std::dec << "\n";
        std::cout << "sha256_original " << hex_string(a) << "\nsha256_recovered " << hex_string(b) << "\narbitrary_roundtrip_bytes " << recovered.size() << " PASS\n";
        return 0;
    }
    if (test == "fail_closed") {
        std::vector<std::uint8_t> junk(0x100u, 0u);
        PeInfo junk_pe;
        if (parse_pe(junk, junk_pe, &err)) return bad("accepted junk PE");
        const std::vector<std::uint8_t>& input = vmpfix::s20_selftest();
        PeInfo pe;
        if (!parse_pe(input, pe, &err)) return bad(err);
        VariantSpec spec;
        std::vector<SectionSpec> sections;
        if (build_artifact_spec(pe, spec, sections, &err)) return bad("accepted missing payload");
        VariantSpec arbitrary;
        std::vector<SectionSpec> arbitrary_sections;
        std::uint32_t d = 0u;
        std::uint32_t p = 0u;
        std::uint32_t delta = 0u;
        if (!build_arbitrary_spec(pe, 16u, 8u, input.size(), arbitrary, arbitrary_sections, d, p, delta, &err)) return bad(err);
        const SectionSpec* payload = find_section(arbitrary, arbitrary.payload_name);
        if (payload == nullptr) return bad("payload missing");
        std::vector<std::uint8_t> packed(input.size() + payload->raw_size, 0u);
        const std::vector<std::uint8_t> key(static_cast<std::size_t>(evidence_keystream_size()), 0u);
        const std::vector<PayloadRegion> outside = {PayloadRegion{0u, d, 0u, RegionKind::Encrypted, std::vector<std::uint8_t>(8u, 0u)}};
        if (emit_payload(packed, arbitrary, outside, key, &err)) return bad("accepted region outside payload");
        std::cout << "fail_closed_checks 3 PASS\n";
        return 0;
    }
    return bad("unknown test");
}
