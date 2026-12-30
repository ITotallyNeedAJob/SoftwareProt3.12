#ifndef VMP_DOTNET_FILE_HPP
#define VMP_DOTNET_FILE_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
#include "runtime_blobs.hpp"
#include "cil_table.hpp"
namespace vmpnet {
enum : uint32_t {
    COMIMAGE_FLAGS_ILONLY               = 0x00000001,
    COMIMAGE_FLAGS_32BITREQUIRED        = 0x00000002,
    COMIMAGE_FLAGS_IL_LIBRARY           = 0x00000004,
    COMIMAGE_FLAGS_STRONGNAMESIGNED     = 0x00000008,
    COMIMAGE_FLAGS_NATIVE_ENTRYPOINT    = 0x00000010,
    COMIMAGE_FLAGS_TRACKDEBUGDATA       = 0x00010000,
};
enum : uint8_t {
    ELEMENT_TYPE_END        = 0x00, ELEMENT_TYPE_VOID    = 0x01,
    ELEMENT_TYPE_BOOLEAN    = 0x02, ELEMENT_TYPE_CHAR    = 0x03,
    ELEMENT_TYPE_I1         = 0x04, ELEMENT_TYPE_U1      = 0x05,
    ELEMENT_TYPE_I2         = 0x06, ELEMENT_TYPE_U2      = 0x07,
    ELEMENT_TYPE_I4         = 0x08, ELEMENT_TYPE_U4      = 0x09,
    ELEMENT_TYPE_I8         = 0x0a, ELEMENT_TYPE_U8      = 0x0b,
    ELEMENT_TYPE_R4         = 0x0c, ELEMENT_TYPE_R8      = 0x0d,
    ELEMENT_TYPE_STRING     = 0x0e, ELEMENT_TYPE_PTR     = 0x0f,
    ELEMENT_TYPE_BYREF      = 0x10, ELEMENT_TYPE_VALUETYPE = 0x11,
    ELEMENT_TYPE_CLASS      = 0x12, ELEMENT_TYPE_VAR     = 0x13,
    ELEMENT_TYPE_ARRAY      = 0x14, ELEMENT_TYPE_GENERICINST = 0x15,
    ELEMENT_TYPE_TYPEDBYREF = 0x16, ELEMENT_TYPE_I       = 0x18,
    ELEMENT_TYPE_U          = 0x19, ELEMENT_TYPE_FNPTR   = 0x1b,
    ELEMENT_TYPE_OBJECT     = 0x1c, ELEMENT_TYPE_SZARRAY = 0x1d,
    ELEMENT_TYPE_MVAR       = 0x1e, ELEMENT_TYPE_CMOD_REQD = 0x1f,
    ELEMENT_TYPE_CMOD_OPT   = 0x20, ELEMENT_TYPE_INTERNAL = 0x21,
    ELEMENT_TYPE_MAX        = 0x22,
};
struct Cor20Header {
    uint32_t cb;
    uint16_t major, minor;
    uint32_t md_rva, md_size, flags, entry;
};
struct PeSection {
    std::array<char, 8> name{};
    uint32_t virtual_size, virtual_address, raw_size, raw_offset;
};
struct PeLayout {
    size_t pe_offset = 0;
    uint16_t machine = 0, magic = 0;
    std::vector<PeSection> sections;
    uint32_t clr_rva = 0, clr_size = 0;
};
bool parse_pe(const uint8_t *data, size_t size, PeLayout &out);
bool rva_to_offset(const PeLayout &pe, uint32_t rva, size_t &off);
bool read_cor20(const uint8_t *data, size_t size, const PeLayout &pe,
                Cor20Header &out);
bool is_managed_pe(const uint8_t *data, size_t size);
class Reader {
public:
    Reader(const uint8_t *data, size_t size, size_t pos = 0);
    uint8_t u8();
    uint16_t u16();
    uint32_t u32();
    uint64_t u64();
    void raw(void *dst, size_t n);
    std::string cstring();
    void seek(size_t pos);
    size_t pos() const { return pos_; }
    size_t size() const { return size_; }
    bool eof() const { return pos_ >= size_; }
private:
    const uint8_t *data_;
    size_t size_, pos_;
    void need(size_t n) const;
};
class ILData : public std::vector<uint8_t> {
public:
    ILData() = default;
    ILData(const uint8_t *data, size_t size) : std::vector<uint8_t>(data, data + size) {}
    uint32_t read_encoded(uint32_t &pos) const;
    void write_encoded(uint32_t value);
    uint8_t read_u8(uint32_t &pos) const;
    uint16_t read_u16(uint32_t &pos) const;
    uint32_t read_u32(uint32_t &pos) const;
    uint64_t read_u64(uint32_t &pos) const;
    std::string read_string(uint32_t &pos) const;
    void write_u8(uint8_t v);
    void write_u16(uint16_t v);
    void write_u32(uint32_t v);
    void write_u64(uint64_t v);
    void write_string(const std::string &s);
};
enum TokenType : uint32_t {
    ttModule                = 0x00u << 24,
    ttTypeRef               = 0x01u << 24,
    ttTypeDef               = 0x02u << 24,
    ttField                 = 0x04u << 24,
    ttMethodDef             = 0x06u << 24,
    ttParam                 = 0x08u << 24,
    ttInterfaceImpl         = 0x09u << 24,
    ttMemberRef             = 0x0au << 24,
    ttConstant              = 0x0bu << 24,
    ttCustomAttribute       = 0x0cu << 24,
    ttFieldMarshal          = 0x0du << 24,
    ttDeclSecurity          = 0x0eu << 24,
    ttClassLayout           = 0x0fu << 24,
    ttFieldLayout           = 0x10u << 24,
    ttStandAloneSig         = 0x11u << 24,
    ttEventMap              = 0x12u << 24,
    ttEvent                 = 0x14u << 24,
    ttPropertyMap           = 0x15u << 24,
    ttProperty              = 0x17u << 24,
    ttMethodSemantics       = 0x18u << 24,
    ttMethodImpl            = 0x19u << 24,
    ttModuleRef             = 0x1au << 24,
    ttTypeSpec              = 0x1bu << 24,
    ttImplMap               = 0x1cu << 24,
    ttFieldRVA              = 0x1du << 24,
    ttEncLog                = 0x1eu << 24,
    ttEncMap                = 0x1fu << 24,
    ttAssembly              = 0x20u << 24,
    ttAssemblyProcessor     = 0x21u << 24,
    ttAssemblyOS            = 0x22u << 24,
    ttAssemblyRef           = 0x23u << 24,
    ttAssemblyRefProcessor  = 0x24u << 24,
    ttAssemblyRefOS         = 0x25u << 24,
    ttFile                  = 0x26u << 24,
    ttExportedType          = 0x27u << 24,
    ttManifestResource      = 0x28u << 24,
    ttNestedClass           = 0x29u << 24,
    ttGenericParam          = 0x2au << 24,
    ttMethodSpec            = 0x2bu << 24,
    ttGenericParamConstraint = 0x2cu << 24,
    ttUserString            = 0x70u << 24,
    ttInvalid               = 0xffu << 24,
    ttMask                  = 0xffu << 24,
};
inline uint32_t token_type(uint32_t tok) { return tok & 0xff000000u; }
inline uint32_t token_rid(uint32_t tok) { return tok & 0x00ffffffu; }
inline uint32_t make_token(uint32_t type, uint32_t rid) {
    return (type & 0xff000000u) | (rid & 0x00ffffffu);
}
struct CodedIndex {
    enum Kind {
        ResolutionScope, TypeDefOrRef, HasConstant, HasCustomAttribute,
        HasFieldMarshal, HasDeclSecurity, MemberRefParent, HasSemantics,
        MethodDefOrRef, MemberForwarded, Implementation, CustomAttributeType,
        TypeOrMethodDef, KindCount
    };
    static uint32_t tag_bits(Kind k);
    static const TokenType *tables(Kind k);
    static size_t table_count(Kind k);
    static uint32_t decode(Kind k, uint32_t coded, uint32_t *tag = nullptr);
    static uint32_t encode(Kind k, uint32_t token);
};
enum class ColumnKind : uint8_t { U8, U16, U32, U64, String, Guid, Blob, Table, Coded };
struct Column {
    ColumnKind kind;
    uint32_t table;
    uint32_t coded;
};
struct TableSchema {
    const char *name;
    std::vector<Column> columns;
};
const TableSchema &table_schema(uint32_t table);
inline constexpr size_t kTableCount = 45;
struct MetadataRow {
    std::vector<uint64_t> values;
};
struct MetadataStream {
    std::string name;
    uint32_t offset = 0, size = 0;
    std::vector<uint8_t> data;
};
struct HeapSizes {
    bool strings4 = false, guid4 = false, blob4 = false, extra4 = false;
};
struct FrameworkVersion {
    uint32_t major = 0, minor = 0, patch = 0;
};
struct FrameworkInfo {
    enum Type { Unknown, Framework, Core, Standard } type = Unknown;
    FrameworkVersion version;
};
bool parse_framework_version(const std::string &s, FrameworkVersion &out);
class Metadata {
public:
    bool parse(const uint8_t *data, size_t size);
    const std::string &version() const { return version_; }
    const std::vector<MetadataStream> &streams() const { return streams_; }
    const MetadataStream *stream(const std::string &name) const;
    uint32_t row_count(uint32_t table) const;
    bool row(uint32_t table, uint32_t rid, MetadataRow &out) const;
    HeapSizes heap_sizes() const { return heaps_; }
    std::string string(uint32_t offset) const;
    std::string user_string(uint32_t offset) const;
    ILData blob(uint32_t offset) const;
    ILData guid(uint32_t offset) const;
    uint32_t resolve_coded(CodedIndex::Kind kind, uint32_t coded) const;
    FrameworkInfo framework() const { return framework_; }
    uint32_t corelib_token() const;
    std::string assembly_ref_name(uint32_t rid) const;
private:
    void detect_framework();
    std::vector<uint8_t> root_;
    std::string version_;
    std::vector<MetadataStream> streams_;
    HeapSizes heaps_;
    std::array<uint32_t, kTableCount> counts_{};
    std::vector<std::vector<MetadataRow>> rows_;
    std::vector<uint8_t> strings_, user_strings_, blobs_, guids_;
    FrameworkInfo framework_;
};
struct ExceptionClause {
    uint32_t flags = 0;
    uint32_t try_offset = 0, try_length = 0;
    uint32_t handler_offset = 0, handler_length = 0;
    uint32_t filter_offset = 0, class_token = 0;
};
struct MethodBody {
    bool fat = false;
    uint16_t flags = 0;
    uint16_t max_stack = 0;
    uint32_t code_size = 0, local_sig = 0;
    std::vector<uint8_t> code;
    std::vector<ExceptionClause> clauses;
};
bool parse_method_body(const uint8_t *image, size_t image_size,
                       const PeLayout &pe, uint32_t rva, MethodBody &out);
struct CilInsn {
    uint32_t offset = 0;
    uint16_t opcode = 0;
    uint64_t operand = 0;
    int64_t branch_target = 0;
    bool has_operand = false;
};
bool decode_cil(const std::vector<uint8_t> &code, std::vector<CilInsn> &out);
const CilOpInfo *cil_opcode(uint16_t op);
std::vector<uint8_t> emit_cil(uint16_t op, uint64_t operand);
enum class RuntimeFramework { Framework = 1, Core = 2, Standard = 3 };
const RuntimeBlobDesc *select_runtime(const FrameworkInfo &fw, bool x64);
std::vector<uint8_t> decrypt_runtime(const RuntimeBlobDesc &blob);
uint32_t resource_key(const RuntimeBlobDesc &blob);
}
#endif
