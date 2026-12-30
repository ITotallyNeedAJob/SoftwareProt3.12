#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace d04{
enum class Ty:std::uint8_t{Void,I32,Ptr};
enum class Op:std::uint8_t{LOAD,STORE,ADD,SUB,XOR,ROT,CMP,BRANCH,CALL,RET,UNRESOLVED};
enum class Kind:std::uint8_t{None,Reg,Slot,Stack,Imm,Mem,Label,Sym};
struct Operand{Kind kind=Kind::None;Ty type=Ty::Void;std::uint32_t a=0;std::uint32_t b=0;std::string name;};
struct Insn{Op op=Op::UNRESOLVED;Ty type=Ty::I32;Operand dst;Operand x;Operand y;std::uint32_t bc_rva=0;std::uint8_t source_opcode=0;std::uint32_t handler_rva=0;std::string mnemonic;std::string dialect;std::uint8_t aux=0;bool resolved=false;};
struct Module{std::string name;std::string source;std::vector<Insn> insns;};
struct SourceInsn{std::uint32_t bc_rva=0;std::uint8_t opcode=0;std::uint8_t operand_size=0;std::array<std::uint8_t,4> operand{};std::uint32_t handler_rva=0;};
struct SemEntry{std::string mnemonic;std::string handler_class;};
Module emit_module(const std::string& name,const std::string& source,const std::vector<SourceInsn>& src,const std::vector<SemEntry>& sem,const std::string& dialect,std::size_t* unresolved);
std::string print_c(const Module& m);
std::string print_ir(const Module& m);
const char* op_name(Op op);
const char* kind_name(Kind kind);
const char* type_name(Ty type);
}
