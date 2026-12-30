#include <string>
#include "crypto_strings.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
namespace vmpclone {
namespace crypto {
namespace {
constexpr std::uint32_t kCrcPolynomial = 0xEDB88320u;
constexpr std::array<std::uint32_t, 256> make_crc_table() noexcept {
    std::array<std::uint32_t, 256> table{{}};
    for (std::uint32_t i = 0; i < 256u; ++i) {
        std::uint32_t crc = i;
        for (int bit = 0; bit < 8; ++bit) {
            crc = (crc & 1u) ? ((crc >> 1) ^ kCrcPolynomial) : (crc >> 1);
        }
        table[i] = crc;
    }
    return table;
}
constexpr std::array<std::uint32_t, 256> kCrcTable = make_crc_table();
constexpr std::uint32_t bswap32(std::uint32_t value) noexcept {
    return ((value & 0x000000FFu) << 24) | ((value & 0x0000FF00u) << 8) |
           ((value & 0x00FF0000u) >> 8) | ((value & 0xFF000000u) >> 24);
}
std::uint32_t load_be32(const std::uint8_t* p) noexcept {
    return (static_cast<std::uint32_t>(p[0]) << 24) |
           (static_cast<std::uint32_t>(p[1]) << 16) |
           (static_cast<std::uint32_t>(p[2]) << 8) |
           static_cast<std::uint32_t>(p[3]);
}
std::uint32_t load_le32(const std::uint8_t* p) noexcept {
    return static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) |
           (static_cast<std::uint32_t>(p[3]) << 24);
}
void store_be32(std::uint8_t* p, std::uint32_t value) noexcept {
    p[0] = static_cast<std::uint8_t>(value >> 24);
    p[1] = static_cast<std::uint8_t>(value >> 16);
    p[2] = static_cast<std::uint8_t>(value >> 8);
    p[3] = static_cast<std::uint8_t>(value);
}
bool range_ok(std::size_t offset, std::size_t length, std::size_t total) noexcept {
    return offset <= total && length <= total - offset;
}
void trim_ansi(std::string* text) noexcept {
    const std::size_t nul = text->find('\0');
    if (nul != std::string::npos) {
        text->resize(nul);
    }
}
void trim_wide(std::u16string* text) noexcept {
    const std::size_t nul = text->find(u'\0');
    if (nul != std::u16string::npos) {
        text->resize(nul);
    }
}
}
CipherRc5::CipherRc5(const Rc5Key& key) noexcept {
    constexpr unsigned u = kWordBits / 8u;
    std::array<std::uint32_t, kKeyWords> l{{}};
    for (int i = static_cast<int>(kKeyBytes) - 1; i >= 0; --i) {
        const std::size_t word = static_cast<std::size_t>(i) / u;
        l[word] = (l[word] << 8) + key.value[static_cast<std::size_t>(i)];
    }
    s_[0] = key.p;
    for (std::size_t i = 1; i < kTableWords; ++i) {
        s_[i] = s_[i - 1] + key.q;
    }
    std::uint32_t a = 0;
    std::uint32_t b = 0;
    std::size_t i = 0;
    std::size_t j = 0;
    for (std::size_t k = 0; k < 3u * kTableWords; ++k) {
        a = s_[i] = rotl32(s_[i] + a + b, 3u);
        b = l[j] = rotl32(l[j] + a + b, (a + b) & 31u);
        i = (i + 1u) % kTableWords;
        j = (j + 1u) % kKeyWords;
    }
}
void CipherRc5::encrypt(const std::uint32_t* in, std::uint32_t* out) const noexcept {
    std::uint32_t a = in[0] + s_[0];
    std::uint32_t b = in[1] + s_[1];
    for (unsigned i = 1; i <= kRounds; ++i) {
        a = rotl32(a ^ b, b) + s_[2u * i];
        b = rotl32(b ^ a, a) + s_[2u * i + 1u];
    }
    out[0] = a;
    out[1] = b;
}
void CipherRc5::decrypt(const std::uint32_t* in, std::uint32_t* out) const noexcept {
    std::uint32_t b = in[1];
    std::uint32_t a = in[0];
    for (unsigned i = kRounds; i > 0; --i) {
        b = rotr32(b - s_[2u * i + 1u], a) ^ a;
        a = rotr32(a - s_[2u * i], b) ^ b;
    }
    out[1] = b - s_[1];
    out[0] = a - s_[0];
}
void CipherRc5::encrypt(std::uint8_t* buffer, std::size_t count) const noexcept {
    for (std::size_t i = 0; i + kBlockBytes <= count; i += kBlockBytes) {
        std::uint32_t words[2];
        std::memcpy(words, buffer + i, sizeof(words));
        encrypt(words, words);
        std::memcpy(buffer + i, words, sizeof(words));
    }
}
void CipherRc5::decrypt(const std::uint8_t* in, std::uint8_t* out,
                        std::size_t count) const noexcept {
    for (std::size_t i = 0; i + kBlockBytes <= count; i += kBlockBytes) {
        std::uint32_t words[2];
        std::memcpy(words, in + i, sizeof(words));
        decrypt(words, words);
        std::memcpy(out + i, words, sizeof(words));
    }
}
CryptoContainer::CryptoContainer(std::size_t size, const Rc5Key& key)
    : size_(size), cipher_(key) {
    const std::size_t blocks =
        (size + CipherRc5::kBlockBytes - 1u) / CipherRc5::kBlockBytes;
    storage_.assign(blocks * (CipherRc5::kBlockBytes / sizeof(std::uint32_t)), 0u);
}
CryptoContainer::CryptoContainer(const std::uint8_t* data, std::size_t size,
                                 const Rc5Key& key)
    : size_(size), cipher_(key) {
    const std::size_t blocks =
        (size + CipherRc5::kBlockBytes - 1u) / CipherRc5::kBlockBytes;
    const std::size_t words = blocks * (CipherRc5::kBlockBytes / sizeof(std::uint32_t));
    storage_.assign(words, 0u);
    if (data != nullptr && size != 0u) {
        std::memcpy(storage_.data(), data, size);
    }
}
bool CryptoContainer::read(std::size_t pos, std::uint8_t* out,
                           std::size_t count) const noexcept {
    if (count > size_ || pos > size_ - count || storage_.empty()) {
        return false;
    }
    const std::size_t block_pos = pos / CipherRc5::kBlockBytes;
    const std::size_t in_block = pos % CipherRc5::kBlockBytes;
    const std::size_t blocks =
        (in_block <= CipherRc5::kBlockBytes - count) ? 1u : 2u;
    std::array<std::uint32_t, 4> words{{}};
    for (std::size_t i = 0; i < blocks; ++i) {
        const std::size_t offset =
            (block_pos + i) * (CipherRc5::kBlockBytes / sizeof(std::uint32_t));
        if (offset + 1u >= storage_.size()) {
            return false;
        }
        std::uint32_t pair[2] = {storage_[offset], storage_[offset + 1u]};
        cipher_.decrypt(pair, pair);
        words[i * 2u] = pair[0];
        words[i * 2u + 1u] = pair[1];
    }
    std::uint8_t bytes[16];
    std::memcpy(bytes, words.data(), sizeof(bytes));
    std::memcpy(out, bytes + in_block, count);
    return true;
}
bool CryptoContainer::write(std::size_t pos, const std::uint8_t* in,
                            std::size_t count) noexcept {
    if (count > size_ || pos > size_ - count || storage_.empty()) {
        return false;
    }
    const std::size_t block_pos = pos / CipherRc5::kBlockBytes;
    const std::size_t in_block = pos % CipherRc5::kBlockBytes;
    const std::size_t blocks =
        (in_block <= CipherRc5::kBlockBytes - count) ? 1u : 2u;
    std::array<std::uint32_t, 4> words{{}};
    for (std::size_t i = 0; i < blocks; ++i) {
        const std::size_t offset =
            (block_pos + i) * (CipherRc5::kBlockBytes / sizeof(std::uint32_t));
        if (offset + 1u >= storage_.size()) {
            return false;
        }
        std::uint32_t pair[2] = {storage_[offset], storage_[offset + 1u]};
        cipher_.decrypt(pair, pair);
        words[i * 2u] = pair[0];
        words[i * 2u + 1u] = pair[1];
    }
    std::uint8_t bytes[16];
    std::memcpy(bytes, words.data(), sizeof(bytes));
    std::memcpy(bytes + in_block, in, count);
    std::memcpy(words.data(), bytes, sizeof(bytes));
    for (std::size_t i = 0; i < blocks; ++i) {
        const std::size_t offset =
            (block_pos + i) * (CipherRc5::kBlockBytes / sizeof(std::uint32_t));
        std::uint32_t pair[2] = {words[i * 2u], words[i * 2u + 1u]};
        cipher_.encrypt(pair, pair);
        storage_[offset] = pair[0];
        storage_[offset + 1u] = pair[1];
    }
    return true;
}
std::uint8_t CryptoContainer::get_byte(std::size_t pos) const noexcept {
    std::uint8_t value = 0;
    return read(pos, &value, 1u) ? value : 0xFFu;
}
std::uint16_t CryptoContainer::get_word(std::size_t pos) const noexcept {
    std::uint8_t bytes[2] = {0, 0};
    if (!read(pos, bytes, 2u)) {
        return 0xFFFFu;
    }
    return static_cast<std::uint16_t>(bytes[0] | (static_cast<std::uint16_t>(bytes[1]) << 8));
}
std::uint32_t CryptoContainer::get_dword(std::size_t pos) const noexcept {
    std::uint8_t bytes[4] = {0, 0, 0, 0};
    if (!read(pos, bytes, 4u)) {
        return 0xFFFFFFFFu;
    }
    return load_le32(bytes);
}
std::uint64_t CryptoContainer::get_qword(std::size_t pos) const noexcept {
    std::uint64_t low = get_dword(pos);
    std::uint64_t high = get_dword(pos + 4u);
    return low | (high << 32);
}
bool CryptoContainer::set_byte(std::size_t pos, std::uint8_t value) noexcept {
    return write(pos, &value, 1u);
}
bool CryptoContainer::set_word(std::size_t pos, std::uint16_t value) noexcept {
    const std::uint8_t bytes[2] = {
        static_cast<std::uint8_t>(value),
        static_cast<std::uint8_t>(value >> 8)};
    return write(pos, bytes, 2u);
}
bool CryptoContainer::set_dword(std::size_t pos, std::uint32_t value) noexcept {
    const std::uint8_t bytes[4] = {
        static_cast<std::uint8_t>(value),
        static_cast<std::uint8_t>(value >> 8),
        static_cast<std::uint8_t>(value >> 16),
        static_cast<std::uint8_t>(value >> 24)};
    return write(pos, bytes, 4u);
}
bool CryptoContainer::set_qword(std::size_t pos, std::uint64_t value) noexcept {
    return set_dword(pos, static_cast<std::uint32_t>(value)) &&
           set_dword(pos + 4u, static_cast<std::uint32_t>(value >> 32));
}
std::uint32_t crc32(const void* data, std::size_t length) noexcept {
    const std::uint8_t* p = static_cast<const std::uint8_t*>(data);
    std::uint32_t crc = 0;
    for (std::size_t i = 0; i < length; ++i) {
        crc = kCrcTable[(crc ^ p[i]) & 0xFFu] ^ (crc >> 8);
    }
    return ~crc;
}
std::uint32_t crc32_standard(const void* data, std::size_t length) noexcept {
    const std::uint8_t* p = static_cast<const std::uint8_t*>(data);
    std::uint32_t crc = 0xFFFFFFFFu;
    for (std::size_t i = 0; i < length; ++i) {
        crc = kCrcTable[(crc ^ p[i]) & 0xFFu] ^ (crc >> 8);
    }
    return ~crc;
}
std::uint32_t crc32_table_entry(std::size_t index) noexcept {
    return index < kCrcTable.size() ? kCrcTable[index] : 0u;
}
std::uint32_t CrcValueCryptor::decrypt(std::uint32_t value) noexcept {
    const std::uint32_t result = value ^ key_;
    key_ = rotl32(key_, 7u) ^ result;
    return result;
}
std::uint32_t CrcValueCryptor::encrypt(std::uint32_t value) noexcept {
    const std::uint32_t old_key = key_;
    key_ = rotl32(key_, 7u) ^ value;
    return value ^ old_key;
}
Sha1::Sha1() { reset(); }
void Sha1::reset() noexcept {
    computed_ = false;
    block_index_ = 0;
    length_high_ = 0;
    length_low_ = 0;
    hash_ = {{0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u}};
    digest_.fill(0u);
    block_.fill(0u);
}
void Sha1::input(const std::uint8_t* data, std::size_t length) noexcept {
    if (computed_) {
        return;
    }
    for (std::size_t i = 0; i < length; ++i) {
        block_[block_index_++] = data[i];
        length_low_ += 8u;
        if (length_low_ == 0u) {
            ++length_high_;
        }
        if (block_index_ == block_.size()) {
            process_block();
        }
    }
}
void Sha1::process_block() noexcept {
    std::uint32_t w[80];
    for (std::size_t t = 0; t < 16u; ++t) {
        w[t] = load_be32(block_.data() + t * 4u);
    }
    for (std::size_t t = 16; t < 80; ++t) {
        w[t] = rotl32(w[t - 3u] ^ w[t - 8u] ^ w[t - 14u] ^ w[t - 16u], 1u);
    }
    std::uint32_t a = hash_[0];
    std::uint32_t b = hash_[1];
    std::uint32_t c = hash_[2];
    std::uint32_t d = hash_[3];
    std::uint32_t e = hash_[4];
    for (std::size_t t = 0; t < 20; ++t) {
        const std::uint32_t temp = rotl32(a, 5u) +
            ((b & c) | ((~b) & d)) + e + w[t] + 0x5A827999u;
        e = d;
        d = c;
        c = rotl32(b, 30u);
        b = a;
        a = temp;
    }
    for (std::size_t t = 20; t < 40; ++t) {
        const std::uint32_t temp =
            rotl32(a, 5u) + (b ^ c ^ d) + e + w[t] + 0x6ED9EBA1u;
        e = d;
        d = c;
        c = rotl32(b, 30u);
        b = a;
        a = temp;
    }
    for (std::size_t t = 40; t < 60; ++t) {
        const std::uint32_t temp = rotl32(a, 5u) +
            ((b & c) | (b & d) | (c & d)) + e + w[t] + 0x8F1BBCDCu;
        e = d;
        d = c;
        c = rotl32(b, 30u);
        b = a;
        a = temp;
    }
    for (std::size_t t = 60; t < 80; ++t) {
        const std::uint32_t temp =
            rotl32(a, 5u) + (b ^ c ^ d) + e + w[t] + 0xCA62C1D6u;
        e = d;
        d = c;
        c = rotl32(b, 30u);
        b = a;
        a = temp;
    }
    hash_[0] += a;
    hash_[1] += b;
    hash_[2] += c;
    hash_[3] += d;
    hash_[4] += e;
    block_index_ = 0;
}
void Sha1::pad_message() noexcept {
    block_[block_index_++] = 0x80u;
    if (block_index_ > 56u) {
        for (std::size_t i = block_index_; i < block_.size(); ++i) {
            block_[i] = 0u;
        }
        process_block();
    }
    for (std::size_t i = block_index_; i < 56u; ++i) {
        block_[i] = 0u;
    }
    store_be32(block_.data() + 56u, length_high_);
    store_be32(block_.data() + 60u, length_low_);
    process_block();
}
const std::uint8_t* Sha1::result() noexcept {
    if (!computed_) {
        pad_message();
        computed_ = true;
    }
    for (std::size_t i = 0; i < hash_.size(); ++i) {
        digest_[i] = bswap32(hash_[i]);
    }
    return reinterpret_cast<const std::uint8_t*>(digest_.data());
}
std::string base64_encode(const std::uint8_t* data, std::size_t length) {
    static constexpr char kAlphabet[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    if (data == nullptr) {
        return out;
    }
    out.reserve((length + 2u) / 3u * 4u);
    std::size_t i = 0;
    while (i < length) {
        std::uint32_t chunk = static_cast<std::uint32_t>(data[i++]) << 16;
        std::size_t padding = 0;
        if (i == length) {
            padding = 2;
        } else {
            chunk |= static_cast<std::uint32_t>(data[i++]) << 8;
            if (i == length) {
                padding = 1;
            } else {
                chunk |= static_cast<std::uint32_t>(data[i++]);
            }
        }
        out.push_back(kAlphabet[(chunk & 0x00FC0000u) >> 18]);
        out.push_back(kAlphabet[(chunk & 0x0003F000u) >> 12]);
        out.push_back(padding > 1 ? '=' : kAlphabet[(chunk & 0x00000FC0u) >> 6]);
        out.push_back(padding > 0 ? '=' : kAlphabet[chunk & 0x0000003Fu]);
    }
    return out;
}
std::vector<std::uint8_t> base64_decode(const char* text, std::size_t length) {
    std::vector<std::uint8_t> out;
    if (text == nullptr) {
        return out;
    }
    out.reserve(length * 3u / 4u);
    std::uint32_t buffer = 0;
    unsigned bits = 0;
    for (std::size_t i = 0; i < length; ++i) {
        const char c = text[i];
        int digit = -1;
        if (c >= 'A' && c <= 'Z') {
            digit = c - 'A';
        } else if (c >= 'a' && c <= 'z') {
            digit = c - 'a' + 26;
        } else if (c >= '0' && c <= '9') {
            digit = c - '0' + 52;
        } else if (c == '+') {
            digit = 62;
        } else if (c == '/') {
            digit = 63;
        }
        if (digit < 0) {
            continue;
        }
        buffer = (buffer << 6) | static_cast<std::uint32_t>(digit);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back(static_cast<std::uint8_t>(buffer >> bits));
            buffer &= (1u << bits) - 1u;
        }
    }
    return out;
}
std::uint32_t fnv1a32(const void* data, std::size_t length,
                      std::uint32_t seed) noexcept {
    const auto* p = static_cast<const std::uint8_t*>(data);
    std::uint32_t hash = seed;
    for (std::size_t i = 0; i < length; ++i) {
        hash = (hash ^ p[i]) * 0x01000193u;
    }
    return hash;
}
std::uint64_t fnv1a64(const void* data, std::size_t length,
                      std::uint64_t seed) noexcept {
    const auto* p = static_cast<const std::uint8_t*>(data);
    std::uint64_t hash = seed;
    for (std::size_t i = 0; i < length; ++i) {
        hash = (hash ^ p[i]) * 0x100000001B3ULL;
    }
    return hash;
}
namespace {
using LittleEndian = std::vector<std::uint8_t>;
void trim_le(LittleEndian* value) noexcept {
    while (!value->empty() && value->back() == 0u) {
        value->pop_back();
    }
}
int compare_le(const LittleEndian& a, const LittleEndian& b) noexcept {
    if (a.size() != b.size()) {
        return a.size() < b.size() ? -1 : 1;
    }
    for (std::size_t i = a.size(); i-- > 0;) {
        if (a[i] != b[i]) {
            return a[i] < b[i] ? -1 : 1;
        }
    }
    return 0;
}
LittleEndian subtract_le(const LittleEndian& a, const LittleEndian& b) noexcept {
    LittleEndian out(a.size(), 0u);
    unsigned borrow = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        const unsigned sub = borrow + (i < b.size() ? b[i] : 0u);
        const unsigned value = static_cast<unsigned>(a[i]) - sub;
        out[i] = static_cast<std::uint8_t>(value);
        borrow = (value >> 8) != 0u ? 1u : 0u;
    }
    trim_le(&out);
    return out;
}
LittleEndian multiply_le(const LittleEndian& a, const LittleEndian& b) noexcept {
    if (a.empty() || b.empty()) {
        return {};
    }
    LittleEndian out(a.size() + b.size(), 0u);
    for (std::size_t i = 0; i < a.size(); ++i) {
        std::uint32_t carry = 0;
        for (std::size_t j = 0; j < b.size(); ++j) {
            const std::uint32_t value =
                static_cast<std::uint32_t>(out[i + j]) +
                static_cast<std::uint32_t>(a[i]) * b[j] + carry;
            out[i + j] = static_cast<std::uint8_t>(value);
            carry = value >> 8;
        }
        std::size_t k = i + b.size();
        while (carry != 0u) {
            const std::uint32_t value = static_cast<std::uint32_t>(out[k]) + carry;
            out[k] = static_cast<std::uint8_t>(value);
            carry = value >> 8;
            ++k;
        }
    }
    trim_le(&out);
    return out;
}
void shift_left_one_and_add(LittleEndian* value, std::uint8_t bit) noexcept {
    unsigned carry = bit & 1u;
    for (std::size_t i = 0; i < value->size(); ++i) {
        const unsigned current = (*value)[i];
        (*value)[i] = static_cast<std::uint8_t>((current << 1) | carry);
        carry = current >> 7;
    }
    if (carry != 0u) {
        value->push_back(static_cast<std::uint8_t>(carry));
    }
    trim_le(value);
}
LittleEndian modulus_le(const LittleEndian& value,
                        const LittleEndian& modulus) noexcept {
    if (modulus.empty() || compare_le(value, modulus) < 0) {
        return value;
    }
    LittleEndian remainder;
    for (std::size_t i = value.size(); i-- > 0;) {
        for (int bit = 7; bit >= 0; --bit) {
            shift_left_one_and_add(
                &remainder, static_cast<std::uint8_t>((value[i] >> bit) & 1u));
            if (compare_le(remainder, modulus) >= 0) {
                remainder = subtract_le(remainder, modulus);
            }
        }
    }
    return remainder;
}
void shift_right_one(LittleEndian* value) noexcept {
    unsigned carry = 0;
    for (std::size_t i = value->size(); i-- > 0;) {
        const unsigned current = (*value)[i];
        (*value)[i] = static_cast<std::uint8_t>((current >> 1) | (carry << 7));
        carry = current & 1u;
    }
    trim_le(value);
}
LittleEndian modpow_le(LittleEndian base, LittleEndian exponent,
                       const LittleEndian& modulus) noexcept {
    LittleEndian result{1u};
    base = modulus_le(base, modulus);
    while (!exponent.empty()) {
        if ((exponent[0] & 1u) != 0u) {
            result = modulus_le(multiply_le(result, base), modulus);
        }
        shift_right_one(&exponent);
        base = modulus_le(multiply_le(base, base), modulus);
    }
    return result;
}
LittleEndian from_big_endian(const std::uint8_t* data, std::size_t size,
                             bool inverse_order) noexcept {
    LittleEndian out(size, 0u);
    for (std::size_t i = 0; i < size; ++i) {
        out[i] = inverse_order ? data[i] : data[size - 1u - i];
    }
    trim_le(&out);
    return out;
}
LittleEndian to_big_endian(const LittleEndian& value) noexcept {
    LittleEndian out(value.size(), 0u);
    for (std::size_t i = 0; i < value.size(); ++i) {
        out[i] = value[value.size() - 1u - i];
    }
    return out;
}
}
BigNumber::BigNumber(const std::uint8_t* data, std::size_t size,
                     bool inverse_order) {
    if (data != nullptr && size != 0u) {
        bytes_ = to_big_endian(from_big_endian(data, size, inverse_order));
    }
}
BigNumber BigNumber::from_hex(const std::string& text) {
    LittleEndian digits;
    for (char c : text) {
        unsigned value = 0;
        if (c >= '0' && c <= '9') {
            value = static_cast<unsigned>(c - '0');
        } else if (c >= 'a' && c <= 'f') {
            value = static_cast<unsigned>(c - 'a') + 10u;
        } else if (c >= 'A' && c <= 'F') {
            value = static_cast<unsigned>(c - 'A') + 10u;
        } else {
            continue;
        }
        digits.push_back(static_cast<std::uint8_t>(value));
    }
    if ((digits.size() % 2u) != 0u) {
        digits.insert(digits.begin(), 0u);
    }
    std::vector<std::uint8_t> raw(digits.size() / 2u);
    for (std::size_t i = 0; i < raw.size(); ++i) {
        raw[i] = static_cast<std::uint8_t>((digits[i * 2u] << 4) | digits[i * 2u + 1u]);
    }
    BigNumber result;
    result.bytes_ = raw;
    return result;
}
std::uint8_t BigNumber::operator[](std::size_t index) const noexcept {
    return index < bytes_.size() ? bytes_[index] : 0u;
}
std::string BigNumber::hex() const {
    static constexpr char kDigits[] = "0123456789abcdef";
    std::string out;
    out.reserve(bytes_.size() * 2u);
    for (std::uint8_t byte : bytes_) {
        out.push_back(kDigits[byte >> 4]);
        out.push_back(kDigits[byte & 0x0Fu]);
    }
    return out;
}
bool BigNumber::operator<(const BigNumber& other) const noexcept {
    return compare_le(bytes_, other.bytes_) < 0;
}
BigNumber BigNumber::modpow(const BigNumber& exponent,
                            const BigNumber& modulus) const {
    BigNumber result;
    result.bytes_ = to_big_endian(modpow_le(
        from_big_endian(bytes_.data(), bytes_.size(), false),
        from_big_endian(exponent.bytes_.data(), exponent.bytes_.size(), false),
        from_big_endian(modulus.bytes_.data(), modulus.bytes_.size(), false)));
    return result;
}
std::uint8_t string_stream_byte(std::uint8_t cipher, std::uint32_t key,
                                std::size_t index) noexcept {
    return static_cast<std::uint8_t>(cipher ^ static_cast<std::uint8_t>(
        rotl32(key, static_cast<unsigned>(index)) + static_cast<std::uint32_t>(index)));
}
std::uint16_t string_stream_word(std::uint16_t cipher, std::uint32_t key,
                                 std::size_t index) noexcept {
    return static_cast<std::uint16_t>(cipher ^ static_cast<std::uint16_t>(
        rotl32(key, static_cast<unsigned>(index)) + static_cast<std::uint32_t>(index)));
}
std::vector<std::uint8_t> encrypt_string_a(const std::string& plaintext,
                                           std::uint32_t key) {
    std::vector<std::uint8_t> out;
    out.reserve(plaintext.size() + 1u);
    for (std::size_t i = 0; i <= plaintext.size(); ++i) {
        const std::uint8_t plain =
            i < plaintext.size() ? static_cast<std::uint8_t>(plaintext[i]) : 0u;
        out.push_back(string_stream_byte(plain, key, i));
    }
    return out;
}
std::string decrypt_string_a(const std::uint8_t* ciphertext, std::size_t bytes,
                             std::uint32_t key) {
    std::string out;
    if (ciphertext == nullptr) {
        return out;
    }
    out.reserve(bytes);
    for (std::size_t i = 0; i < bytes; ++i) {
        out.push_back(static_cast<char>(string_stream_byte(ciphertext[i], key, i)));
    }
    trim_ansi(&out);
    return out;
}
std::vector<std::uint8_t> encrypt_string_w(const std::u16string& plaintext,
                                           std::uint32_t key) {
    std::vector<std::uint8_t> out;
    out.reserve((plaintext.size() + 1u) * 2u);
    for (std::size_t i = 0; i <= plaintext.size(); ++i) {
        const std::uint16_t plain =
            i < plaintext.size() ? plaintext[i] : 0u;
        const std::uint16_t cipher = string_stream_word(plain, key, i);
        out.push_back(static_cast<std::uint8_t>(cipher));
        out.push_back(static_cast<std::uint8_t>(cipher >> 8));
    }
    return out;
}
std::u16string decrypt_string_w(const std::uint8_t* ciphertext, std::size_t bytes,
                                std::uint32_t key) {
    std::u16string out;
    if (ciphertext == nullptr) {
        return out;
    }
    out.reserve(bytes / 2u);
    for (std::size_t i = 0; i + 1u < bytes; i += 2u) {
        const std::uint16_t word =
            static_cast<std::uint16_t>(ciphertext[i]) |
            static_cast<std::uint16_t>(static_cast<std::uint16_t>(ciphertext[i + 1u]) << 8);
        out.push_back(string_stream_word(word, key, i / 2u));
    }
    trim_wide(&out);
    return out;
}
StringDirectory decrypt_string_directory(const StringDirectory& encoded,
                                         std::uint32_t key) noexcept {
    return StringDirectory{encoded.number_of_entries ^ key};
}
StringEntry decrypt_string_entry(const StringEntry& encoded,
                                 std::uint32_t key) noexcept {
    return StringEntry{encoded.id ^ key,
                       encoded.offset_to_data ^ key,
                       encoded.size ^ key};
}
StringManager::StringManager(const std::uint8_t* blob, std::size_t blob_size,
                             std::uintptr_t module_base, std::uint32_t key)
    : blob_(blob),
      blob_size_(blob_size),
      module_base_(module_base),
      key_(key) {
    if (blob_ == nullptr || blob_size_ < sizeof(StringDirectory)) {
        return;
    }
    StringDirectory encoded{};
    std::memcpy(&encoded, blob_, sizeof(encoded));
    const std::uint32_t count = decrypt_string_directory(encoded, key_).number_of_entries;
    if (count > 0x10000u) {
        return;
    }
    constexpr std::size_t kEntrySize = 3u * sizeof(std::uint32_t);
    if (!range_ok(sizeof(StringDirectory),
                  static_cast<std::size_t>(count) * kEntrySize, blob_size_)) {
        return;
    }
    entries_.reserve(count);
    for (std::uint32_t i = 0; i < count; ++i) {
        StringEntry raw{};
        const std::size_t offset =
            sizeof(StringDirectory) + static_cast<std::size_t>(i) * kEntrySize;
        std::memcpy(&raw, blob_ + offset, sizeof(raw));
        const StringEntry entry = decrypt_string_entry(raw, key_);
        if (!range_ok(entry.offset_to_data, entry.size, blob_size_)) {
            entries_.clear();
            return;
        }
        entries_.push_back(entry);
    }
    cache_.resize(entries_.size());
    valid_ = true;
}
const StringEntry* StringManager::entry(std::size_t index) const noexcept {
    return index < entries_.size() ? &entries_[index] : nullptr;
}
std::optional<std::string> StringManager::decrypt_entry(const StringEntry& item) const {
    if (!range_ok(item.offset_to_data, item.size, blob_size_)) {
        return std::nullopt;
    }
    return decrypt_string_a(blob_ + item.offset_to_data, item.size, key_);
}
std::optional<std::string> StringManager::decrypt_by_id(std::uint32_t id) const {
    std::lock_guard<std::mutex> guard(mutex_);
    if (!valid_) {
        return std::nullopt;
    }
    std::size_t low = 0;
    std::size_t high = entries_.size();
    while (low < high) {
        const std::size_t mid = low + (high - low) / 2u;
        if (entries_[mid].id < id) {
            low = mid + 1u;
        } else {
            high = mid;
        }
    }
    if (low == entries_.size() || entries_[low].id != id) {
        return std::nullopt;
    }
    if (!cache_[low].has_value()) {
        cache_[low] = decrypt_entry(entries_[low]);
    }
    return cache_[low];
}
std::optional<std::string> StringManager::decrypt_string(std::uintptr_t pointer) const {
    if (pointer < module_base_) {
        return std::nullopt;
    }
    const std::uint32_t id = static_cast<std::uint32_t>(pointer - module_base_);
    if ((id >> 31) != 0u) {
        return std::nullopt;
    }
    return decrypt_by_id(id);
}
ResourceDirectory decrypt_resource_directory(const ResourceDirectory& encoded,
                                             std::uint32_t key) noexcept {
    return ResourceDirectory{encoded.number_of_named_entries ^ key,
                             encoded.number_of_id_entries ^ key};
}
ResourceDirectoryEntry decrypt_resource_directory_entry(
    const ResourceDirectoryEntry& encoded, std::uint32_t key) noexcept {
    return ResourceDirectoryEntry{encoded.name ^ key, encoded.offset_to_data ^ key};
}
ResourceDataEntry decrypt_resource_data_entry(const ResourceDataEntry& encoded,
                                              std::uint32_t key) noexcept {
    return ResourceDataEntry{encoded.offset_to_data ^ key,
                             encoded.size ^ key,
                             encoded.code_page ^ key,
                             encoded.reserved ^ key};
}
std::u16string decrypt_resource_name(const std::uint8_t* encoded,
                                     std::size_t max_words,
                                     std::uint32_t key) {
    std::u16string out;
    if (encoded == nullptr) {
        return out;
    }
    for (std::size_t i = 0; i < max_words; ++i) {
        if (!range_ok(i * 2u, 2u, max_words * 2u)) {
            break;
        }
        const std::uint16_t word = static_cast<std::uint16_t>(
            encoded[i * 2u] |
            (static_cast<std::uint16_t>(encoded[i * 2u + 1u]) << 8));
        const std::uint16_t plain = string_stream_word(word, key, i);
        out.push_back(plain);
        if (plain == 0u) {
            break;
        }
    }
    trim_wide(&out);
    return out;
}
std::vector<std::uint8_t> decrypt_resource_data(const std::uint8_t* encoded,
                                                std::size_t size,
                                                std::uint32_t key) {
    std::vector<std::uint8_t> out;
    if (encoded == nullptr) {
        return out;
    }
    out.reserve(size);
    for (std::size_t i = 0; i < size; ++i) {
        out.push_back(string_stream_byte(encoded[i], key, i));
    }
    return out;
}
ResourceTree::ResourceTree(const std::uint8_t* blob, std::size_t blob_size,
                           std::uint32_t key)
    : blob_(blob), blob_size_(blob_size), key_(key) {}
