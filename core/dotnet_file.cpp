#include <string>
#include "dotnet_file.hpp"
#include "cil_table.hpp"
#include <algorithm>
#include <limits>
namespace vmpnet {
namespace {
constexpr uint32_t kMetaSignature = 0x424a5342u;
uint32_t rotl32(uint32_t x, unsigned n) {
    n &= 31u;
    return n == 0 ? x : ((x << n) | (x >> (32u - n)));
}
uint32_t rd32(const uint8_t *p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) |
           (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}
uint16_t rd16(const uint8_t *p) {
    return uint16_t(uint32_t(p[0]) | (uint32_t(p[1]) << 8));
}
void wr32(std::vector<uint8_t> &v, uint32_t x) {
    for (int i = 0; i < 4; ++i) v.push_back(uint8_t(x >> (8 * i)));
}
void wr16(std::vector<uint8_t> &v, uint16_t x) {
    v.push_back(uint8_t(x));
    v.push_back(uint8_t(x >> 8));
}
std::string trim_nuls(const std::string &s) {
    size_t n = s.size();
    while (n && s[n - 1] == '\0') --n;
    return s.substr(0, n);
}
std::string utf16_to_utf8(const std::vector<uint8_t> &b) {
    std::string out;
    for (size_t i = 0; i + 1 < b.size(); i += 2) {
        uint32_t cp = uint32_t(b[i]) | (uint32_t(b[i + 1]) << 8);
        if (cp >= 0xd800 && cp <= 0xdbff && i + 3 < b.size()) {
            uint32_t lo = uint32_t(b[i + 2]) | (uint32_t(b[i + 3]) << 8);
            if (lo >= 0xdc00 && lo <= 0xdfff) {
                cp = 0x10000u + ((cp - 0xd800u) << 10) + (lo - 0xdc00u);
                i += 2;
            }
        }
        if (cp < 0x80) {
            out.push_back(char(cp));
        } else if (cp < 0x800) {
            out.push_back(char(0xc0u | (cp >> 6)));
            out.push_back(char(0x80u | (cp & 0x3fu)));
        } else if (cp < 0x10000) {
            out.push_back(char(0xe0u | (cp >> 12)));
            out.push_back(char(0x80u | ((cp >> 6) & 0x3fu)));
            out.push_back(char(0x80u | (cp & 0x3fu)));
        } else {
            out.push_back(char(0xf0u | (cp >> 18)));
            out.push_back(char(0x80u | ((cp >> 12) & 0x3fu)));
            out.push_back(char(0x80u | ((cp >> 6) & 0x3fu)));
            out.push_back(char(0x80u | (cp & 0x3fu)));
        }
    }
    return out;
}
}
bool parse_pe(const uint8_t *data, size_t size, PeLayout &out) {
    if (!data || size < 0x40 || data[0] != 'M' || data[1] != 'Z') return false;
    const uint32_t e = rd32(data + 0x3c);
    if (size_t(e) + 24 > size || rd32(data + e) != 0x00004550u) return false;
    const size_t coff = size_t(e) + 4;
    if (coff + 20 > size) return false;
    out.pe_offset = e;
    out.machine = rd16(data + coff);
    const uint16_t nsec = rd16(data + coff + 2);
    const uint16_t optsz = rd16(data + coff + 16);
    const size_t opt = coff + 20;
    if (optsz < 96 || opt + optsz > size) return false;
    out.magic = rd16(data + opt);
    const size_t nrva = (out.magic == 0x20bu) ? opt + 108 : opt + 92;
    const size_t dirs = (out.magic == 0x20bu) ? opt + 112 : opt + 96;
    if (nrva + 4 > size) return false;
    uint32_t ndirs = rd32(data + nrva);
    if (ndirs > 16) ndirs = 16;
    if (dirs + size_t(ndirs) * 8 > size) return false;
    if (ndirs > 14) {
        out.clr_rva = rd32(data + dirs + 14 * 8);
        out.clr_size = rd32(data + dirs + 14 * 8 + 4);
    }
    const size_t sec = opt + optsz;
    out.sections.clear();
    for (uint16_t i = 0; i < nsec; ++i) {
        const size_t s = sec + size_t(i) * 40;
        if (s + 40 > size) return false;
        PeSection ps;
        std::memcpy(ps.name.data(), data + s, 8);
        ps.virtual_size = rd32(data + s + 8);
        ps.virtual_address = rd32(data + s + 12);
        ps.raw_size = rd32(data + s + 16);
        ps.raw_offset = rd32(data + s + 20);
        out.sections.push_back(ps);
    }
    return true;
}
bool rva_to_offset(const PeLayout &pe, uint32_t rva, size_t &off) {
    for (const PeSection &s : pe.sections) {
        const uint32_t span = std::max(s.virtual_size, s.raw_size);
        if (rva >= s.virtual_address && uint64_t(rva) < uint64_t(s.virtual_address) + span) {
            const uint64_t delta = uint64_t(rva) - s.virtual_address;
            if (delta >= s.raw_size) return false;
            off = size_t(s.raw_offset + delta);
            return true;
        }
    }
    if (rva < 0x1000) { off = rva; return true; }
    return false;
}
bool read_cor20(const uint8_t *data, size_t size, const PeLayout &pe,
                Cor20Header &out) {
    size_t off = 0;
    if (!rva_to_offset(pe, pe.clr_rva, off) || off + 0x48 > size) return false;
    out.cb = rd32(data + off);
    out.major = rd16(data + off + 4);
    out.minor = rd16(data + off + 6);
    out.md_rva = rd32(data + off + 8);
    out.md_size = rd32(data + off + 12);
    out.flags = rd32(data + off + 16);
    out.entry = rd32(data + off + 20);
    return out.cb == 0x48;
}
bool is_managed_pe(const uint8_t *data, size_t size) {
    PeLayout pe;
    Cor20Header cor;
    return parse_pe(data, size, pe) && pe.clr_rva != 0 &&
           read_cor20(data, size, pe, cor);
}
void Reader::need(size_t n) const {
    if (n > size_ || pos_ > size_ - n)
        throw std::out_of_range("dotnet: read past end of buffer");
}
Reader::Reader(const uint8_t *data, size_t size, size_t pos)
    : data_(data), size_(size), pos_(pos) {
    if (pos_ > size_) throw std::out_of_range("dotnet: invalid reader position");
}
uint8_t Reader::u8() {
    need(1);
    return data_[pos_++];
}
uint16_t Reader::u16() {
    need(2);
    uint16_t v = rd16(data_ + pos_);
    pos_ += 2;
    return v;
}
uint32_t Reader::u32() {
    need(4);
    uint32_t v = rd32(data_ + pos_);
    pos_ += 4;
    return v;
}
uint64_t Reader::u64() {
    return uint64_t(u32()) | (uint64_t(u32()) << 32);
}
void Reader::raw(void *dst, size_t n) {
    need(n);
    std::memcpy(dst, data_ + pos_, n);
    pos_ += n;
}
std::string Reader::cstring() {
    need(1);
    const size_t start = pos_;
    while (pos_ < size_ && data_[pos_] != 0) ++pos_;
    if (pos_ >= size_) throw std::out_of_range("dotnet: unterminated string");
    std::string s(reinterpret_cast<const char *>(data_ + start), pos_ - start);
    ++pos_;
    return s;
}
void Reader::seek(size_t pos) {
    if (pos > size_) throw std::out_of_range("dotnet: seek past end");
    pos_ = pos;
}
uint32_t ILData::read_encoded(uint32_t &pos) const {
    if (pos >= size()) throw std::out_of_range("dotnet: encoded int at end");
    const uint8_t b0 = (*this)[pos++];
    if ((b0 & 0x80u) == 0) return b0;
    if ((b0 & 0xc0u) == 0x80u) {
        if (size() - pos < 1) throw std::out_of_range("dotnet: short encoded int");
        const uint32_t v = (uint32_t(b0 & 0x3fu) << 8) | (*this)[pos++];
        return v;
    }
    if ((b0 & 0xe0u) == 0xc0u) {
        if (size() - pos < 3) throw std::out_of_range("dotnet: short encoded int");
        const uint8_t b1 = (*this)[pos++];
        const uint8_t b2 = (*this)[pos++];
        const uint8_t b3 = (*this)[pos++];
        const uint32_t v = (uint32_t(b0 & 0x1fu) << 24) |
                           (uint32_t(b1) << 16) | (uint32_t(b2) << 8) | uint32_t(b3);
        return v;
    }
    throw std::runtime_error("dotnet: invalid encoded int");
}
void ILData::write_encoded(uint32_t v) {
    if (v <= 0x7f) {
        push_back(uint8_t(v));
    } else if (v <= 0x3fff) {
        push_back(uint8_t(0x80u | (v >> 8)));
        push_back(uint8_t(v & 0xffu));
    } else if (v <= 0x1fffffffu) {
        push_back(uint8_t(0xc0u | (v >> 24)));
        push_back(uint8_t((v >> 16) & 0xffu));
        push_back(uint8_t((v >> 8) & 0xffu));
        push_back(uint8_t(v & 0xffu));
    } else {
        throw std::runtime_error("dotnet: encoded int overflow");
    }
}
uint8_t ILData::read_u8(uint32_t &pos) const {
    if (pos >= size()) throw std::out_of_range("dotnet: byte at end");
    return (*this)[pos++];
}
uint16_t ILData::read_u16(uint32_t &pos) const {
    if (size() - pos < 2) throw std::out_of_range("dotnet: short word");
    uint16_t v = uint16_t(uint32_t((*this)[pos]) | (uint32_t((*this)[pos + 1]) << 8));
    pos += 2;
    return v;
}
uint32_t ILData::read_u32(uint32_t &pos) const {
    if (size() - pos < 4) throw std::out_of_range("dotnet: short dword");
    uint32_t v = uint32_t((*this)[pos]) | (uint32_t((*this)[pos + 1]) << 8) |
                 (uint32_t((*this)[pos + 2]) << 16) | (uint32_t((*this)[pos + 3]) << 24);
    pos += 4;
    return v;
}
uint64_t ILData::read_u64(uint32_t &pos) const {
    return uint64_t(read_u32(pos)) | (uint64_t(read_u32(pos)) << 32);
}
std::string ILData::read_string(uint32_t &pos) const {
    std::string s;
    while (pos < size() && (*this)[pos] != 0) s.push_back(char((*this)[pos++]));
    if (pos >= size()) throw std::out_of_range("dotnet: unterminated heap string");
    ++pos;
    return s;
}
void ILData::write_u8(uint8_t v) { push_back(v); }
void ILData::write_u16(uint16_t v) { wr16(*this, v); }
void ILData::write_u32(uint32_t v) { wr32(*this, v); }
void ILData::write_u64(uint64_t v) { write_u32(uint32_t(v)); write_u32(uint32_t(v >> 32)); }
void ILData::write_string(const std::string &s) {
    insert(end(), s.begin(), s.end());
    push_back(0);
}
namespace {
const TokenType kResolutionScope[] = {ttModule, ttModuleRef, ttAssemblyRef, ttTypeRef};
const TokenType kTypeDefRef[] = {ttTypeDef, ttTypeRef, ttTypeSpec};
const TokenType kTypeOrMethodDef[] = {ttTypeDef, ttMethodDef};
const TokenType kHasSemantics[] = {ttEvent, ttProperty};
const TokenType kMethodDefRef[] = {ttMethodDef, ttMemberRef};
const TokenType kMemberForwarded[] = {ttField, ttMethodDef};
const TokenType kHasFieldMarshal[] = {ttField, ttParam};
const TokenType kImplementation[] = {ttFile, ttAssemblyRef, ttExportedType};
const TokenType kMemberRefParent[] = {ttTypeDef, ttTypeRef, ttModuleRef, ttMethodDef, ttTypeSpec};
const TokenType kHasConstant[] = {ttField, ttParam, ttProperty};
const TokenType kCustomAttribute[] = {ttInvalid, ttInvalid, ttMethodDef, ttMemberRef};
const TokenType kHasCustomAttribute[] = {
    ttMethodDef, ttField, ttTypeRef, ttTypeDef, ttParam, ttInterfaceImpl,
    ttMemberRef, ttModule, ttDeclSecurity, ttProperty, ttEvent,
    ttStandAloneSig, ttModuleRef, ttTypeSpec, ttAssembly, ttAssemblyRef,
    ttFile, ttExportedType, ttManifestResource, ttGenericParam,
    ttGenericParamConstraint, ttMethodSpec
};
const TokenType kHasDeclSecurity[] = {ttTypeDef, ttMethodDef, ttAssembly};
}
uint32_t CodedIndex::tag_bits(Kind k) {
    switch (k) {
    case ResolutionScope: return 2;
    case TypeDefOrRef: return 2;
    case HasConstant: return 2;
    case HasCustomAttribute: return 5;
    case HasFieldMarshal: return 1;
    case HasDeclSecurity: return 2;
    case MemberRefParent: return 3;
    case HasSemantics: return 1;
    case MethodDefOrRef: return 1;
    case MemberForwarded: return 1;
    case Implementation: return 2;
    case CustomAttributeType: return 3;
    case TypeOrMethodDef: return 1;
    default: return 0;
    }
}
const TokenType *CodedIndex::tables(Kind k) {
    switch (k) {
    case ResolutionScope: return kResolutionScope;
    case TypeDefOrRef: return kTypeDefRef;
    case TypeOrMethodDef: return kTypeOrMethodDef;
    case HasSemantics: return kHasSemantics;
    case MethodDefOrRef: return kMethodDefRef;
    case MemberForwarded: return kMemberForwarded;
    case HasFieldMarshal: return kHasFieldMarshal;
    case Implementation: return kImplementation;
    case MemberRefParent: return kMemberRefParent;
    case HasConstant: return kHasConstant;
    case CustomAttributeType: return kCustomAttribute;
    case HasCustomAttribute: return kHasCustomAttribute;
    case HasDeclSecurity: return kHasDeclSecurity;
    default: return nullptr;
    }
}
size_t CodedIndex::table_count(Kind k) {
    switch (k) {
    case ResolutionScope: return 4;
    case TypeDefOrRef: return 3;
    case TypeOrMethodDef: return 2;
    case HasSemantics: return 2;
    case MethodDefOrRef: return 2;
    case MemberForwarded: return 2;
    case HasFieldMarshal: return 2;
    case Implementation: return 3;
    case MemberRefParent: return 5;
    case HasConstant: return 3;
    case CustomAttributeType: return 4;
    case HasCustomAttribute: return 22;
    case HasDeclSecurity: return 3;
    default: return 0;
    }
}
uint32_t CodedIndex::decode(Kind k, uint32_t coded, uint32_t *tag) {
    const uint32_t bits = tag_bits(k);
    const uint32_t mask = bits ? ((1u << bits) - 1u) : 0u;
    const uint32_t t = coded & mask;
    const uint32_t rid = coded >> bits;
    if (tag) *tag = t;
    const TokenType *tab = tables(k);
    if (!tab || t >= table_count(k)) return 0;
    return make_token(tab[t], rid);
}
uint32_t CodedIndex::encode(Kind k, uint32_t token) {
    const uint32_t bits = tag_bits(k);
    const uint32_t mask = bits ? ((1u << bits) - 1u) : 0u;
    const TokenType *tab = tables(k);
    if (!tab) return 0;
    for (uint32_t i = 0; i < table_count(k); ++i) {
        if (uint32_t(tab[i]) == token_type(token))
            return (token_rid(token) << bits) | i;
    }
    (void)mask;
    return 0;
}
namespace {
Column U1() { return Column{ColumnKind::U8, 0, 0}; }
Column U2() { return Column{ColumnKind::U16, 0, 0}; }
Column U4() { return Column{ColumnKind::U32, 0, 0}; }
Column ST() { return Column{ColumnKind::String, 0, 0}; }
Column GD() { return Column{ColumnKind::Guid, 0, 0}; }
Column BL() { return Column{ColumnKind::Blob, 0, 0}; }
Column TB(uint32_t t) { return Column{ColumnKind::Table, t, 0}; }
Column CD(CodedIndex::Kind k) { return Column{ColumnKind::Coded, 0, uint32_t(k)}; }
}
const TableSchema &table_schema(uint32_t table) {
    static const TableSchema schemas[kTableCount] = {
        {"Module", {U2(), ST(), GD(), GD(), GD()}},
        {"TypeRef", {CD(CodedIndex::ResolutionScope), ST(), ST()}},
        {"TypeDef", {U4(), ST(), ST(), CD(CodedIndex::TypeDefOrRef), TB(4), TB(6)}},
        {"FieldPtr", {TB(4)}},
        {"Field", {U2(), ST(), BL()}},
        {"MethodPtr", {TB(6)}},
        {"MethodDef", {U4(), U2(), U2(), ST(), BL(), TB(8)}},
        {"ParamPtr", {TB(8)}},
        {"Param", {U2(), U2(), ST()}},
        {"InterfaceImpl", {TB(2), CD(CodedIndex::TypeDefOrRef)}},
        {"MemberRef", {CD(CodedIndex::MemberRefParent), ST(), BL()}},
        {"Constant", {U1(), U1(), CD(CodedIndex::HasConstant), BL()}},
        {"CustomAttribute", {CD(CodedIndex::HasCustomAttribute), CD(CodedIndex::CustomAttributeType), BL()}},
        {"FieldMarshal", {CD(CodedIndex::HasFieldMarshal), BL()}},
        {"DeclSecurity", {U2(), CD(CodedIndex::HasDeclSecurity), BL()}},
        {"ClassLayout", {U2(), U4(), TB(2)}},
        {"FieldLayout", {U4(), TB(4)}},
        {"StandAloneSig", {BL()}},
        {"EventMap", {TB(2), TB(20)}},
        {"EventPtr", {TB(20)}},
        {"Event", {U2(), ST(), CD(CodedIndex::TypeDefOrRef)}},
        {"PropertyMap", {TB(2), TB(23)}},
        {"PropertyPtr", {TB(23)}},
        {"Property", {U2(), ST(), BL()}},
        {"MethodSemantics", {U2(), TB(6), CD(CodedIndex::HasSemantics)}},
        {"MethodImpl", {TB(2), CD(CodedIndex::MethodDefOrRef), CD(CodedIndex::MethodDefOrRef)}},
        {"ModuleRef", {ST()}},
        {"TypeSpec", {BL()}},
        {"ImplMap", {U2(), CD(CodedIndex::MemberForwarded), ST(), TB(26)}},
        {"FieldRVA", {U4(), TB(4)}},
        {"EncLog", {U4(), U4()}},
        {"EncMap", {U4()}},
        {"Assembly", {U4(), U2(), U2(), U2(), U2(), U4(), BL(), ST(), ST()}},
        {"AssemblyProcessor", {U4()}},
        {"AssemblyOS", {U4(), U4(), U4()}},
        {"AssemblyRef", {U2(), U2(), U2(), U2(), U4(), BL(), ST(), ST(), BL()}},
        {"AssemblyRefProcessor", {U4(), TB(35)}},
        {"AssemblyRefOS", {U4(), U4(), U4(), TB(35)}},
        {"File", {U4(), ST(), BL()}},
        {"ExportedType", {U4(), U4(), ST(), ST(), CD(CodedIndex::Implementation)}},
        {"ManifestResource", {U4(), U4(), ST(), CD(CodedIndex::Implementation)}},
        {"NestedClass", {TB(2), TB(2)}},
        {"GenericParam", {U2(), U2(), CD(CodedIndex::TypeOrMethodDef), ST()}},
        {"MethodSpec", {CD(CodedIndex::MethodDefOrRef), BL()}},
        {"GenericParamConstraint", {TB(42), CD(CodedIndex::TypeDefOrRef)}},
    };
    if (table >= kTableCount) throw std::out_of_range("dotnet: bad table id");
    return schemas[table];
}
namespace {
size_t column_size(const Column &c, const HeapSizes &h,
                   const std::array<uint32_t, kTableCount> &counts) {
    switch (c.kind) {
    case ColumnKind::U8: return 1;
    case ColumnKind::U16: return 2;
    case ColumnKind::U32: return 4;
    case ColumnKind::U64: return 8;
    case ColumnKind::String: return h.strings4 ? 4 : 2;
    case ColumnKind::Guid: return h.guid4 ? 4 : 2;
    case ColumnKind::Blob: return h.blob4 ? 4 : 2;
    case ColumnKind::Table:
        return (c.table < kTableCount && counts[c.table] >= 0x10000u) ? 4 : 2;
    case ColumnKind::Coded: {
        const CodedIndex::Kind k = static_cast<CodedIndex::Kind>(c.coded);
        const uint32_t bits = CodedIndex::tag_bits(k);
        const TokenType *tabs = CodedIndex::tables(k);
        uint32_t max_rows = 0;
        for (size_t i = 0; i < CodedIndex::table_count(k) && tabs; ++i) {
            const uint32_t id = uint32_t(tabs[i]) >> 24;
            if (id < kTableCount) max_rows = std::max(max_rows, counts[id]);
        }
        return max_rows >= (1u << (16u - bits)) ? 4 : 2;
    }
    }
    return 2;
}
uint64_t read_sized(Reader &r, size_t n) {
    switch (n) {
    case 1: return r.u8();
    case 2: return r.u16();
    case 4: return r.u32();
    case 8: return r.u64();
    default: throw std::runtime_error("dotnet: bad column width");
    }
}
}
bool Metadata::parse(const uint8_t *data, size_t size) {
    if (!data || size < 20) return false;
    Reader r(data, size);
    if (r.u32() != kMetaSignature) return false;
    r.u16(); r.u16();
    r.u32();
    const uint32_t vlen = r.u32();
    if (vlen > 0x1000 || r.pos() + vlen > size) return false;
    std::string ver(reinterpret_cast<const char *>(data + r.pos()), vlen);
    r.seek(r.pos() + vlen);
    version_ = trim_nuls(ver);
    r.u16();
    const uint16_t nstreams = r.u16();
    if (nstreams > 32) return false;
    streams_.clear();
    for (uint16_t i = 0; i < nstreams; ++i) {
        const uint32_t so = r.u32();
        const uint32_t ss = r.u32();
        const std::string name = r.cstring();
        while (r.pos() % 4) r.u8();
        if (uint64_t(so) + ss > size) return false;
        MetadataStream s;
        s.name = name;
        s.offset = so;
        s.size = ss;
        s.data.assign(data + so, data + so + ss);
        streams_.push_back(s);
    }
    const MetadataStream *tables = nullptr;
    const MetadataStream *str = nullptr, *us = nullptr, *blob = nullptr, *guid = nullptr;
    for (const MetadataStream &s : streams_) {
        if (s.name == "#~" || s.name == "#-") tables = &s;
        else if (s.name == "#Strings") str = &s;
        else if (s.name == "#US") us = &s;
        else if (s.name == "#Blob") blob = &s;
        else if (s.name == "#GUID") guid = &s;
    }
    if (!tables || tables->data.size() < 24) return false;
    strings_ = str ? str->data : std::vector<uint8_t>();
    user_strings_ = us ? us->data : std::vector<uint8_t>();
    blobs_ = blob ? blob->data : std::vector<uint8_t>();
    guids_ = guid ? guid->data : std::vector<uint8_t>();
    Reader t(tables->data.data(), tables->data.size());
    t.u32();
    t.u8(); t.u8();
    const uint8_t hs = t.u8();
    heaps_.strings4 = (hs & 1) != 0;
    heaps_.guid4 = (hs & 2) != 0;
    heaps_.blob4 = (hs & 4) != 0;
    heaps_.extra4 = (hs & 0x40) != 0;
    t.u8();
    const uint64_t valid = t.u64();
    t.u64();
    counts_.fill(0);
    for (uint32_t i = 0; i < kTableCount; ++i)
        if (valid & (uint64_t(1) << i)) counts_[i] = t.u32();
    if (heaps_.extra4) t.u32();
    rows_.assign(kTableCount, {});
    for (uint32_t tab = 0; tab < kTableCount; ++tab) {
        const TableSchema &schema = table_schema(tab);
        for (uint32_t rid = 1; rid <= counts_[tab]; ++rid) {
            MetadataRow row;
            row.values.reserve(schema.columns.size());
            for (const Column &c : schema.columns) {
                const size_t n = column_size(c, heaps_, counts_);
                row.values.push_back(read_sized(t, n));
            }
            rows_[tab].push_back(row);
        }
    }
    detect_framework();
    return true;
}
const MetadataStream *Metadata::stream(const std::string &name) const {
    for (const MetadataStream &s : streams_)
        if (s.name == name) return &s;
    return nullptr;
}
uint32_t Metadata::row_count(uint32_t table) const {
    return table < kTableCount ? counts_[table] : 0;
}
bool Metadata::row(uint32_t table, uint32_t rid, MetadataRow &out) const {
    if (table >= kTableCount || rid == 0 || rid > rows_[table].size()) return false;
    out = rows_[table][rid - 1];
    return true;
}
std::string Metadata::string(uint32_t offset) const {
    if (offset >= strings_.size()) return std::string();
    const std::vector<uint8_t>::const_iterator it =
        std::find(strings_.begin() + offset, strings_.end(), uint8_t(0));
    return std::string(reinterpret_cast<const char *>(strings_.data() + offset),
                       size_t(it - (strings_.begin() + offset)));
}
std::string Metadata::user_string(uint32_t offset) const {
    if (offset >= user_strings_.size()) return std::string();
    ILData d(user_strings_.data() + offset, user_strings_.size() - offset);
    uint32_t pos = 0;
    const uint32_t len = d.read_encoded(pos);
    if (len == 0 || len > d.size() - pos) return std::string();
    const size_t payload = len >= 1 ? size_t(len - 1) : 0;
    if (payload > d.size() - pos) return std::string();
    return utf16_to_utf8(std::vector<uint8_t>(d.begin() + pos,
                                             d.begin() + pos + payload));
}
ILData Metadata::blob(uint32_t offset) const {
    if (offset >= blobs_.size()) return ILData();
    ILData d(blobs_.data() + offset, blobs_.size() - offset);
    uint32_t pos = 0;
    const uint32_t len = d.read_encoded(pos);
    if (len > d.size() - pos) return ILData();
    return ILData(d.data() + pos, len);
}
ILData Metadata::guid(uint32_t offset) const {
    if (offset == 0) return ILData();
    const size_t pos = (size_t(offset) - 1) * 16;
    if (pos + 16 > guids_.size()) return ILData();
    return ILData(guids_.data() + pos, 16);
}
uint32_t Metadata::resolve_coded(CodedIndex::Kind kind, uint32_t coded) const {
    return CodedIndex::decode(kind, coded, nullptr);
}
uint32_t Metadata::corelib_token() const {
    for (uint32_t rid = 1; rid <= counts_[0x23]; ++rid) {
        MetadataRow ar;
        if (!row(0x23, rid, ar)) continue;
        if (ar.values.size() < 7) continue;
        const std::string name = string(uint32_t(ar.values[6]));
        if (name == "mscorlib" || name == "System.Runtime" || name == "netstandard")
            return make_token(ttAssemblyRef, rid);
    }
    return 0;
}
std::string Metadata::assembly_ref_name(uint32_t rid) const {
    MetadataRow ar;
    if (!row(0x23, rid, ar) || ar.values.size() < 7) return std::string();
    return string(uint32_t(ar.values[6]));
}
bool parse_framework_version(const std::string &s, FrameworkVersion &out) {
    std::vector<uint32_t> nums;
    uint32_t cur = 0;
    bool have = false;
    for (char ch : s) {
        if (ch >= '0' && ch <= '9') {
            cur = cur * 10 + uint32_t(ch - '0');
            have = true;
        } else if (have) {
            nums.push_back(cur);
            cur = 0;
            have = false;
        }
        if (nums.size() == 3) break;
    }
    if (have) nums.push_back(cur);
    if (nums.empty()) return false;
    out.major = nums[0];
    out.minor = nums.size() > 1 ? nums[1] : 0;
    out.patch = nums.size() > 2 ? nums[2] : 0;
    return true;
}
void Metadata::detect_framework() {
    for (uint32_t rid = 1; rid <= counts_[0x0c]; ++rid) {
        MetadataRow ca;
        if (!row(0x0c, rid, ca) || ca.values.size() < 3) continue;
        const uint32_t ctor = resolve_coded(CodedIndex::CustomAttributeType,
                                            uint32_t(ca.values[1]));
        if (token_type(ctor) != ttMemberRef) continue;
        MetadataRow mr;
        if (!row(0x0a, token_rid(ctor), mr) || mr.values.empty()) continue;
        if (string(uint32_t(mr.values[1])) != ".ctor") continue;
        const uint32_t decl = resolve_coded(CodedIndex::MemberRefParent,
                                            uint32_t(mr.values[0]));
        if (token_type(decl) != ttTypeRef) continue;
        MetadataRow tr;
        if (!row(0x01, token_rid(decl), tr) || tr.values.size() < 3) continue;
        std::string full = string(uint32_t(tr.values[2]));
        if (!full.empty()) full += ".";
        full += string(uint32_t(tr.values[1]));
        if (full != "System.Runtime.Versioning.TargetFrameworkAttribute") continue;
        const ILData value = blob(uint32_t(ca.values[2]));
        uint32_t pos = 0;
        if (value.size() < 2 || value.read_u16(pos) != 0x0001) continue;
        const std::string arg = value.read_string(pos);
        std::string compact;
        for (char c : arg) if (c != ' ') compact.push_back(c);
        const size_t comma = compact.find(',');
        if (comma != std::string::npos) {
            const std::string name = compact.substr(0, comma);
            if (name == ".NETFramework") framework_.type = FrameworkInfo::Framework;
            else if (name == ".NETCoreApp") framework_.type = FrameworkInfo::Core;
            else if (name == ".NETStandard") framework_.type = FrameworkInfo::Standard;
        }
        if (framework_.type != FrameworkInfo::Unknown) {
            const size_t v = compact.find("Version=v");
            if (v != std::string::npos)
                parse_framework_version(compact.substr(v + 9), framework_.version);
        }
        break;
    }
    if (framework_.type == FrameworkInfo::Unknown) {
        const uint32_t tok = corelib_token();
        if (tok) {
            MetadataRow ar;
            if (row(0x23, token_rid(tok), ar) && !ar.values.empty()) {
                const std::string name = assembly_ref_name(token_rid(tok));
                if (name == "mscorlib") {
                    framework_.type = FrameworkInfo::Framework;
                    framework_.version.major = uint32_t(ar.values[0]);
                } else if (name == "System.Runtime") {
                    framework_.type = FrameworkInfo::Core;
                } else if (name == "netstandard") {
                    framework_.type = FrameworkInfo::Standard;
                }
            }
        }
    }
}
bool parse_method_body(const uint8_t *image, size_t image_size,
                       const PeLayout &pe, uint32_t rva, MethodBody &out) {
    size_t off = 0;
    if (!rva_to_offset(pe, rva, off) || off >= image_size) return false;
    const uint8_t first = image[off];
    size_t code_off = off + 1;
    if ((first & 3u) == 0x02) {
        out.fat = false;
        out.flags = 0x12;
        out.max_stack = 8;
        out.code_size = first >> 2;
        out.local_sig = 0;
    } else if ((first & 3u) == 0x03) {
        if (off + 4 > image_size) return false;
        const uint16_t word = rd16(image + off);
        const uint32_t hdr_dwords = (word >> 8) & 0x0fu;
        if (hdr_dwords < 3) return false;
        if (off + size_t(hdr_dwords) * 4 > image_size) return false;
        out.fat = true;
        out.flags = uint16_t(word >> 12);
        out.max_stack = rd16(image + off + 2);
        out.code_size = rd32(image + off + 4);
        out.local_sig = rd32(image + off + 8);
        code_off = off + size_t(hdr_dwords) * 4;
    } else {
        return false;
    }
    if (code_off > image_size || out.code_size > image_size - code_off) return false;
    out.code.assign(image + code_off, image + code_off + out.code_size);
    out.clauses.clear();
    if (!out.fat || (out.flags & 0x08) == 0) return true;
    size_t p = code_off + out.code_size;
    while ((p % 4) != 0 && p < image_size) ++p;
    for (;;) {
        if (p >= image_size) return false;
        const uint8_t kind_byte = image[p++];
        const uint32_t kind = kind_byte & 0x3fu;
        const bool fat_sect = (kind_byte & 0x40u) != 0;
        const bool more = (kind_byte & 0x80u) != 0;
        uint32_t sect_size = 0;
        if (fat_sect) {
            if (p + 3 > image_size) return false;
            sect_size = uint32_t(image[p]) | (uint32_t(image[p + 1]) << 8) |
                        (uint32_t(image[p + 2]) << 16);
            p += 4;
        } else {
            if (p >= image_size) return false;
            sect_size = image[p++];
        }
        if (sect_size < 4 || p > image_size || sect_size - 4 > image_size - p)
            return false;
        if (kind == 1) {
            const uint32_t clause_size = fat_sect ? 24 : 12;
            const uint32_t n = (sect_size - 4) / clause_size;
            for (uint32_t i = 0; i < n; ++i) {
                const size_t q = p + size_t(i) * clause_size;
                ExceptionClause e;
                if (fat_sect) {
                    e.flags = rd32(image + q);
                    e.try_offset = rd32(image + q + 4);
                    e.try_length = rd32(image + q + 8);
                    e.handler_offset = rd32(image + q + 12);
                    e.handler_length = rd32(image + q + 16);
                    e.class_token = rd32(image + q + 20);
                } else {
                    e.flags = rd16(image + q);
                    e.try_offset = rd16(image + q + 2);
                    e.try_length = image[q + 4];
                    e.handler_offset = rd16(image + q + 5);
                    e.handler_length = image[q + 7];
                    if (e.flags & 0x0001) e.filter_offset = rd32(image + q + 8);
                    else e.class_token = rd32(image + q + 8);
                }
                out.clauses.push_back(e);
            }
        }
        p += sect_size - 4;
        if (!more) break;
    }
    return true;
}
const CilOpInfo *cil_opcode(uint16_t op) {
    for (size_t i = 0; i < kCilOpCount; ++i)
        if (kCilOps[i].opcode == op) return &kCilOps[i];
    return nullptr;
}
bool decode_cil(const std::vector<uint8_t> &code, std::vector<CilInsn> &out) {
    out.clear();
    size_t p = 0;
    while (p < code.size()) {
        const uint32_t here = uint32_t(p);
        uint16_t op = code[p++];
        if (op == 0xfe) {
            if (p >= code.size()) return false;
            op = uint16_t(0xfe00u | code[p++]);
        }
        const CilOpInfo *info = cil_opcode(op);
        if (!info) return false;
        CilInsn ins;
        ins.offset = here;
        ins.opcode = op;
        if (info->operand_size) {
            if (info->operand_size > code.size() - p) return false;
            ins.has_operand = true;
            uint64_t v = 0;
            if (info->operand_kind == 1) {
                if (info->operand_size == 1)
                    v = uint64_t(int64_t(int8_t(code[p])));
                else
                    v = uint64_t(int64_t(int32_t(rd32(code.data() + p))));
            } else {
                for (uint8_t i = 0; i < info->operand_size; ++i)
                    v |= uint64_t(code[p + i]) << (8 * i);
            }
            ins.operand = v;
            const uint32_t next = uint32_t(p + info->operand_size);
            if (info->flow == 1 || info->flow == 4) {
                if (info->operand_size == 1 || info->operand_size == 4)
                    ins.branch_target = int64_t(next) + int64_t(v);
            }
            p += info->operand_size;
        }
        out.push_back(ins);
    }
    return true;
}
std::vector<uint8_t> emit_cil(uint16_t op, uint64_t operand) {
    std::vector<uint8_t> out;
    const CilOpInfo *info = cil_opcode(op);
    if (!info) return out;
    if (op >= 0xfe00) {
        out.push_back(0xfe);
        out.push_back(uint8_t(op & 0xffu));
    } else {
        out.push_back(uint8_t(op));
    }
    for (uint8_t i = 0; i < info->operand_size; ++i)
        out.push_back(uint8_t(operand >> (8 * i)));
    return out;
}
uint32_t resource_key(const RuntimeBlobDesc &blob) {
    if (!blob.file || blob.file_size < 4) return 0;
    return rd32(blob.file);
}
std::vector<uint8_t> decrypt_runtime(const RuntimeBlobDesc &blob) {
    if (!blob.file || blob.file_size < 4) return std::vector<uint8_t>();
    const uint32_t key = resource_key(blob);
    std::vector<uint8_t> out;
    out.reserve(blob.file_size - 4);
    for (size_t p = 0; p + 4 < blob.file_size; ++p) {
        const uint32_t mask = rotl32(key, uint32_t(p)) + uint32_t(p);
        out.push_back(uint8_t(blob.file[p + 4] ^ uint8_t(mask)));
    }
    return out;
}
const RuntimeBlobDesc *select_runtime(const FrameworkInfo &fw, bool x64) {
    int want = 0;
    switch (fw.type) {
    case FrameworkInfo::Framework: want = 1; break;
    case FrameworkInfo::Core:      want = 2; break;
    case FrameworkInfo::Standard:  want = 3; break;
    default: return nullptr;
    }
    for (size_t i = 0; i < runtime_blob_count; ++i) {
        const RuntimeBlobDesc &b = runtime_blobs[i];
        if (b.framework != want || b.x64 != x64) continue;
        if (want == 1) {
            const uint32_t expected = fw.version.major >= 4 ? 4u : 2u;
            if (b.major == expected) return &b;
        } else {
            return &b;
        }
    }
    return nullptr;
}
}
