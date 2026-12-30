#ifndef VMP311_X64_LAYER_HPP
#define VMP311_X64_LAYER_HPP
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp311 {
namespace x64 {
enum class Arch : std::uint8_t { X86 = 0u, X64 = 1u };
constexpr std::uint32_t kPeSignature       = 0x00004550u;
constexpr std::uint16_t kMachineAmd64      = 0x8664u;
constexpr std::uint16_t kMachineI386       = 0x014cu;
constexpr std::uint16_t kPe32PlusMagic     = 0x020bu;
constexpr std::uint16_t kPe32Magic         = 0x010bu;
constexpr std::size_t   kCoffSize          = 20u;
constexpr std::size_t   kOpt64Size         = 0xF0u;
constexpr std::size_t   kSectionSize       = 40u;
constexpr std::size_t   kDirCount          = 16u;
constexpr std::uint32_t kPageSize          = 0x1000u;
constexpr std::uint64_t kImageBase64       = 0x140000000ULL;
constexpr std::uint32_t kGuiEntryRva       = 0x03ae6d50u;
constexpr std::uint32_t kConEntryRva       = 0x03f57e74u;
constexpr std::uint32_t kGuiDllChars       = 0x8160u;
constexpr std::uint32_t kConDllChars       = 0x8160u;
constexpr std::uint32_t kGuiImportRva      = 0x04bd70c0u;
constexpr std::uint32_t kGuiImportSize     = 0x00000104u;
constexpr std::uint32_t kConImportRva      = 0x050fa958u;
constexpr std::uint32_t kConImportSize     = 0x00000050u;
constexpr std::uint32_t kGuiIatRva         = 0x033c6000u;
constexpr std::uint32_t kGuiIatSize        = 0x000000c8u;
constexpr std::uint32_t kConIatRva         = 0x027c2000u;
constexpr std::uint32_t kConIatSize        = 0x00000038u;
constexpr std::uint8_t  kRelocAbsolute     = 0u;
constexpr std::uint8_t  kRelocHighLow      = 3u;
constexpr std::uint8_t  kRelocDir64        = 10u;
constexpr std::uint64_t kImportOrdinal64   = 0x8000000000000000ULL;
constexpr std::uint32_t kImportOrdinal32   = 0x80000000u;
constexpr std::size_t   kShadowSpace       = 0x20u;
constexpr std::size_t   kStackAlign        = 0x10u;
constexpr std::size_t   kSlotBytes         = 8u;
constexpr std::size_t   kGprCount          = 16u;
constexpr std::size_t   kVirtRegCount      = 16u;
constexpr std::size_t   kXmmCount          = 16u;
struct EvidenceRun {
    const char*    id;
    const char*    file;
    std::uint64_t  offset;
    const std::uint8_t* bytes;
    std::size_t    size;
};
extern const std::uint8_t eGuiPe[264];
extern const std::uint8_t eGuiSections[440];
extern const std::uint8_t eGuiEntry[4];
extern const std::uint8_t eGuiStub[96];
extern const std::uint8_t eGuiAlign[32];
extern const std::uint8_t eGuiReloc[164];
extern const std::uint8_t eConPe[264];
extern const std::uint8_t eConSections[360];
extern const std::uint8_t eConEntry[4];
extern const std::uint8_t eConStub[96];
extern const std::uint8_t eConCtx[45];
extern const std::uint8_t eConFetch[16];
extern const std::uint8_t eConIret[16];
extern const std::uint8_t eConReloc[164];
extern const std::uint8_t eX86Dispatch[48];
extern const std::uint8_t eX86Iret[8];
extern const std::uint8_t eX86Reloc[32];
extern const EvidenceRun kEvidence[];
extern const std::size_t kEvidenceCount;
struct Pe64Info {
    std::uint16_t machine{0u};
    std::uint16_t section_count{0u};
    std::uint16_t optional_size{0u};
    std::uint16_t characteristics{0u};
    std::uint16_t magic{0u};
    std::uint16_t subsystem{0u};
    std::uint16_t dll_characteristics{0u};
    std::uint32_t entry_rva{0u};
    std::uint32_t base_of_code{0u};
    std::uint32_t size_of_image{0u};
    std::uint32_t size_of_headers{0u};
    std::uint32_t section_alignment{0u};
    std::uint32_t file_alignment{0u};
    std::uint32_t directory_count{0u};
    std::uint64_t image_base{0ULL};
    std::uint32_t dir_rva[kDirCount]{};
    std::uint32_t dir_size[kDirCount]{};
};
struct SectionInfo {
    char          name[9]{};
    std::uint32_t virtual_size{0u};
    std::uint32_t virtual_address{0u};
    std::uint32_t raw_size{0u};
    std::uint32_t raw_ptr{0u};
    std::uint32_t characteristics{0u};
};
struct RelocStats {
    std::uint32_t blocks{0u};
    std::uint32_t entries{0u};
    std::uint32_t absolute{0u};
    std::uint32_t highlow{0u};
    std::uint32_t dir64{0u};
    std::uint32_t other{0u};
    std::uint32_t malformed{0u};
};
struct ImportSlot {
    bool          by_ordinal{false};
    std::uint16_t ordinal{0u};
    std::uint16_t hint{0u};
    std::uint64_t thunk{0ULL};
    std::uint32_t name_rva{0u};
};
struct ImportResult {
    std::uint32_t descriptors{0u};
    std::vector<ImportSlot> slots;
};
bool parse_pe64(const std::uint8_t* data, std::size_t size,
                Pe64Info& out, std::vector<SectionInfo>* sections);
bool rva_to_offset(const Pe64Info& pe, const std::vector<SectionInfo>& sections,
                   std::uint32_t rva, std::size_t& offset);
bool parse_relocs(const std::uint8_t* data, std::size_t size, RelocStats& out);
bool apply_relocs64(std::vector<std::uint8_t>& image, std::uint32_t table_rva,
                    std::uint32_t table_size, std::uint64_t delta,
                    RelocStats* stats);
bool parse_import64(const std::vector<std::uint8_t>& image, const Pe64Info& pe,
                    const std::vector<SectionInfo>& sections,
                    std::uint32_t dir_rva, std::uint32_t dir_size,
                    ImportResult& out);
enum class RegKind : std::uint8_t { Gpr64 = 0u, Rip = 1u, Flags = 2u, Xmm = 3u };
struct RegDesc {
    const char* name{""};
    RegKind     kind{RegKind::Gpr64};
    std::uint8_t width_bytes{8u};
    bool        volatile_win64{false};
};
std::size_t      register_count() noexcept;
const RegDesc&   register_desc(std::size_t index) noexcept;
const char*      register_name(std::size_t index) noexcept;
const char*      x86_gpr_name(std::size_t index) noexcept;
bool             is_gpr64(std::size_t index) noexcept;
bool             is_volatile_win64(std::size_t index) noexcept;
struct CallFrame {
    std::uint32_t shadow_space{0x20u};
    std::uint32_t stack_align{0x10u};
    std::uint8_t  integer_arg_regs{4u};
    std::uint8_t  xmm_arg_regs{4u};
    const char*   return_reg{"RAX"};
    std::uint32_t entry_rsp_mod16{8u};
};
CallFrame win64_call_frame() noexcept;
bool        entry_rsp_aligned(std::uint64_t rsp) noexcept;
std::uint32_t call_frame_bytes(std::uint32_t stack_argument_bytes) noexcept;
enum class ControlKind : std::uint8_t {
    None = 0u, Syscall, Sysret, Iretq, Pushfq, Popfq, Ret, Swapgs,
    StackAlign, StackCleanup, ShadowStore, ContextStore, OpcodeFetch
};
struct ControlOp {
    ControlKind kind{ControlKind::None};
    std::uint8_t length{0u};
    std::uint8_t imm{0u};
    const char*  reg{""};
    std::uint8_t slot{0u};
};
bool        decode_control(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept;
const char* control_name(ControlKind kind) noexcept;
bool        parse_mov_eax_imm32(const std::uint8_t* p, std::size_t n,
                                std::uint32_t& id) noexcept;
struct SyscallSpec {
    std::uint32_t build;
    std::uint32_t nt_query_information_process;
    const char*   name;
};
std::size_t          syscall_table_size() noexcept;
const SyscallSpec&   syscall_spec(std::size_t i) noexcept;
std::uint32_t        syscall_id_for_build(std::uint32_t build) noexcept;
struct DispatcherModel {
    Arch        arch{Arch::X64};
    const char* bytecode_ptr{""};
    const char* context_ptr{""};
    std::uint8_t opcode_bytes{4u};
    std::uint8_t table_stride{8u};
    std::uint8_t key_bytes{4u};
    const char* tail_gate{""};
    const char* register_width{""};
};
void        dispatcher_model(Arch arch, DispatcherModel& out) noexcept;
const char* arch_name(Arch arch) noexcept;
bool verify_evidence(const std::string& root, std::string& error);
}
}
#endif
