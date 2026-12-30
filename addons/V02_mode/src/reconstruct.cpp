#include "reconstruct.hpp"
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <limits>
#include <string>
#include <vector>
namespace v02 {
namespace {
bool fail(const char* text, std::string* err) {
if (err != nullptr) *err = text;
return false;
}
std::uint16_t u16(const std::vector<std::uint8_t>& b, std::size_t o) {
return static_cast<std::uint16_t>(static_cast<std::uint16_t>(b[o]) |
(static_cast<std::uint16_t>(b[o + 1u]) << 8u));
}
std::uint32_t u32(const std::vector<std::uint8_t>& b, std::size_t o) {
return static_cast<std::uint32_t>(b[o]) |
(static_cast<std::uint32_t>(b[o + 1u]) << 8u) |
(static_cast<std::uint32_t>(b[o + 2u]) << 16u) |
(static_cast<std::uint32_t>(b[o + 3u]) << 24u);
}
void s16(std::vector<std::uint8_t>& b, std::size_t o, std::uint16_t v) {
b[o] = static_cast<std::uint8_t>(v & 0xffu);
b[o + 1u] = static_cast<std::uint8_t>((v >> 8u) & 0xffu);
}
void s32(std::vector<std::uint8_t>& b, std::size_t o, std::uint32_t v) {
for (std::size_t i = 0u; i < 4u; ++i)
b[o + i] = static_cast<std::uint8_t>((v >> (8u * i)) & 0xffu);
}
std::uint64_t align_up(std::uint64_t value, std::uint64_t alignment) {
const std::uint64_t mask = ~(alignment - 1ull);
return (value + alignment - 1ull) & mask;
}
bool write_all(const std::string& path, const std::vector<std::uint8_t>& data) {
std::ofstream out(path, std::ios::binary | std::ios::trunc);
if (!out) return false;
if (!data.empty())
out.write(reinterpret_cast<const char*>(data.data()),
static_cast<std::streamsize>(data.size()));
out.flush();
return static_cast<bool>(out);
}
}
bool parse_pe(const std::vector<std::uint8_t>& image, PeInfo* info, std::string* err) {
if (image.size() < 64u) return fail("file smaller than dos header", err);
if (image[0u] != 0x4du || image[1u] != 0x5au)
return fail("missing mz signature", err);
const std::uint32_t lfa = u32(image, 0x3cu);
if (lfa < 0x40u) return fail("lfanew below dos header", err);
if (static_cast<std::uint64_t>(lfa) + 24u > static_cast<std::uint64_t>(image.size()))
return fail("pe header out of bounds", err);
const std::size_t pe = static_cast<std::size_t>(lfa);
if (u32(image, pe) != 0x00004550u) return fail("missing pe signature", err);
const std::uint16_t nsec = u16(image, pe + 6u);
if (nsec == 0u || nsec > 96u) return fail("section count out of range", err);
const std::uint16_t opt = u16(image, pe + 20u);
if (opt < 2u || static_cast<std::uint64_t>(opt) + 24u >
static_cast<std::uint64_t>(image.size()) - lfa)
return fail("optional header out of bounds", err);
const std::uint16_t magic = u16(image, pe + 24u);
if (magic != 0x010bu && magic != 0x020bu)
return fail("unknown optional header magic", err);
const std::uint16_t need = (magic == 0x020bu) ? 112u : 96u;
if (opt < need) return fail("optional header too short", err);
const std::uint64_t sec_off = static_cast<std::uint64_t>(pe) + 24u + opt;
if (sec_off > static_cast<std::uint64_t>(image.size()) ||
40ull * nsec > static_cast<std::uint64_t>(image.size()) - sec_off)
return fail("section table out of bounds", err);
bool named = false;
for (std::uint16_t i = 0u; i < nsec; ++i) {
const std::size_t at = static_cast<std::size_t>(sec_off) + 40u * i;
if (image[at] != 0u) { named = true; break; }
}
if (!named) return fail("no named section", err);
const std::uint64_t header_end = sec_off + 40ull * nsec;
if (header_end > static_cast<std::uint64_t>(image.size()))
return fail("header end out of bounds", err);
if (info != nullptr) {
*info = PeInfo{pe, nsec, opt, static_cast<std::size_t>(sec_off),
static_cast<std::size_t>(header_end), magic};
}
return true;
}
bool append_section(std::vector<std::uint8_t>& image, std::string* err) {
PeInfo info{};
if (!parse_pe(image, &info, err)) return false;
if (info.section_count >= 96u) return fail("section table full", err);
const std::size_t opt_base = static_cast<std::size_t>(info.pe_off) + 24u;
const std::uint32_t file_align = u32(image, opt_base + 36u);
const std::uint32_t sect_align = u32(image, opt_base + 32u);
const std::uint32_t size_headers = u32(image, opt_base + 60u);
const std::uint32_t size_image = u32(image, opt_base + 56u);
if (file_align == 0u || (file_align & (file_align - 1u)) != 0u)
return fail("invalid file alignment", err);
if (sect_align == 0u || (sect_align & (sect_align - 1u)) != 0u)
return fail("invalid section alignment", err);
const std::uint64_t new_off =
static_cast<std::uint64_t>(info.section_off) + 40ull * info.section_count;
if (new_off + 40u > static_cast<std::uint64_t>(size_headers) ||
new_off + 40u > static_cast<std::uint64_t>(image.size()))
return fail("no room for section header", err);
const std::uint64_t raw_off = align_up(static_cast<std::uint64_t>(image.size()), file_align);
if (raw_off > static_cast<std::uint64_t>(std::numeric_limits<std::uint32_t>::max()))
return fail("raw offset overflow", err);
const std::uint64_t va = align_up(static_cast<std::uint64_t>(size_image), sect_align);
if (va > static_cast<std::uint64_t>(std::numeric_limits<std::uint32_t>::max()))
return fail("virtual address overflow", err);
const std::uint64_t grown = align_up(static_cast<std::uint64_t>(file_align), sect_align);
const std::uint64_t new_image = va + grown;
if (new_image > static_cast<std::uint64_t>(std::numeric_limits<std::uint32_t>::max()))
return fail("image size overflow", err);
const std::uint64_t new_size = raw_off + file_align;
if (new_size < static_cast<std::uint64_t>(image.size()))
return fail("output size overflow", err);
const std::size_t header_at = static_cast<std::size_t>(new_off);
const std::size_t raw_at = static_cast<std::size_t>(raw_off);
image.resize(static_cast<std::size_t>(new_size), 0u);
for (std::size_t i = 0u; i < 40u; ++i) image[header_at + i] = 0u;
image[header_at] = '.';
image[header_at + 1u] = 'v';
image[header_at + 2u] = 'm';
image[header_at + 3u] = 'p';
s32(image, header_at + 8u, file_align);
s32(image, header_at + 12u, static_cast<std::uint32_t>(va));
s32(image, header_at + 16u, file_align);
s32(image, header_at + 20u, static_cast<std::uint32_t>(raw_off));
s32(image, header_at + 36u, 0x40000040u);
s16(image, static_cast<std::size_t>(info.pe_off) + 6u,
static_cast<std::uint16_t>(info.section_count + 1u));
s32(image, opt_base + 56u, static_cast<std::uint32_t>(new_image));
for (std::uint32_t i = 0u; i < file_align; ++i)
image[raw_at + i] = static_cast<std::uint8_t>((i * 37u + 0xa5u) & 0xffu);
return true;
}
Status execute(int mode, std::vector<std::uint8_t>& image, const std::string& out_path, bool emit_output, std::string* err) {
Status status{};
status.exit_code = 2;
status.mode = mode;
status.transformed = false;
if (mode != 1) {
status.exit_code = 3;
status.state = "REFUSED";
status.executed = "";
status.unavailable = "protect,virtualize";
status.diagnostic = "reconstructed targets disabled (VMP_BUILD_RECONSTRUCTED_TARGETS=OFF)";
if (err != nullptr) *err = status.diagnostic;
return status;
}
std::string stage_err;
if (!append_section(image, &stage_err)) {
status.exit_code = 2;
status.state = "ERROR";
status.executed = "";
status.unavailable = "protect,virtualize";
status.diagnostic = stage_err;
if (err != nullptr) *err = stage_err;
return status;
}
status.transformed = true;
status.executed = "validate,protect";
status.unavailable = "virtualize";
if (emit_output && !write_all(out_path, image)) {
status.exit_code = 2;
status.state = "ERROR";
status.diagnostic = "output write failed";
if (err != nullptr) *err = status.diagnostic;
return status;
}
status.exit_code = 0;
status.state = "OK";
status.diagnostic = "";
return status;
}
bool write_status(const std::string& path, const Status& status) {
std::ofstream out(path, std::ios::trunc);
if (!out) return false;
out << "state=" << status.state << '\n';
out << "mode=" << status.mode << '\n';
out << "executed=" << status.executed << '\n';
out << "unavailable=" << status.unavailable << '\n';
out << "diagnostic=" << status.diagnostic << '\n';
out.flush();
return static_cast<bool>(out);
}
}
