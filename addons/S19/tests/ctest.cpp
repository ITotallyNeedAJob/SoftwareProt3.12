#include "x86_to_r008.hpp"
#include "deobfuscate.hpp"
#include "protected_pe.hpp"
#include <cstdio>
#include <cstring>
#include <vector>
namespace {
int g_pass = 0;
int g_fail = 0;
void check(bool ok, const char* name) {
    if (ok) { ++g_pass; std::printf("PASS %s\n", name); }
    else { ++g_fail; std::printf("FAIL %s\n", name); }
}
std::vector<s19::u8> hex(const char* s) {
    std::vector<s19::u8> out;
    while (*s) {
        unsigned v = 0u;
        for (int i = 0; i < 2 && *s; ++i, ++s) {
            char c = *s;
            unsigned n = (c >= '0' && c <= '9') ? static_cast<unsigned>(c - '0')
                       : (c >= 'a' && c <= 'f') ? static_cast<unsigned>(c - 'a' + 10u)
                       : (c >= 'A' && c <= 'F') ? static_cast<unsigned>(c - 'A' + 10u) : 0u;
            v = (v << 4u) | n;
        }
        out.push_back(static_cast<s19::u8>(v));
    }
    return out;
}
const char* kRealRun = "83c71483c701d1efd1e783c70283c703c1ef02c1e702";
const char* kAllClasses =
    "01c809c821c829c831c883c00183c80183e00183e80183f001d1e0d1e8"
    "f7c001000000f7d0f7d8f7e0f7e8f7f0f7f8ffc0ffc8ffd0ffe00fc8c7c001000000";
void compile_options(r008::CompileOptions& o) {
    o.encrypt = true;
    o.seed = 7u;
    o.table_rva = 0x5286Cu;
}
}
int main() {
    s19::FrontendResult real = s19::map_bytes(hex(kRealRun), 0x004010D3ull, intel::CpuMode::M32);
    check(real.ok, "S19-01 real-run map succeeds");
    check(real.commands.size() == 8u, "S19-02 real-run eight commands");
    check(real.consumed == 22u, "S19-03 real-run consumes twenty-two bytes");
    const r008::u16 expect[8] = {4u, 4u, 0x1Du, 0x1Cu, 4u, 4u, 0x1Du, 0x1Cu};
    bool ids_ok = true;
    for (s19::u32 i = 0u; i < 8u; ++i)
        if (real.commands[i].command_id != expect[i]) ids_ok = false;
    check(ids_ok, "S19-04 real-run command ids match evidence");
    bool ev_ok = real.evidence.size() == 8u;
    for (const s19::MapEvidence& e : real.evidence)
        if (e.source == nullptr || e.opcode_class == nullptr || e.source[0] == '\0') ev_ok = false;
    check(ev_ok, "S19-05 evidence attached to every mapped instruction");
    bool addr_ok = true;
    for (s19::u32 i = 1u; i < real.addresses.size(); ++i)
        if (real.addresses[i] <= real.addresses[i - 1u]) addr_ok = false;
    check(addr_ok, "S19-06 addresses strictly increasing");
    r008::CompileOptions opts;
    compile_options(opts);
    r008::CompileResult compiled;
    r008::compile_function(real.commands, opts, compiled);
    check(compiled.commands.size() == 8u, "S19-07 compile emits eight commands");
    check(compiled.bytecode.size() == 8u * r008::kBcRecordSize, "S19-08 bytecode record count");
    check(!compiled.stub_pool.empty(), "S19-09 stub pool emitted");
    check(!compiled.encrypted.empty(), "S19-10 encrypted bytecode emitted");
    check(compiled.sections.size() == 2u, "S19-11 two VM sections");
    s19::DeobResult plain = s19::deobfuscate(compiled.bytecode, false, opts.seed);
    check(plain.ok, "S19-12 plaintext deobfuscate accepts bytecode");
    check(plain.records.size() == 8u, "S19-13 plaintext deobfuscate count");
    bool marker_ok = true;
    for (s19::u32 i = 0u; i < 8u; ++i)
        if (plain.records[i].command_id != expect[i]) marker_ok = false;
    check(marker_ok, "S19-14 plaintext records preserve command ids");
    s19::DeobResult dec = s19::deobfuscate(compiled.encrypted, true, opts.seed);
    check(dec.ok, "S19-15 encrypted deobfuscate round trip");
    check(dec.records.size() == 8u, "S19-16 encrypted deobfuscate instruction count");
    bool dec_ok = true;
    for (s19::u32 i = 0u; i < 8u; ++i)
        if (dec.records[i].command_id != expect[i]) dec_ok = false;
    check(dec_ok, "S19-17 decrypted command ids match original");
    r008::CompileResult again;
    r008::compile_function(real.commands, opts, again);
    check(compiled.bytecode == again.bytecode, "S19-18 bytecode reproducible");
    check(compiled.encrypted == again.encrypted, "S19-19 ciphertext reproducible");
    check(compiled.stub_pool == again.stub_pool, "S19-20 stub pool reproducible");
    std::vector<s19::u8> pe;
    check(s19::build_protected_pe(compiled, pe), "S19-21 protected PE built");
    s19::u32 v0 = 0u;
    s19::u32 v1 = 0u;
    s19::u32 entry = 0u;
    check(s19::validate_protected_pe(pe, v0, v1, entry), "S19-22 protected PE validates");
    check(v0 == static_cast<s19::u32>(compiled.stub_pool.size()), "S19-23 vmp0 section size");
    check(v1 == static_cast<s19::u32>(compiled.encrypted.size()), "S19-24 vmp1 section size");
    check(entry == 0x1000u, "S19-25 entry RVA in text stub");
    check(pe[0x200u] == 0xE9u, "S19-26 E9 entry redirect present");
    std::vector<s19::u8> pe2;
    s19::build_protected_pe(again, pe2);
    check(pe == pe2, "S19-27 protected PE reproducible");
    s19::FrontendResult all = s19::map_bytes(hex(kAllClasses), 0x00402000ull, intel::CpuMode::M32);
    check(all.ok, "S19-28 all evidenced classes map");
    check(all.commands.size() == 25u, "S19-29 all-classes command count");
    r008::CompileResult allc;
    r008::compile_function(all.commands, opts, allc);
    check(allc.bytecode.size() == 25u * r008::kBcRecordSize, "S19-30 all-classes bytecode size");
    s19::DeobResult alld = s19::deobfuscate(allc.encrypted, true, opts.seed);
    check(alld.ok && alld.records.size() == 25u, "S19-31 all-classes deobfuscate count");
    s19::u32 distinct = 0u;
    bool seen[256] = {};
    for (const r008::DecodedInsn& c : all.commands)
        if (!seen[c.command_id & 0xFFu]) { seen[c.command_id & 0xFFu] = true; ++distinct; }
    check(distinct == 19u, "S19-32 nineteen distinct command ids covered");
    s19::FrontendResult bad1 = s19::map_bytes(hex("c3"), 0x00401000ull, intel::CpuMode::M32);
    check(!bad1.ok && bad1.commands.empty(), "S19-33 fail closed on RET");
    s19::FrontendResult bad2 = s19::map_bytes(hex("e800000000"), 0x00401000ull, intel::CpuMode::M32);
    check(!bad2.ok && bad2.commands.empty(), "S19-34 fail closed on CALL rel32");
    s19::FrontendResult bad3 = s19::map_bytes(hex("8b45fc"), 0x00401000ull, intel::CpuMode::M32);
    check(!bad3.ok && bad3.commands.empty(), "S19-35 fail closed on MOV reg,mem");
    s19::FrontendResult bad4 = s19::map_bytes(hex("83f807"), 0x00401000ull, intel::CpuMode::M32);
    check(!bad4.ok && bad4.commands.empty(), "S19-36 fail closed on CMP imm8");
    s19::FrontendResult bad5 = s19::map_bytes(hex("0f1f4000"), 0x00401000ull, intel::CpuMode::M32);
    check(!bad5.ok && bad5.commands.empty(), "S19-37 fail closed on 0F escape");
    s19::FrontendResult bad6 = s19::map_bytes(hex("83c714c3"), 0x00401000ull, intel::CpuMode::M32);
    check(!bad6.ok && bad6.commands.empty(), "S19-38 fail closed on mid-run unsupported opcode");
    check(bad6.rejected_opcode == 0xC3u, "S19-39 rejected opcode recorded");
    s19::DeobResult badrecord = s19::deobfuscate(std::vector<s19::u8>(0x70u, 0u), false, opts.seed);
    check(!badrecord.ok, "S19-40 deobfuscate rejects bad marker");
    std::printf("S19 summary real=8/22 all=25/63 ids=19 bytecode=%u encrypted=%u stub=%u pe=%u\n", static_cast<unsigned>(compiled.bytecode.size()), static_cast<unsigned>(compiled.encrypted.size()), static_cast<unsigned>(compiled.stub_pool.size()), static_cast<unsigned>(pe.size()));
    std::printf("S19 ctests: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
