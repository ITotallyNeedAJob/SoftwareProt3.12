#include "handlers/n11_kernels.hpp"
#include "handlers/n11_registry.hpp"
#include "handlers/n11_semantics.hpp"
#include "handlers/n11_vectors.hpp"
#include <cstring>
namespace n11{
namespace{
constexpr Summary kSummary{67u,3u,64u,23u,672u,624u,624u,39u,0u};
}
const Summary& summary() noexcept{return kSummary;}
const char* effect_for_rva(std::uint32_t rva) noexcept{for(const auto&s:kSem){if(s.rva==rva&&s.effect!=nullptr)return s.effect;}return nullptr;}
const char* kernel_for_rva(std::uint32_t rva) noexcept{for(const auto&s:kSem){if(s.rva==rva&&s.kernel!=nullptr)return s.kernel;}return nullptr;}
bool kernel_registered(const char* id) noexcept{if(id==nullptr)return false;for(const auto&k:kKernels){if(k.id!=nullptr&&std::strcmp(k.id,id)==0)return true;}return false;}
std::size_t kernel_count() noexcept{std::size_t n=0u;for(const auto&k:kKernels)if(k.id!=nullptr)++n;return n;}
std::size_t semantic_count() noexcept{std::size_t n=0u;for(const auto&s:kSem)if(s.rva!=0u&&s.effect!=nullptr)++n;return n;}
std::size_t vector_count() noexcept{std::size_t n=0u;for(const auto&v:kVectors)if(v.eff!=0u||v.a!=0u||v.b!=0u||v.c!=0u||v.d!=0u)++n;return n;}
}
