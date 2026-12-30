#include "unpacker_312.hpp"
#include <algorithm>
#include <array>
#include <cstring>
namespace vmp311::unpack312 {
namespace {
constexpr unsigned kNumStates = 12u;
constexpr unsigned kNumPosStates = 1u << kPb;
constexpr unsigned kNumPosStatesMax = 16u;
constexpr unsigned kNumLenToPosStates = 4u;
constexpr unsigned kNumPosSlotBits = 6u;
constexpr unsigned kNumAlignBits = 4u;
constexpr unsigned kStartPosModelIndex = 4u;
constexpr unsigned kEndPosModelIndex = 14u;
constexpr unsigned kNumFullDistances = 1u << (kEndPosModelIndex >> 1u);
constexpr unsigned kMatchMinLen = 2u;
constexpr unsigned kNumLitStates = 7u;
constexpr unsigned kBitModelTotalBits = 11u;
constexpr std::uint16_t kBitModelTotal = static_cast<std::uint16_t>(1u << kBitModelTotalBits);
constexpr unsigned kNumMoveBits = 5u;
constexpr std::uint32_t kTopValue = 1u << 24u;
constexpr std::size_t kBasePropCount = 1846u;
constexpr std::size_t kLiteralPropCount = 0x300u << (kLc + kLp);
constexpr std::size_t kPropCount = kBasePropCount + kLiteralPropCount;
constexpr std::size_t kIsMatch = 0u;
constexpr std::size_t kIsRep = kIsMatch + kNumStates * kNumPosStatesMax;
constexpr std::size_t kIsRepG0 = kIsRep + kNumStates;
constexpr std::size_t kIsRepG1 = kIsRepG0 + kNumStates;
constexpr std::size_t kIsRepG2 = kIsRepG1 + kNumStates;
constexpr std::size_t kIsRep0Long = kIsRepG2 + kNumStates;
constexpr std::size_t kPosSlot = kIsRep0Long + kNumStates * kNumPosStatesMax;
constexpr std::size_t kSpecPos = kPosSlot + kNumLenToPosStates * (1u << kNumPosSlotBits);
constexpr std::size_t kAlign = kSpecPos + (kNumFullDistances - kEndPosModelIndex);
constexpr std::size_t kLenCoder = kAlign + (1u << kNumAlignBits);
constexpr std::size_t kRepLenCoder = kLenCoder + 514u;
constexpr std::size_t kLiteral = kRepLenCoder + 514u;
static_assert(kLiteral == kBasePropCount, "lzma probability layout");
static_assert(kPropCount == 7990u, "lzma probability count");
struct RangeDecoder {
    RangeDecoder(const std::uint8_t* in, std::size_t size) noexcept
        : in_(in), size_(size), pos_(0u), range_(0xFFFFFFFFu), code_(0u), ok_(in != nullptr && size >= 5u) {
        if (ok_ && in_[0] != 0u) {
            ok_ = false;
            return;
        }
        for (unsigned i = 0u; i < 5u && ok_; ++i) {
            code_ = (code_ << 8u) | next();
        }
    }
    bool ok() const noexcept { return ok_; }
    std::size_t consumed() const noexcept { return pos_; }
    unsigned decode_bit(std::uint16_t& prob) noexcept {
        const std::uint32_t bound = (range_ >> kBitModelTotalBits) * prob;
        unsigned bit = 0u;
        if (code_ < bound) {
            range_ = bound;
            prob = static_cast<std::uint16_t>(prob + ((kBitModelTotal - prob) >> kNumMoveBits));
        } else {
            range_ -= bound;
            code_ -= bound;
            prob = static_cast<std::uint16_t>(prob - (prob >> kNumMoveBits));
            bit = 1u;
        }
        if (range_ < kTopValue) {
            range_ <<= 8u;
            code_ = (code_ << 8u) | next();
        }
        return bit;
    }
    std::uint32_t decode_direct_bits(unsigned num_bits) noexcept {
        std::uint32_t result = 0u;
        for (unsigned i = 0u; i < num_bits; ++i) {
            range_ >>= 1u;
            std::uint32_t bit = 0u;
            if (code_ >= range_) {
                code_ -= range_;
                bit = 1u;
            }
            result = (result << 1u) | bit;
            if (range_ < kTopValue) {
                range_ <<= 8u;
                code_ = (code_ << 8u) | next();
            }
        }
        return result;
    }
private:
    std::uint32_t next() noexcept {
        if (pos_ >= size_) {
            ok_ = false;
            return 0u;
        }
        return in_[pos_++];
    }
    const std::uint8_t* in_;
    std::size_t size_;
    std::size_t pos_;
    std::uint32_t range_;
    std::uint32_t code_;
    bool ok_;
};
bool fail_out(std::vector<std::uint8_t>& out, std::size_t* consumed, std::string* err, const char* message) {
    out.clear();
    if (consumed != nullptr) *consumed = 0u;
    if (err != nullptr) *err = message;
    return false;
}
unsigned decode_bit_tree(RangeDecoder& rc, std::uint16_t* probs, unsigned num_bits) noexcept {
    unsigned symbol = 1u;
    for (unsigned i = 0u; i < num_bits; ++i) {
        symbol = (symbol << 1u) | rc.decode_bit(probs[symbol]);
    }
    return symbol - (1u << num_bits);
}
std::uint32_t decode_reverse_bit_tree(RangeDecoder& rc, std::uint16_t* probs, unsigned num_bits) noexcept {
    unsigned m = 1u;
    std::uint32_t symbol = 0u;
    for (unsigned i = 0u; i < num_bits; ++i) {
        const unsigned bit = rc.decode_bit(probs[m]);
        m = (m << 1u) | bit;
        symbol |= static_cast<std::uint32_t>(bit) << i;
    }
    return symbol;
}
unsigned decode_len(RangeDecoder& rc, std::uint16_t* probs, unsigned pos_state) noexcept {
    if (rc.decode_bit(probs[0]) == 0u) {
        return 2u + decode_bit_tree(rc, probs + 2u + (pos_state << 3u), 3u);
    }
    if (rc.decode_bit(probs[1]) == 0u) {
        return 10u + decode_bit_tree(rc, probs + 2u + 128u + (pos_state << 3u), 3u);
    }
    return 18u + decode_bit_tree(rc, probs + 2u + 256u, 8u);
}
bool copy_match(std::vector<std::uint8_t>& out, unsigned len, std::uint32_t distance, std::size_t max_out) {
    if (distance >= kDictSize || distance >= out.size()) return false;
    if (static_cast<std::size_t>(len) > max_out - out.size()) return false;
    if (out.capacity() - out.size() < len) out.reserve(std::min(max_out, out.size() + len + 4096u));
    for (unsigned i = 0u; i < len; ++i) {
        const std::uint8_t value = out[out.size() - static_cast<std::size_t>(distance) - 1u];
        out.push_back(value);
    }
    return true;
}
}
const std::vector<SectionStream>& sections() noexcept {
    static const std::vector<SectionStream> kSections = {
        {"con", ".text", 0x1000u, 0x362d00u, 0x4e5c3c7u, 0x28509c7u, 0xd0u, true, 0x362e00u, 0x1109b0u, false, false, 0u, 71u, 10u,
         "918c49ea15c81fb98fef4d120cc14c7e3f4f2ceaaf32877dd74574dafd4e7d37",
         "b8ce348558a560cffe890ab9a6a30d9b68e4187f8d8499603a848ac821f2c13e",
         "b8ce348558a560cffe890ab9a6a30d9b68e4187f8d8499603a848ac821f2c13e",
         "f45cd99e0b5820b662b375804483cb7f967606789462e51a6c6b71af5e3cd3c3"},
        {"con", ".rdata", 0x364000u, 0x112c1d8u, 0x304f7b4u, 0xa43db4u, 0x59u, true, 0x112c200u, 0xf6a647u, true, false, 11358u, 0u, 0u,
         "7990ee5eb490f9f5c591d4df2c8ad59566a1ef66fece13238f5fe7e597d2f1e8",
         "aec8733fb20972109c37dc416a8ffced44b77bcf5ad516f9a0f65c322df4e05b",
         "b07be58054b58e2a2bc357f341a322832de8f8721f3a445d2232d2795a108972",
         "b07be58054b58e2a2bc357f341a322832de8f8721f3a445d2232d2795a108972"},
        {"con", ".data", 0x1491000u, 0x18aa8u, 0x302b72fu, 0xa1fd2fu, 0xffu, true, 0x10600u, 0x42c6u, false, false, 4603u, 9952u, 2643u,
         "49258d334573f6277dc3ee4f3fa55aecb84b60592876490bba6fe6ef717de721",
         "ab7d51da2b83c2633e844824d2598efa24710ffa552ecc9f0f600b2f4d24d591",
         "9c7b4e5247eb3b8ea1cbc96c3c613dd30367ee1e6d2b484ccc165d7aee462636",
         "837a8704d543256a48bb04e8076a62993f637a99f641ccb9e1530c4ed50858f6"},
        {"con", ".pdata", 0x14aa000u, 0x1dd54u, 0x300c3cau, 0xa009cau, 0xffu, true, 0x1de00u, 0x1dfc1u, true, true, 0u, 0u, 0u,
         "85ad93ebd67deabed4199513a0a26d55902561a96da6bc2a5bf7a74ba97b1df1",
         "bf19d2e16d1a7b3e061fcc97b23759e2a8f87e7aafbb4f54d132eef94f2b8d80",
         "bf19d2e16d1a7b3e061fcc97b23759e2a8f87e7aafbb4f54d132eef94f2b8d80",
         "bf19d2e16d1a7b3e061fcc97b23759e2a8f87e7aafbb4f54d132eef94f2b8d80"},
        {"con", ".Io'", 0x14c8000u, 0x114252bu, 0x3fd0fa1u, 0x19c55a1u, 0x71u, true, 0x1142600u, 0xe26867u, false, false, 250u, 2527u, 349u,
         "0f4aad703909b30bf6216441b2c15d7bf186ef7d7a5edaf99e3a118d0eeed5d3",
         "12cc41ca0749e02f306a79dca79e9500dc9a34d00006428a91293ec10dd9cc14",
         "a2a7c544d25c272c54849c4efab1c9ddb19ac2bdfbab61618901ac8453aa72b8",
         "d8d8fc1b96cd3937e45776cf0545ce5290391c7d9ffe1a08b9229fb123053dab"},
        {"gui", ".text", 0x1000u, 0xc02802u, 0x5daf484u, 0x29f6a84u, 0x2fu, true, 0xc02a00u, 0x433390u, false, false, 0u, 80u, 9u,
         "27fba216a8c4f7f2e811255ae8b23db5e01f11bcb4211143d9ebf3be9e1fcd3c",
         "6726d9230a144567290807de61cbefe70d3470eeaccf4032b9aa896603fffc78",
         "6726d9230a144567290807de61cbefe70d3470eeaccf4032b9aa896603fffc78",
         "2376c6df93d7e809bcf1f8e79f0c6a2e0bd08de827fdfa23e5d9e28a92b0828c"},
        {"gui", ".rdata", 0xc04000u, 0x1525d34u, 0x3b67aa5u, 0x7af0a5u, 0x5fu, true, 0x1525e00u, 0x10ef56bu, false, false, 38246u, 276u, 46u,
         "23061c6bcbb6bbd12c88e88a47bd7ebb52ee9fd0b85e2a38b76bc4179f30da74",
         "883c32c669bd4b1e0ca094be914da4282df6906bcdb43b51476b7afea82c6d76",
         "a40deeef12df07eaa26ad5c0eef6b69ec889176e57fbc4fc066d47f734a4e2b1",
         "2a25ef050980ec3968f5a839d138d3d97ef2b751dea64aa7ae9baa13b84d7c89"},
        {"gui", ".data", 0x212a000u, 0x38dfcu, 0x4eaed6au, 0x1af636au, 0x00u, true, 0x25800u, 0xa4d2u, false, false, 6978u, 15805u, 4013u,
         "cbf3e45e0d40862fed84d193ac0d84a65faffcd568e6aa1e17595f7d219cc42b",
         "34250fe2cbcee63b226db03bd0ffa0c52fcd3f0cdc786e0983e09041b2c1b431",
         "968f303d016be51fb4129e0ff365aad824b4da66b3a11db80ab14f78e3165fd4",
         "79008056c5845432c83a9e635b6f4344bac19eb85f5f91009f4575178574a050"},
        {"gui", ".pdata", 0x2163000u, 0x8f79cu, 0x6233bedu, 0x2e7b1edu, 0x50u, true, 0x8f800u, 0x905b7u, true, true, 0u, 0u, 0u,
         "f99d2eefd55da78a3442ae6de81accef6f0df38f8326e0afb100c80515205d87",
         "fc3f827e31bac35d592fb06b77f40c1328a2a3150ea07f08041101af882de6f8",
         "fc3f827e31bac35d592fb06b77f40c1328a2a3150ea07f08041101af882de6f8",
         "fc3f827e31bac35d592fb06b77f40c1328a2a3150ea07f08041101af882de6f8"},
        {"gui", ".qtmetad", 0x21f3000u, 0x110u, 0x4ec72bcu, 0x1b0e8bcu, 0x4au, true, 0x200u, 0xd4u, true, true, 0u, 0u, 0u,
         "33a80619e2c0873ad6e5deb1dc017c731876f323eead156e62ad55a6a3afcd2a",
         "b99fa4213f3055b83ac23e2c2d5c375718a480c7b78e7d6f5b28ee3fc3d693a2",
         "b99fa4213f3055b83ac23e2c2d5c375718a480c7b78e7d6f5b28ee3fc3d693a2",
         "b99fa4213f3055b83ac23e2c2d5c375718a480c7b78e7d6f5b28ee3fc3d693a2"},
        {"gui", "_RDATA", 0x21f4000u, 0x110u, 0x4c8cdefu, 0x18d43efu, 0x4au, true, 0x200u, 0x88u, true, true, 0u, 0u, 0u,
         "c55d171b19efbe3d9ecb215c033a9c56774e258d5e7bee1c07f2dd8c05a8fdab",
         "bf6ae813102484018d360edc73c3febf22499ee57e33d1b630704fec95a89e85",
         "bf6ae813102484018d360edc73c3febf22499ee57e33d1b630704fec95a89e85",
         "bf6ae813102484018d360edc73c3febf22499ee57e33d1b630704fec95a89e85"},
        {"gui", ".$!@", 0x21f5000u, 0x11c2c33u, 0x4ecb0efu, 0x1b126efu, 0xb7u, true, 0x11c2e00u, 0xe93a14u, false, false, 250u, 4820u, 632u,
         "034219d77cd9c0dab5a153e86dd22712877c27cca1a87091b5467b8f79748de7",
         "ef8fbad1fcf4c0a3113eb0fcf7bdc0a822a447c042a188fa722e715538452cce",
         "2634682be70c92f8858af97a068d6401782d23df184a137b61c68a61d70e3946",
         "182bdabb2348e3561137205289a349408e16a66632a2c5515f7e72e71cf05448"},
    };
    return kSections;
}
const SectionStream* find_section(const char* binary, const char* name) noexcept {
    if (binary == nullptr || name == nullptr) return nullptr;
    for (const SectionStream& s : sections()) {
        if (std::strcmp(s.binary, binary) == 0 && std::strcmp(s.name, name) == 0) return &s;
    }
    return nullptr;
}
const BinaryStatus* binary_status(const char* binary) noexcept {
    static const BinaryStatus kStatus[2] = {
        {"con", "VMProtect_Con.exe", ".?&d", 5u, 5u, 5u, 1u, 2u, 3u,
         0x1ec3ae5ull, 39844352ull, 39877631ull, 16211ull, 12550ull, 3002ull,
         0x260c000ull, 0x600ull, 0x7ff626850000ull, 0x7ff4e6850000ull,
         "64e4e6a9f6aeaf5f9b07255f176593b32c4073d97d54a73b15b5e752f0ef0fa3",
         "f4a23cdff9057fcbbde03af49830feae5f0527fafef2b51d35c012df8da8ce03"},
        {"gui", "VMProtect.exe", ".3~k", 7u, 7u, 7u, 3u, 3u, 4u,
         0x2450ef4ull, 54135296ull, 54212897ull, 45474ull, 20981ull, 4700ull,
         0x33b9000ull, 0x600ull, 0x7ff684880000ull, 0x7ff544880000ull,
         "fecba6f6ad2605f70cb325f86e9c5ba9b9de7e49a471972e63903e7d6f2a411f",
         "fa4375561ee8693a06fde7f35c919b6c6c4967f11fb844e67b19e8e695cbddb4"},
    };
    if (binary == nullptr) return nullptr;
    for (const BinaryStatus& s : kStatus) {
        if (std::strcmp(s.binary, binary) == 0) return &s;
    }
    return nullptr;
}
const std::vector<StatusRow>& status_table() {
    static const std::vector<StatusRow> kRows = {
        {"stream_format", "RECOVERED", "raw LZMA1 lc=3 lp=0 pb=2 dict=16MiB no props header EOS"},
        {"stream_transform", "RECOVERED", "plain raw LZMA1 no XOR no keystream"},
        {"zero_raw_streams", "RECOVERED", "12/12 con 5/5 gui 7/7 all EOS"},
        {"pure_lzma_exact_sections", "VERIFIED", "4/12 con .pdata gui .pdata .qtmetad _RDATA"},
        {"reloc_exact_sections", "VERIFIED", "1/12 con .rdata after 11358 qword base relocations"},
        {"residual_sections", "PARTIAL", "7/12 residual bytes after base relocations"},
        {"stream_bytes", "RECOVERED", "con 32258789 gui 38080244 total 70339033"},
        {"relocation_offset_table", "BOUNDARY", "not statically extracted counts inferred by diff match full offset table absent from payload metadata"},
        {"runtime_pointer_patch_table", "BOUNDARY", "not recovered residual bytes after base relocations include runtime pointer slots"},
        {"stream_descriptor_table", "BOUNDARY", "not located in cleartext consumed by VM-obfuscated unpacker"},
        {"runtime_globals_bss", "BOUNDARY", ".data tail beyond LZMA output populated at runtime"},
    };
    return kRows;
}
std::uint64_t total_stream_bytes() noexcept {
    std::uint64_t total = 0u;
    for (const SectionStream& s : sections()) total += s.compressed_used;
    return total;
}
std::uint64_t total_lzma_out_bytes() noexcept {
    std::uint64_t total = 0u;
    for (const SectionStream& s : sections()) total += s.lzma_out_len;
    return total;
}
std::uint64_t total_reloc_qwords() noexcept {
    std::uint64_t total = 0u;
    for (const SectionStream& s : sections()) total += s.reloc_qwords;
    return total;
}
bool unpack_section(const std::uint8_t* payload, std::size_t payload_size, std::size_t stream_off, std::vector<std::uint8_t>& out, std::size_t max_out, std::size_t* consumed, std::string* err) {
    out.clear();
    if (consumed != nullptr) *consumed = 0u;
    if (err != nullptr) err->clear();
    if (payload == nullptr || stream_off >= payload_size) {
        return fail_out(out, consumed, err, "payload range invalid");
    }
    if (max_out == 0u) return fail_out(out, consumed, err, "output limit zero");
    const std::uint8_t* in = payload + stream_off;
    const std::size_t in_size = payload_size - stream_off;
    RangeDecoder rc(in, in_size);
    if (!rc.ok()) return fail_out(out, consumed, err, "lzma stream header invalid");
    std::array<std::uint16_t, kPropCount> probs{};
    probs.fill(static_cast<std::uint16_t>(kBitModelTotal >> 1u));
    unsigned state = 0u;
    std::uint32_t rep0 = 0u;
    std::uint32_t rep1 = 0u;
    std::uint32_t rep2 = 0u;
    std::uint32_t rep3 = 0u;
    out.reserve(std::min<std::size_t>(max_out, 0x10000u));
    for (;;) {
        if (!rc.ok()) return fail_out(out, consumed, err, "lzma stream truncated");
        const unsigned pos_state = static_cast<unsigned>(out.size()) & (kNumPosStates - 1u);
        if (rc.decode_bit(probs[kIsMatch + state * kNumPosStatesMax + pos_state]) == 0u) {
            if (out.size() >= max_out) return fail_out(out, consumed, err, "output limit exceeded");
            const unsigned prev = out.empty() ? 0u : static_cast<unsigned>(out.back());
            const unsigned lit_ctx = ((static_cast<unsigned>(out.size()) & ((1u << kLp) - 1u)) << kLc) + (prev >> (8u - kLc));
            std::uint16_t* lit_probs = probs.data() + kLiteral + 0x300u * lit_ctx;
            unsigned symbol = 1u;
            if (state < kNumLitStates) {
                do {
                    symbol = (symbol << 1u) | rc.decode_bit(lit_probs[symbol]);
                } while (symbol < 0x100u);
            } else {
                if (rep0 >= out.size() || rep0 >= kDictSize) return fail_out(out, consumed, err, "lzma literal distance invalid");
                std::uint32_t match_byte = out[out.size() - static_cast<std::size_t>(rep0) - 1u];
                do {
                    match_byte <<= 1u;
                    const unsigned match_bit = (match_byte & 0x100u) >> 8u;
                    const unsigned bit = rc.decode_bit(lit_probs[0x100u + (match_bit << 8u) + symbol]);
                    symbol = (symbol << 1u) | bit;
                    if (bit != match_bit) {
                        while (symbol < 0x100u) symbol = (symbol << 1u) | rc.decode_bit(lit_probs[symbol]);
                        break;
                    }
                } while (symbol < 0x100u);
            }
            if (!rc.ok()) return fail_out(out, consumed, err, "lzma stream truncated");
            out.push_back(static_cast<std::uint8_t>(symbol & 0xffu));
            state = state < 4u ? 0u : (state < 10u ? state - 3u : state - 6u);
            continue;
        }
        if (rc.decode_bit(probs[kIsRep + state]) == 0u) {
            rep3 = rep2;
            rep2 = rep1;
            rep1 = rep0;
            const unsigned len = decode_len(rc, probs.data() + kLenCoder, pos_state);
            state = state < kNumLitStates ? 7u : 10u;
            const unsigned len_state = std::min(len - kMatchMinLen, kNumLenToPosStates - 1u);
            const unsigned pos_slot = decode_bit_tree(rc, probs.data() + kPosSlot + 64u * len_state, kNumPosSlotBits);
            if (pos_slot < kStartPosModelIndex) {
                rep0 = pos_slot;
            } else {
                const unsigned num_direct_bits = (pos_slot >> 1u) - 1u;
                rep0 = (2u | (pos_slot & 1u)) << num_direct_bits;
                if (pos_slot < kEndPosModelIndex) {
                    rep0 += decode_reverse_bit_tree(rc, probs.data() + kSpecPos + rep0 - pos_slot - 1u, num_direct_bits);
                } else {
                    rep0 += rc.decode_direct_bits(num_direct_bits - kNumAlignBits) << kNumAlignBits;
                    rep0 += decode_reverse_bit_tree(rc, probs.data() + kAlign, kNumAlignBits);
                    if (rep0 == 0xFFFFFFFFu) {
                        if (!rc.ok()) return fail_out(out, consumed, err, "lzma stream truncated");
                        if (consumed != nullptr) *consumed = rc.consumed();
                        return true;
                    }
                }
            }
            if (!rc.ok()) return fail_out(out, consumed, err, "lzma stream truncated");
            if (!copy_match(out, len, rep0, max_out)) return fail_out(out, consumed, err, "lzma match invalid");
            continue;
        }
        if (rc.decode_bit(probs[kIsRepG0 + state]) == 0u) {
            if (rc.decode_bit(probs[kIsRep0Long + state * kNumPosStatesMax + pos_state]) == 0u) {
                state = state < kNumLitStates ? 9u : 11u;
                if (!rc.ok()) return fail_out(out, consumed, err, "lzma stream truncated");
                if (rep0 >= out.size() || rep0 >= kDictSize || out.size() >= max_out) return fail_out(out, consumed, err, "lzma short rep invalid");
                out.push_back(out[out.size() - static_cast<std::size_t>(rep0) - 1u]);
                continue;
            }
        } else {
            std::uint32_t distance = 0u;
            if (rc.decode_bit(probs[kIsRepG1 + state]) == 0u) {
                distance = rep1;
            } else {
                if (rc.decode_bit(probs[kIsRepG2 + state]) == 0u) {
                    distance = rep2;
                } else {
                    distance = rep3;
                    rep3 = rep2;
                }
                rep2 = rep1;
            }
            rep1 = rep0;
            rep0 = distance;
        }
        const unsigned len = decode_len(rc, probs.data() + kRepLenCoder, pos_state);
        state = state < kNumLitStates ? 8u : 11u;
        if (!rc.ok()) return fail_out(out, consumed, err, "lzma stream truncated");
        if (!copy_match(out, len, rep0, max_out)) return fail_out(out, consumed, err, "lzma rep invalid");
    }
}
bool unpack_section(const std::vector<std::uint8_t>& payload, std::size_t stream_off, std::vector<std::uint8_t>& out, std::size_t max_out, std::size_t* consumed, std::string* err) {
    return unpack_section(payload.data(), payload.size(), stream_off, out, max_out, consumed, err);
}
bool apply_base_relocations(std::uint8_t* data, std::size_t size, const std::uint32_t* offsets, std::size_t count, std::uint64_t delta, std::string* err) {
    if (err != nullptr) err->clear();
    if (count == 0u) return true;
    if (data == nullptr || offsets == nullptr) {
        if (err != nullptr) *err = "relocation inputs invalid";
        return false;
    }
    for (std::size_t i = 0u; i < count; ++i) {
        const std::uint64_t off = offsets[i];
        if (off > size || size - off < 8u) {
            if (err != nullptr) *err = "relocation offset outside section";
            return false;
        }
    }
    for (std::size_t i = 0u; i < count; ++i) {
        const std::size_t off = static_cast<std::size_t>(offsets[i]);
        std::uint64_t value = 0u;
        for (unsigned b = 0u; b < 8u; ++b) {
            value |= static_cast<std::uint64_t>(data[off + b]) << (8u * b);
        }
        value += delta;
        for (unsigned b = 0u; b < 8u; ++b) {
            data[off + b] = static_cast<std::uint8_t>(value >> (8u * b));
        }
    }
    return true;
}
bool apply_base_relocations(std::vector<std::uint8_t>& data, const std::vector<std::uint32_t>& offsets, std::uint64_t delta, std::string* err) {
    return apply_base_relocations(data.data(), data.size(), offsets.data(), offsets.size(), delta, err);
}
void fit_section_bytes(std::vector<std::uint8_t>& data, std::uint32_t virtual_size) {
    if (data.size() > virtual_size) {
        data.resize(virtual_size);
    } else if (data.size() < virtual_size) {
        data.resize(virtual_size, 0u);
    }
}
}
