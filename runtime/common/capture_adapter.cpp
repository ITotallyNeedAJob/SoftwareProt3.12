#include <string>
#include "../../third-party/devirt/vm_context_full.hpp"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <sstream>
namespace devirt {
namespace vmctx {
namespace {
constexpr std::uint32_t kEdiWindowBytes   = 1024u;
constexpr std::uint32_t kEspWindowBytes   = 1024u;
constexpr std::uint32_t kEdiPrefixBytes   = 259u;
constexpr std::uint32_t kEdiPrefixBack    = 32u;
struct ParsedBlock {
    std::uint32_t index{0u};
    std::uint32_t hit_va{0u};
    std::uint32_t exception_code{0u};
    std::uint32_t context_flags{0u};
    std::uint32_t eax{0u}, ebx{0u}, ecx{0u}, edx{0u};
    std::uint32_t esi{0u}, edi{0u}, ebp{0u}, esp{0u};
    std::uint32_t eip{0u}, eflags{0u};
    std::uint16_t cs{0u}, ss{0u}, ds{0u}, es{0u}, fs{0u}, gs{0u};
    std::uint32_t dr0{0u}, dr1{0u}, dr2{0u}, dr3{0u}, dr6{0u}, dr7{0u};
    std::uint32_t esp0{0u}, esp4{0u};
    std::array<std::uint8_t, kWindowBytes> window{};
};
[[maybe_unused]] bool read_file(const std::string& path, std::vector<std::uint8_t>& out) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) return false;
    in.seekg(0, std::ios::end);
    const std::streamoff n = in.tellg();
    if (n < 0) return false;
    out.resize(static_cast<std::size_t>(n));
    in.seekg(0, std::ios::beg);
    if (n > 0) {
        in.read(reinterpret_cast<char*>(out.data()), n);
        if (in.gcount() != n) return false;
    }
    return true;
}
[[maybe_unused]] bool hex_digit(char c, std::uint32_t& v) {
    if (c >= '0' && c <= '9') { v = static_cast<std::uint32_t>(c - '0'); return true; }
    if (c >= 'a' && c <= 'f') { v = static_cast<std::uint32_t>(c - 'a' + 10); return true; }
    if (c >= 'A' && c <= 'F') { v = static_cast<std::uint32_t>(c - 'A' + 10); return true; }
    return false;
}
[[maybe_unused]] bool parse_hex(const std::string& text, const std::string& key,
               std::uint32_t& out) {
    const std::size_t at = text.find(key);
    if (at == std::string::npos) return false;
    std::size_t p = at + key.size();
    if (p + 1u >= text.size()) return false;
    if (text[p] != '0' || (text[p + 1u] != 'x' && text[p + 1u] != 'X')) return false;
    p += 2u;
    std::uint32_t value = 0u;
    std::size_t digits = 0u;
    while (p < text.size() && digits < 8u) {
        std::uint32_t d = 0u;
        if (!hex_digit(text[p], d)) break;
        value = (value << 4u) | d;
        ++p;
        ++digits;
    }
    if (digits == 0u) return false;
    out = value;
    return true;
}
[[maybe_unused]] bool parse_hex16(const std::string& text, const std::string& key,
                 std::uint16_t& out) {
    std::uint32_t v = 0u;
    if (!parse_hex(text, key, v)) return false;
    out = static_cast<std::uint16_t>(v);
    return true;
}
[[maybe_unused]] bool parse_window(const std::string& text,
                  std::array<std::uint8_t, kWindowBytes>& out) {
    const std::size_t marker = text.find("[VM CONTEXT WINDOW]");
    if (marker == std::string::npos) return false;
    std::size_t p = text.find('\n', marker);
    if (p == std::string::npos) return false;
    ++p;
    for (std::size_t i = 0u; i < kWindowBytes; ++i) {
        while (p < text.size() && (text[p] == ' ' || text[p] == '\t' ||
                                   text[p] == '\r' || text[p] == '\n')) ++p;
        if (p + 1u >= text.size()) return false;
        std::uint32_t hi = 0u, lo = 0u;
        if (!hex_digit(text[p], hi) || !hex_digit(text[p + 1u], lo)) return false;
        out[i] = static_cast<std::uint8_t>((hi << 4u) | lo);
        p += 2u;
    }
    return true;
}
[[maybe_unused]] std::string indexed_name(const char* prefix, std::uint32_t index) {
    char suffix[16];
    std::snprintf(suffix, sizeof(suffix), "%04u", index);
    return std::string(prefix) + suffix + ".bin";
}
[[maybe_unused]] std::string join(const std::string& dir, const std::string& name) {
    if (dir.empty()) return name;
    const char last = dir[dir.size() - 1u];
    if (last == '/' || last == '\\') return dir + name;
    return dir + "/" + name;
}
[[maybe_unused]] bool parse_all_blocks(const std::string& dir, std::vector<ParsedBlock>& blocks,
                      std::string* error) {
    std::vector<std::uint8_t> raw;
    if (!read_file(join(dir, "capture_events"), raw)) {
        if (error) *error = "cannot read capture events in " + dir;
        return false;
    }
    const std::string text(reinterpret_cast<const char*>(raw.data()), raw.size());
    constexpr const char* kBegin = "=== SWARM VEH CAPTURE";
    constexpr const char* kEnd   = "=== END CAPTURE ===";
    std::size_t cursor = 0u;
    std::uint32_t ordinal = 0u;
    while (true) {
        const std::size_t begin = text.find(kBegin, cursor);
        if (begin == std::string::npos) break;
        const std::size_t end = text.find(kEnd, begin);
        if (end == std::string::npos) {
            if (error) *error = "unterminated capture block";
            return false;
        }
        const std::string block = text.substr(begin, end + std::string(kEnd).size() - begin);
        cursor = end + std::string(kEnd).size();
        ++ordinal;
        ParsedBlock b;
        b.index = ordinal;
        bool ok = true;
        ok = ok && parse_hex(block, "hit_va=", b.hit_va);
        ok = ok && parse_hex(block, "exception_code=", b.exception_code);
        ok = ok && parse_hex(block, "context_flags=", b.context_flags);
        ok = ok && parse_hex(block, "EAX=", b.eax);
        ok = ok && parse_hex(block, "EBX=", b.ebx);
        ok = ok && parse_hex(block, "ECX=", b.ecx);
        ok = ok && parse_hex(block, "EDX=", b.edx);
        ok = ok && parse_hex(block, "ESI=", b.esi);
        ok = ok && parse_hex(block, "EDI=", b.edi);
        ok = ok && parse_hex(block, "EBP=", b.ebp);
        ok = ok && parse_hex(block, "ESP=", b.esp);
        ok = ok && parse_hex(block, "EIP=", b.eip);
        ok = ok && parse_hex(block, "EFLAGS=", b.eflags);
        ok = ok && parse_hex16(block, "CS=", b.cs);
        ok = ok && parse_hex16(block, "SS=", b.ss);
        ok = ok && parse_hex16(block, "DS=", b.ds);
        ok = ok && parse_hex16(block, "ES=", b.es);
        ok = ok && parse_hex16(block, "FS=", b.fs);
        ok = ok && parse_hex16(block, "GS=", b.gs);
        ok = ok && parse_hex(block, "DR0=", b.dr0);
        ok = ok && parse_hex(block, "DR1=", b.dr1);
        ok = ok && parse_hex(block, "DR2=", b.dr2);
        ok = ok && parse_hex(block, "DR3=", b.dr3);
        ok = ok && parse_hex(block, "DR6=", b.dr6);
        ok = ok && parse_hex(block, "DR7=", b.dr7);
        ok = ok && parse_hex(block, "[esp]=", b.esp0);
        ok = ok && parse_hex(block, "[esp+4]=", b.esp4);
        ok = ok && parse_window(block, b.window);
        if (!ok) {
            if (error) {
                std::ostringstream os;
                os << "parse failure in capture block " << ordinal;
                *error = os.str();
            }
            return false;
        }
        blocks.push_back(b);
    }
    if (blocks.empty() && error) *error = "no capture blocks found";
    return !blocks.empty();
}
[[maybe_unused]] bool load_bytes(const std::string& dir, const char* prefix, std::uint32_t index,
                std::vector<std::uint8_t>& out, std::size_t expected,
                std::string* error) {
    const std::string path = join(dir, indexed_name(prefix, index));
    if (!read_file(path, out)) {
        if (error) *error = "missing or unreadable: " + path;
        return false;
    }
    if (out.size() != expected) {
        if (error) {
            std::ostringstream os;
            os << "wrong size for " << path << ": got " << out.size()
               << ", expected " << expected;
            *error = os.str();
        }
        return false;
    }
    return true;
}
[[maybe_unused]] bool populate(FullVmContext& ctx, const ParsedBlock& b,
              const std::string& dir, std::string* error) {
    std::vector<std::uint8_t> edi_window, esp_window, edi_prefix, vmctx;
    if (!load_bytes(dir, "veh_edi_0x400_",        b.index, edi_window, kEdiWindowBytes, error) ||
        !load_bytes(dir, "veh_esp_ptr_0x400_",    b.index, esp_window, kEspWindowBytes, error) ||
        !load_bytes(dir, "veh_edi_window_259_",   b.index, edi_prefix, kEdiPrefixBytes, error) ||
        !load_bytes(dir, "veh_vmctx_",            b.index, vmctx,      kWindowBytes,   error)) {
        ctx.last_error = VmStatus::CaptureFileMissing;
        return false;
    }
    ctx.capture_index  = b.index;
    ctx.hit_va         = b.hit_va;
    ctx.exception_code = b.exception_code;
    ctx.context_flags  = b.context_flags;
    ctx.eax = b.eax; ctx.ebx = b.ebx; ctx.ecx = b.ecx; ctx.edx = b.edx;
    ctx.esi = b.esi; ctx.edi = b.edi; ctx.ebp = b.ebp; ctx.esp = b.esp;
    ctx.eip = b.eip; ctx.eflags = b.eflags;
    ctx.cs = b.cs; ctx.ss = b.ss; ctx.ds = b.ds;
    ctx.es = b.es; ctx.fs = b.fs; ctx.gs = b.gs;
    ctx.dr0 = b.dr0; ctx.dr1 = b.dr1; ctx.dr2 = b.dr2; ctx.dr3 = b.dr3;
    ctx.dr6 = b.dr6; ctx.dr7 = b.dr7;
    ctx.vm_eip    = b.eip;
    ctx.vm_eflags = b.eflags;
    ctx.vm_esp    = b.esp;
    ctx.vm_ebp    = b.ebp;
    ctx.vm_context_window = b.window;
    ctx.vm_context_window_address = b.ebp - 6u;
    if (!std::equal(vmctx.begin(), vmctx.end(), b.window.begin())) {
        ++ctx.crosscheck_mismatches;
        ++ctx.warnings;
    }
    if (!ctx.memory.map(b.edi, edi_window.data(), edi_window.size())) {
        ctx.last_error = VmStatus::PageLimitReached;
        if (error) *error = "failed to map EDI window";
        return false;
    }
    if (b.edi >= kEdiPrefixBack &&
        !ctx.memory.map(b.edi - kEdiPrefixBack, edi_prefix.data(), edi_prefix.size())) {
        ctx.last_error = VmStatus::PageLimitReached;
        if (error) *error = "failed to map EDI-32 window";
        return false;
    }
    if (b.esp0 != 0u && b.esp0 != 0xffffffffu) {
        if (!ctx.memory.map(b.esp0, esp_window.data(), esp_window.size())) {
            ctx.last_error = VmStatus::PageLimitReached;
            if (error) *error = "failed to map [esp] pointer window";
            return false;
        }
    } else {
        ++ctx.sentinel_windows;
        ++ctx.warnings;
    }
    if (!ctx.memory.map(ctx.vm_context_window_address,
                        b.window.data(), b.window.size())) {
        ctx.last_error = VmStatus::PageLimitReached;
        if (error) *error = "failed to map VM context window";
        return false;
    }
    ctx.stack.clear();
    ctx.stack.set_base(b.esp + 8u);
    if (!ctx.stack.push(b.esp4) || !ctx.stack.push(b.esp0)) {
        ctx.last_error = VmStatus::StackOverflow;
        if (error) *error = "failed to seed data stack";
        return false;
    }
    ctx.memory.write(b.esp,     &b.esp0, sizeof(b.esp0));
    ctx.memory.write(b.esp + 4u, &b.esp4, sizeof(b.esp4));
    ctx.vreg_base = b.esp;
    ctx.vregs[0] = b.esp0;
    ctx.vregs[1] = b.esp4;
    ctx.last_error = VmStatus::Ok;
    return true;
}
}
[[maybe_unused]] bool load_from_capture(FullVmContext& out, const std::string& capture_dir,
                       std::uint32_t index, std::string* error) {
    out = FullVmContext{};
    if (index == 0u) {
        out.last_error = VmStatus::CaptureParseError;
        if (error) *error = "capture indices are 1-based";
        return false;
    }
    std::vector<ParsedBlock> blocks;
    if (!parse_all_blocks(capture_dir, blocks, error)) {
        out.last_error = VmStatus::CaptureParseError;
        return false;
    }
    if (index > blocks.size()) {
        out.last_error = VmStatus::CaptureParseError;
        if (error) *error = "capture index out of range";
        return false;
    }
    return populate(out, blocks[index - 1u], capture_dir, error);
}
[[maybe_unused]] LoadSummary load_all_captures(const std::string& capture_dir,
                              std::vector<FullVmContext>& out,
                              std::string* first_error) {
    LoadSummary summary;
    std::vector<ParsedBlock> blocks;
    if (!parse_all_blocks(capture_dir, blocks, first_error)) return summary;
    summary.discovered = blocks.size();
    out.clear();
    out.reserve(blocks.size());
    for (const ParsedBlock& b : blocks) {
        FullVmContext ctx;
        std::string err;
        const bool ok = populate(ctx, b, capture_dir, &err);
        if (ok) {
            ++summary.loaded;
            summary.total_pages += ctx.memory.page_count();
            summary.total_warnings += ctx.warnings;
        } else {
            ++summary.failed;
            summary.failed_indices.push_back(b.index);
            if (first_error && first_error->empty()) *first_error = err;
        }
        out.push_back(std::move(ctx));
    }
    return summary;
}
}
}
