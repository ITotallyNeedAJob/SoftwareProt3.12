#include "deobfuscate.hpp"
namespace s19 {
namespace {
r008::u32 get32(const r008::u8* p) {
    r008::u32 v = 0u;
    for (r008::u32 i = 0u; i < 4u; ++i) v |= static_cast<r008::u32>(p[i]) << (8u * i);
    return v;
}
r008::u64 get64(const r008::u8* p) {
    r008::u64 v = 0u;
    for (r008::u32 i = 0u; i < 8u; ++i) v |= static_cast<r008::u64>(p[i]) << (8u * i);
    return v;
}
}
DeobResult deobfuscate(const std::vector<r008::u8>& bytes, bool encrypted, r008::u32 seed) {
    DeobResult result{};
    result.ok = false;
    result.rejected_offset = 0u;
    std::vector<r008::u8> plain;
    if (encrypted) {
        if (bytes.empty() || (bytes.size() % 8u) != 0u) return result;
        r008::FeistelKey key{};
        r008::Lcg lcg{seed};
        for (r008::u8 i = 0u; i < 8u; ++i) key.nonce[i] = static_cast<r008::u8>(r008::lcg_next(lcg));
        key.seed = static_cast<r008::u32>(r008::lcg_next(lcg)) | (static_cast<r008::u32>(r008::lcg_next(lcg)) << 15u);
        key.step = static_cast<r008::u32>(r008::lcg_next(lcg)) | (static_cast<r008::u32>(r008::lcg_next(lcg)) << 15u);
        r008::KeySchedule ks{};
        r008::key_schedule_init(ks, key);
        plain.resize(bytes.size());
        for (std::size_t b = 0u; b < bytes.size(); b += 8u) {
            const r008::u64 word = get64(bytes.data() + b);
            const r008::u64 dec = r008::feistel_decrypt(word, ks);
            for (r008::u32 i = 0u; i < 8u; ++i)
                plain[b + i] = static_cast<r008::u8>(dec >> (8u * i));
        }
    } else {
        plain = bytes;
    }
    if (plain.empty() || (plain.size() % r008::kBcRecordSize) != 0u) return result;
    const std::size_t count = plain.size() / r008::kBcRecordSize;
    for (std::size_t i = 0u; i < count; ++i) {
        const r008::u8* rec = plain.data() + i * r008::kBcRecordSize;
        if (rec[r008::kBcOffMarker] != r008::kBcMarker) {
            result.rejected_offset = i * r008::kBcRecordSize + r008::kBcOffMarker;
            return result;
        }
        DecodedRecord d{};
        d.command_id = get32(rec + r008::kBcOffCmd);
        d.subtype = get32(rec + r008::kBcOffSub);
        d.reg = rec[r008::kBcOffReg];
        d.immediate = (d.subtype == 1u) ? get64(rec + r008::kBcOffImm64)
                                        : static_cast<r008::u64>(rec[r008::kBcOffImm64Byte]);
        d.link = get64(rec + r008::kBcOffLink);
        result.records.push_back(d);
    }
    result.ok = true;
    return result;
}
}
