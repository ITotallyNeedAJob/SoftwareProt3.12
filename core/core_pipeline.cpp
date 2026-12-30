#include <string>
#include "core_pipeline.hpp"
#include <cassert>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <functional>
#include <iterator>
#include <cstdarg>
#include <iostream>
#include <random>
#include <sstream>
namespace vmp312 {
static char path_sep() { return '\\'; }
static std::string ExtractFilePath(const std::string &p) {
    size_t s = p.find_last_of("\\/");
    return s == std::string::npos ? std::string() : p.substr(0, s + 1);
}
static std::string ExtractFileName(const std::string &p) {
    size_t s = p.find_last_of("\\/");
    return s == std::string::npos ? p : p.substr(s + 1);
}
static std::string ExtractFileExt(const std::string &p) {
    std::string n = ExtractFileName(p);
    size_t s = n.find_last_of('.');
    return s == std::string::npos ? std::string() : n.substr(s);
}
static std::string ChangeFileExt(const std::string &p, const std::string &ext) {
    std::string e = ExtractFileExt(p);
    if (e.empty()) return p + ext;
    return p.substr(0, p.size() - e.size()) + ext;
}
static std::string CombinePaths(const std::string &a, const std::string &b) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    char c = a.back();
    if (c == '\\' || c == '/') return a + b;
    if (b[0] == '\\' || b[0] == '/') return a + b;
    return a + path_sep() + b;
}
static std::string SubtractPath(const std::string &base, const std::string &p) {
    if (!base.empty() && p.compare(0, base.size(), base) == 0) return p.substr(base.size());
    return p;
}
static bool FileExists(const std::string &p) {
    if (p.empty()) return false;
    std::ifstream f(p, std::ios::binary);
    return f.good();
}
static std::string ExpandEnvironmentVariables(const std::string &p) {
    std::string res;
    for (size_t i = 0; i < p.size(); ++i) {
        if (p[i] == '%') {
            size_t j = p.find('%', i + 1);
            if (j != std::string::npos) {
                const char *v = nullptr;
#if defined(_WIN32)
                v = std::getenv(p.substr(i + 1, j - i - 1).c_str());
#endif
                if (v) { res += v; i = j; continue; }
            }
        }
        res += p[i];
    }
    return res;
}
static uint32_t GetTickCount() {
    return (uint32_t)std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}
