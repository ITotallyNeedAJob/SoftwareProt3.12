#include "v312_lengths.hpp"
#include "json_util.hpp"
#include "v312_evidence.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
namespace v312 {
namespace json = b01::json;
namespace {
constexpr std::array<std::uint8_t, 256u> kEmbeddedLengths = {
1,1,1,2,1,1,1,1,1,2,1,1,1,1,1,1,
2,1,2,1,1,1,2,1,1,1,1,1,1,1,1,3,
1,1,2,2,1,1,1,1,1,2,1,1,1,1,1,1,
1,1,1,1,1,1,1,1,1,1,1,1,1,1,5,1,
3,1,1,1,3,1,1,1,1,1,1,1,3,1,1,1,
1,1,1,1,2,1,1,1,1,1,1,5,1,1,1,1,
1,1,1,2,1,1,2,1,1,1,1,2,1,5,1,1,
1,2,1,5,1,1,1,1,1,1,1,1,2,1,2,1,
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,5,
1,1,1,3,2,1,1,1,1,1,1,1,2,1,1,1,
1,2,1,1,1,2,1,1,1,1,1,1,1,1,1,1,
1,3,1,1,1,2,1,1,1,1,2,1,1,1,1,1,
2,1,1,1,1,1,1,1,2,1,1,1,1,1,3,1,
1,1,1,2,1,1,1,3,1,1,1,1,2,1,1,1,
1,1,2,1,1,1,2,1,1,1,1,1,1,1,1,2,
1,1,1,1,2,1,1,1,1,2,1,1,1,1,1,1};
bool histogram_matches(const std::array<std::uint8_t, 256u>& lengths,
std::array<std::size_t, 6u>& hist, std::string* error) {
hist.fill(0u);
std::size_t missing = 0u;
for (std::size_t i = 0u; i < 256u; ++i) {
const std::uint8_t v = lengths[i];
if (v < 1u || v > 5u) {
if (error != nullptr) *error = "length out of range at opcode " + std::to_string(i);
return false;
}
++hist[v];
if (v == 0u) ++missing;
}
if (hist[1u] != kLengthHistogram1 || hist[2u] != kLengthHistogram2 ||
hist[3u] != kLengthHistogram3 || hist[5u] != kLengthHistogram5 ||
hist[0u] != 0u || hist[4u] != 0u || missing != 0u) {
if (error != nullptr) *error = "length histogram does not match X03 decoder_summary 213/30/8/5";
return false;
}
return true;
}
}
const std::array<std::uint8_t, 256u>& V312LengthMap::embedded_table() noexcept {
return kEmbeddedLengths;
}
void V312LengthMap::load_embedded() noexcept {
length_ = kEmbeddedLengths;
loaded_ = true;
source_ = "x03-length-table-312";
}
std::array<std::size_t, 6u> V312LengthMap::histogram() const noexcept {
std::array<std::size_t, 6u> hist{};
for (std::size_t i = 0u; i < 256u; ++i) {
const std::uint8_t v = length_[i];
if (v < 6u) ++hist[v];
}
return hist;
}
bool V312LengthMap::load_x03_json(const std::string& path, std::string* error) {
loaded_ = false;
length_.fill(0u);
source_.clear();
std::string document;
if (!json::read_file(path, document, error)) return false;
json::Value root;
if (!json::parse(document, root, error)) return false;
if (!root.is_object()) {
if (error != nullptr) *error = "length JSON root must be an object";
return false;
}
const json::Value* table = root.find("table");
if (table == nullptr || !table->is_object()) {
if (error != nullptr) *error = "length JSON needs a 'table' object";
return false;
}
std::array<bool, 256u> seen{};
seen.fill(false);
for (const auto& kv : table->object) {
if (kv.first.empty() || kv.first.size() > 2u) {
if (error != nullptr) *error = "bad opcode key in length JSON: " + kv.first;
return false;
}
unsigned int selector = 0u;
for (const char c : kv.first) {
unsigned int digit = 0u;
if (c >= '0' && c <= '9') digit = static_cast<unsigned int>(c - '0');
else if (c >= 'a' && c <= 'f') digit = static_cast<unsigned int>(c - 'a' + 10);
else if (c >= 'A' && c <= 'F') digit = static_cast<unsigned int>(c - 'A' + 10);
else {
if (error != nullptr) *error = "bad opcode key in length JSON: " + kv.first;
return false;
}
selector = selector * 16u + digit;
}
if (selector >= 256u || !kv.second.is_object()) {
if (error != nullptr) *error = "bad opcode entry in length JSON";
return false;
}
const json::Value* len = kv.second.find("len");
if (len == nullptr) {
if (error != nullptr) *error = "length entry lacks len: " + kv.first;
return false;
}
unsigned int value = 0u;
if (!json::u32(*len, value, error)) return false;
if (value < 1u || value > 5u) {
if (error != nullptr) *error = "length value out of range for opcode " + kv.first;
return false;
}
if (seen[selector]) {
if (error != nullptr) *error = "duplicate opcode entry: " + kv.first;
return false;
}
seen[selector] = true;
length_[selector] = static_cast<std::uint8_t>(value);
}
for (std::size_t i = 0u; i < 256u; ++i) {
if (!seen[i]) {
if (error != nullptr) *error = "length table missing opcode " + std::to_string(i);
return false;
}
}
std::array<std::size_t, 6u> hist{};
if (!histogram_matches(length_, hist, error)) {
length_.fill(0u);
return false;
}
if (length_ != kEmbeddedLengths) {
if (error != nullptr) *error = "length JSON differs from embedded X03 3.12 table";
length_.fill(0u);
return false;
}
source_ = "x03-length-table-312-json";
loaded_ = true;
return true;
}
}
