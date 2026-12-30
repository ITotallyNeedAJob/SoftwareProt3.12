#include "v312_packets.hpp"
#include <algorithm>
#include <vector>
namespace v312 {
#include "v312_packets.inc"
namespace {
bool is_hex_char(char c) noexcept {
return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}
}
std::uint32_t trace11_bswap32_312(std::uint32_t value) noexcept {
return ((value & 0x000000ffu) << 24u) | ((value & 0x0000ff00u) << 8u) |
((value & 0x00ff0000u) >> 8u) | ((value & 0xff000000u) >> 24u);
}
std::int32_t trace11_sign_extend32_312(std::uint32_t value) noexcept {
return static_cast<std::int32_t>(value);
}
std::uint32_t trace11_f_decode_312(std::uint32_t raw1, std::uint32_t key, std::uint32_t* key_after) noexcept {
std::uint32_t ecx = raw1 ^ key;
ecx += kTrace11FAdd312;
ecx = trace11_bswap32_312(ecx);
ecx ^= kTrace11FXorOne312;
ecx ^= kTrace11FXorTwo312;
ecx += kTrace11FInc312;
if (key_after != nullptr) *key_after = key ^ ecx;
return ecx;
}
std::uint32_t trace11_a_decode_312(std::uint32_t raw2, std::uint32_t key, std::uint32_t* key_after) noexcept {
std::uint32_t edx = raw2 ^ key;
edx += kTrace11AAddBase312;
edx += kTrace11AAdd312;
edx = trace11_bswap32_312(edx);
edx += kTrace11ARbpTerm312;
edx = ~edx;
edx = edx - kTrace11ASbb312 - kTrace11ASbbCarry312;
if (key_after != nullptr) *key_after = key ^ edx;
return edx;
}
bool decode_trace11_packet_312(const Trace11Packet312& rec, Trace11Decoded312* out) noexcept {
if (out == nullptr) return false;
std::uint32_t key_after_d1 = 0u;
const std::uint32_t v1 = trace11_f_decode_312(rec.d1_raw, rec.key_in, &key_after_d1);
std::uint32_t key_after_d2 = 0u;
const std::uint32_t v2 = trace11_a_decode_312(rec.d2_raw, key_after_d1, &key_after_d2);
out->v1 = v1;
out->body_rva = kTrace11FSite312 + static_cast<std::uint32_t>(trace11_sign_extend32_312(v1));
out->key_after_d1 = key_after_d1;
out->v2 = v2;
out->r9_ptr_rva = kTrace11APtrBase312 + static_cast<std::uint32_t>(trace11_sign_extend32_312(v2));
out->key_after_d2 = key_after_d2;
return true;
}
bool check_trace11_packet_312(const Trace11Packet312& rec, std::uint32_t* failed_mask) noexcept {
Trace11Decoded312 decoded{};
decode_trace11_packet_312(rec, &decoded);
std::uint32_t failed = 0u;
const auto require = [&failed](bool ok, unsigned int bit) noexcept {
if (!ok) failed |= (1u << bit);
};
require(decoded.v1 == rec.v1, 0u);
require(decoded.key_after_d1 == rec.key_after_d1, 1u);
require(kTrace11R8AtH1Observed312 == kTrace11FSite312, 2u);
require((kTrace11StubFPre312 + kTrace11StubFImmU312) == kTrace11StubFRvaTarget312 &&
kTrace11PostH1Observed312 == kTrace11ASite312 &&
(kTrace11StubFPre312 + kTrace11StubFImmU312) == kTrace11PostH1Observed312, 3u);
require((kTrace11StubAPre312 + kTrace11StubAImm312) == kTrace11Trampoline312 &&
kTrace11PostH2Observed312 == kTrace11Trampoline312 &&
(kTrace11StubAPre312 + kTrace11StubAImm312) == kTrace11PostH2Observed312, 4u);
require(decoded.body_rva == rec.body_rva, 5u);
require(decoded.key_after_d2 == rec.key_after_d2, 6u);
require(decoded.r9_ptr_rva == rec.r9_ptr_rva, 7u);
require(kTrace11H2RsiDelta312 == 8u && (rec.ip + kTrace11H2RsiDelta312) > rec.ip, 8u);
require(static_cast<std::uint32_t>(kTrace11StubFPre312 + kTrace11StubFImmU312) == kTrace11StubFRvaTarget312, 9u);
require(kTrace11StubARva312 == 0x190f667u &&
static_cast<std::uint32_t>(kTrace11StubAPre312 + kTrace11StubAImm312) == kTrace11Trampoline312, 10u);
require((kTrace11FSite312 + static_cast<std::uint32_t>(trace11_sign_extend32_312(decoded.v1))) == rec.body_rva &&
decoded.body_rva == rec.body_rva, 11u);
if (failed_mask != nullptr) *failed_mask = failed;
return failed == 0u;
}
const Trace11Packet312* trace11_packets_312(std::size_t* count) noexcept {
if (count != nullptr) *count = kTrace11PacketCount312;
return kTrace11Packets312;
}
const char* trace11_inline_hex_312(std::size_t* len) noexcept {
if (len != nullptr) *len = kTrace11InlineHexLen312;
return kTrace11InlineHex312;
}
Trace11Validation312 validate_trace11_packets_312() noexcept {
Trace11Validation312 out{};
for (std::size_t i = 0u; i < kTrace11CheckCount312; ++i) {
out.check_ok[i] = 0u;
out.check_bad[i] = 0u;
}
std::vector<std::uint32_t> bodies;
std::vector<std::uint32_t> v2s;
std::vector<std::uint32_t> r9s;
bodies.reserve(kTrace11PacketCount312);
v2s.reserve(kTrace11PacketCount312);
r9s.reserve(kTrace11PacketCount312);
for (std::size_t i = 0u; i < kTrace11InlineHexLen312; ++i) {
if (!is_hex_char(kTrace11InlineHex312[i])) ++out.inline_hex_bad_chars;
}
out.inline_hex_len = kTrace11InlineHexLen312;
for (std::size_t i = 0u; i < kTrace11PacketCount312; ++i) {
const Trace11Packet312& rec = kTrace11Packets312[i];
++out.packets;
std::uint32_t failed = 0u;
const bool packet_ok = check_trace11_packet_312(rec, &failed);
for (std::size_t bit = 0u; bit < kTrace11CheckCount312; ++bit) {
if ((failed & (1u << bit)) == 0u) ++out.check_ok[bit];
else ++out.check_bad[bit];
}
const bool has_next = (rec.flags & kTrace11FlagHasNext312) != 0u;
const bool wrap = (rec.flags & kTrace11FlagWrap312) != 0u;
bool layout = (rec.flags & ~(kTrace11FlagHasNext312 | kTrace11FlagWrap312)) == 0u && rec.reserved == 0u;
if (!has_next) {
layout = layout && i + 1u == kTrace11PacketCount312 && !wrap && rec.inline_len == 0xffffu &&
rec.inline_hex_off == 0u && rec.next_f_seq == 0u && rec.next_f_ip == 0u;
} else if (wrap) {
++out.wrap_packets;
layout = layout && rec.inline_len == 0xffffu && rec.inline_hex_off == 0u &&
rec.next_f_ip < rec.ip + kTrace11H2RsiDelta312;
} else {
++out.inline_packets;
const std::uint64_t end = static_cast<std::uint64_t>(rec.inline_hex_off) +
static_cast<std::uint64_t>(rec.inline_len) * 2u;
layout = layout && rec.inline_len != 0xffffu &&
end <= static_cast<std::uint64_t>(kTrace11InlineHexLen312) &&
rec.next_f_ip == rec.ip + kTrace11H2RsiDelta312 + rec.inline_len;
}
if (layout) ++out.layout_ok;
else ++out.layout_bad;
if (packet_ok && layout) ++out.all_ok;
bodies.push_back(rec.body_rva);
v2s.push_back(rec.v2);
r9s.push_back(rec.r9_ptr_rva);
}
for (std::size_t i = 0u; i + 1u < kTrace11PacketCount312; ++i) {
const Trace11Packet312& a = kTrace11Packets312[i];
const Trace11Packet312& b = kTrace11Packets312[i + 1u];
++out.consecutive_pairs;
const bool link = (a.flags & kTrace11FlagHasNext312) != 0u && a.next_f_seq == b.seq_h1 &&
a.next_f_ip == b.ip && b.seq_h1 > a.seq_h2;
if (link) ++out.consecutive_ok;
}
const auto distinct_count = [](std::vector<std::uint32_t>& values) noexcept -> std::size_t {
std::sort(values.begin(), values.end());
return static_cast<std::size_t>(std::unique(values.begin(), values.end()) - values.begin());
};
out.distinct_body_rvas = distinct_count(bodies);
out.distinct_v2 = distinct_count(v2s);
out.distinct_r9_ptrs = distinct_count(r9s);
out.ok = out.packets == kTrace11PacketCount312 &&
out.all_ok == kTrace11PacketCount312 &&
out.consecutive_pairs == kTrace11ConsecutivePairs312 &&
out.consecutive_ok == kTrace11ConsecutivePairs312 &&
out.layout_bad == 0u &&
out.inline_hex_bad_chars == 0u &&
out.distinct_body_rvas == 10u &&
out.distinct_v2 == 4u &&
out.distinct_r9_ptrs == 4u;
return out;
}
}
