#pragma once
#include <cstddef>
#include <cstdint>
namespace n11{
struct Summary{std::size_t unresolved_before;std::size_t unresolved_after;std::size_t instructions_resolved;std::size_t handlers_resolved;std::size_t contexts_built;std::size_t contexts_reached;std::size_t contexts_verified;std::size_t vectors;std::size_t vector_failures;};
const Summary& summary() noexcept;
const char* effect_for_rva(std::uint32_t rva) noexcept;
const char* kernel_for_rva(std::uint32_t rva) noexcept;
bool kernel_registered(const char* id) noexcept;
std::size_t kernel_count() noexcept;
std::size_t semantic_count() noexcept;
std::size_t vector_count() noexcept;
}
