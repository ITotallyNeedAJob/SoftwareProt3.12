#include "s41_ext.hpp"
#include <cstdlib>
#include <string>
namespace s41 {
std::optional<std::string> attrOf(std::string_view tag, std::string_view name) {
    const std::string needle = std::string(name) + "=\"";
    const std::size_t p = tag.find(needle);
    if (p == std::string_view::npos) return std::nullopt;
    const std::size_t q = p + needle.size();
    const std::size_t e = tag.find('"', q);
    if (e == std::string_view::npos) return std::nullopt;
    return std::string(tag.substr(q, e - q));
}
ConfigExt parseExt(std::string_view xml) {
    ConfigExt out;
    out.base = vmp312::parseLicenseManagerXml(xml);
    const std::size_t m = xml.find("<LicenseManager");
    if (m == std::string_view::npos) return out;
    const std::size_t me = xml.find('>', m);
    if (me == std::string_view::npos) return out;
    const std::string_view tag = xml.substr(m, me - m + 1u);
    if (const auto v = attrOf(tag, "ActivationServer")) out.activationServer = *v;
    if (const auto v = attrOf(tag, "LicenseDataFileName")) out.licenseDataFileName = *v;
    if (const auto v = attrOf(tag, "HWID")) out.hwid = *v;
    std::size_t search = me + 1u;
    std::size_t idx = 0;
    while (search < xml.size()) {
        const std::size_t lp = xml.find("<License", search);
        if (lp == std::string_view::npos) break;
        const std::size_t le = xml.find('>', lp);
        if (le == std::string_view::npos) break;
        if (lp + 8u < xml.size()) {
            const char c = xml[lp + 8u];
            if (c != ' ' && c != '\t' && c != '\r' && c != '\n' &&
                c != '/' && c != '>') {
                search = le + 1u;
                continue;
            }
        }
        LicenseEntryExt entry;
        if (idx < out.base.licenses.size()) entry.base = out.base.licenses[idx];
        if (const auto v = attrOf(xml.substr(lp, le - lp + 1u), "Comments"))
            entry.comments = *v;
        out.entries.push_back(entry);
        ++idx;
        search = le + 1u;
    }
    return out;
}
std::string makeProductParams(const vmp312::ProductInfo& product) {
    const std::string xml = std::string("<vmp-lm-product algorithm=\"RSA\" bits=\"") +
        std::to_string(product.nBits) + "\" exp=\"" +
        vmp312::base64Encode(product.privateExponent, false) + "\" mod=\"" +
        vmp312::base64Encode(product.modulus, false) + "\" product=\"" +
        vmp312::base64Encode(product.productCode, false) + "\"/>";
    return vmp312::base64Encode(vmp312::bytesOf(xml), false);
}
std::optional<vmp312::ProductInfo> parseProductParams(std::string_view text) {
    std::string xml;
    if (text.find("<vmp-lm-product") != std::string_view::npos) {
        xml = std::string(text);
    } else {
        const auto decoded = vmp312::base64DecodeStrict(text);
        if (!decoded) return std::nullopt;
        xml.assign(decoded->begin(), decoded->end());
    }
    const std::size_t p = xml.find("<vmp-lm-product");
    if (p == std::string::npos) return std::nullopt;
    const std::size_t e = xml.find('>', p);
    if (e == std::string::npos) return std::nullopt;
    const std::string_view tag = std::string_view(xml).substr(p, e - p + 1u);
    const auto algo = attrOf(tag, "algorithm");
    const auto bits = attrOf(tag, "bits");
    const auto exp = attrOf(tag, "exp");
    const auto mod = attrOf(tag, "mod");
    const auto product = attrOf(tag, "product");
    if (!algo || *algo != "RSA" || !bits || !exp || !mod || !product) return std::nullopt;
    const int n = std::atoi(bits->c_str());
    if (n <= 0) return std::nullopt;
    const auto ex = vmp312::base64DecodeStrict(*exp);
    const auto mo = vmp312::base64DecodeStrict(*mod);
    const auto pc = vmp312::base64DecodeStrict(*product);
    if (!ex || !mo || !pc || pc->size() != vmp312::kProductCodeSize) return std::nullopt;
    vmp312::ProductInfo out;
    out.algorithm = vmp312::kAlgorithmRsa;
    out.nBits = static_cast<std::size_t>(n);
    out.privateExponent = *ex;
    out.modulus = *mo;
    out.productCode = *pc;
    return out;
}
}
