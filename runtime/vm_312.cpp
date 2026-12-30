#include "vm_312.hpp"
#include "stub_chain_312.hpp"
#include <algorithm>
#include <vector>
namespace vmp312 {
#include "vm_312_stubs.inc"
#include "vm_312_resolved.inc"
#include "vm_312_observed.inc"
const std::uint64_t kTrace11ContextQwords[kContextShownQwords] = {
    0x0000023d4cc70150ULL, 0x90bfa21daf19e815ULL, 0x000000000d99d9bcULL, 0x86b45d87078ec83cULL,
    0xdc0d2d83f18c5c17ULL, 0xec97e5986cbcdf07ULL, 0xa8964885b41d1e1aULL, 0x000000009be115aaULL,
    0x1491ac135e9dd4a6ULL, 0x00000000a0bb19b4ULL, 0x000000002820129dULL, 0x000000005a8cf929ULL,
    0x00000000b399eeb6ULL, 0x000000001138df38ULL, 0xbfbb811a72314990ULL, 0xf8b394be24bd71f2ULL};
const std::uint64_t kT12ContextQwords[kContextShownQwords] = {
    0x000002aea8d70150ULL, 0x90bfa21daf19e815ULL, 0x000000000d99d9bcULL, 0x86b45d87078ec83cULL,
    0xdc0d2d83f18c5c17ULL, 0xec97e5986cbcdf07ULL, 0xa8964885b41d1e1aULL, 0x000000003897a633ULL,
    0x1491ac135e9dd4a6ULL, 0x00000000a0bb19b4ULL, 0x000000002820129dULL, 0x000000005a8cf929ULL,
    0x00000000b399eeb6ULL, 0x000000001138df38ULL, 0xbfbb811a72314990ULL, 0xf8b3942dc0ad1472ULL};
const StageDispCount312 kStageDispTable312[] = {
    {0x08u, 1258u}, {0x10u, 350u}, {0x18u, 146u}, {0x20u, 54u}, {0x28u, 36u},
    {0x30u, 18u}, {0x38u, 12u}, {0x40u, 12u}, {0x48u, 2u}};
const std::size_t kStageDispTableCount312 = sizeof(kStageDispTable312) / sizeof(kStageDispTable312[0]);
const TraceRunFacts312 kTraceRunTable312[] = {
    {"trace11", 24000u, 55u, 55u, 54u, 55u, 10u, 432u, 11u, 112u,
     0x98c5afe690ULL, 0x98c5afe700ULL, 0x7ff673500000ULL, 0x23d4ccb4b10ULL, 1ULL,
     1u, 1u, 24000u, 0u},
    {"t12", 4096u, 175u, 175u, 171u, 175u, 10u, 4043u, 37u, 848u,
     0xce158fe398ULL, 0xce158fe6e8ULL, 0x7ff724b20000ULL, 0x2aea8db2e90ULL, 1ULL,
     1u, 1u, 2538u, 1558u},
    {"pilot1", 512u, 48u, 48u, kUnknown312, 48u, 9u, kUnknown312, 16u, 680u,
     0ULL, 0ULL, 0x7ff724b20000ULL, 0x2a4183e0dd0ULL, kUnknown312,
     1u, kUnknown312, kUnknown312, kUnknown312}};
const std::size_t kTraceRunCount312 = sizeof(kTraceRunTable312) / sizeof(kTraceRunTable312[0]);
const WalkerRecord312 kWalkerTable312[] = {
    {"trace11", "rsi", WalkDirection312::Forward, 3415u, 39u, 0x22d98f9u, 0x22d9e20u,
     2127u, 0u, 0u, 1232u, 4, 153, 60u, 60u},
    {"t12", "rdi", WalkDirection312::Backward, kUnknown312, kUnknown312, 0u, 0u,
     0u, 30u, kUnknown312, 1177u, -141, -5, kUnknown312, kUnknown312},
    {"t12", "r10", WalkDirection312::Backward, kUnknown312, kUnknown312, 0x204f389u, 0x204f771u,
     0u, 26u, kUnknown312, 0u, 0, 0, kUnknown312, kUnknown312}};
const std::size_t kWalkerCount312 = sizeof(kWalkerTable312) / sizeof(kWalkerTable312[0]);
const ContextConvention312 kContextConvention312 = {
    14u, 13u, 12u, 15u,
    256u, 248u, 239u, 9u, 0x38u, 0x78u,
    16u, 13u, 2u, 1u,
    0x23d4ccb4b10ULL, 0x2aea8db2e90ULL, 0x2a4183e0dd0ULL,
    0x7ff673500000ULL, 0x7ff724b20000ULL, 0x7ff724b20000ULL,
    1ULL,
    24000u, 24000u, 2538u, 1558u, 4096u};
const TreeStatusRow312 kTreeStatus312[] = {
    {"sdk headers (ASM/Go/Pascal/Rust/VB6)", 0u, "W06 report s1", "6 files from 3.12 demo; 28/28 API signatures unchanged"},
    {"language message table (285 keys)", 0u, "W06 report s2.1", "282 3.11 rows plus 3 3.12 keys Dark/Light/Theme"},
    {"GUI message tables (285 rows)", 0u, "W06 report s2.2", "msg_data and expectations refreshed from 3.12 lng files"},
    {"project XML samples (20 .vmp)", 0u, "W06 report s3 / V312-03", "20/20 parse and roundtrip; 209 elements 465 attributes"},
    {"version constants 3.12.0.2903", 0u, "W06 report s4", "product version 3.12.0 build 2903"},
    {"addend stub census 7114", 0u, "W01 report s1 / stubs_map.json", "3557 .Io' plus 3557 .?&d; 6120 add r64,imm32 plus 994 add rax,imm32; supersedes V312_05 3060 .Io' 81-family count"},
    {"stub staging taxonomy (4 forms)", 0u, "W01 report s1.4", "pop 5040 mov_rsp 1174 xchg_rsp 714 alu_rsp 186; 0 unmatched"},
    {"call-trampoline token resolution (1076)", 0u, "W01 report s2.2 / resolved_map.json", "target = call_end + signext(imm32); 1076 distinct targets; 1074 non-stub plus 2 stub-entry tails"},
    {"live handler targets observed (1366)", 0u, "X07 targets_union.jsonl / aggregate.json", "1366 distinct targets; 1015 .Io' + 351 .?&d; 1354 non-stub + 12 stub entries; 166 in W04 175; 1200 new (849 io + 351 qad); 191 in W01 resolved"},
    {"runtime stub hits (1366 of 7114)", 0u, "X07 stubs_union.jsonl / aggregate.json", "1366 hit stubs 1:1 with targets; 873 .Io' + 302 .?&d W01-unresolved resolved at runtime; 5748 stubs never hit; 115216496 hit events"},
    {"handler family classification (166/175)", 0u, "W04 handlers.json", "86 high 66 medium 14 structural dispatch_tail 9 unclassified; operand_decode 117"},
    {"handler semantics dataset (1224)", 0u, "X01 handler_semantics.json", "454 proven + 22 provisional + 748 unknown; 332 of 1224 overlap X07 targets; embedded in runtime/vm_312_semantics.inc"},
    {"3.12 F/A bytecode packet decoder", 0u, "X02 decoder_validation.json / vm_decoder_312.py", "728/728 trace11 packets pass 12 checks; 727/727 consecutive pairs; 10 distinct bodies; 1/2/4/8-byte inline operands"},
    {"VM context register R14", 0u, "W02 report s5.2", "constant heap pointer per run; R13 and R12 module base; R15 = 1"},
    {"bytecode walker registers", 0u, "W02 report s5.1", "trace11 RSI forward; t12 RDI backward; R10 backward early; bytecode static 60/60 windows"},
    {"threaded selector table at rest", 0u, "W01 report s6", "no 256-entry dword/VA/rel/qword/permutation selector table in materialized console flat"},
    {"x64 rebuild byte identity", 0u, "W04 report s6.2", "0/175 prefix16/24/32 matches; 0/17 same-RVA 16B equal; 7/7 tested 3.11 constants absent"},
    {"trace set union coverage", 0u, "W02 report s0", "trace11 55 plus t12 175 minus shared 31 = 199 stubs; post-target overlap 31"},
    {"handler body semantics and kernels", 1u, "runtime/handlers_all.* helpers_all.*", "3.11 handler bodies retained; 3.12 x64 bodies not rebuilt"},
    {"VM context layout and rolling-key constants", 1u, "runtime/vm_context.hpp", "3.11 x86-32 context layout and key constants unchanged"},
    {"selector dispatch and bytecode walker model", 1u, "runtime/dispatcher.* deobfuscate", "3.11 dispatcher model; no 3.12 selector table or opcode map"},
    {"3.12 VM stack pointer and rolling-key registers", 2u, "W01 report s4.5", "no clean role assignable from static frequency; all 16 GPRs churned"},
    {"handler entry count beyond 1076", 2u, "X07 stubs_union.jsonl", "6038 of 7114 stubs unresolved statically; 1175 resolved at runtime by X07; 4863 never hit in X07; full handler set unknown"},
    {"bytecode instruction set and opcode map", 2u, "X02 report s4 / W02 report s8", "X02 proves F/A fetch packet format (728/728) and 10 bodies; body opcode map and architectural semantics unknown"}};
const std::size_t kTreeStatusCount312 = sizeof(kTreeStatus312) / sizeof(kTreeStatus312[0]);
const char* section_name(Section312 value) noexcept {
    switch (value) {
        case Section312::Io: return ".Io'";
        case Section312::Pd: return ".?&d";
    }
    return "unknown";
}
const char* family_name(StubFamily312 value) noexcept {
    switch (value) {
        case StubFamily312::AddR64Imm32: return "add_r64_imm32";
        case StubFamily312::AddRaxR8Imm32: return "add_rax_r8_imm32";
    }
    return "unknown";
}
const char* stage_name(StageKind312 value) noexcept {
    switch (value) {
        case StageKind312::Pop: return "pop";
        case StageKind312::MovRsp: return "mov_rsp";
        case StageKind312::XchgRsp: return "xchg_rsp";
        case StageKind312::AluRsp: return "alu_rsp";
    }
    return "unknown";
}
const char* link_name(LinkClass312 value) noexcept {
    switch (value) {
        case LinkClass312::ResolvedCallTrampoline: return "resolved_call_trampoline";
        case LinkClass312::EntryCalledNonpopBaseSlot: return "entry_called_nonpop_base_slot";
        case LinkClass312::UncalledPopTokenBase: return "uncalled_pop_token_base";
        case LinkClass312::UncalledSlotBase: return "uncalled_slot_base";
    }
    return "unknown";
}
const char* reg_name(Reg312 value) noexcept {
    switch (value) {
        case Reg312::Rax: return "rax";
        case Reg312::Rcx: return "rcx";
        case Reg312::Rdx: return "rdx";
        case Reg312::Rbx: return "rbx";
        case Reg312::Rsp: return "rsp";
        case Reg312::Rbp: return "rbp";
        case Reg312::Rsi: return "rsi";
        case Reg312::Rdi: return "rdi";
        case Reg312::R8: return "r8";
        case Reg312::R9: return "r9";
        case Reg312::R10: return "r10";
        case Reg312::R11: return "r11";
        case Reg312::Count: return "count";
    }
    return "unknown";
}
const char* caller_op_name(CallerOp312 value) noexcept {
    switch (value) {
        case CallerOp312::None: return "none";
        case CallerOp312::Call: return "call";
        case CallerOp312::Jmp: return "jmp";
    }
    return "unknown";
}
const char* alu_name(AluOp312 value) noexcept {
    switch (value) {
        case AluOp312::None: return "none";
        case AluOp312::Add: return "add";
        case AluOp312::Xor: return "xor";
        case AluOp312::Or: return "or";
        case AluOp312::Adc: return "adc";
    }
    return "unknown";
}
const char* status_name(StatusClass312 value) noexcept {
    switch (value) {
        case StatusClass312::Verified312: return "3.12-verified";
        case StatusClass312::Derived311: return "3.11-derived";
        case StatusClass312::Unresolved312: return "3.12-unresolved";
        case StatusClass312::Count: return "count";
    }
    return "unknown";
}
const char* walk_direction_name(WalkDirection312 value) noexcept {
    switch (value) {
        case WalkDirection312::Forward: return "forward";
        case WalkDirection312::Backward: return "backward";
    }
    return "unknown";
}
const StubRecord312* find_stub_by_entry(std::uint32_t entry_rva) noexcept {
    std::size_t lo = 0u;
    std::size_t hi = kStubTotal;
    while (lo < hi) {
        const std::size_t mid = lo + (hi - lo) / 2u;
        const std::uint32_t value = kStubTable312[mid].entry_rva;
        if (value == entry_rva) return &kStubTable312[mid];
        if (value < entry_rva) lo = mid + 1u;
        else hi = mid;
    }
    return nullptr;
}
const StubRecord312* find_stub_by_add(std::uint32_t add_rva) noexcept {
    for (std::size_t i = 0u; i < kStubTotal; ++i)
        if (kStubTable312[i].add_rva == add_rva) return &kStubTable312[i];
    return nullptr;
}
const ResolvedRecord312* find_resolved_by_entry(std::uint32_t entry_rva) noexcept {
    std::size_t lo = 0u;
    std::size_t hi = kResolvedTotal;
    while (lo < hi) {
        const std::size_t mid = lo + (hi - lo) / 2u;
        const std::uint32_t value = kResolvedTable312[mid].entry_rva;
        if (value == entry_rva) return &kResolvedTable312[mid];
        if (value < entry_rva) lo = mid + 1u;
        else hi = mid;
    }
    return nullptr;
}
const ResolvedRecord312* find_resolved_by_target(std::uint32_t target_rva) noexcept {
    for (std::size_t i = 0u; i < kResolvedTotal; ++i)
        if (kResolvedTable312[i].target_rva == target_rva) return &kResolvedTable312[i];
    return nullptr;
}
const ObservedTarget312* find_observed_by_rva(std::uint32_t target_rva) noexcept {
    for (std::size_t i = 0u; i < kObservedTotal; ++i)
        if (kObservedTable312[i].target_rva == target_rva) return &kObservedTable312[i];
    return nullptr;
}
const TraceRunFacts312* find_trace_run(const char* name) noexcept {
    if (name == nullptr) return nullptr;
    for (std::size_t i = 0u; i < kTraceRunCount312; ++i) {
        const char* a = kTraceRunTable312[i].name;
        const char* b = name;
        bool same = true;
        while (*a != '\0' && *b != '\0') {
            if (*a != *b) { same = false; break; }
            ++a; ++b;
        }
        if (same && *a == '\0' && *b == '\0') return &kTraceRunTable312[i];
    }
    return nullptr;
}
namespace {
bool nonempty(const char* text) noexcept {
    return text != nullptr && text[0] != '\0';
}
bool string_equal(const char* a, const char* b) noexcept {
    if (a == nullptr || b == nullptr) return false;
    while (*a != '\0' && *b != '\0') {
        if (*a != *b) return false;
        ++a; ++b;
    }
    return *a == '\0' && *b == '\0';
}
Vm312Report build_report() noexcept {
    Vm312Report r{};
    const auto expect = [&r](bool condition) noexcept {
        ++r.checks;
        if (!condition) ++r.failures;
    };
    expect(kStubHexBlobLen312 == kStubBlobHexChars);
    expect(kStubBytesTotal312 == kStubBlobBytes);
    expect(kTrace11RspMax - kTrace11RspMin == kTrace11RspSpan);
    expect(kT12RspMax - kT12RspMin == kT12RspSpan);
    expect(kTraceUnionShared + kTrace11Only == kTrace11Distinct);
    expect(kTraceUnionShared + kT12Only == kT12Distinct);
    expect(kTrace11Distinct + kT12Distinct - kTraceUnionShared == kTraceUnionStubs);
    expect(kT12R12Nonnull + kT12R12Null == kT12R12Total);
    expect(kTrace11R12Nonnull == kTrace11R12Total);
    expect(kContextIdenticalBytes + kContextDifferingBytes == kContextComparedBytes);
    expect(kContextWindowBytes - 8u == kContextComparedBytes);
    expect(kContextShownQwords * 8u == kContextShownBytes);
    expect(kContextEqualQwordsExclFirst + kContextDifferingQwordsExclFirst == kContextShownQwords - 1u);
    expect(kContextDifferingOffsetA == 0x38u && kContextDifferingOffsetB == 0x78u);
    expect(kContextDifferingOffsetA / 8u == 7u && kContextDifferingOffsetB / 8u == 15u);
    expect(kRegContext == 14u && kRegModuleBasePrimary == 13u && kRegModuleBaseSecondary == 12u && kRegConstOne == 15u);
    expect(kObservedSectionIo + kObservedSectionPd == kObservedTotal);
    expect(kObservedNonStubEntries + kObservedStubEntries == kObservedTotal);
    expect(kObservedStubEntriesIo + kObservedStubEntriesPd == kObservedStubEntries);
    expect(kObservedInW04 + kObservedNewVsW04 == kObservedTotal);
    expect(kObservedNewIo + kObservedNewPd == kObservedNewVsW04);
    expect(kObservedInW01Resolved + kObservedNotInW01Resolved == kObservedTotal);
    expect(kObservedInW04 + kObservedW04NotHit == 175u);
    expect(kObservedRunsWithHits == kObservedRunCount && kObservedRunCount == 8u);
    expect(kResolvedNonStubEntries + kResolvedStubEntryTargets == kResolvedTotal);
    expect(kResolvedSectionIo + kResolvedSectionPd == kResolvedTotal);
    expect(kStubSectionIo + kStubSectionPd == kStubTotal);
    expect(kFamilyAddR64Imm32 + kFamilyAddRaxR8Imm32 == kStubTotal);
    expect(kStagePop + kStageMovRsp + kStageXchgRsp + kStageAluRsp == kStubTotal);
    expect(kAluAddCount + kAluXorCount + kAluOrCount + kAluAdcCount == kStageAluRsp);
    expect(kLinkResolvedCallTrampoline + kLinkEntryCalledNonpopBaseSlot + kLinkUncalledPopTokenBase + kLinkUncalledSlotBase == kStubTotal);
    expect(kCallerOpCall + kCallerOpJmp + kCallerOpNone == kStubTotal);
    std::vector<std::uint32_t> imm_values;
    imm_values.reserve(kStubTotal);
    std::uint32_t stage_counts[4] = {0u, 0u, 0u, 0u};
    std::uint32_t stage_io[4] = {0u, 0u, 0u, 0u};
    std::uint32_t stage_pd[4] = {0u, 0u, 0u, 0u};
    std::uint32_t family_counts[2] = {0u, 0u};
    std::uint32_t family_io[2] = {0u, 0u};
    std::uint32_t family_pd[2] = {0u, 0u};
    std::uint32_t link_counts[4] = {0u, 0u, 0u, 0u};
    std::uint32_t caller_counts[3] = {0u, 0u, 0u};
    std::uint32_t alu_counts[5] = {0u, 0u, 0u, 0u, 0u};
    std::uint32_t section_counts[2] = {0u, 0u};
    std::uint32_t disp_counts[80] = {0u};
    std::uint32_t reg_counts[12] = {0u};
    std::uint32_t resolved_targets = 0u;
    std::size_t hex_off = 0u;
    for (std::size_t i = 0u; i < kStubTotal; ++i) {
        const StubRecord312& s = kStubTable312[i];
        expect(s.id == i);
        expect(s.section < 2u && s.family < 2u && s.stage < 4u && s.link < 4u && s.caller_op < 3u && s.reg < 12u);
        if (i > 0u) expect(kStubTable312[i - 1u].entry_rva < s.entry_rva);
        expect(s.add_rva > s.entry_rva);
        expect(s.jmp_rva > s.add_rva);
        const std::uint8_t jmp_len_expected = (s.reg >= 8u) ? 3u : 2u;
        const std::size_t total = static_cast<std::size_t>(s.jmp_rva - s.entry_rva) + jmp_len_expected;
        expect(total >= 9u && total <= 17u);
        std::uint8_t raw[24]{};
        std::size_t out_len = 0u;
        const bool in_blob = hex_off * 2u + total * 2u <= kStubHexBlobLen312;
        const bool hex_ok = in_blob && decode_hex_312(kStubHexBlob312 + hex_off * 2u, total * 2u, raw, sizeof(raw), out_len);
        expect(hex_ok && out_len == total);
        DecodedStub312 d;
        const bool dec_ok = hex_ok && decode_stub_312(raw, total, d);
        expect(dec_ok);
        if (dec_ok) {
            ++r.stub_decoded;
            expect(static_cast<std::uint8_t>(d.family) == s.family);
            expect(static_cast<std::uint8_t>(d.stage) == s.stage);
            expect(static_cast<std::uint8_t>(d.reg) == s.reg);
            expect(static_cast<std::uint8_t>(d.alu) == s.alu);
            expect(d.disp == s.disp);
            expect(d.imm_u == s.imm_u);
            expect(d.stage_len == static_cast<std::uint8_t>(s.add_rva - s.entry_rva));
            expect(d.add_len == static_cast<std::uint8_t>(s.jmp_rva - s.add_rva));
            expect(d.jmp_len == jmp_len_expected);
            expect(d.total_len == total);
            expect(s.add_rva + d.add_len == s.jmp_rva);
            expect(s.jmp_rva + d.jmp_len == s.entry_rva + total);
        }
        hex_off += total;
        imm_values.push_back(s.imm_u);
        ++section_counts[s.section];
        ++family_counts[s.family];
        if (s.section == 0u) ++family_io[s.family]; else ++family_pd[s.family];
        ++stage_counts[s.stage];
        if (s.section == 0u) ++stage_io[s.stage]; else ++stage_pd[s.stage];
        ++link_counts[s.link];
        ++caller_counts[s.caller_op];
        ++alu_counts[s.alu];
        ++reg_counts[s.reg];
        if ((s.stage == 1u || s.stage == 2u) && s.disp < 80u) ++disp_counts[s.disp];
        expect((s.link == 0u) == (s.target_rva != 0u));
        expect((s.caller_op != 0u) == (s.caller_rva != 0u));
        if (s.link == 0u) {
            ++resolved_targets;
            expect(s.stage == 0u && s.caller_op == 1u && s.family < 2u);
        }
        if (s.stage == 3u) expect(s.alu >= 1u && s.alu <= 4u && s.disp != 0u);
        else expect(s.alu == 0u);
        if (s.stage == 0u) expect(s.disp == 0u);
        else expect(s.disp >= 8u && s.disp <= 0x48u && (s.disp % 8u) == 0u);
    }
    expect(hex_off == kStubBytesTotal312);
    r.stub_blob_bytes = static_cast<std::uint32_t>(hex_off);
    expect(r.stub_decoded == kStubDecodedTotal);
    expect(section_counts[0] == kStubSectionIo && section_counts[1] == kStubSectionPd);
    expect(family_counts[0] == kFamilyAddR64Imm32 && family_counts[1] == kFamilyAddRaxR8Imm32);
    expect(family_io[0] == kFamilyIoAddR64Imm32 && family_io[1] == kFamilyIoAddRaxR8Imm32);
    expect(family_pd[0] == kFamilyPdAddR64Imm32 && family_pd[1] == kFamilyPdAddRaxR8Imm32);
    expect(stage_counts[0] == kStagePop && stage_counts[1] == kStageMovRsp && stage_counts[2] == kStageXchgRsp && stage_counts[3] == kStageAluRsp);
    expect(stage_io[0] == kStageIoPop && stage_io[1] == kStageIoMovRsp && stage_io[2] == kStageIoXchgRsp && stage_io[3] == kStageIoAluRsp);
    expect(stage_pd[0] == kStagePdPop && stage_pd[1] == kStagePdMovRsp && stage_pd[2] == kStagePdXchgRsp && stage_pd[3] == kStagePdAluRsp);
    expect(link_counts[0] == kLinkResolvedCallTrampoline && link_counts[1] == kLinkEntryCalledNonpopBaseSlot &&
           link_counts[2] == kLinkUncalledPopTokenBase && link_counts[3] == kLinkUncalledSlotBase);
    expect(caller_counts[0] == kCallerOpNone && caller_counts[1] == kCallerOpCall && caller_counts[2] == kCallerOpJmp);
    expect(alu_counts[1] == kAluAddCount && alu_counts[2] == kAluXorCount && alu_counts[3] == kAluOrCount && alu_counts[4] == kAluAdcCount);
    expect(reg_counts[4] == 0u);
    expect(reg_counts[0] == 994u && reg_counts[1] == 894u && reg_counts[2] == 1042u && reg_counts[3] == 402u &&
           reg_counts[5] == 724u && reg_counts[6] == 302u && reg_counts[7] == 676u && reg_counts[8] == 538u &&
           reg_counts[9] == 544u && reg_counts[10] == 508u && reg_counts[11] == 490u);
    expect(resolved_targets == kResolvedTotal);
    std::uint32_t disp_sum = 0u;
    for (std::size_t i = 0u; i < kStageDispTableCount312; ++i) {
        expect(disp_counts[kStageDispTable312[i].disp] == kStageDispTable312[i].count);
        disp_sum += kStageDispTable312[i].count;
    }
    expect(disp_sum == kRspDispStubCount);
    expect(kStageDispTableCount312 == 9u);
    std::sort(imm_values.begin(), imm_values.end());
    std::uint32_t distinct_imm = 0u;
    std::uint32_t dup_groups = 0u;
    std::int32_t imm_min = imm_signed_312(imm_values[0]);
    std::int32_t imm_max = imm_min;
    for (std::size_t i = 0u; i < imm_values.size();) {
        std::size_t j = i + 1u;
        while (j < imm_values.size() && imm_values[j] == imm_values[i]) ++j;
        ++distinct_imm;
        if (j - i == 2u) ++dup_groups;
        expect(j - i <= 2u);
        const std::int32_t sv = imm_signed_312(imm_values[i]);
        if (sv < imm_min) imm_min = sv;
        if (sv > imm_max) imm_max = sv;
        i = j;
    }
    expect(distinct_imm == kDistinctImm312);
    expect(dup_groups == kDupImmGroups312);
    expect(imm_min == kImmSignedMin312 && imm_max == kImmSignedMax312);
    std::uint32_t res_sections[2] = {0u, 0u};
    std::uint32_t tgt_sections[2] = {0u, 0u};
    std::uint32_t cover_counts[65] = {0u};
    std::uint32_t stub_entries = 0u;
    for (std::size_t i = 0u; i < kResolvedTotal; ++i) {
        const ResolvedRecord312& rr = kResolvedTable312[i];
        DecodedStub312 d;
        const bool ok = verify_resolved_312(rr, &d);
        expect(ok);
        if (ok) ++r.resolved_verified;
        expect(rr.map_id < kStubTotal);
        const StubRecord312& s = kStubTable312[rr.map_id];
        expect(s.entry_rva == rr.entry_rva && s.add_rva == rr.add_rva && s.jmp_rva == rr.jmp_rva &&
               s.imm_u == rr.imm_u && s.caller_rva == rr.caller_rva && s.target_rva == rr.target_rva);
        expect(s.id == rr.map_id);
        expect(s.link == 0u && s.stage == 0u && s.caller_op == 1u);
        expect(rr.section == s.section);
        expect(rr.target_section == rr.section);
        expect(rr.section < 2u && rr.target_section < 2u);
        expect(rr.cover64 >= kResolvedCoverMin && rr.cover64 <= kResolvedCoverMax);
        expect(rr.is_stub_entry <= 1u);
        if (rr.is_stub_entry != 0u) ++stub_entries;
        expect((rr.is_stub_entry != 0u) == (find_stub_by_entry(rr.target_rva) != nullptr));
        for (std::size_t j = 0u; j < i; ++j) {
            expect(kResolvedTable312[j].entry_rva != rr.entry_rva);
            expect(kResolvedTable312[j].target_rva != rr.target_rva);
        }
        ++res_sections[rr.section];
        ++tgt_sections[rr.target_section];
        ++cover_counts[rr.cover64];
    }
    expect(res_sections[0] == kResolvedSectionIo && res_sections[1] == kResolvedSectionPd);
    expect(tgt_sections[0] == kResolvedSectionIo && tgt_sections[1] == kResolvedSectionPd);
    expect(stub_entries == kResolvedStubEntryTargets);
    expect(cover_counts[64] == kResolvedCover64);
    expect(cover_counts[0] == kResolvedCoverZero);
    std::uint32_t cover_ge56 = 0u, cover_ge48 = 0u, cover_ge32 = 0u;
    for (std::uint32_t i = 0u; i <= 64u; ++i) {
        if (i >= 56u) cover_ge56 += cover_counts[i];
        if (i >= 48u) cover_ge48 += cover_counts[i];
        if (i >= 32u) cover_ge32 += cover_counts[i];
    }
    expect(cover_ge56 == kResolvedCoverGe56 && cover_ge48 == kResolvedCoverGe48 && cover_ge32 == kResolvedCoverGe32);
    std::uint32_t section_counts_obs[2] = {0u, 0u};
    std::uint32_t stub_entry_sec[2] = {0u, 0u};
    std::uint32_t stub_entries_obs = 0u, non_stub_obs = 0u;
    std::uint32_t in_w04_obs = 0u, new_w04_obs = 0u, new_io_obs = 0u, new_pd_obs = 0u;
    std::uint32_t new_stub_obs = 0u, in_w01_obs = 0u, not_w01_obs = 0u;
    std::uint64_t hits_total_obs = 0u;
    std::uint32_t obs_min = 0xFFFFFFFFu, obs_max = 0u;
    std::uint32_t run_members[static_cast<std::size_t>(ObservedRun312::Count)] = {0u};
    std::uint32_t run_masks_seen = 0u;
    for (std::size_t i = 0u; i < kObservedTotal; ++i) {
        const ObservedTarget312& h = kObservedTable312[i];
        const bool section_ok = h.section < 2u;
        const bool flags_ok = h.is_stub_entry <= 1u && h.in_w04_175 <= 1u && h.in_w01_resolved <= 1u &&
            h.run_count >= 1u && h.run_count <= kObservedRunCount;
        expect(section_ok && flags_ok);
        if (!section_ok || !flags_ok) continue;
        ++r.observed_verified;
        std::uint32_t bits = 0u;
        for (std::uint32_t bit = 0u; bit < 8u; ++bit) {
            if ((h.runs_mask & (1u << bit)) != 0u) ++bits;
        }
        expect(bits == h.run_count);
        for (std::uint32_t bit = 0u; bit < kObservedRunCount; ++bit) {
            if ((h.runs_mask & (1u << bit)) != 0u) ++run_members[bit];
        }
        run_masks_seen |= h.runs_mask;
        const bool range_ok = h.section == 0u
            ? (h.target_rva >= kObservedIoRvaMin && h.target_rva <= kObservedIoRvaMax)
            : (h.target_rva >= kObservedPdRvaMin && h.target_rva <= kObservedPdRvaMax);
        expect(range_ok);
        expect(h.hits > 0u);
        const StubRecord312* sp = find_stub_by_add(h.via_stub_add_rva);
        expect(sp != nullptr);
        if (sp != nullptr) {
            expect(sp->section == h.section);
            expect(sp->entry_rva < h.via_stub_add_rva);
            const bool resolved_match = sp->link == 0u && sp->target_rva == h.target_rva;
            expect(resolved_match == (h.in_w01_resolved != 0u));
        }
        const StubRecord312* target_stub = find_stub_by_entry(h.target_rva);
        expect((target_stub != nullptr) == (h.is_stub_entry != 0u));
        if (h.is_stub_entry != 0u) {
            ++stub_entries_obs;
            ++stub_entry_sec[h.section];
            if (h.in_w04_175 == 0u) ++new_stub_obs;
        } else {
            ++non_stub_obs;
        }
        if (h.in_w04_175 != 0u) {
            ++in_w04_obs;
        } else {
            ++new_w04_obs;
            if (h.section == 0u) ++new_io_obs; else ++new_pd_obs;
        }
        if (h.in_w01_resolved != 0u) ++in_w01_obs; else ++not_w01_obs;
        ++section_counts_obs[h.section];
        hits_total_obs += h.hits;
        if (h.target_rva < obs_min) obs_min = h.target_rva;
        if (h.target_rva > obs_max) obs_max = h.target_rva;
        if (i > 0u) expect(kObservedTable312[i - 1u].target_rva < h.target_rva);
        bool via_seen = false;
        bool target_seen = false;
        for (std::size_t j = 0u; j < i; ++j) {
            if (kObservedTable312[j].via_stub_add_rva == h.via_stub_add_rva) via_seen = true;
            if (kObservedTable312[j].target_rva == h.target_rva) target_seen = true;
        }
        expect(!via_seen && !target_seen);
    }
    expect(r.observed_verified == kObservedTotal);
    expect(section_counts_obs[0] == kObservedSectionIo && section_counts_obs[1] == kObservedSectionPd);
    expect(stub_entries_obs == kObservedStubEntries && non_stub_obs == kObservedNonStubEntries);
    expect(stub_entry_sec[0] == kObservedStubEntriesIo && stub_entry_sec[1] == kObservedStubEntriesPd);
    expect(in_w04_obs == kObservedInW04 && new_w04_obs == kObservedNewVsW04);
    expect(new_io_obs == kObservedNewIo && new_pd_obs == kObservedNewPd && new_stub_obs == kObservedNewStubEntries);
    expect(in_w01_obs == kObservedInW01Resolved && not_w01_obs == kObservedNotInW01Resolved);
    expect(hits_total_obs == kObservedHitsTotal);
    expect(obs_min == kObservedRvaMin && obs_max == kObservedRvaMax);
    expect(run_masks_seen == 0xFFu);
    std::uint64_t run_hits_sum = 0u;
    std::uint32_t run_io_hits = 0u, run_qad_hits = 0u;
    for (std::size_t i = 0u; i < kObservedRunCount; ++i) {
        const ObservedRun312Info& run = kObservedRunTable312[i];
        expect(nonempty(run.name));
        expect(run.total_hits > 0u && run.distinct_stubs == run.distinct_targets);
        expect(run_members[i] == run.distinct_targets);
        expect(run.section_mask < 4u);
        expect(run.hits_io + run.hits_qad == run.total_hits);
        run_hits_sum += run.total_hits;
        run_io_hits += run.hits_io;
        run_qad_hits += run.hits_qad;
        for (std::size_t j = 0u; j < i; ++j) expect(!string_equal(kObservedRunTable312[j].name, run.name));
    }
    expect(run_hits_sum == kObservedHitsTotal);
    expect(run_io_hits + run_qad_hits == kObservedHitsTotal);
    std::uint32_t equal_q = 0u, diff_q = 0u, diff_bytes = 0u;
    for (std::size_t i = 1u; i < kContextShownQwords; ++i) {
        const std::uint64_t a = kTrace11ContextQwords[i];
        const std::uint64_t b = kT12ContextQwords[i];
        if (a == b) {
            ++equal_q;
        } else {
            ++diff_q;
            for (std::size_t k = 0u; k < 8u; ++k) {
                const std::uint8_t ba = static_cast<std::uint8_t>(a >> (8u * k));
                const std::uint8_t bb = static_cast<std::uint8_t>(b >> (8u * k));
                if (ba != bb) ++diff_bytes;
            }
        }
    }
    expect(kTrace11ContextQwords[0] != kT12ContextQwords[0]);
    expect(equal_q == kContextEqualQwordsExclFirst);
    expect(diff_q == kContextDifferingQwordsExclFirst);
    expect(diff_bytes == kContextDifferingBytes);
    expect(kTrace11ContextQwords[1] == 0x90bfa21daf19e815ULL && kT12ContextQwords[1] == 0x90bfa21daf19e815ULL);
    expect(kTrace11ContextQwords[7] == 0x000000009be115aaULL && kT12ContextQwords[7] == 0x000000003897a633ULL);
    expect(kTrace11ContextQwords[15] == 0xf8b394be24bd71f2ULL && kT12ContextQwords[15] == 0xf8b3942dc0ad1472ULL);
    expect(kContextConvention312.context_reg == kRegContext && kContextConvention312.context_window_bytes == kContextWindowBytes);
    expect(kContextConvention312.trace11_r14 == kTrace11R14 && kContextConvention312.t12_r14 == kT12R14 &&
           kContextConvention312.pilot1_r14 == kPilot1R14);
    expect(kContextConvention312.r15_constant == kR15Constant);
    expect(kContextConvention312.trace11_r12_nonnull == kTrace11R12Nonnull &&
           kContextConvention312.trace11_r12_total == kTrace11R12Total);
    expect(kContextConvention312.t12_r12_nonnull == kT12R12Nonnull &&
           kContextConvention312.t12_r12_null == kT12R12Null &&
           kContextConvention312.t12_r12_total == kT12R12Total);
    const TraceRunFacts312* t11 = find_trace_run("trace11");
    const TraceRunFacts312* t12 = find_trace_run("t12");
    const TraceRunFacts312* p1 = find_trace_run("pilot1");
    expect(t11 != nullptr && t12 != nullptr && p1 != nullptr);
    if (t11 != nullptr && t12 != nullptr && p1 != nullptr) {
        expect(t11->hits == kTrace11Hits && t11->distinct_stubs == kTrace11Distinct && t11->distinct_targets == kTrace11Distinct);
        expect(t12->hits == kT12Hits && t12->distinct_stubs == kT12Distinct && t12->distinct_targets == kT12Distinct);
        expect(p1->hits == kPilot1Hits && p1->distinct_stubs == kPilot1Distinct && p1->distinct_targets == kPilot1Distinct);
        expect(t11->rsp_span_bytes == kTrace11RspSpan && t11->rsp_distinct == kTrace11RspDistinct);
        expect(t12->rsp_span_bytes == kT12RspSpan && t12->rsp_distinct == kT12RspDistinct);
        expect(p1->rsp_span_bytes == kPilot1RspSpan && p1->rsp_distinct == kPilot1RspDistinct);
        expect(t11->rsp_max - t11->rsp_min == kTrace11RspSpan && t11->rsp_min == kTrace11RspMin && t11->rsp_max == kTrace11RspMax);
        expect(t12->rsp_max - t12->rsp_min == kT12RspSpan && t12->rsp_min == kT12RspMin && t12->rsp_max == kT12RspMax);
        expect(t11->module_base == kTrace11Base && t12->module_base == kT12Base && p1->module_base == kPilot1Base);
        expect(t11->r14_value == kTrace11R14 && t12->r14_value == kT12R14 && p1->r14_value == kPilot1R14);
        expect(t11->r14_distinct == 1u && t12->r14_distinct == 1u && p1->r14_distinct == 1u);
        expect(t11->r15_value == kR15Constant && t12->r15_value == kR15Constant);
        expect(t11->r13_distinct == 1u && t12->r13_distinct == 1u);
        expect(t11->r12_nonnull == kTrace11R12Nonnull && t11->r12_null == 0u);
        expect(t12->r12_nonnull == kT12R12Nonnull && t12->r12_null == kT12R12Null);
        expect(t11->distinct_pre == 54u && t11->distinct_imm == 55u && t11->distinct_add_regs == 10u && t11->last_new_stub_hit == 432u);
        expect(t12->distinct_pre == 171u && t12->distinct_imm == 175u && t12->distinct_add_regs == 10u && t12->last_new_stub_hit == 4043u);
        expect(p1->distinct_imm == 48u && p1->distinct_add_regs == 9u);
    }
    expect(kWalkerCount312 == 3u);
    if (kWalkerCount312 == 3u) {
        const WalkerRecord312& w0 = kWalkerTable312[0];
        expect(string_equal(w0.run, "trace11") && string_equal(w0.reg, "rsi") && w0.direction == WalkDirection312::Forward);
        expect(w0.in_module_hits == kWalkerTrace11RsiHits && w0.distinct_rvas == kWalkerTrace11RsiDistinctRvas);
        expect(w0.rva_min == kWalkerTrace11RsiRvaMin && w0.rva_max == kWalkerTrace11RsiRvaMax);
        expect(w0.positive_steps == kWalkerTrace11RsiPositive && w0.negative_steps == kWalkerTrace11RsiNegative);
        expect(w0.large_jumps == kWalkerTrace11RsiLarge && w0.repeats == kWalkerTrace11RsiRepeats);
        expect(w0.step_min == kWalkerTrace11RsiStepMin && w0.step_max == kWalkerTrace11RsiStepMax);
        expect(w0.window_matches == kWalkerTrace11RsiWindowsMatch && w0.window_samples == kWalkerTrace11RsiWindowsSampled);
        const WalkerRecord312& w1 = kWalkerTable312[1];
        expect(string_equal(w1.run, "t12") && string_equal(w1.reg, "rdi") && w1.direction == WalkDirection312::Backward);
        expect(w1.positive_steps == kWalkerT12RdiPositive && w1.negative_steps == kWalkerT12RdiNegative);
        expect(w1.repeats == kWalkerT12RdiRepeats && w1.step_min == kWalkerT12RdiStepMin && w1.step_max == kWalkerT12RdiStepMax);
        const WalkerRecord312& w2 = kWalkerTable312[2];
        expect(string_equal(w2.run, "t12") && string_equal(w2.reg, "r10") && w2.direction == WalkDirection312::Backward);
        expect(w2.negative_steps == kWalkerT12R10Changes && w2.rva_min == kWalkerT12R10EndRva && w2.rva_max == kWalkerT12R10StartRva);
    }
    expect(kIdentityPrefix16Matches == 0u && kIdentityPrefix24Matches == 0u && kIdentityPrefix32Matches == 0u);
    expect(kIdentitySameRvaEqual == 0u && kIdentitySameRvaChecked == 17u);
    expect(kIdentity311ConstantsTested == 7u && kIdentity311ConstantsPresent == 0u);
    expect(kIoUnresolvedAfterUnion + kStaticTraceUnionTargets == kSupersededV31205IoStubs);
    std::uint32_t status_counts[3] = {0u, 0u, 0u};
    for (std::size_t i = 0u; i < kTreeStatusCount312; ++i) {
        const TreeStatusRow312& row = kTreeStatus312[i];
        expect(nonempty(row.component) && nonempty(row.evidence) && nonempty(row.note));
        expect(row.status < 3u);
        if (row.status < 3u) ++status_counts[row.status];
    }
    expect(status_counts[0] > 0u && status_counts[1] > 0u);
    expect(status_counts[3u - 1u] > 0u);
    expect(kTreeStatusCount312 == 24u);
    expect(status_counts[0] == 18u && status_counts[1] == 3u && status_counts[2] == 3u);
    r.status_rows = static_cast<std::uint32_t>(kTreeStatusCount312);
    r.resolve_checks = static_cast<std::uint32_t>(kResolvedTotal);
    expect(kStubTable312[0].entry_rva == 0x150b1e2u);
    expect(kStubTable312[kStubTotal - 1u].id == kStubTotal - 1u);
    expect(resolve_call_trampoline_rva(0x2bebd0eu, 0xffa5ab59u) == 0x2646867u);
    expect(resolve_call_trampoline_va(0x7ff724b20000ULL + 0x2bebd0eULL, 0xffa5ab59u) ==
           0x7ff724b20000ULL + 0x2646867ULL);
    expect(resolve_call_trampoline_rva(0x150e014u, 0x006e4db2u) == 0x1bf2dc6u);
    expect(resolve_call_trampoline_va(0x1000ULL, 0xFFFFFFF0u) == 0xFF0ULL);
    expect(imm_signed_312(0xffa5ab59u) == -5919911);
    expect(imm_signed_312(0x006e4db2u) == 7228850);
    expect(kResolvedTable312[0].target_rva == 0x190ec28u);
    r.ok = r.failures == 0u;
    return r;
}
}
const Vm312Report& validate_vm_312() noexcept {
    static const Vm312Report report = build_report();
    return report;
}
}
