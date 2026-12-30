#include "s41_ext.hpp"
#include <array>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
namespace {
int failures = 0;
int checks = 0;
void check(bool ok, const char* what) {
    ++checks;
    if (!ok) { ++failures; std::cout << "FAIL " << what << '\n'; }
}
std::vector<std::uint8_t> hexBytesOf(std::string_view h) {
    std::vector<std::uint8_t> out;
    for (std::size_t i = 0; i + 1u < h.size(); i += 2u) {
        const auto nib = [](char c) -> std::uint8_t {
            if (c >= '0' && c <= '9') return static_cast<std::uint8_t>(c - '0');
            if (c >= 'a' && c <= 'f') return static_cast<std::uint8_t>(c - 'a' + 10u);
            return 0u;
        };
        out.push_back(static_cast<std::uint8_t>((nib(h[i]) << 4) | nib(h[i + 1u])));
    }
    return out;
}
const char* kPrivMy = "qA/5YwcsKJ63gVXf438aCxF0p45Mmew/CXj9TBg0i+biY7nJQqOFP4BhqiBY+4zrqh2iWrse3pZStEm7jqFh488xP2p7KMQHB+EPWx4ZYA6OFVl1SLG3gK7C0pqDmqQ289NUi5u56N+gNV+YA/mZ/dXBCbXv/HDgSuPEfkygz+CG20uRWoKbF+JKF6dHLbQHnn7l9nu1ht7+6NeL32UV8sEu8E508qF4cEni4RPu4cvnp98t8FF5e10JFpCE5wjkg47GQ+vUB5z+Z2AzuQdW8EHPvWwn+TNvcIh2tHEPWT39IeZ2X2KbfLCqdW4T2wwHHesiNwhqOwpNnxzHmDyaAQ==";
const char* kModMy = "rnK4CvdHf4d3DTtS7B7Fyu5kzT16BTWlecKTZcjw5Ji9BTLfhjgIxSyY6uqD2wNxd+qTzNY4PHvAf8lwxsLE9ir7sDhrDgzLp5PR5EW5nuZgHC+QKpXoaXH9Q73i6KcfDOUSHquQmRNtDHqyublT9/yv1pLuA+mCC+/gWZhgdAGZbwA0Ek61mGH1YFOUY+qLGyiJwGSMBXDWgEAm36wUHyTjZhN2003JuJwtpT8IWKiR5sy+vNQdtj+QEeyADbTFuYv5RHXUkUVvc0RUXecFLAQuE/1i1AJDAd5s4oDKUizZ10nCsHawSnHn4pgdQFzvhxnNTEVcjhcWMW0+/Zvfhw==";
const char* kPrivH2 = "xDH1nBX2ki/Gszlwuu2i9s/mzoIhg2rirCCsGvMaHec9MwmxxwOV5JQdj/RsgM7/lgP/aKuL07KBE5c5UnXWMcdAdllVvbsBWACTpTrCkPng6HZ6/enk9aUiuSkyXF9+wBRk/oKPtHLXba2KwcxaAgkenQhbmM7lP5kw6Im5yVHSJHfYM9Znc5eijm8GN8424RCBP61Q0YF4YwzemKB2KTryjB9N/irofgYBVyTZkzvNyyU11Dde3UOzauxaxnc6ZqmEEaXDTsr9FJgLiIrP1aLP5bRZ3+R+oKFtTEgkgA2BCaZJZT7r6dDnf4K+M2Hl7x5WN2YqQPgV2xDzuArCtQ==";
const char* kModH2 = "4fbW4ojuVWPwDSxhnAS5LRQF12W01KMVv2buVxX5DJuDbVlyK97IyTL6PLwgnQt4LJvrc7zzbBZRZOzA3aEV4qWT+JNwFeLMTs+j0SaDl1cHx7ULz7Q3OeogygkYNy7DD4owJGKNs46zFb0MsDntQBnFxGKZsjUfggYzpV5LJ3KBoZYdExyUh5Ui/E5nZdmbMkCra4L7kCs5BZaQ13TZp5+FbraD461+J07KiOpRetvt12ma/FRFJWmkTCxvLJnfXTwptpys5GnX08j8qtH/Jlrs317K9k5BImNXMNWkKDe3Dm0U7k0+ATlgYaKavGSgJ9+ffCY2bxHKjj8SJf2x1Q==";
const char* kSerialBlocked = "FgeTRyB93RJeABJN83qKo7mTEvXHGHwYXmZ6pGY5o1X09bc8fmmebq1mryX5yHUWb6F+cauzsLxUyG+uTQBT9zC31EJPQqG9YgaRbOPPS9A7u1HXZA8x491ew0lDKJISy8TYNsjTJ2vB903jW+/A/UVc2+cgDCF3eqztkvYBEas6Y40Hj9A2ylJVYsYWq41RCZyDcXZtlbnuk8W2CDBAk+PGZeUPjEq/oasnTCeKdkO4NY2QVrFzvC/msT+7FWAaBNwe5OQYZLCH875qFVw0H2B9xcnVuIAHAYD00H0Hzk9sf/jAGx4l5CS8FQ4tshZfEllF6CcwVQuRdGz07gQWAQ==";
const char* kSerialOpen = "IOtjdo0yTQFhExs0hoDu7Y6O3jQgsJqSu2eytTmlsFI1+XJdPXdhRJmSkqzld/RSGes7wqxmxtFQUakrHxkAruXPgOPRZX1Mr/d717LlpDW1DvJJ7ndD/fAziYcKGiQ1HfWjwXWAzjM/A1zT0X333E8zCYmGrWHPC0u94UqjabJ2EF4Wu5K+6zZX8Gy+msV8BarrW1VdGCcEIMA/wVD5t1nrhU4PMAsqzZHkmXuH9RT8AWCBz2n1RWqnk3YOCNFJ8Oywi7YBjVnyzTTHTOojBXo77xmMFoncxUoUzFA6P5653KK14nZ2A4yXb4t2Ia5XOFMcfEQ4HOfLK9dnD2BeGA==";
const char* kBlackList = "otWtn30OFtt0r2IlOB/bly1m1fk=";
const char* kExpMy = "AAEAAQ==";
vmp312::VerifyKey verifyKey(const char* mod) {
    vmp312::VerifyKey k;
    k.nBits = 2048;
    k.modulus = *vmp312::base64DecodeStrict(mod);
    k.publicExponent = *vmp312::base64DecodeStrict(kExpMy);
    return k;
}
std::string xmlC2E04() {
    return std::string("<LicenseManager ProductCode=\"MYepA12Fxaw=\" LicenseData=\"\" Algorithm=\"RSA\" Bits=\"2048\" PublicExp=\"AAEAAQ==\" PrivateExp=\"") +
        kPrivMy + "\" Modulus=\"" + kModMy + "\" BlackList=\"" + kBlackList +
        "\"><License Date=\"2010-04-15\" CustomerName=\"John Doe\" CustomerEmail=\"john@doe.com\" SerialNumber=\"" + kSerialBlocked +
        "\" Blocked=\"1\" /><License Date=\"2010-04-15\" CustomerName=\"John Doe\" CustomerEmail=\"john@doe.com\" SerialNumber=\"" + kSerialOpen +
        "\" /></LicenseManager>";
}
std::string xmlC2E03() {
    return std::string("<LicenseManager ProductCode=\"H2CL9eqdO+w=\" Algorithm=\"RSA\" Bits=\"2048\" PublicExp=\"AAEAAQ==\" PrivateExp=\"") +
        kPrivH2 + "\" Modulus=\"" + kModH2 + "\" />";
}
void realSerials() {
    const vmp312::VerifyKey k = verifyKey(kModMy);
    const std::vector<std::uint8_t> pc = *vmp312::base64DecodeStrict("MYepA12Fxaw=");
    check(vmp312::base64DecodeStrict(kSerialOpen)->size() == 256u, "S15 real serial open 256-byte signature");
    check(vmp312::base64DecodeStrict(kSerialBlocked)->size() == 256u, "S15 real serial blocked 256-byte signature");
    vmp312::SerialInfo a;
    check(vmp312::validateSerial(kSerialOpen, k, pc, &a) == vmp312::Error::AllRight, "S15 real serial open validates");
    check(a.userName == "John Doe" && a.email == "john@doe.com", "S15 real serial open fields");
    check(a.flags == (vmp312::HasUserName | vmp312::HasEmail), "S15 real serial open flags");
    vmp312::SerialInfo b;
    check(vmp312::validateSerial(kSerialBlocked, k, pc, &b) == vmp312::Error::AllRight, "S15 real serial blocked validates");
    check(b.userName == "John Doe" && b.email == "john@doe.com", "S15 real serial blocked fields");
    check(b.flags == (vmp312::HasUserName | vmp312::HasEmail), "S15 real serial blocked flags");
    std::string t = kSerialOpen;
    t[0] = (t[0] == 'A') ? 'B' : 'A';
    check(vmp312::validateSerial(t, k, pc, nullptr) != vmp312::Error::AllRight, "S15 real serial tamper rejected");
    std::vector<std::uint8_t> wrong = pc;
    wrong[0] ^= 0xFFu;
    check(vmp312::validateSerial(kSerialOpen, k, wrong, nullptr) == vmp312::Error::ProductCodeMismatch, "S15 real serial wrong product code");
    check(vmp312::validateSerial(kSerialOpen, verifyKey(kModH2), *vmp312::base64DecodeStrict("H2CL9eqdO+w="), nullptr) != vmp312::Error::AllRight, "S15 cross-key serial rejected");
    const auto bl = vmp312::base64DecodeStrict(kBlackList);
    check(bl && bl->size() == 20u, "S15 BlackList decodes to 20-byte SHA-1");
}
void checksumKat() {
    const std::string body = "010102084a6f686e20446f65030c6a6f686e40646f652e636f6d073187a9035d85c5ac";
    std::vector<std::uint8_t> v;
    for (std::size_t i = 0; i + 1u < body.size(); i += 2u) {
        const auto nib = [](char c) -> std::uint8_t {
            if (c >= '0' && c <= '9') return static_cast<std::uint8_t>(c - '0');
            if (c >= 'a' && c <= 'f') return static_cast<std::uint8_t>(c - 'a' + 10u);
            return 0u;
        };
        v.push_back(static_cast<std::uint8_t>((nib(body[i]) << 4) | nib(body[i + 1u])));
    }
    check(vmp312::sha1Hex(v).substr(0u, 8u) == "6ffc7cb0", "SHA-1 body prefix 6ffc7cb0");
    const auto sum = vmp312::serialChecksum(v);
    check(sum == std::vector<std::uint8_t>({0xB0u, 0x7Cu, 0xFCu, 0x6Fu}), "reversed checksum b07cfc6f");
}
vmp312::ProductInfo fixtureProduct() {
    vmp312::ProductInfo p;
    p.algorithm = vmp312::kAlgorithmRsa;
    p.nBits = 1024;
    p.productCode = {0x31u, 0x87u, 0xA9u, 0x03u, 0x5Du, 0x85u, 0xC5u, 0xACu};
    p.modulus = hexBytesOf("9931b0ca33d2908ddeddff8f5b340a78f7e2428e3f6875190a970eb45e21a8afa24f004696f64f70700d87009f09db966ba0d534358b23f31dc49eb2312a6cd131f80bb81913654fc8441ab96806f64cdfc95c34c6a5a2e8f231d4074397ced33312f866494effca4ec866016232a2c17332d5c35369de71ca997fcf45c281d9");
    p.privateExponent = hexBytesOf("014c1d6e28f0308f3302f8461384a64e0df35992f0d086a556a49ed8422fd0c8e3fbfd499bbfac3e8c8460cf4d897cd59245c36874c79fdf50323911d33ec3bb2268d5a7fbfbf203cefc791e7f2f9dd6e37c5a875d7ba7752aa533f09ee1ee58f08d051b3cb6fe6569f0e0d395466354faa101f9f72c579694b764d3b790db8d");
    return p;
}
vmp312::SerialInfo fixtureInfo(std::uint32_t flags) {
    vmp312::SerialInfo s;
    s.flags = flags;
    s.userName = "John Doe";
    s.email = "john@doe.com";
    s.hardwareId = "AQIDBAUGBwg=";
    s.expDate = vmp312::makeDate(2027, 12, 31);
    s.timeLimit = 120;
    s.userData = {0xDEu, 0xADu, 0xBEu, 0xEFu};
    s.maxBuildDate = vmp312::makeDate(2026, 11, 22);
    return s;
}
bool bodyChunks(const std::vector<std::uint8_t>& body, std::array<bool, 256>& seen,
                std::array<std::vector<std::uint8_t>, 256>& payload) {
    std::size_t p = 0;
    while (p < body.size() && body[p] != 0xFFu) {
        const std::uint8_t t = body[p++];
        if (t == 1u || t == 6u) {
            if (p + 1u > body.size()) return false;
            payload[t].assign(1u, body[p]);
            p += 1u;
        } else if (t == 2u || t == 3u || t == 4u || t == 8u) {
            if (p >= body.size()) return false;
            const std::size_t len = body[p++];
            if (p + len > body.size()) return false;
            payload[t].assign(body.begin() + static_cast<std::ptrdiff_t>(p),
                              body.begin() + static_cast<std::ptrdiff_t>(p + len));
            p += len;
        } else if (t == 5u || t == 9u) {
            if (p + 4u > body.size()) return false;
            payload[t].assign(body.begin() + static_cast<std::ptrdiff_t>(p),
                              body.begin() + static_cast<std::ptrdiff_t>(p + 4u));
            p += 4u;
        } else if (t == 7u) {
            if (p + 8u > body.size()) return false;
            payload[t].assign(body.begin() + static_cast<std::ptrdiff_t>(p),
                              body.begin() + static_cast<std::ptrdiff_t>(p + 8u));
            p += 8u;
        } else {
            return false;
        }
        seen[t] = true;
    }
    return p < body.size() && body[p] == 0xFFu;
}
void allFlagCombos() {
    const vmp312::ProductInfo p = fixtureProduct();
    for (std::uint32_t mask = 0; mask < 128u; ++mask) {
        const vmp312::SerialInfo src = fixtureInfo(mask);
        std::vector<std::uint8_t> body;
        if (vmp312::buildSerialBody(p, src, body) != vmp312::Error::AllRight) {
            check(false, "flag combo body build");
            continue;
        }
        std::array<bool, 256> seen{};
        std::array<std::vector<std::uint8_t>, 256> payload;
        if (!bodyChunks(body, seen, payload)) {
            check(false, "flag combo TLV walk");
            continue;
        }
        const std::size_t end = body.size() - 5u;
        const auto sum = vmp312::serialChecksum(std::vector<std::uint8_t>(body.begin(), body.begin() + static_cast<std::ptrdiff_t>(end)));
        bool ok = seen[1u] && seen[7u] && body[end] == 0xFFu;
        ok = ok && std::vector<std::uint8_t>(body.end() - 4u, body.end()) == sum;
        ok = ok && payload[7u] == p.productCode;
        const auto want = [&](std::uint32_t flag, std::uint8_t tag) {
            return ((mask & flag) != 0u) == seen[tag];
        };
        ok = ok && want(vmp312::HasUserName, 2u) && want(vmp312::HasEmail, 3u) &&
             want(vmp312::HasHardwareId, 4u) && want(vmp312::HasExpDate, 5u) &&
             want(vmp312::HasTimeLimit, 6u) && want(vmp312::HasUserData, 8u) &&
             want(vmp312::HasMaxBuildDate, 9u);
        if ((mask & vmp312::HasUserName) != 0u) ok = ok && payload[2u] == vmp312::bytesOf(src.userName);
        if ((mask & vmp312::HasEmail) != 0u) ok = ok && payload[3u] == vmp312::bytesOf(src.email);
        if ((mask & vmp312::HasHardwareId) != 0u) ok = ok && *vmp312::base64DecodeStrict(src.hardwareId) == payload[4u];
        const auto dateBytes = [](std::uint32_t d) -> std::vector<std::uint8_t> {
            return {static_cast<std::uint8_t>(d), static_cast<std::uint8_t>(d >> 8u),
                    static_cast<std::uint8_t>(d >> 16u), static_cast<std::uint8_t>(d >> 24u)};
        };
        if ((mask & vmp312::HasExpDate) != 0u) ok = ok && payload[5u] == dateBytes(src.expDate);
        if ((mask & vmp312::HasTimeLimit) != 0u) ok = ok && payload[6u] == std::vector<std::uint8_t>({120u});
        if ((mask & vmp312::HasUserData) != 0u) ok = ok && payload[8u] == src.userData;
        if ((mask & vmp312::HasMaxBuildDate) != 0u) ok = ok && payload[9u] == dateBytes(src.maxBuildDate);
        check(ok, "flag combo TLV gating and checksum");
    }
    vmp312::VerifyKey k;
    k.nBits = p.nBits;
    k.modulus = p.modulus;
    k.publicExponent = {0x01u, 0x00u, 0x01u};
    const std::array<std::uint32_t, 4> roundTrips = {0u, 0x7Fu, 0x20u, 0x40u};
    for (std::uint32_t mask : roundTrips) {
        const vmp312::SerialInfo src = fixtureInfo(mask);
        std::string serial;
        if (vmp312::generateSerial(p, src, serial, 0x123456789ABCDEF0ULL + mask) != vmp312::Error::AllRight) {
            check(false, "flag combo generate");
            continue;
        }
        vmp312::SerialInfo got;
        if (vmp312::validateSerial(serial, k, p.productCode, &got) != vmp312::Error::AllRight) {
            check(false, "flag combo validate");
            continue;
        }
        bool ok = got.flags == mask;
        if ((mask & vmp312::HasUserName) != 0u) ok = ok && got.userName == src.userName;
        if ((mask & vmp312::HasEmail) != 0u) ok = ok && got.email == src.email;
        if ((mask & vmp312::HasHardwareId) != 0u) ok = ok && got.hardwareId == src.hardwareId;
        if ((mask & vmp312::HasExpDate) != 0u) ok = ok && got.expDate == src.expDate;
        if ((mask & vmp312::HasTimeLimit) != 0u) ok = ok && got.timeLimit == src.timeLimit;
        if ((mask & vmp312::HasUserData) != 0u) ok = ok && got.userData == src.userData;
        if ((mask & vmp312::HasMaxBuildDate) != 0u) ok = ok && got.maxBuildDate == src.maxBuildDate;
        check(ok, "flag combo RSA round trip");
    }
}
void secondRealKey() {
    vmp312::ProductInfo p;
    p.algorithm = vmp312::kAlgorithmRsa;
    p.nBits = 2048;
    p.modulus = *vmp312::base64DecodeStrict(kModH2);
    p.privateExponent = *vmp312::base64DecodeStrict(kPrivH2);
    p.productCode = *vmp312::base64DecodeStrict("H2CL9eqdO+w=");
    const vmp312::SerialInfo src = fixtureInfo(vmp312::HasUserName | vmp312::HasEmail | vmp312::HasHardwareId);
    std::string serial;
    check(vmp312::generateSerial(p, src, serial, 0xABCDEF0123456789ULL) == vmp312::Error::AllRight, "S15 H2CL9eqdO+w= key generates");
    vmp312::SerialInfo got;
    const vmp312::VerifyKey k = verifyKey(kModH2);
    check(vmp312::validateSerial(serial, k, p.productCode, &got) == vmp312::Error::AllRight, "S15 H2CL9eqdO+w= key validates");
    check(got.userName == src.userName && got.email == src.email, "S15 H2CL9eqdO+w= fields");
    check(got.flags == src.flags, "S15 H2CL9eqdO+w= flags");
}
void stateFlags() {
    const vmp312::SerialInfo all = fixtureInfo(0x7Fu);
    vmp312::StateContext c;
    check(vmp312::evaluateSerialState(all, c, "") == vmp312::SERIAL_STATE_SUCCESS, "state success");
    c.currentHwid = {0x09u, 0x08u, 0x07u, 0x06u, 0x05u, 0x04u, 0x03u, 0x02u};
    check((vmp312::evaluateSerialState(all, c, "") & vmp312::SERIAL_STATE_FLAG_BAD_HWID) != 0u, "state bad hwid");
    c = vmp312::StateContext();
    c.todayPacked = vmp312::makeDate(2028, 1, 1);
    check((vmp312::evaluateSerialState(all, c, "") & vmp312::SERIAL_STATE_FLAG_DATE_EXPIRED) != 0u, "state date expired");
    c = vmp312::StateContext();
    c.buildPacked = vmp312::makeDate(2028, 1, 1);
    check((vmp312::evaluateSerialState(all, c, "") & vmp312::SERIAL_STATE_FLAG_MAX_BUILD_EXPIRED) != 0u, "state max build expired");
    c = vmp312::StateContext();
    c.runningMinutesUsed = 121;
    check((vmp312::evaluateSerialState(all, c, "") & vmp312::SERIAL_STATE_FLAG_RUNNING_TIME_OVER) != 0u, "state running time over");
    c = vmp312::StateContext();
    c.blacklistedSerials.push_back("blk");
    check((vmp312::evaluateSerialState(all, c, "blk") & vmp312::SERIAL_STATE_FLAG_BLACKLISTED) != 0u, "state blacklisted");
    check(vmp312::decodeStateFlags(vmp312::SERIAL_STATE_FLAG_BLACKLISTED).size() == 1u, "state flag decoder");
}
void activationCodecs() {
    vmp312::ActivationRequest req;
    req.code = "ACT-1234";
    req.hwid = "AQIDBAUGBwg=";
    const std::string reqText = vmp312::makeOfflineActivationString(req);
    const auto rq = vmp312::parseOfflineActivationString(reqText);
    check(rq && rq->code == req.code && vmp312::hwidEquals(rq->hwid, req.hwid), "offline activation request codec");
    const vmp312::ProductInfo p = fixtureProduct();
    vmp312::ActivationAuthority auth;
    auth.product = p;
    auth.allowedCodes.push_back("ACT-1234");
    vmp312::ActivationResponse resp;
    check(auth.issue(req, resp, 0x123456789ABCDEF0ULL) == vmp312::Error::AllRight, "activation authority issue");
    const std::string respText = vmp312::makeOfflineActivationResponseString(resp);
    const auto rp = vmp312::parseOfflineActivationResponseString(respText);
    check(rp && rp->status == 0u && rp->serial == resp.serial, "offline activation response codec");
    vmp312::ActivationClient client;
    client.key.nBits = 1024;
    client.key.modulus = p.modulus;
    client.key.publicExponent = {0x01u, 0x00u, 0x01u};
    client.expectedProductCode = p.productCode;
    client.currentHwid = {0x01u, 0x02u, 0x03u, 0x04u, 0x05u, 0x06u, 0x07u, 0x08u};
    if (rp) {
        std::string redeemed;
        vmp312::SerialInfo got;
        check(client.redeem(*rp, redeemed, &got) == vmp312::Error::AllRight, "activation client redeem");
        check(got.flags == vmp312::HasHardwareId, "activation serial hwid bound");
    } else {
        check(false, "activation client redeem");
        check(false, "activation serial hwid bound");
    }
    std::string bad = respText;
    if (!bad.empty()) bad[bad.size() / 2u] = (bad[bad.size() / 2u] == 'A') ? 'B' : 'A';
    const auto bt = vmp312::parseOfflineActivationResponseString(bad);
    check(!bt || client.redeem(*bt, resp.serial, nullptr) != vmp312::Error::AllRight, "tampered activation response rejected");
    vmp312::ActivationResponse ignored;
    vmp312::ActivationRequest badReq = req;
    badReq.code = "NOPE";
    check(auth.issue(badReq, ignored) == vmp312::Error::ActivationCodeRejected, "unknown activation code rejected");
}
void nameTables() {
    const std::array<std::pair<vmp312::Error, const char*>, 29> errs = {{
        {vmp312::Error::AllRight,"ALL_RIGHT"},{vmp312::Error::UnsupportedAlgorithm,"UNSUPPORTED_ALGORITHM"},
        {vmp312::Error::UnsupportedNumberOfBits,"UNSUPPORTED_NUMBER_OF_BITS"},{vmp312::Error::UserNameIsTooLong,"USER_NAME_IS_TOO_LONG"},
        {vmp312::Error::EmailIsTooLong,"EMAIL_IS_TOO_LONG"},{vmp312::Error::UserDataIsTooLong,"USER_DATA_IS_TOO_LONG"},
        {vmp312::Error::HwidHasBadSize,"HWID_HAS_BAD_SIZE"},{vmp312::Error::ProductCodeHasBadSize,"PRODUCT_CODE_HAS_BAD_SIZE"},
        {vmp312::Error::SerialNumberTooLong,"SERIAL_NUMBER_TOO_LONG"},{vmp312::Error::BadProductInfo,"BAD_PRODUCT_INFO"},
        {vmp312::Error::BadSerialNumberInfo,"BAD_SERIAL_NUMBER_INFO"},{vmp312::Error::BadSerialNumberContainer,"BAD_SERIAL_NUMBER_CONTAINER"},
        {vmp312::Error::NotEmptySerialNumberContainer,"NOT_EMPTY_SERIAL_NUMBER_CONTAINER"},{vmp312::Error::BadPrivateExponent,"BAD_PRIVATE_EXPONENT"},
        {vmp312::Error::BadModulus,"BAD_MODULUS"},{vmp312::Error::HwidIsTooLong,"HWID_IS_TOO_LONG"},
        {vmp312::Error::MalformedSerial,"MALFORMED_SERIAL"},{vmp312::Error::ChecksumMismatch,"CHECKSUM_MISMATCH"},
        {vmp312::Error::ProductCodeMismatch,"PRODUCT_CODE_MISMATCH"},{vmp312::Error::BadPublicExponent,"BAD_PUBLIC_EXPONENT"},
        {vmp312::Error::HwidMismatch,"HWID_MISMATCH"},{vmp312::Error::SerialExpired,"SERIAL_EXPIRED"},
        {vmp312::Error::RunningTimeOver,"RUNNING_TIME_OVER"},{vmp312::Error::MaxBuildExpired,"MAX_BUILD_EXPIRED"},
        {vmp312::Error::SerialBlacklisted,"SERIAL_BLACKLISTED"},{vmp312::Error::BadActivationRequest,"BAD_ACTIVATION_REQUEST"},
        {vmp312::Error::BadActivationResponse,"BAD_ACTIVATION_RESPONSE"},{vmp312::Error::ActivationCodeRejected,"ACTIVATION_CODE_REJECTED"},
        {vmp312::Error::BadConfig,"BAD_CONFIG"}
    }};
    for (const auto& e : errs) check(std::string(vmp312::errorName(e.first)) == e.second, "error name table");
    const std::array<const char*, 11> names = {{
        "ACTIVATION_OK","ACTIVATION_SMALL_BUFFER","ACTIVATION_NO_CONNECTION","ACTIVATION_BAD_REPLY","ACTIVATION_BANNED",
        "ACTIVATION_CORRUPTED","ACTIVATION_BAD_CODE","ACTIVATION_ALREADY_USED","ACTIVATION_SERIAL_UNKNOWN","ACTIVATION_EXPIRED","ACTIVATION_NOT_AVAILABLE"
    }};
    for (int i = 0; i < 11; ++i)
        check(std::string(vmp312::activationStatusName(static_cast<vmp312::ActivationStatus>(i))) == names[static_cast<std::size_t>(i)], "activation status name table");
}
void corpusVariants() {
    const vmp312::LicenseManagerConfig e4 = vmp312::parseLicenseManagerXml(xmlC2E04());
    check(e4.populated && e4.productCode == "MYepA12Fxaw=" && e4.bits == 2048, "C2E04 config attributes");
    check(e4.licenses.size() == 2u && e4.licenses[0].blocked && !e4.licenses[1].blocked, "C2E04 blocked states");
    check(e4.licenses[0].serialNumber == kSerialBlocked && e4.licenses[1].serialNumber == kSerialOpen, "C2E04 real serial numbers");
    const vmp312::LicenseManagerConfig e3 = vmp312::parseLicenseManagerXml(xmlC2E03());
    check(e3.populated && e3.productCode == "H2CL9eqdO+w=" && e3.bits == 2048 && e3.licenses.empty(), "C2E03 config attributes");
    const std::string b15 = "<LicenseManager ProductCode=\"MYepA12Fxaw=\" Algorithm=\"RSA\" Bits=\"2048\" PublicExp=\"AAEAAQ==\" PrivateExp=\"AA==\" Modulus=\"AA==\" />";
    const vmp312::LicenseManagerConfig c15 = vmp312::parseLicenseManagerXml(b15);
    check(c15.populated && c15.bits == 2048 && c15.modulus == "AA==", "C2B15 empty key variant");
    const std::string a22 = "<LicenseManager ProductCode=\"MYepA12Fxaw=\" Algorithm=\"RSA\" Bits=\"0\" PublicExp=\"AAEAAQ==\" PrivateExp=\"AA==\" Modulus=\"AA==\">";
    const vmp312::LicenseManagerConfig c22 = vmp312::parseLicenseManagerXml(a22);
    check(c22.populated && c22.bits == 0 && c22.modulus == "AA==", "C2A22 bits=0 variant");
    const vmp312::LicenseManagerConfig empty = vmp312::parseLicenseManagerXml("<LicenseManager />");
    check(!empty.populated && empty.licenses.empty(), "C2B08 empty manager variant");
    const vmp312::LicenseSummary sum = vmp312::summarizeLicense(e4);
    check(sum.productCodeBytes == 8u && sum.modulusBytes == 256u && sum.blockedCount == 1u && sum.errors.empty(), "C2E04 license summary");
}
void iniVariant() {
    const std::string ini = std::string("[LicenseManager]\nProductCode=MYepA12Fxaw=\nAlgorithm=RSA\nBits=2048\nPublicExp=AAEAAQ==\nPrivateExp=") +
        kPrivMy + "\nModulus=" + kModMy + "\nBlackList=" + kBlackList + "\n";
    const char* path = "s41_license.ini";
    {
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        out << ini;
    }
    const vmp312::LicenseManagerConfig cfg = vmp312::loadLicenseIniFile(path);
    std::remove(path);
    check(cfg.populated && cfg.productCode == "MYepA12Fxaw=" && cfg.bits == 2048, "INI license config parse");
    check(cfg.modulus == kModMy && cfg.privateExp == kPrivMy && cfg.blackList == kBlackList, "INI license key fields");
}
void productParamsBranch() {
    vmp312::ProductInfo p;
    p.algorithm = vmp312::kAlgorithmRsa;
    p.nBits = 2048;
    p.modulus = *vmp312::base64DecodeStrict(kModMy);
    p.privateExponent = *vmp312::base64DecodeStrict(kPrivMy);
    p.productCode = *vmp312::base64DecodeStrict("MYepA12Fxaw=");
    const std::string enc = s41::makeProductParams(p);
    const auto back = s41::parseProductParams(enc);
    check(back.has_value(), "vmp-lm-product export decodes");
    if (back) {
        check(back->algorithm == vmp312::kAlgorithmRsa && back->nBits == 2048u, "vmp-lm-product algorithm/bits");
        check(back->privateExponent == p.privateExponent && back->modulus == p.modulus, "vmp-lm-product exp/mod round trip");
        check(back->productCode == p.productCode && back->productCode.size() == 8u, "vmp-lm-product 8-byte product code");
        const vmp312::SerialInfo src = fixtureInfo(vmp312::HasUserName | vmp312::HasEmail);
        std::string serial;
        check(vmp312::generateSerial(*back, src, serial, 0x123456789ABCDEF0ULL) == vmp312::Error::AllRight, "vmp-lm-product key generates serial");
        vmp312::SerialInfo got;
        check(vmp312::validateSerial(serial, verifyKey(kModMy), p.productCode, &got) == vmp312::Error::AllRight, "vmp-lm-product serial validates");
        check(got.userName == "John Doe" && got.email == "john@doe.com", "vmp-lm-product serial fields");
    } else {
        check(false, "vmp-lm-product algorithm/bits");
        check(false, "vmp-lm-product exp/mod round trip");
        check(false, "vmp-lm-product 8-byte product code");
        check(false, "vmp-lm-product key generates serial");
        check(false, "vmp-lm-product serial validates");
        check(false, "vmp-lm-product serial fields");
    }
    std::string bad = enc;
    const std::size_t mid = bad.size() / 2u;
    if (mid < bad.size()) bad[mid] = (bad[mid] == 'A') ? 'B' : 'A';
    check(!s41::parseProductParams(bad).has_value(), "vmp-lm-product tampered blob rejected");
}
void absentFields() {
    const s41::ConfigExt ext = s41::parseExt(xmlC2E04());
    check(ext.base.populated && ext.entries.size() == 2u, "extended parse keeps base config");
    check(ext.activationServer.empty() && ext.licenseDataFileName.empty() && ext.hwid.empty(), "named-absent fields default empty on real fixture");
    check(ext.entries[0].comments.empty(), "named-absent Comments default empty on real fixture");
    const std::string schema = "<LicenseManager ActivationServer=\"\" HWID=\"\" LicenseDataFileName=\"\"><License Comments=\"\" /></LicenseManager>";
    const s41::ConfigExt se = s41::parseExt(schema);
    check(se.entries.size() == 1u, "named-absent attribute recognition");
    const std::string tag = "<LicenseManager ProductCode=\"MYepA12Fxaw=\" LicenseData=\"\" />";
    check(s41::attrOf(tag, "ProductCode") == std::string("MYepA12Fxaw=") &&
          !s41::attrOf(tag, "ActivationServer") &&
          !s41::attrOf(tag, "HWID") &&
          !s41::attrOf(tag, "LicenseDataFileName"), "named-absent literals absent on real schema");
}
}
int main() {
    realSerials();
    checksumKat();
    allFlagCombos();
    secondRealKey();
    stateFlags();
    activationCodecs();
    nameTables();
    corpusVariants();
    iniVariant();
    productParamsBranch();
    absentFields();
    std::cout << "S41 checks=" << checks << " failures=" << failures << '\n';
    return failures == 0 ? 0 : 1;
}
