#include <string>
#include "d01_table_extract.hpp"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iterator>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <utility>
namespace te {
namespace {
constexpr std::size_t kIdiomWindow = 32u;
constexpr std::size_t kTerminatorWindow = 40u;
constexpr std::uint32_t kMinSectionBytes = 1024u;
constexpr std::size_t kChunkDwords = 8192u;
constexpr std::uint32_t kMinDistinctGaps = 64u;
constexpr int kSampleKeys[] = {0, 1, 2, 3, 4, 8, 16, 32, 64, 128, 255};
std::uint16_t rd16(const std::vector<std::uint8_t>& d, std::size_t o) {
    return static_cast<std::uint16_t>(d[o]) |
           (static_cast<std::uint16_t>(d[o + 1u]) << 8u);
}
std::uint32_t rd32(const std::vector<std::uint8_t>& d, std::size_t o) {
    return static_cast<std::uint32_t>(d[o]) |
           (static_cast<std::uint32_t>(d[o + 1u]) << 8u) |
           (static_cast<std::uint32_t>(d[o + 2u]) << 16u) |
           (static_cast<std::uint32_t>(d[o + 3u]) << 24u);
}
std::uint32_t rd32_rva(const std::vector<std::uint8_t>& d, std::size_t o) {
    return rd32(d, o);
}
std::int32_t as_signed(std::uint32_t v) {
    return static_cast<std::int32_t>(v);
}
std::uint32_t add_rva(std::uint32_t base, std::int32_t delta) {
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(base) +
                                      static_cast<std::int64_t>(delta));
}
std::string hex32(std::uint32_t value) {
    std::ostringstream os;
    os << "0x" << std::hex << std::nouppercase << value;
    return os.str();
}
bool parse_u32_token(const std::string& token, std::uint32_t* out) {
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
        const unsigned char c = static_cast<unsigned char>(token[pos]);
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
struct Json {
    enum class Kind { Null, Bool, Number, String, Array, Object };
    Kind kind = Kind::Null;
    bool boolean = false;
    std::string text;
    std::vector<Json> array;
    std::map<std::string, Json> object;
    const Json* find(const std::string& key) const {
        if (kind != Kind::Object) return nullptr;
        const auto it = object.find(key);
        return it == object.end() ? nullptr : &it->second;
    }
};
class JsonParser {
public:
    explicit JsonParser(const std::string& source) : s_(source) {}
    bool parse(Json* out, std::string* error) {
        skip_ws();
        if (!parse_value(out, error)) return false;
        skip_ws();
        if (pos_ != s_.size()) {
            if (error) *error = "trailing JSON content";
            return false;
        }
        return true;
    }
private:
    const std::string& s_;
    std::size_t pos_ = 0u;
    void skip_ws() {
        while (pos_ < s_.size()) {
            const char c = s_[pos_];
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') ++pos_;
            else break;
        }
    }
    bool expect(char c, std::string* error) {
        if (pos_ >= s_.size() || s_[pos_] != c) {
            if (error) *error = std::string("expected '") + c + "' in JSON";
            return false;
        }
        ++pos_;
        return true;
    }
    bool literal(const char* word, std::string* error) {
        const std::size_t n = std::strlen(word);
        if (s_.compare(pos_, n, word) != 0) {
            if (error) *error = "bad JSON literal";
            return false;
        }
        pos_ += n;
        return true;
    }
    bool parse_value(Json* out, std::string* error) {
        skip_ws();
        if (pos_ >= s_.size()) {
            if (error) *error = "unexpected end of JSON";
            return false;
        }
        const char c = s_[pos_];
        if (c == '{') return parse_object(out, error);
        if (c == '[') return parse_array(out, error);
        if (c == '"') {
            out->kind = Json::Kind::String;
            return parse_string(&out->text, error);
        }
        if (c == 't') {
            if (!literal("true", error)) return false;
            out->kind = Json::Kind::Bool;
            out->boolean = true;
            return true;
        }
        if (c == 'f') {
            if (!literal("false", error)) return false;
            out->kind = Json::Kind::Bool;
            out->boolean = false;
            return true;
        }
        if (c == 'n') {
            if (!literal("null", error)) return false;
            out->kind = Json::Kind::Null;
            return true;
        }
        return parse_number(out, error);
    }
    bool parse_string(std::string* out, std::string* error) {
        if (!expect('"', error)) return false;
        while (pos_ < s_.size()) {
            const unsigned char c = static_cast<unsigned char>(s_[pos_++]);
            if (c == '"') return true;
            if (c == '\\') {
                if (pos_ >= s_.size()) break;
                const char e = s_[pos_++];
                switch (e) {
                    case '"': out->push_back('"'); break;
                    case '\\': out->push_back('\\'); break;
                    case '/': out->push_back('/'); break;
                    case 'b': out->push_back('\b'); break;
                    case 'f': out->push_back('\f'); break;
                    case 'n': out->push_back('\n'); break;
                    case 'r': out->push_back('\r'); break;
                    case 't': out->push_back('\t'); break;
                    case 'u': {
                        if (pos_ + 4u > s_.size()) {
                            if (error) *error = "bad unicode escape in JSON";
                            return false;
                        }
                        unsigned int cp = 0u;
                        for (int k = 0; k < 4; ++k) {
                            const char h = s_[pos_++];
                            cp <<= 4u;
                            if (h >= '0' && h <= '9') cp |= static_cast<unsigned int>(h - '0');
                            else if (h >= 'a' && h <= 'f') cp |= static_cast<unsigned int>(h - 'a' + 10);
                            else if (h >= 'A' && h <= 'F') cp |= static_cast<unsigned int>(h - 'A' + 10);
                            else {
                                if (error) *error = "bad unicode escape in JSON";
                                return false;
                            }
                        }
                        if (cp < 0x80u) {
                            out->push_back(static_cast<char>(cp));
                        } else if (cp < 0x800u) {
                            out->push_back(static_cast<char>(0xC0u | (cp >> 6u)));
                            out->push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                        } else {
                            out->push_back(static_cast<char>(0xE0u | (cp >> 12u)));
                            out->push_back(static_cast<char>(0x80u | ((cp >> 6u) & 0x3Fu)));
                            out->push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                        }
                        break;
                    }
                    default:
                        if (error) *error = "bad escape in JSON string";
                        return false;
                }
                continue;
            }
            if (c < 0x20u) {
                if (error) *error = "control char in JSON string";
                return false;
            }
            out->push_back(static_cast<char>(c));
        }
        if (error) *error = "unterminated JSON string";
        return false;
    }
    bool parse_number(Json* out, std::string* error) {
        const std::size_t start = pos_;
        if (pos_ < s_.size() && (s_[pos_] == '-' || s_[pos_] == '+')) ++pos_;
        bool any = false;
        while (pos_ < s_.size()) {
            const char c = s_[pos_];
            if ((c >= '0' && c <= '9') || c == 'x' || c == 'X' ||
                (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F') || c == '.') {
                ++pos_;
                any = true;
            } else {
                break;
            }
        }
        if (!any) {
            if (error) *error = "bad JSON value";
            return false;
        }
        out->kind = Json::Kind::Number;
        out->text = s_.substr(start, pos_ - start);
        return true;
    }
    bool parse_array(Json* out, std::string* error) {
        if (!expect('[', error)) return false;
        out->kind = Json::Kind::Array;
        skip_ws();
        if (pos_ < s_.size() && s_[pos_] == ']') { ++pos_; return true; }
        for (;;) {
            Json value;
            if (!parse_value(&value, error)) return false;
            out->array.push_back(std::move(value));
            skip_ws();
            if (pos_ >= s_.size()) {
                if (error) *error = "unterminated JSON array";
                return false;
            }
            if (s_[pos_] == ']') { ++pos_; return true; }
            if (!expect(',', error)) return false;
        }
    }
    bool parse_object(Json* out, std::string* error) {
        if (!expect('{', error)) return false;
        out->kind = Json::Kind::Object;
        skip_ws();
        if (pos_ < s_.size() && s_[pos_] == '}') { ++pos_; return true; }
        for (;;) {
            skip_ws();
            std::string key;
            if (!parse_string(&key, error)) return false;
            skip_ws();
            if (!expect(':', error)) return false;
            Json value;
            if (!parse_value(&value, error)) return false;
            out->object[key] = std::move(value);
            skip_ws();
            if (pos_ >= s_.size()) {
                if (error) *error = "unterminated JSON object";
                return false;
            }
            if (s_[pos_] == '}') { ++pos_; return true; }
            if (!expect(',', error)) return false;
        }
    }
};
bool json_u32(const Json* value, std::uint32_t* out) {
    if (value == nullptr) return false;
    if (value->kind == Json::Kind::Number || value->kind == Json::Kind::String)
        return parse_u32_token(value->text, out);
    return false;
}
bool has_terminator(const std::vector<std::uint8_t>& d, std::size_t start,
                    std::size_t limit) {
    for (std::size_t t = start; t < limit && t < d.size(); ++t) {
        const std::uint8_t op = d[t];
        if (op == 0xE9u && t + 4u <= d.size()) return true;
        if (op == 0xEBu && t + 2u <= d.size()) return true;
        if (op == 0xFFu && t + 1u < d.size()) {
            const std::uint8_t m = d[t + 1u];
            if (m >= 0xE0u && m <= 0xE7u) return true;
            if (m >= 0xA0u && m <= 0xA7u && t + 6u <= d.size()) return true;
        }
        if (t + 1u < d.size() && d[t + 1u] == 0xC3u &&
            (op == 0x50u || op == 0x51u || op == 0x52u || op == 0x53u ||
             op == 0x55u || op == 0x56u || op == 0x57u)) {
            return true;
        }
    }
    return false;
}
}
bool read_binary_file(const std::string& path, std::vector<std::uint8_t>* out,
                      std::string* error) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) {
        if (error) *error = "cannot open file: " + path;
        return false;
    }
    const std::streamoff end = in.tellg();
    if (end < 0) {
        if (error) *error = "cannot size file: " + path;
        return false;
    }
    out->assign(static_cast<std::size_t>(end), 0u);
    in.seekg(0, std::ios::beg);
    if (static_cast<std::size_t>(end) > 0u) {
        in.read(reinterpret_cast<char*>(out->data()), end);
        if (!in) {
            if (error) *error = "short read: " + path;
            return false;
        }
    }
    return true;
}
bool write_text_file(const std::string& path, const std::string& text,
                     std::string* error) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) {
        if (error) *error = "cannot write file: " + path;
        return false;
    }
    out.write(text.data(), static_cast<std::streamsize>(text.size()));
    if (!out) {
        if (error) *error = "short write: " + path;
        return false;
    }
    return true;
}
bool write_binary_file(const std::string& path,
                       const std::vector<std::uint8_t>& bytes,
                       std::string* error) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) {
        if (error) *error = "cannot write file: " + path;
        return false;
    }
    if (!bytes.empty()) {
        out.write(reinterpret_cast<const char*>(bytes.data()),
                  static_cast<std::streamsize>(bytes.size()));
    }
    if (!out) {
        if (error) *error = "short write: " + path;
        return false;
    }
    return true;
}
bool PEImage::adopt(std::vector<std::uint8_t> bytes, std::string* error) {
    bytes_ = std::move(bytes);
    sections_.clear();
    exec_map_.clear();
    image_base_ = 0u;
    size_of_image_ = 0u;
    size_of_headers_ = 0u;
    memory_layout_ = false;
    return parse(error);
}
bool PEImage::load_file(const std::string& path, std::string* error) {
    std::vector<std::uint8_t> bytes;
    if (!read_binary_file(path, &bytes, error)) return false;
    return adopt(std::move(bytes), error);
}
bool PEImage::parse(std::string* error) {
    const std::size_t n = bytes_.size();
    if (n < 0x40u) {
        if (error) *error = "file too small for DOS header";
        return false;
    }
    if (bytes_[0u] != 'M' || bytes_[1u] != 'Z') {
        if (error) *error = "not an MZ/PE image";
        return false;
    }
    const std::uint32_t pe = rd32(bytes_, 0x3Cu);
    if (static_cast<std::size_t>(pe) + 24u > n ||
        bytes_[pe] != 'P' || bytes_[pe + 1u] != 'E') {
        if (error) *error = "missing PE signature";
        return false;
    }
    const std::size_t coff = static_cast<std::size_t>(pe) + 4u;
    const std::uint16_t machine = rd16(bytes_, coff);
    const std::uint16_t nsections = rd16(bytes_, coff + 2u);
    const std::uint16_t opt_size = rd16(bytes_, coff + 16u);
    if (machine != 0x14cu) {
        if (error) *error = "not an x86 PE32 image (machine != 0x14c)";
        return false;
    }
    if (opt_size < 224u) {
        if (error) *error = "truncated PE32 optional header";
        return false;
    }
    const std::size_t opt = coff + 20u;
    if (opt + opt_size > n) {
        if (error) *error = "optional header out of bounds";
        return false;
    }
    if (rd16(bytes_, opt) != 0x10bu) {
        if (error) *error = "PE32+ images are not supported (PE32 magic required)";
        return false;
    }
    image_base_ = rd32(bytes_, opt + 28u);
    size_of_image_ = rd32(bytes_, opt + 56u);
    size_of_headers_ = rd32(bytes_, opt + 60u);
    if (size_of_image_ == 0u || size_of_image_ > (1u << 30)) {
        if (error) *error = "implausible SizeOfImage";
        return false;
    }
    const std::size_t table = opt + opt_size;
    if (table + static_cast<std::size_t>(nsections) * 40u > n) {
        if (error) *error = "section table out of bounds";
        return false;
    }
    sections_.clear();
    bool has_empty_raw = false;
    for (std::uint16_t i = 0u; i < nsections; ++i) {
        const std::size_t o = table + static_cast<std::size_t>(i) * 40u;
        Section s;
        const std::size_t name_len = 8u;
        s.name.assign(reinterpret_cast<const char*>(bytes_.data() + o), name_len);
        const std::size_t z = s.name.find('\0');
        if (z != std::string::npos) s.name.resize(z);
        s.vsize = rd32(bytes_, o + 8u);
        s.rva = rd32(bytes_, o + 12u);
        s.raw_size = rd32(bytes_, o + 16u);
        s.raw_ptr = rd32(bytes_, o + 20u);
        s.characteristics = rd32(bytes_, o + 36u);
        if (s.raw_size == 0u) has_empty_raw = true;
        sections_.push_back(std::move(s));
    }
    memory_layout_ = (n >= size_of_image_) && has_empty_raw;
    exec_map_.assign(size_of_image_, 0u);
    for (const Section& s : sections_) {
        if (!s.executable() || s.span() == 0u) continue;
        const std::uint64_t lo = s.rva;
        const std::uint64_t hi = lo + s.span();
        for (std::uint64_t r = lo; r < hi && r < size_of_image_; ++r)
            exec_map_[static_cast<std::size_t>(r)] = 1u;
    }
    return true;
}
bool PEImage::rva_to_offset(std::uint32_t rva, std::size_t* offset) const {
    if (memory_layout_) {
        if (static_cast<std::size_t>(rva) >= bytes_.size()) return false;
        *offset = static_cast<std::size_t>(rva);
        return true;
    }
    if (rva < size_of_headers_) {
        if (static_cast<std::size_t>(rva) >= bytes_.size()) return false;
        *offset = static_cast<std::size_t>(rva);
        return true;
    }
    for (const Section& s : sections_) {
        if (rva >= s.rva && rva < s.rva + s.span()) {
            const std::uint64_t o = static_cast<std::uint64_t>(s.raw_ptr) +
                                    static_cast<std::uint64_t>(rva - s.rva);
            if (o >= bytes_.size()) return false;
            *offset = static_cast<std::size_t>(o);
            return true;
        }
    }
    return false;
}
bool PEImage::read_u32_rva(std::uint32_t rva, std::uint32_t* value) const {
    std::size_t off = 0u;
    if (!rva_to_offset(rva, &off) || off + 4u > bytes_.size()) return false;
    *value = rd32_rva(bytes_, off);
    return true;
}
bool PEImage::rva_in_exec(std::uint32_t rva) const noexcept {
    return rva < size_of_image_ && exec_map_[static_cast<std::size_t>(rva)] != 0u;
}
const Section* PEImage::section_of_rva(std::uint32_t rva) const {
    for (const Section& s : sections_) {
        if (rva >= s.rva && rva < s.rva + s.span()) return &s;
    }
    return nullptr;
}
std::vector<std::uint32_t> detect_idiom_bases(const PEImage& image) {
    std::vector<std::uint32_t> out;
    const std::vector<std::uint8_t>& d = image.bytes();
    const std::size_t n = d.size();
    const std::uint32_t ib = image.image_base();
    for (std::size_t a = 0u; a + 3u < n; ++a) {
        if (d[a] != 0x03u) continue;
        const std::uint8_t modrm = d[a + 1u];
        const std::uint8_t mod = static_cast<std::uint8_t>(modrm >> 6u);
        const std::uint8_t reg = static_cast<std::uint8_t>((modrm >> 3u) & 7u);
        const std::uint8_t rm = static_cast<std::uint8_t>(modrm & 7u);
        if (mod != 0u || rm != 4u) continue;
        if (a + 3u >= n) break;
        const std::uint8_t sib = d[a + 2u];
        const std::uint32_t scale = 1u << (sib >> 6u);
        const std::uint8_t idx = static_cast<std::uint8_t>((sib >> 3u) & 7u);
        const std::uint8_t base = static_cast<std::uint8_t>(sib & 7u);
        if (scale != 4u || base != reg || idx == 4u) continue;
        const std::size_t lo = (a > kIdiomWindow) ? (a - kIdiomWindow) : 0u;
        if (a < 6u) continue;
        const std::size_t hi = a - 5u;
        for (std::size_t l = lo; l < hi; ++l) {
            if (l + 6u > n) break;
            const std::uint8_t op = d[l];
            std::uint32_t target = 0u;
            if (op == 0x8du) {
                const std::uint8_t mrm = d[l + 1u];
                if ((mrm >> 6u) != 0u || (mrm & 7u) != 5u ||
                    (((mrm >> 3u) & 7u)) != reg) {
                    continue;
                }
                target = rd32(d, l + 2u);
            } else if (op >= 0xB8u && op <= 0xBFu &&
                       static_cast<std::uint8_t>(op - 0xB8u) == reg) {
                target = rd32(d, l + 1u);
            } else {
                continue;
            }
            const std::uint32_t trva = target - ib;
            if (image.section_of_rva(trva) == nullptr) continue;
            const std::size_t tail_start = a + 3u;
            const std::size_t tail_limit =
                (n > tail_start + kTerminatorWindow)
                    ? (tail_start + kTerminatorWindow) : n;
            if (!has_terminator(d, tail_start, tail_limit)) continue;
            out.push_back(trva);
            break;
        }
    }
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return out;
}
std::vector<std::uint32_t> detect_structural_bases(const PEImage& image) {
    std::vector<std::uint32_t> out;
    const std::vector<std::uint8_t>& d = image.bytes();
    const std::size_t nkeys = sizeof(kSampleKeys) / sizeof(kSampleKeys[0]);
    for (const Section& s : image.sections()) {
        const std::uint32_t scan_size =
            image.memory_layout() ? s.vsize : s.raw_size;
        if (scan_size < kMinSectionBytes) continue;
        std::size_t sec_off = 0u;
        if (!image.rva_to_offset(s.rva, &sec_off)) continue;
        if (sec_off + scan_size > d.size()) continue;
        const std::size_t count = static_cast<std::size_t>(scan_size) / 4u;
        if (count <= 255u) continue;
        std::vector<std::int32_t> vals(count);
        for (std::size_t i = 0u; i < count; ++i)
            vals[i] = as_signed(rd32(d, sec_off + i * 4u));
        const std::size_t last = count - 255u;
        for (std::size_t c0 = 0u; c0 < last; c0 += kChunkDwords) {
            const std::size_t c1 = std::min(last, c0 + kChunkDwords);
            for (std::size_t i = c0; i < c1; ++i) {
                const std::uint32_t base = s.rva + static_cast<std::uint32_t>(i * 4u);
                bool good = true;
                for (std::size_t k = 0u; k < nkeys; ++k) {
                    const std::size_t j = i + static_cast<std::size_t>(kSampleKeys[k]);
                    const std::int64_t target = static_cast<std::int64_t>(base) +
                                                static_cast<std::int64_t>(vals[j]);
                    if (target < 0 || target > 0xFFFFFFFFLL ||
                        !image.rva_in_exec(static_cast<std::uint32_t>(target))) {
                        good = false;
                        break;
                    }
                }
                if (good) out.push_back(base);
            }
        }
    }
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return out;
}
bool verify_table(const PEImage& image, std::uint32_t base_rva, Candidate* out) {
    std::size_t off = 0u;
    if (!image.rva_to_offset(base_rva, &off) || off + 1024u > image.bytes().size())
        return false;
    Candidate result;
    result.base_rva = base_rva;
    std::set<std::uint32_t> distinct;
    for (std::size_t i = 0u; i < kSelectorCount; ++i) {
        const std::uint32_t raw = rd32(image.bytes(), off + i * 4u);
        const std::int32_t delta = as_signed(raw);
        const std::uint32_t target = add_rva(base_rva, delta);
        if (delta == 0) ++result.nulls;
        if (image.rva_in_exec(target)) ++result.exec_hits;
        distinct.insert(target);
        result.handlers[i] = target;
    }
    result.distinct = static_cast<std::uint32_t>(distinct.size());
    std::vector<std::uint32_t> sorted(result.handlers.begin(), result.handlers.end());
    std::sort(sorted.begin(), sorted.end());
    std::set<std::uint32_t> gaps;
    for (std::size_t i = 1u; i < sorted.size(); ++i)
        gaps.insert(sorted[i] - sorted[i - 1u]);
    result.distinct_gaps = static_cast<std::uint32_t>(gaps.size());
    if (result.exec_hits != kSelectorCount || result.distinct != kSelectorCount ||
        result.nulls != 0u || result.distinct_gaps < kMinDistinctGaps) {
        return false;
    }
    *out = result;
    return true;
}
bool extract_tables(const PEImage& image, std::vector<Candidate>* out,
                    std::string* error) {
    out->clear();
    const std::vector<std::uint32_t> idiom = detect_idiom_bases(image);
    const std::vector<std::uint32_t> structural = detect_structural_bases(image);
    const std::set<std::uint32_t> idiom_set(idiom.begin(), idiom.end());
    std::set<std::uint32_t> all(idiom.begin(), idiom.end());
    all.insert(structural.begin(), structural.end());
    std::vector<Candidate> verified;
    for (const std::uint32_t base : all) {
        Candidate c;
        if (!verify_table(image, base, &c)) continue;
        c.idiom_backed = idiom_set.count(base) != 0u;
        verified.push_back(std::move(c));
    }
    if (verified.empty()) {
        if (error) *error = "no complete 256-entry handler table found";
        return false;
    }
    std::sort(verified.begin(), verified.end(),
              [](const Candidate& a, const Candidate& b) {
                  return a.base_rva < b.base_rva;
              });
    struct Cluster {
        std::uint32_t anchor = 0u;
        Candidate best;
    };
    std::vector<Cluster> clusters;
    for (const Candidate& c : verified) {
        bool placed = false;
        for (Cluster& cl : clusters) {
            const std::uint32_t diff = c.base_rva > cl.anchor
                                           ? (c.base_rva - cl.anchor)
                                           : (cl.anchor - c.base_rva);
            if (diff <= kClusterWindow) {
                if (c.exec_hits > cl.best.exec_hits ||
                    (c.exec_hits == cl.best.exec_hits && c.base_rva < cl.best.base_rva)) {
                    cl.best = c;
                }
                placed = true;
                break;
            }
        }
        if (!placed) {
            Cluster cl;
            cl.anchor = c.base_rva;
            cl.best = c;
            clusters.push_back(std::move(cl));
        }
    }
    for (const Cluster& cl : clusters) out->push_back(cl.best);
    std::sort(out->begin(), out->end(),
              [](const Candidate& a, const Candidate& b) {
                  return a.base_rva < b.base_rva;
              });
    return true;
}
const Candidate* select_base(const std::vector<Candidate>& tables,
                             std::uint32_t base_rva) {
    for (const Candidate& c : tables) {
        if (c.base_rva == base_rva) return &c;
    }
    for (const Candidate& c : tables) {
        const std::uint32_t diff = c.base_rva > base_rva
                                       ? (c.base_rva - base_rva)
                                       : (base_rva - c.base_rva);
        if (diff <= kClusterWindow) return &c;
    }
    return nullptr;
}
std::string to_canonical_json(const Candidate& table) {
    std::ostringstream os;
    os << "{\n"
       << "  \"base_rva\": \"" << hex32(table.base_rva) << "\",\n"
       << "  \"entries\": [\n";
    for (std::size_t i = 0u; i < kSelectorCount; ++i) {
        os << "    {\"selector\": " << i << ", \"handler_rva\": \""
           << hex32(table.handlers[i]) << "\"}"
           << ((i + 1u < kSelectorCount) ? ",\n" : "\n");
    }
    os << "  ]\n}\n";
    return os.str();
}
bool write_table_directory(const std::vector<Candidate>& tables,
                           const std::string& directory, std::string* error) {
    std::error_code ec;
    std::filesystem::create_directories(directory, ec);
    if (ec) {
        if (error) *error = "cannot create directory: " + directory;
        return false;
    }
    std::ostringstream manifest;
    manifest << "{\n  \"table_count\": " << tables.size() << ",\n"
             << "  \"tables\": [\n";
    for (std::size_t i = 0u; i < tables.size(); ++i) {
        const std::string name = "table_" + hex32(tables[i].base_rva) + ".json";
        const std::string path =
            (std::filesystem::path(directory) / name).string();
        if (!write_text_file(path, to_canonical_json(tables[i]), error))
            return false;
        manifest << "    {\"base_rva\": \"" << hex32(tables[i].base_rva)
                 << "\", \"file\": \"" << name << "\", \"entries\": 256, "
                 << "\"idiom_backed\": "
                 << (tables[i].idiom_backed ? "true" : "false") << "}"
                 << ((i + 1u < tables.size()) ? ",\n" : "\n");
    }
    manifest << "  ]\n}\n";
    return write_text_file((std::filesystem::path(directory) / "tables_manifest.json").string(),
                           manifest.str(), error);
}
bool load_xut_manifest(const std::string& path, XutManifest* out,
                       std::string* error) {
    std::string text;
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        if (error) *error = "cannot open XUT manifest: " + path;
        return false;
    }
    text.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    Json root;
    JsonParser parser(text);
    if (!parser.parse(&root, error)) return false;
    const Json* sections = root.find("sections");
    if (sections == nullptr || sections->kind != Json::Kind::Array) {
        if (error) *error = "XUT manifest has no sections array";
        return false;
    }
    out->sections.clear();
    for (const Json& item : sections->array) {
        const Json* status = item.find("status");
        XutSection s;
        const Json* name = item.find("name");
        if (name != nullptr && name->kind == Json::Kind::String) s.name = name->text;
        s.recovered = status != nullptr && status->kind == Json::Kind::String &&
                      status->text == "recovered";
        if (!s.recovered) {
            out->sections.push_back(std::move(s));
            continue;
        }
        if (!json_u32(item.find("plaintext_rva"), &s.plaintext_rva) ||
            !json_u32(item.find("size"), &s.size) ||
            !json_u32(item.find("cipher_file_offset"), &s.cipher_file_offset) ||
            !json_u32(item.find("key_offset"), &s.key_offset)) {
            if (error) *error = "XUT manifest section has incomplete recovery data: " + s.name;
            return false;
        }
        out->sections.push_back(std::move(s));
    }
    return true;
}
bool materialize_xut(const std::vector<std::uint8_t>& protected_bytes,
                     const std::vector<std::uint8_t>& keystream,
                     const XutManifest& manifest, const PEImage& protected_image,
                     std::vector<std::uint8_t>* out, std::string* error) {
    const std::uint32_t image_size = protected_image.size_of_image();
    out->assign(image_size, 0u);
    const std::size_t header_bytes =
        std::min<std::size_t>(image_size, protected_image.bytes().size());
    for (const Section& s : protected_image.sections()) {
        if (s.raw_size == 0u) continue;
        const std::uint64_t end = static_cast<std::uint64_t>(s.rva) + s.raw_size;
        if (end > image_size) continue;
        const std::size_t src = s.raw_ptr;
        if (src + s.raw_size > protected_bytes.size()) continue;
        std::copy(protected_bytes.begin() + static_cast<std::ptrdiff_t>(src),
                  protected_bytes.begin() + static_cast<std::ptrdiff_t>(src + s.raw_size),
                  out->begin() + static_cast<std::ptrdiff_t>(s.rva));
    }
    std::copy(protected_bytes.begin(),
              protected_bytes.begin() + static_cast<std::ptrdiff_t>(header_bytes),
              out->begin());
    for (const XutSection& s : manifest.sections) {
        if (!s.recovered) continue;
        const std::uint64_t dend = static_cast<std::uint64_t>(s.plaintext_rva) + s.size;
        const std::uint64_t cend = static_cast<std::uint64_t>(s.cipher_file_offset) + s.size;
        const std::uint64_t kend = static_cast<std::uint64_t>(s.key_offset) + s.size;
        if (dend > image_size || cend > protected_bytes.size() ||
            kend > keystream.size()) {
            if (error) *error = "XUT section out of bounds: " + s.name;
            return false;
        }
        for (std::uint32_t i = 0u; i < s.size; ++i) {
            (*out)[static_cast<std::size_t>(s.plaintext_rva) + i] =
                static_cast<std::uint8_t>(
                    protected_bytes[static_cast<std::size_t>(s.cipher_file_offset) + i] ^
                    keystream[static_cast<std::size_t>(s.key_offset) + i]);
        }
    }
    return true;
}
bool load_map_expectation(const std::string& path, std::uint32_t* base_rva,
                          std::array<std::uint32_t, kSelectorCount>* handlers,
                          std::string* error) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        if (error) *error = "cannot open bulk map: " + path;
        return false;
    }
    const std::string text((std::istreambuf_iterator<char>(in)),
                           std::istreambuf_iterator<char>());
    Json root;
    JsonParser parser(text);
    if (!parser.parse(&root, error)) return false;
    if (!json_u32(root.find("table_rva"), base_rva)) {
        if (error) *error = "bulk map has no table_rva";
        return false;
    }
    const Json* list = root.find("full_handler_rvas");
    if (list == nullptr || list->kind != Json::Kind::Array ||
        list->array.size() != kSelectorCount) {
        if (error) *error = "bulk map has no 256-entry full_handler_rvas";
        return false;
    }
    for (std::size_t i = 0u; i < kSelectorCount; ++i) {
        if (!json_u32(&list->array[i], &(*handlers)[i])) {
            if (error) *error = "bulk map full_handler_rvas entry " + std::to_string(i) +
                                " is not a uint32";
            return false;
        }
    }
    return true;
}
VerifyReport compare_table(const Candidate& table, std::uint32_t expected_base,
                           const std::array<std::uint32_t, kSelectorCount>& expected) {
    VerifyReport report;
    report.base_match = (table.base_rva == expected_base);
    std::vector<std::uint32_t> a(table.handlers.begin(), table.handlers.end());
    std::vector<std::uint32_t> b(expected.begin(), expected.end());
    for (std::size_t i = 0u; i < kSelectorCount; ++i) {
        ++report.compared;
        if (a[i] == b[i]) {
            ++report.order_matches;
        } else if (report.first_diffs.size() < 8u) {
            report.first_diffs.emplace_back(
                i, std::make_pair(a[i], b[i]));
        }
    }
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    for (std::size_t i = 0u; i < kSelectorCount; ++i)
        if (a[i] == b[i]) ++report.set_matches;
    report.mismatches = report.compared - report.order_matches;
    return report;
}
bool validate_candidate(const PEImage& image, const Candidate& table) {
    if (table.base_rva == 0u || table.base_rva >= image.size_of_image()) return false;
    std::set<std::uint32_t> seen;
    for (std::size_t i = 0u; i < kSelectorCount; ++i) {
        const std::uint32_t handler = table.handlers[i];
        if (handler == 0u) return false;
        if (handler >= image.size_of_image()) return false;
        if (!image.rva_in_exec(handler)) return false;
        if (!seen.insert(handler).second) return false;
    }
    if (seen.size() != kSelectorCount) return false;
    if (table.exec_hits != kSelectorCount || table.nulls != 0u) return false;
    if (table.distinct != kSelectorCount) return false;
    if (table.distinct_gaps < kMinDistinctGaps) return false;
    return true;
}
bool load_map_directory(const std::string& directory, std::vector<MapExpectation>* out, std::string* error) {
    std::error_code ec;
    std::filesystem::directory_iterator it(directory, ec);
    if (ec) {
        if (error) *error = "cannot open map directory";
        return false;
    }
    std::vector<std::string> paths;
    while (it != std::filesystem::directory_iterator()) {
        if (it->path().extension().string() == ".json") paths.push_back(it->path().string());
        it.increment(ec);
        if (ec) break;
    }
    std::sort(paths.begin(), paths.end());
    out->clear();
    for (const std::string& path : paths) {
        MapExpectation map;
        map.path = std::filesystem::path(path).filename().string();
        if (!load_map_expectation(path, &map.base_rva, &map.handlers, error)) continue;
        out->push_back(std::move(map));
    }
    if (out->empty()) {
        if (error) *error = "no usable verified map in directory";
        return false;
    }
    return true;
}
bool auto_extract(const PEImage& image, const std::vector<MapExpectation>& maps, AutoResult* out, std::string* error) {
    out->status = AutoResult::Status::Fail;
    out->code = "NO_TABLE";
    out->candidates = 0u;
    out->proven.clear();
    std::vector<Candidate> candidates;
    if (!extract_tables(image, &candidates, error)) {
        out->code = "NO_TABLE";
        return false;
    }
    out->candidates = candidates.size();
    for (const Candidate& candidate : candidates) {
        if (!validate_candidate(image, candidate)) continue;
        for (const MapExpectation& map : maps) {
            if (map.base_rva != candidate.base_rva) continue;
            const VerifyReport report = compare_table(candidate, map.base_rva, map.handlers);
            if (!report.base_match) continue;
            if (report.order_matches != kSelectorCount || report.set_matches != kSelectorCount) continue;
            ProvenTable proven;
            proven.base_rva = candidate.base_rva;
            proven.order_matches = report.order_matches;
            proven.set_matches = report.set_matches;
            proven.map_path = map.path;
            proven.table = candidate;
            out->proven.push_back(std::move(proven));
            break;
        }
    }
    if (out->proven.empty()) {
        out->code = "NO_PROOF";
        if (error) *error = "no extracted table is provable against the verified maps";
        return false;
    }
    out->status = AutoResult::Status::Proven;
    out->code = "OK";
    return true;
}
std::string auto_status_json(const AutoResult& result) {
    std::ostringstream os;
    os << "{\"status\":\"" << (result.status == AutoResult::Status::Proven ? "PROVEN" : "FAIL")
       << "\",\"code\":\"" << result.code << "\",\"candidates\":" << result.candidates
       << ",\"proven\":" << result.proven.size() << ",\"tables\":[";
    for (std::size_t i = 0u; i < result.proven.size(); ++i) {
        const ProvenTable& p = result.proven[i];
        os << "{\"base\":\"" << hex32(p.base_rva) << "\",\"map\":\"" << p.map_path
           << "\",\"selectors\":" << p.order_matches << ",\"order\":" << p.order_matches
           << ",\"set\":" << p.set_matches << "}" << ((i + 1u < result.proven.size()) ? "," : "");
    }
    os << "]}\n";
    return os.str();
}
int auto_cli(const std::vector<std::string>& args, std::string* stdout_text, std::string* stderr_text) {
    stdout_text->clear();
    stderr_text->clear();
    auto fail = [stderr_text](const std::string& reason, int code) {
        *stderr_text = "cannot derive table: " + reason + "\n";
        return code;
    };
    std::string image_path;
    std::string map_path;
    std::string maps_dir;
    std::string output_path;
    std::string output_dir;
    for (std::size_t i = 0u; i < args.size(); ++i) {
        const std::string& arg = args[i];
        if (arg != "--image" && arg != "--map" && arg != "--maps" && arg != "--output" && arg != "--output-dir") return fail("unknown argument: " + arg, 2);
        if (i + 1u >= args.size()) return fail("missing value for " + arg, 2);
        const std::string value = args[++i];
        if (arg == "--image") image_path = value;
        else if (arg == "--map") map_path = value;
        else if (arg == "--maps") maps_dir = value;
        else if (arg == "--output") output_path = value;
        else output_dir = value;
    }
    if (image_path.empty() || (map_path.empty() && maps_dir.empty())) return fail("--image and one of --map/--maps are required", 1);
    PEImage image;
    std::string error;
    if (!image.load_file(image_path, &error)) return fail(error.empty() ? "cannot load image" : error, 1);
    std::vector<MapExpectation> maps;
    if (!map_path.empty()) {
        MapExpectation map;
        map.path = std::filesystem::path(map_path).filename().string();
        if (!load_map_expectation(map_path, &map.base_rva, &map.handlers, &error)) return fail(error.empty() ? "cannot load map" : error, 1);
        maps.push_back(std::move(map));
    } else {
        if (!load_map_directory(maps_dir, &maps, &error)) return fail(error.empty() ? "cannot load map directory" : error, 1);
    }
    AutoResult result;
    if (!auto_extract(image, maps, &result, &error)) {
        const std::string reason = error.empty() ? result.code : error;
        return fail(reason, 1);
    }
    const std::string status = auto_status_json(result);
    if (!output_path.empty() && !write_text_file(output_path, to_canonical_json(result.proven[0u].table), &error)) return fail(error.empty() ? "cannot write output table" : error, 1);
    if (!output_dir.empty()) {
        std::vector<Candidate> proven_tables;
        for (const ProvenTable& p : result.proven) proven_tables.push_back(p.table);
        if (!write_table_directory(proven_tables, output_dir, &error)) return fail(error.empty() ? "cannot write output directory" : error, 1);
    }
    *stdout_text = status;
    return 0;
}
}
