#ifndef VMP312_UTILS_HPP
#define VMP312_UTILS_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp312 {
namespace util {
bool hex_nibble(char c, std::uint8_t &value) noexcept;
std::string hex_encode(const void *data, std::size_t size, bool upper = false);
std::string hex_encode_upper(const void *data, std::size_t size);
std::vector<std::uint8_t> hex_decode(const char *text, std::size_t length);
std::vector<std::uint8_t> hex_decode(const std::string &text);
std::string hex_dump(const void *data, std::size_t size,
                     std::size_t bytes_per_line = 16,
                     std::uint64_t base_address = 0);
std::uint32_t crc32_table_entry(std::uint32_t index) noexcept;
std::uint32_t crc32_update(std::uint32_t crc, const void *data, std::size_t size) noexcept;
std::uint32_t crc32_raw(const void *data, std::size_t size) noexcept;
std::uint32_t crc32(const void *data, std::size_t size) noexcept;
std::uint16_t crc16_ccitt(const void *data, std::size_t size) noexcept;
struct LzmaProps {
    std::uint32_t lc;
    std::uint32_t lp;
    std::uint32_t pb;
    std::uint32_t dictionary_size;
};
bool lzma_props_decode(std::uint8_t props, LzmaProps &out) noexcept;
std::uint8_t lzma_props_encode(std::uint32_t lc, std::uint32_t lp,
                               std::uint32_t pb, std::uint32_t dictionary_size) noexcept;
std::uint32_t adler32(const void *data, std::size_t size) noexcept;
std::vector<std::uint8_t> rle_compress(const std::uint8_t *data, std::size_t size);
std::vector<std::uint8_t> rle_decompress(const std::uint8_t *data, std::size_t size);
std::vector<std::uint8_t> lz_compress(const std::uint8_t *data, std::size_t size);
std::vector<std::uint8_t> lz_decompress(const std::uint8_t *data, std::size_t size);
std::vector<std::uint8_t> zlib_store_compress(const std::uint8_t *data, std::size_t size);
std::vector<std::uint8_t> zlib_store_decompress(const std::uint8_t *data, std::size_t size);
bool is_path_separator(char c) noexcept;
const char *path_file_name(const char *name) noexcept;
const char *path_extension(const char *name) noexcept;
std::string extract_file_path(const char *name);
std::string extract_file_name(const char *name);
std::string extract_file_ext(const char *name);
std::string change_file_ext(const char *name, const char *ext);
std::string combine_paths(const char *path, const char *file_name);
std::string subtract_path(const char *path, const char *file_name);
std::string normalize_path(const char *path);
std::string get_current_path();
std::string get_executable_path();
bool file_exists(const char *name) noexcept;
std::string expand_environment_variables(const char *path);
std::string get_temp_file_path_name(const char *extension = ".tmp");
bool create_directories(const char *path);
bool file_delete(const char *name) noexcept;
bool file_copy(const char *src, const char *dest) noexcept;
struct X86Insn {
    std::uint8_t length;
    std::uint8_t mnemonic;
    bool valid;
};
bool x86_is_prefix(std::uint8_t byte, bool x64) noexcept;
X86Insn x86_decode_length(const std::uint8_t *code, std::size_t size, bool x64) noexcept;
std::size_t x86_instruction_length(const std::uint8_t *code, std::size_t size,
                                   bool x64 = false) noexcept;
std::string disassemble_hex(const std::uint8_t *code, std::size_t size,
                            std::uint64_t address = 0, bool x64 = false);
std::size_t base64_encoded_size(std::size_t input_size) noexcept;
std::size_t base64_decoded_size(std::size_t encoded_size) noexcept;
std::string base64_encode(const void *data, std::size_t size,
                          bool url_safe = false, bool padding = true);
std::vector<std::uint8_t> base64_decode(const char *text, std::size_t length);
std::vector<std::uint8_t> base64_decode(const std::string &text);
bool base64_is_valid(const char *text, std::size_t length) noexcept;
struct Guid {
    std::uint32_t data1;
    std::uint16_t data2;
    std::uint16_t data3;
    std::uint8_t data4[8];
};
Guid guid_zero() noexcept;
bool guid_is_zero(const Guid &g) noexcept;
bool operator==(const Guid &a, const Guid &b) noexcept;
bool operator!=(const Guid &a, const Guid &b) noexcept;
Guid guid_from_bytes(const std::uint8_t *bytes, bool mixed_endian = true) noexcept;
std::array<std::uint8_t, 16> guid_to_bytes(const Guid &g,
                                           bool mixed_endian = true) noexcept;
std::string guid_to_string(const Guid &g, bool upper = false,
                           bool braces = false);
bool guid_from_string(const char *text, Guid &out) noexcept;
Guid guid_from_name(const std::string &name, const Guid &namespace_guid);
Guid guid_v4(std::uint64_t seed) noexcept;
struct SystemTime {
    std::uint16_t year;
    std::uint8_t month;
    std::uint8_t day;
    std::uint8_t hour;
    std::uint8_t minute;
    std::uint8_t second;
    std::uint8_t millisecond;
    std::uint8_t weekday;
};
std::uint32_t get_tick_count() noexcept;
std::uint64_t get_tick_count64() noexcept;
SystemTime get_local_time() noexcept;
std::uint64_t filetime_now() noexcept;
std::string format_iso8601(const SystemTime &t);
std::uint64_t get_last_write_time(const char *path) noexcept;
inline std::string hexdump(const void *data, std::size_t size) {
    return hex_dump(data, size);
}
inline std::string base64_encode(const std::vector<std::uint8_t> &v) {
    return base64_encode(v.data(), v.size());
}
inline std::vector<std::uint8_t> base64_decode(const std::vector<std::uint8_t> &v) {
    return base64_decode(reinterpret_cast<const char *>(v.data()), v.size());
}
}
}
namespace vmp312 {
using util::adler32;
using util::base64_decode;
using util::base64_encode;
using util::crc32;
using util::crc32_raw;
using util::crc32_update;
using util::extract_file_ext;
using util::extract_file_name;
using util::extract_file_path;
using util::get_local_time;
using util::get_tick_count;
using util::guid_from_string;
using util::guid_to_string;
using util::hex_decode;
using util::hex_dump;
using util::hex_encode;
using util::lz_decompress;
using util::lz_compress;
using util::zlib_store_compress;
using util::zlib_store_decompress;
}
#endif
