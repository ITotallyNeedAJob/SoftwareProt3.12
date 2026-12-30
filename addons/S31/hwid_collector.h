#ifndef S31_HWID_COLLECTOR_H
#define S31_HWID_COLLECTOR_H
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace s31 {
constexpr size_t kMaxBlocks = 16;
constexpr uint32_t kTypeMask = 3;
enum BlockType { BLOCK_CPU = 0, BLOCK_HOST = 1, BLOCK_MAC = 2, BLOCK_HDD = 3 };
uint32_t blockOf(const void* data, size_t size, uint32_t type);
std::vector<uint32_t> collectInternal();
size_t startBlock();
std::string encode(const std::vector<uint32_t>& blocks, size_t start);
std::string currentHwid();
bool isCorrect(const std::vector<uint8_t>& probe);
void rawInputs(std::vector<uint32_t>& cpuid1, std::vector<uint8_t>& host, uint32_t& volumeSerial, std::vector<std::vector<uint8_t>>& macs);
}
#endif
