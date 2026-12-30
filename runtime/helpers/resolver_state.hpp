#pragma once
#include "devirt/vm_context_full.hpp"
namespace devirt::native {
using X86Context = devirt::vmctx::FullVmContext;
void vm_native_call_resolver(X86Context& ctx);
}
