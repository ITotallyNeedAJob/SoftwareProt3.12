#pragma once
#include <cstddef>
#include <cstdint>
namespace v312 {
inline constexpr std::size_t kSelectorCount = 256u;
inline constexpr std::size_t kTableBytes = 1024u;
inline constexpr std::uint32_t kOutTestAppDiskSize = 885248u;
inline constexpr std::uint32_t kOutTestAppImageSize = 2076672u;
inline constexpr std::uint32_t kImageBasePreferred = 0x400000u;
inline constexpr std::uint32_t kImageBaseRuntime = 0xfc0000u;
inline constexpr std::uint32_t kRelocDelta = kImageBaseRuntime - kImageBasePreferred;
inline constexpr char kOutTestAppDiskSha256[] = "588b69402af85af64c74eadc81b09819d6b4aab81fd2e7481e8cf33b8520732b";
inline constexpr char kOutTestAppFlatSha256[] = "b656350040b46a64037c46a7827fc51896735ae3a01bdd3964b1237349daaa0e";
inline constexpr char kOutTestAppLiveFlatSha256[] = "4b471aad2862a135449a4046dfc1dc616caae115ebb3550423ad51d4dd87875a";
inline constexpr char kTable1Sha256[] = "a011c04833fcf2cde207dd9a868db8434b5607f4c45a5687433fffc4394ef43f";
inline constexpr char kTable2Sha256[] = "2775bde90e06488d72d52c30e788907d2dddd58b7cc1eb79bc8620badf187cb5";
inline constexpr std::uint32_t kTable1Rva = 0x760a4u;
inline constexpr std::uint32_t kTable2Rva = 0x1eda04u;
inline constexpr std::uint32_t kTable1FirstHandler = 0x000a6783u;
inline constexpr std::uint32_t kTable1LastHandler = 0x00078ce6u;
inline constexpr std::uint32_t kTable2FirstHandler = 0x001ee2b6u;
inline constexpr std::uint32_t kTable2LastHandler = 0x001243a1u;
inline constexpr std::uint32_t kTable1TextHandlerOpcode = 0xf4u;
inline constexpr std::uint32_t kTable1TextHandlerRva = 0x140bu;
inline constexpr std::uint32_t kPayloadRva = 0x121000u;
inline constexpr std::uint32_t kPayloadFileOff = 0x600u;
inline constexpr std::uint32_t kRelocDirRva = 0x1fa000u;
inline constexpr std::uint32_t kRelocDirSize = 0x78u;
inline constexpr std::uint32_t kExpectedRelocCount = 22u;
inline constexpr std::uint32_t kSectionCount = 8u;
inline constexpr std::uint32_t kSizeOfHeaders = 0x400u;
struct SectionBand {
const char* name;
std::uint32_t rva;
std::uint32_t vsize;
std::uint32_t raw_ptr;
std::uint32_t raw_size;
std::uint32_t characteristics;
};
inline constexpr SectionBand kSections[kSectionCount] = {
{".text", 0x1000u, 0x764cu, 0x0u, 0x0u, 0x60000020u},
{".rdata", 0x9000u, 0x3128u, 0x0u, 0x0u, 0x40000040u},
{".data", 0xd000u, 0x2d20u, 0x0u, 0x0u, 0xc0000040u},
{".vmp0", 0x10000u, 0x10fe2bu, 0x0u, 0x0u, 0x60000020u},
{".vmp1", 0x120000u, 0x34u, 0x400u, 0x200u, 0xc0000040u},
{".vmp2", 0x121000u, 0xd75f8u, 0x600u, 0xd7600u, 0x60000020u},
{".rsrc", 0x1f9000u, 0x4eau, 0xd7c00u, 0x400u, 0x40000040u},
{".reloc", 0x1fa000u, 0x78u, 0xd8000u, 0x200u, 0x42000040u}};
struct StreamSpec {
const char* name;
std::uint32_t stream_rva;
std::uint32_t payload_rel_off;
std::uint32_t file_off;
std::uint32_t dst_rva;
std::uint32_t dst_vsize;
std::uint32_t out_len;
bool mapped;
};
inline constexpr std::uint32_t kStreamCount = 5u;
inline constexpr StreamSpec kStreams[kStreamCount] = {
{".rdata", 0x128b13u, 0x7b13u, 0x8113u, 0x9000u, 0x3128u, 0x3200u, true},
{".text", 0x14178cu, 0x2078cu, 0x20d8cu, 0x1000u, 0x764cu, 0x7800u, true},
{"_metadata", 0x13a73eu, 0x1973eu, 0x19d3eu, 0x0u, 0x0u, 0x1dcu, false},
{".data", 0x14d220u, 0x2c220u, 0x2c820u, 0xd000u, 0x2d20u, 0xe00u, true},
{".vmp0", 0x157b84u, 0x36b84u, 0x37184u, 0x10000u, 0x10fe2bu, 0x110000u, true}};
struct EntryHead {
const char* name;
std::uint32_t head_rva;
std::uint32_t expected_count;
const char* stop_reason;
};
inline constexpr std::uint32_t kStaticHeadCount = 4u;
inline constexpr EntryHead kStaticHeads[kStaticHeadCount] = {
{"ProtectedCode", 0x87828u, 505u, "control_op_f4_at_00087bee"},
{"ParseStatus", 0xaff97u, 823u, "control_op_33_at_000b05db"},
{"ProcessSerialNumber", 0x9c23fu, 210u, "control_op_33_at_0009c3e3"},
{"startup_1e754", 0x1e754u, 158u, "control_op_33_at_0001e891"}};
struct TraceExpectation {
const char* name;
std::size_t count;
std::size_t distinct_rvas;
std::size_t distinct_opcodes;
std::size_t fallthrough_count;
std::size_t branch_count;
std::size_t last_count;
};
inline constexpr std::uint32_t kTraceExpectationCount = 3u;
inline constexpr TraceExpectation kTraceExpectations[kTraceExpectationCount] = {
{"startup_1e754", 7161u, 1023u, 63u, 7126u, 34u, 1u},
{"ProtectedCode_87828", 75923u, 15433u, 166u, 75399u, 523u, 1u},
{"ProcessSerialNumber_9c23f", 182703u, 11454u, 163u, 181305u, 1397u, 1u}};
inline constexpr std::uint32_t kTotalTraceCount = 265787u;
inline constexpr std::uint32_t kTotalStaticCount = 1696u;
inline constexpr std::uint32_t kLengthHistogram1 = 213u;
inline constexpr std::uint32_t kLengthHistogram2 = 30u;
inline constexpr std::uint32_t kLengthHistogram3 = 8u;
inline constexpr std::uint32_t kLengthHistogram5 = 5u;
}
