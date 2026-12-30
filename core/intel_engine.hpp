#ifndef INTEL_ENGINE_HPP
#define INTEL_ENGINE_HPP
#include <array>
#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>
namespace intel {
enum OperandSize : std::uint8_t {
    osByte = 0, osWord, osDWord, osQWord, osTByte,
    osOWords, osXMMWord, osYMMWord, osZMMWord, osFWord, osInvalid = 0xff
};
inline const char* size_name(OperandSize s) {
    static const char* names[] = {
        "byte", "word", "dword", "qword", "tbyte", "oword",
        "xmmword", "ymmword", "zmmword", "fword"
    };
    return (static_cast<unsigned>(s) < 10u) ? names[s] : "?";
}
enum OperandType : std::uint16_t {
    otNone            = 0x0000,
    otValue           = 0x0001,
    otRegistr         = 0x0002,
    otMemory          = 0x0004,
    otSegmentRegistr  = 0x0008,
    otControlRegistr  = 0x0010,
    otDebugRegistr    = 0x0020,
    otFPURegistr      = 0x0040,
    otHiPartRegistr   = 0x0080,
    otBaseRegistr     = 0x0100,
    otMMXRegistr      = 0x0200,
    otXMMRegistr      = 0x0400
};
enum IntelRegistr : std::uint8_t {
    regEAX=0, regECX, regEDX, regEBX, regESP, regEBP, regESI, regEDI,
    regR8, regR9, regR10, regR11, regR12, regR13, regR14, regR15, regEIP
};
enum IntelSegment : std::uint8_t {
    segES=0, segCS, segSS, segDS, segFS, segGS, segDefault=0xff
};
enum RexFlags : std::uint8_t {
    rexB=0x01, rexX=0x02, rexR=0x04, rexW=0x08, vexL=0x80
};
enum IntelFlags : std::uint16_t {
    fl_C=0x0001, fl_P=0x0004, fl_A=0x0010, fl_Z=0x0040, fl_S=0x0080,
    fl_T=0x0100, fl_I=0x0200, fl_D=0x0400, fl_O=0x0800,
    fl_OS=fl_S|fl_O
};
const char* register_name(OperandSize size, unsigned reg);
enum IntelCommandType : std::uint16_t {
    cmUnknown,cmPush,cmPop,cmMov,cmAdd,cmXor,cmTest,cmLea,
    cmUd0,cmRet,cmNor,cmNand,cmCrc,cmCall,cmJmp,cmFstsw,cmFsqrt,cmFchs,cmFstcw,cmFldcw,
    cmFild,cmFist,cmFistp,cmFld,cmFstp,cmFst,
    cmFadd,cmFsub,cmFsubr,cmFisub,cmFisubr,cmFdiv,cmFcomp,cmFmul,
    cmRepe,cmRepne,cmRep,cmDB,cmDW,cmDD,cmDQ,
    cmMovs,cmCmps,cmScas,
    cmMovzx,cmMovsx,
    cmInc,cmDec,
    cmLes,cmLds,cmLfs,cmLgs,cmLss,
    cmXadd,cmBswap,
    cmJmpWithFlag,
    cmAnd,cmSub,cmStos,cmLods,cmNop,cmXchg,
    cmPushf,cmPopf,cmSahf,cmLahf,cmShl,cmShr,cmSal,cmSar,cmRcl,cmRcr,cmRol,cmRor,cmShld,cmShrd,
    cmLoope,cmLoopne,cmLoop,cmJCXZ,
    cmIn,cmIns,cmOut,cmOuts,cmWait,
    cmCbw,cmCwde,cmCdqe,cmCwd,cmCdq,cmCqo,
    cmClc,cmStc,cmCli,cmSti,cmCld,cmStd,
    cmNot,cmNeg,cmDiv,cmImul,cmIdiv,cmMul,
    cmOr,cmAdc,cmCmp,cmSbb,
    cmPusha,cmPopa,
    cmClflush,cmPause,
    cmBound,cmArpl,cmDaa,cmDas,cmAaa,cmAam,cmAad,cmAas,cmEnter,cmLeave,cmInt,cmInto,cmIret,
    cmSetXX,cmCmov,
    cmAddpd,cmAddps,cmAddsd,cmAddss,
    cmAndpd,cmAndps,cmAndnpd,cmAndnps,
    cmCmppd,cmCmpps,cmCmpsd,cmCmpss,
    cmComisd,cmComiss,
    cmCvtdq2ps,cmCvtpd2dq,cmCvtdq2pd,cmCvtpd2pi,cmCvtps2pi,
    cmCvtpd2ps,cmCvtps2pd,cmCvtpi2pd,cmCvtpi2ps,cmCvtps2dq,
    cmCvtsd2si,cmCvtss2si,cmCvtsd2ss,cmCvtss2sd,
    cmCvttpd2pi,cmCvttps2pi,cmCvttpd2dq,cmCvttps2dq,
    cmCvttsd2si,cmCvttss2si,
    cmDivpd,cmDivps,cmDivsd,cmDivss,
    cmMaxpd,cmMaxps,cmMaxsd,cmMaxss,
    cmMinpd,cmMinps,cmMinsd,cmMinss,
    cmMulpd,cmMulps,cmMulsd,cmMulss,
    cmOrpd,cmOrps,
    cmMovd,cmMovq,cmMovntq,cmMovapd,cmMovaps,cmMovdqa,cmMovdqu,
    cmMovdq2q,cmMovq2dq,
    cmMovhlps,cmMovhpd,cmMovhps,cmMovlhps,cmMovlpd,cmMovlps,
    cmMovmskpd,cmMovmskps,
    cmMovnti,
    cmMovntpd,cmMovntps,
    cmMovsd,cmMovss,
    cmMovupd,cmMovups,
    cmPmovmskb,cmPsadbw,
    cmPshufw,cmPshufd,cmPshuflw,cmPshufhw,
    cmPsubb,cmPsubw,cmPsubd,cmPsubq,
    cmPsubsb,cmPsubsw,
    cmPsubusb,cmPsubusw,
    cmPaddb,cmPaddw,cmPaddd,cmPaddq,
    cmPaddsb,cmPaddsw,
    cmPaddusb,cmPaddusw,
    cmPavgb,cmPavgw,
    cmPinsrb,cmPinsrw,cmPinsrd,cmPinsrq,cmPextrw,
    cmPmaxsb,cmPmaxsw,cmPmaxsd,cmPmaxub,cmPmaxuw,cmPmaxud,
    cmPminsb,cmPminsw,cmPminsd,cmPminub,cmPminuw,cmPminud,
    cmPmulhuw,cmPmulhw,cmPmullw,cmPmuludq,cmPmulld,
    cmPsllw,cmPslld,cmPsllq,cmPslldq,
    cmPsraw,cmPsrad,
    cmPsrlw,cmPsrld,cmPsrlq,cmPsrldq,
    cmPunpcklbw,cmPunpcklwd,cmPunpckldq,cmPunpcklqdq,cmPunpckhqdq,
    cmPackusdw,cmPcmpgtb,cmPcmpgtw,cmPcmpgtd,cmPcmpeqb,cmPcmpeqw,cmPcmpeqd,cmEmms,
    cmPacksswb,cmPackuswb,cmPunpckhbw,cmPunpckhwd,cmPunpckhdq,cmPackssdw,cmPand,cmPandn,cmPor,cmPxor,cmPmaddwd,
    cmRcpps,cmRcpss,
    cmRsqrtss,cmMovsxd,
    cmShufps,cmShufpd,
    cmSqrtpd,cmSqrtps,cmSqrtsd,cmSqrtss,
    cmSubpd,cmSubps,cmSubsd,cmSubss,
    cmUcomisd,cmUcomiss,
    cmUnpckhpd,cmUnpckhps,
    cmUnpcklpd,cmUnpcklps,
    cmXorpd,cmXorps,
    cmBt,cmBts,cmBtr,cmBtc,cmXlat,cmCpuid,cmRsm,cmBsf,cmBsr,cmCmpxchg,cmCmpxchg8b,
    cmHlt,cmCmc,
    cmLgdt,cmSgdt,cmLidt,cmSidt,cmSmsw,cmLmsw,cmInvlpg,
    cmLar,cmLsl,cmClts,cmInvd,cmWbinvd,cmUd2,cmWrmsr,cmRdtsc,cmRdmsr,cmRdpmc,
    cmFcom,cmFdivr,
    cmFiadd,cmFimul,cmFicom,cmFicomp,cmFidiv,cmFidivr,
    cmFaddp,cmFmulp,cmFsubp,cmFsubrp,cmFdivp,cmFdivrp,
    cmFbld,cmFbstp,
    cmFfree,cmFrstor,cmFsave,cmFucom,cmFucomp,
    cmFldenv,cmFstenvm,
    cmFxch,cmFabs,cmFxam,
    cmFld1,cmFldl2t,cmFldl2e,cmFldpi,cmFldlg2,cmFldln2,
    cmFldz,cmFyl2x,cmFptan,cmFpatan,cmFxtract,cmFprem1,cmFdecstp,cmFincstp,
    cmFprem,cmFyl2xp1,cmFsincos,cmFrndint,cmFscale,cmFsin,cmFcos,cmFtst,
    cmFstenv,cmF2xm1,cmFnop,cmFinit,cmFclex,cmFcompp,
    cmSysenter,cmSysexit,cmSldt,cmStr,cmLldt,cmLtr,cmVerr,cmVerw,
    cmSfence,cmLfence,cmMfence,cmPrefetchnta,cmPrefetcht0,cmPrefetcht1,cmPrefetcht2,cmPrefetch,cmPrefetchw,
    cmFxrstor,cmFxsave,cmLdmxcsr,cmStmxcsr,
    cmFcmovb,cmFcmove,cmFcmovbe,cmFcmovu,cmFcmovnb,cmFcmovne,cmFcmovnbe,cmFcmovnu,
    cmFucomi,cmFcomi,
    cmFucomip,cmFcomip,cmFucompp,
    cmVmcall,cmVmlaunch,cmVmresume,cmVmxoff,cmMonitor,cmMwait,cmXgetbv,cmXsetbv,cmVmrun,cmVmmcall,
    cmVmload,cmVmsave,cmStgi,cmClgi,cmSkinit,cmInvlpga,cmSwapgs,cmRdtscp,cmSyscall,cmSysret,cmFemms,cmGetsec,
    cmPshufb,cmPhaddw,cmPhaddd,cmPhaddsw,cmPmaddubsw,cmPhsubw,cmPhsubd,cmPhsubsw,cmPsignb,cmPsignw,cmPsignd,cmPmulhrsw,
    cmPabsb,cmPabsw,cmPabsd,cmMovbe,cmPalignr,cmRsqrtps,cmVmread,cmVmwrite,cmSvldt,cmRsldt,cmSvts,cmRsts,
    cmXsave,cmXrstor,cmVmptrld,cmVmptrst,cmMaskmovq,cmFnstenv,cmFnstcw,cmFstp1,cmFneni,cmFndisi,cmFnclex,cmFninit,
    cmFsetpm,cmFisttp,cmFnsave,cmFnstsw,cmFxch4,cmFcomp5,cmFfreep,cmFxch7,cmFstp8,cmFstp9,cmHaddpd,cmHsubpd,
    cmAddsubpd,cmAddsubps,cmMovntdq,cmFcom2,cmFcomp3,cmHaddps,cmHsubps,cmMovddup,cmMovsldup,cmCvtsi2sd,cmCvtsi2ss,
    cmMovntsd,cmMovntss,cmLddqu,cmMovshdup,cmPopcnt,cmTzcnt,cmLzcnt,
    cmPblendvb,cmPblendps,cmPblendpd,cmPblendw,cmPtest,cmPmovsxbw,cmPmovsxbd,cmPmovsxbq,cmPmovsxwd,cmPmovsxwq,cmPmovsxdq,cmPmulldq,
    cmPcmpeqq,cmMovntdqa,cmXsaveopt,cmMaskmovdqu,cmUd1,cmPcmpgtq,
    cmAesdec,cmAesdeclast,cmAesenc,cmAesenclast,cmAesimc,cmAeskeygenassist,
    cmRdrand,cmRdseed,
    cmPmovzxbw,cmPmovzxbd,cmPmovzxbq,cmPmovzxwd,cmPmovzxwq,cmPmovzxdq,
    cmFnmadd132sd,cmFnmadd213sd,cmFnmadd231sd,
    cmFnmadd132ss,cmFnmadd213ss,cmFnmadd231ss,
    cmUleb,cmSleb,cmDC,
    cmVbroadcastss,cmVbroadcastsd,cmVbroadcastf128,cmVperm2f128,cmVpermilpd,cmVpermilps,cmRoundpd,cmRoundps,cmCrc32,cmPextrb,cmPextrd,cmPextrq,cmVzeroupper,
    cmVzeroall,cmBlendpd,cmBlendps,cmBlendvpd,cmBlendvps,cmDpps,cmExtractf128,cmInsertf128,cmMaskmovpd,cmMaskmovps,
    cmVtestps,cmVtestpd,cmPcmpistri,
    cmMax
};
const char* command_name(IntelCommandType t);
enum OperandForm : std::uint32_t {
    of_None = 0,
    of_Registr=0x01000000, of_DebugRegistr=0x02000000, of_ControlRegistr=0x03000000,
    of_FPURegistr=0x04000000, of_MMXRegistr=0x05000000, of_XMMRegistr=0x06000000,
    of_Value=0x07000000, of_SegmentRegistr=0x08000000,
    of_RM=0x10000000, of_RegRM=0x20000000, of_Reg=0x30000000, of_Const=0x40000000,
    of_Relative=0x50000000, of_Far=0x60000000, of_Memory=0x70000000, of_XReg=0x80000000,
    of_size=0x00000100, of_mem_word=0x00000200, of_mem_only=0x00000400, of_reg_only=0x00000800,
    of_value_b=1, of_value_w=2, of_value_z=3, of_value_v=4,
    of_E=(of_RM|of_Registr), of_G=(of_RegRM|of_Registr),
    of_IB=(of_Value|of_value_b), of_IW=(of_Value|of_value_w),
    of_IZ=(of_Value|of_value_z), of_IV=(of_Value|of_value_v),
    of_M=(of_RM|of_Registr|of_mem_only), of_J=(of_Value|of_Relative),
    of_S=(of_RegRM|of_SegmentRegistr), of_A=(of_Value|of_Far), of_O=(of_Value|of_Memory),
    of_V=(of_RegRM|of_XMMRegistr), of_W=(of_RM|of_XMMRegistr), of_X=(of_XReg|of_XMMRegistr),
    of_ST=(of_Const|of_FPURegistr), of_U=(of_RM|of_XMMRegistr|of_reg_only),
    of_C=(of_RegRM|of_ControlRegistr), of_R=(of_RM|of_Registr|of_reg_only),
    of_D=(of_RegRM|of_DebugRegistr), of_Q=(of_RM|of_MMXRegistr),
    of_P=(of_RegRM|of_MMXRegistr), of_N=(of_RM|of_MMXRegistr|of_reg_only),
    of_FI=(of_Const|of_Value), of_FS=(of_Const|of_SegmentRegistr),
    of_FG=(of_Const|of_Registr), of_Z=(of_Reg|of_Registr),
    of_b=0x00010000, of_w=0x00020000, of_v=0x00030000, of_d=0x00040000,
    of_z=0x00050000, of_p=0x00060000, of_t=0x00070000, of_q=0x00080000,
    of_s=0x00090000, of_dq=0x000E0000, of_qq=0x000F0000,
    of_o=0x00130000, of_x=0x00150000, of_vdef=0x00FC0000,
    of_cpu=0x00FD0000, of_adr=0x00FE0000, of_def=0x00FF0000,
    of_Eb=(of_E|of_b), of_Ew=(of_E|of_w), of_Ed=(of_E|of_d), of_Eq=(of_E|of_q),
    of_Ev=(of_E|of_v), of_Ex=(of_E|of_x|of_size), of_Edef=(of_E|of_def),
    of_Gb=(of_G|of_b), of_Gw=(of_G|of_w), of_Gd=(of_G|of_d), of_Gv=(of_G|of_v),
    of_Gz=(of_G|of_z), of_Gx=(of_G|of_x),
    of_FGb=(of_FG|of_b), of_FGw=(of_FG|of_w), of_FGv=(of_FG|of_v),
    of_IBb=(of_IB|of_b), of_IBv=(of_IB|of_v), of_IZv=(of_IZ|of_v), of_IVv=(of_IV|of_v),
    of_IWw=(of_IW|of_w), of_Ma=(of_M|of_v), of_FSdef=(of_FS|of_def),
    of_Jb=(of_J|of_b), of_Jz=(of_J|of_z), of_Sw=(of_S|of_w),
    of_Mb=(of_M|of_b), of_Mw=(of_M|of_w), of_Mv=(of_M|of_v), of_Md=(of_M|of_d),
    of_Mq=(of_M|of_q), of_Mt=(of_M|of_t), of_Ms=(of_M|of_s), of_Mp=(of_M|of_p),
    of_Mdq=(of_M|of_dq), of_Mdef=(of_M|of_vdef|of_size), of_Mx=(of_M|of_x),
    of_Ap=(of_A|of_p), of_Ob=(of_O|of_b), of_Ov=(of_O|of_v), of_FIb=(of_FI|of_b),
    of_Vdq=(of_V|of_dq), of_Vqq=(of_V|of_qq), of_Vdef=(of_V|of_vdef),
    of_Ww=(of_W|of_w|of_size), of_Wd=(of_W|of_d|of_size), of_Wq=(of_W|of_q|of_size),
    of_Wdq=(of_W|of_dq|of_size), of_Wdef=(of_W|of_vdef|of_size),
    of_Xdq=(of_X|of_dq), of_Xdef=(of_X|of_vdef), of_Udq=(of_U|of_dq), of_Udef=(of_U|of_vdef),
    of_Nq=(of_N|of_q), of_Zb=(of_Z|of_b), of_Zv=(of_Z|of_v), of_Zdef=(of_Z|of_def),
    of_Rcpu=(of_R|of_cpu), of_Ccpu=(of_C|of_cpu), of_Dcpu=(of_D|of_cpu),
    of_Qd=(of_Q|of_d), of_Qq=(of_Q|of_q), of_Pq=(of_P|of_q)
};
struct IntelOperand {
    std::uint64_t value = 0;
    std::uint16_t type = otNone;
    OperandSize size = osDefault();
    std::uint8_t registr = 0, base_registr = 0, scale_registr = 0;
    std::uint8_t value_pos = 0;
    OperandSize address_size = osDefault();
    OperandSize value_size = osDefault();
    bool show_size = false, is_large_value = false;
    static OperandSize osDefault() { return static_cast<OperandSize>(0xff); }
    IntelOperand() = default;
    IntelOperand(std::uint32_t type_, OperandSize size_, std::uint8_t reg_ = 0,
                 std::uint64_t value_ = 0);
    std::uint64_t encode() const;
    void decode(std::uint64_t v);
    bool operator==(const IntelOperand& o) const;
    bool operator!=(const IntelOperand& o) const { return !(*this==o); }
    bool empty() const { return type == otNone; }
    void clear() { *this = IntelOperand(); }
};
enum class CpuMode : std::uint8_t { M16=16, M32=32, M64=64 };
struct DecodedInsn {
    IntelCommandType type = cmUnknown;
    IntelOperand op[3];
    unsigned op_count = 0;
    std::uint8_t opcode = 0, opcode2 = 0, opcode3 = 0;
    std::uint8_t map = 0;
    std::uint8_t prefixes = 0;
    std::uint8_t rex = 0, vex_pp = 0, vex_l = 0, vex_vvvv = 0;
    std::uint8_t vex_r = 0, vex_x = 0, vex_b = 0, vex_w = 0;
    std::uint8_t modrm = 0, mod = 0, reg3 = 0, rm = 0;
    std::uint8_t has_modrm = 0, has_sib = 0, sib = 0;
    std::uint8_t sib_scale = 0, sib_index = 0xff, sib_base = 0xff;
    std::uint8_t base_reg = 0xff, rip_rel = 0;
    std::uint8_t disp_size = 0, imm_size = 0, imm2_size = 0;
    std::int64_t disp = 0;
    std::uint64_t imm = 0, imm2 = 0;
    std::uint16_t flags = 0;
    IntelSegment segment = segDefault;
    OperandSize size = osDWord;
    OperandSize address_size = osDWord;
    std::uint64_t addr = 0;
    std::vector<std::uint8_t> raw;
    std::size_t length() const { return raw.size(); }
    std::string text() const;
};
enum class DecodeError : std::uint8_t {
    Ok=0, Truncated, Invalid, BadArg, TooLong
};
const char* error_name(DecodeError e);
struct Mutation {
    std::string name;
    std::vector<std::uint8_t> bytes;
    std::string rationale;
};
class IntelEngine {
public:
    explicit IntelEngine(CpuMode mode = CpuMode::M64);
    CpuMode mode() const { return mode_; }
    void set_mode(CpuMode m) { mode_ = m; }
    DecodeError decode(const std::uint8_t* code, std::size_t len,
                       std::uint64_t addr, DecodedInsn& out) const;
    DecodeError decode(const std::vector<std::uint8_t>& code,
                       std::uint64_t addr, DecodedInsn& out) const {
        return decode(code.data(), code.size(), addr, out);
    }
    int length(const std::uint8_t* code, std::size_t len) const;
    bool encode(const DecodedInsn& ins, std::vector<std::uint8_t>& out) const;
    std::vector<Mutation> mutate(const DecodedInsn& ins) const;
    template <class F>
    std::size_t walk(const std::uint8_t* code, std::size_t len,
                     std::uint64_t addr, F&& cb) const {
        std::size_t pos=0, n=0;
        while (pos<len) {
            DecodedInsn ins;
            if (decode(code+pos, len-pos, addr+pos, ins)!=DecodeError::Ok) break;
            if (!cb(ins, addr+pos)) break;
            pos += ins.length(); ++n;
        }
        return n;
    }
private:
    CpuMode mode_;
};
struct OpDesc {
    IntelCommandType type = cmUnknown;
    std::uint32_t of1 = 0, of2 = 0, of3 = 0;
    std::uint8_t flags = 0;
};
extern const std::array<OpDesc,256> table_primary;
extern const std::array<OpDesc,256> table_0f;
extern const std::array<OpDesc,256> table_0f38;
extern const std::array<OpDesc,256> table_0f3a;
}
#endif
