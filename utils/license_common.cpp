#include <string>
#include "license_common.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <utility>
namespace vmp312 {
namespace {
class Sha1 {
public:
    Sha1()
        : h_{0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u},
          length_(0), used_(0) {}
    void update(const std::uint8_t* data, std::size_t n) {
        if (data == nullptr) return;
        for (std::size_t i = 0; i < n; ++i) {
            block_[used_++] = data[i];
            ++length_;
            if (used_ == 64) {
                process();
                used_ = 0;
            }
        }
    }
    void update(const std::vector<std::uint8_t>& data) {
        update(data.data(), data.size());
    }
    std::array<std::uint8_t, 20> final() {
        const std::uint64_t bitLength = length_ * 8u;
        block_[used_++] = 0x80u;
        if (used_ > 56) {
            while (used_ < 64) block_[used_++] = 0u;
            process();
            used_ = 0;
        }
        while (used_ < 56) block_[used_++] = 0u;
        for (int i = 7; i >= 0; --i)
            block_[used_++] = static_cast<std::uint8_t>(bitLength >> (i * 8));
        process();
        std::array<std::uint8_t, 20> digest{};
        for (int w = 0; w < 5; ++w) {
            for (int b = 3; b >= 0; --b)
                digest[static_cast<std::size_t>(w) * 4 +
                       static_cast<std::size_t>(3 - b)] =
                    static_cast<std::uint8_t>(h_[w] >> (b * 8));
        }
        return digest;
    }
private:
    static std::uint32_t rol(std::uint32_t x, int n) {
        return (x << n) | (x >> (32 - n));
    }
    void process() {
        std::uint32_t w[80];
        for (int i = 0; i < 16; ++i) {
            const std::size_t o = static_cast<std::size_t>(i) * 4;
            w[i] = (static_cast<std::uint32_t>(block_[o]) << 24) |
                   (static_cast<std::uint32_t>(block_[o + 1]) << 16) |
                   (static_cast<std::uint32_t>(block_[o + 2]) << 8) |
                   static_cast<std::uint32_t>(block_[o + 3]);
        }
        for (int i = 16; i < 80; ++i)
            w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        std::uint32_t a = h_[0], b = h_[1], c = h_[2], d = h_[3], e = h_[4];
        for (int i = 0; i < 80; ++i) {
            std::uint32_t f = 0, k = 0;
            if (i < 20) {
                f = (b & c) | ((~b) & d);
                k = 0x5A827999u;
            } else if (i < 40) {
                f = b ^ c ^ d;
                k = 0x6ED9EBA1u;
            } else if (i < 60) {
                f = (b & c) | (b & d) | (c & d);
                k = 0x8F1BBCDCu;
            } else {
                f = b ^ c ^ d;
                k = 0xCA62C1D6u;
            }
            const std::uint32_t t = rol(a, 5) + f + e + k + w[i];
            e = d;
            d = c;
            c = rol(b, 30);
            b = a;
            a = t;
        }
        h_[0] += a; h_[1] += b; h_[2] += c; h_[3] += d; h_[4] += e;
    }
    std::uint32_t h_[5];
    std::uint8_t  block_[64]{};
    std::uint64_t length_;
    std::size_t   used_;
};
class BigInt {
public:
    std::vector<std::uint32_t> limb;
    BigInt() = default;
    explicit BigInt(std::uint32_t v) {
        if (v != 0) limb.push_back(v);
    }
    static BigInt fromBe(const std::uint8_t* p, std::size_t n) {
        BigInt r;
        if (p == nullptr || n == 0) return r;
        r.limb.assign((n + 3) / 4, 0u);
        for (std::size_t i = 0; i < n; ++i) {
            const std::size_t fromEnd = n - 1 - i;
            const std::size_t l = fromEnd / 4;
            const unsigned sh = static_cast<unsigned>((fromEnd % 4) * 8);
            r.limb[l] |= static_cast<std::uint32_t>(p[i]) << sh;
        }
        r.normalize();
        return r;
    }
    static BigInt fromBe(const std::vector<std::uint8_t>& v) {
        return fromBe(v.data(), v.size());
    }
    std::vector<std::uint8_t> toBe(bool evenWordLength = false) const {
        std::vector<std::uint8_t> out;
        for (std::size_t i = limb.size(); i-- > 0;) {
            out.push_back(static_cast<std::uint8_t>(limb[i] >> 24));
            out.push_back(static_cast<std::uint8_t>(limb[i] >> 16));
            out.push_back(static_cast<std::uint8_t>(limb[i] >> 8));
            out.push_back(static_cast<std::uint8_t>(limb[i]));
        }
        std::size_t z = 0;
        while (z < out.size() && out[z] == 0) ++z;
        out.erase(out.begin(), out.begin() + static_cast<std::ptrdiff_t>(z));
        if (evenWordLength && (out.size() % 2) != 0) out.insert(out.begin(), 0u);
        return out;
    }
    void normalize() {
        while (!limb.empty() && limb.back() == 0) limb.pop_back();
    }
    bool isZero() const { return limb.empty(); }
    std::size_t bitLength() const {
        if (limb.empty()) return 0;
        std::size_t bits = (limb.size() - 1) * 32;
        std::uint32_t v = limb.back();
        while (v != 0) { ++bits; v >>= 1; }
        return bits;
    }
    bool getBit(std::size_t i) const {
        const std::size_t l = i / 32;
        return l < limb.size() && ((limb[l] >> (i % 32)) & 1u) != 0;
    }
    friend int cmp(const BigInt& a, const BigInt& b) {
        if (a.limb.size() != b.limb.size())
            return a.limb.size() < b.limb.size() ? -1 : 1;
        for (std::size_t i = a.limb.size(); i-- > 0;) {
            if (a.limb[i] != b.limb[i])
                return a.limb[i] < b.limb[i] ? -1 : 1;
        }
        return 0;
    }
    static BigInt add(const BigInt& a, const BigInt& b) {
        BigInt r;
        const std::size_t n = std::max(a.limb.size(), b.limb.size());
        r.limb.assign(n + 1, 0u);
        std::uint64_t carry = 0;
        for (std::size_t i = 0; i < n; ++i) {
            std::uint64_t t = carry;
            if (i < a.limb.size()) t += a.limb[i];
            if (i < b.limb.size()) t += b.limb[i];
            r.limb[i] = static_cast<std::uint32_t>(t);
            carry = t >> 32;
        }
        r.limb[n] = static_cast<std::uint32_t>(carry);
        r.normalize();
        return r;
    }
    static BigInt sub(const BigInt& a, const BigInt& b) {
        BigInt r;
        r.limb.assign(a.limb.size(), 0u);
        std::int64_t borrow = 0;
        for (std::size_t i = 0; i < a.limb.size(); ++i) {
            std::int64_t t = static_cast<std::int64_t>(a.limb[i]) - borrow;
            if (i < b.limb.size()) t -= static_cast<std::int64_t>(b.limb[i]);
            if (t < 0) { t += (std::int64_t{1} << 32); borrow = 1; }
            else borrow = 0;
            r.limb[i] = static_cast<std::uint32_t>(t);
        }
        r.normalize();
        return r;
    }
    static BigInt mul(const BigInt& a, const BigInt& b) {
        BigInt r;
        if (a.isZero() || b.isZero()) return r;
        r.limb.assign(a.limb.size() + b.limb.size() + 1, 0u);
        for (std::size_t i = 0; i < a.limb.size(); ++i) {
            std::uint64_t carry = 0;
            for (std::size_t j = 0; j < b.limb.size(); ++j) {
                const std::uint64_t t =
                    static_cast<std::uint64_t>(a.limb[i]) * b.limb[j] +
                    r.limb[i + j] + carry;
                r.limb[i + j] = static_cast<std::uint32_t>(t);
                carry = t >> 32;
            }
            std::size_t k = i + b.limb.size();
            while (carry != 0) {
                const std::uint64_t t = r.limb[k] + carry;
                r.limb[k] = static_cast<std::uint32_t>(t);
                carry = t >> 32;
                ++k;
            }
        }
        r.normalize();
        return r;
    }
    static BigInt shl1(const BigInt& a) {
        BigInt r;
        if (a.isZero()) return r;
        r.limb.assign(a.limb.size() + 1, 0u);
        std::uint32_t carry = 0;
        for (std::size_t i = 0; i < a.limb.size(); ++i) {
            r.limb[i] = (a.limb[i] << 1) | carry;
            carry = a.limb[i] >> 31;
        }
        r.limb[a.limb.size()] = carry;
        r.normalize();
        return r;
    }
    static void divmod(const BigInt& a, const BigInt& b,
                       BigInt& q, BigInt& r) {
        q.limb.assign((a.bitLength() + 31) / 32, 0u);
        r = BigInt();
        for (std::size_t i = a.bitLength(); i-- > 0;) {
            r = shl1(r);
            if (a.getBit(i)) {
                if (r.limb.empty()) r.limb.push_back(1u);
                else r.limb[0] |= 1u;
            }
            if (cmp(r, b) >= 0) {
                r = sub(r, b);
                q.limb[i / 32] |= (std::uint32_t{1} << (i % 32));
            }
        }
        q.normalize();
        r.normalize();
    }
    static BigInt mod(const BigInt& a, const BigInt& n) {
        BigInt q, r;
        divmod(a, n, q, r);
        return r;
    }
    static BigInt mulmod(const BigInt& a, const BigInt& b, const BigInt& n) {
        return mod(mul(a, b), n);
    }
    static BigInt modpow(BigInt base, const BigInt& exp, const BigInt& n) {
        if (n.isZero()) return BigInt();
        BigInt result(1u);
        base = mod(base, n);
        for (std::size_t i = exp.bitLength(); i-- > 0;) {
            result = mulmod(result, result, n);
            if (exp.getBit(i)) result = mulmod(result, base, n);
        }
        return result;
    }
};
const char* const kAlphabet =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
int base64Value(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}
bool isBase64Space(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}
std::string trimView(std::string_view s) {
    std::size_t b = 0, e = s.size();
    while (b < e && isBase64Space(s[b])) ++b;
    while (e > b && isBase64Space(s[e - 1])) --e;
    return std::string(s.substr(b, e - b));
}
std::string xmlUnescape(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '&') {
            const std::size_t semi = s.find(';', i + 1);
            if (semi != std::string_view::npos && semi - i <= 8) {
                const std::string_view ent = s.substr(i + 1, semi - i - 1);
                if (ent == "amp") out.push_back('&');
                else if (ent == "lt") out.push_back('<');
                else if (ent == "gt") out.push_back('>');
                else if (ent == "quot") out.push_back('"');
                else if (ent == "apos") out.push_back('\'');
                else { out.append(s.substr(i, semi - i + 1)); }
                i = semi;
                continue;
            }
        }
        out.push_back(s[i]);
    }
    return out;
}
template <class Fn>
void forEachAttribute(std::string_view tag, Fn fn) {
    std::size_t i = 0;
    if (i < tag.size() && tag[i] == '<') ++i;
    while (i < tag.size() && tag[i] != '>' && tag[i] != '/' &&
           !isBase64Space(tag[i])) ++i;
    while (i < tag.size() && tag[i] != '>') {
        while (i < tag.size() && (isBase64Space(tag[i]) || tag[i] == '/')) ++i;
        if (i >= tag.size() || tag[i] == '>') break;
        const std::size_t ns = i;
        while (i < tag.size() && tag[i] != '=' && tag[i] != '>' &&
               !isBase64Space(tag[i])) ++i;
        const std::string_view name = tag.substr(ns, i - ns);
        while (i < tag.size() && tag[i] != '=' && tag[i] != '>') ++i;
        if (i >= tag.size() || tag[i] != '=') break;
        ++i;
        while (i < tag.size() && (tag[i] == ' ' || tag[i] == '\t')) ++i;
        if (i >= tag.size() || (tag[i] != '"' && tag[i] != '\'')) break;
        const char quote = tag[i++];
        const std::size_t vs = i;
        while (i < tag.size() && tag[i] != quote) ++i;
        fn(name, xmlUnescape(tag.substr(vs, i - vs)));
        if (i < tag.size()) ++i;
    }
}
bool isTrue(std::string_view v) {
    return v == "true" || v == "True" || v == "1" || v == "yes";
}
using Field = std::pair<std::uint8_t, std::vector<std::uint8_t>>;
std::vector<std::uint8_t> frameFields(const std::vector<Field>& fields) {
    std::vector<std::uint8_t> raw;
    for (const Field& f : fields) {
        if (f.second.size() > 0xFFFFu) return {};
        raw.push_back(f.first);
        raw.push_back(static_cast<std::uint8_t>(f.second.size() >> 8));
        raw.push_back(static_cast<std::uint8_t>(f.second.size() & 0xFFu));
        raw.insert(raw.end(), f.second.begin(), f.second.end());
    }
    const std::vector<std::uint8_t> sum = serialChecksum(raw);
    raw.push_back(static_cast<std::uint8_t>(Chunk::End));
    raw.insert(raw.end(), sum.begin(), sum.end());
    return raw;
}
std::optional<std::vector<Field>> parseFramedFields(std::string_view text) {
    const std::vector<std::uint8_t> raw = base64Decode(text);
    if (raw.size() < 5u) return std::nullopt;
    const std::size_t bodyEnd = raw.size() - 5u;
    if (raw[bodyEnd] != static_cast<std::uint8_t>(Chunk::End)) return std::nullopt;
    const std::vector<std::uint8_t> sum =
        serialChecksum(std::vector<std::uint8_t>(raw.begin(), raw.begin() + bodyEnd));
    for (std::size_t i = 0; i < 4u; ++i) {
        if (raw[bodyEnd + 1u + i] != sum[i]) return std::nullopt;
    }
    std::vector<Field> fields;
    std::size_t pos = 0;
    while (pos < bodyEnd) {
        if (pos + 3u > bodyEnd) return std::nullopt;
        const std::uint8_t tag = raw[pos++];
        const std::size_t len =
            (static_cast<std::size_t>(raw[pos]) << 8) |
            static_cast<std::size_t>(raw[pos + 1u]);
        pos += 2u;
        if (pos + len > bodyEnd) return std::nullopt;
        fields.emplace_back(tag, std::vector<std::uint8_t>(
            raw.begin() + static_cast<std::ptrdiff_t>(pos),
            raw.begin() + static_cast<std::ptrdiff_t>(pos + len)));
        pos += len;
    }
    return fields;
}
std::string stringOf(const std::vector<std::uint8_t>& b) {
    return std::string(b.begin(), b.end());
}
}
const char* errorName(Error e) {
    switch (e) {
        case Error::AllRight:                      return "ALL_RIGHT";
        case Error::UnsupportedAlgorithm:          return "UNSUPPORTED_ALGORITHM";
        case Error::UnsupportedNumberOfBits:       return "UNSUPPORTED_NUMBER_OF_BITS";
        case Error::UserNameIsTooLong:             return "USER_NAME_IS_TOO_LONG";
        case Error::EmailIsTooLong:                return "EMAIL_IS_TOO_LONG";
        case Error::UserDataIsTooLong:             return "USER_DATA_IS_TOO_LONG";
        case Error::HwidHasBadSize:                return "HWID_HAS_BAD_SIZE";
        case Error::ProductCodeHasBadSize:         return "PRODUCT_CODE_HAS_BAD_SIZE";
        case Error::SerialNumberTooLong:           return "SERIAL_NUMBER_TOO_LONG";
        case Error::BadProductInfo:                return "BAD_PRODUCT_INFO";
        case Error::BadSerialNumberInfo:           return "BAD_SERIAL_NUMBER_INFO";
        case Error::BadSerialNumberContainer:      return "BAD_SERIAL_NUMBER_CONTAINER";
        case Error::NotEmptySerialNumberContainer: return "NOT_EMPTY_SERIAL_NUMBER_CONTAINER";
        case Error::BadPrivateExponent:            return "BAD_PRIVATE_EXPONENT";
        case Error::BadModulus:                    return "BAD_MODULUS";
        case Error::HwidIsTooLong:                 return "HWID_IS_TOO_LONG";
        case Error::MalformedSerial:               return "MALFORMED_SERIAL";
        case Error::ChecksumMismatch:              return "CHECKSUM_MISMATCH";
        case Error::ProductCodeMismatch:           return "PRODUCT_CODE_MISMATCH";
        case Error::BadPublicExponent:             return "BAD_PUBLIC_EXPONENT";
        case Error::HwidMismatch:                  return "HWID_MISMATCH";
        case Error::SerialExpired:                 return "SERIAL_EXPIRED";
        case Error::RunningTimeOver:               return "RUNNING_TIME_OVER";
        case Error::MaxBuildExpired:               return "MAX_BUILD_EXPIRED";
        case Error::SerialBlacklisted:             return "SERIAL_BLACKLISTED";
        case Error::BadActivationRequest:          return "BAD_ACTIVATION_REQUEST";
        case Error::BadActivationResponse:         return "BAD_ACTIVATION_RESPONSE";
        case Error::ActivationCodeRejected:        return "ACTIVATION_CODE_REJECTED";
        case Error::BadConfig:                     return "BAD_CONFIG";
    }
    return "UNKNOWN";
}
std::uint32_t makeDate(std::uint16_t year, std::uint8_t month, std::uint8_t day) {
    return (static_cast<std::uint32_t>(year) << 16) |
           (static_cast<std::uint32_t>(month) << 8) |
           static_cast<std::uint32_t>(day);
}
Date unpackDate(std::uint32_t packed) {
    Date d;
    d.year = static_cast<std::uint16_t>((packed >> 16) & 0xFFFFu);
    d.month = static_cast<std::uint8_t>((packed >> 8) & 0xFFu);
    d.day = static_cast<std::uint8_t>(packed & 0xFFu);
    return d;
}
std::vector<std::string> decodeStateFlags(std::uint32_t flags) {
    std::vector<std::string> names;
    if (flags == SERIAL_STATE_SUCCESS) {
        names.push_back("SERIAL_STATE_SUCCESS");
        return names;
    }
    struct FlagEntry { std::uint32_t bit; const char* name; };
    static const FlagEntry table[] = {
        {SERIAL_STATE_FLAG_CORRUPTED,        "SERIAL_STATE_FLAG_CORRUPTED"},
        {SERIAL_STATE_FLAG_INVALID,          "SERIAL_STATE_FLAG_INVALID"},
        {SERIAL_STATE_FLAG_BLACKLISTED,      "SERIAL_STATE_FLAG_BLACKLISTED"},
        {SERIAL_STATE_FLAG_DATE_EXPIRED,     "SERIAL_STATE_FLAG_DATE_EXPIRED"},
        {SERIAL_STATE_FLAG_RUNNING_TIME_OVER,"SERIAL_STATE_FLAG_RUNNING_TIME_OVER"},
        {SERIAL_STATE_FLAG_BAD_HWID,         "SERIAL_STATE_FLAG_BAD_HWID"},
        {SERIAL_STATE_FLAG_MAX_BUILD_EXPIRED,"SERIAL_STATE_FLAG_MAX_BUILD_EXPIRED"}
    };
    for (const FlagEntry& item : table) {
        if ((flags & item.bit) != 0u) names.push_back(item.name);
    }
    return names;
}
std::uint32_t evaluateSerialState(const SerialInfo& info,
                                  const StateContext& ctx,
                                  std::string_view serialText) {
    std::uint32_t flags = SERIAL_STATE_SUCCESS;
    if ((info.flags & HasHardwareId) != 0u) {
        const std::optional<std::vector<std::uint8_t>> hw = decodeHwid(info.hardwareId);
        if (!hw || (hw->size() % 4u) != 0u ||
            (!ctx.currentHwid.empty() && *hw != ctx.currentHwid))
            flags |= SERIAL_STATE_FLAG_BAD_HWID;
    }
    if ((info.flags & HasExpDate) != 0u && ctx.todayPacked != 0u &&
        ctx.todayPacked > info.expDate)
        flags |= SERIAL_STATE_FLAG_DATE_EXPIRED;
    if ((info.flags & HasMaxBuildDate) != 0u && ctx.buildPacked != 0u &&
        ctx.buildPacked > info.maxBuildDate)
        flags |= SERIAL_STATE_FLAG_MAX_BUILD_EXPIRED;
    if ((info.flags & HasTimeLimit) != 0u && info.timeLimit != 0u &&
        ctx.runningMinutesUsed >= info.timeLimit)
        flags |= SERIAL_STATE_FLAG_RUNNING_TIME_OVER;
    for (const std::string& blocked : ctx.blacklistedSerials) {
        if (blocked == serialText) {
            flags |= SERIAL_STATE_FLAG_BLACKLISTED;
            break;
        }
    }
    return flags;
}
std::string base64Encode(const std::vector<std::uint8_t>& data, bool lineBreaks) {
    std::string out;
    const auto put = [&](char c) {
        out.push_back(c);
        if (lineBreaks && (out.size() % 77u) == 76u) out.push_back('\n');
    };
    std::size_t i = 0;
    while (i + 3u <= data.size()) {
        const std::uint32_t v =
            (static_cast<std::uint32_t>(data[i]) << 16) |
            (static_cast<std::uint32_t>(data[i + 1u]) << 8) |
            static_cast<std::uint32_t>(data[i + 2u]);
        put(kAlphabet[(v >> 18) & 63u]);
        put(kAlphabet[(v >> 12) & 63u]);
        put(kAlphabet[(v >> 6) & 63u]);
        put(kAlphabet[v & 63u]);
        i += 3u;
    }
    const std::size_t rem = data.size() - i;
    if (rem == 1u) {
        const std::uint32_t v = static_cast<std::uint32_t>(data[i]) << 16;
        put(kAlphabet[(v >> 18) & 63u]);
        put(kAlphabet[(v >> 12) & 63u]);
        put('=');
        put('=');
    } else if (rem == 2u) {
        const std::uint32_t v =
            (static_cast<std::uint32_t>(data[i]) << 16) |
            (static_cast<std::uint32_t>(data[i + 1u]) << 8);
        put(kAlphabet[(v >> 18) & 63u]);
        put(kAlphabet[(v >> 12) & 63u]);
        put(kAlphabet[(v >> 6) & 63u]);
        put('=');
    }
    return out;
}
std::vector<std::uint8_t> base64Decode(std::string_view text) {
    std::vector<std::uint8_t> out;
    std::uint32_t acc = 0;
    int bits = 0;
    for (char c : text) {
        if (c == '=') break;
        const int v = base64Value(c);
        if (v < 0) continue;
        acc = (acc << 6) | static_cast<std::uint32_t>(v);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back(static_cast<std::uint8_t>(acc >> bits));
            acc &= (bits == 0) ? 0u : ((1u << bits) - 1u);
        }
    }
    return out;
}
std::optional<std::vector<std::uint8_t>> base64DecodeStrict(std::string_view text) {
    std::vector<int> vals;
    std::size_t padding = 0;
    bool seenPad = false;
    for (char c : text) {
        if (isBase64Space(c)) continue;
        if (c == '=') {
            seenPad = true;
            if (++padding > 2u) return std::nullopt;
            continue;
        }
        if (seenPad) return std::nullopt;
        const int v = base64Value(c);
        if (v < 0) return std::nullopt;
        vals.push_back(v);
    }
    if (vals.empty()) return std::vector<std::uint8_t>{};
    if (padding == 1u && vals.size() % 4u != 3u) return std::nullopt;
    if (padding == 2u && vals.size() % 4u != 2u) return std::nullopt;
    if (padding == 0u && vals.size() % 4u != 0u) return std::nullopt;
    std::vector<std::uint8_t> out;
    std::uint32_t acc = 0;
    int bits = 0;
    for (int v : vals) {
        acc = (acc << 6) | static_cast<std::uint32_t>(v);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back(static_cast<std::uint8_t>(acc >> bits));
            acc &= (bits == 0) ? 0u : ((1u << bits) - 1u);
        }
    }
    if (bits > 0 && (acc & ((1u << bits) - 1u)) != 0u) return std::nullopt;
    return out;
}
std::string sha1Hex(const std::vector<std::uint8_t>& data) {
    Sha1 sha;
    sha.update(data);
    const auto d = sha.final();
    static const char* digits = "0123456789abcdef";
    std::string s;
    s.reserve(40u);
    for (std::uint8_t b : d) {
        s.push_back(digits[b >> 4]);
        s.push_back(digits[b & 0x0Fu]);
    }
    return s;
}
std::vector<std::uint8_t> serialChecksum(const std::vector<std::uint8_t>& body) {
    Sha1 sha;
    sha.update(body);
    const auto d = sha.final();
    return std::vector<std::uint8_t>{d[3], d[2], d[1], d[0]};
}
Error buildSerialBody(const ProductInfo& product, const SerialInfo& info,
                      std::vector<std::uint8_t>& out) {
    out.clear();
    if (product.algorithm != kAlgorithmRsa) return Error::UnsupportedAlgorithm;
    if ((product.nBits % 16u) != 0u || product.nBits < kMinBits ||
        product.nBits > kMaxBits)
        return Error::UnsupportedNumberOfBits;
    if (product.privateExponent.empty()) return Error::BadPrivateExponent;
    if (product.modulus.empty()) return Error::BadModulus;
    if (product.productCode.size() != kProductCodeSize)
        return Error::ProductCodeHasBadSize;
    out.push_back(static_cast<std::uint8_t>(Chunk::Version));
    out.push_back(0x01u);
    if ((info.flags & HasUserName) != 0u) {
        if (info.userName.size() > 255u) return Error::UserNameIsTooLong;
        out.push_back(static_cast<std::uint8_t>(Chunk::UserName));
        out.push_back(static_cast<std::uint8_t>(info.userName.size()));
        out.insert(out.end(), info.userName.begin(), info.userName.end());
    }
    if ((info.flags & HasEmail) != 0u) {
        if (info.email.size() > 255u) return Error::EmailIsTooLong;
        out.push_back(static_cast<std::uint8_t>(Chunk::Email));
        out.push_back(static_cast<std::uint8_t>(info.email.size()));
        out.insert(out.end(), info.email.begin(), info.email.end());
    }
    if ((info.flags & HasHardwareId) != 0u) {
        const std::vector<std::uint8_t> hwid = base64Decode(info.hardwareId);
        if (hwid.size() > 255u) return Error::HwidIsTooLong;
        if ((hwid.size() % 4u) != 0u) return Error::HwidHasBadSize;
        out.push_back(static_cast<std::uint8_t>(Chunk::HardwareId));
        out.push_back(static_cast<std::uint8_t>(hwid.size()));
        out.insert(out.end(), hwid.begin(), hwid.end());
    }
    if ((info.flags & HasExpDate) != 0u) {
        out.push_back(static_cast<std::uint8_t>(Chunk::ExpDate));
        out.push_back(static_cast<std::uint8_t>(info.expDate));
        out.push_back(static_cast<std::uint8_t>(info.expDate >> 8));
        out.push_back(static_cast<std::uint8_t>(info.expDate >> 16));
        out.push_back(static_cast<std::uint8_t>(info.expDate >> 24));
    }
    if ((info.flags & HasTimeLimit) != 0u) {
        out.push_back(static_cast<std::uint8_t>(Chunk::TimeLimit));
        out.push_back(info.timeLimit);
    }
    out.push_back(static_cast<std::uint8_t>(Chunk::ProductCode));
    out.insert(out.end(), product.productCode.begin(), product.productCode.end());
    if ((info.flags & HasUserData) != 0u) {
        if (info.userData.size() > 255u) return Error::UserDataIsTooLong;
        out.push_back(static_cast<std::uint8_t>(Chunk::UserData));
        out.push_back(static_cast<std::uint8_t>(info.userData.size()));
        out.insert(out.end(), info.userData.begin(), info.userData.end());
    }
    if ((info.flags & HasMaxBuildDate) != 0u) {
        out.push_back(static_cast<std::uint8_t>(Chunk::MaxBuildDate));
        out.push_back(static_cast<std::uint8_t>(info.maxBuildDate));
        out.push_back(static_cast<std::uint8_t>(info.maxBuildDate >> 8));
        out.push_back(static_cast<std::uint8_t>(info.maxBuildDate >> 16));
        out.push_back(static_cast<std::uint8_t>(info.maxBuildDate >> 24));
    }
    const std::vector<std::uint8_t> sum = serialChecksum(out);
    out.push_back(static_cast<std::uint8_t>(Chunk::End));
    out.insert(out.end(), sum.begin(), sum.end());
    return Error::AllRight;
}
Error padPkcs1Like(const std::vector<std::uint8_t>& body, std::size_t nBits,
                   std::uint64_t rngSeed, std::vector<std::uint8_t>& out) {
    out.clear();
    if ((nBits % 16u) != 0u || nBits < kMinBits || nBits > kMaxBits)
        return Error::UnsupportedNumberOfBits;
    const std::size_t k = nBits / 8u;
    if (body.size() + 11u > k) return Error::SerialNumberTooLong;
    std::uint64_t seed = rngSeed;
    if (seed == 0u) {
        std::random_device rd;
        seed = (static_cast<std::uint64_t>(rd()) << 32) ^ rd();
    }
    std::mt19937_64 rng(seed);
    const std::size_t nPad = 11u + static_cast<std::size_t>(rng() % 16u);
    out.push_back(0x00u);
    out.push_back(0x02u);
    for (std::size_t i = 0u; i + 3u < nPad; ++i) {
        std::uint8_t b = 0;
        while (b == 0u) b = static_cast<std::uint8_t>(rng() % 255u);
        out.push_back(b);
    }
    out.push_back(0x00u);
    out.insert(out.end(), body.begin(), body.end());
    while (out.size() < k) out.push_back(static_cast<std::uint8_t>(rng() % 255u));
    out.resize(k);
    return Error::AllRight;
}
Error generateSerial(const ProductInfo& product, const SerialInfo& info,
                     std::string& outSerial, std::uint64_t rngSeed) {
    std::vector<std::uint8_t> body;
    Error e = buildSerialBody(product, info, body);
    if (e != Error::AllRight) return e;
    std::vector<std::uint8_t> plain;
    e = padPkcs1Like(body, product.nBits, rngSeed, plain);
    if (e != Error::AllRight) return e;
    const BigInt m = BigInt::fromBe(plain);
    const BigInt n = BigInt::fromBe(product.modulus);
    const BigInt d = BigInt::fromBe(product.privateExponent);
    if (cmp(n, m) < 0) return Error::SerialNumberTooLong;
    const BigInt s = BigInt::modpow(m, d, n);
    const std::vector<std::uint8_t> sig = s.toBe(true);
    outSerial = base64Encode(sig, true);
    return Error::AllRight;
}
Error validateSerial(const std::string& serial, const VerifyKey& key,
                     const std::vector<std::uint8_t>& expectedProductCode,
                     SerialInfo* parsed) {
    if ((key.nBits % 16u) != 0u || key.nBits < kMinBits || key.nBits > kMaxBits)
        return Error::UnsupportedNumberOfBits;
    if (key.modulus.empty()) return Error::BadModulus;
    if (key.publicExponent.empty()) return Error::BadPublicExponent;
    const std::vector<std::uint8_t> cipher = base64Decode(serial);
    if (cipher.empty()) return Error::MalformedSerial;
    const BigInt c = BigInt::fromBe(cipher);
    const BigInt n = BigInt::fromBe(key.modulus);
    const BigInt e = BigInt::fromBe(key.publicExponent);
    const BigInt m = BigInt::modpow(c, e, n);
    const std::size_t k = key.nBits / 8u;
    const std::vector<std::uint8_t> raw = m.toBe();
    if (raw.size() > k) return Error::MalformedSerial;
    std::vector<std::uint8_t> plain(k, 0u);
    std::copy(raw.begin(), raw.end(),
              plain.end() - static_cast<std::ptrdiff_t>(raw.size()));
    if (plain[0] != 0x00u || plain[1] != 0x02u) return Error::MalformedSerial;
    std::size_t sep = 2u;
    while (sep < k && plain[sep] != 0x00u) ++sep;
    if (sep >= k || (sep - 2u) < 8u) return Error::MalformedSerial;
    const std::uint8_t* body = plain.data() + sep + 1u;
    const std::size_t bodyLen = k - (sep + 1u);
    std::size_t rel = 0;
    const auto read = [&](std::size_t nbytes) -> const std::uint8_t* {
        if (rel + nbytes > bodyLen) return nullptr;
        const std::uint8_t* p = body + rel;
        rel += nbytes;
        return p;
    };
    SerialInfo recovered;
    std::uint32_t presentFlags = 0;
    std::vector<std::uint8_t> gotCode;
    bool hasVersion = false, hasCode = false, hasEnd = false;
    std::vector<std::uint8_t> stored;
    std::size_t endOffset = 0;
    while (rel < bodyLen) {
        const std::uint8_t* tp = read(1u);
        if (tp == nullptr) return Error::MalformedSerial;
        const Chunk tag = static_cast<Chunk>(*tp);
        switch (tag) {
            case Chunk::Version: {
                const std::uint8_t* p = read(1u);
                if (p == nullptr || *p != 0x01u) return Error::MalformedSerial;
                hasVersion = true;
                break;
            }
            case Chunk::UserName:
            case Chunk::Email:
            case Chunk::HardwareId:
            case Chunk::UserData: {
                const std::uint8_t* lp = read(1u);
                if (lp == nullptr) return Error::MalformedSerial;
                const std::size_t len = *lp;
                const std::uint8_t* p = read(len);
                if (p == nullptr) return Error::MalformedSerial;
                const std::string text(reinterpret_cast<const char*>(p), len);
                if (tag == Chunk::UserName) {
                    recovered.userName = text;
                    presentFlags |= HasUserName;
                } else if (tag == Chunk::Email) {
                    recovered.email = text;
                    presentFlags |= HasEmail;
                } else if (tag == Chunk::HardwareId) {
                    if ((len % 4u) != 0u) return Error::MalformedSerial;
                    recovered.hardwareId = base64Encode(
                        std::vector<std::uint8_t>(p, p + len), false);
                    presentFlags |= HasHardwareId;
                } else {
                    recovered.userData.assign(p, p + len);
                    presentFlags |= HasUserData;
                }
                break;
            }
            case Chunk::ExpDate:
            case Chunk::MaxBuildDate: {
                const std::uint8_t* p = read(4u);
                if (p == nullptr) return Error::MalformedSerial;
                const std::uint32_t v =
                    static_cast<std::uint32_t>(p[0]) |
                    (static_cast<std::uint32_t>(p[1]) << 8) |
                    (static_cast<std::uint32_t>(p[2]) << 16) |
                    (static_cast<std::uint32_t>(p[3]) << 24);
                if (tag == Chunk::ExpDate) {
                    recovered.expDate = v;
                    presentFlags |= HasExpDate;
                } else {
                    recovered.maxBuildDate = v;
                    presentFlags |= HasMaxBuildDate;
                }
                break;
            }
            case Chunk::TimeLimit: {
                const std::uint8_t* p = read(1u);
                if (p == nullptr) return Error::MalformedSerial;
                recovered.timeLimit = *p;
                presentFlags |= HasTimeLimit;
                break;
            }
            case Chunk::ProductCode: {
                const std::uint8_t* p = read(kProductCodeSize);
                if (p == nullptr) return Error::MalformedSerial;
                gotCode.assign(p, p + kProductCodeSize);
                hasCode = true;
                break;
            }
            case Chunk::End: {
                endOffset = rel - 1u;
                const std::uint8_t* p = read(4u);
                if (p == nullptr) return Error::MalformedSerial;
                stored.assign(p, p + 4u);
                hasEnd = true;
                rel = bodyLen;
                break;
            }
            default:
                return Error::MalformedSerial;
        }
    }
    if (!hasVersion || !hasCode || !hasEnd) return Error::MalformedSerial;
    if (gotCode != expectedProductCode) return Error::ProductCodeMismatch;
    Sha1 sha;
    sha.update(body, endOffset);
    const auto d = sha.final();
    if (stored[0] != d[3] || stored[1] != d[2] ||
        stored[2] != d[1] || stored[3] != d[0])
        return Error::ChecksumMismatch;
    if (parsed != nullptr) {
        recovered.flags = presentFlags;
        *parsed = recovered;
    }
    return Error::AllRight;
}
std::optional<std::vector<std::uint8_t>> decodeHwid(std::string_view text) {
    std::vector<std::uint8_t> bytes = base64Decode(text);
    if (bytes.size() > 255u) return std::nullopt;
    if ((bytes.size() % 4u) != 0u) return std::nullopt;
    return bytes;
}
std::string encodeHwid(const std::vector<std::uint8_t>& bytes) {
    return base64Encode(bytes, false);
}
bool hwidEquals(std::string_view a, std::string_view b) {
    const auto da = decodeHwid(a);
    const auto db = decodeHwid(b);
    return da && db && *da == *db;
}
LicenseManagerConfig parseLicenseManagerXml(std::string_view xml) {
    LicenseManagerConfig cfg;
    const std::size_t pos = xml.find("<LicenseManager");
    if (pos == std::string_view::npos) return cfg;
    std::size_t tagEnd = xml.find('>', pos);
    if (tagEnd == std::string_view::npos) return cfg;
    forEachAttribute(xml.substr(pos, tagEnd - pos + 1u),
        [&](std::string_view name, const std::string& value) {
            if (name == "ProductCode") cfg.productCode = value;
            else if (name == "LicenseData") cfg.licenseData = value;
            else if (name == "Algorithm") cfg.algorithm = value;
            else if (name == "Bits") cfg.bits = std::atoi(value.c_str());
            else if (name == "PublicExp") cfg.publicExp = value;
            else if (name == "PrivateExp") cfg.privateExp = value;
            else if (name == "Modulus") cfg.modulus = value;
            else if (name == "BlackList") cfg.blackList = value;
        });
    cfg.populated = !(cfg.productCode.empty() && cfg.algorithm.empty() &&
                      cfg.modulus.empty());
    std::size_t search = tagEnd + 1u;
    while (search < xml.size()) {
        const std::size_t lp = xml.find("<License", search);
        if (lp == std::string_view::npos) break;
        const std::size_t after = lp + 8u;
        const char next = (after < xml.size()) ? xml[after] : '\0';
        if (!isBase64Space(next) && next != '/' && next != '>') {
            search = after;
            continue;
        }
        std::size_t le = xml.find('>', lp);
        if (le == std::string_view::npos) break;
        LicenseEntry entry;
        forEachAttribute(xml.substr(lp, le - lp + 1u),
            [&](std::string_view name, const std::string& value) {
                if (name == "Date") entry.date = value;
                else if (name == "CustomerName") entry.customerName = value;
                else if (name == "CustomerEmail") entry.customerEmail = value;
                else if (name == "OrderRef") entry.orderRef = value;
                else if (name == "SerialNumber") entry.serialNumber = value;
                else if (name == "Blocked") entry.blocked = isTrue(value);
            });
        cfg.licenses.push_back(entry);
        search = le + 1u;
    }
    return cfg;
}
LicenseManagerConfig loadLicenseIniFile(const std::string& path) {
    LicenseManagerConfig cfg;
    std::ifstream in(path);
    if (!in) return cfg;
    std::string line;
    while (std::getline(in, line)) {
        const std::string trimmed = trimView(line);
        if (trimmed.empty() || trimmed[0] == ';' || trimmed[0] == '#') continue;
        const std::size_t eq = trimmed.find('=');
        if (eq == std::string::npos) continue;
        const std::string key = trimView(std::string_view(trimmed).substr(0, eq));
        const std::string value = trimView(std::string_view(trimmed).substr(eq + 1u));
        if (key == "ProductCode") cfg.productCode = value;
        else if (key == "LicenseData") cfg.licenseData = value;
        else if (key == "Algorithm") cfg.algorithm = value;
        else if (key == "Bits") cfg.bits = std::atoi(value.c_str());
        else if (key == "PublicExp") cfg.publicExp = value;
        else if (key == "PrivateExp") cfg.privateExp = value;
        else if (key == "Modulus") cfg.modulus = value;
        else if (key == "BlackList") cfg.blackList = value;
    }
    cfg.populated = !(cfg.productCode.empty() && cfg.algorithm.empty() &&
                      cfg.modulus.empty());
    return cfg;
}
LicenseSummary summarizeLicense(const LicenseManagerConfig& config) {
    LicenseSummary s;
    s.productCode = config.productCode;
    s.algorithm = config.algorithm;
    s.bits = config.bits;
    if (!config.productCode.empty()) {
        const auto pc = base64DecodeStrict(config.productCode);
        if (pc) s.productCodeBytes = pc->size();
        if (!pc || s.productCodeBytes != kProductCodeSize)
            s.errors.push_back("InvalidProductCode");
    }
    if (!config.modulus.empty()) {
        const auto mod = base64DecodeStrict(config.modulus);
        if (mod) s.modulusBytes = mod->size();
    }
    if (!config.publicExp.empty()) {
        const auto ex = base64DecodeStrict(config.publicExp);
        if (!ex || ex->empty()) s.errors.push_back("BadPublicExponent");
    }
    if (config.bits != 0 && ((config.bits % 16) != 0 ||
        config.bits < static_cast<int>(kMinBits) ||
        config.bits > static_cast<int>(kMaxBits)))
        s.errors.push_back("UnsupportedNumberOfBits");
    if (!config.algorithm.empty() &&
        (config.productCode.empty() || config.modulus.empty()))
        s.errors.push_back("LicensingParametersNotInitialized");
    s.licenseCount = config.licenses.size();
    for (const LicenseEntry& e : config.licenses) {
        if (e.blocked) ++s.blockedCount;
        std::string text = e.date.empty() ? std::string("<no date>") : e.date;
        text += " | " + (e.customerName.empty() ? std::string("<no customer>")
                                                : e.customerName);
        text += " | blocked=" + std::string(e.blocked ? "true" : "false");
        text += " | serial=" + std::to_string(e.serialNumber.size()) + " chars";
        s.entries.push_back(text);
    }
    return s;
}
const char* activationStatusName(ActivationStatus s) {
    if (s < ActivationStatus::Ok || s > ActivationStatus::NotAvailable)
        return "ACTIVATION_UNKNOWN";
    static const char* const names[] = {
        "ACTIVATION_OK", "ACTIVATION_SMALL_BUFFER", "ACTIVATION_NO_CONNECTION",
        "ACTIVATION_BAD_REPLY", "ACTIVATION_BANNED", "ACTIVATION_CORRUPTED",
        "ACTIVATION_BAD_CODE", "ACTIVATION_ALREADY_USED",
        "ACTIVATION_SERIAL_UNKNOWN", "ACTIVATION_EXPIRED",
        "ACTIVATION_NOT_AVAILABLE"
    };
    return names[static_cast<int>(s)];
}
std::string makeOfflineActivationString(const ActivationRequest& request) {
    const auto hwBytes = decodeHwid(request.hwid);
    if (!hwBytes) return {};
    const std::vector<Field> fields = {
        {static_cast<std::uint8_t>(0x01u), bytesOf(request.code)},
        {static_cast<std::uint8_t>(0x02u), *hwBytes}
    };
    const std::vector<std::uint8_t> raw = frameFields(fields);
    if (raw.empty()) return {};
    return base64Encode(raw, true);
}
std::optional<ActivationRequest> parseOfflineActivationString(std::string_view text) {
    const auto fields = parseFramedFields(text);
    if (!fields || fields->size() != 2u) return std::nullopt;
    if ((*fields)[0].first != 0x01u || (*fields)[1].first != 0x02u)
        return std::nullopt;
    if ((*fields)[0].second.empty() || (*fields)[1].second.empty())
        return std::nullopt;
    ActivationRequest req;
    req.code = stringOf((*fields)[0].second);
    req.hwid = base64Encode((*fields)[1].second, false);
    return req;
}
std::string makeOfflineActivationResponseString(const ActivationResponse& response) {
    std::vector<std::uint8_t> status(4u, 0u);
    for (std::size_t i = 0; i < 4u; ++i)
        status[i] = static_cast<std::uint8_t>(response.status >> (i * 8u));
    const std::vector<Field> fields = {
        {static_cast<std::uint8_t>(0x01u), status},
        {static_cast<std::uint8_t>(0x02u), bytesOf(response.serial)}
    };
    const std::vector<std::uint8_t> raw = frameFields(fields);
    if (raw.empty()) return {};
    return base64Encode(raw, true);
}
std::optional<ActivationResponse> parseOfflineActivationResponseString(std::string_view text) {
    const auto fields = parseFramedFields(text);
    if (!fields || fields->size() != 2u) return std::nullopt;
    if ((*fields)[0].first != 0x01u || (*fields)[1].first != 0x02u)
        return std::nullopt;
    if ((*fields)[0].second.size() != 4u) return std::nullopt;
    ActivationResponse resp;
    resp.status = 0u;
    for (std::size_t i = 0; i < 4u; ++i)
        resp.status |= static_cast<std::uint32_t>((*fields)[0].second[i]) << (i * 8u);
    resp.serial = stringOf((*fields)[1].second);
    return resp;
}
Error ActivationAuthority::issue(const ActivationRequest& request,
                                 ActivationResponse& out,
                                 std::uint64_t rngSeed) const {
    bool allowed = false;
    for (const std::string& code : allowedCodes) {
        if (code == request.code) { allowed = true; break; }
    }
    if (!allowed) return Error::ActivationCodeRejected;
    const auto hwBytes = decodeHwid(request.hwid);
    if (!hwBytes || hwBytes->empty()) return Error::HwidHasBadSize;
    SerialInfo info;
    info.flags = HasHardwareId;
    info.hardwareId = encodeHwid(*hwBytes);
    std::string serial;
    const Error e = generateSerial(product, info, serial, rngSeed);
    if (e != Error::AllRight) return e;
    out.status = static_cast<std::uint32_t>(ActivationStatus::Ok);
    out.serial = serial;
    return Error::AllRight;
}
Error ActivationClient::redeem(const ActivationResponse& response,
                               std::string& outSerial,
                               SerialInfo* parsed) const {
    if (response.status != static_cast<std::uint32_t>(ActivationStatus::Ok))
        return Error::BadActivationResponse;
    SerialInfo recovered;
    const Error e = validateSerial(response.serial, key, expectedProductCode,
                                   &recovered);
    if (e != Error::AllRight) return e;
    if ((recovered.flags & HasHardwareId) == 0u) return Error::HwidMismatch;
    const auto serialHwid = decodeHwid(recovered.hardwareId);
    if (!serialHwid || (currentHwid.empty() ? false : *serialHwid != currentHwid))
        return Error::HwidMismatch;
    if (parsed != nullptr) *parsed = recovered;
    outSerial = response.serial;
    return Error::AllRight;
}
std::vector<std::uint8_t> bytesOf(std::string_view s) {
    return std::vector<std::uint8_t>(s.begin(), s.end());
}
}
