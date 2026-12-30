#include "vm_compiler.hpp"
#include <algorithm>
#include <array>
#include <cstring>
namespace r008 {
const Evidence kEvidence[] = {
    {"VC-01", "image base 0x7C0000, file offset == RVA", "SHIPPED EVIDENCE VC-01", "observed"},
    {"VC-02", "CompileToVM VA 0xFD1710 / RVA 0x811710", "evidence run: compiler entry", "observed"},
    {"VC-03", "250-byte command->class table at RVA 0x811DE8; 250/250 IDs map to 8 classes", "SHIPPED EVIDENCE VC-03", "observed"},
    {"VC-04", "8-dword class jump table at RVA 0x811DC8, targets 0xFD178C..0xFD1D78", "SHIPPED EVIDENCE VC-04", "observed"},
    {"VC-05", "205-entry alternate class table 0x811F2C; 15-entry operand table 0x811F0C", "SHIPPED EVIDENCE VC-05", "observed"},
    {"VC-06", "FNV-1a handler lookup at VA 0xFD1540: basis CBF29CE484222325, prime 100000001B3", "SHIPPED EVIDENCE VC-06", "observed"},
    {"VC-07", "Packed key ((flags&3FFF)|(reg<<14))<<10 | (cmd&3FF); class 6 returns [ecx+0x10+edx*4] with ret 4", "SHIPPED EVIDENCE VC-07", "observed"},
    {"VC-08", "VmCommand record is 0x70 bytes: cmd +0x58, sub +0x60, reg +0x66, marker 0xff +0x67, imm64 +0x40", "SHIPPED EVIDENCE VC-08", "inferred ()"},
    {"VC-09", "Register slots are 8-byte; width enum 0/1/2/3 -> 1/2/4/8; slot table marks 0xff used", "SHIPPED EVIDENCE VC-09", "inferred ()"},
    {"VC-10", "CalcValue op IDs 4=add,5=xor,6 0x12=and,0x13 0x43=sub,0x1c=shl,0x3b=not,0x3c=neg,0x41=or", "SHIPPED EVIDENCE VC-10", "inferred ()"},
    {"VC-11", "CalcFlags uses x86 EFLAGS bit positions CF0 PF2 AF4 ZF6 SF7 OF11 and parity mask 0x9669", "SHIPPED EVIDENCE VC-10", "observed"},
    {"VC-12", "Dispatcher stub H = [esp+4] + 0x14A7E; fetch byte at [ebp-6]", "SHIPPED EVIDENCE VC-12 RVA 0x44B7A77", "observed"},
    {"VC-13", "Fold constants 0x07E4DB66 + 0x52396C1E = 0x5A1E4784 (ESI_0); EDI_table = EDI_0-4", "captured image band: constant-fold pair", "observed"},
    {"VC-14", "Opcode lookup: selector at CTX+9, index=S-1, dword read [edi+eax-0x1f], 259-byte stream", "SHIPPED EVIDENCE VC-14", "observed"},
    {"VC-15", "Rolling key: lea ebx,[ecx+edx*2-0x67F0BCDB]; sbb ebx,0x1DA3D11A; setno bl", "SHIPPED EVIDENCE VC-15", "observed"},
    {"VC-16", "VM interpreter is generated from 47 ASCII-hex stub templates; FF2425 is VM entry", "SHIPPED EVIDENCE VC-16", "inferred ()"},
    {"VC-17", "MSVC LCG: state = state*0x343FD + 0x269EC3; rand15 = (state>>16)&0x7fff", "SHIPPED EVIDENCE VC-17", "observed"},
    {"VC-18", "16-round Feistel cipher with 0x88-byte key schedule; 8x12 rotate add mixing", "SHIPPED EVIDENCE VC-18", "inferred ()"},
    {"VC-19", "Bytecode cipher also uses RC4 KSA and Keccak keystream", "SHIPPED EVIDENCE VC-19", "inferred ()"},
    {"VC-20", "Output artifacts use 256 self-relative int32 entries: handler = table_rva + int32(delta)", "SHIPPED EVIDENCE VC-20", "observed"},
    {"VC-21", "No 256-entry permutation for the protector was ever recovered; per-build, per-interpreter", "SHIPPED EVIDENCE VC-21", "observed (negative)"},
    {"VC-22", "Sections emitted: .vmp0 = x86 stub pool (code), .vmp1 = encrypted bytecode (data); E9 entry patch", "SHIPPED EVIDENCE VC-22", "inferred ()"},
};
const usize kEvidenceCount = sizeof(kEvidence) / sizeof(kEvidence[0]);
const char* evidence_for(const char* id) {
    for (usize i = 0; i < kEvidenceCount; ++i) {
        if (std::strcmp(kEvidence[i].id, id) == 0) return kEvidence[i].source;
    }
    return "UNKNOWN-EVIDENCE-ID";
}
const u32 kClassTarget[8] = {
    0x00FD178Cu, 0x00FD19B7u, 0x00FD1C09u, 0x00FD1CC2u,
    0x00FD1BA8u, 0x00FD1BC3u, 0x00FD1CE2u, 0x00FD1D78u,
};
const u8 kCmdClass[250] = {
    0x00,0x01,0x07,0x02,0x02,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x02,0x07,
    0x07,0x02,0x02,0x07,0x07,0x07,0x02,0x07,0x03,0x07,0x07,0x03,0x03,0x07,0x07,0x03,
    0x03,0x07,0x07,0x03,0x03,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x03,0x07,0x07,
    0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x03,0x03,0x03,0x03,
    0x02,0x07,0x07,0x07,0x07,0x07,0x07,0x03,0x03,0x03,0x03,0x04,0x05,0x03,0x03,0x03,
    0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x07,0x03,0x03,0x03,
    0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,
    0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x03,0x07,0x07,0x06,0x06,0x06,
    0x06,0x06,0x06,0x06,0x06,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,
    0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x06,
    0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,
    0x06,0x07,0x07,0x07,0x06,0x06,0x06,0x06,0x07,0x07,0x06,0x06,0x06,0x06,0x06,0x06,
    0x07,0x07,0x07,0x07,0x07,0x06,0x06,0x06,0x06,0x06,0x07,0x07,0x07,0x07,0x07,0x06,
    0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x07,
    0x07,0x07,0x07,0x07,0x07,0x07,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,
    0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,
};
const u8 kOperandWidth[15] = {
    0x00,0x04,0x01,0x04,0x04,0x04,0x02,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x03,
};
const u8 kAltClass[205] = {
    0x00,0x00,0x00,0x00,0x00,0x03,0x03,0x03,0x03,0x00,0x00,0x00,0x03,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x03,0x03,0x00,0x00,0x00,0x03,0x03,0x03,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x03,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x03,
    0x03,0x03,0x03,0x03,0x01,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,
    0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x01,0x03,0x03,0x03,0x03,0x03,
    0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,
    0x03,0x03,0x03,0x03,0x03,0x01,0x03,0x01,0x03,0x03,0x01,0x01,0x01,0x01,0x01,0x01,
    0x01,0x03,0x01,0x01,0x01,0x01,0x03,0x03,0x01,0x03,0x01,0x01,0x01,0x03,0x01,0x03,
    0x01,0x01,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,
    0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,
    0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,
    0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x02,0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x03,
    0x03,0x03,0x03,0x03,0x03,0x03,0x03,0x00,0x00,0x00,0x03,0x03,0x00,
};
namespace {
inline void put_u16(u8* p, u16 v) {
    p[0] = static_cast<u8>(v);
    p[1] = static_cast<u8>(v >> 8u);
}
inline void put_u32(u8* p, u32 v) {
    for (u32 i = 0; i < 4u; ++i) p[i] = static_cast<u8>(v >> (8u * i));
}
inline void put_u64(u8* p, u64 v) {
    for (u32 i = 0; i < 8u; ++i) p[i] = static_cast<u8>(v >> (8u * i));
}
inline u32 get_u32(const u8* p) {
    u32 v = 0;
    for (u32 i = 0; i < 4u; ++i) v |= static_cast<u32>(p[i]) << (8u * i);
    return v;
}
inline u32 rol32(u32 x, u32 n) {
    const u32 s = n & 31u;
    return (x << s) | (x >> ((32u - s) & 31u));
}
inline u32 ror32(u32 x, u32 n) {
    const u32 s = n & 31u;
    return (x >> s) | (x << ((32u - s) & 31u));
}
struct CatalogEntry { const char* ascii; u32 kind; const char* name; };
const CatalogEntry kCatalog[] = {
    {"EB10564D50726F7465637420626567696E", 0u, "VM_BEGIN"},
    {"EB0E564D50726F7465637420656E6400", 0u, "VM_END"},
    {"FF15", 1u, "CALL_ABS"},
    {"FF25", 1u, "JMP_ABS"},
    {"FF2425", 1u, "VM_ENTRY_JMP"},
    {"5352BA????????89C38B5203B8????????8B12B905000000", 2u, "HANDLER_PUSH"},
    {"89C38B5203B8", 2u, "HANDLER_MOV"},
    {"8B12B905000000", 2u, "HANDLER_LOAD"},
    {"E800000000", 1u, "CALL_REL32"},
    {"8B1C24C3", 2u, "TAIL_EBX"},
    {"8B3424C3", 2u, "TAIL_ESI"},
    {"8B0424C3", 2u, "TAIL_EAX"},
    {"8B0C24C3", 2u, "TAIL_ECX"},
    {"8B1424C3", 2u, "TAIL_EDX"},
    {"0BC07402FFE068", 2u, "COND_JMP"},
    {"FFD0FFE0", 2u, "CALL_JMP_REG"},
    {"6AFF68", 3u, "SEH_PUSH_M1"},
    {"64A100000000", 3u, "SEH_FS0"},
    {"6AFE68", 3u, "SEH_PUSH_M2"},
    {"64FF3500000000", 3u, "SEH_PUSH_FS0"},
    {"83EC", 3u, "SUB_ESP_imm8"},
    {"64A1000000005064892500000000", 3u, "SEH_INSTALL"},
    {"81EC", 3u, "SUB_ESP_imm32"},
    {"538BDD0358", 3u, "STACK_SWITCH"},
    {"8943088D44240889430CC74304", 3u, "CTX_STORE"},
    {"66C74310000066C743120000C7431C000000006467A1000089036467891E00005BC3", 3u, "SEH_CTX"},
    {"C705", 1u, "MOV_DWORD_PTR"},
    {"01000000B8", 1u, "INC_MOV_EAX"},
    {"83F8077EDDBB", 1u, "CMP7_JLE"},
    {"83F80B7E618B3D", 1u, "CMP11_JLE"},
    {"85FF750B8B35", 1u, "TEST_EDI"},
    {"85F6743D", 1u, "TEST_ESI"},
    {"01000000E8", 1u, "INC_CALL"},
    {"8D04", 1u, "LEA_EAX"},
    {"08D04851E00000083E0F0E", 3u, "ALIGN_ESP_A"},
    {"0000000029C48D44241F83E0F0A3", 3u, "ALIGN_ESP_B"},
    {"83F807", 1u, "CMP7"},
    {"08D048", 1u, "OR_AL_DL"},
    {"000000C1E804C1E004E8", 3u, "SHR_SHL_CALL"},
    {"0000000029C48D4424", 3u, "SUB_ESP_LEA"},
    {"83E0F0A3", 1u, "AND16_MOV"},
    {"8D04808D0485", 1u, "LEA_SCALE"},
    {"29C4C705", 1u, "SUB_ESP_MOV"},
    {"000000008D4424", 3u, "LEA_ESP"},
    {"FFA3", 1u, "JMP_REG_INDIRECT"},
    {"554889E55DE9", 4u, "X64_BRIDGE"},
    {"8B1202B96A612038727B930214D7A03213F5B9E6EFAE3318EE3B2DCE24B36AAE", 4u, "CRYPTO_BLOB"},
};
inline int hex_nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
}
u32 pack_handler_key(u16 command_id, u16 operand_flags, u8 reg) {
    const u32 a = static_cast<u32>(operand_flags & 0x3FFFu);
    const u32 b = static_cast<u32>(reg) << 14u;
    return ((a | b) << 10u) | static_cast<u32>(command_id & 0x03FFu);
}
u64 fnv1a64_step(u64 hash, const void* data, usize len) {
    const u8* p = static_cast<const u8*>(data);
    for (usize i = 0; i < len; ++i) {
        hash ^= static_cast<u64>(p[i]);
        hash *= kFnvPrime;
    }
    return hash;
}
bool command_class(u16 command_id, u8& cls, u32& target_va) {
    if (command_id == 0u || command_id > kCommandCount) return false;
    cls = kCmdClass[command_id - 1u];
    if (cls >= kClassCount) return false;
    target_va = kClassTarget[cls];
    return true;
}
u32 reg_width_bytes(u8 width_code) {
    return 1u << (static_cast<u32>(width_code) & 3u);
}
u8 operand_width(u16 command_id) {
    if (command_id >= 1u && command_id <= 15u)
        return kOperandWidth[command_id - 1u];
    return 4u;
}
bool hash_lookup_handler(u64 packed_key, u32 bucket_mask,
                         const std::vector<u64>& keys,
                         const std::vector<u32>& handlers,
                         u32& handler_index, u64& hash_used) {
    if (keys.empty() || keys.size() != handlers.size()) return false;
    u32 key32 = static_cast<u32>(packed_key);
    const u64 h = fnv1a64_step(kFnvOffsetBasis, &key32, sizeof(key32));
    hash_used = h;
    const usize start = static_cast<usize>(h & static_cast<u64>(bucket_mask));
    for (usize n = 0; n < keys.size(); ++n) {
        const usize idx = (start + n) % keys.size();
        if (keys[idx] == packed_key) {
            handler_index = static_cast<u32>(idx);
            return true;
        }
    }
    return false;
}
u32 resolve_artifact_handler(u32 table_rva, const u8* table, usize len, u8 op) {
    if (table == nullptr || len < kOpcodeCount * 4u) return 0u;
    const u32 delta = get_u32(table + static_cast<usize>(op) * 4u);
    return table_rva + delta;
}
bool build_opcode_map(const u8* table_bytes, usize len, u32 table_rva,
                      OpcodeMap& out) {
    if (table_bytes == nullptr || len < kOpcodeCount * 4u) return false;
    out = OpcodeMap{};
    out.table_rva = table_rva;
    std::array<u32, kOpcodeCount> seen{};
    usize distinct = 0;
    for (u32 op = 0; op < kOpcodeCount; ++op) {
        const u32 h = resolve_artifact_handler(table_rva, table_bytes, len,
                                               static_cast<u8>(op));
        if (h == 0u) return false;
        out.handlers[op] = h;
        bool dup = false;
        for (usize j = 0; j < distinct; ++j) {
            if (seen[j] == h) { dup = true; break; }
        }
        if (dup) return false;
        seen[distinct++] = h;
    }
    return distinct == kOpcodeCount;
}
u8 parity8(u8 value) {
    const u8 folded = static_cast<u8>((value >> 4u) ^ value);
    return static_cast<u8>((kParityMask >> (folded & 0x0Fu)) & 1u);
}
u32 fold_value(u32 a, u32 b, u16 command_id) {
    switch (command_id) {
    case 0x0004u: return a + b;
    case 0x0005u: return a ^ b;
    case 0x0006u: case 0x0012u: return a & b;
    case 0x0041u: return a | b;
    case 0x0010u:
        return ((a & 0x000000FFu) << 24u) | ((a & 0x0000FF00u) << 8u) |
               ((a & 0x00FF0000u) >> 8u) | ((a & 0xFF000000u) >> 24u);
    case 0x0013u: case 0x0043u: return a - b;
    case 0x001Cu: return a << (b & 31u);
    case 0x001Du: return a >> (b & 31u);
    case 0x003Bu: return ~a;
    case 0x003Cu: return 0u - a;
    default:      return a;
    }
}
void flags_add(Flags& f, u32 a, u32 b, u32 result, u8 width) {
    const u32 bits = (width == 1u) ? 8u : (width == 2u ? 16u : 32u);
    const u64 mask = (bits == 32u) ? 0xFFFFFFFFULL : ((1ULL << bits) - 1ULL);
    const u64 sum = static_cast<u64>(a) + static_cast<u64>(b);
    const u64 sign = 1ULL << (bits - 1u);
    const bool cf = (sum & (mask + 1ULL)) != 0u;
    const bool zf = (result & static_cast<u32>(mask)) == 0u;
    const bool sf = (result & static_cast<u32>(sign)) != 0u;
    const bool of = ((~(static_cast<u64>(a) ^ static_cast<u64>(b)) &
                       (static_cast<u64>(a) ^ sum)) & sign) != 0u;
    const bool af = ((a ^ b ^ result) & 0x10u) != 0u;
    f.known = static_cast<u16>(f.known | (1u << kFlagCF) | (1u << kFlagPF) |
                               (1u << kFlagAF) | (1u << kFlagZF) |
                               (1u << kFlagSF) | (1u << kFlagOF));
    if (cf) f.value = static_cast<u16>(f.value | (1u << kFlagCF));
    else    f.value = static_cast<u16>(f.value & ~(1u << kFlagCF));
    if (parity8(static_cast<u8>(result)) != 0u)
        f.value = static_cast<u16>(f.value | (1u << kFlagPF));
    else
        f.value = static_cast<u16>(f.value & ~(1u << kFlagPF));
    if (af) f.value = static_cast<u16>(f.value | (1u << kFlagAF));
    else    f.value = static_cast<u16>(f.value & ~(1u << kFlagAF));
    if (zf) f.value = static_cast<u16>(f.value | (1u << kFlagZF));
    else    f.value = static_cast<u16>(f.value & ~(1u << kFlagZF));
    if (sf) f.value = static_cast<u16>(f.value | (1u << kFlagSF));
    else    f.value = static_cast<u16>(f.value & ~(1u << kFlagSF));
    if (of) f.value = static_cast<u16>(f.value | (1u << kFlagOF));
    else    f.value = static_cast<u16>(f.value & ~(1u << kFlagOF));
}
void flags_logic(Flags& f, u32 result, u8 width) {
    (void)width;
    f.known = static_cast<u16>(f.known | (1u << kFlagCF) | (1u << kFlagPF) |
                               (1u << kFlagZF) | (1u << kFlagSF) |
                               (1u << kFlagOF));
    f.value = static_cast<u16>(f.value & ~((1u << kFlagCF) | (1u << kFlagOF)));
    if (parity8(static_cast<u8>(result)) != 0u)
        f.value = static_cast<u16>(f.value | (1u << kFlagPF));
    else
        f.value = static_cast<u16>(f.value & ~(1u << kFlagPF));
    if (result == 0u) f.value = static_cast<u16>(f.value | (1u << kFlagZF));
    else              f.value = static_cast<u16>(f.value & ~(1u << kFlagZF));
    if ((result & 0x80000000u) != 0u)
        f.value = static_cast<u16>(f.value | (1u << kFlagSF));
    else
        f.value = static_cast<u16>(f.value & ~(1u << kFlagSF));
}
RegisterArena::RegisterArena(usize slots) : slots_(slots, 0u), used_(0u) {
    if (slots_.empty()) slots_.push_back(0u);
}
u64 RegisterArena::alloc(u8 reg, u8 width_code, bool* ok) {
    usize chosen = slots_.size();
    for (usize i = 0; i < slots_.size(); ++i) {
        if (slots_[i] == reg) { chosen = i; break; }
    }
    if (chosen == slots_.size()) {
        for (usize i = 0; i < slots_.size(); ++i) {
            if (slots_[i] == 0u) { chosen = i; break; }
        }
    }
    if (chosen == slots_.size()) {
        if (ok != nullptr) *ok = false;
        return 0u;
    }
    slots_[chosen] = 0xFFu;
    ++used_;
    if (ok != nullptr) *ok = true;
    return static_cast<u64>(chosen) * static_cast<u64>(kVmSlotWidth) *
           static_cast<u64>(reg_width_bytes(width_code)) / 8u;
}
void BytecodeWriter::store_immediate(u8* rec, u32 subtype, u64 imm) {
    if (subtype == 1u) {
        put_u64(rec + kBcOffImm64, imm);
    } else if (subtype == 0u || subtype == 8u) {
        rec[kBcOffImm65Byte] = static_cast<u8>(imm);
    } else if (subtype == 2u || subtype == 0x2000u || subtype == 0x40100u ||
               subtype == 0x200000u || subtype == 0x400000u) {
        rec[kBcOffImm64Byte] = static_cast<u8>(imm);
    }
}
void BytecodeWriter::emit(const VmCommand& cmd) {
    commands_.push_back(cmd);
    std::array<u8, kBcRecordSize> rec{};
    rec.fill(0u);
    put_u32(rec.data() + kBcOffCmd, cmd.id);
    put_u32(rec.data() + kBcOffSub, cmd.subtype);
    rec[kBcOffReg] = cmd.reg;
    rec[kBcOffMarker] = kBcMarker;
    if (cmd.label != 0u) put_u64(rec.data() + kBcOffLink, cmd.label);
    store_immediate(rec.data(), cmd.subtype, cmd.imm);
    bytes_.insert(bytes_.end(), rec.begin(), rec.end());
}
void BytecodeWriter::define_label(u32 label) {
    for (usize i = 0; i < labels_.size(); ++i) {
        if (labels_[i].id == label) {
            labels_[i].offset = commands_.size() * kBcRecordSize;
            return;
        }
    }
    labels_.push_back(Label{label, commands_.size() * kBcRecordSize});
}
void BytecodeWriter::add_fixup(usize record_index, u32 label, u8 width,
                               i64 addend) {
    if (record_index >= commands_.size()) return;
    const VmCommand& cmd = commands_[record_index];
    u32 field = kBcOffImm64;
    if (cmd.subtype != 1u) {
        field = (cmd.subtype == 0u || cmd.subtype == 8u)
                    ? kBcOffImm65Byte : kBcOffImm64Byte;
    }
    if (static_cast<usize>(field) + width > kBcRecordSize) return;
    fixups_.push_back(BcFixup{record_index * kBcRecordSize + field,
                              label, width, addend, false});
}
usize BytecodeWriter::resolve_fixups() {
    usize patched = 0;
    for (usize i = 0; i < fixups_.size(); ++i) {
        BcFixup& fx = fixups_[i];
        if (fx.resolved) continue;
        bool found = false;
        usize target = 0;
        for (usize j = 0; j < labels_.size(); ++j) {
            if (labels_[j].id == fx.label) {
                target = labels_[j].offset;
                found = true;
                break;
            }
        }
        if (!found || fx.offset + fx.width > bytes_.size()) continue;
        const i64 value = static_cast<i64>(target) + fx.addend;
        if (fx.width == 8u) {
            put_u64(bytes_.data() + fx.offset, static_cast<u64>(value));
        } else if (fx.width == 4u) {
            put_u32(bytes_.data() + fx.offset, static_cast<u32>(value));
        } else if (fx.width == 2u) {
            put_u16(bytes_.data() + fx.offset, static_cast<u16>(value));
        } else if (fx.width == 1u) {
            bytes_[fx.offset] = static_cast<u8>(value);
        } else {
            continue;
        }
        fx.resolved = true;
        ++patched;
    }
    return patched;
}
bool decode_hex_template(const char* ascii, StubTemplate& out) {
    out = StubTemplate{};
    if (ascii == nullptr) return false;
    const usize len = std::strlen(ascii);
    if (len == 0u || (len & 1u) != 0u) return false;
    bool open_patch = false;
    PatchSite patch{0u, 0u, 0u};
    for (usize i = 0; i < len; i += 2u) {
        const bool qhi = (ascii[i] == '?');
        const bool qlo = (ascii[i + 1u] == '?');
        const int hi = qhi ? 0 : hex_nibble(ascii[i]);
        const int lo = qlo ? 0 : hex_nibble(ascii[i + 1u]);
        if (hi < 0 || lo < 0) return false;
        const u8 wild = static_cast<u8>((qhi ? 2u : 0u) | (qlo ? 1u : 0u));
        const u8 byte = static_cast<u8>((hi << 4) | lo);
        const usize off = out.bytes.size();
        out.bytes.push_back(byte);
        out.wild.push_back(wild);
        if (wild == 3u) {
            if (!open_patch) {
                patch = PatchSite{off, 0u, 3u};
                open_patch = true;
            }
            patch.width = static_cast<u8>(patch.width + 1u);
        } else {
            if (open_patch) { out.patches.push_back(patch); open_patch = false; }
            if (wild != 0u) out.patches.push_back(PatchSite{off, 1u, wild});
        }
    }
    if (open_patch) out.patches.push_back(patch);
    return true;
}
usize build_template_catalog(std::vector<StubTemplate>& out) {
    out.clear();
    for (const CatalogEntry& e : kCatalog) {
        StubTemplate t;
        if (!decode_hex_template(e.ascii, t)) continue;
        t.kind = e.kind;
        t.name = e.name;
        out.push_back(t);
    }
    return out.size();
}
void emit_stub(ByteVec& out, const StubTemplate& tpl,
               const std::vector<u64>& patch_values,
               std::vector<Fixup>& fixups) {
    const usize base = out.bytes.size();
    out.bytes.insert(out.bytes.end(), tpl.bytes.begin(), tpl.bytes.end());
    for (usize i = 0; i < tpl.patches.size(); ++i) {
        const PatchSite& ps = tpl.patches[i];
        const u64 value = (i < patch_values.size()) ? patch_values[i] : 0u;
        const usize at = base + ps.offset;
        if (at + ps.width > out.bytes.size()) continue;
        for (u8 b = 0; b < ps.width; ++b)
            out.bytes[at + b] = static_cast<u8>(value >> (8u * b));
        fixups.push_back(Fixup{at, ps.width, value, tpl.kind});
    }
}
void emit_dispatcher_stubs(ByteVec& out, std::vector<Fixup>& fixups) {
    std::vector<StubTemplate> catalog;
    build_template_catalog(catalog);
    const std::vector<u32> wanted = {0u, 1u, 2u, 3u, 4u};
    for (u32 kind : wanted) {
        for (const StubTemplate& t : catalog) {
            if (t.kind != kind) continue;
            const std::vector<u64> patches(t.patches.size(), 0u);
            emit_stub(out, t, patches, fixups);
        }
    }
}
u32 table_base_from_registers(u32 edi0, u32 esi) {
    return edi0 + esi - (kFoldA + kFoldB);
}
u32 decode_stream_word(const u8* stream259, usize len, u8 selector) {
    if (stream259 == nullptr) return 0u;
    const usize off = static_cast<usize>(selector);
    if (off + 4u > len) return 0u;
    return get_u32(stream259 + off);
}
u32 dispatch_target(u32 handler_base_slot, u32 extra) {
    return handler_base_slot + kDispatchAddend + extra;
}
u32 next_selector(u32 key_word) {
    return (0u - key_word) & 0xFFu;
}
u32 lcg_next(Lcg& lcg) {
    lcg.state = lcg.state * kLcgMult + kLcgAdd;
    return (lcg.state >> 16u) & 0x7FFFu;
}
void key_schedule_init(KeySchedule& ks, const FeistelKey& key) {
    u32 s[2];
    s[0] = (static_cast<u32>(key.nonce[0]) << 24u) |
           (static_cast<u32>(key.nonce[1]) << 16u) |
           (static_cast<u32>(key.nonce[2]) << 8u)  |
           static_cast<u32>(key.nonce[3]);
    s[1] = (static_cast<u32>(key.nonce[4]) << 24u) |
           (static_cast<u32>(key.nonce[5]) << 16u) |
           (static_cast<u32>(key.nonce[6]) << 8u)  |
           static_cast<u32>(key.nonce[7]);
    ks.seed = key.seed;
    ks.step = key.step;
    ks.round_keys[0] = key.seed;
    for (u32 i = 1u; i < 32u; ++i)
        ks.round_keys[i] = ks.round_keys[i - 1u] + key.step;
    u32 p = 0u, q = 0u;
    u32 k = 0u, j = 0u;
    for (u32 round = 0; round < 8u; ++round) {
        for (u32 step = 0; step < 12u; ++step) {
            const u32 t = rol32(ks.round_keys[k] + q + p, 3u);
            ks.round_keys[k] = t;
            const u32 n = rol32(s[j] + q + t, static_cast<u8>(q + t) & 31u);
            s[j] = n;
            p = t;
            q = n;
            k = (k + 1u) & 31u;
            j ^= 1u;
        }
    }
}
u64 feistel_encrypt(u64 plain, const KeySchedule& ks) {
    const u32* rk = ks.round_keys;
    u32 lo = rk[0] + static_cast<u32>(plain);
    u32 hi = rk[1] + static_cast<u32>(plain >> 32u);
    for (u32 i = 1u; i < 16u; ++i) {
        lo = rol32(lo ^ hi, hi & 31u) + rk[2u * i];
        hi = rol32(hi ^ lo, lo & 31u) + rk[2u * i + 1u];
    }
    return (static_cast<u64>(hi) << 32u) | static_cast<u64>(lo);
}
u64 feistel_decrypt(u64 cipher, const KeySchedule& ks) {
    const u32* rk = ks.round_keys;
    u32 hi = static_cast<u32>(cipher >> 32u);
    u32 lo = static_cast<u32>(cipher);
    for (u32 i = 15u; i >= 1u; --i) {
        const u32 t = ror32(hi - rk[2u * i + 1u], lo & 31u) ^ lo;
        hi = t;
        lo = ror32(lo - rk[2u * i], hi & 31u) ^ hi;
    }
    return (static_cast<u64>(hi - rk[1]) << 32u) |
           static_cast<u64>(lo - rk[0]);
}
void encrypt_bytecode(const std::vector<u8>& plain, const KeySchedule& ks,
                      std::vector<u8>& out) {
    out.clear();
    const usize blocks = (plain.size() + 7u) / 8u;
    for (usize b = 0; b < blocks; ++b) {
        u64 word = 0u;
        for (u8 i = 0; i < 8u; ++i) {
            const usize at = b * 8u + i;
            const u8 byte = (at < plain.size()) ? plain[at] : 0u;
            word |= static_cast<u64>(byte) << (8u * i);
        }
        const u64 enc = feistel_encrypt(word, ks);
        for (u8 i = 0; i < 8u; ++i)
            out.push_back(static_cast<u8>(enc >> (8u * i)));
    }
}
void emit_vm_sections(const std::vector<u8>& stubs,
                      const std::vector<u8>& bytecode,
                      CompileResult& result) {
    result.sections.clear();
    Section code;
    code.name = ".vmp0";
    code.flags = 0x60000020u;
    code.data = stubs;
    result.sections.push_back(code);
    Section data;
    data.name = ".vmp1";
    data.flags = 0x40000040u;
    data.data = result.encrypted.empty() ? bytecode : result.encrypted;
    result.sections.push_back(data);
}
void compile_function(const std::vector<DecodedInsn>& input,
                      const CompileOptions& options,
                      CompileResult& result) {
    result = CompileResult{};
    result.flags = Flags{0u, 0u};
    result.map.table_rva = options.table_rva;
    RegisterArena arena(32u);
    BytecodeWriter writer;
    for (const DecodedInsn& insn : input) {
        u8 cls = 0u;
        u32 target = 0u;
        if (!command_class(insn.command_id, cls, target)) continue;
        (void)cls;
        (void)target;
        bool slot_ok = false;
        const u64 slot = arena.alloc(insn.reg, insn.width_code, &slot_ok);
        if (!slot_ok) break;
        VmCommand cmd;
        cmd.id = insn.command_id;
        cmd.subtype = insn.has_immediate ? 1u : operand_width(insn.command_id);
        cmd.reg = static_cast<u8>(slot & 0xFFu);
        cmd.imm = insn.immediate;
        cmd.label = 0u;
        result.commands.push_back(cmd);
        writer.emit(cmd);
        const u32 folded = fold_value(static_cast<u32>(insn.immediate),
                                      static_cast<u32>(slot), insn.command_id);
        if (insn.command_id == 0x0004u || insn.command_id == 0x0013u ||
            insn.command_id == 0x0043u) {
            flags_add(result.flags, static_cast<u32>(insn.immediate),
                      static_cast<u32>(slot), folded, insn.width_code);
        } else {
            flags_logic(result.flags, folded, insn.width_code);
        }
    }
    writer.define_label(1u);
    writer.resolve_fixups();
    result.bytecode = writer.data();
    ByteVec stubs;
    emit_dispatcher_stubs(stubs, result.stub_fixups);
    result.stub_pool = stubs.bytes;
    if (options.encrypt) {
        FeistelKey key{};
        Lcg lcg{options.seed};
        for (u8 i = 0; i < 8u; ++i) key.nonce[i] = static_cast<u8>(lcg_next(lcg));
        key.seed = static_cast<u32>(lcg_next(lcg)) | (static_cast<u32>(lcg_next(lcg)) << 15u);
        key.step = static_cast<u32>(lcg_next(lcg)) | (static_cast<u32>(lcg_next(lcg)) << 15u);
        KeySchedule ks{};
        key_schedule_init(ks, key);
        encrypt_bytecode(result.bytecode, ks, result.encrypted);
    }
    emit_vm_sections(result.stub_pool, result.bytecode, result);
}
}
