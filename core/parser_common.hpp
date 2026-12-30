#ifndef VMPFILE_PARSER_COMMON_HPP
#define VMPFILE_PARSER_COMMON_HPP
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>
namespace vmpfile {
enum MemoryTypeFlags : std::uint32_t {
    mtNone = 0x0,
    mtReadable = 0x1,
    mtExecutable = 0x2,
    mtWritable = 0x4,
    mtNotDiscardable = 0x8,
    mtDiscardable = 0x10,
    mtNotPaged = 0x20,
    mtShared = 0x40,
    mtSolid = 0x80
};
class ParseError : public std::runtime_error {
public:
    explicit ParseError(const std::string &what) : std::runtime_error(what) {}
};
class View {
public:
    View() : data_(nullptr), size_(0) {}
    View(const void *p, std::size_t n)
        : data_(static_cast<const std::uint8_t *>(p)), size_(n) {}
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    const std::uint8_t *ptr() const { return data_; }
    void need(std::size_t off, std::size_t len) const {
        if (off > size_ || len > size_ - off)
            throw ParseError("read outside file buffer");
    }
    View slice(std::size_t off, std::size_t len) const {
        need(off, len);
        return View(data_ + off, len);
    }
    std::uint8_t u8(std::size_t off) const {
        need(off, 1);
        return data_[off];
    }
    std::uint16_t u16(std::size_t off, bool little = true) const {
        need(off, 2);
        if (little)
            return static_cast<std::uint16_t>(data_[off]) |
                   static_cast<std::uint16_t>(data_[off + 1]) << 8;
        return static_cast<std::uint16_t>(data_[off]) << 8 |
               static_cast<std::uint16_t>(data_[off + 1]);
    }
    std::uint32_t u32(std::size_t off, bool little = true) const {
        need(off, 4);
        if (little)
            return static_cast<std::uint32_t>(data_[off]) |
                   static_cast<std::uint32_t>(data_[off + 1]) << 8 |
                   static_cast<std::uint32_t>(data_[off + 2]) << 16 |
                   static_cast<std::uint32_t>(data_[off + 3]) << 24;
        return static_cast<std::uint32_t>(data_[off]) << 24 |
               static_cast<std::uint32_t>(data_[off + 1]) << 16 |
               static_cast<std::uint32_t>(data_[off + 2]) << 8 |
               static_cast<std::uint32_t>(data_[off + 3]);
    }
    std::uint64_t u64(std::size_t off, bool little = true) const {
        std::uint64_t lo = u32(off, little);
        std::uint64_t hi = u32(off + 4, little);
        return little ? (lo | hi << 32) : (hi | lo << 32);
    }
    std::int8_t i8(std::size_t off) const  { return static_cast<std::int8_t>(u8(off)); }
    std::int16_t i16(std::size_t off, bool le = true) const {
        return static_cast<std::int16_t>(u16(off, le));
    }
    std::int32_t i32(std::size_t off, bool le = true) const {
        return static_cast<std::int32_t>(u32(off, le));
    }
    std::int64_t i64(std::size_t off, bool le = true) const {
        return static_cast<std::int64_t>(u64(off, le));
    }
    std::string cstr(std::size_t off, std::size_t max = 4096) const {
        need(off, 0);
        const std::size_t limit = (max < size_ - off) ? max : size_ - off;
        for (std::size_t i = 0; i < limit; ++i)
            if (data_[off + i] == 0)
                return std::string(reinterpret_cast<const char *>(data_ + off), i);
        throw ParseError("unterminated string");
    }
    std::vector<std::uint8_t> bytes(std::size_t off, std::size_t len) const {
        need(off, len);
        return std::vector<std::uint8_t>(data_ + off, data_ + off + len);
    }
private:
    const std::uint8_t *data_;
    std::size_t size_;
};
inline std::uint64_t align_up(std::uint64_t value, std::uint64_t alignment) {
    if (alignment == 0) throw ParseError("zero alignment");
    return value % alignment == 0 ? value
                                  : value + alignment - (value % alignment);
}
inline std::vector<std::uint8_t> read_all(const std::string &path) {
    std::FILE *f = std::fopen(path.c_str(), "rb");
    if (!f) throw ParseError("cannot open " + path);
    if (std::fseek(f, 0, SEEK_END) != 0) { std::fclose(f); throw ParseError("seek failed"); }
    const long n = std::ftell(f);
    if (n < 0) { std::fclose(f); throw ParseError("tell failed"); }
    if (std::fseek(f, 0, SEEK_SET) != 0) { std::fclose(f); throw ParseError("seek failed"); }
    std::vector<std::uint8_t> out(static_cast<std::size_t>(n));
    if (!out.empty() && std::fread(out.data(), 1, out.size(), f) != out.size()) {
        std::fclose(f);
        throw ParseError("short read " + path);
    }
    std::fclose(f);
    return out;
}
}
#endif
