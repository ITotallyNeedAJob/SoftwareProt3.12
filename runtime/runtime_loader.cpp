#include <string>
#include "runtime_loader.hpp"
#include <cstring>
#include <limits>
namespace vmp312 {
namespace loader {
const std::uint8_t kEvPeSignature[] = {
    0x50,0x45,0x00,0x00,0x4c,0x01,0x0a,0x00
};
const std::size_t kEvPeSignatureLen = sizeof(kEvPeSignature);
const std::uint8_t kEvSectionText[] = {
    0x2e,0x74,0x65,0x78,0x74,0x00,0x00,0x00,
    0x11,0x5d,0xa3,0x00,0x00,0x10,0x00,0x00
};
const std::size_t kEvSectionTextLen = sizeof(kEvSectionText);
const std::uint8_t kEvImportDesc[] = {
    0x64,0x46,0x42,0x05,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x7e,0xf4,0x3c,0x03,
    0x00,0x90,0xd0,0x02
};
const std::size_t kEvImportDescLen = sizeof(kEvImportDesc);
const std::uint8_t kEvImportNull[] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00
};
const std::size_t kEvImportNullLen = sizeof(kEvImportNull);
const std::uint8_t kEvOrdinalWs2[] = {0x65,0x00,0x00,0x80,0x00,0x00,0x00,0x00};
const std::size_t kEvOrdinalWs2Len = sizeof(kEvOrdinalWs2);
const std::uint8_t kEvOrdinalOle[] = {0x02,0x00,0x00,0x80,0x00,0x00,0x00,0x00};
const std::size_t kEvOrdinalOleLen = sizeof(kEvOrdinalOle);
const std::uint8_t kEvIatDisk[] = {
    0x5e,0xd9,0xfd,0x02,0x00,0x00,0x00,0x00,
    0x1c,0xea,0xfd,0x02,0x00,0x00,0x00,0x00
};
const std::size_t kEvIatDiskLen = sizeof(kEvIatDisk);
const std::uint8_t kEvIatRuntime[] = {
    0x70,0x49,0xdb,0x70,0x00,0x00,0x00,0x00,
    0xc0,0x51,0x55,0x75,0x00,0x00,0x00,0x00
};
const std::size_t kEvIatRuntimeLen = sizeof(kEvIatRuntime);
const std::uint8_t kEvHiddenTail0[] = {
    0x66,0x40,0xd4,0x02,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80
};
const std::size_t kEvHiddenTail0Len = sizeof(kEvHiddenTail0);
const std::uint8_t kEvHiddenTail1[] = {
    0xc0,0x02,0x80,0x00,0x40,0xd6,0xee,0x75,
    0x40,0x26,0xf0,0x75,0x80,0x67,0xee,0x75,
    0xa0,0xdb,0x68,0x77,0xb0,0x41,0xee,0x75,
    0x30,0xba,0xef,0x75
};
const std::size_t kEvHiddenTail1Len = sizeof(kEvHiddenTail1);
const std::uint8_t kEvHiddenName[] = {
    0x00,0x00,0x47,0x65,0x74,0x53,0x79,0x73,
    0x74,0x65,0x6d,0x54,0x69,0x6d,0x65,0x41,
    0x73,0x46,0x69,0x6c,0x65,0x54,0x69,0x6d,
    0x65,0x00
};
const std::size_t kEvHiddenNameLen = sizeof(kEvHiddenName);
const std::uint8_t kEvTlsDir[] = {
    0x64,0x90,0x4c,0x03,0x70,0x90,0x4c,0x03,
    0xd4,0x86,0x5e,0x02,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x30,0x00
};
const std::size_t kEvTlsDirLen = sizeof(kEvTlsDir);
const std::uint8_t kEvTlsRaw[] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x80
};
const std::size_t kEvTlsRawLen = sizeof(kEvTlsRaw);
const std::uint8_t kEvRelocBlock[] = {
    0x00,0x90,0xd0,0x02,0x0c,0x00,0x00,0x00,
    0x70,0x30,0x00,0x00
};
const std::size_t kEvRelocBlockLen = sizeof(kEvRelocBlock);
const std::uint8_t kEvEntryStub[] = {
    0x57,0x9c,0xbf,0x1e,0x51,0x37,0x9d,0x66,
    0xf7,0xdf,0xe8,0xb7,0x7d,0x0e,0xff,0x48,
    0xc7,0x44,0x24,0x00,0x0b,0xa5,0xb6,0xa2
};
const std::size_t kEvEntryStubLen = sizeof(kEvEntryStub);
const std::uint8_t kEvDispatch[] = {
    0x0f,0xb6,0x44,0x25,0xfa,0x83,0xd5,0xfa,
    0xf7,0x5c,0x24,0x0c,0x87,0x4c,0x24,0x04,
    0x81,0xc1,0x7e,0x4a,0x01,0x00,0xff,0xe1
};
const std::size_t kEvDispatchLen = sizeof(kEvDispatch);
const std::uint8_t kEvLookup[] = {
    0x0f,0xb6,0x84,0x34,0x89,0xb8,0xe1,0xa5,
    0x48,0x99,0x44,0x0f,0xbe,0xe8,0x43,0x8b,
    0x44,0x07,0xe1,0x0f,0xbe,0xbc,0x34,0x8c,
    0xb8,0xe1,0xa5,0x4c,0x87,0x84,0x34,0x85,
    0xb8,0xe1,0xa5
};
const std::size_t kEvLookupLen = sizeof(kEvLookup);
const std::uint8_t kEvLookupFold[] = {
    0x8d,0x86,0x9a,0x24,0x1b,0xf8,0x4d,0x8d,
    0xbc,0x07,0xe2,0x93,0xc6,0xad
};
const std::size_t kEvLookupFoldLen = sizeof(kEvLookupFold);
const std::uint8_t kEvLookupMagic[] = {
    0xc7,0x84,0x34,0x80,0xb8,0xe1,0xa5,0x3e,
    0x4f,0xb1,0xbd,0xff
};
const std::size_t kEvLookupMagicLen = sizeof(kEvLookupMagic);
const std::uint8_t kEvRekey[] = {
    0x8d,0x9c,0x51,0x25,0x43,0x0f,0x98,0x41,
    0x33,0xc3,0x44,0x09,0x6c,0x14,0x08
};
const std::size_t kEvRekeyLen = sizeof(kEvRekey);
const std::uint8_t kEvSbb[] = {0x81,0xdb,0x1a,0xd1,0xa3,0x1d};
const std::size_t kEvSbbLen = sizeof(kEvSbb);
const std::uint8_t kEvSetno[] = {0x0f,0x91,0xc3};
const std::size_t kEvSetnoLen = sizeof(kEvSetno);
namespace {
bool in_bounds(std::uint32_t rva, std::size_t n, std::size_t total) {
    return static_cast<std::size_t>(rva) <= total &&
           n <= total - static_cast<std::size_t>(rva);
}
std::uint32_t load_u32(const std::uint8_t* p) {
    return static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) |
           (static_cast<std::uint32_t>(p[3]) << 24);
}
std::uint16_t load_u16(const std::uint8_t* p) {
    return static_cast<std::uint16_t>(static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8));
}
void store_u32(std::uint8_t* p, std::uint32_t v) {
    p[0] = static_cast<std::uint8_t>(v);
    p[1] = static_cast<std::uint8_t>(v >> 8);
    p[2] = static_cast<std::uint8_t>(v >> 16);
    p[3] = static_cast<std::uint8_t>(v >> 24);
}
bool bytes_equal(const std::uint8_t* image, std::size_t image_size,
                 std::uint32_t rva, const std::uint8_t* expected,
                 std::size_t n) {
    if (!in_bounds(rva, n, image_size)) return false;
    return std::memcmp(image + rva, expected, n) == 0;
}
bool read_ascii(const std::uint8_t* image, std::size_t image_size,
                std::uint32_t rva, std::string* out) {
    if (!in_bounds(rva, 1u, image_size)) return false;
    std::string s;
    std::uint32_t p = rva;
    const std::uint32_t limit = static_cast<std::uint32_t>(image_size);
    while (p < limit && image[p] != 0u) {
        s.push_back(static_cast<char>(image[p]));
        ++p;
    }
    if (p >= limit) return false;
    *out = s;
    return true;
}
void fail(std::string* err, const char* msg) {
    if (err != nullptr) *err = msg;
}
}
bool image_read(const std::uint8_t* image, std::size_t image_size,
                std::uint32_t rva, void* dst, std::size_t n) {
    if (image == nullptr || dst == nullptr || !in_bounds(rva, n, image_size))
        return false;
    std::memcpy(dst, image + rva, n);
    return true;
}
bool image_write(std::uint8_t* image, std::size_t image_size,
                 std::uint32_t rva, const void* src, std::size_t n) {
    if (image == nullptr || src == nullptr || !in_bounds(rva, n, image_size))
        return false;
    std::memcpy(image + rva, src, n);
    return true;
}
bool read_u32(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, std::uint32_t* out) {
    if (out == nullptr || !in_bounds(rva, 4u, image_size)) return false;
    *out = load_u32(image + rva);
    return true;
}
bool write_u32(std::uint8_t* image, std::size_t image_size,
               std::uint32_t rva, std::uint32_t value) {
    if (!in_bounds(rva, 4u, image_size)) return false;
    store_u32(image + rva, value);
    return true;
}
bool parse_header(const std::uint8_t* image, std::size_t image_size,
                  HeaderInfo* out, std::string* err) {
    if (image == nullptr || out == nullptr || image_size < 0x400u) {
        fail(err, "parse_header: bad argument or image too small");
        return false;
    }
    std::uint32_t pe_off = 0u;
    if (!read_u32(image, image_size, 0x3Cu, &pe_off) || pe_off != kPeOffset) {
        fail(err, "parse_header: e_lfanew != 0x80 (X17-001)");
        return false;
    }
    if (!bytes_equal(image, image_size, kPeOffset,
                     kEvPeSignature, kEvPeSignatureLen)) {
        fail(err, "parse_header: PE signature/machine mismatch");
        return false;
    }
    const std::uint16_t section_count =
        load_u16(image + kPeOffset + 6u);
    const std::uint16_t optional_size =
        load_u16(image + kPeOffset + 20u);
    if (section_count == 0u || optional_size < 0xE0u) {
        fail(err, "parse_header: bad COFF section count or optional size");
        return false;
    }
    const std::uint32_t opt = kPeOffset + 24u;
    if (load_u16(image + opt) != 0x010Bu) {
        fail(err, "parse_header: not PE32 (X17-001)");
        return false;
    }
    HeaderInfo h{};
    h.pe.image_base           = load_u32(image + opt + 28u);
    h.pe.entry_rva            = load_u32(image + opt + 16u);
    h.pe.size_of_image        = load_u32(image + opt + 56u);
    h.pe.size_of_headers      = load_u32(image + opt + 60u);
    h.pe.section_count        = section_count;
    h.pe.dll_characteristics  = load_u16(image + opt + 70u);
    if (h.pe.image_base != kDumpImageBase ||
        h.pe.entry_rva != kEntryRva ||
        h.pe.size_of_image != kImageSize) {
        fail(err, "parse_header: image identity mismatch (X17-001)");
        return false;
    }
    const std::uint32_t sec_base = opt + optional_size;
    for (std::uint32_t i = 0u; i < section_count; ++i) {
        const std::uint32_t s = sec_base + 40u * i;
        if (!in_bounds(s, 40u, image_size)) {
            fail(err, "parse_header: section table truncated");
            return false;
        }
        SectionInfo si{};
        std::memcpy(si.name, image + s, 8u);
        si.name[8] = '\0';
        si.virtual_size    = load_u32(image + s + 8u);
        si.virtual_address = load_u32(image + s + 12u);
        si.raw_size        = load_u32(image + s + 16u);
        si.raw_ptr         = load_u32(image + s + 20u);
        si.characteristics = load_u32(image + s + 36u);
        h.sections.push_back(si);
    }
    *out = h;
    return true;
}
bool materialize_sections(const std::uint8_t* src, std::size_t src_size,
                          const HeaderInfo& header,
                          std::uint8_t* dst, std::size_t dst_size,
                          std::string* err) {
    if (src == nullptr || dst == nullptr) {
        fail(err, "materialize_sections: null image");
        return false;
    }
    std::size_t materialized = 0u;
    for (const SectionInfo& s : header.sections) {
        if (s.raw_size != 0u) continue;
        if (!in_bounds(s.virtual_address, s.virtual_size, src_size) ||
            !in_bounds(s.virtual_address, s.virtual_size, dst_size)) {
            fail(err, "materialize_sections: zero-raw section outside image");
            return false;
        }
        std::memcpy(dst + s.virtual_address,
                    src + s.virtual_address, s.virtual_size);
        ++materialized;
    }
    if (materialized != 6u) {
        fail(err, "materialize_sections: expected six zero-raw sections (X17-002)");
        return false;
    }
    if (std::memcmp(dst + 0x1000u, kEvSectionText, kEvSectionTextLen) != 0) {
        fail(err, "materialize_sections: .text head mismatch (X17-002)");
        return false;
    }
    static const std::uint8_t kSShHead[] = {
        0x55,0x8b,0xec,0x53,0x8b,0x5d,0x08,0x56,0x8b,0xf1,0x57,0x33,0xff
    };
    if (!in_bounds(0x1E2C000u, sizeof(kSShHead), dst_size) ||
        std::memcmp(dst + 0x1E2C000u, kSShHead, sizeof(kSShHead)) != 0) {
        fail(err, "materialize_sections: .S#; head mismatch (X17-002)");
        return false;
    }
    return true;
}
bool resolve_imports(std::uint32_t image_base,
                     const std::uint8_t* image, std::size_t image_size,
                     std::uint8_t* mutable_image, std::size_t mutable_size,
                     ApiResolver resolver, void* resolver_ctx,
                     IatResult* out, std::string* err) {
    (void)image_base;
    if (image == nullptr || mutable_image == nullptr || resolver == nullptr ||
        out == nullptr) {
        fail(err, "resolve_imports: bad argument");
        return false;
    }
    if (!bytes_equal(image, image_size, kImportDirRva,
                     kEvImportDesc, kEvImportDescLen)) {
        fail(err, "resolve_imports: first descriptor mismatch (X17-010)");
        return false;
    }
    IatResult result{};
    result.descriptor_count = 0u;
    result.hidden_count = 0u;
    for (std::uint32_t i = 0u; i < kImportCount; ++i) {
        const std::uint32_t d = kImportDirRva + 20u * i;
        std::uint32_t oft = 0u, name_rva = 0u, ft = 0u;
        if (!read_u32(image, image_size, d, &oft) ||
            !read_u32(image, image_size, d + 12u, &name_rva) ||
            !read_u32(image, image_size, d + 16u, &ft)) {
            fail(err, "resolve_imports: descriptor read out of range");
            return false;
        }
        if (oft == 0u && name_rva == 0u && ft == 0u) {
            fail(err, "resolve_imports: early null descriptor (X17-010 expects 12)");
            return false;
        }
        std::string dll;
        if (!read_ascii(image, image_size, name_rva, &dll)) {
            fail(err, "resolve_imports: DLL name not terminated");
            return false;
        }
        std::uint32_t thunk = 0u;
        if (!read_u32(image, image_size, oft, &thunk)) {
            fail(err, "resolve_imports: INT read out of range");
            return false;
        }
        ImportSlot slot{};
        slot.thunk_rva = oft;
        slot.iat_rva = ft;
        slot.by_ordinal = (thunk & 0x80000000u) != 0u;
        if (slot.by_ordinal) {
            slot.ordinal = static_cast<std::uint16_t>(thunk & 0xFFFFu);
        } else {
            std::string api;
            if (!read_ascii(image, image_size, thunk + 2u, &api)) {
                fail(err, "resolve_imports: API name not terminated");
                return false;
            }
            slot.api = api;
        }
        slot.dll = dll;
        std::uint32_t va = 0u;
        if (!resolver(slot.dll.c_str(), slot.api.c_str(), slot.by_ordinal,
                      slot.ordinal, resolver_ctx, &va)) {
            fail(err, "resolve_imports: resolver rejected an import");
            return false;
        }
        slot.resolved_va = va;
        if (!write_u32(mutable_image, mutable_size, ft, va) ||
            !write_u32(mutable_image, mutable_size, ft + 4u, 0u)) {
            fail(err, "resolve_imports: IAT slot write out of range (X17-013 014)");
            return false;
        }
        result.slots.push_back(slot);
        ++result.descriptor_count;
    }
    std::uint32_t null_dwords[5]{};
    if (!image_read(image, image_size, kImportDirRva + 20u * kImportCount,
                    null_dwords, sizeof(null_dwords)) ||
        !bytes_equal(image, image_size, kImportDirRva + 20u * kImportCount,
                     kEvImportNull, kEvImportNullLen)) {
        fail(err, "resolve_imports: descriptor terminator mismatch");
        return false;
    }
    std::uint32_t hidden = 0u;
    if (!read_u32(image, image_size, kHiddenSlotRva, &hidden)) {
        fail(err, "resolve_imports: hidden IAT slot out of range");
        return false;
    }
    if (hidden != 0u && hidden < kImageSize) {
        if (!bytes_equal(image, image_size, kHiddenNameRva,
                         kEvHiddenName, kEvHiddenNameLen)) {
            fail(err, "resolve_imports: hidden name bytes mismatch (X17-015)");
            return false;
        }
        std::string api;
        if (!read_ascii(image, image_size, kHiddenNameRva + 2u, &api)) {
            fail(err, "resolve_imports: hidden API name not terminated");
            return false;
        }
        std::uint32_t va = 0u;
        if (!resolver("KERNEL32.dll", api.c_str(), false, 0u,
                      resolver_ctx, &va)) {
            fail(err, "resolve_imports: hidden API resolver rejected");
            return false;
        }
        ImportSlot slot{};
        slot.dll = "KERNEL32.dll";
        slot.api = api;
        slot.by_ordinal = false;
        slot.ordinal = 0u;
        slot.thunk_rva = kHiddenNameRva;
        slot.iat_rva = kHiddenSlotRva;
        slot.resolved_va = va;
        if (!write_u32(mutable_image, mutable_size, kHiddenSlotRva, va)) {
            fail(err, "resolve_imports: hidden IAT write out of range");
            return false;
        }
        result.slots.push_back(slot);
        result.hidden_count = 1u;
    }
    *out = result;
    return true;
}
bool initialize_tls(std::uint32_t image_base,
                    const std::uint8_t* image, std::size_t image_size,
                    std::uint8_t* mutable_image, std::size_t mutable_size,
                    std::uint32_t tls_index_value,
                    TlsResult* out, std::string* err) {
    if (image == nullptr || mutable_image == nullptr || out == nullptr) {
        fail(err, "initialize_tls: bad argument");
        return false;
    }
    if (!bytes_equal(image, image_size, kTlsDirRva, kEvTlsDir, kEvTlsDirLen)) {
        fail(err, "initialize_tls: TLS directory bytes mismatch (X17-020)");
        return false;
    }
    TlsResult t{};
    t.start_rva         = load_u32(image + kTlsDirRva);
    t.end_rva           = load_u32(image + kTlsDirRva + 4u);
    t.index_rva         = load_u32(image + kTlsDirRva + 8u);
    t.callbacks         = load_u32(image + kTlsDirRva + 12u);
    t.size_of_zero_fill = load_u32(image + kTlsDirRva + 16u);
    t.characteristics   = load_u32(image + kTlsDirRva + 20u);
    if (t.callbacks != 0u || t.size_of_zero_fill != 0u ||
        t.characteristics != kTlsCharacteristics ||
        t.start_rva != kDumpImageBase + kTlsRawStartRva ||
        t.end_rva != kDumpImageBase + kTlsRawEndRva ||
        t.index_rva != kDumpImageBase + kTlsIndexRva) {
        fail(err, "initialize_tls: TLS field mismatch (X17-020 022)");
        return false;
    }
    if (t.end_rva <= t.start_rva || (t.end_rva - t.start_rva) != 12u) {
        fail(err, "initialize_tls: TLS raw extent != 12 bytes");
        return false;
    }
    t.raw_size = t.end_rva - t.start_rva;
    if (!write_u32(mutable_image, mutable_size, kTlsDirRva,
                   image_base + kTlsRawStartRva) ||
        !write_u32(mutable_image, mutable_size, kTlsDirRva + 4u,
                   image_base + kTlsRawEndRva) ||
        !write_u32(mutable_image, mutable_size, kTlsDirRva + 8u,
                   image_base + kTlsIndexRva) ||
        !write_u32(mutable_image, mutable_size, kTlsDirRva + 12u, 0u) ||
        !write_u32(mutable_image, mutable_size, kTlsDirRva + 16u, 0u) ||
        !write_u32(mutable_image, mutable_size, kTlsDirRva + 20u,
                   kTlsCharacteristics)) {
        fail(err, "initialize_tls: TLS directory write out of range");
        return false;
    }
    if (!image_write(mutable_image, mutable_size, kTlsRawStartRva,
                     image + kTlsRawStartRva, t.raw_size)) {
        fail(err, "initialize_tls: TLS raw template copy failed");
        return false;
    }
    if (!write_u32(mutable_image, mutable_size, kTlsIndexRva,
                   tls_index_value)) {
        fail(err, "initialize_tls: TLS index write out of range");
        return false;
    }
    t.index_value = tls_index_value;
    t.rebuilt = true;
    t.start_rva = kTlsRawStartRva;
    t.end_rva = kTlsRawEndRva;
    t.index_rva = kTlsIndexRva;
    *out = t;
    return true;
}
bool apply_relocations(std::uint32_t image_base,
                       const std::uint8_t* image, std::size_t image_size,
                       std::uint8_t* mutable_image, std::size_t mutable_size,
                       RelocResult* out, std::string* err) {
    if (image == nullptr || mutable_image == nullptr || out == nullptr) {
        fail(err, "apply_relocations: bad argument");
        return false;
    }
    if (!bytes_equal(image, image_size, kRelocRva,
                     kEvRelocBlock, kEvRelocBlockLen)) {
        fail(err, "apply_relocations: first block mismatch (X17-030)");
        return false;
    }
    RelocResult r{};
    r.delta = image_base - kOriginalImageBase;
    std::uint32_t off = kRelocRva;
    const std::uint32_t end = kRelocRva + kRelocSize;
    while (off < end) {
        if (!in_bounds(off, 8u, image_size)) {
            fail(err, "apply_relocations: block header out of range");
            return false;
        }
        const std::uint32_t page = load_u32(image + off);
        const std::uint32_t block_size = load_u32(image + off + 4u);
        if (block_size < 8u || (block_size & 1u) != 0u ||
            block_size > end - off) {
            fail(err, "apply_relocations: invalid block size (X17-030)");
            return false;
        }
        const std::uint32_t entries = (block_size - 8u) / 2u;
        for (std::uint32_t e = 0u; e < entries; ++e) {
            const std::uint32_t eo = off + 8u + 2u * e;
            const std::uint16_t entry = load_u16(image + eo);
            const std::uint32_t type = entry >> 12;
            const std::uint32_t delta_rva = entry & 0x0FFFu;
            const std::uint32_t target = page + delta_rva;
            if (type == 0u) {
                ++r.absolute;
                continue;
            }
            if (type != 3u) {
                fail(err, "apply_relocations: unexpected relocation type");
                return false;
            }
            std::uint32_t value = 0u;
            if (!read_u32(mutable_image, mutable_size, target, &value) ||
                !write_u32(mutable_image, mutable_size, target,
                           value + r.delta)) {
                fail(err, "apply_relocations: HIGHLOW target out of range");
                return false;
            }
            ++r.highlow;
            ++r.applied;
        }
        ++r.blocks;
        r.entries += entries;
        off += block_size;
    }
    if (off != end) {
        fail(err, "apply_relocations: block walk overshot .reloc (X17-030)");
        return false;
    }
    *out = r;
    return true;
}
bool verify_entry_stub(std::uint32_t image_base,
                       const std::uint8_t* image, std::size_t image_size,
                       EntryResult* out, std::string* err) {
    if (image == nullptr || out == nullptr) {
        fail(err, "verify_entry_stub: bad argument");
        return false;
    }
    if (!bytes_equal(image, image_size, kEntryRva,
                     kEvEntryStub, kEvEntryStubLen)) {
        fail(err, "verify_entry_stub: EP bytes mismatch (X17-003 D08-01)");
        return false;
    }
    EntryResult e{};
    e.stub_va = image_base + kEntryRva;
    e.marker = kEntryMarker;
    const std::uint32_t rel = load_u32(image + kEntryRva + 0x0Bu);
    e.first_call_target = kEntryRva + 0x0Fu +
        static_cast<std::uint32_t>(static_cast<std::int32_t>(rel));
    if (e.first_call_target != kFirstCallTarget) {
        fail(err, "verify_entry_stub: E8 target != 0x44C09BA (D08-02)");
        return false;
    }
    *out = e;
    return true;
}
std::uint32_t ror32(std::uint32_t v, unsigned n) {
    const unsigned k = n & 31u;
    if (k == 0u) return v;
    return (v >> k) | (v << (32u - k));
}
std::uint32_t table_word_address(std::uint32_t tbl, std::uint8_t selector) {
    return tbl + static_cast<std::uint32_t>(selector) - 0x20u;
}
std::uint32_t next_selector(std::uint32_t ctx_next_sel) {
    return (0u - ctx_next_sel) & 0xFFu;
}
std::uint32_t evolve_key(std::uint32_t key, std::uint32_t ecx,
                         std::uint32_t edx, std::uint32_t ebp,
                         bool carry, bool overflow) {
    (void)key;
    (void)kEspBias;
    std::uint32_t k = ecx + 2u * edx - kRekeyBias;
    k -= kKeySbb + (carry ? 1u : 0u);
    k = (k & 0xFFFFFF00u) | (overflow ? 0u : 1u);
    const std::uint32_t mix = (static_cast<std::uint32_t>(
        static_cast<std::uint16_t>(ebp)) * 9u) + kEaxMul9;
    return k ^ mix;
}
bool init_vm_interpreter(std::uint32_t image_base,
                         const std::uint8_t* image, std::size_t image_size,
                         std::uint32_t handler_base, const VmKeyInputs& key,
                         VmStartupResult* out, std::string* err) {
    if (image == nullptr || out == nullptr) {
        fail(err, "init_vm_interpreter: bad argument");
        return false;
    }
    VmStartupResult v{};
    v.dispatch_va = image_base + kDispatchRva;
    v.lookup_va = image_base + kLookupRva;
    if (!bytes_equal(image, image_size, kDispatchRva,
                     kEvDispatch, kEvDispatchLen)) {
        fail(err, "init_vm_interpreter: dispatch bytes mismatch (A03-1.1)");
        return false;
    }
    v.addend = load_u32(image + kDispatchRva + 0x12u);
    if (v.addend != kDispatchAddend) {
        fail(err, "init_vm_interpreter: dispatch addend != 0x14A7E (A03-1.1)");
        return false;
    }
    v.handler_target = handler_base + v.addend;
    v.dispatch_match = true;
    bool ok = bytes_equal(image, image_size, kLookupRva,
                          kEvLookup, kEvLookupLen) &&
              bytes_equal(image, image_size, kLookupFoldRva,
                          kEvLookupFold, kEvLookupFoldLen) &&
              bytes_equal(image, image_size, kLookupMagicRva,
                          kEvLookupMagic, kEvLookupMagicLen) &&
              bytes_equal(image, image_size, kRekeyRva,
                          kEvRekey, kEvRekeyLen) &&
              bytes_equal(image, image_size, 0x44EF0D2u,
                          kEvSbb, kEvSbbLen) &&
              bytes_equal(image, image_size, 0x44EF0DFu,
                          kEvSetno, kEvSetnoLen);
    if (!ok) {
        fail(err, "init_vm_interpreter: lookup rekey template mismatch (A03-2)");
        return false;
    }
    const std::uint32_t fold_a = load_u32(image + kLookupFoldRva + 2u);
    const std::uint32_t fold_b = load_u32(image + kLookupFoldRva + 10u);
    if (fold_a != (0u - kFoldA) || fold_b != (0u - kFoldB)) {
        fail(err, "init_vm_interpreter: fold constants mismatch (A03-2.1)");
        return false;
    }
    const std::uint32_t magic_disp = load_u32(image + kLookupMagicRva + 3u);
    v.lookup.ctx_magic = load_u32(image + kLookupMagicRva + 7u);
    if (magic_disp != (0u - kCtxBias) || v.lookup.ctx_magic != kCtxMagic) {
        fail(err, "init_vm_interpreter: CTX magic mismatch (A03-2.1)");
        return false;
    }
    const std::uint32_t rekey_disp = load_u32(image + kRekeyRva + 3u);
    const std::uint32_t sbb_imm = load_u32(image + 0x44EF0D2u + 2u);
    if (rekey_disp != (0u - kRekeyBias) || sbb_imm != kKeySbb) {
        fail(err, "init_vm_interpreter: rekey constants mismatch (A03-2.3)");
        return false;
    }
    const std::uint8_t disp8 = image[kLookupRva + 0x12u];
    v.lookup.table_disp = static_cast<std::uint32_t>(0x100u) - disp8;
    if (v.lookup.table_disp != kTableDisp) {
        fail(err, "init_vm_interpreter: table displacement != 0x1F (A03-2.2)");
        return false;
    }
    const std::uint32_t sel_disp = load_u32(image + kLookupRva + 4u);
    v.lookup.selector_disp = sel_disp + kCtxBias;
    const std::uint32_t stage_disp = load_u32(image + kLookupRva + 0x1Fu);
    v.lookup.staged_word = stage_disp + kCtxBias;
    if (v.lookup.selector_disp != kCtxSlotSelector ||
        v.lookup.staged_word != kCtxSlotStage) {
        fail(err, "init_vm_interpreter: CTX slot decode mismatch (A03-2.4)");
        return false;
    }
    v.lookup.table_base_delta = 0u - (kFoldA + kFoldB - kCtxBias);
    v.lookup.rekey_bias = kRekeyBias;
    v.lookup.key_sbb = kKeySbb;
    v.lookup.bytes_match = true;
    std::uint32_t staged = (key.staged_word - 1u) ^ kRekeyBias;
    staged = ~staged;
    staged = staged + key.edx + kEaxAdd1;
    staged = ror32(staged, 1u) + 1u;
    staged = ~staged - 1u;
    staged = staged + key.ecx - kEaxSub;
    (void)staged;
    (void)kCtxSlotMagic;
    (void)kCtxSlotNextSel;
    v.lookup.eax_final = (static_cast<std::uint32_t>(
        static_cast<std::uint16_t>(key.ebp)) * 9u) + kEaxMul9;
    v.lookup.next_rolling_key =
        evolve_key(key.current_key, key.ecx, key.edx, key.ebp,
                   key.carry, key.overflow);
    *out = v;
    return true;
}
bool run_loader(const std::uint8_t* image, std::size_t image_size,
                std::uint8_t* mutable_image, std::size_t mutable_size,
                std::uint32_t image_base, std::uint32_t handler_base,
                const VmKeyInputs& key,
                ApiResolver resolver, void* resolver_ctx,
                LoaderReport* out, std::string* err) {
    if (out == nullptr) {
        fail(err, "run_loader: null report");
        return false;
    }
    LoaderReport report{};
    std::string stage_err;
    if (!parse_header(image, image_size, &report.header, &stage_err)) {
        fail(err, ("header: " + stage_err).c_str());
        return false;
    }
    report.stages.push_back("header");
    if (!materialize_sections(image, image_size, report.header,
                              mutable_image, mutable_size, &stage_err)) {
        fail(err, ("unpack: " + stage_err).c_str());
        return false;
    }
    report.stages.push_back("unpack");
    if (!resolve_imports(image_base, image, image_size,
                         mutable_image, mutable_size,
                         resolver, resolver_ctx, &report.iat, &stage_err)) {
        fail(err, ("iat: " + stage_err).c_str());
        return false;
    }
    report.stages.push_back("iat");
    if (!initialize_tls(image_base, image, image_size,
                        mutable_image, mutable_size, 0u,
                        &report.tls, &stage_err)) {
        fail(err, ("tls: " + stage_err).c_str());
        return false;
    }
    report.stages.push_back("tls");
    if (!apply_relocations(image_base, image, image_size,
                           mutable_image, mutable_size,
                           &report.reloc, &stage_err)) {
        fail(err, ("reloc: " + stage_err).c_str());
        return false;
    }
    report.stages.push_back("reloc");
    if (!verify_entry_stub(image_base, image, image_size,
                           &report.entry, &stage_err)) {
        fail(err, ("entry: " + stage_err).c_str());
        return false;
    }
    report.stages.push_back("entry");
    if (!init_vm_interpreter(image_base, image, image_size,
                             handler_base, key,
                             &report.vm, &stage_err)) {
        fail(err, ("vm: " + stage_err).c_str());
        return false;
    }
    report.stages.push_back("vm");
    *out = report;
    return true;
}
}
}
