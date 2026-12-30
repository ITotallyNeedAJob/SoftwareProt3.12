#ifndef S19_PROTECTED_PE_HPP
#define S19_PROTECTED_PE_HPP
#include <cstdint>
#include <vector>
#include "vm_compiler.hpp"
namespace s19 {
bool build_protected_pe(const r008::CompileResult& result, std::vector<r008::u8>& out);
bool validate_protected_pe(const std::vector<r008::u8>& pe, r008::u32& vmp0_size, r008::u32& vmp1_size, r008::u32& entry_rva);
}
#endif
