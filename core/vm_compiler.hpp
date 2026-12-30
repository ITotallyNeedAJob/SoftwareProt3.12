#ifndef R008_VM_COMPILER_HPP
#define R008_VM_COMPILER_HPP
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace r008 {
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using usize = std::size_t;
struct Evidence {
    const char* id;
    const char* claim;
    const char* source;
    const char* confidence;
};
extern const Evidence kEvidence[];
extern const usize kEvidenceCount;
const char* evidence_for(const char* id);
constexpr u32 kImageBase = 0x007C0000u;
constexpr u32 kRvaCompileToVm = 0x00811710u;
constexpr u32 kRvaClassTable = 0x00811DE8u;
constexpr u32 kRvaClassJump = 0x00811DC8u;
constexpr u32 kRvaOperandWidth = 0x00811F0Cu;
constexpr u32 kRvaAltClass = 0x00811F2Cu;
constexpr u32 kVaFnHashLookup = 0x00FD1540u;
constexpr u32 kVaClass6Emitter = 0x00FD1CE2u;
constexpr u32 kCommandCount = 250u;
constexpr u32 kOpcodeCount = 256u;
constexpr u32 kClassCount = 8u;
constexpr u64 kFnvOffsetBasis = 0xCBF29CE484222325ULL;
constexpr u64 kFnvPrime      = 0x00000100000001B3ULL;
constexpr u32 kLcgMult = 0x000343FDu;
constexpr u32 kLcgAdd  = 0x00269EC3u;
constexpr u32 kCtxBias    = 0x5A1E4780u;
constexpr u32 kFoldA      = 0x07E4DB66u;
constexpr u32 kFoldB      = 0x52396C1Eu;
constexpr u32 kTableDisp  = 0x1Fu;
constexpr u32 kRekeyBias  = 0x67F0BCDBu;
constexpr u32 kKeySbb     = 0x1DA3D11Au;
constexpr u32 kDispatchAddend = 0x00014A7Eu;
constexpr u32 kFlagCF = 0u, kFlagPF = 2u, kFlagAF = 4u;
constexpr u32 kFlagZF = 6u, kFlagSF = 7u, kFlagOF = 11u;
constexpr u32 kParityMask = 0x9669u;
constexpr usize kBcRecordSize = 0x70u;
constexpr u32 kBcOffCmd   = 0x58u;
constexpr u32 kBcOffSub   = 0x60u;
constexpr u32 kBcOffReg   = 0x66u;
constexpr u32 kBcOffImm64 = 0x40u;
constexpr u32 kBcOffImm64Byte = 0x64u;
constexpr u32 kBcOffImm65Byte = 0x65u;
constexpr u32 kBcOffMarker = 0x67u;
constexpr u32 kBcOffLink  = 0x48u;
constexpr u8  kBcMarker   = 0xFFu;
constexpr u32 kVmRegOffset = 0x30u;
constexpr u32 kVmSlotWidth = 8u;
constexpr usize kTemplateCount = 47u;
extern const u8 kCmdClass[250];
extern const u32 kClassTarget[8];
extern const u8 kOperandWidth[15];
extern const u8 kAltClass[205];
struct DecodedInsn {
    u16 command_id;
    u16 operand_flags;
    u8 reg;
    u8 width_code;
    u64 immediate;
    bool has_immediate;
};
struct Flags {
    u16 known;
    u16 value;
};
struct Lcg {
    u32 state;
};
struct FeistelKey {
    u8 nonce[8];
    u32 seed;
    u32 step;
};
struct KeySchedule {
    u32 round_keys[32];
    u32 seed;
    u32 step;
};
struct PatchSite {
    usize offset;
    u8 width;
    u8 nibble_mask;
};
struct StubTemplate {
    std::vector<u8> bytes;
    std::vector<u8> wild;
    std::vector<PatchSite> patches;
    u32 kind;
    const char* name;
};
struct Fixup {
    usize offset;
    u8 width;
    u64 value;
    u32 label;
};
struct ByteVec {
    std::vector<u8> bytes;
};
struct VmCommand {
    u32 id;
    u32 subtype;
    u8 reg;
    u64 imm;
    u32 label;
};
struct OpcodeMap {
    u32 table_rva;
    u32 handlers[256];
};
struct Section {
    std::string name;
    u32 flags;
    std::vector<u8> data;
};
struct CompileResult {
    std::vector<VmCommand> commands;
    std::vector<u8> bytecode;
    std::vector<u8> stub_pool;
    std::vector<Fixup> stub_fixups;
    std::vector<u8> encrypted;
    std::vector<Section> sections;
    OpcodeMap map;
    Flags flags;
};
struct CompileOptions {
    bool encrypt = true;
    u32 seed = 1u;
    u32 table_rva = 0u;
    u32 entry_patch_base = 0u;
};
u32 pack_handler_key(u16 command_id, u16 operand_flags, u8 reg);
u64 fnv1a64_step(u64 hash, const void* data, usize len);
bool command_class(u16 command_id, u8& cls, u32& target_va);
u32 reg_width_bytes(u8 width_code);
u8 operand_width(u16 command_id);
bool hash_lookup_handler(u64 packed_key, u32 bucket_mask,
                         const std::vector<u64>& keys,
                         const std::vector<u32>& handlers,
                         u32& handler_index, u64& hash_used);
u32 resolve_artifact_handler(u32 table_rva, const u8* table, usize len, u8 op);
bool build_opcode_map(const u8* table_bytes, usize len, u32 table_rva,
                      OpcodeMap& out);
u8 parity8(u8 value);
u32 fold_value(u32 a, u32 b, u16 command_id);
void flags_add(Flags& f, u32 a, u32 b, u32 result, u8 width);
void flags_logic(Flags& f, u32 result, u8 width);
class RegisterArena {
public:
    explicit RegisterArena(usize slots);
    u64 alloc(u8 reg, u8 width_code, bool* ok = nullptr);
    usize used() const { return used_; }
private:
    std::vector<u8> slots_;
    usize used_;
};
class BytecodeWriter {
public:
    void emit(const VmCommand& cmd);
    void define_label(u32 label);
    void add_fixup(usize record_index, u32 label, u8 width, i64 addend);
    usize resolve_fixups();
    const std::vector<u8>& data() const { return bytes_; }
    usize command_count() const { return commands_.size(); }
private:
    std::vector<VmCommand> commands_;
    std::vector<u8> bytes_;
    struct Label { u32 id; usize offset; };
    std::vector<Label> labels_;
    struct BcFixup {
        usize offset; u32 label; u8 width; i64 addend; bool resolved;
    };
    std::vector<BcFixup> fixups_;
    void store_immediate(u8* rec, u32 subtype, u64 imm);
};
bool decode_hex_template(const char* ascii, StubTemplate& out);
usize build_template_catalog(std::vector<StubTemplate>& out);
void emit_stub(ByteVec& out, const StubTemplate& tpl,
               const std::vector<u64>& patch_values,
               std::vector<Fixup>& fixups);
void emit_dispatcher_stubs(ByteVec& out, std::vector<Fixup>& fixups);
u32 table_base_from_registers(u32 edi0, u32 esi);
u32 decode_stream_word(const u8* stream259, usize len, u8 selector);
u32 dispatch_target(u32 handler_base_slot, u32 extra = 0u);
u32 next_selector(u32 key_word);
u32 lcg_next(Lcg& lcg);
void key_schedule_init(KeySchedule& ks, const FeistelKey& key);
u64 feistel_encrypt(u64 plain, const KeySchedule& ks);
u64 feistel_decrypt(u64 cipher, const KeySchedule& ks);
void encrypt_bytecode(const std::vector<u8>& plain, const KeySchedule& ks,
                      std::vector<u8>& out);
void emit_vm_sections(const std::vector<u8>& stubs,
                      const std::vector<u8>& bytecode,
                      CompileResult& result);
void compile_function(const std::vector<DecodedInsn>& input,
                      const CompileOptions& options,
                      CompileResult& result);
}
#endif