static std::string string_format(const char *fmt, ...) {
    char buf[4096];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    return n > 0 ? std::string(buf, (size_t)n) : std::string();
}
uint32_t rotl32(uint32_t v, int n) {
    n &= 31;
    return n ? ((v << n) | (v >> (32 - n))) : v;
}
uint32_t AlignValue(uint32_t v, uint32_t a) { return (v + a - 1) & ~(a - 1); }
static const char b64_alpha[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
size_t Base64EncodeGetRequiredLength(size_t n) { return 4 * ((n + 2) / 3); }
size_t Base64DecodeGetRequiredLength(size_t n) { return 3 * n / 4 + 3; }
void Base64Encode(const void *src, size_t n, char *dst, size_t dst_len) {
    const uint8_t *p = static_cast<const uint8_t *>(src);
    size_t o = 0;
    for (size_t i = 0; i < n && o + 4 <= dst_len; i += 3) {
        uint32_t v = (uint32_t)p[i] << 16;
        if (i + 1 < n) v |= (uint32_t)p[i + 1] << 8;
        if (i + 2 < n) v |= p[i + 2];
        dst[o++] = b64_alpha[(v >> 18) & 63];
        dst[o++] = b64_alpha[(v >> 12) & 63];
        dst[o++] = (i + 1 < n) ? b64_alpha[(v >> 6) & 63] : '=';
        dst[o++] = (i + 2 < n) ? b64_alpha[v & 63] : '=';
    }
    if (o < dst_len) dst[o] = 0;
}
bool Base64Decode(const char *src, size_t n, void *dst, size_t &dst_len) {
    uint8_t *out = static_cast<uint8_t *>(dst);
    size_t o = 0;
    int acc = 0, bits = 0;
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)src[i];
        if (c == '=') break;
        const char *q = std::strchr(b64_alpha, c);
        if (!q) continue;
        acc = (acc << 6) | (int)(q - b64_alpha);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            if (o < dst_len) out[o++] = (uint8_t)(acc >> bits);
        }
    }
    dst_len = o;
    return true;
}
void Base64ToVector(const char *src, size_t n, std::vector<uint8_t> &dst) {
    if (!src || !n) { dst.clear(); return; }
    size_t len = Base64DecodeGetRequiredLength(n);
    dst.assign(len, 0);
    Base64Decode(src, n, &dst[0], len);
    dst.resize(len);
}
std::string VectorToBase64(const std::vector<uint8_t> &src) {
    if (src.empty()) return std::string();
    size_t len = Base64EncodeGetRequiredLength(src.size());
    std::string dst(len, '\0');
    Base64Encode(&src[0], src.size(), &dst[0], len);
    if (!dst.empty() && dst.back() == '\0') dst.resize(len - 1);
    return dst;
}
SHA1::SHA1() : buflen_(0), total_(0) {
    h_[0] = 0x67452301; h_[1] = 0xEFCDAB89; h_[2] = 0x98BADCFE;
    h_[3] = 0x10325476; h_[4] = 0xC3D2E1F0;
}
void SHA1::Block(const uint8_t *p) {
    uint32_t w[80];
    for (int i = 0; i < 16; ++i)
        w[i] = ((uint32_t)p[i*4] << 24) | ((uint32_t)p[i*4+1] << 16) |
               ((uint32_t)p[i*4+2] << 8) | p[i*4+3];
    for (int i = 16; i < 80; ++i)
        w[i] = rotl32(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);
    uint32_t a = h_[0], b = h_[1], c = h_[2], d = h_[3], e = h_[4];
    for (int i = 0; i < 80; ++i) {
        uint32_t f, k;
        if (i < 20) { f = (b & c) | ((~b) & d); k = 0x5A827999; }
        else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1; }
        else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
        else { f = b ^ c ^ d; k = 0xCA62C1D6; }
        uint32_t t = rotl32(a, 5) + f + e + k + w[i];
        e = d; d = c; c = rotl32(b, 30); b = a; a = t;
    }
    h_[0] += a; h_[1] += b; h_[2] += c; h_[3] += d; h_[4] += e;
}
void SHA1::Input(const void *data, size_t len) {
    const uint8_t *p = static_cast<const uint8_t *>(data);
    total_ += len;
    while (len) {
        size_t take = std::min<size_t>(64 - buflen_, len);
        std::memcpy(buf_ + buflen_, p, take);
        buflen_ += take; p += take; len -= take;
        if (buflen_ == 64) { Block(buf_); buflen_ = 0; }
    }
}
const uint8_t *SHA1::Result() {
    size_t bitlen = total_ * 8;
    uint8_t pad = 0x80;
    Input(&pad, 1);
    uint8_t zero = 0;
    while (buflen_ != 56) Input(&zero, 1);
    uint8_t tail[8];
    for (int i = 0; i < 8; ++i) tail[i] = (uint8_t)(bitlen >> (56 - 8 * i));
    Input(tail, 8);
    for (int i = 0; i < 5; ++i) {
        out_[i*4]   = (uint8_t)(h_[i] >> 24);
        out_[i*4+1] = (uint8_t)(h_[i] >> 16);
        out_[i*4+2] = (uint8_t)(h_[i] >> 8);
        out_[i*4+3] = (uint8_t)h_[i];
    }
    return out_;
}
static void bn_norm(std::vector<uint8_t> &v) { while (!v.empty() && v.back() == 0) v.pop_back(); }
static int bn_cmp(const std::vector<uint8_t> &a, const std::vector<uint8_t> &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for (size_t i = a.size(); i-- > 0;) if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    return 0;
}
static std::vector<uint8_t> bn_add(const std::vector<uint8_t> &a, const std::vector<uint8_t> &b) {
    std::vector<uint8_t> r; size_t n = std::max(a.size(), b.size()); r.assign(n + 1, 0);
    int carry = 0;
    for (size_t i = 0; i < n; ++i) {
        int s = carry + (i < a.size() ? a[i] : 0) + (i < b.size() ? b[i] : 0);
        r[i] = (uint8_t)s; carry = s >> 8;
    }
    r[n] = (uint8_t)carry; bn_norm(r); return r;
}
static std::vector<uint8_t> bn_sub(const std::vector<uint8_t> &a, const std::vector<uint8_t> &b) {
    std::vector<uint8_t> r = a; int borrow = 0;
    for (size_t i = 0; i < r.size(); ++i) {
        int s = (int)r[i] - borrow - (i < b.size() ? b[i] : 0);
        if (s < 0) { s += 256; borrow = 1; } else borrow = 0;
        r[i] = (uint8_t)s;
    }
    bn_norm(r); return r;
}
static std::vector<uint8_t> bn_mul(const std::vector<uint8_t> &a, const std::vector<uint8_t> &b) {
    std::vector<uint8_t> r(a.size() + b.size(), 0);
    for (size_t i = 0; i < a.size(); ++i) {
        int carry = 0;
        for (size_t j = 0; j < b.size(); ++j) {
            int cur = r[i+j] + (int)a[i] * b[j] + carry;
            r[i+j] = (uint8_t)cur; carry = cur >> 8;
        }
        size_t k = i + b.size();
        while (carry) { int cur = r[k] + carry; r[k] = (uint8_t)cur; carry = cur >> 8; ++k; }
    }
    bn_norm(r); return r;
}
static std::vector<uint8_t> bn_from32(uint32_t v) {
    std::vector<uint8_t> r;
    while (v) { r.push_back((uint8_t)v); v >>= 8; }
    return r;
}
static void bn_divmod(const std::vector<uint8_t> &a, const std::vector<uint8_t> &b,
                      std::vector<uint8_t> &q, std::vector<uint8_t> &rem) {
    q.assign(a.size(), 0); rem.clear();
    if (b.empty()) return;
    if (b.size() == 1) {
        uint32_t carry = 0;
        for (size_t i = a.size(); i-- > 0;) {
            uint32_t cur = (carry << 8) | a[i];
            q[i] = (uint8_t)(cur / b[0]);
            carry = cur % b[0];
        }
        rem = carry ? bn_from32(carry) : std::vector<uint8_t>();
        bn_norm(q); return;
    }
    for (size_t i = a.size(); i-- > 0;) {
        rem.insert(rem.begin(), a[i]); bn_norm(rem);
        int d = 0;
        if (bn_cmp(rem, b) >= 0) {
            uint32_t rt = (uint32_t)rem.back() << 8 |
                          (rem.size() > 1 ? rem[rem.size() - 2] : 0);
            d = (int)(rt / ((uint32_t)b.back() + 1));
            if (d > 255) d = 255;
            if (d < 1) d = 1;
            std::vector<uint8_t> t = bn_mul(b, bn_from32((uint32_t)d));
            while (d > 0 && bn_cmp(rem, t) < 0) { --d; t = bn_sub(t, b); }
            while (bn_cmp(rem, b) >= 0) {
                std::vector<uint8_t> nx = bn_add(t, b);
                if (bn_cmp(rem, nx) < 0) break;
                t = nx; ++d;
            }
            rem = bn_sub(rem, t);
        }
        q[i] = (uint8_t)d;
    }
    bn_norm(q);
}
static std::vector<uint8_t> bn_shl1(const std::vector<uint8_t> &a) {
    std::vector<uint8_t> r(a.size() + 1, 0); int carry = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        int v = a[i] * 2 + carry; r[i] = (uint8_t)v; carry = v >> 8;
    }
    r[a.size()] = (uint8_t)carry; bn_norm(r); return r;
}
static std::vector<uint8_t> bn_mod_bits(const std::vector<uint8_t> &a,
                                        const std::vector<uint8_t> &m) {
    if (m.empty() || bn_cmp(a, m) < 0) return a;
    std::vector<uint8_t> r;
    size_t abits = 0;
    if (!a.empty()) {
        uint8_t top = a.back();
        while (top) { top >>= 1; ++abits; }
        abits += (a.size() - 1) * 8;
    }
    for (size_t bit = abits; bit-- > 0;) {
        r.insert(r.begin(), 0);
        if ((a[bit >> 3] >> (bit & 7)) & 1) r[0] |= 1;
        bn_norm(r);
        if (bn_cmp(r, m) >= 0) r = bn_sub(r, m);
    }
    return r;
}
static bool bn_probable_prime(const std::vector<uint8_t> &n, std::mt19937 &rng) {
    if (n.size() == 1 && (n[0] == 2 || n[0] == 3)) return true;
    if (n.empty() || !(n[0] & 1)) return false;
    static const uint32_t small[] = {3,5,7,11,13,17,19,23,29,31,37};
    uint32_t vm = 0;
    for (size_t i = 0; i < n.size() && i < 4; ++i) vm |= (uint32_t)n[i] << (8 * i);
    for (uint32_t p : small) if (vm % p == 0) return n.size() == 1 && n[0] == p;
    std::vector<uint8_t> nm1 = bn_sub(n, bn_from32(1));
    std::vector<uint8_t> d = nm1; int s = 0;
    while (!(d[0] & 1)) { d = bn_shl1(d); d[0] >>= 1; ++s; }
    for (int round = 0; round < 4; ++round) {
        std::vector<uint8_t> a = bn_from32(2 + rng() % 250);
        if (a.size() >= n.size()) a = bn_from32(2 + rng() % 7);
        BigNumber base(a.data(), a.size()), exp(d.data(), d.size()), mod(n.data(), n.size());
        BigNumber res = base.modpow(exp, mod);
        std::vector<uint8_t> xv(res.size());
        for (size_t i = 0; i < res.size(); ++i) xv[i] = res.byte(i);
        bool ok = (xv.size() == 1 && xv[0] == 1);
        for (int r = 1; r < s && !ok; ++r) {
            xv = bn_mod_bits(bn_mul(xv, xv), n);
            if (xv.size() == 1 && xv[0] == 1) ok = true;
        }
        if (!ok) return false;
    }
    return true;
}
BigNumber::BigNumber() {}
BigNumber::BigNumber(const uint8_t *data, size_t len, bool invert) {
    v_.assign(data, data + len);
    if (invert) std::reverse(v_.begin(), v_.end());
    bn_norm(v_);
}
bool BigNumber::operator<(const BigNumber &o) const { return bn_cmp(v_, o.v_) < 0; }
static std::vector<uint32_t> to_limbs(const std::vector<uint8_t> &b) {
    std::vector<uint32_t> r((b.size() + 3) / 4, 0);
    for (size_t i = 0; i < b.size(); ++i) r[i >> 2] |= (uint32_t)b[i] << ((i & 3) * 8);
    return r;
}
static std::vector<uint8_t> from_limbs(const std::vector<uint32_t> &v) {
    std::vector<uint8_t> r(v.size() * 4, 0);
    for (size_t i = 0; i < v.size(); ++i)
        for (int j = 0; j < 4; ++j) r[i * 4 + j] = (uint8_t)(v[i] >> (8 * j));
    bn_norm(r); return r;
}
static int limb_cmp(const std::vector<uint32_t> &a, const std::vector<uint32_t> &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for (size_t i = a.size(); i-- > 0;) if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    return 0;
}
static void limb_sub(std::vector<uint32_t> &a, const std::vector<uint32_t> &b) {
    uint64_t borrow = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        uint64_t sub = borrow + (i < b.size() ? b[i] : 0);
        uint64_t cur = (uint64_t)a[i] - sub;
        a[i] = (uint32_t)cur;
        borrow = (cur >> 63) ? 1 : 0;
    }
}
static uint32_t mont_ninv(uint32_t n0) {
    uint32_t inv = 1;
    for (int i = 0; i < 5; ++i) inv *= 2u - n0 * inv;
    return 0u - inv;
}
static std::vector<uint32_t> mont_mul(const std::vector<uint32_t> &a,
        const std::vector<uint32_t> &b, const std::vector<uint32_t> &n, uint32_t ninv) {
    size_t k = n.size();
    std::vector<uint32_t> t(2 * k + 2, 0);
    for (size_t i = 0; i < k; ++i) {
        uint64_t carry = 0;
        for (size_t j = 0; j < k; ++j) {
            uint64_t cur = (uint64_t)t[i + j] + (uint64_t)a[i] * b[j] + carry;
            t[i + j] = (uint32_t)cur; carry = cur >> 32;
        }
        size_t p = i + k;
        while (carry) { uint64_t cur = (uint64_t)t[p] + carry; t[p] = (uint32_t)cur; carry = cur >> 32; ++p; }
        uint32_t m = (uint32_t)(t[i] * ninv);
        carry = 0;
        for (size_t j = 0; j < k; ++j) {
            uint64_t cur = (uint64_t)t[i + j] + (uint64_t)m * n[j] + carry;
            t[i + j] = (uint32_t)cur; carry = cur >> 32;
        }
        size_t q = i + k;
        while (carry) { uint64_t cur = (uint64_t)t[q] + carry; t[q] = (uint32_t)cur; carry = cur >> 32; ++q; }
    }
    std::vector<uint32_t> res(t.begin() + k, t.begin() + 2 * k + 1);
    std::vector<uint32_t> nn = n; nn.push_back(0);
    for (int guard = 0; guard < 4 && limb_cmp(res, nn) >= 0; ++guard) limb_sub(res, nn);
    res.resize(k);
    return res;
}
BigNumber BigNumber::modpow(const BigNumber &e, const BigNumber &m) const {
    std::vector<uint8_t> mod = m.v_;
    if (mod.empty() || !(mod[0] & 1)) return BigNumber();
    size_t k = (mod.size() + 3) / 4;
    std::vector<uint32_t> n = to_limbs(mod);
    uint32_t ninv = mont_ninv(n[0]);
    std::vector<uint32_t> R(k, 0); R[0] = 1;
    for (size_t bit = 0; bit < k * 32; ++bit) {
        uint64_t carry = 0;
        for (size_t i = 0; i < k; ++i) {
            uint64_t cur = ((uint64_t)R[i] << 1) | carry;
            R[i] = (uint32_t)cur; carry = cur >> 32;
        }
        if (carry || limb_cmp(R, n) >= 0) limb_sub(R, n);
    }
    std::vector<uint32_t> R2(k, 0); R2[0] = 1;
    for (size_t bit = 0; bit < 2 * k * 32; ++bit) {
        uint64_t carry = 0;
        for (size_t i = 0; i < k; ++i) {
            uint64_t cur = ((uint64_t)R2[i] << 1) | carry;
            R2[i] = (uint32_t)cur; carry = cur >> 32;
        }
        if (carry || limb_cmp(R2, n) >= 0) limb_sub(R2, n);
    }
    std::vector<uint32_t> a = to_limbs(v_), one(k, 0); one[0] = 1;
    a.resize(k, 0);
    if (limb_cmp(a, n) >= 0) {
        std::vector<uint8_t> red = bn_mod_bits(v_, mod);
        a = to_limbs(red); a.resize(k, 0);
    }
    a = mont_mul(a, R2, n, ninv);
    std::vector<uint32_t> res = R;
    std::vector<uint8_t> exp = e.v_;
    while (!exp.empty()) {
        if (exp[0] & 1) res = mont_mul(res, a, n, ninv);
        for (size_t i = 0; i + 1 < exp.size(); ++i)
            exp[i] = (uint8_t)((exp[i] >> 1) | (exp[i + 1] << 7));
        exp.back() >>= 1; bn_norm(exp);
        if (!exp.empty()) a = mont_mul(a, a, n, ninv);
    }
    res = mont_mul(res, one, n, ninv);
    std::vector<uint8_t> out = from_limbs(res);
    return BigNumber(out.data(), out.size());
}
static std::string xml_escape(const std::string &s) {
    std::string r;
    for (char c : s) {
        if (c == '&') r += "&amp;";
        else if (c == '<') r += "&lt;";
        else if (c == '>') r += "&gt;";
        else if (c == '"') r += "&quot;";
        else r += c;
    }
    return r;
}
static std::string xml_unescape(const std::string &s) {
    std::string r;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '&') {
            size_t e = s.find(';', i);
            if (e != std::string::npos) {
                std::string ent = s.substr(i + 1, e - i - 1);
                if (ent == "amp") r += '&';
                else if (ent == "lt") r += '<';
                else if (ent == "gt") r += '>';
                else if (ent == "quot") r += '"';
                else r += s.substr(i, e - i + 1);
                i = e; continue;
            }
        }
        r += s[i];
    }
    return r;
}
static void skip_ws(const std::string &s, size_t &i) { while (i < s.size() && std::isspace((unsigned char)s[i])) ++i; }
static std::string parse_name(const std::string &s, size_t &i) {
    size_t st = i;
    while (i < s.size() && !std::isspace((unsigned char)s[i]) && s[i] != '>' && s[i] != '=' && s[i] != '/') ++i;
    return s.substr(st, i - st);
}
static std::string parse_quoted(const std::string &s, size_t &i) {
    skip_ws(s, i);
    char q = i < s.size() ? s[i] : 0;
    if (q != '"' && q != '\'') return parse_name(s, i);
    ++i; size_t st = i;
    while (i < s.size() && s[i] != q) ++i;
    std::string v = s.substr(st, i - st);
    if (i < s.size()) ++i;
    return v;
}
static TiXmlElement *parse_element(const std::string &s, size_t &i) {
    skip_ws(s, i);
    if (i >= s.size() || s[i] != '<') return nullptr;
    ++i;
    if (i < s.size() && (s[i] == '?' || s[i] == '!')) {
        while (i < s.size() && s[i] != '>') ++i;
        if (i < s.size()) ++i;
        return parse_element(s, i);
    }
    bool closing = false;
    if (i < s.size() && s[i] == '/') { closing = true; ++i; }
    std::string name = parse_name(s, i);
    if (closing) { while (i < s.size() && s[i] != '>') ++i; if (i < s.size()) ++i; return nullptr; }
    TiXmlElement *e = new TiXmlElement(name);
    while (i < s.size()) {
        skip_ws(s, i);
        if (i >= s.size()) break;
        if (s[i] == '>') { ++i; break; }
        if (s[i] == '/') { ++i; while (i < s.size() && s[i] != '>') ++i; if (i < s.size()) ++i; return e; }
        std::string k = parse_name(s, i);
        skip_ws(s, i);
        if (i < s.size() && s[i] == '=') { ++i; e->attrs_[k] = xml_unescape(parse_quoted(s, i)); }
    }
    while (i < s.size()) {
        if (s[i] == '<') {
            if (i + 1 < s.size() && s[i+1] == '/') {
                i += 2; std::string cn = parse_name(s, i);
                while (i < s.size() && s[i] != '>') ++i;
                if (i < s.size()) ++i;
                (void)cn; break;
            }
            TiXmlElement *ch = parse_element(s, i);
            if (ch) e->LinkEndChild(ch); else break;
        } else {
            size_t st = i;
            while (i < s.size() && s[i] != '<') ++i;
            std::string txt = s.substr(st, i - st);
            if (!txt.empty()) e->SetText(xml_unescape(txt));
        }
    }
    return e;
}
static void write_element(const TiXmlElement *e, std::ostream &os, int depth) {
    std::string pad((size_t)depth * 2, ' ');
    os << pad << '<' << e->Value();
    for (auto &kv : e->attrs_) os << ' ' << kv.first << "=\"" << xml_escape(kv.second) << '"';
    if (e->children.empty() && e->GetText() == nullptr) { os << "/>\n"; return; }
    os << ">\n";
    if (e->GetText()) os << pad << "  " << (e->cdata() ? "<![CDATA[" : "")
                      << e->GetText() << (e->cdata() ? "]]>" : "") << "\n";
    for (auto *c : e->children) write_element(c, os, depth + 1);
    os << pad << "</" << e->Value() << ">\n";
}
bool TiXmlDocument::LoadFile(const char *path) {
    std::ifstream f(path, std::ios::binary);
    if (!f.good()) return false;
    std::string s((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    size_t i = 0;
    while (i < s.size()) {
        TiXmlElement *e = parse_element(s, i);
        if (e) children.push_back(e); else if (i < s.size()) ++i;
    }
    return true;
}
bool TiXmlDocument::SaveFile(const char *path) const {
    std::ofstream f(path, std::ios::binary);
    if (!f.good()) return false;
    f << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    for (auto *c : children) write_element(c, f, 0);
    return true;
}
TiXmlElement *TiXmlDocument::FirstChildElement(const std::string &name) const {
    for (auto *c : children) if (c->Value() == name) return c;
    return nullptr;
}
void TiXmlDocument::LinkEndChild(TiXmlElement *c) { children.push_back(c); }
void TiXmlElement::Clear() {
    for (auto *c : children) { c->Clear(); delete c; }
    children.clear(); attrs_.clear(); text_.clear();
}
TiXmlElement *TiXmlElement::FirstChildElement(const std::string &name) const {
    for (auto *c : children) if (c->Value() == name) return c;
    return nullptr;
}
TiXmlElement *TiXmlElement::NextSiblingElement(const std::string &name) const {
    if (!parent_) return nullptr;
    bool after = false;
    for (auto *c : parent_->children) {
        if (c == this) { after = true; continue; }
        if (after && c->Value() == name) return c;
    }
    return nullptr;
}
void TiXmlElement::QueryStringAttribute(const std::string &k, std::string *out) const {
    auto it = attrs_.find(k);
    if (it != attrs_.end()) *out = it->second;
}
void TiXmlElement::QueryUnsignedAttribute(const std::string &k, unsigned int *out) const {
    auto it = attrs_.find(k);
    if (it != attrs_.end()) *out = (unsigned int)strtoul(it->second.c_str(), nullptr, 0);
}
void TiXmlElement::QueryBoolAttribute(const std::string &k, bool *out) const {
    auto it = attrs_.find(k);
    if (it != attrs_.end()) *out = (it->second == "true" || it->second == "1");
}
IniFile::IniFile(const std::string &file_name) : file_name_(file_name) {
    std::ifstream f(file_name.c_str());
    if (!f.good()) return;
    std::string section, line;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::string t = line;
        size_t i = 0; skip_ws(t, i);
        if (i >= t.size() || t[i] == ';' || t[i] == '#') continue;
        if (t[i] == '[') {
            size_t e = t.find(']', i);
            if (e != std::string::npos) section = t.substr(i + 1, e - i - 1);
            continue;
        }
        size_t eq = t.find('=');
        if (eq == std::string::npos) continue;
        std::string k = t.substr(i, eq - i);
        while (!k.empty() && std::isspace((unsigned char)k.back())) k.pop_back();
        data_[section][k] = t.substr(eq + 1);
    }
}
std::vector<std::string> IniFile::ReadSection(const std::string &section, const std::string &prefix) const {
    std::vector<std::string> r;
    auto s = data_.find(section);
    if (s == data_.end()) return r;
    for (auto &kv : s->second) {
        if (prefix.empty() || kv.first.compare(0, prefix.size(), prefix) == 0) r.push_back(kv.first);
    }
    return r;
}
std::string IniFile::ReadString(const std::string &s, const std::string &k, const std::string &def) const {
    auto i = data_.find(s); if (i == data_.end()) return def;
    auto j = i->second.find(k); return j == i->second.end() ? def : j->second;
}
int IniFile::ReadInt(const std::string &s, const std::string &k, int def) const {
    std::string v = ReadString(s, k);
    return v.empty() ? def : (int)strtol(v.c_str(), nullptr, 0);
}
uint64_t IniFile::ReadInt64(const std::string &s, const std::string &k, uint64_t def) const {
    std::string v = ReadString(s, k);
    return v.empty() ? def : (uint64_t)strtoull(v.c_str(), nullptr, 0);
}
bool IniFile::ReadBool(const std::string &s, const std::string &k, bool def) const {
    std::string v = ReadString(s, k);
    if (v.empty()) return def;
    return v == "1" || v == "true" || v == "True";
}
TiXmlElement *SettingsFile::watermark_node(size_t id, bool create) {
    TiXmlElement *w = watermarks_node();
    if (!w) return nullptr;
    for (auto *c : w->children) {
        unsigned int cid = static_cast<unsigned int>(NOT_ID);
        c->QueryUnsignedAttribute("Id", &cid);
        if ((size_t)cid == id) return c;
    }
    if (!create) return nullptr;
    TiXmlElement *n = new TiXmlElement("Watermark");
    n->SetAttribute("Id", (int)id);
    w->children.push_back(n);
    return n;
}
size_t SettingsFile::inc_watermark_id() {
    TiXmlElement *w = watermarks_node();
    if (!w) return 0;
    unsigned int id = 0;
    w->QueryUnsignedAttribute("Id", &id);
    return id;
}
Watermark::Watermark(WatermarkManager *owner)
    : owner_(owner), id_(NOT_ID), use_count_(0), enabled_(false) {}
Watermark::Watermark(WatermarkManager *owner, const std::string &name, const std::string &value,
                     size_t use_count, bool enabled)
    : owner_(owner), id_(NOT_ID), use_count_(use_count), name_(name), value_(value), enabled_(enabled) {
    Compile();
}
Watermark::~Watermark() { if (owner_) owner_->RemoveObject(this); }
void Watermark::Notify(MessageType t, IObject *s, const std::string &m) const {
    if (owner_) owner_->Notify(t, s, m);
}
void Watermark::set_name(const std::string &name) {
    if (name_ != name) { name_ = name; Notify(mtChanged, this); }
}
void Watermark::set_value(const std::string &value) {
    if (value_ != value) { value_ = value; Compile(); Notify(mtChanged, this); }
}
void Watermark::set_enabled(bool value) {
    if (enabled_ != value) { enabled_ = value; Notify(mtChanged, this); }
}
void Watermark::inc_use_count() { use_count_++; Notify(mtChanged, this); }
void Watermark::Compile() {
    dump_.clear(); mask_.clear();
    if (value_.empty()) return;
    for (size_t i = 0; i < value_.size(); ++i) {
        size_t p = i / 2;
        if (p >= dump_.size()) { dump_.push_back(0); mask_.push_back(0); }
        uint8_t m = 0xff, b = 0;
        char c = value_[i];
        if (c >= '0' && c <= '9') b = (uint8_t)(c - '0');
        else if (c >= 'A' && c <= 'F') b = (uint8_t)(c - 'A' + 0x0a);
        else if (c >= 'a' && c <= 'f') b = (uint8_t)(c - 'a' + 0x0a);
        else { m = 0; b = (uint8_t)rand(); }
        if ((i & 1) == 0) {
            dump_[p] = (uint8_t)((dump_[p] & 0x0f) | (b << 4));
            mask_[p] = (uint8_t)((mask_[p] & 0x0f) | (m << 4));
        } else {
            dump_[p] = (uint8_t)((dump_[p] & 0xf0) | (b & 0x0f));
            mask_[p] = (uint8_t)((mask_[p] & 0xf0) | (m & 0x0f));
        }
    }
}
bool Watermark::SearchByte(uint8_t value) {
    if (dump_.empty()) return false;
    bool res = false;
    for (int i = (int)pos_.size() - 1; i >= -1; --i) {
        size_t p = (i == -1) ? 0 : pos_[(size_t)i];
        if ((dump_[p] & mask_[p]) == (value & mask_[p])) {
            ++p;
            if (p == dump_.size()) {
                res = true;
                if (i > -1) pos_.erase(pos_.begin() + i);
            } else if (i == -1) pos_.push_back(p);
            else pos_[(size_t)i] = p;
        } else if (i > -1) pos_.erase(pos_.begin() + i);
    }
    return res;
}
bool Watermark::SymbolsMatch(char v1, char v2) {
    if (v1 == '?' || v2 == '?') return true;
    if (v1 >= 'a') v1 = (char)(v1 - 'a' + 'A');
    if (v2 >= 'a') v2 = (char)(v2 - 'a' + 'A');
    return v1 == v2;
}
bool Watermark::AreSimilar(const std::string &v1, const std::string &v2) {
    int a = 0, amax = (int)v2.length() - (int)v1.length();
    int b = 0, bmax = (int)v1.length() - (int)v2.length();
    while (a <= amax) {
        size_t p = 0;
        for (; p < v1.length(); ++p) if (!SymbolsMatch(v1[p], v2[(size_t)a + p])) break;
        if (p == v1.length()) return true;
        ++a;
    }
    if (amax == bmax) return false;
    while (b <= bmax) {
        size_t p = 0;
        for (; p < v2.length(); ++p) if (!SymbolsMatch(v2[p], v1[(size_t)b + p])) break;
        if (p == v2.length()) return true;
        ++b;
    }
    return false;
}
void Watermark::ReadFromIni(IniFile &file, size_t id) {
    id_ = id;
    name_ = file.ReadString("Watermarks", string_format("Name%d", (int)id));
    value_ = file.ReadString("Watermarks", string_format("Value%d", (int)id));
    use_count_ = (size_t)file.ReadInt("Watermarks", string_format("UseCount%d", (int)id));
    enabled_ = file.ReadBool("Watermarks", string_format("Enabled%d", (int)id), true);
    Compile();
}
void Watermark::ReadFromNode(TiXmlElement *node) {
    unsigned int u = 0;
    node->QueryUnsignedAttribute("Id", &u); id_ = u;
    node->QueryStringAttribute("Name", &name_);
    u = 0; node->QueryUnsignedAttribute("UseCount", &u); use_count_ = u;
    enabled_ = true; node->QueryBoolAttribute("Enabled", &enabled_);
    if (node->GetText()) value_ = node->GetText();
    Compile();
}
void Watermark::SaveToNode(TiXmlElement *node) {
    if (!node) return;
    node->Clear();
    node->SetAttribute("Id", (int)id_);
    node->SetAttribute("Name", name_);
    node->SetAttribute("UseCount", (int)use_count_);
    if (enabled_) node->RemoveAttribute("Enabled");
    else node->SetAttribute("Enabled", false);
    node->SetText(value_);
}
void Watermark::SaveToFile(SettingsFile &file) {
    if (id_ == NOT_ID) id_ = file.inc_watermark_id();
    if (TiXmlElement *node = file.watermark_node(id_, true)) { SaveToNode(node); file.Save(); }
}
void Watermark::DeleteFromFile(SettingsFile &file) {
    TiXmlElement *node = file.watermark_node(id_);
    if (node) { file.watermarks_node()->children.erase(
        std::remove(file.watermarks_node()->children.begin(), file.watermarks_node()->children.end(), node),
        file.watermarks_node()->children.end()); delete node; file.Save(); }
}
WatermarkManager::WatermarkManager(Core *owner) : owner_(owner) {}
Watermark *WatermarkManager::Add(const std::string name, const std::string value,
                                 size_t use_count, bool enabled) {
    Watermark *w = new Watermark(this, name, value, use_count, enabled);
    AddObject(w); Notify(mtAdded, w); return w;
}
Watermark *WatermarkManager::GetWatermarkByName(const std::string &name) {
    for (size_t i = 0; i < count(); ++i) if (item(i)->name() == name) return item(i);
    return nullptr;
}
void WatermarkManager::InitSearch() const { for (size_t i = 0; i < count(); ++i) item(i)->InitSearch(); }
void WatermarkManager::Notify(MessageType t, IObject *s, const std::string &m) const {
    if (owner_) owner_->Notify(t, s, m);
}
void WatermarkManager::RemoveObject(Watermark *w) { Notify(mtDeleted, w); ObjectList<Watermark>::RemoveObject(w); }
void WatermarkManager::ReadFromIni(const std::string &file_name) {
    IniFile file(file_name);
    std::vector<std::string> keys = file.ReadSection("Watermarks", "Name");
    for (auto &k : keys) {
        size_t id = (size_t)strtol(k.c_str() + 4, nullptr, 10);
        if (id == NOT_ID) continue;
        Watermark *w = new Watermark(this);
        w->ReadFromIni(file, id);
        AddObject(w);
    }
}
void WatermarkManager::ReadFromFile(SettingsFile &file) {
    TiXmlElement *wn = file.watermarks_node();
    if (!wn) return;
    for (auto *node : wn->children) {
        if (node->Value() != "Watermark") continue;
        Watermark *w = new Watermark(this);
        w->ReadFromNode(node); AddObject(w);
    }
}
void WatermarkManager::SaveToFile(SettingsFile &file) {
    TiXmlElement *wn = file.watermarks_node();
    if (!wn) return;
    wn->Clear();
    size_t id = 0;
    for (size_t i = 0; i < count(); ++i) {
        TiXmlElement *node = new TiXmlElement("Watermark");
        wn->children.push_back(node);
        item(i)->SaveToNode(node);
        if (id < item(i)->id()) id = item(i)->id();
    }
    wn->SetAttribute("Id", (int)(id + 1));
}
Watermark *WatermarkManager::GetWatermarkByValue(const std::string &value) const {
    for (size_t i = 0; i < count(); ++i) if (item(i)->value() == value) return item(i);
    return nullptr;
}
bool WatermarkManager::IsUniqueWatermark(const std::string &value) const {
    for (size_t i = 0; i < count(); ++i)
        if (Watermark::AreSimilar(item(i)->value(), value)) return false;
    return true;
}
std::string WatermarkManager::CreateValue() const {
    std::string res;
    res.reserve(2 * (20 + 0xFF));
    do {
        res.clear();
        size_t c = 20 + (size_t)(rand() % 0x100);
        for (size_t i = 0; i < 2 * c; ++i) {
            if (rand() & 1) res += '?';
            else res += string_format("%x", rand() % 0x10);
        }
    } while (!IsUniqueWatermark(res));
    return res;
}
RSA::RSA() : private_exp_(new BigNumber()), public_exp_(new BigNumber()), modulus_(new BigNumber()) {}
RSA::RSA(const std::vector<uint8_t> &pub, const std::vector<uint8_t> &priv,
         const std::vector<uint8_t> &mod)
    : private_exp_(new BigNumber(priv.data(), priv.size(), true)),
      public_exp_(new BigNumber(pub.data(), pub.size(), true)),
      modulus_(new BigNumber(mod.data(), mod.size(), true)) {}
RSA::~RSA() { delete private_exp_; delete public_exp_; delete modulus_; }
bool RSA::Encrypt(Data &data) {
    if (private_exp_->size() == 0 || modulus_->size() == 0) return false;
    BigNumber x(data.data(), data.size(), true);
    if (*modulus_ < x) return false;
    BigNumber y = x.modpow(*private_exp_, *modulus_);
    size_t len = modulus_->size();
    data.assign(len, 0);
    for (size_t i = 0; i < y.size() && i < len; ++i) data[len - 1 - i] = y.byte(i);
    return true;
}
bool RSA::Decrypt(Data &data) {
    if (public_exp_->size() == 0 || modulus_->size() == 0) return false;
    BigNumber x(data.data(), data.size(), true);
    if (*modulus_ < x) return false;
    BigNumber y = x.modpow(*public_exp_, *modulus_);
    size_t len = modulus_->size();
    data.assign(len, 0);
    for (size_t i = 0; i < y.size() && i < len; ++i) data[len - 1 - i] = y.byte(i);
    return true;
}
static std::vector<uint8_t> bignum_to_vector(const BigNumber &v) {
    std::vector<uint8_t> r(v.size());
    for (size_t i = 0; i < r.size(); ++i) r[i] = v.byte(r.size() - 1 - i);
    return r;
}
std::vector<uint8_t> RSA::public_exp() const { return bignum_to_vector(*public_exp_); }
std::vector<uint8_t> RSA::private_exp() const { return bignum_to_vector(*private_exp_); }
std::vector<uint8_t> RSA::modulus() const { return bignum_to_vector(*modulus_); }
bool RSA::CreateKeyPair(size_t key_length) {
    if (key_length < 128 || key_length % 8) return false;
    std::mt19937 rng((uint32_t)GetTickCount() ^ (uint32_t)(uintptr_t)this);
    size_t half = key_length / 2;
    std::vector<uint8_t> p, q;
    for (int attempt = 0; attempt < 2000 && (p.empty() || q.empty()); ++attempt) {
        std::vector<uint8_t> cand(half, 0);
        for (size_t i = 0; i < half; ++i) cand[i] = (uint8_t)rng();
        cand[0] |= 1; cand[half - 1] |= 0x80;
        if (bn_probable_prime(cand, rng)) { if (p.empty()) p = cand; else if (bn_cmp(cand, p) != 0) q = cand; }
    }
    if (p.empty() || q.empty()) return false;
    std::vector<uint8_t> n = bn_mul(p, q);
    std::vector<uint8_t> p1 = bn_sub(p, bn_from32(1)), q1 = bn_sub(q, bn_from32(1));
    std::vector<uint8_t> phi = bn_mul(p1, q1);
    std::vector<uint8_t> e = bn_from32(65537);
    std::vector<uint8_t> rem_phi, qq_unused;
    bn_divmod(phi, e, qq_unused, rem_phi);
    uint64_t a = 0;
    for (size_t i = 0; i < rem_phi.size() && i < 4; ++i) a |= (uint64_t)rem_phi[i] << (8 * i);
    int64_t old_r = (int64_t)a, r = 65537, old_s = 1, s = 0;
    while (r != 0) { int64_t qq = old_r / r; int64_t t = old_r - qq * r; old_r = r; r = t;
                     t = old_s - qq * s; old_s = s; s = t; }
    if (old_r != 1) return false;
    uint64_t inv = (uint64_t)(old_s % 65537);
    uint64_t k = inv ? (65537 - inv) % 65537 : 1;
    if (k == 0) k = 1;
    std::vector<uint8_t> t = bn_add(bn_mul(phi, bn_from32((uint32_t)k)), bn_from32(1)), rem2, d;
    bn_divmod(t, e, d, rem2);
    if (d.empty() || !rem2.empty()) return false;
    delete private_exp_; delete public_exp_; delete modulus_;
    private_exp_ = new BigNumber(d.data(), d.size(), true);
    public_exp_ = new BigNumber(e.data(), e.size(), true);
    modulus_ = new BigNumber(n.data(), n.size(), true);
    return true;
}
static const int FIELD_BUILD_DATE = 0, FIELD_PUBLIC_EXP_OFFSET = 1, FIELD_PUBLIC_EXP_SIZE = 2,
                 FIELD_MODULUS_OFFSET = 3, FIELD_MODULUS_SIZE = 4, FIELD_BLACKLIST_OFFSET = 5,
                 FIELD_BLACKLIST_SIZE = 6, FIELD_ACTIVATION_URL_OFFSET = 7,
                 FIELD_ACTIVATION_URL_SIZE = 8, FIELD_CRC_OFFSET = 9, FIELD_COUNT = 10;
License::License(LicensingManager *owner, LicenseDate date, const std::string &cn, const std::string &ce,
                 const std::string &or_, const std::string &co, const std::string &sn, bool blocked)
    : owner_(owner), date_(date), customer_name_(cn), customer_email_(ce), order_ref_(or_),
      comments_(co), serial_number_(sn), blocked_(blocked), info_(nullptr) {}
License::~License() { delete info_; if (owner_) owner_->RemoveObject(this); }
void License::GetHash(uint8_t hash[20]) {
    std::vector<uint8_t> bin;
    Base64ToVector(serial_number_.c_str(), serial_number_.size(), bin);
    SHA1 sha; sha.Input(bin.data(), bin.size());
    std::memcpy(hash, sha.Result(), 20);
}
void License::set_customer_name(const std::string &v) { if (customer_name_ != v) { customer_name_ = v; Notify(mtChanged, this); } }
void License::set_customer_email(const std::string &v) { if (customer_email_ != v) { customer_email_ = v; Notify(mtChanged, this); } }
void License::set_order_ref(const std::string &v) { if (order_ref_ != v) { order_ref_ = v; Notify(mtChanged, this); } }
void License::set_date(LicenseDate v) { if (date_.value() != v.value()) { date_ = v; Notify(mtChanged, this); } }
void License::set_comments(const std::string &v) { if (comments_ != v) { comments_ = v; Notify(mtChanged, this); } }
void License::set_blocked(bool v) { if (blocked_ != v) { blocked_ = v; Notify(mtChanged, this); } }
void License::Notify(MessageType t, IObject *s, const std::string &m) const { if (owner_) owner_->Notify(t, s, m); }
LicenseInfo *License::info() {
    if (!info_ && owner_) {
        LicenseInfo *tmp = new LicenseInfo();
        if (owner_->DecryptSerialNumber(serial_number_, *tmp)) info_ = tmp; else delete tmp;
    }
    return info_;
}
LicensingManager::LicensingManager(Core *owner)
    : owner_(owner), algorithm_(alNone), bits_(0), build_date_(0) {}
void LicensingManager::clear() {
    ObjectList<License>::clear();
    file_name_.clear(); algorithm_ = alNone; bits_ = 0;
    product_code_.clear(); public_exp_.clear(); private_exp_.clear(); modulus_.clear();
    activation_server_.clear();
}
void LicensingManager::changed() { if (owner_) owner_->Notify(mtChanged, this); }
bool LicensingManager::set_rsa_parameters(const std::vector<uint8_t> &pub,
        const std::vector<uint8_t> &priv, const std::vector<uint8_t> &mod,
        uint16_t b, const std::vector<uint8_t> &pc) {
    if (pub.empty() || priv.empty() || mod.empty() || b < 8) return false;
    clear(); algorithm_ = alRSA; bits_ = b;
    public_exp_ = pub; private_exp_ = priv; modulus_ = mod; product_code_ = pc;
    return true;
}
bool LicensingManager::Init(size_t key_len) {
    RSA rsa;
    if (!rsa.CreateKeyPair(key_len)) return false;
    std::string fn = file_name_;
    clear(); file_name_ = fn; algorithm_ = alRSA; bits_ = (uint16_t)key_len;
    public_exp_ = rsa.public_exp(); private_exp_ = rsa.private_exp(); modulus_ = rsa.modulus();
    srand(GetTickCount());
    for (int i = 0; i < 8; ++i) product_code_.push_back((uint8_t)rand());
    changed();
    return true;
}
bool LicensingManager::GetLicenseData(Data &data) const {
    if (algorithm_ == alNone) return false;
    std::vector<std::vector<uint8_t> > black_list;
    for (size_t i = 0; i < count(); ++i) {
        License *lic = item(i);
        if (!lic->blocked()) continue;
        uint8_t h[20]; lic->GetHash(h);
        black_list.push_back(std::vector<uint8_t>(h, h + 20));
    }
    std::sort(black_list.begin(), black_list.end());
    uint32_t bd = build_date_;
    if (!bd) {
        bd = (2026u << 16) | (11u << 8) | 23u;
    }
    for (int i = 0; i < FIELD_COUNT; ++i) data.PushDWord(0);
    data.WriteDWord(FIELD_BUILD_DATE * 4, bd);
    data.WriteDWord(FIELD_PUBLIC_EXP_OFFSET * 4, (uint32_t)data.size());
    data.WriteDWord(FIELD_PUBLIC_EXP_SIZE * 4, (uint32_t)public_exp_.size());
    data.PushBuff(public_exp_.data(), public_exp_.size());
    data.WriteDWord(FIELD_MODULUS_OFFSET * 4, (uint32_t)data.size());
    data.WriteDWord(FIELD_MODULUS_SIZE * 4, (uint32_t)modulus_.size());
    data.PushBuff(modulus_.data(), modulus_.size());
    data.WriteDWord(FIELD_BLACKLIST_OFFSET * 4, (uint32_t)data.size());
    data.WriteDWord(FIELD_BLACKLIST_SIZE * 4, (uint32_t)(black_list.size() * 20));
    for (auto &b : black_list) data.PushBuff(b.data(), b.size());
    data.WriteDWord(FIELD_ACTIVATION_URL_OFFSET * 4, (uint32_t)data.size());
    data.WriteDWord(FIELD_ACTIVATION_URL_SIZE * 4, (uint32_t)activation_server_.size());
    if (!activation_server_.empty()) data.PushBuff(activation_server_.data(), activation_server_.size());
    data.resize(AlignValue((uint32_t)data.size(), 8));
    size_t crc_pos = data.size();
    data.WriteDWord(FIELD_CRC_OFFSET * 4, (uint32_t)crc_pos);
    SHA1 sha1; sha1.Input(data.data(), crc_pos);
    data.PushBuff(sha1.Result(), 16);
    return true;
}
bool LicensingManager::Open(const std::string &file_name) {
    clear(); file_name_ = file_name;
    TiXmlDocument doc;
    if (!doc.LoadFile(file_name.c_str())) return false;
    TiXmlElement *root = doc.FirstChildElement("Document");
    TiXmlElement *lm = root ? root->FirstChildElement("LicenseManager") : nullptr;
    if (lm) {
        std::string str;
        lm->QueryStringAttribute("Algorithm", &str);
        if (str == "RSA") {
            algorithm_ = alRSA;
            str.clear(); lm->QueryStringAttribute("ProductCode", &str); Base64ToVector(str.c_str(), str.size(), product_code_);
            unsigned int u = 0; lm->QueryUnsignedAttribute("Bits", &u); bits_ = (uint16_t)u;
            str.clear(); lm->QueryStringAttribute("PublicExp", &str); Base64ToVector(str.c_str(), str.size(), public_exp_);
            str.clear(); lm->QueryStringAttribute("PrivateExp", &str); Base64ToVector(str.c_str(), str.size(), private_exp_);
            str.clear(); lm->QueryStringAttribute("Modulus", &str); Base64ToVector(str.c_str(), str.size(), modulus_);
            lm->QueryStringAttribute("ActivationServer", &activation_server_);
            if ((bits_ & 0xf) || bits_ < 1024 || bits_ > 16384 ||
                public_exp_.empty() || private_exp_.empty() || modulus_.empty())
                algorithm_ = alNone;
        }
        if (algorithm_ != alNone) {
            for (auto *ln : lm->children) {
                if (ln->Value() != "License") continue;
                std::string ds, cn, ce, oref, sn, co; bool blocked = false;
                ln->QueryStringAttribute("Date", &ds);
                ln->QueryStringAttribute("CustomerName", &cn);
                ln->QueryStringAttribute("CustomerEmail", &ce);
                ln->QueryStringAttribute("OrderRef", &oref);
                ln->QueryStringAttribute("SerialNumber", &sn);
                ln->QueryBoolAttribute("Blocked", &blocked);
                if (ln->GetText()) co = ln->GetText();
                int y = 0, m = 0, d = 0;
                if (ds.size() >= 10) { y = atoi(ds.substr(0,4).c_str()); m = atoi(ds.substr(5,2).c_str()); d = atoi(ds.substr(8,2).c_str()); }
                Add(LicenseDate((uint16_t)y, (uint8_t)m, (uint8_t)d), cn, ce, oref, co, sn, blocked);
            }
        }
    }
    changed();
    return true;
}
bool LicensingManager::Save() {
    if (file_name_.empty()) return false;
    TiXmlDocument doc;
    if (!doc.LoadFile(file_name_.c_str())) doc.LinkEndChild(new TiXmlElement("Document"));
    TiXmlElement *root = doc.FirstChildElement("Document");
    if (!root) { root = new TiXmlElement("Document"); doc.LinkEndChild(root); }
    TiXmlElement *lm = root->FirstChildElement("LicenseManager");
    if (!lm) { lm = new TiXmlElement("LicenseManager"); root->children.push_back(lm); } else lm->Clear();
    if (!product_code_.empty()) lm->SetAttribute("ProductCode", VectorToBase64(product_code_));
    if (!activation_server_.empty()) lm->SetAttribute("ActivationServer", activation_server_);
    if (algorithm_ != alNone) {
        lm->SetAttribute("Algorithm", "RSA");
        lm->SetAttribute("Bits", (int)bits_);
        lm->SetAttribute("PublicExp", VectorToBase64(public_exp_));
        lm->SetAttribute("PrivateExp", VectorToBase64(private_exp_));
        lm->SetAttribute("Modulus", VectorToBase64(modulus_));
        for (size_t i = 0; i < count(); ++i) {
            License *lic = item(i);
            TiXmlElement *ln = new TiXmlElement("License");
            lm->children.push_back(ln);
            ln->SetAttribute("Date", string_format("%.4d-%.2d-%.2d", lic->date().Year, lic->date().Month, lic->date().Day));
            if (!lic->customer_name().empty()) ln->SetAttribute("CustomerName", lic->customer_name());
            if (!lic->customer_email().empty()) ln->SetAttribute("CustomerEmail", lic->customer_email());
            if (!lic->order_ref().empty()) ln->SetAttribute("OrderRef", lic->order_ref());
            ln->SetAttribute("SerialNumber", lic->serial_number());
            if (lic->blocked()) ln->SetAttribute("Blocked", true);
            if (!lic->comments().empty()) ln->SetText(lic->comments());
        }
    }
    return doc.SaveFile(file_name_.c_str());
}
bool LicensingManager::SaveAs(const std::string &file_name) {
    std::string old = file_name_; file_name_ = file_name;
    if (!Save()) { file_name_ = old; return false; }
    if (old != file_name_) changed();
    return true;
}
License *LicensingManager::Add(LicenseDate date, const std::string &cn, const std::string &ce,
                               const std::string &oref, const std::string &co,
                               const std::string &sn, bool blocked) {
    License *l = new License(this, date, cn, ce, oref, co, sn, blocked);
    AddObject(l); return l;
}
uint64_t LicensingManager::product_code() const {
    uint64_t r = 0;
    if (!product_code_.empty()) std::memcpy(&r, &product_code_[0], std::min(product_code_.size(), sizeof(r)));
    return r;
}
std::vector<uint8_t> LicensingManager::hash() const {
    std::vector<uint8_t> r;
    if (!modulus_.empty()) {
        SHA1 sha; sha.Input(modulus_.data(), modulus_.size());
        const uint8_t *p = sha.Result(); r.insert(r.end(), p, p + 20);
    }
    return r;
}
std::string LicensingManager::GenerateSerialNumber(const LicenseInfo &info) {
    if (algorithm_ == alNone) throw std::runtime_error("licensing parameters not initialized");
    Data data;
    data.PushByte(SERIAL_CHUNK_VERSION); data.PushByte(1);
    if (info.Flags & HAS_USER_NAME) {
        if (info.CustomerName.size() > 255) throw std::runtime_error("customer name too long");
        data.PushByte(SERIAL_CHUNK_USER_NAME); data.PushByte((uint8_t)info.CustomerName.size());
        data.PushBuff(info.CustomerName.c_str(), info.CustomerName.size());
    }
    if (info.Flags & HAS_EMAIL) {
        if (info.CustomerEmail.size() > 255) throw std::runtime_error("email too long");
        data.PushByte(SERIAL_CHUNK_EMAIL); data.PushByte((uint8_t)info.CustomerEmail.size());
        data.PushBuff(info.CustomerEmail.c_str(), info.CustomerEmail.size());
    }
    if (info.Flags & HAS_HARDWARE_ID) {
        std::vector<uint8_t> hwid;
        Base64ToVector(info.HWID.c_str(), info.HWID.size(), hwid);
        if (hwid.empty() || hwid.size() > 255 || hwid.size() % 4) throw std::runtime_error("invalid HWID");
        data.PushByte(SERIAL_CHUNK_HWID); data.PushByte((uint8_t)hwid.size());
        data.PushBuff(hwid.data(), hwid.size());
    }
    if (info.Flags & HAS_EXP_DATE) { data.PushByte(SERIAL_CHUNK_EXP_DATE); data.PushDWord(info.ExpireDate.value()); }
    if (info.Flags & HAS_TIME_LIMIT) { data.PushByte(SERIAL_CHUNK_RUNNING_TIME_LIMIT); data.PushByte(info.RunningTimeLimit); }
    if (product_code_.size() != 8) throw std::runtime_error("invalid product code");
    data.PushByte(SERIAL_CHUNK_PRODUCT_CODE); data.PushBuff(product_code_.data(), 8);
    if (info.Flags & HAS_USER_DATA) {
        if (info.UserData.size() > 255) throw std::runtime_error("user data too long");
        data.PushByte(SERIAL_CHUNK_USER_DATA); data.PushByte((uint8_t)info.UserData.size());
        data.PushBuff(info.UserData.c_str(), info.UserData.size());
    }
    if (info.Flags & HAS_MAX_BUILD_DATE) { data.PushByte(SERIAL_CHUNK_MAX_BUILD); data.PushDWord(info.MaxBuildDate.value()); }
    {
        SHA1 sha; sha.Input(data.data(), data.size());
        data.PushByte(SERIAL_CHUNK_END);
        const uint8_t *p = sha.Result();
        for (int i = 0; i < 4; ++i) data.PushByte(p[3 - i]);
    }
    size_t min_pad = 11, max_pad = min_pad + 16, max_bytes = bits_ / 8;
    if (data.size() + min_pad > max_bytes) throw std::runtime_error("serial number too long");
    srand(GetTickCount());
    size_t pad = min_pad + (size_t)(rand() % (int)(max_pad - min_pad));
    data.InsertBuff(0, data.data(), pad);
    data[0] = 0; data[1] = 2; data[pad - 1] = 0;
    for (size_t i = 2; i + 1 < pad; ++i) {
        uint8_t b = 0; while (!b) b = (uint8_t)rand();
        data[i] = b;
    }
    while (data.size() < max_bytes) data.PushByte((uint8_t)rand());
    {
        RSA rsa(public_exp_, private_exp_, modulus_);
        if (!rsa.Encrypt(data)) throw std::runtime_error("serial number too long");
    }
    size_t len = Base64EncodeGetRequiredLength(data.size());
    std::vector<char> buf(len);
    Base64Encode(data.data(), data.size(), buf.data(), len);
    return std::string(buf.data());
}
bool LicensingManager::DecryptSerialNumber(const std::string &sn, LicenseInfo &li) {
    if (sn.empty()) return false;
    size_t len = Base64DecodeGetRequiredLength(sn.size());
    std::vector<uint8_t> buf(len, 0);
    Base64Decode(sn.c_str(), sn.size(), buf.data(), len);
    Data data; data.PushBuff(buf.data(), len);
    { RSA rsa(public_exp_, private_exp_, modulus_); if (!rsa.Decrypt(data)) return false; }
    if (data.size() < 16 || data[0] != 0 || data[1] != 2) return false;
    size_t i = 2;
    while (i < data.size() && data[i] != 0) ++i;
    ++i; size_t pos = i;
    while (pos < data.size()) {
        uint8_t b = data[pos++];
        switch (b) {
        case SERIAL_CHUNK_VERSION: b = data[pos++]; if (b < 1 || b > 2) return false; break;
        case SERIAL_CHUNK_USER_NAME:
            b = data[pos++]; if (pos + b > data.size()) return false;
            li.CustomerName.assign((const char *)&data[pos], b); li.Flags |= HAS_USER_NAME; pos += b; break;
        case SERIAL_CHUNK_EMAIL:
            b = data[pos++]; if (pos + b > data.size()) return false;
            li.CustomerEmail.assign((const char *)&data[pos], b); li.Flags |= HAS_EMAIL; pos += b; break;
        case SERIAL_CHUNK_HWID: {
            b = data[pos++]; if (pos + b > data.size()) return false;
            size_t l = Base64EncodeGetRequiredLength(b); std::vector<char> tmp(l + 1, 0);
            Base64Encode(&data[pos], b, tmp.data(), l); li.HWID.assign(tmp.data(), l);
            li.Flags |= HAS_HARDWARE_ID; pos += b; break;
        }
        case SERIAL_CHUNK_EXP_DATE:
            if (pos + 4 > data.size()) return false;
            li.ExpireDate = LicenseDate(data.ReadDWord(pos)); li.Flags |= HAS_EXP_DATE; pos += 4; break;
        case SERIAL_CHUNK_RUNNING_TIME_LIMIT:
            li.RunningTimeLimit = data[pos]; li.Flags |= HAS_TIME_LIMIT; ++pos; break;
        case SERIAL_CHUNK_PRODUCT_CODE: pos += 8; break;
        case SERIAL_CHUNK_USER_DATA:
            b = data[pos++]; if (pos + b > data.size()) return false;
            li.UserData.assign((const char *)&data[pos], b); li.Flags |= HAS_USER_DATA; pos += b; break;
        case SERIAL_CHUNK_MAX_BUILD:
            if (pos + 4 > data.size()) return false;
            li.MaxBuildDate = LicenseDate(data.ReadDWord(pos)); li.Flags |= HAS_MAX_BUILD_DATE; pos += 4; break;
        case SERIAL_CHUNK_END: {
            if (pos + 4 > data.size()) return false;
            SHA1 sha; sha.Input(&data[i], pos - i - 1);
            const uint8_t *p = sha.Result();
            for (int j = 0; j < 4; ++j) if (data[pos + (size_t)j] != p[3 - j]) return false;
            return true;
        }
        default: break;
        }
    }
    return false;
}
License *LicensingManager::GetLicenseBySerialNumber(const std::string &sn) {
    std::vector<uint8_t> bin; Base64ToVector(sn.c_str(), sn.size(), bin);
    SHA1 sha; sha.Input(bin.data(), bin.size());
    uint8_t h[20]; std::memcpy(h, sha.Result(), 20);
    for (size_t i = 0; i < count(); ++i) {
        uint8_t lh[20]; item(i)->GetHash(lh);
        if (std::memcmp(h, lh, 20) == 0) return item(i);
    }
    return nullptr;
}
bool LicensingManager::CompareParameters(const LicensingManager &m) const {
    return algorithm_ == alRSA && m.algorithm_ == alRSA && bits_ == m.bits_ &&
           public_exp_ == m.public_exp_ && private_exp_ == m.private_exp_ &&
           modulus_ == m.modulus_ && product_code_ == m.product_code_;
}
void LicensingManager::Notify(MessageType t, IObject *s, const std::string &m) const { if (owner_) owner_->Notify(t, s, m); }
void LicensingManager::AddObject(License *l) { ObjectList<License>::AddObject(l); Notify(mtAdded, l); }
void LicensingManager::RemoveObject(License *l) { Notify(mtDeleted, l); ObjectList<License>::RemoveObject(l); }
FileFolder::FileFolder(FileFolder *owner, const std::string &name)
    : owner_(owner), name_(name), entry_offset_(0) {}
FileFolder::FileFolder(FileFolder *owner, const FileFolder &src)
    : ObjectList<FileFolder>(), owner_(owner), name_(src.name_), entry_offset_(0) {
    for (size_t i = 0; i < src.count(); ++i) AddObject(src.item(i)->Clone(this));
}
FileFolder::~FileFolder() { clear(); if (owner_) owner_->RemoveObject(this); Notify(mtDeleted, this); }
FileFolder *FileFolder::Clone(FileFolder *owner) const { return new FileFolder(owner, *this); }
FileFolder *FileFolder::Add(const std::string &name) {
    FileFolder *f = new FileFolder(this, name); AddObject(f); Notify(mtAdded, f); return f;
}
void FileFolder::changed() { Notify(mtChanged, this); }
std::string FileFolder::id() const {
    std::string res; const FileFolder *f = this;
    while (f->owner_) { res += string_format("\\%d", f->owner_->IndexOf(f)); f = f->owner_; }
    return res;
}
void FileFolder::set_name(const std::string &name) { if (name_ != name) { name_ = name; changed(); } }
void FileFolder::set_owner(FileFolder *owner) {
    if (owner == owner_) return;
    if (owner_) owner_->RemoveObject(this);
    owner_ = owner;
    if (owner_) owner_->AddObject(this);
    changed();
}
void FileFolder::Notify(MessageType t, IObject *s, const std::string &m) const { if (owner_) owner_->Notify(t, s, m); }
FileFolder *FileFolder::GetFolderById(const std::string &id) const {
    if (this->id() == id) return (FileFolder *)this;
    for (size_t i = 0; i < count(); ++i) if (FileFolder *r = item(i)->GetFolderById(id)) return r;
    return nullptr;
}
void FileFolder::WriteEntry(IFunction &func) {
    entry_offset_ = func.count();
    func.AddCommand(osDWord, 0); func.AddCommand(osDWord, 0);
    func.AddCommand(osDWord, 0); func.AddCommand(osDWord, 0);
}
void FileFolder::WriteName(IFunction &func, uint64_t image_base, uint32_t key) {
    std::string full = name_;
    FileFolder *f = owner_;
    while (f && f->owner()) { full = f->name() + '\\' + full; f = f->owner(); }
    Data str;
    for (size_t i = 0; i < full.size() + 1; ++i) {
        uint16_t ch = i < full.size() ? (uint16_t)(unsigned char)full[i] : 0;
        str.PushWord((uint16_t)(ch ^ (rotl32(key, (int)i) + (uint32_t)i)));
    }
    ICommand *cmd = func.AddCommand(str); cmd->include_option(roCreateNewBlock);
    (void)image_base; (void)cmd;
}
FileFolderList::FileFolderList(FileManager *owner) : FileFolder(nullptr, ""), owner_(owner) {}
FileFolderList::FileFolderList(FileManager *owner, const FileFolderList &) : FileFolder(nullptr, ""), owner_(owner) {}
FileFolderList *FileFolderList::Clone(FileManager *owner) const { return new FileFolderList(owner, *this); }
std::vector<FileFolder *> FileFolderList::GetFolderList() const {
    std::vector<FileFolder *> res;
    for (size_t i = 0; i < count(); ++i) res.push_back(item(i));
    for (size_t i = 0; i < res.size(); ++i)
        for (size_t j = 0; j < res[i]->count(); ++j) res.push_back(res[i]->item(j));
    return res;
}
void FileFolderList::Notify(MessageType t, IObject *s, const std::string &m) const {
    if (owner_) {
        if (t == mtDeleted) {
            for (size_t i = owner_->count(); i > 0; --i) {
                InternalFile *file = owner_->item(i - 1);
                if (file && file->folder() == dynamic_cast<FileFolder *>(s)) delete file;
            }
        }
        owner_->Notify(t, s, m);
    }
}
bool FileStream::Open(const std::string &name, uint32_t) {
    std::ifstream f(name, std::ios::binary);
    if (!f.good()) return false;
    data_.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    pos_ = 0; return true;
}
void FileStream::Close() { data_.clear(); pos_ = 0; }
void FileStream::Read(void *dst, size_t n) {
    size_t take = std::min(n, data_.size() - pos_);
    std::memcpy(dst, &data_[pos_], take); pos_ += take;
}
InternalFile::InternalFile(FileManager *owner, const std::string &name, const std::string &file_name,
                           InternalFileAction action, FileFolder *folder)
    : owner_(owner), name_(name), file_name_(file_name), action_(action), stream_(nullptr),
      entry_offset_(0), folder_(folder) {}
InternalFile::~InternalFile() { Close(); if (owner_) owner_->RemoveObject(this); Notify(mtDeleted, this); }
void InternalFile::set_name(const std::string &v) { if (name_ != v) { name_ = v; Notify(mtChanged, this); } }
void InternalFile::set_file_name(const std::string &v) { if (file_name_ != v) { file_name_ = v; Notify(mtChanged, this); } }
void InternalFile::set_action(InternalFileAction v) { if (action_ != v) { action_ = v; Notify(mtChanged, this); } }
void InternalFile::set_folder(FileFolder *v) { if (folder_ != v) { folder_ = v; Notify(mtChanged, this); } }
size_t InternalFile::id() const { return owner_ ? (size_t)owner_->IndexOf(this) : NOT_ID; }
void InternalFile::Notify(MessageType t, IObject *s, const std::string &m) const { if (owner_) owner_->Notify(t, s, m); }
std::string InternalFile::absolute_file_name() const {
    std::string pp = owner_ && owner_->owner() ? owner_->owner()->project_path() : std::string();
    return CombinePaths(pp, ExpandEnvironmentVariables(file_name_));
}
bool InternalFile::Open() {
    Close();
    FileStream *s = new FileStream();
    if (s->Open(absolute_file_name(), 0)) stream_ = s;
    else { delete s; Notify(mtError, this, string_format("open file error: %s", absolute_file_name().c_str())); }
    return stream_ != nullptr;
}
void InternalFile::Close() { delete stream_; stream_ = nullptr; }
void InternalFile::WriteEntry(IFunction &func) {
    entry_offset_ = func.count();
    func.AddCommand(osDWord, 0); func.AddCommand(osDWord, 0);
    func.AddCommand(osDWord, (uint32_t)(stream_ ? stream_->Size() : 0));
    uint32_t v = 0;
    if (action_ == faLoad) v = FILE_LOAD;
    else if (action_ == faRegister) v = FILE_REGISTER;
    else if (action_ == faInstall) v = FILE_INSTALL;
    func.AddCommand(osDWord, v);
}
void InternalFile::WriteName(IFunction &func, uint64_t image_base, uint32_t key) {
    std::string full = name_;
    FileFolder *f = folder_;
    while (f && f->owner()) { full = f->name() + '\\' + full; f = f->owner(); }
    Data str;
    for (size_t i = 0; i < full.size() + 1; ++i) {
        uint16_t ch = i < full.size() ? (uint16_t)(unsigned char)full[i] : 0;
        str.PushWord((uint16_t)(ch ^ (rotl32(key, (int)i) + (uint32_t)i)));
    }
    ICommand *c = func.AddCommand(str); c->include_option(roCreateNewBlock);
    (void)image_base;
}
void InternalFile::WriteData(IFunction &func, uint64_t image_base, uint32_t key) {
    (void)image_base;
    std::vector<uint8_t> buf;
    if (stream_) { buf.resize(stream_->Size()); stream_->Read(buf.data(), buf.size()); }
    Data d;
    for (size_t i = 0; i < buf.size(); ++i)
        d.PushByte((uint8_t)(buf[i] ^ (uint8_t)(rotl32(key, (int)i) + (uint32_t)i)));
    ICommand *c = func.AddCommand(d); c->include_option(roCreateNewBlock);
}
FileManager::FileManager(Core *owner) : owner_(owner), need_compile_(true), folder_list_(new FileFolderList(this)) {}
FileManager::~FileManager() { delete folder_list_; }
void FileManager::clear() { ObjectList<InternalFile>::clear(); folder_list_->clear(); }
InternalFile *FileManager::Add(const std::string &name, const std::string &file_name,
                               InternalFileAction action, FileFolder *folder) {
    InternalFile *f = new InternalFile(this, name, file_name, action, folder);
    AddObject(f); Notify(mtAdded, f); return f;
}
bool FileManager::OpenFiles() {
    for (size_t i = 0; i < count(); ++i) if (!item(i)->Open()) { CloseFiles(); return false; }
    return true;
}
void FileManager::CloseFiles() { for (size_t i = 0; i < count(); ++i) item(i)->Close(); }
void FileManager::Notify(MessageType t, IObject *s, const std::string &m) const { if (owner_) owner_->Notify(t, s, m); }
void FileManager::set_need_compile(bool v) { if (need_compile_ != v) { need_compile_ = v; Notify(mtChanged, this); } }
uint32_t FileManager::GetRuntimeOptions() const {
    if (!count()) return roNone;
    uint32_t r = roBundler;
    if (server_count()) r |= roRegistry;
    return r;
}
size_t FileManager::server_count() const {
    size_t n = 0; for (size_t i = 0; i < count(); ++i) if (item(i)->is_server()) ++n; return n;
}
static const char *default_message[MESSAGE_COUNT] = {
    "Debugger found", "Virtual machine found", "File corrupted",
    "Serial number required", "HWID mismatched"
};
ProjectTemplate::ProjectTemplate(ProjectTemplateManager *owner, const std::string &name, bool is_default)
    : owner_(owner), is_default_(is_default), options_(0), name_(name) { Init(); }
ProjectTemplate &ProjectTemplate::operator=(const ProjectTemplate &o) {
    if (this != &o) {
        name_ = o.name_; is_default_ = o.is_default_; options_ = o.options_;
        vm_section_name_ = o.vm_section_name_;
        for (size_t i = 0; i < MESSAGE_COUNT; ++i) messages_[i] = o.messages_[i];
    }
    return *this;
}
ProjectTemplate::~ProjectTemplate() { if (owner_) owner_->RemoveObject(this); }
void ProjectTemplate::Init() {
    options_ = cpMaximumProtection;
    vm_section_name_ = ".";
    static const char alphanum[] =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    srand(GetTickCount());
    for (int i = 0; i < 3; ++i) vm_section_name_ += alphanum[rand() % (sizeof(alphanum) - 1)];
    for (size_t i = 0; i < MESSAGE_COUNT; ++i) messages_[i] = default_message[i];
}
void ProjectTemplate::Reset() { Init(); Notify(mtChanged, this); }
void ProjectTemplate::ReadFromNode(TiXmlElement *node) {
    unsigned int u = options_; node->QueryUnsignedAttribute("Options", &u); options_ = u;
    bool ck = false; node->QueryBoolAttribute("CheckKernelDebugger", &ck);
    if (ck) options_ |= cpCheckKernelDebugger;
    node->QueryStringAttribute("VMCodeSectionName", &vm_section_name_);
    TiXmlElement *mn = node->FirstChildElement("Messages");
    if (mn) for (auto *m : mn->children) {
        unsigned int id = 0; m->QueryUnsignedAttribute("Id", &id);
        if (id < MESSAGE_COUNT) messages_[id] = m->GetText() ? m->GetText() : "";
    }
}
void ProjectTemplate::ReadFromCore(const Core &core) {
    options_ = core.options(); vm_section_name_ = core.vm_section_name();
    for (size_t i = 0; i < MESSAGE_COUNT; ++i) messages_[i] = core.message(i);
    Notify(mtChanged, this);
}
void ProjectTemplate::SaveToNode(TiXmlElement *node) const {
    node->SetAttribute("Options", options_);
    node->SetAttribute("VMCodeSectionName", vm_section_name_);
    TiXmlElement *mn = node->FirstChildElement("Messages");
    if (!mn) { mn = new TiXmlElement("Messages"); node->children.push_back(mn); } else mn->Clear();
    for (size_t i = 0; i < MESSAGE_COUNT; ++i) {
        if (messages_[i] != default_message[i]) {
            TiXmlElement *m = new TiXmlElement("Message");
            mn->children.push_back(m);
            m->SetAttribute("Id", (int)i); m->SetText(messages_[i]);
        }
    }
}
std::string ProjectTemplate::display_name() const {
    return is_default_ ? std::string("(") + "Default" + ")" : name_;
}
std::string ProjectTemplate::message(size_t idx) const {
    if (idx >= MESSAGE_COUNT) throw std::runtime_error("subscript out of range");
    return messages_[idx];
}
void ProjectTemplate::Notify(MessageType t, IObject *s, const std::string &m) const { if (owner_) owner_->Notify(t, s, m); }
bool ProjectTemplate::operator==(const ProjectTemplate &o) const {
    if (options_ != o.options_ || vm_section_name_ != o.vm_section_name_) return false;
    for (size_t i = 0; i < MESSAGE_COUNT; ++i) if (messages_[i] != o.messages_[i]) return false;
    return true;
}
void ProjectTemplate::set_name(const std::string &name) { if (name != name_) { name_ = name; Notify(mtChanged, this); } }
ProjectTemplateManager::ProjectTemplateManager(Core *owner) : owner_(owner) {
    AddObject(new ProjectTemplate(this, ProjectTemplate::default_name(), true));
}
void ProjectTemplateManager::ReadFromFile(SettingsFile &file) {
    TiXmlElement *tn = file.root_node()->FirstChildElement("Templates");
    if (!tn) return;
    for (auto *node : tn->children) {
        if (node->Value() != "Template") continue;
        std::string name; node->QueryStringAttribute("Name", &name);
        ProjectTemplate *pt = nullptr;
        if (name == ProjectTemplate::default_name()) pt = item(0);
        else { pt = new ProjectTemplate(this, name); AddObject(pt); }
        pt->ReadFromNode(node);
    }
}
void ProjectTemplateManager::SaveToFile(SettingsFile &file) const {
    TiXmlElement *node = file.root_node();
    TiXmlElement *tn = node->FirstChildElement("Templates");
    if (!tn) { tn = new TiXmlElement("Templates"); node->children.push_back(tn); } else tn->Clear();
    for (size_t i = 0; i < count(); ++i) {
        TiXmlElement *t = new TiXmlElement("Template"); tn->children.push_back(t);
        t->SetAttribute("Name", item(i)->name()); item(i)->SaveToNode(t);
    }
    file.Save();
}
void ProjectTemplateManager::Add(const std::string &name, const Core &core) {
    ProjectTemplate *pt = nullptr;
    if (name == item(0)->display_name()) pt = item(0);
    else for (size_t i = 0; i < count(); ++i) if (item(i)->name() == name) { pt = item(i); break; }
    if (!pt) { pt = new ProjectTemplate(this, name); AddObject(pt); Notify(mtAdded, pt); }
    pt->ReadFromCore(core);
}
void ProjectTemplateManager::Notify(MessageType t, IObject *s, const std::string &m) const { if (owner_) owner_->Notify(t, s, m); }
void ProjectTemplateManager::RemoveObject(ProjectTemplate *pt) {
    ObjectList<ProjectTemplate>::RemoveObject(pt); Notify(mtDeleted, pt);
}
std::string GetProjectFileName(std::string &exe_file_name) {
    TiXmlDocument doc;
    std::string project_file_name = exe_file_name;
    if (doc.LoadFile(project_file_name.c_str())) {
        TiXmlElement *root = doc.FirstChildElement("Document");
        if (root) {
            exe_file_name.clear();
            TiXmlElement *prot = root->FirstChildElement("Protection");
            if (prot) prot->QueryStringAttribute("InputFileName", &exe_file_name);
            if (!exe_file_name.empty())
                exe_file_name = CombinePaths(ExtractFilePath(project_file_name), exe_file_name);
            return project_file_name;
        }
    }
    IniFile ini(exe_file_name);
    if (!ini.ReadSection("ProjectInfo").empty()) {
        exe_file_name = ini.ReadString("ProjectInfo", "InputFileName");
        if (!exe_file_name.empty())
            exe_file_name = CombinePaths(ExtractFilePath(project_file_name), exe_file_name);
        return project_file_name;
    }
    std::string n = exe_file_name + ".vmp";
    std::string o = ChangeFileExt(exe_file_name, ".vmp");
    return (FileExists(n) || !FileExists(o)) ? n : o;
}
Core::Core(ILog *log) : log_(log) {
    licensing_manager_ = new LicensingManager(this);
    file_manager_ = new FileManager(this);
    watermark_manager_ = new WatermarkManager(this);
    template_manager_ = new ProjectTemplateManager(this);
    script_ = new Script(this);
}
Core::~Core() {
    Close();
    delete script_; delete watermark_manager_; delete template_manager_;
    delete file_manager_; delete licensing_manager_;
}
std::string Core::default_output_file_name() const {
    std::string res = input_file_name_;
    std::string ext = ExtractFileExt(res);
    if (ext.empty()) return res + "_vmp";
    return ChangeFileExt(res, ".vmp") + ext;
}
std::string Core::default_license_data_file_name() const { return ExtractFileName(project_file_name_); }
std::string Core::project_path() const { return ExtractFilePath(project_file_name_); }
std::string Core::absolute_output_file_name() const {
    return CombinePaths(project_path(), ExpandEnvironmentVariables(output_file_name_));
}
bool Core::Open(const std::string &file_name, const std::string &user_project_file_name,
                const std::string &user_licensing_params_file_name) {
    std::string exe_file_name;
    Close();
    exe_file_name = file_name;
    project_file_name_ = user_project_file_name.empty() ? GetProjectFileName(exe_file_name) : user_project_file_name;
    ProjectTemplate *dt = template_manager_->item(0);
    options_ = dt->options(); vm_options_ = 0; vm_section_name_ = dt->vm_section_name();
    for (size_t i = 0; i < MESSAGE_COUNT; ++i) messages_[i] = dt->message(i);
    if (!LoadFromXML(project_file_name_.c_str()) && !LoadFromIni(project_file_name_.c_str())) {
        if (input_file_) LoadDefaultFunctions();
    }
    if (input_file_name_.empty()) input_file_name_ = SubtractPath(project_path(), exe_file_name);
    if (output_file_name_.empty()) output_file_name_ = default_output_file_name();
    if (!user_licensing_params_file_name.empty()) license_data_file_name_ = user_licensing_params_file_name;
    if (license_data_file_name_.empty()) license_data_file_name_ = default_license_data_file_name();
    licensing_manager_->Open(CombinePaths(project_path(), license_data_file_name_));
    (void)dt;
    return true;
}
bool Core::LoadFromXML(const char *project_file_name) {
    TiXmlDocument doc;
    if (!doc.LoadFile(project_file_name)) return false;
    TiXmlElement *root = doc.FirstChildElement("Document");
    if (!root) return false;
    unsigned int version = 1;
    root->QueryUnsignedAttribute("Version", &version);
    if (input_file_) {
        TiXmlElement *prot = root->FirstChildElement("Protection");
        if (prot) {
            prot->QueryStringAttribute("InputFileName", &input_file_name_);
            unsigned int u = options_; prot->QueryUnsignedAttribute("Options", &u); options_ = u;
            u = 0; prot->QueryUnsignedAttribute("VMOptions", &u); vm_options_ = u;
            if (version < 2) {
                bool ck = false; prot->QueryBoolAttribute("CheckKernelDebugger", &ck);
                if (ck) options_ |= cpCheckKernelDebugger;
            }
            prot->QueryStringAttribute("VMCodeSectionName", &vm_section_name_);
            prot->QueryStringAttribute("OutputFileName", &output_file_name_);
            prot->QueryStringAttribute("WaterMarkName", &watermark_name_);
            prot->QueryStringAttribute("HWID", &hwid_);
            prot->QueryStringAttribute("LicenseDataFileName", &license_data_file_name_);
            TiXmlElement *mn = prot->FirstChildElement("Messages");
            if (mn) for (auto *m : mn->children) {
                unsigned int id = 0; m->QueryUnsignedAttribute("Id", &id);
                if (id < MESSAGE_COUNT) messages_[id] = m->GetText() ? m->GetText() : "";
            }
            if (version < 2) options_ |= cpStripDebugInfo;
            TiXmlElement *scr = root->FirstChildElement("Script");
            if (scr) {
                bool inc = true; scr->QueryBoolAttribute("IncludedInCompilation", &inc);
                script_->set_need_compile(inc);
                if (scr->GetText()) script_->set_text(scr->GetText());
            }
        }
        LoadDefaultFunctions();
    }
    return true;
}
bool Core::LoadFromIni(const char *project_file_name) {
    IniFile doc(project_file_name);
    if (doc.ReadSection("ProjectInfo").empty()) return false;
    if (input_file_) {
        int version = doc.ReadInt("ProjectInfo", "Version", 1);
        input_file_name_ = doc.ReadString("ProjectInfo", "InputFileName");
        options_ = (uint32_t)doc.ReadInt("ProjectInfo", "Options", (int)options_);
        if (doc.ReadBool("ProjectInfo", "CheckKernelModeDebugger", false)) options_ |= cpCheckKernelDebugger;
        vm_section_name_ = doc.ReadString("ProjectInfo", "VMCodeSectionName", vm_section_name_);
        output_file_name_ = doc.ReadString("ProjectInfo", "OutputFileName");
        watermark_name_ = doc.ReadString("ProjectInfo", "WaterMarkName");
        if (version < 2) options_ |= cpStripDebugInfo;
        LoadDefaultFunctions();
    }
    std::string script_file_name = ChangeFileExt(doc.file_name(), ".vms");
    if (FileExists(script_file_name)) script_->LoadFromFile(script_file_name);
    return true;
}
void Core::LoadDefaultFunctions() {
    if (!input_file_ || input_file_->marker_count() == 0) return;
    if (IFolder *f = input_file_->add_marker_folder("New markers and strings")) f->set_read_only(true);
}
void Core::LoadFromTemplate(const ProjectTemplate &pt) {
    set_options(pt.options()); set_vm_section_name(pt.vm_section_name());
    for (size_t i = 0; i < MESSAGE_COUNT; ++i) set_message(i, pt.message(i));
}
bool Core::SaveAs(const std::string &file_name) {
    std::string op = project_file_name_, oi = input_file_name_, oo = output_file_name_, ol = license_data_file_name_;
    std::string np = ExtractFilePath(file_name);
    input_file_name_ = SubtractPath(np, CombinePaths(project_path(), input_file_name_));
    output_file_name_ = SubtractPath(np, CombinePaths(project_path(), output_file_name_));
    license_data_file_name_ = SubtractPath(np, CombinePaths(project_path(), license_data_file_name_));
    project_file_name_ = file_name;
    if (!Save()) {
        input_file_name_ = oi; output_file_name_ = oo; project_file_name_ = op;
        license_data_file_name_ = ol; return false;
    }
    if (output_file_name_ != oo || license_data_file_name_ != ol) Notify(mtChanged, this);
    return true;
}
bool Core::Save() {
    if (input_file_) {
        TiXmlDocument doc;
        TiXmlElement *root = doc.FirstChildElement("Document");
        if (!root) { root = new TiXmlElement("Document"); doc.LinkEndChild(root); }
        unsigned int oldv = 1; root->QueryUnsignedAttribute("Version", &oldv);
        root->SetAttribute("Version", 2);
        TiXmlElement *prot = root->FirstChildElement("Protection");
        if (!prot) { prot = new TiXmlElement("Protection"); root->children.push_back(prot); }
        prot->SetAttribute("InputFileName", input_file_name_);
        prot->SetAttribute("Options", options_);
        prot->SetAttribute("VMCodeSectionName", vm_section_name_);
        if (!hwid_.empty()) prot->SetAttribute("HWID", hwid_); else prot->RemoveAttribute("HWID");
        if (license_data_file_name_ != default_license_data_file_name())
            prot->SetAttribute("LicenseDataFileName", license_data_file_name_);
        else prot->RemoveAttribute("LicenseDataFileName");
        if (output_file_name_ != default_output_file_name())
            prot->SetAttribute("OutputFileName", output_file_name_);
        else prot->RemoveAttribute("OutputFileName");
        if (!watermark_name_.empty()) prot->SetAttribute("WaterMarkName", watermark_name_);
        else prot->RemoveAttribute("WaterMarkName");
        TiXmlElement *mn = prot->FirstChildElement("Messages");
        if (!mn) { mn = new TiXmlElement("Messages"); prot->children.push_back(mn); } else mn->Clear();
        for (size_t i = 0; i < MESSAGE_COUNT; ++i)
            if (messages_[i] != default_message[i]) {
                TiXmlElement *m = new TiXmlElement("Message"); mn->children.push_back(m);
                m->SetAttribute("Id", (int)i); m->SetText(messages_[i]);
            }
        TiXmlElement *scr = root->FirstChildElement("Script");
        if (!scr) { scr = new TiXmlElement("Script"); root->children.push_back(scr); } else scr->Clear();
        if (!script_->need_compile()) scr->SetAttribute("IncludedInCompilation", false);
        else scr->RemoveAttribute("IncludedInCompilation");
        if (!script_->text().empty()) { scr->SetCDATA(true); scr->SetText(script_->text()); }
        if (!doc.SaveFile(project_file_name_.c_str())) return false;
    }
    licensing_manager_->Save();
    return true;
}
void Core::Close() {
    input_file_name_.clear(); output_file_name_.clear(); watermark_name_.clear();
    script_->clear(); script_->set_need_compile(true);
    hwid_.clear(); licensing_manager_->clear(); file_manager_->clear(); license_data_file_name_.clear();
    delete input_file_; input_file_ = nullptr;
}
bool Core::Compile() {
    srand(0);
    output_file_ = nullptr; output_architecture_ = nullptr;
    if (!script_->Compile()) return false;
    Watermark *watermark = nullptr;
    if (!watermark_name_.empty()) {
        watermark = watermark_manager_->GetWatermarkByName(watermark_name_);
        if (!watermark || !watermark->enabled()) return false;
    }
    if (!input_file_) return true;
    CompileOptions options;
    options.flags = options_ & cpUserOptionsMask;
    options.flags &= ~input_file_->disable_options();
    if ((options.flags & cpCheckDebugger) == 0) options.flags &= ~cpCheckKernelDebugger;
    options.flags |= cpUnregisteredVersion;
    options.section_name = vm_section_name_;
    options.vm_flags = vm_options_;
    options.vm_count = ((options.flags & cpUnregisteredVersion) || (options.vm_flags & 2)) ? 1 : 10;
    for (size_t i = 0; i < MESSAGE_COUNT; ++i) options.messages[i] = messages_[i];
    options.watermark = watermark;
    options.script = script_;
    options.architecture = &output_architecture_;
    options.hwid = hwid_;
    options.licensing_manager = licensing_manager_;
    if (file_manager_->need_compile() && file_manager_->count()) options.file_manager = file_manager_;
    void *locked = BeginCompileTransaction();
    bool res = false;
    try {
        IFile *clone = input_file_->Clone(absolute_output_file_name());
        if (clone) { res = clone->Compile(&options); delete clone; }
    }
    catch (...) { EndCompileTransaction(locked, false); throw; }
    EndCompileTransaction(locked, res);
    return res;
}
void *Core::BeginCompileTransaction() {
    std::string out = absolute_output_file_name();
    if (FileExists(out)) return (void *)(uintptr_t)1;
    return nullptr;
}
void Core::EndCompileTransaction(void *locked_file, bool commit) {
    delete output_file_; output_file_ = nullptr;
    (void)locked_file; (void)commit;
}
void Core::set_options(uint32_t o) { if (options_ != o) { options_ = o; Notify(mtChanged, this); } }
void Core::include_option(ProjectOption o) { set_options(options_ | o); }
void Core::exclude_option(ProjectOption o) { set_options(options_ & ~o); }
void Core::set_vm_section_name(const std::string &v) { if (vm_section_name_ != v) { vm_section_name_ = v; Notify(mtChanged, this); } }
void Core::set_watermark_name(const std::string &v) { if (watermark_name_ != v) { watermark_name_ = v; Notify(mtChanged, this); } }
void Core::set_output_file_name(const std::string &v) {
    if (output_file_name_ != v) { output_file_name_ = v.empty() ? default_output_file_name() : v; Notify(mtChanged, this); }
}
void Core::set_message(size_t type, const std::string &v) { if (messages_[type] != v) { messages_[type] = v; Notify(mtChanged, this); } }
void Core::set_hwid(const std::string &v) { if (hwid_ != v) { hwid_ = v; Notify(mtChanged, this); } }
void Core::set_license_data_file_name(const std::string &v) {
    if (license_data_file_name_ != v) {
        license_data_file_name_ = v.empty() ? default_license_data_file_name() : v;
        Notify(mtChanged, this);
        licensing_manager_->Open(CombinePaths(project_path(), license_data_file_name_));
    }
}
void Core::set_activation_server(const std::string &v) {
    if (licensing_manager_->activation_server() != v) {
        licensing_manager_->set_activation_server(v); Notify(mtChanged, this);
    }
}
void Core::Notify(MessageType type, IObject *sender, const std::string &message) {
    static SettingsFile fallback("VMProtect.ini");
    SettingsFile &sf = settings_ ? *settings_ : fallback;
    if (sender) {
        if (Watermark *w = dynamic_cast<Watermark *>(sender)) {
            if (type == mtAdded || type == mtChanged) w->SaveToFile(sf);
            else if (type == mtDeleted) w->DeleteFromFile(sf);
        }
        if (dynamic_cast<ProjectTemplate *>(sender)) {
            if (type == mtAdded || type == mtChanged || type == mtDeleted)
                template_manager_->SaveToFile(sf);
        }
    }
    if (log_) log_->Notify(type, sender, message);
}
IArchitecture *Core::input_architecture() const { return nullptr; }
const char *Core::version() { return "3.12.0"; }
const char *Core::build() { return "0"; }
bool Core::check_license_edition(uint8_t product_id, uint32_t state) {
    if (state != 0) return false;
    static const uint8_t allowed[] = { VPI_NOT_SPECIFIED, VPI_ULTM_WIN_PERSONAL, VPI_ULTM_WIN_COMPANY };
    for (uint8_t v : allowed) if (product_id == v) return true;
    return false;
}
}
