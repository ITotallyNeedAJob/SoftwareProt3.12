#ifndef VMP_IL_COMPILER_HPP
#define VMP_IL_COMPILER_HPP
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
enum ILCommandType {
	icUnknown, icByte, icWord, icDword, icQword, icComment, icData, icCase,
	icNop, icBreak, icLdarg_0, icLdarg_1, icLdarg_2, icLdarg_3, icLdloc_0, icLdloc_1, icLdloc_2, icLdloc_3, icStloc_0, icStloc_1,
	icStloc_2, icStloc_3, icLdarg_s, icLdarga_s, icStarg_s, icLdloc_s, icLdloca_s, icStloc_s, icLdnull, icLdc_i4_m1, icLdc_i4_0,
	icLdc_i4_1, icLdc_i4_2, icLdc_i4_3, icLdc_i4_4, icLdc_i4_5, icLdc_i4_6, icLdc_i4_7, icLdc_i4_8, icLdc_i4_s, icLdc_i4, icLdc_i8,
	icLdc_r4, icLdc_r8, icDup, icPop, icJmp, icCall, icCalli, icRet, icBr_s, icBrfalse_s, icBrtrue_s, icBeq_s, icBge_s, icBgt_s, icBle_s,
	icBlt_s, icBne_un_s, icBge_un_s, icBgt_un_s, icBle_un_s, icBlt_un_s, icBr, icBrfalse, icBrtrue, icBeq, icBge, icBgt, icBle, icBlt,
	icBne_un, icBge_un, icBgt_un, icBle_un, icBlt_un, icSwitch, icLdind_i1, icLdind_u1, icLdind_i2, icLdind_u2, icLdind_i4, icLdind_u4,
	icLdind_i8, icLdind_i, icLdind_r4, icLdind_r8, icLdind_ref, icStind_ref, icStind_i1, icStind_i2, icStind_i4, icStind_i8, icStind_r4,
	icStind_r8, icAdd, icSub, icMul, icDiv, icDiv_un, icRem, icRem_un, icAnd, icOr, icXor, icShl, icShr, icShr_un, icNeg, icNot, icConv_i1, icConv_i2,
	icConv_i4, icConv_i8, icConv_r4, icConv_r8, icConv_u4, icConv_u8, icCallvirt, icCpobj, icLdobj, icLdstr, icNewobj, icCastclass,
	icIsinst, icConv_r_un, icUnbox, icThrow, icLdfld, icLdflda, icStfld, icLdsfld, icLdsflda, icStsfld, icStobj, icConv_ovf_i1_un,
	icConv_ovf_i2_un, icConv_ovf_i4_un, icConv_ovf_i8_un, icConv_ovf_u1_un, icConv_ovf_u2_un, icConv_ovf_u4_un, icConv_ovf_u8_un,
	icConv_ovf_i_un, icConv_ovf_u_un, icBox, icNewarr, icLdlen, icLdelema, icLdelem_i1, icLdelem_u1, icLdelem_i2, icLdelem_u2,
	icLdelem_i4, icLdelem_u4, icLdelem_i8, icLdelem_i, icLdelem_r4, icLdelem_r8, icLdelem_ref, icStelem_i, icStelem_i1, icStelem_i2,
	icStelem_i4, icStelem_i8, icStelem_r4, icStelem_r8, icStelem_ref, icLdelem, icStelem, icUnbox_any, icConv_ovf_i1, icConv_ovf_u1,
	icConv_ovf_i2, icConv_ovf_u2, icConv_ovf_i4, icConv_ovf_u4, icConv_ovf_i8, icConv_ovf_u8, icRefanyval, icCkfinite, icMkrefany,
	icLdtoken, icConv_u2, icConv_u1, icConv_i, icConv_ovf_i, icConv_ovf_u, icAdd_ovf, icAdd_ovf_un, icMul_ovf, icMul_ovf_un, icSub_ovf,
	icSub_ovf_un, icEndfinally, icLeave, icLeave_s, icStind_i, icConv_u, icArglist, icCeq, icCgt, icCgt_un, icClt, icClt_un, icLdftn, icLdvirtftn,
	icLdarg, icLdarga, icStarg, icLdloc, icLdloca, icStloc, icLocalloc, icEndfilter, icUnaligned, icVolatile, icTail, icInitobj, icConstrained,
	icCpblk, icInitblk, icNo, icRethrow, icSizeof, icRefanytype, icReadonly,
	icConv, icConv_ovf, icConv_ovf_un, icLdmem_i4, icInitarg, icInitcatchblock, icEntertry, icCallvm, icCallvmvirt,
	icCmp, icCmp_un,
	icCNT
};
enum ILFlowControl : uint8_t
{
	Branch,
	Break,
	Call,
	Cond_Branch,
	Meta,
	Next,
	Phi,
	Return,
	Throw
};
enum ILOpCodeType : uint8_t
{
	Experimental,
	Macro,
	Reserved,
	Objmodel,
	Prefix,
	Primitive
};
enum ILOperandType : uint8_t
{
	InlineBrTarget,
	InlineField,
	InlineI,
	InlineI8,
	InlineMethod,
	InlineNone,
	InlinePhi,
	InlineR,
	Inline8,
	InlineSig,
	InlineString,
	InlineSwitch,
	InlineTok,
	InlineType,
	InlineVar,
	ShortInlineBrTarget,
	ShortInlineI,
	ShortInlineR,
	ShortInlineVar,
};
enum ILStackBehaviour : uint8_t
{
	Pop0,
	Pop1,
	Pop1_pop1,
	Popi,
	Popi_pop1,
	Popi_popi,
	Popi_popi8,
	Popi_popi_popi,
	Popi_popr4,
	Popi_popr8,
	Popref,
	Popref_pop1,
	Popref_popi,
	Popref_popi_popi,
	Popref_popi_popi8,
	Popref_popi_popr4,
	Popref_popi_popr8,
	Popref_popi_popref,
	Push0,
	Push1,
	Push1_push1,
	Pushi,
	Pushi8,
	Pushr4,
	Pushr8,
	Pushref,
	Varpop,
	Varpush,
	Popref_popi_pop1
};
struct ILOpCode {
	const char *name;
	ILStackBehaviour pop;
	ILStackBehaviour push;
	ILOperandType operand_type;
	ILOpCodeType opcode_type;
	ILFlowControl flow_type;
	bool is_ret;
	int stack_change;
};
extern const ILOpCode ILOpCodes[icCNT];
namespace vmpil {
class ILVirtualMachine;
class ILOpcodeList;
enum OperandSize { osByte = 0, osWord = 1, osDWord = 2, osQWord = 3, osDefault = 4 };
enum : uint32_t {
    voLinkCommand   = 0x01,
    voNoCryptValue  = 0x02,
    voSectionCommand= 0x04,
    rtCloseSection  = 0x08,
    rtLinkedFrom    = 0x10,
    rtLinkedToInt   = 0x20,
    rtLinkedToExt   = 0x40,
    rtLinkedNext    = 0x80,
    rtLinkedFromOtherType = 0x100,
    cpMemoryProtection    = 0x1000,
    coLockToKey           = 0x2000
};
enum CryptCommand { ccDec, ccInc, ccSub, ccAdd, ccXor };
struct ValueCommand {
    uint64_t value;
    CryptCommand type_decrypt;
    CryptCommand type_encrypt;
    CryptCommand type(bool dec) const { return dec ? type_decrypt : type_encrypt; }
};
class Data {
public:
    void PushByte(uint8_t b) { b_.push_back(b); }
    void PushWord(uint16_t w) { PushByte(uint8_t(w)); PushByte(uint8_t(w >> 8)); }
    void PushDWord(uint32_t d) { for (int i = 0; i < 4; ++i) PushByte(uint8_t(d >> (8 * i))); }
    void PushQWord(uint64_t q) { for (int i = 0; i < 8; ++i) PushByte(uint8_t(q >> (8 * i))); }
    void InsertByte(size_t pos, uint8_t b) { b_.insert(b_.begin() + pos, b); }
    size_t size() const { return b_.size(); }
    const uint8_t *data() const { return b_.data(); }
    uint8_t operator[](size_t i) const { return b_[i]; }
    void clear() { b_.clear(); }
private:
    std::vector<uint8_t> b_;
};
struct CompileContext {
    uint32_t flags = 0;
    uint64_t imageBase = 0;
    uint32_t productCode = 0;
    uint32_t sessionKeyIndex = 0;
    uint64_t atRandom = 0, atCalcCRC = 0, atDecryptBuffer = 0, atLoaderData = 0;
    uint64_t crcTableAddress = 0;
    uint32_t crcTableCount = 0;
    uint32_t crcInfoPodSize = 0x20, crcInfoSizeOff = 0, crcInfoHashOff = 4;
    mutable uint32_t rngState = 0x12345678u;
    ILVirtualMachine *vm = nullptr;
};
uint32_t rand32(const CompileContext &ctx);
struct IObject { virtual ~IObject() = default; };
class ILCommand;
class ILVirtualMachine;
class ILVMCommand {
public:
    ILVMCommand(ILCommand *owner, ILCommandType type, uint64_t value,
                uint64_t token = 0)
        : owner_(owner), command_type_(type), value_(value), token_(token),
          address_(0), crypt_command_(icUnknown), crypt_size_(osDWord),
          crypt_key_(0), link_command_(nullptr) {}
    ILCommandType command_type() const { return command_type_; }
    uint64_t value() const { return value_; }
    void set_value(uint64_t v) { value_ = v; }
    uint64_t token() const { return token_; }
    void set_token(uint64_t t) { token_ = t; }
    uint64_t address() const { return address_; }
    void set_address(uint64_t a) { address_ = a; }
    ILCommandType crypt_command() const { return crypt_command_; }
    OperandSize crypt_size() const { return crypt_size_; }
    uint64_t crypt_key() const { return crypt_key_; }
    void set_crypt_command(ILCommandType c, OperandSize s, uint64_t k)
        { crypt_command_ = c; crypt_size_ = s; crypt_key_ = k; }
    ILVMCommand *link_command() const { return link_command_; }
    void set_link_command(ILVMCommand *c) { link_command_ = c; }
    bool is_data() const {
        return command_type_ == icByte || command_type_ == icWord || command_type_ == icDword;
    }
    void set_dump(const Data &d) { dump_ = d; }
    size_t dump_size() const { return dump_.size(); }
    const Data &dump() const { return dump_; }
    void Compile();
    void WriteToFile(std::vector<uint8_t> &out) const;
    ILCommand *owner() const { return owner_; }
    void set_vm(ILVirtualMachine *vm) { vm_ = vm; }
    ILVirtualMachine *vm() const { return vm_; }
private:
    ILCommand *owner_;
    ILVirtualMachine *vm_ = nullptr;
    ILCommandType command_type_;
    uint64_t value_, token_, address_;
    ILCommandType crypt_command_;
    OperandSize crypt_size_;
    uint64_t crypt_key_;
    ILVMCommand *link_command_;
    Data dump_;
};
class ILCommand {
public:
    ILCommand() : type_(icUnknown), operand_value_(0), token_(0), size_(osDWord),
                  param_(0), section_options_(0), compilation_options_(0),
                  is_link_(false), link_target_(nullptr) {}
    ILCommand(ILCommandType t, uint64_t operand = 0, uint64_t token = 0)
        : type_(t), operand_value_(operand), token_(token), size_(osDWord),
          param_(0), section_options_(0), compilation_options_(0),
          is_link_(false), link_target_(nullptr) {}
    void Init(ILCommandType t, uint64_t operand = 0, uint64_t token = 0)
        { type_ = t; operand_value_ = operand; token_ = token; }
    void clear() { type_ = icUnknown; operand_value_ = 0; token_ = 0;
                   vm_commands_.clear(); vm_links_.clear(); section_options_ = 0; }
    ILCommandType type() const { return type_; }
    uint64_t operand_value() const { return operand_value_; }
    void set_operand_value(uint64_t v) { operand_value_ = v; }
    uint64_t token() const { return token_; }
    void set_token(uint64_t t) { token_ = t; }
    uint32_t param() const { return param_; }
    void set_param(uint32_t p) { param_ = p; }
    uint32_t section_options() const { return section_options_; }
    void include_section_option(uint32_t o) { section_options_ |= o; }
    void exclude_section_option(uint32_t o) { section_options_ &= ~o; }
    uint32_t compilation_options() const { return compilation_options_; }
    void set_compilation_options(uint32_t o) { compilation_options_ = o; }
    void set_link(bool is_link, ILCommand *to = nullptr)
        { is_link_ = is_link; link_target_ = to; }
    void set_native_only(bool v = true) { native_only_ = v; }
    bool native_only() const { return native_only_; }
    bool linked() const { return is_link_; }
    ILCommand *link_target() const { return link_target_; }
    size_t vm_count() const { return vm_commands_.size(); }
    ILVMCommand *vm_item(size_t i) const { return vm_commands_[i]; }
    const std::vector<ILVMCommand *> &vm_commands() const { return vm_commands_; }
    const std::vector<ILVMCommand *> &vm_links() const { return vm_links_; }
    std::string text() const;
    void CompileToNative();
    ILVMCommand *AddVMCommand(const CompileContext &ctx, ILCommandType type,
                              uint64_t value, uint32_t options = 0,
                              uint64_t token = 0, ILCommand *to = nullptr);
    void AddCmpSection(const CompileContext &ctx, ILCommandType cmp);
    void AddJmpWithFlagSection(const CompileContext &ctx, bool is_true);
    void AddExtSection(const CompileContext &ctx);
    void AddCryptorSection(const CompileContext &ctx,
                           const std::vector<ValueCommand> &cryptor, bool is_decrypt);
    void CompileToVM(const CompileContext &ctx);
    void set_link_value(size_t index, uint64_t value);
    const Data &native_dump() const { return native_dump_; }
private:
    Data native_dump_;
    ILCommandType type_;
    uint64_t operand_value_, token_;
    OperandSize size_;
    uint32_t param_, section_options_, compilation_options_;
    bool is_link_, native_only_ = false;
    ILCommand *link_target_;
    std::vector<ILVMCommand *> vm_commands_;
    std::vector<ILVMCommand *> vm_links_;
    std::vector<std::pair<ILVMCommand *, ILCommand *>> internal_links_;
};
class ILOpcodeInfo : public IObject {
public:
    ILOpcodeInfo(ILOpcodeList *owner, ILCommandType type, uint64_t entry);
    ~ILOpcodeInfo();
    ILCommandType command_type() const { return command_type_; }
    uint64_t Key() const { return static_cast<uint64_t>(command_type_); }
    uint8_t opcode() const { return opcode_; }
    void set_opcode(uint8_t o) { opcode_ = o; }
    uint64_t entry() const { return entry_; }
private:
    ILOpcodeList *owner_;
    ILCommandType command_type_;
    uint64_t entry_;
    uint8_t opcode_;
};
class ILOpcodeList {
public:
    ILOpcodeList() = default;
    ~ILOpcodeList();
    ILOpcodeInfo *Add(ILCommandType type, uint64_t entry);
    ILOpcodeInfo *GetOpcodeInfo(ILCommandType type) const;
    size_t count() const { return items_.size(); }
    ILOpcodeInfo *item(size_t i) const { return items_[i]; }
    void SwapObjects(size_t a, size_t b) { std::swap(items_[a], items_[b]); }
private:
    std::vector<ILOpcodeInfo *> items_;
};
class ILVirtualMachine {
public:
    ILVirtualMachine(CompileContext &ctx, uint8_t id) : ctx_(ctx), id_(id) {}
    void Init(const std::vector<ILCommandType> &supported);
    ILOpcodeInfo *GetOpcode(ILCommandType type);
    void CompileCommand(ILVMCommand &cmd);
    size_t opcode_count() const { return opcode_list_.count(); }
    ILOpcodeInfo *opcode_item(size_t i) const { return opcode_list_.item(i); }
    CompileContext &ctx() { return ctx_; }
private:
    CompileContext &ctx_;
    uint8_t id_;
    ILOpcodeList opcode_list_;
    std::unordered_map<uint64_t, std::vector<ILOpcodeInfo *>> opcode_stack_;
    std::unordered_map<uint64_t, size_t> opcode_pos_;
};
class ILVirtualMachineProcessor {
public:
    ILVirtualMachineProcessor(ILVirtualMachine *vm) : vm_(vm) {}
    void InitCommands(const CompileContext &ctx,
                      const std::vector<ILCommandType> &supported);
    size_t count() const { return commands_.size(); }
    ILCommand *item(size_t i) const { return commands_[i]; }
private:
    ILVirtualMachine *vm_;
    std::vector<ILCommand *> commands_;
};
class ILFunction {
public:
    ILFunction(CompileContext &ctx, ILVirtualMachine *vm)
        : ctx_(ctx), vm_(vm), image_base_(ctx.imageBase) {}
    void AddCommand(ILCommand *c) { commands_.push_back(c); }
    ILCommand *AddCommand(ILCommandType t, uint64_t operand = 0, uint64_t token = 0) {
        ILCommand *c = new ILCommand(t, operand, token);
        commands_.push_back(c);
        return c;
    }
    size_t count() const { return commands_.size(); }
    ILCommand *item(size_t i) const { return commands_[i]; }
    void CompileToVM(const std::vector<uint64_t> &param_types,
                     uint64_t return_type,
                     const std::vector<uint64_t> &local_types);
    const std::vector<ILVMCommand *> &emitted_bytecode() const { return bytecode_; }
private:
    CompileContext &ctx_;
    ILVirtualMachine *vm_;
    uint64_t image_base_;
    std::vector<ILCommand *> commands_;
    std::vector<ILVMCommand *> bytecode_;
    std::map<uint32_t, uint32_t> variable_map_, param_map_;
};
}
#endif
