#ifndef VMPCLONE_CRYPTO_STRINGS_HPP
#define VMPCLONE_CRYPTO_STRINGS_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <optional>
#include <string>
#include <vector>
namespace vmpclone {
namespace crypto {
constexpr std::uint32_t rotl32(std::uint32_t value, unsigned shift) noexcept {
    const unsigned n = shift & 31u;
    return n == 0u ? value : ((value << n) | (value >> (32u - n)));
}
constexpr std::uint32_t rotr32(std::uint32_t value, unsigned shift) noexcept {
    const unsigned n = shift & 31u;
    return n == 0u ? value : ((value >> n) | (value << (32u - n)));
}
struct Rc5Key {
    std::array<std::uint8_t, 8> value{{1, 2, 3, 4, 5, 6, 7, 8}};
    std::uint32_t p = 0xB7E15163u;
    std::uint32_t q = 0x9E3779B9u;
};
class CipherRc5 {
public:
    static constexpr unsigned kWordBits = 32u;
    static constexpr unsigned kRounds = 15u;
    static constexpr unsigned kKeyBytes = 8u;
    static constexpr unsigned kKeyWords = 2u;
    static constexpr unsigned kTableWords = 2u * (kRounds + 1u);
    static constexpr unsigned kBlockBytes = 8u;
    explicit CipherRc5(const Rc5Key& key) noexcept;
    void encrypt(const std::uint32_t* in, std::uint32_t* out) const noexcept;
    void decrypt(const std::uint32_t* in, std::uint32_t* out) const noexcept;
    void encrypt(std::uint8_t* buffer, std::size_t byte_count) const noexcept;
    void decrypt(const std::uint8_t* in, std::uint8_t* out,
                 std::size_t byte_count) const noexcept;
    std::uint32_t table_word(std::size_t index) const noexcept {
        return index < kTableWords ? s_[index] : 0u;
    }
private:
    std::array<std::uint32_t, kTableWords> s_{{}};
};
class CryptoContainer {
public:
    CryptoContainer(std::size_t size, const Rc5Key& key);
    CryptoContainer(const std::uint8_t* data, std::size_t size, const Rc5Key& key);
    std::size_t size() const noexcept { return size_; }
    const std::uint8_t* data() const noexcept {
        return reinterpret_cast<const std::uint8_t*>(storage_.data());
    }
    std::uint8_t get_byte(std::size_t pos) const noexcept;
    std::uint16_t get_word(std::size_t pos) const noexcept;
    std::uint32_t get_dword(std::size_t pos) const noexcept;
    std::uint64_t get_qword(std::size_t pos) const noexcept;
    bool set_byte(std::size_t pos, std::uint8_t value) noexcept;
    bool set_word(std::size_t pos, std::uint16_t value) noexcept;
    bool set_dword(std::size_t pos, std::uint32_t value) noexcept;
    bool set_qword(std::size_t pos, std::uint64_t value) noexcept;
private:
    bool read(std::size_t pos, std::uint8_t* out, std::size_t count) const noexcept;
    bool write(std::size_t pos, const std::uint8_t* in, std::size_t count) noexcept;
    std::vector<std::uint32_t> storage_;
    std::size_t size_;
    CipherRc5 cipher_;
};
std::uint32_t crc32(const void* data, std::size_t length) noexcept;
std::uint32_t crc32_standard(const void* data, std::size_t length) noexcept;
std::uint32_t crc32_table_entry(std::size_t index) noexcept;
class CrcValueCryptor {
public:
    explicit CrcValueCryptor(std::uint32_t key) noexcept : key_(key) {}
    std::uint32_t decrypt(std::uint32_t value) noexcept;
    std::uint32_t encrypt(std::uint32_t value) noexcept;
    std::uint32_t key() const noexcept { return key_; }
private:
    std::uint32_t key_;
};
class Sha1 {
public:
    Sha1();
    void reset() noexcept;
    void input(const std::uint8_t* data, std::size_t length) noexcept;
    const std::uint8_t* result() noexcept;
    std::size_t result_size() const noexcept { return digest_.size(); }
private:
    void process_block() noexcept;
    void pad_message() noexcept;
    bool computed_ = false;
    std::size_t block_index_ = 0;
    std::array<std::uint8_t, 64> block_{{}};
    std::uint32_t length_high_ = 0;
    std::uint32_t length_low_ = 0;
    std::array<std::uint32_t, 5> hash_{{}};
    std::array<std::uint32_t, 5> digest_{{}};
};
std::string base64_encode(const std::uint8_t* data, std::size_t length);
std::vector<std::uint8_t> base64_decode(const char* text, std::size_t length);
class BigNumber {
public:
    BigNumber() = default;
    BigNumber(const std::uint8_t* data, std::size_t size,
              bool inverse_order = false);
    static BigNumber from_hex(const std::string& text);
    std::size_t size() const noexcept { return bytes_.size(); }
    bool empty() const noexcept { return bytes_.empty(); }
    std::uint8_t operator[](std::size_t index) const noexcept;
    const std::vector<std::uint8_t>& bytes() const noexcept { return bytes_; }
    std::string hex() const;
    bool operator<(const BigNumber& other) const noexcept;
    BigNumber modpow(const BigNumber& exponent, const BigNumber& modulus) const;
private:
    std::vector<std::uint8_t> bytes_;
};
std::uint32_t fnv1a32(const void* data, std::size_t length,
                      std::uint32_t seed = 0x811C9DC5u) noexcept;
std::uint64_t fnv1a64(const void* data, std::size_t length,
                      std::uint64_t seed = 0xCBF29CE484222325ULL) noexcept;
struct StringDirectory {
    std::uint32_t number_of_entries;
};
struct StringEntry {
    std::uint32_t id;
    std::uint32_t offset_to_data;
    std::uint32_t size;
};
std::uint8_t string_stream_byte(std::uint8_t cipher, std::uint32_t key,
                                std::size_t index) noexcept;
std::uint16_t string_stream_word(std::uint16_t cipher, std::uint32_t key,
                                 std::size_t index) noexcept;
std::vector<std::uint8_t> encrypt_string_a(const std::string& plaintext,
                                           std::uint32_t key);
std::string decrypt_string_a(const std::uint8_t* ciphertext, std::size_t bytes,
                             std::uint32_t key);
std::vector<std::uint8_t> encrypt_string_w(const std::u16string& plaintext,
                                           std::uint32_t key);
std::u16string decrypt_string_w(const std::uint8_t* ciphertext, std::size_t bytes,
                                std::uint32_t key);
StringDirectory decrypt_string_directory(const StringDirectory& encoded,
                                         std::uint32_t key) noexcept;
StringEntry decrypt_string_entry(const StringEntry& encoded,
                                 std::uint32_t key) noexcept;
class StringManager {
public:
    StringManager(const std::uint8_t* blob, std::size_t blob_size,
                  std::uintptr_t module_base, std::uint32_t key);
    std::size_t size() const noexcept { return entries_.size(); }
    bool valid() const noexcept { return valid_; }
    std::optional<std::string> decrypt_string(std::uintptr_t pointer) const;
    std::optional<std::string> decrypt_by_id(std::uint32_t id) const;
    const StringEntry* entry(std::size_t index) const noexcept;
private:
    std::optional<std::string> decrypt_entry(const StringEntry& entry) const;
    std::vector<StringEntry> entries_;
    const std::uint8_t* blob_ = nullptr;
    std::size_t blob_size_ = 0;
    std::uintptr_t module_base_ = 0;
    std::uint32_t key_ = 0;
    bool valid_ = false;
    mutable std::mutex mutex_;
    mutable std::vector<std::optional<std::string>> cache_;
};
struct ResourceDirectory {
    std::uint32_t number_of_named_entries;
    std::uint32_t number_of_id_entries;
};
struct ResourceDirectoryEntry {
    std::uint32_t name;
    std::uint32_t offset_to_data;
};
struct ResourceDataEntry {
    std::uint32_t offset_to_data;
    std::uint32_t size;
    std::uint32_t code_page;
    std::uint32_t reserved;
};
ResourceDirectory decrypt_resource_directory(const ResourceDirectory& encoded,
                                             std::uint32_t key) noexcept;
ResourceDirectoryEntry decrypt_resource_directory_entry(
    const ResourceDirectoryEntry& encoded, std::uint32_t key) noexcept;
ResourceDataEntry decrypt_resource_data_entry(const ResourceDataEntry& encoded,
                                              std::uint32_t key) noexcept;
std::u16string decrypt_resource_name(const std::uint8_t* encoded,
                                     std::size_t max_words,
                                     std::uint32_t key);
std::vector<std::uint8_t> decrypt_resource_data(const std::uint8_t* encoded,
                                                std::size_t size,
                                                std::uint32_t key);
constexpr bool is_system_resource_type(std::uint32_t type) noexcept {
    return type == 3u || type == 14u || type == 16u || type == 24u;
}
class ResourceTree {
public:
    ResourceTree(const std::uint8_t* blob, std::size_t blob_size,
                 std::uint32_t key);
    std::optional<ResourceDataEntry> find(std::uint32_t type,
                                          std::uint32_t name,
                                          std::uint32_t language) const;
    std::optional<std::vector<std::uint8_t>> load(std::uint32_t type,
                                                  std::uint32_t name,
                                                  std::uint32_t language) const;
private:
    const std::uint8_t* directory_for(std::uint32_t relative_offset) const noexcept;
    const ResourceDirectoryEntry* find_entry(const ResourceDirectory* dir,
                                              std::uint32_t id) const noexcept;
    const std::uint8_t* blob_;
    std::size_t blob_size_;
    std::uint32_t key_;
};
struct KeySchedule {
    std::array<std::uint32_t, 32> rk{{}};
    std::uint32_t seed = 0;
    std::uint32_t step = 0;
};
struct InputKey {
    std::array<std::uint8_t, 8> nonce{{}};
    std::uint32_t seed = 0;
    std::uint32_t step = 0;
};
void init_key_schedule(KeySchedule* schedule, const InputKey* key) noexcept;
std::uint64_t feistel_encrypt_block(std::uint64_t block,
                                    const std::uint32_t* round_keys) noexcept;
std::uint64_t feistel_decrypt_block(std::uint64_t block,
                                    const std::uint32_t* round_keys) noexcept;
std::uint8_t crypt_blob_read_byte(const std::vector<std::uint8_t>& blob,
                                  const KeySchedule& keys,
                                  std::uint64_t offset) noexcept;
bool crypt_blob_write_bytes(std::vector<std::uint8_t>* blob,
                            const KeySchedule& keys, std::uint64_t offset,
                            const std::uint8_t* value, std::size_t count) noexcept;
bool crypt_blob_write_byte(std::vector<std::uint8_t>* blob,
                           const KeySchedule& keys, std::uint64_t offset,
                           std::uint8_t value) noexcept;
constexpr std::uint32_t msvc_lcg_next(std::uint32_t* state) noexcept {
    *state = (*state * 214013u + 2531011u) & 0xFFFFFFFFu;
    return *state >> 16;
}
}
}
#endif
