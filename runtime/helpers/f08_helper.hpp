#pragma once
#include "devirt/vm_context_full.hpp"
namespace devirt::native {
using X86Context = devirt::vmctx::FullVmContext;
void vm_f08_helper(X86Context& ctx);
}
