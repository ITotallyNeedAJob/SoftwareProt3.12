#include <string>
#include "intel_engine.hpp"
#include <algorithm>
#include <cstring>
#include <sstream>
namespace intel {
const char* register_name(OperandSize size, unsigned reg) {
    if (reg >= 22u) return "?";
    static const char* b[] = {"al","cl","dl","bl","spl","bpl","sil","dil",
        "r8b","r9b","r10b","r11b","r12b","r13b","r14b","r15b","fl","tl","rl","il","kl","el"};
    static const char* w[] = {"ax","cx","dx","bx","sp","bp","si","di",
        "r8w","r9w","r10w","r11w","r12w","r13w","r14w","r15w","fx","tx","rx","ix","kx","ex"};
    static const char* d[] = {"eax","ecx","edx","ebx","esp","ebp","esi","edi",
        "r8d","r9d","r10d","r11d","r12d","r13d","r14d","r15d","efx","etx","erx","eix","ekx","eex"};
    static const char* q[] = {"rax","rcx","rdx","rbx","rsp","rbp","rsi","rdi",
        "r8","r9","r10","r11","r12","r13","r14","r15","rfx","rtx","rrx","rix","rkx","rex"};
    switch (size) {
    case osByte: return b[reg];
    case osWord: return w[reg];
    case osDWord: return d[reg];
    case osQWord: return q[reg];
    case osXMMWord: case osYMMWord: case osZMMWord: {
        static char buf[16];
        const char* p = size==osZMMWord ? "zmm" : (size==osYMMWord ? "ymm" : "xmm");
        std::snprintf(buf,sizeof(buf),"%s%u",p,reg); return buf;
    }
    case osOWords: {
        static char buf[16]; std::snprintf(buf,sizeof(buf),"mm%u",reg); return buf;
    }
    default: return "?";
    }
}
const char* command_name(IntelCommandType t) {
    static const char* names[] = {
    "db ??","push","pop","mov","add","xor","test","lea",
    "ud0","ret","nor","nand","crc","call","jmp","fstsw","fsqrt","fchs","fstcw","fldcw",
    "fild","fist","fistp","fld","fstp","fst","fadd","fsub","fsubr","fisub","fisubr","fdiv","fcomp","fmul",
    "repe","repne","rep","db","dw","dd","dq","movs","cmps","scas","movzx","movsx",
    "inc","dec","les","lds","lfs","lgs","lss","xadd","bswap","j",
    "and","sub","stos","lods","nop","xchg","pushf","popf","sahf","lahf","shl","shr","sal","sar",
    "rcl","rcr","rol","ror","shld","shrd","loope","loopne","loop","jcxz",
    "in","ins","out","outs","wait","cbw","cwde","cdqe","cwd","cdq","cqo",
    "clc","stc","cli","sti","cld","std","not","neg","div","imul","idiv","mul",
    "or","adc","cmp","sbb","pusha","popa","clflush","pause","bound","arpl","daa","das","aaa","aam",
    "aad","aas","enter","leave","int","into","iret","set","cmov",
    "addpd","addps","addsd","addss","andpd","andps","andnpd","andnps","cmppd","cmpps","cmpsd","cmpss",
    "comisd","comiss","cvtdq2ps","cvtpd2dq","cvtdq2pd","cvtpd2pi","cvtps2pi","cvtpd2ps","cvtps2pd",
    "cvtpi2pd","cvtpi2ps","cvtps2dq","cvtsd2si","cvtss2si","cvtsd2ss","cvtss2sd","cvttpd2pi",
    "cvttps2pi","cvttpd2dq","cvttps2dq","cvttsd2si","cvttss2si","divpd","divps","divsd","divss",
    "maxpd","maxps","maxsd","maxss","minpd","minps","minsd","minss","mulpd","mulps","mulsd","mulss",
    "orpd","orps","movd","movq","movntq","movapd","movaps","movdqa","movdqu","movdq2q","movq2dq",
    "movhlps","movhpd","movhps","movlhps","movlpd","movlps","movmskpd","movmskps","movnti","movntpd",
    "movntps","movsd","movss","movupd","movups","pmovmskb","psadbw","pshufw","pshufd","pshuflw","pshufhw",
    "psubb","psubw","psubd","psubq","psubsb","psubsw","psubusb","psubusw","paddb","paddw","paddd","paddq",
    "paddsb","paddsw","paddusb","paddusw","pavgb","pavgw","pinsrb","pinsrw","pinsrd","pinsrq","pextrw",
    "pmaxsb","pmaxsw","pmaxsd","pmaxub","pmaxuw","pmaxud","pminsb","pminsw","pminsd","pminub","pminuw",
    "pminud","pmulhuw","pmulhw","pmullw","pmuludq","pmulld","psllw","pslld","psllq","pslldq","psraw","psrad",
    "psrlw","psrld","psrlq","psrldq","punpcklbw","punpcklwd","punpckldq","punpcklqdq","punpckhqdq",
    "packusdw","pcmpgtb","pcmpgtw","pcmpgtd","pcmpeqb","pcmpeqw","pcmpeqd","emms","packsswb","packuswb",
    "punpckhbw","punpckhwd","punpckhdq","packssdw","pand","pandn","por","pxor","pmaddwd","rcpps","rcpss",
    "rsqrtss","movsxd","shufps","shufpd","sqrtpd","sqrtps","sqrtsd","sqrtss","subpd","subps","subsd","subss",
    "ucomisd","ucomiss","unpckhpd","unpckhps","unpcklpd","unpcklps","xorpd","xorps",
    "bt","bts","btr","btc","xlat","cpuid","rsm","bsf","bsr","cmpxchg","cmpxchg8b","hlt","cmc",
    "lgdt","sgdt","lidt","sidt","smsw","lmsw","invlpg","lar","lsl","clts","invd","wbinvd","ud2","wrmsr",
    "rdtsc","rdmsr","rdpmc","fcom","fdivr","fiadd","fimul","ficom","ficomp","fidiv","fidivr","faddp",
    "fmulp","fsubp","fsubrp","fdivp","fdivrp","fbld","fbstp","ffree","frstor","fsave","fucom","fucomp",
    "fldenv","fstenvm","fxch","fabs","fxam","fld1","fldl2t","fldl2e","fldpi","fldlg2","fldln2","fldz",
    "fyl2x","fptan","fpatan","fxtract","fprem1","fdecstp","fincstp","fprem","fyl2xp1","fsincos","frndint",
    "fscale","fsin","fcos","ftst","fstenv","f2xm1","fnop","finit","fclex","fcompp","sysenter","sysexit",
    "sldt","str","lldt","ltr","verr","verw","sfence","lfence","mfence","prefetchnta","prefetcht0",
    "prefetcht1","prefetcht2","prefetch","prefetchw","fxrstor","fxsave","ldmxcsr","stmxcsr",
    "fcmovb","fcmove","fcmovbe","fcmovu","fcmovnb","fcmovne","fcmovnbe","fcmovnu","fucomi","fcomi",
    "fucomip","fcomip","fucompp","vmcall","vmlaunch","vmresume","vmxoff","monitor","mwait","xgetbv",
    "xsetbv","vmrun","vmmcall","vmload","vmsave","stgi","clgi","skinit","invlpga","swapgs","rdtscp",
    "syscall","sysret","femms","getsec","pshufb","phaddw","phaddd","phaddsw","pmaddubsw","phsubw","phsubd",
    "phsubsw","psignb","psignw","psignd","pmulhrsw","pabsb","pabsw","pabsd","movbe","palignr","rsqrtps",
    "vmread","vmwrite","svldt","rsldt","svts","rsts","xsave","xrstor","vmptrld","vmptrst","maskmovq",
    "fnstenv","fnstcw","fstp1","fneni","fndisi","fnclex","fninit","fsetpm","fisttp","fnsave","fnstsw",
    "fxch4","fcomp5","ffreep","fxch7","fstp8","fstp9","haddpd","hsubpd","addsubpd","addsubps","movntdq",
    "fcom2","fcomp3","haddps","hsubps","movddup","movsldup","cvtsi2sd","cvtsi2ss","movntsd","movntss",
    "lddqu","movshdup","popcnt","tzcnt","lzcnt","pblendvb","pblendps","pblendpd","pblendw","ptest",
    "pmovsxbw","pmovsxbd","pmovsxbq","pmovsxwd","pmovsxwq","pmovsxdq","pmuldq","pcmpeqq","movntdqa",
    "xsaveopt","maskmovdqu","ud1","pcmpgtq","aesdec","aesdeclast","aesenc","aesenclast","aesimc",
    "aeskeygenassist","rdrand","rdseed","pmovzxbw","pmovzxbd","pmovzxbq","pmovzxwd","pmovzxwq","pmovzxdq",
    "fnmadd132sd","fnmadd213sd","fnmadd231sd","fnmadd132ss","fnmadd213ss","fnmadd231ss",
    "uleb","sleb","dc","broadcastss","broadcastsd","broadcastf128","perm2f128","permilpd","permilps",
    "roundpd","roundps","crc32","pextrb","pextrd","pextrq","zeroupper","zeroall","blendpd","blendps",
    "blendvpd","blendvps","dpps","extractf128","insertf128","maskmovpd","maskmovps","testps","testpd",
    "pcmpistri"
    };
    if (static_cast<unsigned>(t) < sizeof(names)/sizeof(names[0])) return names[t];
    switch (t) {
    case cmMax: return "<3.12>";
    default: return "?";
    }
}
const char* error_name(DecodeError e) {
    switch (e) {
    case DecodeError::Ok: return "ok";
    case DecodeError::Truncated: return "truncated";
    case DecodeError::Invalid: return "invalid";
    case DecodeError::BadArg: return "badarg";
    case DecodeError::TooLong: return "toolong";
    }
    return "?";
}
IntelOperand::IntelOperand(std::uint32_t type_, OperandSize size_, std::uint8_t reg_,
                           std::uint64_t value_)
    : value(value_), type(static_cast<std::uint16_t>(type_)), size(size_),
      registr(reg_), value_size(size_), show_size(false), is_large_value(false) {
    if (size_==osDefault()) { size=osDWord; value_size=osDWord; }
}
std::uint64_t IntelOperand::encode() const {
    std::uint64_t res = static_cast<std::uint64_t>(type) << 48;
    if (type & (otRegistr|otSegmentRegistr|otControlRegistr|otDebugRegistr|
                otFPURegistr|otHiPartRegistr|otMMXRegistr|otXMMRegistr))
        res |= static_cast<std::uint64_t>(registr) << 44;
    if (type & otBaseRegistr) res |= static_cast<std::uint64_t>(base_registr) << 40;
    if (type & otValue) res |= static_cast<std::uint32_t>(value);
    return res;
}
void IntelOperand::decode(std::uint64_t v) {
    type = static_cast<std::uint16_t>((v >> 48) & 0xffff);
    if (type & (otRegistr|otSegmentRegistr|otControlRegistr|otDebugRegistr|
                otFPURegistr|otHiPartRegistr|otMMXRegistr|otXMMRegistr))
        registr = static_cast<std::uint8_t>((v >> 44) & 0xf);
    if (type & otBaseRegistr) base_registr = static_cast<std::uint8_t>((v >> 40) & 0xf);
    if (type & otValue) value = static_cast<std::uint32_t>(v);
}
bool IntelOperand::operator==(const IntelOperand& o) const {
    if (type != o.type) return false;
    if (type & (otRegistr|otSegmentRegistr|otControlRegistr|otDebugRegistr|
                otFPURegistr|otHiPartRegistr|otMMXRegistr|otXMMRegistr))
        if (registr != o.registr) return false;
    if ((type & (otMemory|otRegistr)) == (otMemory|otRegistr))
        if (scale_registr != o.scale_registr) return false;
    if (type & otBaseRegistr) if (base_registr != o.base_registr) return false;
    if (type & otValue) if (value != o.value) return false;
    return true;
}
namespace {
struct Reader {
    const std::uint8_t* p;
    std::size_t len, pos;
    DecodedInsn& out;
    DecodeError err = DecodeError::Ok;
    Reader(const std::uint8_t* c, std::size_t n, DecodedInsn& o)
        : p(c), len(n), pos(0), out(o) {}
    int byte() {
        if (err != DecodeError::Ok) return -1;
        if (pos >= len) { err = DecodeError::Truncated; return -1; }
        std::uint8_t b = p[pos++];
        out.raw.push_back(b);
        return b;
    }
    std::uint64_t uint_n(unsigned n) {
        std::uint64_t v = 0;
        for (unsigned i=0;i<n;i++) {
            int b = byte();
            if (b < 0) return 0;
            v |= static_cast<std::uint64_t>(static_cast<std::uint8_t>(b)) << (8u*i);
        }
        return v;
    }
};
inline std::int64_t sext(std::uint64_t v, unsigned n) {
    if (n==0 || n>=8) return static_cast<std::int64_t>(v);
    const std::uint64_t m = std::uint64_t(1) << (n*8u-1u);
    return static_cast<std::int64_t>((v ^ m) - m);
}
unsigned addr_bits(const DecodedInsn& in) {
    return in.address_size == osWord ? 16u :
           (in.address_size == osDWord ? 32u : 64u);
}
OperandSize size_from_code(std::uint32_t sc, const DecodedInsn& in) {
    switch (sc) {
    case 0x01: return osByte;
    case 0x02: return osWord;
    case 0x04: return osDWord;
    case 0x08: return osQWord;
    case 0x07: return osTByte;
    case 0x06: return osDWord;
    case 0x09: return osWord;
    case 0x0e: case 0x13: case 0x15: return osOWords;
    case 0x0f: return osQWord;
    case 0x03: case 0x05:
        return (in.rex & rexW) ? osQWord :
               ((in.prefixes & 0x02u) ? osWord : osDWord);
    case 0xfc: return in.vex_l ? osYMMWord : osXMMWord;
    case 0xfd: case 0xfe: return in.address_size;
    case 0xff: default: return in.size;
    }
}
unsigned imm_size_for(OperandSize vs) {
    switch (vs) {
    case osByte: return 1;
    case osWord: return 2;
    case osDWord: return 4;
    case osQWord: return 8;
    case osTByte: return 10;
    case osFWord: return 6;
    default: return 4;
    }
}
bool ensure_modrm(Reader& r, DecodedInsn& in, bool reg_only, bool mem_only) {
    if (!in.has_modrm) {
        int b = r.byte();
        if (b < 0) return false;
        in.has_modrm = 1;
        in.modrm = static_cast<std::uint8_t>(b);
        in.mod  = static_cast<std::uint8_t>((b >> 6) & 3);
        in.reg3 = static_cast<std::uint8_t>((b >> 3) & 7);
        in.rm   = static_cast<std::uint8_t>(b & 7);
        const unsigned bits = addr_bits(in);
        if (in.mod == 3) {
            in.base_reg = static_cast<std::uint8_t>(in.rm | ((in.rex & rexB) ? 8 : 0));
            in.disp_size = 0;
        } else if (bits == 16) {
            static const std::uint8_t base16[8] = {0,0,1,1,3,4,1,0};
            static const std::uint8_t base16b[8] = {regEBX,regEBX,regEBP,regEBP,
                                                     regESI,regEDI,regEBP,regEBX};
            (void)base16;
            in.base_reg = base16b[in.rm];
            in.sib_index = 0xff; in.sib_scale = 1;
            if (in.mod==0 && in.rm==6) { in.base_reg=0xff; in.disp_size=2; }
            else in.disp_size = (in.mod==1)?1:((in.mod==2)?2:0);
        } else {
            if (in.rm == 4) {
                int sb = r.byte();
                if (sb < 0) return false;
                in.has_sib = 1; in.sib = static_cast<std::uint8_t>(sb);
                in.sib_scale = static_cast<std::uint8_t>(1u << ((sb >> 6) & 3));
                unsigned idx = ((sb >> 3) & 7);
                in.sib_index = static_cast<std::uint8_t>((idx==4 && !(in.rex & rexX)) ? 0xff
                                                        : (idx | ((in.rex & rexX) ? 8 : 0)));
                in.sib_base = static_cast<std::uint8_t>((sb & 7) | ((in.rex & rexB) ? 8 : 0));
                in.base_reg = in.sib_base;
                if (in.mod==0 && (sb & 7)==5 && !(in.rex & rexB)) {
                    in.base_reg = 0xff; in.disp_size = 4;
                } else in.disp_size = (in.mod==0)?0:((in.mod==1)?1:4);
            } else {
                in.base_reg = static_cast<std::uint8_t>(in.rm | ((in.rex & rexB) ? 8 : 0));
                in.sib_index = 0xff; in.sib_scale = 1;
                if (in.mod==0 && in.rm==5 && !(in.rex & rexB)) {
                    in.base_reg=0xff; in.rip_rel=1; in.disp_size=4;
                } else in.disp_size = (in.mod==0)?0:((in.mod==1)?1:4);
            }
        }
        if (in.disp_size) {
            std::uint64_t d = r.uint_n(in.disp_size);
            in.disp = sext(d, in.disp_size);
        }
    }
    if (reg_only && in.mod != 3) { r.err = DecodeError::Invalid; return false; }
    if (mem_only && in.mod == 3) { r.err = DecodeError::Invalid; return false; }
    return true;
}
bool add_operand(DecodedInsn& in, const IntelOperand& op) {
    if (in.op_count >= 3) return false;
    in.op[in.op_count++] = op;
    return true;
}
bool read_modrm_operand(Reader& r, DecodedInsn& in, std::uint32_t form,
                        OperandSize os, IntelOperand& op) {
    if (!ensure_modrm(r, in, (form & of_reg_only)!=0, (form & of_mem_only)!=0))
        return false;
    const bool is_reg_field = (form & of_RegRM) != 0;
    const bool vector  = (form & (of_XMMRegistr|of_MMXRegistr)) != 0;
    const bool segment = (form & of_SegmentRegistr) != 0;
    const bool control = (form & of_ControlRegistr) != 0;
    const bool debug   = (form & of_DebugRegistr) != 0;
    const bool fpu     = (form & of_FPURegistr) != 0;
    if (is_reg_field) {
        unsigned reg = in.reg3 | ((in.rex & rexR) ? 8 : 0);
        op.type = segment ? otSegmentRegistr : control ? otControlRegistr :
                  debug ? otDebugRegistr : fpu ? otFPURegistr :
                  vector ? otXMMRegistr : otRegistr;
        op.registr = static_cast<std::uint8_t>(reg);
        if (!vector && !segment && !control && !debug && !fpu) op.size = os;
        return add_operand(in, op);
    }
    if (in.mod == 3) {
        op.type = fpu ? otFPURegistr : vector ? otXMMRegistr : otRegistr;
        op.registr = in.base_reg;
        if (os==osByte && op.registr>=4 && in.rex==0) {
            op.type = otHiPartRegistr; op.registr &= 3;
        }
        op.size = os;
        return add_operand(in, op);
    }
    op.type = otMemory | otBaseRegistr;
    op.base_registr = in.base_reg;
    if (in.has_sib && in.sib_index != 0xff) {
        op.type |= otRegistr;
        op.registr = in.sib_index;
        op.scale_registr = static_cast<std::uint8_t>(in.sib_scale >> 1);
    }
    op.value = static_cast<std::uint64_t>(in.disp);
    op.value_size = in.disp_size ? (in.disp_size==1?osByte:in.disp_size==2?osWord:osDWord)
                                 : IntelOperand::osDefault();
    if (in.rip_rel) op.type |= otValue;
    op.address_size = in.address_size;
    op.show_size = (form & of_size) != 0;
    return add_operand(in, op);
}
bool read_operand(Reader& r, DecodedInsn& in, std::uint32_t form) {
    if (form == 0 || form == of_None || form == 1u) return true;
    const std::uint32_t sc  = (form >> 16) & 0xffu;
    const OperandSize os = size_from_code(sc, in);
    IntelOperand op;
    op.size = os;
    op.address_size = in.address_size;
    const std::uint32_t cat = form & 0xff000000u;
    switch (cat) {
    case of_Value|of_Far: {
        std::uint64_t off = r.uint_n(imm_size_for(os));
        std::uint64_t seg = r.uint_n(2);
        op.type = otValue; op.value = (seg<<32)|off; op.value_size=osFWord;
        in.imm_size = static_cast<std::uint8_t>(imm_size_for(os)+2);
        in.imm = op.value;
        return add_operand(in, op);
    }
    case of_Memory|of_Value: {
        std::uint64_t v = r.uint_n(addr_bits(in)/8u);
        op.type = otMemory | otValue; op.value = v; op.value_size = os;
        op.address_size = in.address_size;
        return add_operand(in, op);
    }
    case of_Const: case of_Const|of_Value:
    case of_Const|of_FPURegistr:
    case of_Const|of_Registr:
    case of_Const|of_SegmentRegistr: {
        op.type = otValue;
        if (cat==(of_Const|of_FPURegistr)) op.type = otFPURegistr;
        else if (cat==(of_Const|of_SegmentRegistr)) op.type = otSegmentRegistr;
        op.registr = static_cast<std::uint8_t>(form & 0xffu);
        op.value = (form & 0xffu);
        return add_operand(in, op);
    }
    case of_XReg|of_XMMRegistr:
        op.type = otXMMRegistr; op.registr = in.vex_vvvv; op.size = os;
        return add_operand(in, op);
    case of_Reg|of_Registr:
        op.type = otRegistr;
        op.registr = static_cast<std::uint8_t>((form & 7) | ((in.rex & rexB) ? 8 : 0));
        return add_operand(in, op);
    case of_RM|of_Registr: case of_RegRM|of_Registr:
    case of_RM|of_XMMRegistr: case of_RegRM|of_XMMRegistr:
    case of_RM|of_MMXRegistr: case of_RegRM|of_MMXRegistr:
    case of_RegRM|of_SegmentRegistr: case of_RegRM|of_ControlRegistr:
    case of_RegRM|of_DebugRegistr:
        return read_modrm_operand(r, in, form, os, op);
    case of_Value: case of_Value|of_Relative:
        {
        unsigned n;
        switch (sc) {
        case of_value_b: n=1; break;
        case of_value_w: n=2; break;
        case of_value_z: n=(in.size==osWord)?2:4; break;
        case of_value_v: n=imm_size_for(os); break;
        default: n=4; break;
        }
        std::uint64_t v = r.uint_n(n);
        in.imm_size = static_cast<std::uint8_t>(n);
        in.imm = v;
        op.type = otValue; op.value = v; op.value_size = os;
        op.value_pos = static_cast<std::uint8_t>(r.out.raw.size() - n);
        if (form & of_Relative) {
            in.flags |= 0x1000;
            op.value = static_cast<std::uint64_t>(sext(v,n));
        }
        return add_operand(in, op);
    }
    default:
        r.err = DecodeError::Invalid;
        return false;
    }
}
bool decode_group(Reader& r, DecodedInsn& in, unsigned which, std::uint32_t form) {
    if (!ensure_modrm(r, in, false, false)) return false;
    const unsigned ext = in.reg3;
    const OperandSize os = size_from_code((form>>16)&0xff, in);
    IntelOperand rm;
    if (in.mod == 3) { rm.type=otRegistr; rm.registr=in.base_reg; rm.size=os; }
    else {
        rm.type=otMemory|otBaseRegistr; rm.base_registr=in.base_reg;
        rm.value=static_cast<std::uint64_t>(in.disp); rm.size=os;
        if (in.has_sib && in.sib_index!=0xff) { rm.type|=otRegistr; rm.registr=in.sib_index;
            rm.scale_registr=static_cast<std::uint8_t>(in.sib_scale>>1); }
    }
    switch (which) {
    case 1: {
        static const IntelCommandType ops[8]={cmAdd,cmOr,cmAdc,cmSbb,cmAnd,cmSub,cmXor,cmCmp};
        in.type=ops[ext]; in.flags=static_cast<std::uint8_t>(ext);
        unsigned n = (r.out.opcode==0x81)?imm_size_for(os):1;
        std::uint64_t v=r.uint_n(n); in.imm=v; in.imm_size=static_cast<std::uint8_t>(n);
        IntelOperand imm(otValue, os, 0, v); imm.value_size=os; imm.value_pos=static_cast<std::uint8_t>(in.raw.size()-n);
        add_operand(in,rm); add_operand(in,imm); return true;
    }
    case 2: {
        static const IntelCommandType ops[8]={cmTest,cmTest,cmNot,cmNeg,cmMul,cmImul,cmDiv,cmIdiv};
        in.type=ops[ext]; in.flags=static_cast<std::uint8_t>(ext); add_operand(in,rm);
        if (ext<=1) { unsigned n=(os==osByte)?1:imm_size_for(os);
            std::uint64_t v=r.uint_n(n); in.imm=v; in.imm_size=static_cast<std::uint8_t>(n);
            IntelOperand imm(otValue,os,0,v); imm.value_size=os; add_operand(in,imm); }
        return true;
    }
    case 3: {
        static const IntelCommandType ops[8]={cmInc,cmDec,cmCall,cmCall,cmJmp,cmJmp,cmPush,cmUnknown};
        in.type=ops[ext]; in.flags=static_cast<std::uint8_t>(ext); add_operand(in,rm);
        if (r.out.opcode==0xff && (ext==3||ext==5)) {
            std::uint64_t seg=r.uint_n(2); in.imm=seg; in.imm_size=2;
        }
        return true;
    }
    case 4: {
        static const IntelCommandType ops[8]={cmRol,cmRor,cmRcl,cmRcr,cmShl,cmShr,cmSal,cmSar};
        in.type=ops[ext]; in.flags=static_cast<std::uint8_t>(ext); add_operand(in,rm);
        unsigned op=r.out.opcode;
        if (op==0xc0||op==0xc1) { std::uint64_t v=r.uint_n(1); in.imm=v; in.imm_size=1;
            IntelOperand imm(otValue,os,0,v); imm.value_size=osByte; add_operand(in,imm); }
        else if (op==0xd0||op==0xd1) { IntelOperand imm(otValue,os,0,1); imm.value_size=osByte; add_operand(in,imm); }
        else { IntelOperand cl(otRegistr,osByte,regECX); add_operand(in,cl); }
        return true;
    }
    case 5: {
        static const IntelCommandType g0[8]={cmSldt,cmStr,cmLldt,cmLtr,cmVerr,cmVerw,cmUnknown,cmUnknown};
        static const IntelCommandType g1[8]={cmSgdt,cmSidt,cmLgdt,cmLidt,cmSmsw,cmUnknown,cmLmsw,cmInvlpg};
        static const IntelCommandType g2[8]={cmLar,cmLsl,cmUnknown,cmUnknown,cmUnknown,cmUnknown,cmUnknown,cmUnknown};
        in.type = r.out.opcode2==0x00?g0[ext]:r.out.opcode2==0x01?g1[ext]:g2[ext];
        in.flags=static_cast<std::uint8_t>(ext); add_operand(in,rm); return true;
    }
    case 6: {
        in.type = (r.out.opcode2==0x0d)?cmPrefetch:cmNop; in.flags=static_cast<std::uint8_t>(ext); add_operand(in,rm); return true;
    }
    case 7: {
        static const IntelCommandType ops[8]={cmPsrlw,cmPsraw,cmPsllw,cmUnknown,cmUnknown,cmUnknown,cmUnknown,cmUnknown};
        unsigned op = r.out.opcode2;
        in.type = (op==0x71)?cmPsrlw:(op==0x72)?cmPsrld:cmPsrlq;
        in.flags=static_cast<std::uint8_t>(ext); add_operand(in,rm);
        std::uint64_t v=r.uint_n(1); in.imm=v; in.imm_size=1;
        IntelOperand imm(otValue,osByte,0,v); imm.value_size=osByte; add_operand(in,imm);
        (void)ops; return true;
    }
    }
    return false;
}
bool decode_fpu(Reader& r, DecodedInsn& in, std::uint8_t op) {
    in.type = cmFadd;
    if (!ensure_modrm(r, in, false, false)) return false;
    const unsigned o = op & 7, ext = in.reg3;
    static const IntelCommandType grp[6][8] = {
        {cmFadd,cmFmul,cmFcom,cmFcomp,cmFsub,cmFsubr,cmFdiv,cmFdivr},
        {cmFmul,cmFcom,cmFcomp,cmFsub,cmFsubr,cmFdiv,cmFdivr,cmFadd},
        {cmFcom,cmFcomp,cmFsub,cmFsubr,cmFdiv,cmFdivr,cmFadd,cmFmul},
        {cmFcomp,cmFsub,cmFsubr,cmFdiv,cmFdivr,cmFadd,cmFmul,cmFcom},
        {cmFsub,cmFsubr,cmFdiv,cmFdivr,cmFadd,cmFmul,cmFcom,cmFcomp},
        {cmFsubr,cmFdiv,cmFdivr,cmFadd,cmFmul,cmFcom,cmFcomp,cmFsub}
    };
    if (o<6) in.type = grp[o][ext];
    else if (o==6) in.type = (ext<4)?cmFld:cmFstp;
    else in.type = (ext==0)?cmFstsw:(ext==4)?cmFnstsw:cmFcom;
    IntelOperand st0(otFPURegistr,osTByte,0);
    IntelOperand sti(otFPURegistr,osTByte,static_cast<std::uint8_t>(ext));
    add_operand(in,st0); add_operand(in,sti);
    return true;
}
bool decode_vex(Reader& r, DecodedInsn& in, std::uint8_t lead) {
    int p1 = r.byte(); if (p1<0) return false;
    if (lead == 0xc5) {
        in.prefixes |= 0x40; in.vex_pp = static_cast<std::uint8_t>(p1 & 3);
        in.vex_l = static_cast<std::uint8_t>((p1>>2)&1);
        in.vex_vvvv = static_cast<std::uint8_t>((~p1>>3)&0xf);
        in.map = 1;
    } else {
        int p2 = r.byte(); if (p2<0) return false;
        unsigned m = static_cast<unsigned>(p1) & 0x1f;
        if (m<1 || m>3) { r.err=DecodeError::Invalid; return false; }
        in.map = static_cast<std::uint8_t>(m);
        in.vex_r = static_cast<std::uint8_t>((~p1>>7)&1);
        in.vex_x = static_cast<std::uint8_t>((~p1>>6)&1);
        in.vex_b = static_cast<std::uint8_t>((~p1>>5)&1);
        in.vex_w = static_cast<std::uint8_t>((p1>>7)&1);
        if (in.vex_w) in.rex |= rexW;
        in.vex_pp = static_cast<std::uint8_t>(p2 & 3);
        in.vex_l = static_cast<std::uint8_t>((p2>>2)&1);
        in.vex_vvvv = static_cast<std::uint8_t>((~p2>>3)&0xf);
        in.prefixes |= 0x40;
    }
    static const std::uint8_t pp_pfx[4]={0,0x02,0x04,0x08};
    in.prefixes |= pp_pfx[in.vex_pp & 3];
    int op = r.byte(); if (op<0) return false;
    if (in.map==2 || in.map==3) {
        in.opcode2 = static_cast<std::uint8_t>(op);
        op = r.byte(); if (op<0) return false;
    }
    in.opcode = static_cast<std::uint8_t>(op);
    return true;
}
}
IntelEngine::IntelEngine(CpuMode mode) : mode_(mode) {}
DecodeError IntelEngine::decode(const std::uint8_t* code, std::size_t len,
                                std::uint64_t addr, DecodedInsn& out) const {
    if (!code) return DecodeError::BadArg;
    if (len==0) return DecodeError::Truncated;
    out = DecodedInsn();
    out.addr = addr;
    out.address_size = (mode_==CpuMode::M16) ? osWord :
                       (mode_==CpuMode::M64) ? osQWord : osDWord;
    out.size = (mode_==CpuMode::M64) ? osDWord : out.address_size;
    Reader r(code, len, out);
    int b = 0;
    for (;;) {
        b = r.byte();
        if (b < 0) return r.err;
        switch (b) {
        case 0xf0: out.prefixes |= 0x01; continue;
        case 0xf2: out.prefixes |= 0x04; continue;
        case 0xf3: out.prefixes |= 0x08; continue;
        case 0x66:
            out.prefixes |= 0x02;
            out.size = osWord;
            continue;
        case 0x67:
            out.prefixes |= 0x10;
            out.address_size = (mode_==CpuMode::M64) ? osDWord : osWord;
            continue;
        case 0x2e: case 0x36: case 0x3e: case 0x26: case 0x64: case 0x65:
            out.prefixes |= 0x20;
            out.segment = static_cast<IntelSegment>(b==0x2e?segCS:b==0x36?segSS:
                b==0x3e?segDS:b==0x26?segES:b==0x64?segFS:segGS);
            continue;
        default: break;
        }
        if (mode_==CpuMode::M64 && b>=0x40 && b<=0x4f) {
            out.rex = static_cast<std::uint8_t>(b);
            if (out.rex & rexW) out.size = osQWord;
            continue;
        }
        break;
    }
    if (mode_==CpuMode::M64 && (b==0xc4 || b==0xc5)) {
        if (!decode_vex(r, out, static_cast<std::uint8_t>(b)))
            return r.err!=DecodeError::Ok ? r.err : DecodeError::Invalid;
        out.map |= 0x80;
    } else if (b==0x0f) {
        int op2 = r.byte(); if (op2<0) return r.err;
        out.opcode2 = static_cast<std::uint8_t>(op2);
        out.map = 1;
        if (op2==0x38 || op2==0x3a) {
            int op3 = r.byte(); if (op3<0) return r.err;
            out.map = static_cast<std::uint8_t>(op2==0x38?2:3);
            out.opcode = static_cast<std::uint8_t>(op3);
        } else out.opcode = static_cast<std::uint8_t>(op2);
    } else {
        out.map = 0;
        out.opcode = static_cast<std::uint8_t>(b);
    }
    if (out.size==osDWord && (out.rex & rexW)) out.size=osQWord;
    const OpDesc* desc = nullptr;
    const auto& tbl = out.map==0 ? table_primary :
                      out.map==1 ? table_0f : (out.map==2 ? table_0f38 : table_0f3a);
    {
        const OpDesc& d = tbl[out.opcode];
        if (d.of1 != 0) desc = &d;
    }
    bool ok = true;
    const std::uint8_t op = out.opcode;
    if (desc) {
        out.type = desc->type;
        if ((desc->flags & 0x01) && mode_==CpuMode::M64) {
            r.err=DecodeError::Invalid; return r.err;
        }
        ok = read_operand(r,out,desc->of1) && read_operand(r,out,desc->of2)
             && read_operand(r,out,desc->of3);
    } else if (out.map==0) {
        switch (op) {
        case 0x80: case 0x81: case 0x82: case 0x83:
            ok = decode_group(r,out,1,(op==0x80||op==0x82)?of_Eb:of_Ev); break;
        case 0xf6: case 0xf7:
            ok = decode_group(r,out,2,(op==0xf6)?of_Eb:of_Ev); break;
        case 0xfe: case 0xff:
            ok = decode_group(r,out,3,of_Ev); break;
        case 0xc0: case 0xc1: case 0xd0: case 0xd1: case 0xd2: case 0xd3:
            ok = decode_group(r,out,4,(op==0xc0||op==0xd0||op==0xd2)?of_Eb:of_Ev); break;
        case 0xd8: case 0xd9: case 0xda: case 0xdb: case 0xdc: case 0xdd:
        case 0xde: case 0xdf:
            ok = decode_fpu(r,out,op); break;
        case 0xc2: case 0xca: {
            std::uint64_t v=r.uint_n(2); out.imm=v; out.imm_size=2; out.type=cmRet;
            IntelOperand imm(otValue,osWord,0,v); imm.value_size=osWord; add_operand(out,imm); break; }
        case 0xc8: {
            std::uint64_t a=r.uint_n(2), c=r.uint_n(1); out.imm=a; out.imm2=c;
            out.imm_size=2; out.imm2_size=1; out.type=cmEnter;
            IntelOperand x(otValue,osWord,0,a), y(otValue,osByte,0,c);
            add_operand(out,x); add_operand(out,y); break; }
        case 0x9a: case 0xea: {
            std::uint64_t off=r.uint_n(out.size==osWord?2:4), seg=r.uint_n(2);
            out.imm=off; out.imm2=seg; out.imm_size=static_cast<std::uint8_t>(out.size==osWord?2:4);
            out.imm2_size=2; out.type=(op==0x9a)?cmCall:cmJmp; break; }
        default:
            out.type = cmDB;
            break;
        }
    } else if (out.map==1) {
        switch (op) {
        case 0x00: case 0x01: case 0x02: case 0x03:
            ok = decode_group(r,out,5,of_Ev); break;
        case 0x0d: case 0x18: case 0x19: case 0x1a: case 0x1b:
        case 0x1c: case 0x1d: case 0x1e: case 0x1f:
            ok = decode_group(r,out,6,of_Ev); break;
        case 0x71: case 0x72: case 0x73:
            ok = decode_group(r,out,7,of_Ev); break;
        case 0x0f: {
            ok = read_operand(r,out,of_Pq);
            std::uint64_t v = r.uint_n(1); out.imm=v; out.imm_size=1;
            IntelOperand imm(otValue,osByte,0,v); imm.value_size=osByte; add_operand(out,imm);
            out.type=cmPrefetch; break;
        }
        case 0x0b: out.type=cmUd2; break;
        case 0x05: out.type=cmSyscall; break;
        case 0x34: case 0x35: {
            out.type=(op==0x34)?cmSysenter:cmSysexit; break; }
        case 0x77: out.type=cmEmms; break;
        case 0xa2: out.type=cmCpuid; break;
        case 0x31: out.type=cmRdtsc; break;
        case 0x30: out.type=cmWrmsr; break;
        case 0x32: out.type=cmRdmsr; break;
        case 0x33: out.type=cmRdpmc; break;
        case 0xaa: out.type=cmRsm; break;
        case 0xcb: case 0xc9: out.type=(op==0xcb)?cmRdtscp:cmXgetbv; break;
        case 0xfa: case 0xfb: out.type=cmCpuid; break;
        case 0x80: case 0x81: case 0x82: case 0x83: case 0x84: case 0x85:
        case 0x86: case 0x87: case 0x88: case 0x89: case 0x8a: case 0x8b:
        case 0x8c: case 0x8d: case 0x8e: case 0x8f: {
            std::uint64_t v=r.uint_n(4); out.imm=v; out.imm_size=4;
            out.flags=op&0xf; out.type=cmJmpWithFlag;
            IntelOperand imm(otValue,osDWord,0,static_cast<std::uint64_t>(sext(v,4)));
            imm.value_size=osDWord; add_operand(out,imm); break; }
        case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45:
        case 0x46: case 0x47: case 0x48: case 0x49: case 0x4a: case 0x4b:
        case 0x4c: case 0x4d: case 0x4e: case 0x4f: {
            ok = read_operand(r,out,of_Gv) && read_operand(r,out,of_Ev);
            out.type=cmCmov; out.flags=op&0xf; break; }
        case 0x90: case 0x91: case 0x92: case 0x93: case 0x94: case 0x95:
        case 0x96: case 0x97: case 0x98: case 0x99: case 0x9a: case 0x9b:
        case 0x9c: case 0x9d: case 0x9e: case 0x9f: {
            ok = read_operand(r,out,of_Eb); out.type=cmSetXX; out.flags=op&0xf; break; }
        case 0xb6: case 0xb7: case 0xbe: case 0xbf: {
            ok = read_operand(r,out,of_Gv) && read_operand(r,out,(op&1)?of_Ew:of_Eb);
            out.type=(op<0xb8)?cmMovzx:cmMovsx; break; }
        case 0xaf: { ok = read_operand(r,out,of_Gv) && read_operand(r,out,of_Ev);
            out.type=cmImul; break; }
        case 0xbc: case 0xbd: { ok = read_operand(r,out,of_Gv) && read_operand(r,out,of_Ev);
            out.type=(op==0xbc)?cmBsf:cmBsr; break; }
        default:
            out.type=cmDB;
            ok = read_operand(r,out,of_Ev);
            break;
        }
    } else {
        const auto& t = (out.map==2)?table_0f38:table_0f3a;
        if (t[out.opcode].of1) {
            out.type=t[out.opcode].type;
            ok = read_operand(r,out,t[out.opcode].of1)
              && read_operand(r,out,t[out.opcode].of2)
              && read_operand(r,out,t[out.opcode].of3);
        } else {
            ok = read_operand(r,out,of_Vdef) && read_operand(r,out,of_Wdef);
            if (out.map==3) { std::uint64_t v=r.uint_n(1); out.imm=v; out.imm_size=1; }
        }
    }
    if (!ok) return r.err!=DecodeError::Ok ? r.err : DecodeError::Invalid;
    return DecodeError::Ok;
}
int IntelEngine::length(const std::uint8_t* code, std::size_t len) const {
    DecodedInsn ins;
    if (decode(code,len,0,ins)!=DecodeError::Ok) return -1;
    return static_cast<int>(ins.length());
}
bool IntelEngine::encode(const DecodedInsn& in, std::vector<std::uint8_t>& out) const {
    out.clear();
    if (in.segment!=segDefault) {
        static const std::uint8_t sp[6]={0x26,0x2e,0x36,0x3e,0x64,0x65};
        out.push_back(sp[in.segment & 7]);
    }
    if (in.prefixes & 0x01) out.push_back(0xf0);
    if (in.prefixes & 0x08) out.push_back(0xf3);
    else if (in.prefixes & 0x04) out.push_back(0xf2);
    if (in.prefixes & 0x02 && !(in.prefixes & 0x40)) out.push_back(0x66);
    if (in.prefixes & 0x10) out.push_back(0x67);
    if (in.prefixes & 0x40) {
        if (in.map==1 && !in.vex_b && !in.vex_x && !in.vex_r && !in.vex_w) {
            std::uint8_t p1 = static_cast<std::uint8_t>(0xc0 | (in.vex_l<<2) |
                              ((~in.vex_vvvv & 0xf)<<3) | in.vex_pp);
            out.push_back(0xc5); out.push_back(p1);
        } else {
            std::uint8_t p1=static_cast<std::uint8_t>(0xc0|((~in.vex_r&1)<<7)|
                ((~in.vex_x&1)<<6)|((~in.vex_b&1)<<5)|(in.map&0x1f));
            std::uint8_t p2=static_cast<std::uint8_t>((in.vex_w<<7)|((~in.vex_vvvv&0xf)<<3)|
                (in.vex_l<<2)|in.vex_pp);
            out.push_back(0xc4); out.push_back(p1); out.push_back(p2);
        }
    } else if (in.rex >= 0x40 && in.rex <= 0x4f) out.push_back(in.rex);
    if (in.map & 0x80) out.push_back(in.opcode);
    else if (in.map==0) out.push_back(in.opcode);
    else {
        out.push_back(0x0f);
        if (in.map==2) out.push_back(0x38);
        else if (in.map==3) out.push_back(0x3a);
        out.push_back(in.opcode);
    }
    if (in.has_modrm) {
        out.push_back(in.modrm);
        if (in.has_sib) out.push_back(in.sib);
        if (in.disp_size) {
            std::uint64_t d = static_cast<std::uint64_t>(in.disp);
            for (unsigned i=0;i<in.disp_size;i++) out.push_back(static_cast<std::uint8_t>(d>>(8*i)));
        }
    }
    if (!in.has_modrm && in.op_count && (in.op[0].type & otMemory) && in.imm_size==0) {
        unsigned n = static_cast<unsigned>(addr_bits(in)/8u);
        std::uint64_t v=in.op[0].value;
        for (unsigned i=0;i<n;i++) out.push_back(static_cast<std::uint8_t>(v>>(8*i)));
    }
    if (in.imm_size) {
        std::uint64_t v=in.imm;
        for (unsigned i=0;i<in.imm_size;i++) out.push_back(static_cast<std::uint8_t>(v>>(8*i)));
    }
    if (in.imm2_size) {
        std::uint64_t v=in.imm2;
        for (unsigned i=0;i<in.imm2_size;i++) out.push_back(static_cast<std::uint8_t>(v>>(8*i)));
    }
    return !out.empty();
}
std::vector<Mutation> IntelEngine::mutate(const DecodedInsn& in) const {
    std::vector<Mutation> res;
    std::vector<std::uint8_t> canon;
    if (!encode(in,canon)) return res;
    auto push_nop = [&](const char* name, std::vector<std::uint8_t> b, const char* why) {
        Mutation m; m.name=name; m.bytes=std::move(b); m.rationale=why; res.push_back(std::move(m));
    };
    auto push = [&](const char* name, std::initializer_list<std::uint8_t> b, const char* why) {
        push_nop(name, std::vector<std::uint8_t>(b), why);
    };
    if (in.type==cmNop && canon.size()>1) {
        std::vector<std::uint8_t> b;
        for (std::size_t i=0;i<canon.size();i++) b.push_back(0x90);
        push_nop("nop_expand", b, "0x90 repeated is a no-op of identical length");
    }
    if (in.type==cmXor && in.op_count==2 && in.op[0].type==otRegistr
        && in.op[1].type==otRegistr && in.op[0].registr==in.op[1].registr) {
        std::vector<std::uint8_t> b = canon;
        b[0] = (in.op[0].size==osByte) ? 0x2a : 0x29;
        push_nop("xor_self_to_sub_self", b, "SUB r,r zeroes r and sets ZF like XOR r,r");
    }
    if (in.type==cmMov && in.op_count==2 && in.op[0].type==otRegistr
        && in.op[1].type==otRegistr && in.op[0].registr==in.op[1].registr) {
        push("mov_self_to_nops", {0x90,0x90}, "MOV r,r is a no-op");
    }
    if (in.type==cmPush && in.op_count==1 && in.op[0].type==otRegistr) {
        std::uint8_t r=in.op[0].registr & 7;
        push("push_pop_pair", {static_cast<std::uint8_t>(0x50+r),
              static_cast<std::uint8_t>(0x58+r)}, "PUSH r;POP r preserves r and ESP");
    }
    if (in.type==cmInc && in.op_count==1 && in.op[0].type==otRegistr && in.op[0].size!=osByte) {
        std::uint8_t r=in.op[0].registr & 7;
        std::vector<std::uint8_t> b;
        b.push_back(static_cast<std::uint8_t>(0x83));
        b.push_back(static_cast<std::uint8_t>(0xc0|r));
        b.push_back(0x01);
        push_nop("inc_to_add1", b, "ADD r,1 has the same result/flags as INC (except CF)");
    }
    if (in.type==cmDec && in.op_count==1 && in.op[0].type==otRegistr && in.op[0].size!=osByte) {
        std::uint8_t r=in.op[0].registr & 7;
        std::vector<std::uint8_t> b {0x83, static_cast<std::uint8_t>(0xe8|r), 0x01};
        push_nop("dec_to_sub1", b, "SUB r,1 has the same result/flags as DEC (except CF)");
    }
    if (in.type==cmJmp && in.imm_size==1) {
        std::vector<std::uint8_t> b {0xeb, static_cast<std::uint8_t>(in.imm)};
        push_nop("jmp_short_canonical", b, "canonical short JMP encoding");
    }
    if (canon.size()>=2 && canon[0]==0xf0) {
        std::vector<std::uint8_t> b(canon.begin()+1,canon.end());
        b.push_back(0xf0);
        push_nop("lock_prefix_reorder", b, "LOCK may appear after other legacy prefixes");
    }
    if (in.op_count>=1 && in.op[0].type==otRegistr && in.op[0].registr>=8
        && in.size==osDWord && !(in.prefixes & 0x02)) {
        push_nop("extended_reg_canonical", canon, "REX extension bits retained verbatim");
    }
    return res;
}
std::string DecodedInsn::text() const {
    std::ostringstream os;
    if (prefixes & 0x01) os << "lock ";
    if (prefixes & 0x08) os << "rep "; else if (prefixes & 0x04) os << "repne ";
    if (prefixes & 0x40) os << "v";
    os << command_name(type);
    if (flags && (type==cmJmpWithFlag||type==cmSetXX||type==cmCmov)) {
        static const char* cc[16]={"o","no","b","ae","e","ne","be","a",
                                   "s","ns","p","np","l","ge","le","g"};
        os << cc[flags & 15];
    }
    for (unsigned i=0;i<op_count;i++) {
        const IntelOperand& o=op[i];
        os << (i?", ": " ");
        if (o.type & otMemory) os << "[";
        if (o.type & otBaseRegistr) os << register_name(address_size, o.base_registr);
        if (o.type & otRegistr) {
            if ((o.type & otMemory) && o.base_registr) os << "+";
            os << register_name(o.type & (otXMMRegistr|otMMXRegistr) ? osXMMWord : o.size, o.registr);
            if (o.scale_registr && (o.type & otMemory)) os << "*" << (1u<<(o.scale_registr+1));
        }
        if (o.type & otValue) {
            std::ostringstream v; v.width(o.value_size==osByte?2:o.value_size==osWord?4:
                o.value_size==osDWord?8:16);
            v.fill('0'); v << std::hex << std::uppercase << o.value;
            if ((o.type & (otRegistr|otBaseRegistr)) && !(o.type&otMemory)) os << "+";
            os << v.str();
        }
        if (o.type & otMemory) os << "]";
    }
    return os.str();
}
}
