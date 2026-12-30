#include "language.hpp"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
using namespace vmp312;
namespace {
int checks = 0;
int failures = 0;
void check(bool ok, const char* label) {
++checks;
if (!ok) { ++failures; std::printf("FAIL: %s\n", label); }
}
std::vector<unsigned char> read_file(const char* path) {
std::ifstream f(path, std::ios::binary);
if (!f) return std::vector<unsigned char>();
return std::vector<unsigned char>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}
std::string cp1252(const std::string& s) {
std::string out;
for (std::size_t i = 0; i < s.size(); ++i) {
const unsigned char b = static_cast<unsigned char>(s[i]);
if (b < 0x80u) { out.push_back(static_cast<char>(b)); continue; }
if (b == 0xC3u && i + 1 < s.size()) {
const unsigned char c = static_cast<unsigned char>(s[i + 1]);
out.push_back(static_cast<char>(0xC0u | (c & 0x3Fu)));
++i;
continue;
}
return std::string();
}
return out;
}
bool key_ok(const std::vector<unsigned char>& image, std::size_t i) {
if (i >= kMessageCount) return false;
const char* key = kMessages[i].key;
if (!key || !key[0]) return false;
const std::uint32_t off = kKeyTableRva + static_cast<std::uint32_t>(8u * i);
if (static_cast<std::size_t>(off) + 8u > image.size()) return false;
std::uint32_t idx = 0u, ptr = 0u;
std::memcpy(&idx, image.data() + off, 4);
std::memcpy(&ptr, image.data() + off + 4, 4);
if (idx != i) return false;
const std::uint64_t va = static_cast<std::uint64_t>(ptr) - kImageBaseRva;
const std::size_t len = std::strlen(key);
if (va + len + 1u > image.size()) return false;
return std::memcmp(image.data() + static_cast<std::size_t>(va), key, len) == 0 &&
image[static_cast<std::size_t>(va) + len] == 0u;
}
}
int main(int argc, char** argv) {
check(kMessageCount == 285u, "message count");
check(kLanguageCount == 5u, "language count");
check(sizeof(kCompletedCells) / sizeof(kCompletedCells[0]) == 5u, "completion count");
std::size_t per_lang[5] = {0u, 0u, 0u, 0u, 0u};
for (std::size_t i = 0; i < kMessageCount; ++i) {
const LangMessage& m = kMessages[i];
check(m.id == static_cast<LangString>(i), "enum order");
check(m.key && m.key[0] != '\0', "key present");
if (i < 282u) check(m.evidence.img_keytab == kKeyTableRva + 8u * static_cast<std::uint32_t>(i), "keytab offset");
else check(m.evidence.img_keytab == kNoOffset, "new key no legacy evidence");
for (std::size_t j = 0; j < kLanguageCount; ++j) {
const char* v = m.value[j];
check(v && v[0] != '\0', "translation present");
if (v && v[0]) ++per_lang[j];
}
bool unique = true;
for (std::size_t j = 0; j < kMessageCount; ++j)
if (j != i && std::strcmp(kMessages[j].key, m.key) == 0) unique = false;
check(unique, "unique key");
}
for (std::size_t j = 0; j < kLanguageCount; ++j)
check(per_lang[j] == kMessageCount, "full id coverage per language");
std::size_t comp_lang[5] = {0u, 0u, 0u, 0u, 0u};
std::size_t comp_kind[2] = {0u, 0u};
for (std::size_t n = 0; n < 5u; ++n) {
const CompletedCell& c = kCompletedCells[n];
check(c.idx < kMessageCount, "completion idx range");
check(c.lang < kLanguageCount, "completion lang range");
check(c.len > 0u && c.len < 256u, "completion len range");
check(c.kind < 2u, "completion kind range");
++comp_lang[c.lang];
++comp_kind[c.kind];
}
check(comp_lang[0] == 0u, "en baseline complete");
check(comp_lang[1] == 2u, "de 3.12 baseline");
check(comp_lang[2] == 3u, "fr 3.12 baseline");
check(comp_lang[3] == 0u, "ru baseline complete");
check(comp_lang[4] == 0u, "zh 3.12 baseline");
check(comp_kind[0] == 4u, "image byte sources");
check(comp_kind[1] == 1u, "fr alias sources");
if (argc >= 2) {
const std::vector<unsigned char> image = read_file(argv[1]);
check(verify_image_key_table(image.data(), image.size()) == 282u, "image key table 282");
std::size_t key_ok_count = 0u;
for (std::size_t i = 0; i < kMessageCount; ++i)
if (key_ok(image, i)) ++key_ok_count;
check(key_ok_count == 282u, "image key bytes 282");
for (std::size_t n = 0; n < 5u; ++n) {
const CompletedCell& c = kCompletedCells[n];
const char* value = kMessages[c.idx].value[c.lang];
check(value && value[0] != '\0', "completed value present");
if (!value || !value[0]) continue;
if (c.kind == 0u) {
const std::size_t va = static_cast<std::size_t>(c.va);
check(va + c.len <= image.size(), "image va in range");
if (va + c.len > image.size()) continue;
check(std::memcmp(image.data() + va, value, c.len) == 0, "image bytes match");
check(image[va + c.len] == 0u, "image nul terminator");
} else if (argc >= 3) {
const std::vector<unsigned char> frlng = read_file(argv[2]);
const std::size_t off = static_cast<std::size_t>(c.va);
const std::string expect = cp1252(value);
check(!expect.empty() && expect.size() == c.len, "fr cp1252 length");
check(off + c.len <= frlng.size(), "fr offset in range");
if (!expect.empty() && expect.size() == c.len && off + c.len <= frlng.size())
check(std::memcmp(frlng.data() + off, expect.data(), c.len) == 0, "fr alias bytes match");
}
}
}
check(verify_image_key_table(nullptr, 0u) == 0u, "image null fails closed");
LangStringList ls;
for (std::size_t i = 0; i < kMessageCount; ++i)
check(!ls[static_cast<LangString>(i)].empty(), "default coverage");
std::printf("S46 ctest: %d checks, %d failures\n", checks, failures);
return failures == 0 ? 0 : 1;
}
