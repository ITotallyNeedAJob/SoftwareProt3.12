#include <string>
#include "keygen.hpp"
#include <iostream>
namespace vmp312 {
int runKeygenSelftest(std::ostream& out) {
    int failures = 0;
    const auto check = [&](bool ok, const char* what) {
        out << (ok ? "PASS " : "FAIL ") << what << '\n';
        if (!ok) ++failures;
    };
    const auto hexBytes = [](std::string_view h) {
        std::vector<std::uint8_t> v;
        const auto nib = [](char c) -> std::uint8_t {
            if (c >= '0' && c <= '9') return static_cast<std::uint8_t>(c - '0');
            if (c >= 'a' && c <= 'f') return static_cast<std::uint8_t>(c - 'a' + 10);
            if (c >= 'A' && c <= 'F') return static_cast<std::uint8_t>(c - 'A' + 10);
            return 0u;
        };
        for (std::size_t i = 0; i + 1u < h.size(); i += 2u)
            v.push_back(static_cast<std::uint8_t>((nib(h[i]) << 4) | nib(h[i + 1u])));
        return v;
    };
    const auto toHex = [](const std::vector<std::uint8_t>& v) {
        static const char* digits = "0123456789abcdef";
        std::string s;
        s.reserve(v.size() * 2u);
        for (std::uint8_t b : v) {
            s.push_back(digits[b >> 4]);
            s.push_back(digits[b & 0x0Fu]);
        }
        return s;
    };
    check(sha1Hex(bytesOf("abc")) == "a9993e364706816aba3e25717850c26c9cd0d89d",
          "sha1(abc) known answer");
    const std::string fixtureBodyHex =
        "010102084a6f686e20446f65030c6a6f686e40646f652e636f6d073187a9035d85c5ac";
    const std::vector<std::uint8_t> fixtureBody = hexBytes(fixtureBodyHex);
    check(sha1Hex(fixtureBody).substr(0, 8) == "6ffc7cb0",
          "sample serial body SHA-1 prefix 6ffc7cb0");
    check(toHex(serialChecksum(fixtureBody)) == "b07cfc6f",
          "reversed SHA-1 prefix b07cfc6f (offline KAT)");
    const std::vector<std::uint8_t> b64src = {0x00u, 0x01u, 0x00u, 0x01u};
    check(base64Encode(b64src, false) == "AAEAAQ==", "base64 encode AAEAAQ==");
    check(base64Decode("AA\nEA AQ==") == b64src, "tolerant base64 skips junk");
    check(base64DecodeStrict("AAEAAQ==") == b64src, "strict base64 accepts canonical");
    check(!base64DecodeStrict("AAEAAQ="), "strict base64 rejects bad padding");
    check(!base64DecodeStrict("AA!AAQ=="), "strict base64 rejects bad charset");
    const std::vector<std::uint8_t> sampleCode = hexBytes("3187a9035d85c5ac");
    ProductInfo product;
    product.algorithm = kAlgorithmRsa;
    product.nBits = 1024;
    product.productCode = sampleCode;
    product.modulus = hexBytes(
        "9931b0ca33d2908ddeddff8f5b340a78f7e2428e3f6875190a970eb45e21a8afa2"
        "4f004696f64f70700d87009f09db966ba0d534358b23f31dc49eb2312a6cd131f"
        "80bb81913654fc8441ab96806f64cdfc95c34c6a5a2e8f231d4074397ced33312"
        "f866494effca4ec866016232a2c17332d5c35369de71ca997fcf45c281d9");
    product.privateExponent = hexBytes(
        "014c1d6e28f0308f3302f8461384a64e0df35992f0d086a556a49ed8422fd0c8e"
        "3fbfd499bbfac3e8c8460cf4d897cd59245c36874c79fdf50323911d33ec3bb2"
        "268d5a7fbfbf203cefc791e7f2f9dd6e37c5a875d7ba7752aa533f09ee1ee58f"
        "08d051b3cb6fe6569f0e0d395466354faa101f9f72c579694b764d3b790db8d");
    SerialInfo sample;
    sample.flags = HasUserName | HasEmail;
    sample.userName = "John Doe";
    sample.email = "john@doe.com";
    std::vector<std::uint8_t> sampleBody;
    check(buildSerialBody(product, sample, sampleBody) == Error::AllRight,
          "buildSerialBody returns ALL_RIGHT");
    check(toHex(std::vector<std::uint8_t>(sampleBody.begin(),
               sampleBody.end() - 5u)) == fixtureBodyHex,
          "TLV body matches sample manifest bytes");
    check(toHex(std::vector<std::uint8_t>(sampleBody.end() - 4u,
               sampleBody.end())) == "b07cfc6f",
          "END checksum matches sample manifest");
    const std::string realModB64 =
        "rnK4CvdHf4d3DTtS7B7Fyu5kzT16BTWlecKTZcjw5Ji9BTLfhjgIxSyY6uqD2wNxd+"
        "qTzNY4PHvAf8lwxsLE9ir7sDhrDgzLp5PR5EW5nuZgHC+QKpXoaXH9Q73i6KcfDOUS"
        "HquQmRNtDHqyublT9/yv1pLuA+mCC+/gWZhgdAGZbwA0Ek61mGH1YFOUY+qLGyiJwG"
        "SMBXDWgEAm36wUHyTjZhN2003JuJwtpT8IWKiR5sy+vNQdtj+QEeyADbTFuYv5RHXU"
        "kUVvc0RUXecFLAQuE/1i1AJDAd5s4oDKUizZ10nCsHawSnHn4pgdQFzvhxnNTEVcjh"
        "cWMW0+/Zvfhw==";
    const std::string realSerial =
        "IOtjdo0yTQFhExs0hoDu7Y6O3jQgsJqSu2eytTmlsFI1+XJdPXdhRJmSkqzld/RSGes"
        "7wqxmxtFQUakrHxkAruXPgOPRZX1Mr/d717LlpDW1DvJJ7ndD/fAziYcKGiQ1HfWjwX"
        "WAzjM/A1zT0X333E8zCYmGrWHPC0u94UqjabJ2EF4Wu5K+6zZX8Gy+msV8BarrW1VdG"
        "CcEIMA/wVD5t1nrhU4PMAsqzZHkmXuH9RT8AWCBz2n1RWqnk3YOCNFJ8Oywi7YBjVny"
        "zTTHTOojBXo77xmMFoncxUoUzFA6P5653KK14nZ2A4yXb4t2Ia5XOFMcfEQ4HOfLK9d"
        "nD2BeGA==";
    const auto realMod = base64DecodeStrict(realModB64);
    check(realMod && realMod->size() == 256u, "real fixture modulus is 2048 bits");
    VerifyKey realKey;
    realKey.nBits = 2048;
    realKey.modulus = realMod ? *realMod : std::vector<std::uint8_t>{};
    realKey.publicExponent = hexBytes("010001");
    SerialInfo realParsed;
    check(validateSerial(realSerial, realKey, sampleCode, &realParsed) ==
              Error::AllRight,
          "real VMProtect serial validates (offline RSA public op)");
    check(realParsed.userName == "John Doe" && realParsed.email == "john@doe.com" &&
              realParsed.flags == (HasUserName | HasEmail),
          "real serial fields decode to John Doe / john@doe.com");
    std::string tamperedReal = realSerial;
    tamperedReal[0] = (tamperedReal[0] == 'A') ? 'B' : 'A';
    check(validateSerial(tamperedReal, realKey, sampleCode, nullptr) !=
              Error::AllRight,
          "tampered real serial rejected");
    VerifyKey key;
    key.nBits = product.nBits;
    key.modulus = product.modulus;
    key.publicExponent = hexBytes("010001");
    SerialInfo info;
    info.flags = HasUserName | HasEmail | HasHardwareId | HasExpDate |
                 HasTimeLimit | HasUserData | HasMaxBuildDate;
    info.userName = "John Doe";
    info.email = "john@doe.com";
    info.hardwareId = "AQIDBAUGBwg=";
    info.expDate = makeDate(2027, 12, 31);
    info.timeLimit = 120;
    info.userData = {0xDEu, 0xADu, 0xBEu, 0xEFu};
    info.maxBuildDate = makeDate(2026, 11, 22);
    std::string serial;
    check(generateSerial(product, info, serial, 0x123456789ABCDEF0ULL) ==
              Error::AllRight,
          "generateSerial returns ALL_RIGHT");
    check(!serial.empty(), "serial is non-empty");
    std::size_t maxLine = 0, line = 0;
    for (char c : serial) {
        if (c == '\n') {
            maxLine = maxLine > line ? maxLine : line;
            line = 0;
        } else {
            ++line;
        }
    }
    maxLine = maxLine > line ? maxLine : line;
    check(maxLine <= 76u, "base64 line length <= 76");
    SerialInfo parsed;
    check(validateSerial(serial, key, sampleCode, &parsed) == Error::AllRight,
          "validateSerial round trip");
    check(parsed.userName == info.userName, "user name survives round trip");
    check(parsed.email == info.email, "email survives round trip");
    check(parsed.hardwareId == info.hardwareId, "HWID survives round trip");
    check(parsed.expDate == info.expDate, "exp date survives round trip");
    check(parsed.timeLimit == info.timeLimit, "time limit survives round trip");
    check(parsed.userData == info.userData, "user data survives round trip");
    check(parsed.maxBuildDate == info.maxBuildDate, "max build survives round trip");
    check(parsed.flags == info.flags, "flags survive round trip");
    std::vector<std::uint8_t> wrongCode = sampleCode;
    wrongCode[0] ^= 0xFFu;
    check(validateSerial(serial, key, wrongCode, nullptr) ==
              Error::ProductCodeMismatch,
          "wrong product code rejected");
    std::string corrupted = serial;
    corrupted[0] = (corrupted[0] == 'A') ? 'B' : 'A';
    check(validateSerial(corrupted, key, sampleCode, nullptr) != Error::AllRight,
          "corrupted serial rejected");
    check(validateSerial("!!!not-base64!!!", key, sampleCode, nullptr) ==
              Error::MalformedSerial,
          "non-base64 input rejected");
    check(decodeHwid("AQIDBAUGBwg=") && decodeHwid("AQIDBAUGBwg=")->size() == 8u,
          "HWID decodes to 8 bytes");
    check(!decodeHwid("AQIDBAUGBw"), "HWID with non-multiple-of-4 decode rejected");
    check(hwidEquals("AQIDBAUGBwg=", "AQ\nIDBAUGBwg=="), "HWID text equivalence");
    StateContext ctx;
    ctx.todayPacked = makeDate(2028, 1, 1);
    ctx.buildPacked = makeDate(2027, 1, 1);
    ctx.runningMinutesUsed = 121;
    ctx.currentHwid = hexBytes("0102030405060709");
    ctx.blacklistedSerials.push_back("blocked-serial");
    const std::uint32_t state = evaluateSerialState(info, ctx, "blocked-serial");
    const std::uint32_t expectedState =
        SERIAL_STATE_FLAG_DATE_EXPIRED | SERIAL_STATE_FLAG_MAX_BUILD_EXPIRED |
        SERIAL_STATE_FLAG_RUNNING_TIME_OVER | SERIAL_STATE_FLAG_BAD_HWID |
        SERIAL_STATE_FLAG_BLACKLISTED;
    check(state == expectedState, "serial state flags from runtime context");
    check(decodeStateFlags(expectedState).size() == 5u,
          "serial state flag decoder");
    const std::string fixtureXml =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?><Document Version=\"1.0\">"
        "<LicenseManager ProductCode=\"MYepA12Fxaw=\" LicenseData=\"\" "
        "Algorithm=\"RSA\" Bits=\"2048\" PublicExp=\"AAEAAQ==\" "
        "PrivateExp=\"AA==\" Modulus=\"AA==\" BlackList=\"AA==\">"
        "<License Date=\"2010-04-15\" CustomerName=\"John Doe\" "
        "CustomerEmail=\"john@doe.com\" OrderRef=\"\" "
        "SerialNumber=\"AAEAAQ==\" Blocked=\"true\" />"
        "<License Date=\"2010-04-15\" CustomerName=\"Jane Roe\" "
        "CustomerEmail=\"jane@doe.com\" OrderRef=\"X\" "
        "SerialNumber=\"AAEAAQ==\" Blocked=\"false\" />"
        "</LicenseManager></Document>";
    const LicenseManagerConfig cfg = parseLicenseManagerXml(fixtureXml);
    check(cfg.populated && cfg.productCode == "MYepA12Fxaw=" && cfg.bits == 2048,
          "LicenseManager XML attributes parsed");
    check(cfg.licenses.size() == 2u && cfg.licenses[0].blocked &&
              !cfg.licenses[1].blocked,
          "License children parsed with Blocked states");
    const LicenseSummary summary = summarizeLicense(cfg);
    check(summary.productCodeBytes == kProductCodeSize && summary.blockedCount == 1u &&
              summary.errors.empty(),
          "license summary validates product code and counts blocks");
    ActivationRequest request;
    request.code = "ACT-1234";
    request.hwid = "AQIDBAUGBwg=";
    const std::string reqText = makeOfflineActivationString(request);
    const auto parsedReq = parseOfflineActivationString(reqText);
    check(parsedReq && parsedReq->code == request.code &&
              hwidEquals(parsedReq->hwid, request.hwid),
          "offline activation request round trip");
    ActivationAuthority authority;
    authority.product = product;
    authority.allowedCodes.push_back("ACT-1234");
    ActivationResponse response;
    check(authority.issue(request, response, 0x123456789ABCDEF0ULL) ==
              Error::AllRight,
          "activation authority issues response");
    const std::string respText = makeOfflineActivationResponseString(response);
    const auto parsedResp = parseOfflineActivationResponseString(respText);
    check(parsedResp && parsedResp->status == 0u &&
              parsedResp->serial == response.serial,
          "offline activation response round trip");
    ActivationClient client;
    client.key = key;
    client.expectedProductCode = sampleCode;
    client.currentHwid = hexBytes("0102030405060708");
    if (parsedResp) {
        std::string redeemed;
        SerialInfo activated;
        check(client.redeem(*parsedResp, redeemed, &activated) == Error::AllRight,
              "activation client redeems serial");
        check(hwidEquals(activated.hardwareId, request.hwid),
              "issued serial is HWID-locked to request");
        check(validateSerial(redeemed, key, sampleCode, nullptr) == Error::AllRight,
              "redeemed serial validates");
    } else {
        check(false, "activation client redeems serial");
        check(false, "issued serial is HWID-locked to request");
        check(false, "redeemed serial validates");
    }
    ActivationRequest badRequest = request;
    badRequest.code = "NOPE";
    ActivationResponse ignored;
    check(authority.issue(badRequest, ignored) == Error::ActivationCodeRejected,
          "unknown activation code rejected");
    std::string tampered = respText;
    const std::size_t mid = tampered.size() / 2u;
    if (mid < tampered.size())
        tampered[mid] = (tampered[mid] == 'A') ? 'B' : 'A';
    const auto tamperedResp = parseOfflineActivationResponseString(tampered);
    check(!tamperedResp || client.redeem(*tamperedResp, serial, nullptr) != Error::AllRight,
          "tampered activation response rejected");
    check(std::string(errorName(Error::BadModulus)) == "BAD_MODULUS",
          "DLL error name mapping");
    check(std::string(activationStatusName(ActivationStatus::BadCode)) ==
              "ACTIVATION_BAD_CODE",
          "activation status name mapping");
    if (failures == 0) out << "SELFTEST PASS\n";
    else out << "SELFTEST FAIL: " << failures << '\n';
    return failures;
}
}
