#include "s42_extra.hpp"
#include "s42_strings.hpp"
#include "s42_expect.hpp"
#include "s42_icons.hpp"
#include "s42_layout.hpp"
#include "s42_diff.hpp"
#include <cstdio>
#include <cstring>
namespace s42 {
namespace {
void add(fval::Report& r, const char* id, const char* cat, const char* exp, const char* act, const char* ev, bool ok) {
    fval::Check c;
    c.id = id;
    c.category = cat;
    c.expected = exp;
    c.actual = act;
    c.evidence = ev;
    c.ok = ok;
    r.checks.push_back(c);
}
void addNum(fval::Report& r, const char* id, const char* cat, unsigned int exp, unsigned int act, const char* ev) {
    char e[32];
    char a[32];
    std::snprintf(e, sizeof(e), "%u", exp);
    std::snprintf(a, sizeof(a), "%u", act);
    add(r, id, cat, e, a, ev, exp == act);
}
unsigned int fnv(const unsigned char* p, unsigned int n) {
    unsigned int h = 0x811C9DC5u;
    for (unsigned int i = 0; i < n; ++i) h = (h ^ p[i]) * 0x01000193u;
    return h;
}
}
void append(fval::Report& r) {
    for (unsigned int i = 0; i < 2; ++i) {
        char id[48];
        std::snprintf(id, sizeof(id), "S42STR-KEY-%03u", i);
        add(r, id, "r023-string-key", s42expect::kExpectedKeys[i], kExtraKeys[i], "r023 lng_parsed.json key absent from shipped msg_data.cpp", std::strcmp(kExtraKeys[i], s42expect::kExpectedKeys[i]) == 0);
        for (unsigned int l = 0; l < 5; ++l) {
            std::snprintf(id, sizeof(id), "S42STR-VAL-%03u-%c", i, "defxz"[l]);
            add(r, id, "r023-string-value", s42expect::kExpectedValues[i][l], kExtraValues[i][l], "r023 lng_parsed.json value recovered into shipped extra table", std::strcmp(kExtraValues[i][l], s42expect::kExpectedValues[i][l]) == 0);
        }
    }
    for (unsigned int i = 0; i < sizeof(kIcons) / sizeof(kIcons[0]); ++i) {
        char id[48];
        const s42::IconRow& row = kIcons[i];
        const s42expect::IconExpectation& exp = s42expect::kExpectedIcons[i];
        std::snprintf(id, sizeof(id), "S42ICO-SIG-%03u", i);
        bool sig = row.len >= 8 && std::memcmp(row.data, exp.sig, 8) == 0;
        add(r, id, "icon-signature", "89504E470D0A1A0A", sig ? "89504E470D0A1A0A" : "mismatch", "image.bin QRC PNG payload byte prefix", sig);
        std::snprintf(id, sizeof(id), "S42ICO-DIM-%03u", i);
        char ed[32];
        char ad[32];
        std::snprintf(ed, sizeof(ed), "%ux%u", exp.w, exp.h);
        std::snprintf(ad, sizeof(ad), "%ux%u", row.w, row.h);
        add(r, id, "icon-dimensions", ed, ad, "PNG IHDR width and height at QRC data offset", std::strcmp(ed, ad) == 0);
        std::snprintf(id, sizeof(id), "S42ICO-LEN-%03u", i);
        addNum(r, id, "icon-length", exp.len, row.len, "big-endian qrc resource length prefix in image.bin");
        std::snprintf(id, sizeof(id), "S42ICO-HASH-%03u", i);
        char eh[16];
        char ah[16];
        std::snprintf(eh, sizeof(eh), "%08X", exp.fnv);
        std::snprintf(ah, sizeof(ah), "%08X", fnv(row.data, row.len));
        add(r, id, "icon-fnv", eh, ah, "FNV-1a over genuine recovered PNG bytes", std::strcmp(eh, ah) == 0);
        std::snprintf(id, sizeof(id), "S42ICO-IEND-%03u", i);
        bool iend = row.len >= 8 && std::memcmp(row.data + row.len - 8, exp.iend, 4) == 0;
        add(r, id, "icon-trailer", "0000000049454E44", iend ? "0000000049454E44" : "mismatch", "PNG IEND chunk recovered from image.bin", iend);
    }
    const unsigned int vals[18] = {kLayout.v00, kLayout.v01, kLayout.v02, kLayout.v03, kLayout.v04, kLayout.v05, kLayout.v06, kLayout.v07, kLayout.v08, kLayout.v09, kLayout.v10, kLayout.v11, kLayout.v12, kLayout.v13, kLayout.v14, kLayout.v15, kLayout.v16, kLayout.v17};
    for (unsigned int i = 0; i < 18; ++i) {
        char id[48];
        std::snprintf(id, sizeof(id), "S42LAY-%03u", i);
        addNum(r, id, "screenshot-layout", s42expect::kExpectedLayout[i], vals[i], "measured from w1b original GUI screenshots");
    }
    for (unsigned int i = 0; i < 3; ++i) {
        unsigned int sum = 0;
        const unsigned char* ref = i == 0 ? kDiff0Ref : (i == 1 ? kDiff1Ref : kDiff2Ref);
        const unsigned char* act = i == 0 ? kDiff0Act : (i == 1 ? kDiff1Act : kDiff2Act);
        for (unsigned int j = 0; j < 32u * 18u; ++j) {
            int d = static_cast<int>(ref[j]) - static_cast<int>(act[j]);
            sum += static_cast<unsigned int>(d < 0 ? -d : d);
        }
        char id[48];
        std::snprintf(id, sizeof(id), "S42DIF-SUM-%u", i);
        addNum(r, id, "image-diff-sum", s42expect::kExpectedDiffSums[i], sum, "32x18 luminance L1 diff, original versus rendered workalike");
        std::snprintf(id, sizeof(id), "S42DIF-THR-%u", i);
        addNum(r, id, "image-diff-threshold", 0u, sum / (32u * 18u) <= kDiffThreshold ? 0u : 1u, "scored diff threshold from original screenshots");
    }
}
}
