#pragma once
#include <cstdint>
#include "handlers/contexts/devirt_context_forwarder.hpp"
namespace devirt {
namespace wave2 {
namespace w213 {
struct AddEffects {
    std::uint32_t operand_a{0u};
    std::uint32_t operand_b{0u};
    std::uint32_t carry_in{0u};
    std::uint32_t result{0u};
    std::uint32_t stack_slot_addr{0u};
    std::uint32_t bytecode_addr{0u};
    std::uint32_t raw_operand{0u};
    std::uint32_t decrypted{0u};
    std::uint32_t key_in{0u};
    std::uint32_t esi_before{0u}, esi_after{0u};
    std::uint32_t edi_before{0u}, edi_after{0u};
    std::uint32_t adc_cf{0u}, adc_zf{0u}, adc_sf{0u}, adc_of{0u}, adc_af{0u};
    std::uint32_t sub_cf{0u}, sub_zf{0u}, sub_sf{0u}, sub_of{0u}, sub_af{0u};
    std::uint32_t xor_zf{0u}, xor_sf{0u}, xor_pf{0u};
};
AddEffects h363b0f_execute(devirt::vmctx::FullVmContext& ctx);
struct ShiftEffects {
    std::uint32_t operand{0u};
    std::uint32_t raw_count{0u};
    std::uint32_t result{0u};
    std::uint32_t dest_addr{0u};
    std::uint32_t esi_before{0u};
};
ShiftEffects h363b14_shift(devirt::vmctx::FullVmContext& ctx);
}
}
}
