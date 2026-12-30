#include <string>
#include "utils.hpp"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>
namespace vmp312 {
namespace util {
namespace {
const char kHexLower[] = "0123456789abcdef";
const char kHexUpper[] = "0123456789ABCDEF";
const char kBase64Std[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
const char kBase64Url[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
std::uint32_t rotl32(std::uint32_t x, unsigned n) noexcept {
    return (x << n) | (x >> (32 - n));
}
std::uint32_t sh1_round(std::uint32_t a, std::uint32_t b, std::uint32_t c,
                        std::uint32_t d, std::uint32_t e, std::uint32_t w,
                        unsigned k) noexcept {
    std::uint32_t f = 0;
    std::uint32_t constant = 0;
    if (k < 20) {
        f = (b & c) | (~b & d);
        constant = 0x5A827999u;
    } else if (k < 40) {
        f = b ^ c ^ d;
        constant = 0x6ED9EBA1u;
    } else if (k < 60) {
        f = (b & c) | (b & d) | (c & d);
        constant = 0x8F1BBCDCu;
    } else {
        f = b ^ c ^ d;
        constant = 0xCA62C1D6u;
    }
    return rotl32(a, 5) + f + e + constant + w;
}
std::array<std::uint32_t, 5> sha1(const std::uint8_t *data, std::size_t size) {
    std::array<std::uint32_t, 5> h = {{0x67452301u, 0xEFCDAB89u, 0x98BADCFEu,
                                       0x10325476u, 0xC3D2E1F0u}};
    static const std::uint8_t kEmpty = 0;
    if (!data) data = &kEmpty;
    std::vector<std::uint8_t> msg(data, data + size);
    const std::uint64_t bit_size = static_cast<std::uint64_t>(size) * 8u;
    msg.push_back(0x80);
    while ((msg.size() % 64) != 56) msg.push_back(0);
    for (int i = 7; i >= 0; --i)
        msg.push_back(static_cast<std::uint8_t>(bit_size >> (8 * i)));
    for (std::size_t off = 0; off < msg.size(); off += 64) {
        std::uint32_t w[80] = {0};
        for (int i = 0; i < 16; ++i) {
            const std::size_t p = off + static_cast<std::size_t>(i) * 4;
            w[i] = (static_cast<std::uint32_t>(msg[p]) << 24) |
                   (static_cast<std::uint32_t>(msg[p + 1]) << 16) |
                   (static_cast<std::uint32_t>(msg[p + 2]) << 8) |
                   static_cast<std::uint32_t>(msg[p + 3]);
        }
        for (int i = 16; i < 80; ++i)
            w[i] = rotl32(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        std::uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; ++i) {
            const std::uint32_t t = sh1_round(a, b, c, d, e, w[i],
                                              static_cast<unsigned>(i));
            e = d;
            d = c;
            c = rotl32(b, 30);
            b = a;
            a = t;
        }
        h[0] += a;
        h[1] += b;
        h[2] += c;
        h[3] += d;
        h[4] += e;
    }
    return h;
}
std::uint64_t xorshift64(std::uint64_t &state) noexcept {
    std::uint64_t x = state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    state = x;
    return x;
}
}
bool hex_nibble(char c, std::uint8_t &value) noexcept {
    if (c >= '0' && c <= '9') { value = static_cast<std::uint8_t>(c - '0'); return true; }
    if (c >= 'a' && c <= 'f') { value = static_cast<std::uint8_t>(c - 'a' + 10); return true; }
    if (c >= 'A' && c <= 'F') { value = static_cast<std::uint8_t>(c - 'A' + 10); return true; }
    return false;
}
std::string hex_encode(const void *data, std::size_t size, bool upper) {
    if (!data) size = 0;
    const char *table = upper ? kHexUpper : kHexLower;
    const auto *p = static_cast<const std::uint8_t *>(data);
    std::string out;
    out.resize(size * 2);
    for (std::size_t i = 0; i < size; ++i) {
        out[i * 2] = table[p[i] >> 4];
        out[i * 2 + 1] = table[p[i] & 0x0F];
    }
    return out;
}
std::string hex_encode_upper(const void *data, std::size_t size) {
    return hex_encode(data, size, true);
}
std::vector<std::uint8_t> hex_decode(const char *text, std::size_t length) {
    std::vector<std::uint8_t> out;
    if (!text) return out;
    out.reserve(length / 2);
    std::size_t i = 0;
    while (i + 1 < length) {
        if (text[i] == ' ' || text[i] == '\t' || text[i] == '\r' || text[i] == '\n') {
            ++i;
            continue;
        }
        std::uint8_t hi = 0, lo = 0;
        if (!hex_nibble(text[i], hi) || !hex_nibble(text[i + 1], lo)) return {};
        out.push_back(static_cast<std::uint8_t>((hi << 4) | lo));
        i += 2;
        while (i < length && (text[i] == ' ' || text[i] == '\t')) ++i;
    }
    return out;
}
std::vector<std::uint8_t> hex_decode(const std::string &text) {
    return hex_decode(text.data(), text.size());
}
std::string hex_dump(const void *data, std::size_t size,
                     std::size_t bytes_per_line, std::uint64_t base_address) {
    if (!data) size = 0;
    if (bytes_per_line == 0) bytes_per_line = 16;
    const auto *p = static_cast<const std::uint8_t *>(data);
    std::string out;
    char buf[32];
    for (std::size_t off = 0; off < size; off += bytes_per_line) {
        std::snprintf(buf, sizeof(buf), "%016llx  ",
                      static_cast<unsigned long long>(base_address + off));
        out += buf;
        const std::size_t n = std::min(bytes_per_line, size - off);
        for (std::size_t i = 0; i < bytes_per_line; ++i) {
            if (i < n) {
                std::snprintf(buf, sizeof(buf), "%02x", p[off + i]);
                out += buf;
            } else {
                out += "  ";
            }
            out += (i % 8 == 7) ? "  " : " ";
        }
        out += " |";
        for (std::size_t i = 0; i < n; ++i) {
            const std::uint8_t c = p[off + i];
            out += (c >= 0x20 && c <= 0x7E) ? static_cast<char>(c) : '.';
        }
        out += "|\n";
    }
    return out;
}
std::uint32_t crc32_table_entry(std::uint32_t index) noexcept {
    std::uint32_t c = index;
    for (int k = 0; k < 8; ++k)
        c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
    return c;
}
std::uint32_t crc32_update(std::uint32_t crc, const void *data,
                           std::size_t size) noexcept {
    if (!data) size = 0;
    const auto *p = static_cast<const std::uint8_t *>(data);
    std::uint32_t c = crc;
    for (std::size_t i = 0; i < size; ++i)
        c = crc32_table_entry((c ^ p[i]) & 0xFFu) ^ (c >> 8);
    return c;
}
std::uint32_t crc32_raw(const void *data, std::size_t size) noexcept {
    return crc32_update(0xFFFFFFFFu, data, size);
}
std::uint32_t crc32(const void *data, std::size_t size) noexcept {
    return ~crc32_raw(data, size);
}
std::uint16_t crc16_ccitt(const void *data, std::size_t size) noexcept {
    if (!data) size = 0;
    const auto *p = static_cast<const std::uint8_t *>(data);
    std::uint16_t crc = 0xFFFFu;
    for (std::size_t i = 0; i < size; ++i) {
        crc ^= static_cast<std::uint16_t>(static_cast<std::uint16_t>(p[i]) << 8);
        for (int k = 0; k < 8; ++k)
            crc = (crc & 0x8000u) ? static_cast<std::uint16_t>((crc << 1) ^ 0x1021u)
                                  : static_cast<std::uint16_t>(crc << 1);
    }
    return crc;
}
bool lzma_props_decode(std::uint8_t props, LzmaProps &out) noexcept {
    if (props > 224u) return false;
    out.lc = props % 9u;
    props = static_cast<std::uint8_t>(props / 9u);
    out.lp = props % 5u;
    out.pb = props / 5u;
    out.dictionary_size = 1u << 13;
    return true;
}
std::uint8_t lzma_props_encode(std::uint32_t lc, std::uint32_t lp,
                               std::uint32_t pb,
                               std::uint32_t dictionary_size) noexcept {
    (void)dictionary_size;
    if (lc > 8 || lp > 4 || pb > 4) return 0;
    return static_cast<std::uint8_t>((pb * 5 + lp) * 9 + lc);
}
std::uint32_t adler32(const void *data, std::size_t size) noexcept {
    if (!data) size = 0;
    const auto *p = static_cast<const std::uint8_t *>(data);
    std::uint32_t a = 1, b = 0;
    for (std::size_t i = 0; i < size; ++i) {
        a = (a + p[i]) % 65521u;
        b = (b + a) % 65521u;
    }
    return (b << 16) | a;
}
std::vector<std::uint8_t> rle_compress(const std::uint8_t *data, std::size_t size) {
    std::vector<std::uint8_t> out;
    if (!data) size = 0;
    std::size_t i = 0;
    while (i < size) {
        std::size_t run = 1;
        while (i + run < size && data[i + run] == data[i] && run < 256) ++run;
        out.push_back(static_cast<std::uint8_t>(run - 1));
        out.push_back(data[i]);
        i += run;
    }
    return out;
}
std::vector<std::uint8_t> rle_decompress(const std::uint8_t *data, std::size_t size) {
    std::vector<std::uint8_t> out;
    if (!data) size = 0;
    std::size_t i = 0;
    while (i + 1 < size) {
        const std::size_t count = static_cast<std::size_t>(data[i]) + 1;
        const std::uint8_t value = data[i + 1];
        if (out.size() + count > 64u * 1024u * 1024u) return {};
        out.insert(out.end(), count, value);
        i += 2;
    }
    if (i != size) return {};
    return out;
}
std::vector<std::uint8_t> lz_compress(const std::uint8_t *data, std::size_t size) {
    std::vector<std::uint8_t> out;
    if (!data) size = 0;
    std::size_t i = 0;
    while (i < size) {
        std::size_t best_len = 0, best_dist = 0;
        const std::size_t max_len = std::min<std::size_t>(18, size - i);
        const std::size_t start = (i > 8) ? i - 8 : 0;
        for (std::size_t j = start; j < i; ++j) {
            std::size_t len = 0;
            while (len < max_len && data[j + len] == data[i + len]) ++len;
            if (len > best_len && len >= 3) {
                best_len = len;
                best_dist = i - j;
            }
        }
        if (best_len >= 3) {
            const std::uint8_t tag = static_cast<std::uint8_t>(
                0x80u | (((7u + best_dist) & 0x0Fu) << 4) | ((best_len - 3) & 0x0Fu));
            out.push_back(tag);
            i += best_len;
        } else {
            out.push_back(static_cast<std::uint8_t>(data[i]));
            ++i;
        }
    }
    return out;
}
std::vector<std::uint8_t> lz_decompress(const std::uint8_t *data, std::size_t size) {
    std::vector<std::uint8_t> out;
    if (!data) size = 0;
    for (std::size_t i = 0; i < size; ++i) {
        const std::uint8_t tag = data[i];
        if (tag < 0x80u) {
            out.push_back(tag);
            continue;
        }
        const unsigned high = (tag >> 4) & 0x0Fu;
        if (high < 8u) return {};
        const std::size_t dist = high - 7u;
        const std::size_t len = (tag & 0x0Fu) + 3;
        if (dist > out.size()) return {};
        if (out.size() + len > 64u * 1024u * 1024u) return {};
        for (std::size_t k = 0; k < len; ++k)
            out.push_back(out[out.size() - dist]);
    }
    return out;
}
std::vector<std::uint8_t> zlib_store_compress(const std::uint8_t *data,
                                               std::size_t size) {
    static const std::uint8_t kEmpty = 0;
    if (!data) data = &kEmpty;
    if (!size) {                                                }
    std::vector<std::uint8_t> out;
    out.push_back(0x78);
    out.push_back(0x01);
    std::size_t off = 0;
    do {
        const std::size_t n = std::min<std::size_t>(65535, size - off);
        const std::uint16_t len = static_cast<std::uint16_t>(n);
        const std::uint16_t nlen = static_cast<std::uint16_t>(~len);
        out.push_back(off + n == size ? 1u : 0u);
        out.push_back(static_cast<std::uint8_t>(len));
        out.push_back(static_cast<std::uint8_t>(len >> 8));
        out.push_back(static_cast<std::uint8_t>(nlen));
        out.push_back(static_cast<std::uint8_t>(nlen >> 8));
        out.insert(out.end(), data + off, data + off + n);
        off += n;
    } while (off < size);
    const std::uint32_t a = adler32(data, size);
    for (int shift = 24; shift >= 0; shift -= 8)
        out.push_back(static_cast<std::uint8_t>(a >> shift));
    return out;
}
std::vector<std::uint8_t> zlib_store_decompress(const std::uint8_t *data,
                                                 std::size_t size) {
    if (!data || size < 6) return {};
    if (data[0] != 0x78 || (data[1] & 0x0F) != 0x01) return {};
    std::vector<std::uint8_t> out;
    std::size_t p = 2;
    bool final = false;
    while (!final && p + 5 <= size) {
        final = (data[p] & 1u) != 0;
        if ((data[p] & 0x06u) != 0) return {};
        const std::size_t len = static_cast<std::size_t>(data[p + 1]) |
                                (static_cast<std::size_t>(data[p + 2]) << 8);
        const std::size_t nlen = static_cast<std::size_t>(data[p + 3]) |
                                 (static_cast<std::size_t>(data[p + 4]) << 8);
        if ((len ^ 0xFFFFu) != nlen || p + 5 + len + 4 > size) return {};
        out.insert(out.end(), data + p + 5, data + p + 5 + len);
        p += 5 + len;
    }
    if (!final || p + 4 != size) return {};
    std::uint32_t want = 0;
    for (int k = 0; k < 4; ++k)
        want = (want << 8) | data[p + static_cast<std::size_t>(k)];
    if (want != adler32(out.data(), out.size())) return {};
    return out;
}
bool is_path_separator(char c) noexcept { return c == '/' || c == '\\'; }
const char *path_file_name(const char *name) noexcept {
    if (!name) return nullptr;
    const char *res = name;
    for (const char *p = name; *p; ++p) {
        const bool sep = is_path_separator(p[0]) || p[0] == ':';
        if (sep && !is_path_separator(p[1])) res = p + 1;
    }
    return res;
}
const char *path_extension(const char *name) noexcept {
    if (!name) return nullptr;
    const char *p = path_file_name(name);
    const char *res = nullptr;
    for (; *p; ++p) {
        if (*p == ' ') res = nullptr;
        else if (*p == '.') res = p;
    }
    return res ? res : p;
}
std::string extract_file_path(const char *name) {
    if (!name) return {};
    return std::string(name, static_cast<std::size_t>(path_file_name(name) - name));
}
std::string extract_file_name(const char *name) {
    if (!name) return {};
    return std::string(path_file_name(name));
}
std::string extract_file_ext(const char *name) {
    if (!name) return {};
    return std::string(path_extension(name));
}
std::string change_file_ext(const char *name, const char *ext) {
    if (!name) return {};
    std::string res(name, static_cast<std::size_t>(path_extension(name) - name));
    if (ext) res += ext;
    return res;
}
static bool path_is_absolute(const char *name) noexcept {
    if (!name || !*name) return false;
    if (is_path_separator(name[0])) return true;
    return name[0] != '\0' && name[1] == ':';
}
std::string combine_paths(const char *path, const char *file_name) {
    if (!file_name) return {};
    if (!path || !*path || path_is_absolute(file_name)) return file_name;
    std::string res(path);
    if (!is_path_separator(res.back())) res += '\\';
    return res + file_name;
}
std::string subtract_path(const char *path, const char *file_name) {
    if (!path || !*path || !file_name || path_is_absolute(file_name) == false)
        return file_name ? file_name : std::string();
    const char *p = path;
    const char *f = file_name;
    while (*f) {
        const char pc = *p ? *p : '\0';
        const char fc = *f;
        if (pc != fc) {
            if (is_path_separator(fc) && is_path_separator(pc)) { ++p; ++f; continue; }
            if (pc == '\0')
                return std::string(is_path_separator(fc) ? f + 1 : f);
            return file_name;
        }
        ++p;
        ++f;
    }
    return file_name;
}
std::string normalize_path(const char *path) {
    if (!path) return {};
    std::string in(path);
    for (char &c : in) if (c == '/') c = '\\';
    std::string prefix;
    std::size_t pos = 0;
    if (in.size() >= 2 && in[1] == ':') {
        prefix = in.substr(0, 2);
        pos = 2;
        if (pos < in.size() && in[pos] == '\\') { prefix += '\\'; ++pos; }
    } else if (!in.empty() && in[0] == '\\') {
        if (in.size() >= 2 && in[1] == '\\') { prefix = "\\\\"; pos = 2; }
        else { prefix = "\\"; pos = 1; }
    }
    std::vector<std::string> parts;
    std::string part;
    const auto flush = [&]() {
        if (part.empty() || part == ".") { part.clear(); return; }
        if (part == "..") {
            if (!parts.empty() && parts.back() != "..") parts.pop_back();
            else if (prefix.empty()) parts.push_back("..");
        } else {
            parts.push_back(part);
        }
        part.clear();
    };
    for (; pos <= in.size(); ++pos) {
        if (pos == in.size() || in[pos] == '\\') flush();
        else part += in[pos];
    }
    std::string out = prefix;
    for (std::size_t i = 0; i < parts.size(); ++i) {
        if (i || (!out.empty() && out.back() != '\\')) out += '\\';
        out += parts[i];
    }
    if (out.empty() && !prefix.empty()) out = prefix;
    return out;
}
std::string get_current_path() {
    std::error_code ec;
    auto p = std::filesystem::current_path(ec);
    return ec ? std::string() : p.generic_string();
}
std::string get_executable_path() {
    try {
        const std::string self = std::filesystem::read_symlink(
            std::filesystem::path("/proc/self/exe")).string();
        const std::string dir = extract_file_path(self.c_str());
        return dir.empty() ? self : dir;
    } catch (...) {
        return get_current_path();
    }
}
bool file_exists(const char *name) noexcept {
    if (!name || !*name) return false;
    std::error_code ec;
    return std::filesystem::exists(std::filesystem::path(name), ec);
}
std::string expand_environment_variables(const char *path) {
    if (!path) return {};
    std::string in(path), out;
    std::size_t pos = 0;
    while (pos < in.size()) {
        const std::size_t open = in.find('%', pos);
        if (open == std::string::npos) { out += in.substr(pos); break; }
        const std::size_t close = in.find('%', open + 1);
        if (close == std::string::npos) { out += in.substr(pos); break; }
        out += in.substr(pos, open - pos);
        const std::string name = in.substr(open + 1, close - open - 1);
        const char *value = std::getenv(name.c_str());
        out += value ? value : in.substr(open, close - open + 1);
        pos = close + 1;
    }
    return out;
}
std::string get_temp_file_path_name(const char *extension) {
    std::error_code ec;
    auto dir = std::filesystem::temp_directory_path(ec);
    if (ec) dir = std::filesystem::path(".");
    std::uint64_t state = static_cast<std::uint64_t>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count());
    for (int attempt = 0; attempt < 64; ++attempt) {
        std::string name = "vmp312_" +
            hex_encode(&state, sizeof(state)) + "_" +
            std::to_string(xorshift64(state) & 0xFFFFFFFFu) +
            (extension ? extension : ".tmp");
        auto candidate = dir / name;
        if (!std::filesystem::exists(candidate, ec)) return candidate.generic_string();
    }
    return (dir / "vmp312.tmp").generic_string();
}
bool create_directories(const char *path) {
    if (!path || !*path) return false;
    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::path(path), ec);
    return !ec;
}
bool file_delete(const char *name) noexcept {
    if (!name) return false;
    std::error_code ec;
    return std::filesystem::remove(std::filesystem::path(name), ec);
}
bool file_copy(const char *src, const char *dest) noexcept {
    if (!src || !dest) return false;
    std::error_code ec;
    std::filesystem::copy_file(std::filesystem::path(src),
                               std::filesystem::path(dest),
                               std::filesystem::copy_options::overwrite_existing, ec);
    return !ec;
}
bool x86_is_prefix(std::uint8_t byte, bool x64) noexcept {
    switch (byte) {
    case 0xF0: case 0xF2: case 0xF3:
    case 0x2E: case 0x36: case 0x3E: case 0x26: case 0x64: case 0x65:
    case 0x66: case 0x67:
        return true;
    case 0x40: case 0x41: case 0x42: case 0x43:
    case 0x44: case 0x45: case 0x46: case 0x47:
    case 0x48: case 0x49: case 0x4A: case 0x4B:
    case 0x4C: case 0x4D: case 0x4E: case 0x4F:
        return x64;
    default:
        return false;
    }
}
X86Insn x86_decode_length(const std::uint8_t *code, std::size_t size,
                          bool x64) noexcept {
    X86Insn res = {0, 0, false};
    if (!code || size == 0) return res;
    std::size_t i = 0;
    bool operand16 = false, address32 = true;
    bool rex_w = false, rex_b = false, rex_x = false;
    while (i < size && x86_is_prefix(code[i], x64)) {
        const std::uint8_t p = code[i];
        if (p == 0x66) operand16 = true;
        else if (p == 0x67) address32 = !x64;
        else if (x64 && p >= 0x40 && p <= 0x4F) {
            rex_w = (p & 8) != 0;
            rex_x = (p & 2) != 0;
            rex_b = (p & 1) != 0;
        }
        ++i;
    }
    if (i >= size) return res;
    std::uint8_t op = code[i++];
    res.mnemonic = op;
    bool has_modrm = false;
    bool imm_bytes = false;
    bool imm_word = false;
    std::size_t disp_bytes = 0;
    if (op == 0x0F) {
        if (i >= size) return res;
        op = code[i++];
        res.mnemonic = op;
        has_modrm = (op != 0x0B && op != 0x77);
        if (op >= 0x80 && op <= 0x8F) {
            has_modrm = false;
            imm_bytes = true;
            imm_word = true;
        }
        if (op == 0x70 || op == 0x71 || op == 0x72 || op == 0x73 ||
            (op >= 0xC2 && op <= 0xC6)) {
            imm_bytes = true;
            imm_word = false;
        }
    } else {
        switch (op) {
        case 0x04: case 0x0C: case 0x14: case 0x1C: case 0x24: case 0x2C:
        case 0x34: case 0x3C: case 0xA8: imm_bytes = true; break;
        case 0x05: case 0x0D: case 0x15: case 0x1D: case 0x25: case 0x2D:
        case 0x35: case 0x3D: case 0xA9: imm_bytes = true; imm_word = true; break;
        case 0x68: case 0x6A: imm_bytes = true; break;
        case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75:
        case 0x76: case 0x77: case 0x78: case 0x79: case 0x7A: case 0x7B:
        case 0x7C: case 0x7D: case 0x7E: case 0x7F: case 0xEB: case 0xE0:
        case 0xE1: case 0xE2: case 0xE3: imm_bytes = true; break;
        case 0xE9: case 0xEA: case 0xE8: imm_bytes = true; imm_word = true; break;
        case 0x9A: imm_bytes = true; break;
        case 0xC2: case 0xCA: imm_word = true; imm_bytes = true; break;
        case 0xE4: case 0xE5: case 0xE6: case 0xE7: imm_bytes = true; break;
        case 0xA0: case 0xA1: case 0xA2: case 0xA3: disp_bytes = x64 ? 8 : 4; break;
        case 0x6B: case 0x69: has_modrm = true; imm_bytes = true; break;
        case 0x80: case 0x82: case 0x83: case 0x6C: case 0x6D:
            has_modrm = true; imm_bytes = true; break;
        case 0x81: has_modrm = true; imm_bytes = true; imm_word = true; break;
        case 0xC0: case 0xC1: case 0xD0: case 0xD1: case 0xD2: case 0xD3:
        case 0xF6: case 0xF7: case 0xFE: case 0xFF: case 0x8F:
        case 0xC6: case 0xC7: case 0x0F:
            has_modrm = true;
            if (op == 0xC6) imm_bytes = true;
            if (op == 0xC7) { imm_bytes = true; imm_word = true; }
            if (op == 0xF6) imm_bytes = true;
            if (op == 0xF7) { imm_bytes = true; imm_word = true; }
            break;
        case 0xCD: imm_bytes = true; break;
        case 0x9B: case 0x90: case 0x91: case 0x92: case 0x93: case 0x94:
        case 0x95: case 0x96: case 0x97: case 0xC3: case 0xC9: case 0xCB:
        case 0xCC: case 0xCF: case 0xF4: case 0xFD: case 0xFC: case 0xF8:
        case 0xF9: case 0x9C: case 0x9D: case 0x9E: case 0x9F: case 0xC4:
        case 0xC5: case 0xD4: case 0xD5: case 0xD6: case 0xD7:
            has_modrm = false; break;
        default:
            has_modrm = true;
            break;
        }
    }
    if (has_modrm) {
        if (i >= size) return res;
        const std::uint8_t modrm = code[i++];
        const unsigned mod = modrm >> 6;
        const unsigned rm = modrm & 7;
        if (mod != 3) {
            bool need_sib = (rm == 4);
            if (need_sib && i < size) {
                const std::uint8_t sib = code[i++];
                (void)sib;
                if (mod == 0 && (sib & 7) == 5) disp_bytes = 4;
            }
            if (mod == 0 && rm == 5) disp_bytes = 4;
            else if (mod == 1) disp_bytes = 1;
            else if (mod == 2) disp_bytes = address32 ? 4 : 2;
        }
        const unsigned reg = (modrm >> 3) & 7;
        if (op == 0xF6 && reg == 0) imm_bytes = true;
        if (op == 0xF7 && reg == 0) { imm_bytes = true; imm_word = true; }
        if ((op == 0xC0 || op == 0xC1 || op == 0xD0 || op == 0xD1 ||
             op == 0xD2 || op == 0xD3) && reg == 6) { imm_bytes = true; imm_word = false; }
        (void)rex_w;
        (void)rex_b;
        (void)rex_x;
    }
    if (i + disp_bytes > size) return res;
    i += disp_bytes;
    std::size_t imm = 0;
    if (imm_bytes) imm = imm_word ? (operand16 ? 2u : 4u) : 1u;
    if (i + imm > size) return res;
    i += imm;
    res.length = static_cast<std::uint8_t>(i);
    res.valid = true;
    return res;
}
std::size_t x86_instruction_length(const std::uint8_t *code, std::size_t size,
                                   bool x64) noexcept {
    return x86_decode_length(code, size, x64).length;
}
std::string disassemble_hex(const std::uint8_t *code, std::size_t size,
                            std::uint64_t address, bool x64) {
    if (!code) size = 0;
    std::string out;
    std::size_t off = 0;
    while (off < size) {
        const X86Insn insn = x86_decode_length(code + off, size - off, x64);
        const std::size_t n = insn.valid ? insn.length : 1;
        char buf[64];
        std::snprintf(buf, sizeof(buf), "%016llx  ",
                      static_cast<unsigned long long>(address + off));
        out += buf;
        out += hex_encode(code + off, n);
        if (n < 9) out.append((9 - n) * 2, ' ');
        out += "  ";
        out += hex_encode(&insn.mnemonic, sizeof(insn.mnemonic), true);
        out += '\n';
        off += n;
    }
    return out;
}
std::size_t base64_encoded_size(std::size_t input_size) noexcept {
    return ((input_size + 2) / 3) * 4;
}
std::size_t base64_decoded_size(std::size_t encoded_size) noexcept {
    return (encoded_size / 4) * 3;
}
std::string base64_encode(const void *data, std::size_t size,
                          bool url_safe, bool padding) {
    if (!data) size = 0;
    const char *table = url_safe ? kBase64Url : kBase64Std;
    const auto *p = static_cast<const std::uint8_t *>(data);
    std::string out;
    out.reserve(base64_encoded_size(size));
    std::size_t i = 0;
    while (i + 3 <= size) {
        const std::uint32_t v = (static_cast<std::uint32_t>(p[i]) << 16) |
                                (static_cast<std::uint32_t>(p[i + 1]) << 8) |
                                static_cast<std::uint32_t>(p[i + 2]);
        out += table[(v >> 18) & 63];
        out += table[(v >> 12) & 63];
        out += table[(v >> 6) & 63];
        out += table[v & 63];
        i += 3;
    }
    const std::size_t rem = size - i;
    if (rem == 1) {
        const std::uint32_t v = static_cast<std::uint32_t>(p[i]) << 16;
        out += table[(v >> 18) & 63];
        out += table[(v >> 12) & 63];
        if (padding) out += "==";
    } else if (rem == 2) {
        const std::uint32_t v = (static_cast<std::uint32_t>(p[i]) << 16) |
                                (static_cast<std::uint32_t>(p[i + 1]) << 8);
        out += table[(v >> 18) & 63];
        out += table[(v >> 12) & 63];
        out += table[(v >> 6) & 63];
        if (padding) out += '=';
    }
    return out;
}
static int base64_value(char c) noexcept {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+' || c == '-') return 62;
    if (c == '/' || c == '_') return 63;
    return -1;
}
bool base64_is_valid(const char *text, std::size_t length) noexcept {
    if (!text) return false;
    std::size_t quads = 0, padding = 0;
    for (std::size_t i = 0; i < length; ++i) {
        const char c = text[i];
        if (c == '=') {
            if (i + 1 < length && text[i + 1] != '=' && (i % 4) != 3) return false;
            ++padding;
        } else if (base64_value(c) < 0) {
            return false;
        }
        if ((i + 1) % 4 == 0) ++quads;
    }
    if ((length % 4) != 0 && padding == 0) return false;
    (void)quads;
    return padding <= 2;
}
std::vector<std::uint8_t> base64_decode(const char *text, std::size_t length) {
    std::vector<std::uint8_t> out;
    if (!text || length == 0) return out;
    out.reserve(base64_decoded_size(length));
    std::uint32_t acc = 0;
    int bits = 0;
    for (std::size_t i = 0; i < length; ++i) {
        const char c = text[i];
        if (c == '=') break;
        const int v = base64_value(c);
        if (v < 0) return {};
        acc = (acc << 6) | static_cast<std::uint32_t>(v);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back(static_cast<std::uint8_t>((acc >> bits) & 0xFFu));
        }
    }
    return out;
}
std::vector<std::uint8_t> base64_decode(const std::string &text) {
    return base64_decode(text.data(), text.size());
}
Guid guid_zero() noexcept {
    Guid g = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0}};
    return g;
}
bool guid_is_zero(const Guid &g) noexcept {
    if (g.data1 || g.data2 || g.data3) return false;
    for (std::uint8_t b : g.data4) if (b) return false;
    return true;
}
bool operator==(const Guid &a, const Guid &b) noexcept {
    if (a.data1 != b.data1 || a.data2 != b.data2 || a.data3 != b.data3) return false;
    for (int i = 0; i < 8; ++i) if (a.data4[i] != b.data4[i]) return false;
    return true;
}
bool operator!=(const Guid &a, const Guid &b) noexcept { return !(a == b); }
Guid guid_from_bytes(const std::uint8_t *bytes, bool mixed_endian) noexcept {
    Guid g = guid_zero();
    if (!bytes) return g;
    const auto dword = [&](std::size_t o) -> std::uint32_t {
        if (mixed_endian)
            return static_cast<std::uint32_t>(bytes[o]) |
                   (static_cast<std::uint32_t>(bytes[o + 1]) << 8) |
                   (static_cast<std::uint32_t>(bytes[o + 2]) << 16) |
                   (static_cast<std::uint32_t>(bytes[o + 3]) << 24);
        return (static_cast<std::uint32_t>(bytes[o]) << 24) |
               (static_cast<std::uint32_t>(bytes[o + 1]) << 16) |
               (static_cast<std::uint32_t>(bytes[o + 2]) << 8) |
               static_cast<std::uint32_t>(bytes[o + 3]);
    };
    const auto word = [&](std::size_t o) -> std::uint16_t {
        if (mixed_endian)
            return static_cast<std::uint16_t>(
                static_cast<std::uint16_t>(bytes[o]) |
                (static_cast<std::uint16_t>(bytes[o + 1]) << 8));
        return static_cast<std::uint16_t>(
            (static_cast<std::uint16_t>(bytes[o]) << 8) | bytes[o + 1]);
    };
    g.data1 = dword(0);
    g.data2 = word(4);
    g.data3 = word(6);
    for (int i = 0; i < 8; ++i) g.data4[i] = bytes[8 + static_cast<std::size_t>(i)];
    return g;
}
std::array<std::uint8_t, 16> guid_to_bytes(const Guid &g,
                                           bool mixed_endian) noexcept {
    std::array<std::uint8_t, 16> out = {{0}};
    if (mixed_endian) {
        for (int i = 0; i < 4; ++i)
            out[static_cast<std::size_t>(i)] =
                static_cast<std::uint8_t>(g.data1 >> (8 * i));
        out[4] = static_cast<std::uint8_t>(g.data2);
        out[5] = static_cast<std::uint8_t>(g.data2 >> 8);
        out[6] = static_cast<std::uint8_t>(g.data3);
        out[7] = static_cast<std::uint8_t>(g.data3 >> 8);
    } else {
        for (int i = 0; i < 4; ++i)
            out[static_cast<std::size_t>(i)] =
                static_cast<std::uint8_t>(g.data1 >> (8 * (3 - i)));
        out[4] = static_cast<std::uint8_t>(g.data2 >> 8);
        out[5] = static_cast<std::uint8_t>(g.data2);
        out[6] = static_cast<std::uint8_t>(g.data3 >> 8);
        out[7] = static_cast<std::uint8_t>(g.data3);
    }
    for (int i = 0; i < 8; ++i) out[8 + static_cast<std::size_t>(i)] = g.data4[i];
    return out;
}
std::string guid_to_string(const Guid &g, bool upper, bool braces) {
    const char *t = upper ? kHexUpper : kHexLower;
    std::string out;
    out.reserve(38);
    if (braces) out += '{';
    const auto put = [&](std::uint32_t v, int digits) {
        for (int i = digits - 1; i >= 0; --i)
            out += t[(v >> (4 * i)) & 0x0Fu];
    };
    put(g.data1, 8); out += '-';
    put(g.data2, 4); out += '-';
    put(g.data3, 4); out += '-';
    for (int i = 0; i < 2; ++i) put(g.data4[i], 2);
    out += '-';
    for (int i = 2; i < 8; ++i) put(g.data4[i], 2);
    if (braces) out += '}';
    return out;
}
bool guid_from_string(const char *text, Guid &out) noexcept {
    if (!text) return false;
    const std::size_t len = std::strlen(text);
    std::size_t i = 0;
    if (len > 0 && text[0] == '{') i = 1;
    auto read = [&](int digits, std::uint32_t &v) -> bool {
        for (int k = 0; k < digits; ++k) {
            std::uint8_t n = 0;
            if (i >= len || !hex_nibble(text[i], n)) return false;
            v = (v << 4) | n;
            ++i;
        }
        return true;
    };
    std::uint32_t v = 0;
    if (i + 36 > len) return false;
    if (!read(8, v)) return false;
    out.data1 = v;
    if (i >= len || text[i++] != '-') return false;
    v = 0; if (!read(4, v)) return false; out.data2 = static_cast<std::uint16_t>(v);
    if (i >= len || text[i++] != '-') return false;
    v = 0; if (!read(4, v)) return false; out.data3 = static_cast<std::uint16_t>(v);
    if (i >= len || text[i++] != '-') return false;
    for (int k = 0; k < 8; ++k) {
        if (k == 2 && (i >= len || text[i++] != '-')) return false;
        v = 0;
        if (!read(2, v)) return false;
        out.data4[k] = static_cast<std::uint8_t>(v);
    }
    if (i < len && text[i] == '}') ++i;
    return i == len;
}
Guid guid_from_name(const std::string &name, const Guid &namespace_guid) {
    const auto ns = guid_to_bytes(namespace_guid, false);
    std::vector<std::uint8_t> msg;
    msg.reserve(ns.size() + name.size());
    msg.insert(msg.end(), ns.begin(), ns.end());
    msg.insert(msg.end(), name.begin(), name.end());
    const auto h = sha1(msg.data(), msg.size());
    std::array<std::uint8_t, 16> bytes = {{0}};
    for (int i = 0; i < 4; ++i)
        bytes[static_cast<std::size_t>(i)] =
            static_cast<std::uint8_t>(h[0] >> (8 * (3 - i)));
    bytes[4] = static_cast<std::uint8_t>(h[1] >> 8);
    bytes[5] = static_cast<std::uint8_t>(h[1]);
    const std::uint32_t ver5 = (h[2] & 0x0FFFu) | 0x5000u;
    const std::uint32_t var5 = (h[3] & 0x3FFFu) | 0x8000u;
    bytes[6] = static_cast<std::uint8_t>(ver5 >> 8);
    bytes[7] = static_cast<std::uint8_t>(ver5);
    bytes[8] = static_cast<std::uint8_t>(var5 >> 8);
    bytes[9] = static_cast<std::uint8_t>(var5);
    for (int i = 0; i < 6; ++i)
        bytes[10 + static_cast<std::size_t>(i)] =
            static_cast<std::uint8_t>(h[4] >> (8 * (5 - i)));
    return guid_from_bytes(bytes.data(), false);
}
Guid guid_v4(std::uint64_t seed) noexcept {
    std::uint64_t state = seed ? seed : 0x9E3779B97F4A7C15ull;
    std::array<std::uint8_t, 16> bytes = {{0}};
    for (int i = 0; i < 16; ++i)
        bytes[static_cast<std::size_t>(i)] =
            static_cast<std::uint8_t>(xorshift64(state));
    bytes[6] = static_cast<std::uint8_t>((bytes[6] & 0x0Fu) | 0x40u);
    bytes[8] = static_cast<std::uint8_t>((bytes[8] & 0x3Fu) | 0x80u);
    return guid_from_bytes(bytes.data(), false);
}
std::uint32_t get_tick_count() noexcept {
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    return static_cast<std::uint32_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(now).count());
}
std::uint64_t get_tick_count64() noexcept {
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    return static_cast<std::uint64_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(now).count());
}
SystemTime get_local_time() noexcept {
    SystemTime t = {0, 0, 0, 0, 0, 0, 0, 0};
    const std::time_t now = std::time(nullptr);
    std::tm local = {};
#if defined(_WIN32)
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count() % 1000;
    t.year = static_cast<std::uint16_t>(local.tm_year + 1900);
    t.month = static_cast<std::uint8_t>(local.tm_mon + 1);
    t.day = static_cast<std::uint8_t>(local.tm_mday);
    t.hour = static_cast<std::uint8_t>(local.tm_hour);
    t.minute = static_cast<std::uint8_t>(local.tm_min);
    t.second = static_cast<std::uint8_t>(local.tm_sec);
    t.millisecond = static_cast<std::uint8_t>(ms < 0 ? ms + 1000 : ms);
    t.weekday = static_cast<std::uint8_t>(local.tm_wday);
    return t;
}
std::uint64_t filetime_now() noexcept {
    const auto ticks = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return static_cast<std::uint64_t>(ticks / 100 + 116444736000000000ull);
}
std::string format_iso8601(const SystemTime &t) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%04u-%02u-%02uT%02u:%02u:%02u.%03u",
                  static_cast<unsigned>(t.year), static_cast<unsigned>(t.month),
                  static_cast<unsigned>(t.day), static_cast<unsigned>(t.hour),
                  static_cast<unsigned>(t.minute), static_cast<unsigned>(t.second),
                  static_cast<unsigned>(t.millisecond));
    return buf;
}
std::uint64_t get_last_write_time(const char *path) noexcept {
    if (!path) return 0;
    std::error_code ec;
    const auto ft = std::filesystem::last_write_time(std::filesystem::path(path), ec);
    if (ec) return 0;
    const auto ticks = ft.time_since_epoch().count();
    return static_cast<std::uint64_t>(ticks / 100 + 116444736000000000ull);
}
}
}
