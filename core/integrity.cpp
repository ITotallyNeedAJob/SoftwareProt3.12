#include <string>
#include "integrity.hpp"
#include <cstring>
namespace vmp311 {
namespace integrity {
const std::uint8_t kEvIdTable[] = {
    0x21, 0x00, 0x00, 0x00, 0x18, 0x2D, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00, 0x30, 0x2D, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x54, 0x2D, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
    0x05, 0x00, 0x00, 0x00, 0x70, 0x2D, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
    0x06, 0x00, 0x00, 0x00, 0x8C, 0x2D, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
    0x07, 0x00, 0x00, 0x00, 0xA4, 0x2D, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0xBC, 0x2D, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
    0x0D, 0x00, 0x00, 0x00, 0xD0, 0x2D, 0x48, 0x01, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
};
const std::size_t kEvIdTableLen = 128;
const std::uint8_t kEvMarkerTable[] = {
    0x79, 0x4B, 0x65, 0x79, 0x00, 0x00, 0x00, 0x00, 0x56, 0x4D, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63,
    0x74, 0x45, 0x6E, 0x64, 0x00, 0x00, 0x00, 0x00, 0x56, 0x4D, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63,
    0x74, 0x49, 0x73, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63, 0x74, 0x65, 0x64, 0x00, 0x00, 0x00, 0x00,
    0x56, 0x4D, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63, 0x74, 0x49, 0x73, 0x56, 0x69, 0x72, 0x74, 0x75,
    0x61, 0x6C, 0x4D, 0x61, 0x63, 0x68, 0x69, 0x6E, 0x65, 0x50, 0x72, 0x65, 0x73, 0x65, 0x6E, 0x74,
    0x00, 0x00, 0x00, 0x00, 0x56, 0x4D, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63, 0x74, 0x49, 0x73, 0x44,
    0x65, 0x62, 0x75, 0x67, 0x67, 0x65, 0x72, 0x50, 0x72, 0x65, 0x73, 0x65, 0x6E, 0x74, 0x00, 0x00,
    0x56, 0x4D, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63, 0x74, 0x49, 0x73, 0x56, 0x61, 0x6C, 0x69, 0x64,
    0x49, 0x6D, 0x61, 0x67, 0x65, 0x43, 0x52, 0x43, 0x00, 0x00, 0x00, 0x00, 0x56, 0x4D, 0x50, 0x72,
    0x6F, 0x74, 0x65, 0x63, 0x74, 0x44, 0x65, 0x63, 0x72, 0x79, 0x70, 0x74, 0x53, 0x74, 0x72, 0x69,
    0x6E, 0x67, 0x41, 0x00, 0x56, 0x4D, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63, 0x74, 0x44, 0x65, 0x63,
    0x72, 0x79, 0x70, 0x74, 0x53, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x57, 0x00, 0x56, 0x4D, 0x50, 0x72,
    0x6F, 0x74, 0x65, 0x63, 0x74, 0x46, 0x72, 0x65, 0x65, 0x53, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x00,
    0x56, 0x4D, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63, 0x74, 0x53, 0x65, 0x74, 0x53, 0x65, 0x72, 0x69,
    0x61, 0x6C, 0x4E, 0x75, 0x6D, 0x62, 0x65, 0x72, 0x00, 0x00, 0x00, 0x00, 0x56, 0x4D, 0x50, 0x72,
    0x6F, 0x74, 0x65, 0x63, 0x74, 0x47, 0x65, 0x74, 0x53, 0x65, 0x72, 0x69, 0x61, 0x6C, 0x4E, 0x75,
    0x6D, 0x62, 0x65, 0x72, 0x53, 0x74, 0x61, 0x74, 0x65, 0x00, 0x00, 0x00, 0x56, 0x4D, 0x50, 0x72,
    0x6F, 0x74, 0x65, 0x63, 0x74, 0x47, 0x65, 0x74, 0x53, 0x65, 0x72, 0x69, 0x61, 0x6C, 0x4E, 0x75,
    0x6D, 0x62, 0x65, 0x72, 0x44, 0x61, 0x74, 0x61, 0x00, 0x00, 0x00, 0x00, 0x56, 0x4D, 0x50, 0x72,
    0x6F, 0x74, 0x65, 0x63, 0x74, 0x47, 0x65, 0x74, 0x43, 0x75, 0x72, 0x72, 0x65, 0x6E, 0x74, 0x48,
    0x57, 0x49, 0x44, 0x00, 0x56, 0x4D, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63, 0x74, 0x41, 0x63, 0x74,
    0x69, 0x76, 0x61, 0x74, 0x65, 0x4C, 0x69, 0x63, 0x65, 0x6E, 0x73, 0x65, 0x00, 0x00, 0x00, 0x00,
    0x56, 0x4D, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63, 0x74, 0x44, 0x65, 0x61, 0x63, 0x74, 0x69, 0x76,
    0x61, 0x74, 0x65, 0x4C, 0x69, 0x63, 0x65, 0x6E, 0x73, 0x65, 0x00, 0x00, 0x56, 0x4D, 0x50, 0x72,
    0x6F, 0x74, 0x65, 0x63, 0x74, 0x47, 0x65, 0x74, 0x4F, 0x66, 0x66, 0x6C, 0x69, 0x6E, 0x65, 0x41,
    0x63, 0x74, 0x69, 0x76, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x53, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x00,
    0x56, 0x4D, 0x50, 0x72, 0x6F, 0x74, 0x65, 0x63, 0x74, 0x47, 0x65, 0x74, 0x4F, 0x66, 0x66, 0x6C,
    0x69, 0x6E, 0x65, 0x44, 0x65, 0x61, 0x63, 0x74, 0x69, 0x76, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x53,
    0x74, 0x72, 0x69, 0x6E, 0x67, 0x00, 0x00, 0x00, 0x54, 0x69, 0x6D, 0x65, 0x73, 0x74, 0x61, 0x6D,
    0x70, 0x20, 0x69, 0x73, 0x00, 0x00, 0x00, 0x00, 0x23, 0x20, 0x41, 0x64, 0x64, 0x72, 0x65, 0x73,
    0x73, 0x20, 0x53, 0x69, 0x7A, 0x65, 0x20, 0x46, 0x69, 0x6C, 0x65, 0x20, 0x4E, 0x61, 0x6D, 0x65,
    0x00, 0x00, 0x00, 0x00, 0x4C, 0x69, 0x6E, 0x6B, 0x65, 0x72, 0x20, 0x73, 0x63, 0x72, 0x69, 0x70,
};
const std::size_t kEvMarkerTableLen = 512;
const std::uint8_t kEvCrcSlicingHead[] = {
    0x8B, 0x44, 0x24, 0x04, 0x53, 0x8B, 0x5C, 0x24, 0x0C, 0xF7, 0xD0, 0x57, 0x8B, 0x7C, 0x24, 0x14,
    0x85, 0xFF, 0x74, 0x1D, 0xF6, 0xC3, 0x03, 0x74, 0x18, 0x0F, 0xB6, 0x0B, 0x43, 0x33, 0xC8, 0xC1,
    0xE8, 0x08, 0x0F, 0xB6, 0xC9, 0x33, 0x04, 0x8D, 0x08, 0x45, 0x2E, 0x01, 0x83, 0xEF, 0x01, 0x75,
    0xE3, 0x56, 0x83, 0xFF, 0x20, 0x0F, 0x82, 0xE7, 0x01, 0x00, 0x00, 0x55, 0x8B, 0xEF, 0xC1, 0xED,
    0x05, 0x33, 0x03, 0x8B, 0xC8, 0xC1, 0xE9, 0x10, 0x0F, 0xB6, 0xD1, 0x8B, 0xC8, 0xC1, 0xE9, 0x08,
    0x0F, 0xB6, 0xC9, 0x8B, 0x14, 0x95, 0x08, 0x49, 0x2E, 0x01, 0x33, 0x14, 0x8D, 0x08, 0x4D, 0x2E,
    0x01, 0x8B, 0xC8, 0x0F, 0xB6, 0xC0, 0xC1, 0xE9, 0x18, 0x33, 0x14, 0x8D, 0x08, 0x45, 0x2E, 0x01,
    0x33, 0x14, 0x85, 0x08, 0x51, 0x2E, 0x01, 0x33, 0x53, 0x04, 0x83, 0xC3, 0x08, 0x8B, 0xC2, 0x89,
    0x5C, 0x24, 0x18, 0xC1, 0xE8, 0x10, 0x0F, 0xB6, 0xC8, 0x8B, 0xC2, 0xC1, 0xE8, 0x08, 0x0F, 0xB6,
    0xC0, 0x8B, 0x74, 0x24, 0x18, 0x8B, 0x1C, 0x8D, 0x08, 0x49, 0x2E, 0x01, 0x33, 0x1C, 0x85, 0x08,
    0x4D, 0x2E, 0x01, 0x8B, 0xC2, 0xC1, 0xE8, 0x18, 0x33, 0x1C, 0x85, 0x08, 0x45, 0x2E, 0x01, 0x0F,
    0xB6, 0xC2, 0x33, 0x1C, 0x85, 0x08, 0x51, 0x2E, 0x01, 0x33, 0x1E, 0x8B, 0xC3, 0xC1, 0xE8, 0x10,
    0x0F, 0xB6, 0xC8, 0x8B, 0xC3, 0xC1, 0xE8, 0x08, 0x0F, 0xB6, 0xC0, 0x8B, 0x14, 0x8D, 0x08, 0x49,
    0x2E, 0x01, 0x33, 0x14, 0x85, 0x08, 0x4D, 0x2E, 0x01, 0x8B, 0xC3, 0xC1, 0xE8, 0x18, 0x33, 0x14,
    0x85, 0x08, 0x45, 0x2E, 0x01, 0x0F, 0xB6, 0xC3, 0x33, 0x14, 0x85, 0x08, 0x51, 0x2E, 0x01, 0x33,
    0x56, 0x04, 0x8B, 0xC2, 0xC1, 0xE8, 0x10, 0x0F, 0xB6, 0xC8, 0x8B, 0xC2, 0xC1, 0xE8, 0x08, 0x0F,
};
const std::size_t kEvCrcSlicingHeadLen = 256;
const std::uint8_t kEvCrcSlicingTail[] = {
    0xC1, 0xE8, 0x08, 0x0F, 0xB6, 0xC9, 0x33, 0x04, 0x8D, 0x08, 0x45, 0x2E, 0x01, 0x83, 0xEF, 0x01,
    0x75, 0xE6, 0x5F, 0xF7, 0xD0, 0x5B, 0xC3, 0xCC,
};
const std::size_t kEvCrcSlicingTailLen = 24;
const std::uint8_t kEvCrcWrapper[] = {
    0x8B, 0x44, 0x24, 0x08, 0x85, 0xC0, 0x75, 0x01, 0xC3, 0x89, 0x44, 0x24, 0x08, 0xE9, 0x4E, 0xFD,
};
const std::size_t kEvCrcWrapperLen = 16;
const std::uint8_t kEvCrcTab0[] = {
    0x00, 0x00, 0x00, 0x00, 0x96, 0x30, 0x07, 0x77, 0x2C, 0x61, 0x0E, 0xEE, 0xBA, 0x51, 0x09, 0x99,
    0x19, 0xC4, 0x6D, 0x07, 0x8F, 0xF4, 0x6A, 0x70, 0x35, 0xA5, 0x63, 0xE9, 0xA3, 0x95, 0x64, 0x9E,
    0x32, 0x88, 0xDB, 0x0E, 0xA4, 0xB8, 0xDC, 0x79, 0x1E, 0xE9, 0xD5, 0xE0, 0x88, 0xD9, 0xD2, 0x97,
    0x2B, 0x4C, 0xB6, 0x09, 0xBD, 0x7C, 0xB1, 0x7E, 0x07, 0x2D, 0xB8, 0xE7, 0x91, 0x1D, 0xBF, 0x90,
};
const std::size_t kEvCrcTab0Len = 64;
const std::uint8_t kEvCrcBytewise[] = {
    0x55, 0x8B, 0xEC, 0x8B, 0x55, 0x0C, 0x33, 0xC0, 0x56, 0x8B, 0x75, 0x08, 0x85, 0xD2, 0x74, 0x1A,
    0x0F, 0xB6, 0x0E, 0x8D, 0x76, 0x01, 0x33, 0xC8, 0xC1, 0xE8, 0x08, 0x0F, 0xB6, 0xC9, 0x33, 0x04,
    0x8D, 0xA0, 0x89, 0x5C, 0x02, 0x83, 0xEA, 0x01, 0x75, 0xE6, 0xF7, 0xD0, 0x5E, 0x5D, 0xC3, 0xCC,
};
const std::size_t kEvCrcBytewiseLen = 48;
const std::uint8_t kEvCrcDupTable[] = {
    0x00, 0x00, 0x00, 0x00, 0x96, 0x30, 0x07, 0x77, 0x2C, 0x61, 0x0E, 0xEE, 0xBA, 0x51, 0x09, 0x99,
    0x19, 0xC4, 0x6D, 0x07, 0x8F, 0xF4, 0x6A, 0x70, 0x35, 0xA5, 0x63, 0xE9, 0xA3, 0x95, 0x64, 0x9E,
    0x32, 0x88, 0xDB, 0x0E, 0xA4, 0xB8, 0xDC, 0x79, 0x1E, 0xE9, 0xD5, 0xE0, 0x88, 0xD9, 0xD2, 0x97,
    0x2B, 0x4C, 0xB6, 0x09, 0xBD, 0x7C, 0xB1, 0x7E, 0x07, 0x2D, 0xB8, 0xE7, 0x91, 0x1D, 0xBF, 0x90,
};
const std::size_t kEvCrcDupTableLen = 64;
const std::uint8_t kEvNtGlobalFlag[] = {
    0x64, 0xA1, 0x30, 0x00, 0x00, 0x00, 0x8B, 0x40, 0x68, 0xC1, 0xE8, 0x08, 0xA8, 0x01, 0x75, 0x10,
};
const std::size_t kEvNtGlobalFlagLen = 16;
const std::uint8_t kEvStrFileCorrupted[] = {
    0x46, 0x69, 0x6C, 0x65, 0x20, 0x43, 0x6F, 0x72, 0x72, 0x75, 0x70, 0x74, 0x65, 0x64, 0x00, 0x00,
    0x46, 0x69, 0x6C, 0x65, 0x20, 0x22, 0x25, 0x73, 0x22, 0x20, 0x68, 0x61, 0x73, 0x20, 0x61, 0x6E,
};
const std::size_t kEvStrFileCorruptedLen = 32;
const std::uint8_t kEvDispatch[] = {
    0x0F, 0xB6, 0x44, 0x25, 0xFA, 0x83, 0xD5, 0xFA, 0xF7, 0x5C, 0x24, 0x0C, 0x87, 0x4C, 0x24, 0x04,
    0x81, 0xC1, 0x7E, 0x4A, 0x01, 0x00, 0xFF, 0xE1,
};
const std::size_t kEvDispatchLen = 24;
const std::uint32_t kCrcWrapperCallSites[] = {
    0x0023188Au, 0x00232591u, 0x00233866u, 0x0032ED0Cu, 0x0032ED25u,
    0x0032EEBDu, 0x0032EF3Du, 0x0032EFB9u, 0x0032F02Eu, 0x0032F0C4u,
    0x0032F15Eu, 0x0032F263u, 0x0032F31Cu, 0x00330045u, 0x00330198u,
    0x003319DFu, 0x00331DE1u, 0x00331FB2u, 0x003320C1u, 0x0033211Fu,
    0x00332181u, 0x003321E5u, 0x00332239u, 0x0033229Du, 0x00332305u,
    0x00332912u, 0x009C951Eu, 0x009C952Fu,
};
const std::size_t kCrcWrapperCallSitesLen =
    sizeof(kCrcWrapperCallSites) / sizeof(kCrcWrapperCallSites[0]);
const std::uint32_t kCrcBytewiseCallSites[] = {
    0x006A8E90u, 0x006B85EFu, 0x00720A25u, 0x00722DD1u, 0x007459ACu,
    0x00747C6Au, 0x00764B9Cu, 0x00766B3Cu, 0x007C6F71u, 0x007C8CBCu,
};
const std::size_t kCrcBytewiseCallSitesLen =
    sizeof(kCrcBytewiseCallSites) / sizeof(kCrcBytewiseCallSites[0]);
namespace {
const char kTextModified[]      = "File \"%s\" has been modified by another program.";
const char kTextReload[]        = "Do you want to reload it?";
const char kTextBadTimestamp[]  = "File \"%s\" has an incorrect timestamp and cannot be loaded";
const char kTextExcludedMemProt[]= "ExcludedFromMemoryProtection";
const char kTextMemoryProtection[]="Memory Protection";
const char kTextUltraLockByKey[]= "VMProtectBeginUltraLockByKey";
const char kTextLockToSerialNo[]= "Lock To Serial Number";
const char kTextIsDebuggerPresent[] = "IsDebuggerPresent";
const std::uint32_t kIdTableIds[8] = {0x21u, 0x03u, 0x04u, 0x05u, 0x06u, 0x07u, 0x08u, 0x0Du};
const char* const kIdTableNames[8] = {
    "VMProtectIsProtected", "VMProtectIsVirtualMachinePresent",
    "VMProtectIsDebuggerPresent", "VMProtectIsValidImageCRC",
    "VMProtectDecryptStringA", "VMProtectDecryptStringW",
    "VMProtectFreeString", "VMProtectSetSerialNumber"
};
}
bool image_read(const std::uint8_t* image, std::size_t image_size,
                std::uint32_t rva, void* dst, std::size_t n) {
    if (image == nullptr || dst == nullptr) return false;
    if (static_cast<std::size_t>(rva) > image_size) return false;
    if (n > image_size - static_cast<std::size_t>(rva)) return false;
    std::memcpy(dst, image + rva, n);
    return true;
}
bool image_eq(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, const std::uint8_t* expected, std::size_t n) {
    if (image == nullptr || expected == nullptr) return false;
    if (static_cast<std::size_t>(rva) > image_size) return false;
    if (n > image_size - static_cast<std::size_t>(rva)) return false;
    return std::memcmp(image + rva, expected, n) == 0;
}
bool read_u32(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, std::uint32_t* out) {
    return image_read(image, image_size, rva, out, sizeof(*out));
}
static bool read_ascii_z(const std::uint8_t* image, std::size_t image_size,
                         std::uint32_t rva, std::size_t max_len,
                         std::string* out) {
    if (image == nullptr || out == nullptr) return false;
    if (static_cast<std::size_t>(rva) >= image_size) return false;
    const std::size_t avail = image_size - static_cast<std::size_t>(rva);
    const std::size_t limit = (max_len < avail) ? max_len : avail;
    out->clear();
    for (std::size_t i = 0; i < limit; ++i) {
        const std::uint8_t c = image[static_cast<std::size_t>(rva) + i];
        if (c == 0) return true;
        if (c < 0x20 || c >= 0x7F) return false;
        out->push_back(static_cast<char>(c));
    }
    return false;
}
std::uint32_t crc32_generate_entry(std::uint32_t index) {
    std::uint32_t c = index;
    for (unsigned k = 0; k < 8; ++k) {
        c = (c & 1u) ? ((c >> 1) ^ 0xEDB88320u) : (c >> 1);
    }
    return c;
}
std::array<std::uint32_t, 256> crc32_generate_table() {
    std::array<std::uint32_t, 256> t{};
    for (std::size_t i = 0; i < t.size(); ++i) {
        t[i] = crc32_generate_entry(static_cast<std::uint32_t>(i));
    }
    return t;
}
std::uint32_t crc32_bytewise(const std::uint8_t* data, std::size_t len,
                             std::uint32_t seed) {
    const std::array<std::uint32_t, 256> t = crc32_generate_table();
    std::uint32_t crc = seed ^ 0xFFFFFFFFu;
    for (std::size_t i = 0; i < len; ++i) {
        crc = t[(crc ^ data[i]) & 0xFFu] ^ (crc >> 8);
    }
    return crc ^ 0xFFFFFFFFu;
}
std::uint32_t crc32_slicing_by_4(const std::uint8_t* data, std::size_t len,
                                 const std::array<std::uint32_t, 256>& t0,
                                 const std::array<std::uint32_t, 256>& t1,
                                 const std::array<std::uint32_t, 256>& t2,
                                 const std::array<std::uint32_t, 256>& t3,
                                 std::uint32_t seed) {
    std::uint32_t crc = seed ^ 0xFFFFFFFFu;
    std::size_t i = 0;
    while (i + 4 <= len) {
        const std::uint32_t word = static_cast<std::uint32_t>(data[i]) |
                                   (static_cast<std::uint32_t>(data[i + 1]) << 8) |
                                   (static_cast<std::uint32_t>(data[i + 2]) << 16) |
                                   (static_cast<std::uint32_t>(data[i + 3]) << 24);
        crc ^= word;
        crc = t3[crc & 0xFFu] ^ t2[(crc >> 8) & 0xFFu] ^
              t1[(crc >> 16) & 0xFFu] ^ t0[(crc >> 24) & 0xFFu];
        i += 4;
    }
    while (i < len) {
        crc = t0[(crc ^ data[i]) & 0xFFu] ^ (crc >> 8);
        ++i;
    }
    return crc ^ 0xFFFFFFFFu;
}
static std::array<std::uint32_t, 256> slice_aux(
        const std::array<std::uint32_t, 256>& base,
        const std::array<std::uint32_t, 256>& t0) {
    std::array<std::uint32_t, 256> out{};
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = (base[i] >> 8) ^ t0[base[i] & 0xFFu];
    }
    return out;
}
static bool table_matches_image(const std::uint8_t* image, std::size_t image_size,
                                std::uint32_t rva,
                                const std::array<std::uint32_t, 256>& t) {
    std::uint8_t bytes[1024];
    if (!image_read(image, image_size, rva, bytes, sizeof(bytes))) return false;
    for (std::size_t i = 0; i < t.size(); ++i) {
        const std::uint32_t got = static_cast<std::uint32_t>(bytes[i * 4]) |
                                  (static_cast<std::uint32_t>(bytes[i * 4 + 1]) << 8) |
                                  (static_cast<std::uint32_t>(bytes[i * 4 + 2]) << 16) |
                                  (static_cast<std::uint32_t>(bytes[i * 4 + 3]) << 24);
        if (got != t[i]) return false;
    }
    return true;
}
bool check_sdk_marker_table(const std::uint8_t* image, std::size_t image_size,
                            std::vector<MarkerRecord>* out, std::string* err) {
    if (out == nullptr || err == nullptr) return false;
    out->clear();
    if (!image_eq(image, image_size, kIdTableRva, kEvIdTable, kEvIdTableLen)) {
        *err = "A12-02: ID table byte run mismatch at 0xCC2AC0";
        return false;
    }
    if (!image_eq(image, image_size, kMarkerTableRva, kEvMarkerTable, kEvMarkerTableLen)) {
        *err = "A12-01: SDK marker table byte run mismatch at 0xCC2D00";
        return false;
    }
    for (unsigned i = 0; i < 8; ++i) {
        const std::uint32_t off = kIdTableRva + i * 16u;
        std::uint32_t id = 0, va = 0, zero = 0, tail = 0;
        if (!read_u32(image, image_size, off, &id) ||
            !read_u32(image, image_size, off + 4u, &va) ||
            !read_u32(image, image_size, off + 8u, &zero) ||
            !read_u32(image, image_size, off + 12u, &tail)) {
            *err = "A12-02: truncated ID-table record";
            return false;
        }
        MarkerRecord rec{};
        rec.id = id;
        rec.target_rva = (va >= kRuntimeBase) ? (va - kRuntimeBase) : 0u;
        rec.present = false;
        if (zero == 0u && tail == 0xFFu &&
            rec.target_rva >= kMarkerTableRva &&
            rec.target_rva < kMarkerTableRva + kEvMarkerTableLen) {
            std::string name;
            if (read_ascii_z(image, image_size, rec.target_rva, 64u, &name)) {
                rec.name = name;
                rec.present = (name == kIdTableNames[i]) && (id == kIdTableIds[i]);
            }
        }
        out->push_back(rec);
    }
    for (const MarkerRecord& r : *out) {
        if (!r.present) {
            *err = "A12-01 02: marker record not resolved: id=0x" +
                   std::to_string(r.id);
            return false;
        }
    }
    return true;
}
bool check_crc_primitives(const std::uint8_t* image, std::size_t image_size,
                          std::vector<CrcPrimitive>* out, std::string* err) {
    if (out == nullptr || err == nullptr) return false;
    out->clear();
    const std::array<std::uint32_t, 256> t0 = crc32_generate_table();
    const std::array<std::uint32_t, 256> t1 = slice_aux(t0, t0);
    const std::array<std::uint32_t, 256> t2 = slice_aux(t1, t0);
    const std::array<std::uint32_t, 256> t3 = slice_aux(t2, t0);
    const bool tables_ok =
        table_matches_image(image, image_size, kCrcTab0Rva, t0) &&
        table_matches_image(image, image_size, kCrcTab1Rva, t1) &&
        table_matches_image(image, image_size, kCrcTab2Rva, t2) &&
        table_matches_image(image, image_size, kCrcTab3Rva, t3);
    CrcPrimitive slicing{};
    slicing.rva = kCrcSlicingRva;
    slicing.kind = "slicing-by-4";
    slicing.table_count = 4;
    slicing.bytes_match =
        image_eq(image, image_size, kCrcSlicingRva, kEvCrcSlicingHead, kEvCrcSlicingHeadLen) &&
        image_eq(image, image_size, 0x330A30u, kEvCrcSlicingTail, kEvCrcSlicingTailLen);
    slicing.tables_are_standard_crc32 = tables_ok;
    out->push_back(slicing);
    CrcPrimitive wrapper{};
    wrapper.rva = kCrcWrapperRva;
    wrapper.kind = "wrapper";
    wrapper.table_count = 0;
    wrapper.bytes_match = image_eq(image, image_size, kCrcWrapperRva, kEvCrcWrapper, kEvCrcWrapperLen);
    wrapper.tables_are_standard_crc32 = true;
    out->push_back(wrapper);
    CrcPrimitive bytewise{};
    bytewise.rva = kCrcBytewiseRva;
    bytewise.kind = "byte-at-a-time";
    bytewise.table_count = 1;
    bytewise.bytes_match = image_eq(image, image_size, kCrcBytewiseRva, kEvCrcBytewise, kEvCrcBytewiseLen);
    bytewise.tables_are_standard_crc32 =
        image_eq(image, image_size, kCrcBytewiseTabRva, kEvCrcDupTable, kEvCrcDupTableLen) &&
        table_matches_image(image, image_size, kCrcBytewiseTabRva, t0) &&
        table_matches_image(image, image_size, kCrcDupTableBase, t0);
    out->push_back(bytewise);
    for (const CrcPrimitive& p : *out) {
        if (!p.bytes_match || !p.tables_are_standard_crc32) {
            *err = "A12-03 04: CRC primitive evidence mismatch at RVA 0x" +
                   std::to_string(p.rva);
            return false;
        }
    }
    return true;
}
bool check_crc_call_sites(const std::uint8_t* image, std::size_t image_size,
                          std::string* err) {
    if (err == nullptr) return false;
    struct Group {
        const std::uint32_t* sites;
        std::size_t count;
        std::uint32_t target;
        const char* label;
    };
    const Group groups[] = {
        {kCrcWrapperCallSites, kCrcWrapperCallSitesLen, kCrcWrapperRva, "A12-03 wrapper"},
        {kCrcBytewiseCallSites, kCrcBytewiseCallSitesLen, kCrcBytewiseRva, "A12-04 bytewise"},
    };
    for (const Group& g : groups) {
        for (std::size_t i = 0; i < g.count; ++i) {
            std::uint8_t call[5]{};
            if (!image_read(image, image_size, g.sites[i], call, sizeof(call))) {
                *err = std::string(g.label) + ": call site out of range";
                return false;
            }
            if (call[0] != 0xE8u) {
                *err = std::string(g.label) + ": site is not E8 rel32";
                return false;
            }
            const std::uint32_t rel = static_cast<std::uint32_t>(call[1]) |
                                      (static_cast<std::uint32_t>(call[2]) << 8) |
                                      (static_cast<std::uint32_t>(call[3]) << 16) |
                                      (static_cast<std::uint32_t>(call[4]) << 24);
            const std::uint32_t next = g.sites[i] + 5u;
            const std::uint32_t target = (rel & 0x80000000u) ? (next - (~rel + 1u)) : (next + rel);
            if (target != g.target) {
                *err = std::string(g.label) + ": call target does not resolve to CRC routine";
                return false;
            }
        }
    }
    if (image[0x32ED0Cu] != 0xE8u || image[0x32ED11u] != 0x89u ||
        image[0x32ED12u] != 0x47u || image[0x32ED13u] != 0x18u) {
        *err = "A12-03: zlib gzip attribution byte anchor mismatch at 0x32ED0C";
        return false;
    }
    return true;
}
bool check_duplicate_crc_tables(const std::uint8_t* image, std::size_t image_size,
                                std::string* err) {
    if (err == nullptr) return false;
    const std::array<std::uint32_t, 256> t0 = crc32_generate_table();
    for (unsigned i = 0; i < 8u; ++i) {
        std::uint8_t window[16];
        const std::uint32_t rva = kCrcDupTableBase + i * 0x408u;
        if (!image_read(image, image_size, rva, window, sizeof(window))) {
            *err = "A12-04: duplicate CRC table window out of range";
            return false;
        }
        std::uint32_t vals[4];
        for (unsigned k = 0; k < 4u; ++k) {
            vals[k] = static_cast<std::uint32_t>(window[k * 4u]) |
                      (static_cast<std::uint32_t>(window[k * 4u + 1u]) << 8) |
                      (static_cast<std::uint32_t>(window[k * 4u + 2u]) << 16) |
                      (static_cast<std::uint32_t>(window[k * 4u + 3u]) << 24);
        }
        bool found = false;
        for (std::size_t j = 0; j + 4u <= t0.size(); ++j) {
            if (t0[j] == vals[0] && t0[j + 1u] == vals[1] &&
                t0[j + 2u] == vals[2] && t0[j + 3u] == vals[3]) {
                found = true;
                break;
            }
        }
        if (!found) {
            *err = "A12-04: duplicate table window is not standard CRC32 entries";
            return false;
        }
    }
    return true;
}
const std::vector<Conclusion>& analysis_conclusions() {
    static const std::vector<Conclusion> v = {
        {"A12-01", "SDK marker 'VMProtectIsValidImageCRC' at 0xCC2D70", "observed"},
        {"A12-02", "ID lookup table at 0xCC2AC0 uses dump base 0x7C0000", "observed"},
        {"A12-03", "standard CRC32 slicing-by-4 at 0x3307B0, 28 observable callers", "observed"},
        {"A12-04", "byte-at-a-time CRC32 at 0x76AE90, 10 callers, 8 overlap tables", "observed"},
        {"A12-05", "no native VMP image-CRC routine; implementation virtualized", "negative"},
        {"A12-06", "integrity UI strings present; SDK CRC is a published boolean", "observed"},
        {"A12-07", "any persistent code/data byte patch is exposed to the image CRC", "inferred"},
        {"A12-08", "HWBP writes no bytes: register state, not a checksum", "architecture"},
        {"A12-09", "VMP reads DR0-DR3 from its own single-step CONTEXT and rejects nonzero aggregate", "observed"},
        {"A12-10", "same-process GetThreadContext returns real DRs but is irrelevant: VMP uses its own CONTEXT", "inferred"},
        {"A12-11", "3.10.1 startup decision tree: debug port, debug object, TF/RDTSC, DR aggregate", "observed"},
        {"A12-12", "attached debugger + execute HWBP is doubly fatal before the dispatcher", "inferred"},
        {"A12-13", "PEB.BeingDebugged is checked; it is outside the image and writable pre-resume", "observed"},
        {"A12-14", "NtGlobalFlag/heap flags not in the tree; generic read is CRT; scrub anyway", "observed"},
        {"A12-15", "PEB scrubbing does not defeat debug-object/DR/instrumentation checks", "observed"},
        {"A12-16", "WOW64 target requires Wow64* context APIs (different CONTEXT offsets)", "observed"},
        {"A12-17", "DR0-DR3 can be installed via SetThreadContext without debugger attach", "observed"},
        {"A12-18", "that path is not useful: no #DB delivery, VMP DR read, injected VEH needed", "inferred"},
        {"A12-19", "PAGE_GUARD changes only the PTE, no image bytes; RWX|GUARD = 0x140", "observed"},
        {"A12-20", "guard page is page-granular and one-shot; VMP filter may observe the exception", "observed"},
        {"A12-21", "a guard page cannot stop exactly at the dispatcher without a VEH re-arm loop", "inferred"},
    };
    return v;
}
const std::vector<DecisionStep>& startup_decision_tree() {
    static const std::vector<DecisionStep> v = {
        {1,  "PEB.BeingDebugged",                 "A12-11", "reject"},
        {2,  "clear ProcessInstrumentationCallback","A12-11","neutralise"},
        {3,  "TitanHide device / HIDE_INFO",       "A12-11", "neutralise"},
        {4,  "NtQueryInformationProcess(DebugPort)","A12-11", "reject"},
        {5,  "ProcessDebugObjectHandle",           "A12-11", "reject"},
        {6,  "unaligned debug-object out buffer",  "A12-11", "reject"},
        {7,  "debug object counters / close",      "A12-11", "neutralise"},
        {8,  "NtSetInformationThread(HideFromDebugger)", "A12-11", "neutralise"},
        {9,  "NtQueryInformationThread(hidden)",    "A12-11", "reject"},
        {10, "SystemKernelDebuggerInformation",    "A12-11", "reject"},
        {11, "ProcessDebugPort again / hide again","A12-11", "neutralise"},
        {12, "NtClose(0xDEADC0DE) invalid-handle trap", "A12-11", "reject"},
        {13, "set TF + RDTSC + single-step filter","A12-09 A12-11", "neutralise"},
        {14, "DR aggregate != 0",                  "A12-09", "reject"},
        {15, "DbgUiRemoteBreakin hook",            "A12-11", "reject"},
        {16, "continue to original entry",         "A12-11", "continue"},
    };
    return v;
}
bool check_native_image_crc_absent(const std::vector<std::uint32_t>& base_ref_rvas,
                                   bool* absent, std::string* err) {
    if (absent == nullptr || err == nullptr) return false;
    bool inside_crc = false;
    for (std::uint32_t rva : base_ref_rvas) {
        const bool in_slicing = (rva >= kCrcSlicingRva && rva <= kCrcWrapperRva + 0x20u);
        const bool in_bytewise = (rva >= kCrcBytewiseRva && rva <= kCrcBytewiseRva + 0x40u);
        if (in_slicing || in_bytewise) inside_crc = true;
    }
    *absent = !inside_crc;
    if (!*absent) {
        *err = "A12-05: an image-base reference lies inside a CRC routine body";
        return false;
    }
    return true;
}
bool check_ui_strings(const std::uint8_t* image, std::size_t image_size,
                      std::vector<std::string>* out, std::string* err) {
    if (out == nullptr || err == nullptr) return false;
    out->clear();
    struct Item { std::uint32_t rva; const char* text; const char* id; bool prefix; };
    const Item items[] = {
        {kStrFileCorruptedRva, "File Corrupted", "A12-06", false},
        {kStrModifiedRva, kTextModified, "A12-06", true},
        {kStrReloadRva, kTextReload, "A12-06", false},
        {kStrBadTimestampRva, kTextBadTimestamp, "A12-06", false},
        {kStrExcludedMemProt, kTextExcludedMemProt, "PM9", false},
        {kStrMemoryProtection, kTextMemoryProtection, "PM9", false},
        {kStrUltraLockByKey, kTextUltraLockByKey, "PM9", false},
        {kStrLockToSerialNo, kTextLockToSerialNo, "PM9", false},
        {0xCCA540u, kTextIsDebuggerPresent, "A12-14", false},
    };
    for (const Item& it : items) {
        if (it.prefix) {
            if (!image_eq(image, image_size, it.rva,
                          reinterpret_cast<const std::uint8_t*>(it.text),
                          std::strlen(it.text))) {
                *err = std::string(it.id) + ": UI prefix mismatch at RVA 0x" +
                       std::to_string(it.rva);
                return false;
            }
            out->push_back(it.text);
            continue;
        }
        std::string got;
        if (!read_ascii_z(image, image_size, it.rva, 128u, &got) || got != it.text) {
            *err = std::string(it.id) + ": UI/config string mismatch at RVA 0x" +
                   std::to_string(it.rva);
            return false;
        }
        out->push_back(got);
    }
    if (!image_eq(image, image_size, kStrFileCorruptedRva, kEvStrFileCorrupted, kEvStrFileCorruptedLen)) {
        *err = "A12-06: 'File Corrupted' raw byte anchor mismatch";
        return false;
    }
    return true;
}
bool check_peb_anti_debug_fields(const std::uint8_t* image, std::size_t image_size,
                                 std::vector<PebField>* out, std::string* err) {
    if (out == nullptr || err == nullptr) return false;
    out->clear();
    if (!image_eq(image, image_size, kNtGlobalFlagCodeRva, kEvNtGlobalFlag, kEvNtGlobalFlagLen)) {
        *err = "A12-14: generic NtGlobalFlag read byte run mismatch at 0x98FAAD";
        return false;
    }
    out->push_back({"BeingDebugged", 0x02u, "x86 PEB via FS:[0x30]; A12-11 first branch"});
    out->push_back({"NtGlobalFlag", 0x68u, "x86 PEB; scrub to 0 before resume (A12-14)"});
    out->push_back({"ProcessHeap", 0x18u, "x86 PEB; heap Flags at +0x40, ForceFlags at +0x44"});
    out->push_back({"HeapFlags", 0x40u, "Vista+ x86: HEAP_GROWABLE == 2"});
    out->push_back({"HeapForceFlags", 0x44u, "Vista+ x86: 0"});
    out->push_back({"NtGlobalFlag64", 0xBCu, "64-bit PEB (WOW64 parent), A12-14"});
    out->push_back({"ProcessHeap64", 0x30u, "64-bit PEB (WOW64 parent), A12-14"});
    return true;
}
bool check_debug_register_model(std::vector<DrCheck>* out, std::string* err) {
    if (out == nullptr || err == nullptr) return false;
    out->clear();
    for (unsigned slot = 0; slot < 4; ++slot) {
        DrCheck d{};
        d.slot = slot;
        d.dr7_local_bit  = 1u << (2u * slot);
        d.dr7_global_bit = 1u << (2u * slot + 1u);
        d.dr7_rw_mask    = 3u << (16u + 4u * slot);
        d.dr7_len_mask   = 3u << (18u + 4u * slot);
        out->push_back(d);
    }
    if ((*out)[0].dr7_local_bit != 0x1u || (*out)[0].dr7_rw_mask != 0x30000u ||
        (*out)[3].dr7_global_bit != 0x80u) {
        *err = "A12-08: DR7 bit encoding mismatch";
        return false;
    }
    return true;
}
bool dr_slot_enabled(std::uint32_t dr7, unsigned slot) {
    if (slot > 3u) return false;
    const std::uint32_t mask = 3u << (2u * slot);
    return (dr7 & mask) != 0u;
}
std::uint32_t dr_aggregate(const std::array<std::uint32_t, 4>& dr,
                           std::uint32_t dr7) {
    std::uint32_t agg = 0u;
    for (unsigned i = 0; i < 4; ++i) {
        if (dr_slot_enabled(dr7, i)) agg |= dr[i];
    }
    return agg;
}
bool dr_execute_config(std::uint32_t dr0_addr, unsigned slot, std::uint32_t* dr7_out) {
    if (slot > 3u || dr7_out == nullptr) return false;
    std::uint32_t dr7 = 1u << (2u * slot);
    const std::uint32_t field_shift = 16u + 4u * slot;
    dr7 &= ~(3u << field_shift);
    dr7 &= ~(3u << (field_shift + 2u));
    *dr7_out = dr7;
    (void)dr0_addr;
    return true;
}
std::uint32_t guard_page_for(std::uint32_t rva) {
    return rva & ~static_cast<std::uint32_t>(0xFFFu);
}
bool check_guard_page_model(std::uint32_t* protect_out, std::string* err) {
    if (protect_out == nullptr || err == nullptr) return false;
    const std::uint32_t page = guard_page_for(kDispatchRva);
    if (page != kGuardPageRva) {
        *err = "A12-19: dispatch guard page not 0x044B7000";
        return false;
    }
    const std::uint32_t prot = kProtectRwx | kPageGuard;
    *protect_out = prot;
    if constexpr (prot != static_cast<std::uint32_t>(0x140)) {
        *err = "A12-19: expected protection 0x140";
        return false;
    }
    return true;
}
const std::vector<GuardRegion>& gui_guard_regions() {
    static const std::vector<GuardRegion> v = {
        {0x063E5000u, 0x3000u, kProtectGuardRw, kMemPrivate, false},
        {0x066FB000u, 0x2000u, kProtectGuardRw, kMemPrivate, false},
        {0x069B5000u, 0x3000u, kProtectGuardRw, kMemPrivate, false},
        {0x069F5000u, 0x3000u, kProtectGuardRw, kMemPrivate, false},
        {0x06CDC000u, 0x2000u, kProtectGuardRw, kMemPrivate, false},
        {0x06DDB000u, 0x2000u, kProtectGuardRw, kMemPrivate, false},
        {0x06E15000u, 0x3000u, kProtectGuardRw, kMemPrivate, false},
        {0x06F1C000u, 0x2000u, kProtectGuardRw, kMemPrivate, false},
    };
    return v;
}
const std::vector<GuardRegion>& con_guard_regions() {
    static const std::vector<GuardRegion> v = {
        {0x05635000u, 0x3000u, kProtectGuardRw, kMemPrivate, false},
        {0x0573B000u, 0x2000u, kProtectGuardRw, kMemPrivate, false},
        {0x05BD5000u, 0x3000u, kProtectGuardRw, kMemPrivate, false},
        {0x05CDD000u, 0x2000u, kProtectGuardRw, kMemPrivate, false},
        {0x05D15000u, 0x3000u, kProtectGuardRw, kMemPrivate, false},
        {0x05E1C000u, 0x2000u, kProtectGuardRw, kMemPrivate, false},
        {0x05E55000u, 0x3000u, kProtectGuardRw, kMemPrivate, false},
        {0x05F5C000u, 0x2000u, kProtectGuardRw, kMemPrivate, false},
    };
    return v;
}
const std::vector<ProtectionBand>& protection_bands() {
    static const std::vector<ProtectionBand> v = {
        {0x007C1000u, 0x011F7000u, kProtectRwx, ".text made PAGE_EXECUTE_READWRITE"},
        {0x02600000u, 0x034C9000u, kProtectRwx, ".data tail through .c4- made PAGE_EXECUTE_READWRITE"},
        {0x025DC000u, 0x025E8000u, kProtectWriteCopy, "alternating PAGE_WRITECOPY band 1"},
        {0x025E9000u, 0x025EA000u, kProtectWriteCopy, "alternating PAGE_WRITECOPY band 2"},
        {0x0380A000u, 0x040B2000u, kProtectExecuteRead, ".XUT handler band (RX) in live GUI map"},
    };
    return v;
}
const char* protect_name(std::uint32_t protect) {
    switch (protect) {
        case 0x002u: return "PAGE_READONLY";
        case 0x004u: return "PAGE_READWRITE";
        case 0x008u: return "PAGE_WRITECOPY";
        case 0x020u: return "PAGE_EXECUTE_READ";
        case 0x040u: return "PAGE_EXECUTE_READWRITE";
        case 0x100u: return "PAGE_GUARD";
        case 0x104u: return "PAGE_READWRITE|PAGE_GUARD";
        case 0x140u: return "PAGE_EXECUTE_READWRITE|PAGE_GUARD";
        default: return "UNKNOWN";
    }
}
bool run_integrity(const std::uint8_t* image, std::size_t image_size,
                   const std::vector<std::uint32_t>& base_ref_rvas,
                   IntegrityReport* out, std::string* err) {
    if (out == nullptr || err == nullptr) return false;
    *out = IntegrityReport{};
    bool ok = true;
    ok = check_sdk_marker_table(image, image_size, &out->markers, err) && ok;
    ok = check_crc_primitives(image, image_size, &out->crc_primitives, err) && ok;
    ok = check_crc_call_sites(image, image_size, err) && ok;
    ok = check_duplicate_crc_tables(image, image_size, err) && ok;
    ok = check_native_image_crc_absent(base_ref_rvas, &out->native_image_crc_absent, err) && ok;
    ok = check_ui_strings(image, image_size, &out->ui_strings, err) && ok;
    ok = check_peb_anti_debug_fields(image, image_size, &out->peb_fields, err) && ok;
    ok = check_debug_register_model(&out->dr_checks, err) && ok;
    std::uint32_t guard_protect = 0;
    ok = check_guard_page_model(&guard_protect, err) && ok;
    out->guard_regions = gui_guard_regions();
    out->bands = protection_bands();
    out->all_checks_passed = ok;
    if (!ok && err->empty()) *err = "integrity: one or more checks failed";
    return ok;
}
}
}