const std::uint8_t* ResourceTree::directory_for(
    std::uint32_t relative_offset) const noexcept {
    if (blob_ == nullptr || relative_offset > blob_size_ ||
        blob_size_ - relative_offset < sizeof(ResourceDirectory)) {
        return nullptr;
    }
    return blob_ + relative_offset;
}
const ResourceDirectoryEntry* ResourceTree::find_entry(
    const ResourceDirectory* dir, std::uint32_t id) const noexcept {
    ResourceDirectory decoded{};
    std::memcpy(&decoded, dir, sizeof(decoded));
    decoded = decrypt_resource_directory(decoded, key_);
    const std::size_t total = static_cast<std::size_t>(decoded.number_of_named_entries) +
                              decoded.number_of_id_entries;
    if (total > 0x10000u) {
        return nullptr;
    }
    const std::size_t dir_offset =
        static_cast<std::size_t>(reinterpret_cast<const std::uint8_t*>(dir) - blob_);
    std::size_t low = decoded.number_of_named_entries;
    std::size_t high = total;
    while (low < high) {
        const std::size_t mid = low + (high - low) / 2u;
        const std::size_t offset = dir_offset + sizeof(ResourceDirectory) + mid * 8u;
        if (!range_ok(offset, 8u, blob_size_)) {
            return nullptr;
        }
        ResourceDirectoryEntry raw{load_le32(blob_ + offset),
                                   load_le32(blob_ + offset + 4u)};
        const ResourceDirectoryEntry entry =
            decrypt_resource_directory_entry(raw, key_);
        const std::uint32_t entry_id = entry.name & 0xFFFFu;
        if (entry_id < id) {
            low = mid + 1u;
        } else {
            high = mid;
        }
    }
    if (low == total) {
        return nullptr;
    }
    const std::size_t offset = dir_offset + sizeof(ResourceDirectory) + low * 8u;
    if (!range_ok(offset, 8u, blob_size_)) {
        return nullptr;
    }
    ResourceDirectoryEntry raw{load_le32(blob_ + offset),
                               load_le32(blob_ + offset + 4u)};
    const ResourceDirectoryEntry entry = decrypt_resource_directory_entry(raw, key_);
    if ((entry.name & 0xFFFFu) != (id & 0xFFFFu)) {
        return nullptr;
    }
    return reinterpret_cast<const ResourceDirectoryEntry*>(blob_ + offset);
}
std::optional<ResourceDataEntry> ResourceTree::find(std::uint32_t type,
                                                     std::uint32_t name,
                                                     std::uint32_t language) const {
    const std::uint32_t ids[3] = {type & 0xFFFFu, name & 0xFFFFu,
                                  language & 0xFFFFu};
    const std::uint8_t* dir = directory_for(0u);
    if (dir == nullptr) {
        return std::nullopt;
    }
    for (int level = 0; level < 3; ++level) {
        const ResourceDirectoryEntry* found = find_entry(
            reinterpret_cast<const ResourceDirectory*>(dir), ids[level]);
        if (found == nullptr) {
            return std::nullopt;
        }
        ResourceDirectoryEntry raw{load_le32(reinterpret_cast<const std::uint8_t*>(found)),
                                   load_le32(reinterpret_cast<const std::uint8_t*>(found) + 4u)};
        const ResourceDirectoryEntry entry =
            decrypt_resource_directory_entry(raw, key_);
        const bool is_directory = (entry.offset_to_data & 0x80000000u) != 0u;
        if (level < 2) {
            if (!is_directory) {
                return std::nullopt;
            }
            dir = directory_for(entry.offset_to_data & 0x7FFFFFFFu);
            if (dir == nullptr) {
                return std::nullopt;
            }
        } else {
            if (is_directory) {
                return std::nullopt;
            }
            if (!range_ok(entry.offset_to_data, sizeof(ResourceDataEntry), blob_size_)) {
                return std::nullopt;
            }
            ResourceDataEntry data_raw{};
            std::memcpy(&data_raw, blob_ + entry.offset_to_data, sizeof(data_raw));
            return decrypt_resource_data_entry(data_raw, key_);
        }
    }
    return std::nullopt;
}
std::optional<std::vector<std::uint8_t>> ResourceTree::load(std::uint32_t type,
                                                             std::uint32_t name,
                                                             std::uint32_t language) const {
    const auto found = find(type, name, language);
    if (!found.has_value() ||
        !range_ok(found->offset_to_data, found->size, blob_size_)) {
        return std::nullopt;
    }
    const std::uint8_t* source = blob_ + found->offset_to_data;
    if (is_system_resource_type(type)) {
        return std::vector<std::uint8_t>(source, source + found->size);
    }
    return decrypt_resource_data(source, found->size, key_);
}
void init_key_schedule(KeySchedule* schedule, const InputKey* key) noexcept {
    if (schedule == nullptr || key == nullptr) {
        return;
    }
    std::uint32_t s[2] = {load_be32(key->nonce.data()),
                          load_be32(key->nonce.data() + 4u)};
    schedule->seed = key->seed;
    schedule->step = key->step;
    schedule->rk[0] = key->seed;
    for (std::size_t i = 1; i < schedule->rk.size(); ++i) {
        schedule->rk[i] = schedule->rk[i - 1u] + key->step;
    }
    std::uint32_t p = 0;
    std::uint32_t q = 0;
    std::size_t k = 0;
    std::size_t j = 0;
    for (unsigned round = 0; round < 8u; ++round) {
        for (unsigned step = 0; step < 12u; ++step) {
            const std::uint32_t t = rotl32(schedule->rk[k] + q + p, 3u);
            schedule->rk[k] = t;
            const std::uint32_t n = rotl32(s[j] + q + t, (q + t) & 31u);
            s[j] = n;
            p = t;
            q = n;
            k = (k + 1u) & 31u;
            j ^= 1u;
        }
    }
}
std::uint64_t feistel_encrypt_block(std::uint64_t block,
                                    const std::uint32_t* round_keys) noexcept {
    if (round_keys == nullptr) {
        return block;
    }
    std::uint32_t lo = round_keys[0] + static_cast<std::uint32_t>(block);
    std::uint32_t hi = round_keys[1] + static_cast<std::uint32_t>(block >> 32);
    for (unsigned r = 1; r < 16u; ++r) {
        lo = rotl32(lo ^ hi, hi & 31u) + round_keys[2u * r];
        hi = rotl32(hi ^ lo, lo & 31u) + round_keys[2u * r + 1u];
    }
    return (static_cast<std::uint64_t>(hi) << 32) | lo;
}
std::uint64_t feistel_decrypt_block(std::uint64_t block,
                                    const std::uint32_t* round_keys) noexcept {
    if (round_keys == nullptr) {
        return block;
    }
    std::uint32_t hi = static_cast<std::uint32_t>(block >> 32);
    std::uint32_t lo = static_cast<std::uint32_t>(block);
    for (unsigned r = 15; r >= 1u; --r) {
        const std::uint32_t t = rotr32(hi - round_keys[2u * r + 1u], lo & 31u) ^ lo;
        hi = t;
        lo = rotr32(lo - round_keys[2u * r], t & 31u) ^ t;
    }
    return (static_cast<std::uint64_t>(hi - round_keys[1u]) << 32) |
           static_cast<std::uint32_t>(lo - round_keys[0u]);
}
namespace {
std::uint64_t load_le64(const std::uint8_t* p) noexcept {
    std::uint64_t value = 0;
    for (unsigned i = 0; i < 8u; ++i) {
        value |= static_cast<std::uint64_t>(p[i]) << (8u * i);
    }
    return value;
}
void store_le64(std::uint8_t* p, std::uint64_t value) noexcept {
    for (unsigned i = 0; i < 8u; ++i) {
        p[i] = static_cast<std::uint8_t>(value >> (8u * i));
    }
}
}
std::uint8_t crypt_blob_read_byte(const std::vector<std::uint8_t>& blob,
                                  const KeySchedule& keys,
                                  std::uint64_t offset) noexcept {
    if (offset >= blob.size() || (blob.size() % 8u) != 0u) {
        return 0u;
    }
    const std::uint64_t block_offset = offset & ~std::uint64_t{7u};
    if (block_offset + 8u > blob.size()) {
        return 0u;
    }
    std::uint8_t plain[8];
    store_le64(plain, feistel_decrypt_block(
        load_le64(blob.data() + static_cast<std::size_t>(block_offset)),
        keys.rk.data()));
    return plain[static_cast<std::size_t>(offset & 7u)];
}
bool crypt_blob_write_bytes(std::vector<std::uint8_t>* blob,
                            const KeySchedule& keys, std::uint64_t offset,
                            const std::uint8_t* value, std::size_t count) noexcept {
    if (blob == nullptr || value == nullptr || count == 0u ||
        (blob->size() % 8u) != 0u || offset > blob->size() ||
        static_cast<std::uint64_t>(count) > blob->size() - offset) {
        return false;
    }
    std::uint64_t remaining = count;
    std::uint64_t current = offset;
    std::size_t consumed = 0;
    while (remaining != 0u) {
        const std::uint64_t block_offset = current & ~std::uint64_t{7u};
        const unsigned in_block = static_cast<unsigned>(current & 7u);
        std::uint64_t available = 8u - in_block;
        if (remaining < available) {
            available = remaining;
        }
        std::uint8_t plain[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        if (available != 8u) {
            store_le64(plain, feistel_decrypt_block(
                load_le64(blob->data() + static_cast<std::size_t>(block_offset)),
                keys.rk.data()));
        }
        std::memcpy(plain + in_block, value + consumed,
                    static_cast<std::size_t>(available));
        store_le64(blob->data() + static_cast<std::size_t>(block_offset),
                   feistel_encrypt_block(load_le64(plain), keys.rk.data()));
        current += available;
        remaining -= available;
        consumed += static_cast<std::size_t>(available);
    }
    return true;
}
bool crypt_blob_write_byte(std::vector<std::uint8_t>* blob,
                           const KeySchedule& keys, std::uint64_t offset,
                           std::uint8_t value) noexcept {
    return crypt_blob_write_bytes(blob, keys, offset, &value, 1u);
}
}
}
