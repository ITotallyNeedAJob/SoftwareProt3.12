#include "v312_tables.hpp"
#include "unpacker_312.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
namespace v312 {
namespace {
std::uint16_t rd16(const std::uint8_t* p) noexcept {
return static_cast<std::uint16_t>(
static_cast<std::uint16_t>(p[0]) |
(static_cast<std::uint16_t>(p[1]) << 8u));
}
std::uint32_t rd32(const std::uint8_t* p) noexcept {
return static_cast<std::uint32_t>(p[0]) |
(static_cast<std::uint32_t>(p[1]) << 8u) |
(static_cast<std::uint32_t>(p[2]) << 16u) |
(static_cast<std::uint32_t>(p[3]) << 24u);
}
std::uint32_t rd32_at(const std::vector<std::uint8_t>& d, std::size_t off) noexcept {
return rd32(d.data() + off);
}
void wr32_at(std::vector<std::uint8_t>& d, std::size_t off, std::uint32_t v) noexcept {
d[off] = static_cast<std::uint8_t>(v & 0xffu);
d[off + 1u] = static_cast<std::uint8_t>((v >> 8u) & 0xffu);
d[off + 2u] = static_cast<std::uint8_t>((v >> 16u) & 0xffu);
d[off + 3u] = static_cast<std::uint8_t>((v >> 24u) & 0xffu);
}
std::uint32_t rotr32(std::uint32_t x, unsigned n) noexcept {
return (x >> n) | (x << (32u - n));
}
std::string hex_bytes(const std::uint8_t* data, std::size_t size) {
static const char* digits = "0123456789abcdef";
std::string out;
out.reserve(size * 2u);
for (std::size_t i = 0u; i < size; ++i) {
out.push_back(digits[data[i] >> 4u]);
out.push_back(digits[data[i] & 0x0fu]);
}
return out;
}
}
std::string hex32(std::uint32_t value) {
std::ostringstream out;
out << "0x" << std::hex << std::setfill('0') << std::setw(8) << value;
return out.str();
}
std::string sha256_hex(const std::uint8_t* data, std::size_t size) {
static constexpr std::uint32_t k[64u] = {
0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u,
0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u,
0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu,
0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u,
0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u,
0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u,
0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u,
0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u,
0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u};
std::uint32_t h[8u] = {0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u};
std::vector<std::uint8_t> message;
if (data != nullptr && size != 0u) message.assign(data, data + size);
const std::uint64_t bits = static_cast<std::uint64_t>(size) * 8u;
message.push_back(0x80u);
while (message.size() % 64u != 56u) message.push_back(0u);
for (int i = 7; i >= 0; --i) message.push_back(static_cast<std::uint8_t>(bits >> (i * 8)));
for (std::size_t offset = 0u; offset < message.size(); offset += 64u) {
std::uint32_t w[64u]{};
for (int i = 0; i < 16; ++i) {
const std::size_t p = offset + static_cast<std::size_t>(i) * 4u;
w[i] = (static_cast<std::uint32_t>(message[p]) << 24u) |
(static_cast<std::uint32_t>(message[p + 1u]) << 16u) |
(static_cast<std::uint32_t>(message[p + 2u]) << 8u) |
static_cast<std::uint32_t>(message[p + 3u]);
}
for (int i = 16; i < 64; ++i) {
const std::uint32_t s0 = rotr32(w[i - 15u], 7u) ^ rotr32(w[i - 15u], 18u) ^ (w[i - 15u] >> 3u);
const std::uint32_t s1 = rotr32(w[i - 2u], 17u) ^ rotr32(w[i - 2u], 19u) ^ (w[i - 2u] >> 10u);
w[i] = w[i - 16u] + s0 + w[i - 7u] + s1;
}
std::uint32_t a = h[0u], b = h[1u], c = h[2u], d = h[3u];
std::uint32_t e = h[4u], f = h[5u], g = h[6u], hh = h[7u];
for (int i = 0; i < 64; ++i) {
const std::uint32_t s1 = rotr32(e, 6u) ^ rotr32(e, 11u) ^ rotr32(e, 25u);
const std::uint32_t choice = (e & f) ^ (~e & g);
const std::uint32_t t1 = hh + s1 + choice + k[i] + w[i];
const std::uint32_t s0 = rotr32(a, 2u) ^ rotr32(a, 13u) ^ rotr32(a, 22u);
const std::uint32_t majority = (a & b) ^ (a & c) ^ (b & c);
const std::uint32_t t2 = s0 + majority;
hh = g;
g = f;
f = e;
e = d + t1;
d = c;
c = b;
b = a;
a = t1 + t2;
}
h[0u] += a;
h[1u] += b;
h[2u] += c;
h[3u] += d;
h[4u] += e;
h[5u] += f;
h[6u] += g;
h[7u] += hh;
}
std::uint8_t digest[32u]{};
for (int i = 0; i < 8; ++i) {
digest[static_cast<std::size_t>(i) * 4u] = static_cast<std::uint8_t>(h[i] >> 24u);
digest[static_cast<std::size_t>(i) * 4u + 1u] = static_cast<std::uint8_t>(h[i] >> 16u);
digest[static_cast<std::size_t>(i) * 4u + 2u] = static_cast<std::uint8_t>(h[i] >> 8u);
digest[static_cast<std::size_t>(i) * 4u + 3u] = static_cast<std::uint8_t>(h[i]);
}
return hex_bytes(digest, 32u);
}
bool read_binary_file(const std::string& path, std::vector<std::uint8_t>* out,
std::string* error) {
if (out == nullptr) {
if (error != nullptr) *error = "null output buffer";
return false;
}
std::ifstream in(path, std::ios::binary);
if (!in) {
if (error != nullptr) *error = "cannot open file: " + path;
return false;
}
in.seekg(0, std::ios::end);
const std::streamoff end = in.tellg();
if (end < 0) {
if (error != nullptr) *error = "cannot size file: " + path;
return false;
}
in.seekg(0, std::ios::beg);
out->assign(static_cast<std::size_t>(end), 0u);
if (end > 0) {
in.read(reinterpret_cast<char*>(out->data()), end);
if (!in) {
if (error != nullptr) *error = "cannot read file: " + path;
return false;
}
}
return true;
}
const char* section_of_rva(std::uint32_t rva) noexcept {
if (rva_in_text(rva)) return ".text";
if (rva >= 0x9000u && rva - 0x9000u < 0x3128u) return ".rdata";
if (rva >= 0xd000u && rva - 0xd000u < 0x2d20u) return ".data";
if (rva_in_vmp0(rva)) return ".vmp0";
if (rva >= 0x120000u && rva - 0x120000u < 0x34u) return ".vmp1";
if (rva_in_vmp2(rva)) return ".vmp2";
if (rva >= 0x1f9000u && rva - 0x1f9000u < 0x4eau) return ".rsrc";
if (rva >= 0x1fa000u && rva - 0x1fa000u < 0x78u) return ".reloc";
return "other";
}
bool rva_in_text(std::uint32_t rva) noexcept {
return rva >= 0x1000u && rva - 0x1000u < 0x764cu;
}
bool rva_in_vmp0(std::uint32_t rva) noexcept {
return rva >= 0x10000u && rva - 0x10000u < 0x10fe2bu;
}
bool rva_in_vmp2(std::uint32_t rva) noexcept {
return rva >= 0x121000u && rva - 0x121000u < 0xd75f8u;
}
bool rva_in_exec_band(std::uint32_t rva) noexcept {
return rva_in_text(rva) || rva_in_vmp0(rva) || rva_in_vmp2(rva);
}
bool materialize_out_testapp(const std::string& path, MaterializedImage* out,
std::string* error) {
if (out == nullptr) {
if (error != nullptr) *error = "null materialized image target";
return false;
}
*out = MaterializedImage{};
std::vector<std::uint8_t> disk;
if (!read_binary_file(path, &disk, error)) return false;
out->disk_size = disk.size();
out->disk_sha256 = sha256_hex(disk.data(), disk.size());
if (disk.size() != kOutTestAppDiskSize) {
if (error != nullptr) *error = "artifact size mismatch: got " + std::to_string(disk.size()) + ", expected " + std::to_string(kOutTestAppDiskSize);
return false;
}
if (out->disk_sha256 != kOutTestAppDiskSha256) {
if (error != nullptr) *error = "artifact sha256 mismatch: " + out->disk_sha256;
return false;
}
if (disk[0] != 'M' || disk[1] != 'Z') {
if (error != nullptr) *error = "input is not a DOS/PE image";
return false;
}
const std::uint32_t pe_off = rd32_at(disk, 0x3cu);
if (static_cast<std::size_t>(pe_off) + 24u > disk.size() ||
disk[pe_off] != 'P' || disk[pe_off + 1u] != 'E' ||
disk[pe_off + 2u] != 0 || disk[pe_off + 3u] != 0) {
if (error != nullptr) *error = "missing PE signature";
return false;
}
const std::size_t coff = static_cast<std::size_t>(pe_off) + 4u;
const std::uint16_t machine = rd16(disk.data() + coff);
const std::uint16_t section_count = rd16(disk.data() + coff + 2u);
const std::uint16_t optional_size = rd16(disk.data() + coff + 16u);
const std::size_t optional = coff + 20u;
if (machine != 0x014cu) {
if (error != nullptr) *error = "artifact is not PE32 x86";
return false;
}
if (optional_size < 224u || optional + optional_size > disk.size()) {
if (error != nullptr) *error = "truncated optional header";
return false;
}
if (rd16(disk.data() + optional) != 0x10bu) {
if (error != nullptr) *error = "artifact is not PE32";
return false;
}
const std::uint32_t image_base = rd32_at(disk, optional + 0x1cu);
const std::uint32_t size_of_image = rd32_at(disk, optional + 0x38u);
const std::uint32_t size_of_headers = rd32_at(disk, optional + 0x3cu);
if (image_base != kImageBasePreferred || size_of_image != kOutTestAppImageSize ||
size_of_headers != kSizeOfHeaders || section_count != kSectionCount) {
if (error != nullptr) *error = "artifact PE header does not match embedded evidence";
return false;
}
const std::size_t section_table = optional + optional_size;
if (section_table + static_cast<std::size_t>(section_count) * 40u > disk.size()) {
if (error != nullptr) *error = "truncated section table";
return false;
}
out->sections.clear();
out->sections.reserve(section_count);
for (std::uint16_t i = 0u; i < section_count; ++i) {
const std::size_t s = section_table + static_cast<std::size_t>(i) * 40u;
SectionView view;
std::size_t name_len = 0u;
while (name_len < 8u && disk[s + name_len] != 0u) ++name_len;
view.name.assign(reinterpret_cast<const char*>(disk.data() + s), name_len);
view.vsize = rd32_at(disk, s + 8u);
view.rva = rd32_at(disk, s + 12u);
view.raw_size = rd32_at(disk, s + 16u);
view.raw_ptr = rd32_at(disk, s + 20u);
view.characteristics = rd32_at(disk, s + 36u);
const SectionBand& expected = kSections[i];
if (view.name != expected.name || view.rva != expected.rva ||
view.vsize != expected.vsize || view.raw_ptr != expected.raw_ptr ||
view.raw_size != expected.raw_size ||
view.characteristics != expected.characteristics) {
if (error != nullptr) *error = "artifact section layout does not match embedded evidence at index " + std::to_string(i);
return false;
}
out->sections.push_back(std::move(view));
}
out->image_base_preferred = image_base;
out->size_of_image = size_of_image;
std::vector<std::uint8_t> flat(size_of_image, 0u);
std::copy(disk.begin(), disk.begin() + static_cast<std::ptrdiff_t>(size_of_headers), flat.begin());
for (const SectionView& section : out->sections) {
if (section.raw_size == 0u) continue;
const std::uint64_t raw_end = static_cast<std::uint64_t>(section.raw_ptr) + section.raw_size;
const std::uint64_t rva_end = static_cast<std::uint64_t>(section.rva) + section.raw_size;
if (raw_end > disk.size() || rva_end > flat.size()) {
if (error != nullptr) *error = "section raw range outside artifact: " + section.name;
return false;
}
std::copy(disk.begin() + static_cast<std::ptrdiff_t>(section.raw_ptr),
disk.begin() + static_cast<std::ptrdiff_t>(raw_end),
flat.begin() + static_cast<std::ptrdiff_t>(section.rva));
}
const std::uint8_t* payload = disk.data() + kPayloadFileOff;
const std::size_t payload_size = disk.size() - kPayloadFileOff;
for (std::uint32_t i = 0u; i < kStreamCount; ++i) {
const StreamSpec& spec = kStreams[i];
if (static_cast<std::uint64_t>(kPayloadFileOff) + spec.payload_rel_off != spec.file_off ||
spec.stream_rva != kPayloadRva + spec.payload_rel_off) {
if (error != nullptr) *error = "embedded stream table inconsistency";
return false;
}
std::vector<std::uint8_t> decoded;
std::size_t consumed = 0u;
std::string lzma_error;
const std::size_t max_out = static_cast<std::size_t>(spec.out_len) + 0x4000u;
if (!vmp311::unpack312::unpack_section(payload, payload_size, spec.payload_rel_off,
decoded, max_out, &consumed, &lzma_error)) {
if (error != nullptr) *error = std::string("stream decode failed for ") + spec.name + ": " + lzma_error;
return false;
}
if (decoded.size() != spec.out_len) {
if (error != nullptr) *error = std::string("stream length mismatch for ") + spec.name + ": got " + std::to_string(decoded.size());
return false;
}
out->stream_out_len[i] = static_cast<std::uint32_t>(decoded.size());
out->stream_consumed[i] = static_cast<std::uint32_t>(consumed);
if (spec.mapped) {
if (static_cast<std::uint64_t>(spec.dst_rva) + spec.dst_vsize > flat.size()) {
if (error != nullptr) *error = std::string("stream destination outside image for ") + spec.name;
return false;
}
const std::size_t n = std::min<std::size_t>(decoded.size(), spec.dst_vsize);
std::copy(decoded.begin(), decoded.begin() + static_cast<std::ptrdiff_t>(n),
flat.begin() + static_cast<std::ptrdiff_t>(spec.dst_rva));
}
}
std::size_t pos = kRelocDirRva;
const std::size_t reloc_end = static_cast<std::size_t>(kRelocDirRva) + kRelocDirSize;
if (reloc_end > flat.size()) {
if (error != nullptr) *error = "relocation directory outside image";
return false;
}
std::uint32_t applied = 0u;
while (pos + 8u <= reloc_end) {
const std::uint32_t page = rd32_at(flat, pos);
const std::uint32_t block = rd32_at(flat, pos + 4u);
if (block < 8u || pos + block > reloc_end) {
if (error != nullptr) *error = "invalid relocation block";
return false;
}
for (std::size_t e = pos + 8u; e + 2u <= pos + block; e += 2u) {
const std::uint16_t entry = rd16(flat.data() + e);
const std::uint16_t type = static_cast<std::uint16_t>(entry >> 12u);
if (type == 0u) continue;
if (type != 3u) {
if (error != nullptr) *error = "unsupported relocation type";
return false;
}
const std::uint32_t target = page + static_cast<std::uint32_t>(entry & 0x0fffu);
if (static_cast<std::size_t>(target) + 4u > flat.size()) {
if (error != nullptr) *error = "relocation target outside image";
return false;
}
const std::uint32_t value = rd32_at(flat, target) + kRelocDelta;
wr32_at(flat, target, value);
++applied;
}
pos += block;
}
if (applied != kExpectedRelocCount) {
if (error != nullptr) *error = "relocation count mismatch: applied " + std::to_string(applied);
return false;
}
out->relocs_applied = applied;
out->flat_sha256 = sha256_hex(flat.data(), flat.size());
if (out->flat_sha256 != kOutTestAppFlatSha256) {
if (error != nullptr) *error = "materialized flat sha256 mismatch: " + out->flat_sha256;
return false;
}
out->bytes = std::move(flat);
return true;
}
std::vector<std::uint32_t> scan_table_candidates(const MaterializedImage& image) {
std::vector<std::uint32_t> candidates;
const std::vector<std::uint8_t>& bytes = image.bytes;
if (bytes.size() < kTableBytes) return candidates;
const std::size_t limit = bytes.size() - kTableBytes + 1u;
for (std::size_t t = 0u; t < limit; ++t) {
const std::uint8_t* p = bytes.data() + t;
const std::uint32_t first = (static_cast<std::uint32_t>(t) + rd32(p)) & 0xffffffffu;
if (!rva_in_exec_band(first)) continue;
std::array<std::uint32_t, kSelectorCount> targets{};
bool ok = true;
bool duplicate = false;
for (std::size_t i = 0u; i < kSelectorCount; ++i) {
const std::uint32_t h = (static_cast<std::uint32_t>(t) + rd32(p + i * 4u)) & 0xffffffffu;
if (!rva_in_exec_band(h)) {
ok = false;
break;
}
for (std::size_t j = 0u; j < i; ++j) {
if (targets[j] == h) {
duplicate = true;
break;
}
}
if (duplicate) {
ok = false;
break;
}
targets[i] = h;
}
if (!ok) continue;
candidates.push_back(static_cast<std::uint32_t>(t));
}
return candidates;
}
bool validate_table_at(const MaterializedImage& image, std::uint32_t base_rva,
int interp, V312Table* out, std::string* error) {
if (out == nullptr) {
if (error != nullptr) *error = "null table target";
return false;
}
*out = V312Table{};
if (static_cast<std::uint64_t>(base_rva) + kTableBytes > image.bytes.size()) {
if (error != nullptr) *error = "table base outside image: " + hex32(base_rva);
return false;
}
V312Table table;
table.interp = interp;
table.table_rva = base_rva;
table.section = section_of_rva(base_rva);
const std::uint8_t* p = image.bytes.data() + base_rva;
for (std::size_t i = 0u; i < kSelectorCount; ++i) {
const std::uint32_t entry = rd32(p + i * 4u);
table.entries[i] = entry;
table.handlers[i] = (base_rva + entry) & 0xffffffffu;
table.null_entries += (entry == 0u || table.handlers[i] == 0u) ? 1u : 0u;
const char* sec = section_of_rva(table.handlers[i]);
if (std::string(sec) == ".text") ++table.handler_sections[0u];
else if (std::string(sec) == ".vmp0") ++table.handler_sections[1u];
else if (std::string(sec) == ".vmp2") ++table.handler_sections[2u];
else ++table.handler_sections[3u];
}
std::array<std::uint32_t, kSelectorCount> sorted = table.handlers;
std::sort(sorted.begin(), sorted.end());
table.distinct_handlers = static_cast<std::uint32_t>(
std::unique(sorted.begin(), sorted.end()) - sorted.begin());
table.sha256 = sha256_hex(p, kTableBytes);
bool ok = true;
if (table.distinct_handlers != kSelectorCount) ok = false;
if (table.null_entries != 0u) ok = false;
if (interp == 1) {
if (base_rva != kTable1Rva || table.section != ".vmp0") ok = false;
if (table.handler_sections[0u] != 1u || table.handler_sections[1u] != 255u ||
table.handler_sections[2u] != 0u || table.handler_sections[3u] != 0u) ok = false;
if (table.handlers[0u] != kTable1FirstHandler ||
table.handlers[255u] != kTable1LastHandler) ok = false;
if (table.handlers[kTable1TextHandlerOpcode] != kTable1TextHandlerRva) ok = false;
if (table.sha256 != kTable1Sha256) ok = false;
} else if (interp == 2) {
if (base_rva != kTable2Rva || table.section != ".vmp2") ok = false;
if (table.handler_sections[0u] != 0u || table.handler_sections[1u] != 0u ||
table.handler_sections[2u] != 256u || table.handler_sections[3u] != 0u) ok = false;
if (table.handlers[0u] != kTable2FirstHandler ||
table.handlers[255u] != kTable2LastHandler) ok = false;
if (table.sha256 != kTable2Sha256) ok = false;
} else {
ok = false;
}
if (!ok) {
if (error != nullptr) *error = "table at " + hex32(base_rva) + " failed artifact evidence validation";
return false;
}
table.loaded = true;
table.evidence_matched = true;
*out = std::move(table);
return true;
}
bool extract_tables_v312(const MaterializedImage& image, TableSet* out,
std::string* error) {
if (out == nullptr) {
if (error != nullptr) *error = "null table set target";
return false;
}
*out = TableSet{};
out->scan_candidates = scan_table_candidates(image);
if (out->scan_candidates.empty()) {
if (error != nullptr) *error = "no complete 256-entry self-relative table found";
return false;
}
if (out->scan_candidates.size() != 2u) {
if (error != nullptr) *error = "expected 2 complete 256-entry tables, found " + std::to_string(out->scan_candidates.size());
return false;
}
if (out->scan_candidates[0u] != kTable1Rva || out->scan_candidates[1u] != kTable2Rva) {
if (error != nullptr) *error = "scanned table bases do not match embedded artifact evidence";
return false;
}
V312Table t1;
V312Table t2;
if (!validate_table_at(image, kTable1Rva, 1, &t1, error)) return false;
if (!validate_table_at(image, kTable2Rva, 2, &t2, error)) return false;
out->tables[0u] = std::move(t1);
out->tables[1u] = std::move(t2);
out->total_entries = kSelectorCount * 2u;
out->loaded = true;
return true;
}
}
