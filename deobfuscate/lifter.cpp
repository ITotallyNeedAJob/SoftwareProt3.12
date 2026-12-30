#include <string>
#include "lifter.hpp"
#include "json_util.hpp"
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <utility>
namespace b01 {
namespace {
std::string hex32(std::uint32_t value) {
    std::ostringstream out;
    out << "0x" << std::hex << std::setfill('0') << std::setw(8) << value;
    return out.str();
}
std::string hex8(unsigned int value) {
    std::ostringstream out;
    out << std::hex << std::setfill('0') << std::setw(2) << value;
    return out.str();
}
bool has_token(const std::string& cls, const char* token) noexcept {
    const std::string t(token);
    std::size_t pos = 0u;
    while (pos < cls.size()) {
        const std::size_t end = cls.find('|', pos);
        const std::size_t n = (end == std::string::npos ? cls.size() : end) - pos;
        if (cls.compare(pos, n, t) == 0) return true;
        if (end == std::string::npos) break;
        pos = end + 1u;
    }
    return false;
}
unsigned int slot_of(const DecodedInsn& insn) noexcept {
    return insn.operand_size >= 1u ? insn.operand[0] : 0u;
}
std::uint32_t imm32_of(const DecodedInsn& insn) noexcept {
    if (insn.operand_size < 4u) return 0u;
    return static_cast<std::uint32_t>(insn.operand[0]) |
           (static_cast<std::uint32_t>(insn.operand[1]) << 8u) |
           (static_cast<std::uint32_t>(insn.operand[2]) << 16u) |
           (static_cast<std::uint32_t>(insn.operand[3]) << 24u);
}
std::uint32_t imm16_of(const DecodedInsn& insn) noexcept {
    if (insn.operand_size < 2u) return 0u;
    return static_cast<std::uint32_t>(insn.operand[0]) |
           (static_cast<std::uint32_t>(insn.operand[1]) << 8u);
}
}
KernelRef Lifter::kernel_for_class(const std::string& cls) noexcept {
    static constexpr KernelRef kH01{"H01", "F08-class", "ebp_pop_bswap", 0x04284B13u};
    static constexpr KernelRef kH04{"H04", "F08-style", "rolling_xor_alu", 0x0426232Au};
    static constexpr KernelRef kH07{"H07", "F06-class", "xor_rotate_bswap", 0x042F1AB0u};
    static constexpr KernelRef kH08{"H08", "F03-class", "byte_fetch_slot_stage", 0x0450FD74u};
    static constexpr KernelRef kH09{"H09", "F11-class", "dword_operand_fetch", 0x043E108Eu};
    static constexpr KernelRef kH12{"H12", "F03-derived", "extended_byte_fetch", 0x04418652u};
    static constexpr KernelRef kH14{"H14", "F09-class", "helper_gated", 0x042F851Bu};
    static constexpr KernelRef kH17{"H17", "F09/F10-class", "context_con", 0x0431312Cu};
    if (has_token(cls, "FETCH8")) return kH12;
    if (has_token(cls, "FETCH16") || has_token(cls, "FETCH32")) return kH09;
    if (has_token(cls, "REGFILE")) return kH08;
    if (has_token(cls, "SET_EBP")) return kH01;
    if (has_token(cls, "SET_ESI")) return kH14;
    if (has_token(cls, "CALL")) return kH17;
    if (has_token(cls, "STACK")) return kH01;
    if (has_token(cls, "FLAGS")) return kH04;
    if (has_token(cls, "ALU")) return kH07;
    return kH04;
}
bool Lifter::load_semantics(const std::string& path, std::string* error) {
    std::string document;
    if (!json::read_file(path, document, error)) return false;
    json::Value root;
    if (!json::parse(document, root, error)) return false;
    if (!root.is_object()) {
        if (error != nullptr) *error = "semantics root must be an object";
        return false;
    }
    by_opcode_.clear();
    by_handler_.clear();
    const auto read_entry = [&path](const json::Value& value, SemanticEntry& out,
                                    std::string* err) -> bool {
        if (!value.is_object()) {
            if (err != nullptr) *err = "semantic entry must be an object";
            return false;
        }
        const json::Value* mnemonic = value.find("mnemonic");
        if (mnemonic == nullptr || !mnemonic->is_string()) {
            if (err != nullptr) *err = "semantic entry lacks mnemonic string";
            return false;
        }
        out.mnemonic = mnemonic->text;
        const json::Value* cls = value.find("class");
        out.handler_class = (cls != nullptr && cls->is_string()) ? cls->text : std::string();
        const json::Value* source = value.find("source");
        out.source = (source != nullptr && source->is_string()) ? source->text : path;
        return true;
    };
    const json::Value* source = root.find("source");
    semantics_source_ = (source != nullptr && source->is_string())
                            ? source->text
                            : path;
    if (const json::Value* opcodes = root.find("opcodes"); opcodes != nullptr) {
        if (!opcodes->is_object()) {
            if (error != nullptr) *error = "semantics 'opcodes' must be an object";
            return false;
        }
        for (const auto& kv : opcodes->object) {
            SemanticEntry entry;
            if (!read_entry(kv.second, entry, error)) return false;
            by_opcode_[kv.first] = std::move(entry);
        }
    }
    if (const json::Value* handlers = root.find("handlers"); handlers != nullptr) {
        if (!handlers->is_object()) {
            if (error != nullptr) *error = "semantics 'handlers' must be an object";
            return false;
        }
        for (const auto& kv : handlers->object) {
            json::Value key;
            key.type = json::Value::Type::String;
            key.text = kv.first;
            unsigned int rva = 0u;
            if (!json::u32(key, rva, error)) return false;
            SemanticEntry entry;
            if (!read_entry(kv.second, entry, error)) return false;
            by_handler_[static_cast<std::uint32_t>(rva)] = std::move(entry);
        }
    }
    if (by_opcode_.empty() && by_handler_.empty()) {
        if (error != nullptr) *error = "semantics file has no opcodes or handlers map";
        return false;
    }
    semantics_loaded_ = true;
    return true;
}
std::string Lifter::escape_comment(const std::string& text) noexcept {
    std::string out;
    out.reserve(text.size());
    for (const char c : text) {
        if (c == '\n' || c == '\r') {
            out.push_back(' ');
        } else if (c == '*' && !out.empty() && out.back() == '/') {
            out.push_back(' ');
            out.push_back(c);
        } else {
            out.push_back(c);
        }
    }
    return out;
}
SemanticEntry Lifter::lookup(const DecodedInsn& insn) const {
    const auto handler = by_handler_.find(insn.handler_rva);
    if (handler != by_handler_.end()) return handler->second;
    const auto opcode = by_opcode_.find(hex8(insn.opcode));
    if (opcode != by_opcode_.end()) return opcode->second;
    SemanticEntry unknown;
    unknown.mnemonic = "VM_UNRESOLVED";
    unknown.source = "no evidence map entry for handler/opcode";
    return unknown;
}
std::string Lifter::statement(const std::string& mnemonic, const DecodedInsn& insn,
                              FullVmContext& ctx, std::size_t& unresolved) noexcept {
    const unsigned int slot = slot_of(insn);
    if (mnemonic == "POP_REG" && insn.operand_size >= 1u) {
        const std::uint32_t value = ctx.pop();
        if (slot < ctx.R.size()) ctx.R[slot] = value;
        return "R[" + std::to_string(slot) + "] = POP32();";
    }
    if ((mnemonic == "PUSH_REG" || mnemonic == "PUSH_IMM8") && insn.operand_size >= 1u) {
        const std::uint32_t value = slot < ctx.R.size() ? ctx.R[slot] : 0u;
        ctx.push(value);
        return "PUSH32(R[" + std::to_string(slot) + "]);";
    }
    if (mnemonic == "PUSH_IMM32") {
        const std::uint32_t value = imm32_of(insn);
        ctx.push(value);
        return "PUSH32(" + hex32(value) + ");";
    }
    if (mnemonic == "PUSH_IMM16") {
        const std::uint32_t value = imm16_of(insn);
        ctx.push(value);
        return "PUSH32(" + hex32(value) + ");";
    }
    if (mnemonic == "VM_JMP") {
        const std::uint32_t target = ctx.pop();
        ctx.bc_ip = target;
        return "bc_ip = POP32();  /* VM EIP <- TOS */";
    }
    if (mnemonic == "VM_EXIT") {
        return "return;  /* VM_EXIT: restore host context */";
    }
    if (mnemonic == "VM_ADD") {
        const std::uint32_t a = ctx.pop();
        const std::uint32_t b = ctx.pop();
        ctx.push(a + b);
        return "{ u32 a_=POP32(), b_=POP32(); PUSH32(a_+b_); }  "
               "/* approximate operand order */";
    }
    ++unresolved;
    ctx.push(0u);
    std::ostringstream out;
    out << "vm_unresolved(0x" << hex8(insn.opcode) << ", R, ds, &dsp, &bc_ip);  /* "
        << escape_comment(mnemonic) << ": exact semantics UNRESOLVED */";
    return out.str();
}
bool Lifter::lift(const std::string& image_path, const OpcodeTableSource& table,
                  std::uint32_t head_rva, const std::vector<DecodedInsn>& insns,
                  std::string& c_source, LiftStats& stats, std::string* error) const {
    if (!table.loaded()) {
        if (error != nullptr) *error = "no opcode table supplied to lifter";
        return false;
    }
    if (insns.empty()) {
        if (error != nullptr) *error = "empty decoded stream";
        return false;
    }
    FullVmContext ctx;
    ctx.bc_ip = head_rva;
    stats = LiftStats{};
    stats.instruction_count = insns.size();
    std::ostringstream out;
    out << "/* ============================================================================\n"
        << " * deobfuscated VM stream -- generated by b01_decoder (Phase B core pipeline)\n"
        << " *\n"
        << " * input image : " << escape_comment(image_path) << "\n"
        << " * opcode table: " << escape_comment(table.source_path()) << " ["
        << escape_comment(table.format()) << "]\n"
        << " * table base  : " << hex32(table.base_rva()) << "\n"
        << " * bytecode head RVA: " << hex32(head_rva) << "\n"
        << " * decoded instructions: " << insns.size() << "\n"
        << " * semantics  : " << escape_comment(semantics_source_) << "\n"
        << " * kernels    : handlers_all.hpp (r016) family registrations, reused via\n"
        << " *              shipped deobfuscate/lifter.cpp statement templates (r017 lift state)\n"
        << " * ============================================================================ */\n"
        << "\n"
        << "#include <stdint.h>\n"
        << "#include <stddef.h>\n"
        << "#include <stdlib.h>\n"
        << "\n"
        << "typedef uint32_t u32;\n"
        << "static u32  R[128];     /* VM register file: native [ESP + slot] */\n"
        << "static u32  ds[512];    /* VM data stack: native [EBP] */\n"
        << "static int  dsp;        /* data-stack index; ds[dsp] is TOS */\n"
        << "static u32  bc_ip;      /* VM bytecode pointer (ESI) */\n"
        << "\n"
        << "#define PUSH32(v)  (ds[--dsp] = (u32)(v))\n"
        << "#define POP32()    (ds[dsp++])\n"
        << "#define SLOT(b)    ((u32)((b)[1]))\n"
        << "\n"
        << "/* ---- opcode -> handler RVA, supplied table (no invented entries) ---- */\n"
        << "static const u32 VM_HANDLERS[256] = {\n";
    for (std::size_t i = 0u; i < 256u; i += 8u) {
        out << "    ";
        for (std::size_t j = 0u; j < 8u; ++j) {
            if (j != 0u) out << ", ";
            out << hex32(table.handler_rva(static_cast<std::uint8_t>(i + j)));
        }
        out << (i + 8u < 256u ? "," : "") << "\n";
    }
    out << "};\n\n";
    out << "static void vm_unresolved(u32 op, u32 *r, u32 *s, int *sp, u32 *ip) {\n"
        << "    const u32 handler_rva = VM_HANDLERS[op & 255u];\n"
        << "    (void)r; (void)ip;\n"
        << "    if (handler_rva == 0u || *sp <= 0) return;\n"
        << "    s[--(*sp)] = 0u;\n"
        << "}\n\n";
    out << "/* ============================================================================\n"
        << " * vm_stream_" << hex32(head_rva) << " -- " << insns.size()
        << " decoded instructions\n"
        << " * Bytecode head RVA " << hex32(head_rva)
        << "; handler resolution via the supplied VM_HANDLERS table.\n"
        << " * ============================================================================ */\n"
        << "static void vm_stream_" << hex32(head_rva) << "(void)\n"
        << "{\n"
        << "    dsp = 512;\n"
        << "    bc_ip = " << hex32(head_rva) << ";\n";
    for (const DecodedInsn& insn : insns) {
        const SemanticEntry semantic = lookup(insn);
        const KernelRef kernel = kernel_for_class(semantic.handler_class);
        const std::string text = statement(semantic.mnemonic, insn, ctx, stats.unresolved);
        out << "    /* bc=" << hex32(insn.bc_rva)
            << " op=" << hex8(insn.opcode)
            << " bytes=" << insn.bytes_hex
            << " H=" << hex32(insn.handler_rva)
            << " len=" << static_cast<unsigned int>(insn.length)
            << " sec=" << escape_comment(insn.section)
            << " " << escape_comment(semantic.mnemonic) << " */\n"
            << "    /* kernel " << kernel.id << " [" << kernel.family << " "
            << kernel.name << " @ " << hex32(kernel.evidence_rva)
            << "] evidence: " << escape_comment(semantic.source) << " */\n"
            << "    " << text << "\n";
        stats.opcodes.push_back(insn.opcode);
        stats.handler_rvas.push_back(insn.handler_rva);
        stats.mnemonics.push_back(semantic.mnemonic);
        if (!ctx.valid()) {
            if (error != nullptr) {
                *error = "lift context data stack left its bounds at bc RVA " +
                         hex32(insn.bc_rva);
            }
            return false;
        }
    }
    stats.final_dsp = ctx.dsp;
    stats.final_bc_ip = ctx.bc_ip;
    out << "}\n\n";
    out << "/* LIFT VERIFICATION: instructions=" << stats.instruction_count
        << " unresolved=" << stats.unresolved
        << " final_dsp=" << stats.final_dsp
        << " final_bc_ip=" << hex32(stats.final_bc_ip) << " */\n";
    c_source = out.str();
    return true;
}
}
