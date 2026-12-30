c.eip = 0x049828e2u;
    {
        u32 a_=rd1(c, addr32(getr(c, R::ESP) + 0x00000001u));
        u32 saved_cf_=c.eflags & F_CF;
        wr1(c, addr32(getr(c, R::ESP) + 0x00000001u),
            mask(sub_op(c, a_, 1u, 0u, 8), 1));
        c.eflags=(c.eflags & ~F_CF)|saved_cf_;
    }
    c.eip = 0x049828e6u;
    maybe_hook(0xffffffffu, c);
    { u32 a_=getr(c, R::EAX), b_=getr(c, R::EDX); setr(c, R::EAX, add_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x049828e8u;
    maybe_hook(0u, c);
    { u32 a_=rd1(c, addr32(getr(c, R::ESP) + 0x00000002u)); wr1(c, addr32(getr(c, R::ESP) + 0x00000002u), (~a_) & 0x000000ffu); }
    c.eip = 0x049828ecu;
    maybe_hook(1u, c);
    c.eip=0x04bcb0b8u;
    c.eip = 0x04bcb0b8u;
    maybe_hook(2u, c);
    { c.esp -= 4u; wr4(c, c.esp, 0x04bcb0bdu); c.eip=0x0495e103u; }
    c.eip = 0x0495e103u;
    maybe_hook(3u, c);
    wr4(c, addr32(getr(c, R::ESI) + 0x00000000u), getr(c, R::EAX));
    c.eip = 0x0495e105u;
    maybe_hook(4u, c);
    { u32 a_=getr(c, R::ECX), b_=0x00000001u; setr(c, R::ECX, sub_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x0495e10bu;
    maybe_hook(5u, c);
    c.eip=0x04b23cbau;
    c.eip = 0x04b23cbau;
    maybe_hook(6u, c);
    { c.esp -= 4u; wr4(c, c.esp, 0x04b23cbfu); c.eip=0x0489f48au; }
    c.eip = 0x0489f48au;
    maybe_hook(7u, c);
    { c.esp -= 4u; wr4(c, c.esp, 0x0489f48fu); c.eip=0x04b36efeu; }
    c.eip = 0x04b36efeu;
    maybe_hook(8u, c);
    setr(c, R::ESP, addr32(getr(c, R::ESP) + 0x00000010u));
    c.eip = 0x04b36f02u;
    maybe_hook(9u, c);
                                                                 c.eip=0x04b0866eu;
    c.eip = 0x04b36f08u;
    maybe_hook(10u, c);
    c.eip=0x04a5397cu;
    c.eip = 0x04a5397cu;
    maybe_hook(11u, c);
    { u32 a_=getr(c, R::EDI), b_=0x00000004u; setr(c, R::EDI, sub_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x04a53982u;
    maybe_hook(12u, c);
    setr(c, R::ECX, 0x7a1ae827u);
    c.eip = 0x04a53987u;
    maybe_hook(13u, c);
    setr(c, R::EAX, rd4(c, addr32(getr(c, R::EDI) + getr(c, R::ECX)*1u + 0x85e517d9u)));
    c.eip = 0x04a5398eu;
    maybe_hook(14u, c);
    { u32 a_=getr(c, R::EAX), b_=getr(c, R::EBX); setr(c, R::EAX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x04a53990u;
    maybe_hook(15u, c);
    setr(c, R::EDX, addr32(getr(c, R::ECX) + getr(c, R::ECX)*2u + 0x649b0831u));
    c.eip = 0x04a53997u;
    maybe_hook(16u, c);
    { u32 v_=getr(c, R::ECX); c.esp -= 4u; wr4(c, c.esp, v_); }
    c.eip = 0x04a53998u;
    maybe_hook(17u, c);
    { u32 a_=getr(c, R::EAX); u32 n_=0x00000001u; setr(c, R::EAX, shift_op(c, SK_ROL, a_, n_, 32)); }
    c.eip = 0x04a5399au;
    maybe_hook(18u, c);
    { u32 saved_cf_=c.eflags & F_CF; u32 a_=getr(c, R::EAX); setr(c, R::EAX, sub_op(c, a_, 1u, 0u, 32)); c.eflags=(c.eflags & ~F_CF)|saved_cf_; }
    c.eip = 0x04a5399bu;
    maybe_hook(19u, c);
    { u32 a_=getr(c, R::EAX), b_=0x34a8911eu; setr(c, R::EAX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x04a539a0u;
    maybe_hook(20u, c);
    { u32 a_=getr(c, R::EAX), b_=getr(c, R::ECX); setr(c, R::EAX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x04a539a2u;
    maybe_hook(21u, c);
    { u32 a_=getr(c, R::EDX), b_=getr(c, R::EDX); setr(c, R::EDX, bit_op(c, a_, b_, 32, BK_BTS)); }
    c.eip = 0x04a539a5u;
    maybe_hook(22u, c);
    { u32 a_=getr(c, R::ECX), b_=getr(c, R::EDX); setr(c, R::ECX, sub_op(c, a_, b_, (c.eflags & 1u), 32)); }
    c.eip = 0x04a539a7u;
    maybe_hook(23u, c);
    { u32 v_=rd4(c, c.esp); c.esp += 4u; setr(c, R::ECX, v_); }
    c.eip = 0x04a539a8u;
    maybe_hook(24u, c);
    setr(c, R::EAX, addr32(getr(c, R::EAX) + getr(c, R::ECX)*1u + 0xbc075094u));
    c.eip = 0x04a539afu;
    maybe_hook(25u, c);
    { c.esp -= 4u; wr4(c, c.esp, 0x04a539b4u); c.eip=0x04af8817u; }
    c.eip = 0x04af8817u;
    maybe_hook(26u, c);
    { u32 a_=getr(c, R::ECX), b_=getr(c, R::ECX); setr(c, R::ECX, bit_op(c, a_, b_, 32, BK_BT)); }
    c.eip = 0x04af881au;
    maybe_hook(27u, c);
    wr4(c, addr32(getr(c, R::ESP) + getr(c, R::ECX)*1u + 0x85e517d9u), getr(c, R::ECX));
    c.eip = 0x04af8821u;
    maybe_hook(28u, c);
    { u32 a_=getr(c, R::EAX); setr(c, R::EAX, (~a_) & 0xffffffffu); }
    c.eip = 0x04af8823u;
    maybe_hook(29u, c);
    { u32 a_=getr(c, R::ECX); u32 n_=0x000000b9u; setr(c, R::ECX, shift_op(c, SK_SAL, a_, n_, 32)); }
    c.eip = 0x04af8826u;
    maybe_hook(30u, c);
    { u32 v_=rd4(c, c.esp); c.esp += 4u; setr(c, R::EDX, v_); }
    c.eip = 0x04af8827u;
    maybe_hook(31u, c);
    { u32 a_=getr(c, R::CX), b_=getr(c, R::DX); setr(c, R::CX, mask(add_op(c, a_, b_, 0u, 16), 2)); }
    c.eip = 0x04af882au;
    maybe_hook(32u, c);
    setr(c, R::EAX, bswap32(getr(c, R::EAX)));
    c.eip = 0x04af882cu;
    maybe_hook(33u, c);
    { u32 a_=getr(c, R::EDX), b_=getr(c, R::EDX); setr(c, R::EDX, sub_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x04af882eu;
    maybe_hook(34u, c);
    { u32 a_=getr(c, R::CL), b_=0x000000b2u; setr(c, R::CL, mask(xor_op(c, a_, b_, 8), 1)); }
    c.eip = 0x04af8831u;
    maybe_hook(35u, c);
    setr(c, R::ECX, addr32(getr(c, R::ECX) + 0x311b449au));
    c.eip = 0x04af8837u;
    maybe_hook(36u, c);
    { u32 saved_cf_=c.eflags & F_CF; u32 a_=getr(c, R::EAX); setr(c, R::EAX, add_op(c, a_, 1u, 0u, 32)); c.eflags=(c.eflags & ~F_CF)|saved_cf_; }
    c.eip = 0x04af8838u;
    maybe_hook(37u, c);
    { u32 a_=getr(c, R::ECX), b_=getr(c, R::ECX); setr(c, R::ECX, bit_op(c, a_, b_, 32, BK_BTR)); }
    c.eip = 0x04af883bu;
    maybe_hook(38u, c);
    { u32 a_=getr(c, R::DX), b_=0x00000e8cu; setr(c, R::DX, mask(add_op(c, a_, b_, (c.eflags & 1u), 16), 2)); }
    c.eip = 0x04af8840u;
    maybe_hook(39u, c);
    setr(c, R::DL, mask(((c.eflags & F_PF) ? 0u : 1u), 1));
    c.eip = 0x04af8843u;
    maybe_hook(40u, c);
    { u32 a_=getr(c, R::EBX), b_=getr(c, R::EAX); setr(c, R::EBX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x04af8845u;
    maybe_hook(41u, c);
    { u32 a_=getr(c, R::EDX), b_=getr(c, R::EDX); setr(c, R::EDX, add_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x04af8847u;
    maybe_hook(42u, c);
    { u32 a_=getr(c, R::EBP), b_=getr(c, R::EAX); setr(c, R::EBP, add_op(c, a_, b_, (c.eflags & 1u), 32)); }
    c.eip = 0x04af8849u;
    maybe_hook(43u, c);
    setr(c, R::EAX, rd4(c, addr32(getr(c, R::ECX) + getr(c, R::ESI)*1u + 0x80e3d2d1u)));
    c.eip = 0x04af8850u;
    maybe_hook(44u, c);
    { u32 a_=getr(c, R::DL); u32 n_=0x00000082u; setr(c, R::DL, mask(shift_op(c, SK_SHR, a_, n_, 8), 1)); }
    c.eip = 0x04af8853u;
    maybe_hook(45u, c);
    setr(c, R::EDX, rd4(c, addr32(getr(c, R::EAX) + getr(c, R::EDX)*4u + 0xffff9000u)));
    c.eip = 0x04af885au;
    maybe_hook(46u, c);
    { u32 a_=getr(c, R::ECX), b_=0x1eb8be23u; setr(c, R::ECX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x04af8860u;
    maybe_hook(47u, c);
    wr4(c, addr32(getr(c, R::ESI) + getr(c, R::ECX)*1u + 0x9e5b6cf4u), getr(c, R::EDX));
    c.eip = 0x04af8867u;
    maybe_hook(48u, c);
    setr(c, R::EDI, addr32(getr(c, R::EDI) + getr(c, R::ECX)*1u + 0x9e5b6cf3u));
    c.eip = 0x04af886eu;
    maybe_hook(49u, c);
    setr(c, R::EDX, sx2(getr(c, R::CX)));
    c.eip = 0x04af8871u;
    maybe_hook(50u, c);
    { u32 a_=getr(c, R::DL), b_=0x0000002cu; setr(c, R::DL, mask(add_op(c, a_, b_, 0u, 8), 1)); }
    c.eip = 0x04af8874u;
    maybe_hook(51u, c);
    setr(c, R::EAX, getr(c, R::EDX));
    c.eip = 0x04af8876u;
    maybe_hook(52u, c);
    setr(c, R::EAX, rd1(c, addr32(getr(c, R::ECX) + getr(c, R::EDI)*1u + 0x9e5b6cf4u)));
    c.eip = 0x04af887eu;
    maybe_hook(53u, c);
    { u32 a_=getr(c, R::AL), b_=getr(c, R::BL); setr(c, R::AL, mask(xor_op(c, a_, b_, 8), 1)); }
    c.eip = 0x04af8880u;
    maybe_hook(54u, c);
    setr(c, R::EDX, addr32(getr(c, R::EDX) + getr(c, R::EDX)*8u + 0xcab12f22u));
    c.eip = 0x04af8887u;
    maybe_hook(55u, c);
    { u32 a_=getr(c, R::EDX), b_=getr(c, R::EDX); setr(c, R::EDX, add_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x04af8889u;
    maybe_hook(56u, c);
    { u32 a_=getr(c, R::AL); u32 n_=0x00000001u; setr(c, R::AL, mask(shift_op(c, SK_ROR, a_, n_, 8), 1)); }
    c.eip = 0x04af888bu;
    maybe_hook(57u, c);
    c.eip=0x04ad3f62u;
    c.eip = 0x04ad3f62u;
    maybe_hook(58u, c);
    c.eip=0x04973403u;
    c.eip = 0x04973403u;
    maybe_hook(59u, c);
    { u32 a_=getr(c, R::AL); setr(c, R::AL, mask((~a_) & 0x000000ffu, 1)); }
    c.eip = 0x04973405u;
    maybe_hook(60u, c);
    { u32 v_=getr(c, R::ECX); c.esp -= 4u; wr4(c, c.esp, v_); }
    c.eip = 0x04973406u;
    maybe_hook(61u, c);
    c.eip=0x04ab1b3fu;
    c.eip = 0x04ab1b3fu;
    maybe_hook(62u, c);
    { u32 a_=getr(c, R::CL); u32 n_=0x00000086u; setr(c, R::CL, mask(shift_op(c, SK_SHL, a_, n_, 8), 1)); }
    c.eip = 0x04ab1b42u;
    maybe_hook(63u, c);
    { u32 a_=getr(c, R::AL), b_=0x00000096u; setr(c, R::AL, mask(add_op(c, a_, b_, (c.eflags & 1u), 8), 1)); }
    c.eip = 0x04ab1b44u;
    maybe_hook(64u, c);
    { u32 v_=rd4(c, c.esp); c.esp += 4u; setr(c, R::EDX, v_); }
    c.eip = 0x04ab1b45u;
    maybe_hook(65u, c);
    { u32 a_=getr(c, R::AL); u32 n_=0x00000001u; setr(c, R::AL, mask(shift_op(c, SK_ROL, a_, n_, 8), 1)); }
    c.eip = 0x04ab1b47u;
    maybe_hook(66u, c);
    { u32 a_=getr(c, R::BL), b_=getr(c, R::AL); setr(c, R::BL, mask(xor_op(c, a_, b_, 8), 1)); }
    c.eip = 0x04ab1b49u;
    maybe_hook(67u, c);
    setr(c, R::EDX, rd4(c, addr32(getr(c, R::ESI) + 0x00000000u)));
    c.eip = 0x04ab1b4bu;
    maybe_hook(68u, c);
    setr(c, R::ECX, 0xae0bdd13u);
    c.eip = 0x04ab1b50u;
    maybe_hook(69u, c);
    setr(c, R::ECX, rd4(c, addr32(getr(c, R::ESI) + 0x00000004u)));
    c.eip = 0x04ab1b54u;
    maybe_hook(70u, c);
    { c.esp -= 4u; wr4(c, c.esp, 0x04ab1b59u); c.eip=0x04a2d0e2u; }
    c.eip = 0x04a2d0e2u;
    maybe_hook(71u, c);
    wr4(c, addr32(getr(c, R::ESP) + 0x00000000u), 0x4b2e6c0eu);
    c.eip = 0x04a2d0eau;
    maybe_hook(72u, c);
    c.eip=0x04bb9f22u;
    c.eip = 0x04bb9f22u;
    maybe_hook(73u, c);
    { u32 a_=getr(c, R::ESI), b_=0x00000004u; setr(c, R::ESI, add_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x04bb9f28u;
    maybe_hook(74u, c);
    { u32 a_=rd4(c, addr32(getr(c, R::ESP) + 0x00000000u)); wr4(c, addr32(getr(c, R::ESP) + 0x00000000u), sub_op(c, 0u, a_, 0u, 32)); }
    c.eip = 0x04bb9f2cu;
    maybe_hook(75u, c);
                                                                 c.eip=0x0498eff0u;
    c.eip = 0x0498eff0u;
    maybe_hook(76u, c);
    { u32 a_=getr(c, R::EDX), b_=getr(c, R::ECX); setr(c, R::EDX, add_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x0498eff2u;
    maybe_hook(77u, c);
    { c.esp -= 4u; wr4(c, c.esp, 0x0498eff7u); c.eip=0x0495592au; }
    c.eip = 0x0495592au;
    maybe_hook(78u, c);
    wr4(c, addr32(getr(c, R::ESI) + 0x00000000u), getr(c, R::EDX));
    c.eip = 0x0495592cu;
    maybe_hook(79u, c);
    wr4(c, addr32(getr(c, R::ESP) + 0x00000000u), 0x319a821au);
    c.eip = 0x04955934u;
    maybe_hook(80u, c);
    { u32 a_=rd4(c, addr32(getr(c, R::ESP) + 0x00000004u)); wr4(c, addr32(getr(c, R::ESP) + 0x00000004u), sub_op(c, 0u, a_, 0u, 32)); }
    c.eip = 0x04955938u;
    maybe_hook(81u, c);
    { u32 saved_cf_=c.eflags & F_CF; u32 a_=rd4(c, addr32(getr(c, R::ESP) + 0x00000001u)); wr4(c, addr32(getr(c, R::ESP) + 0x00000001u), sub_op(c, a_, 1u, 0u, 32)); c.eflags=(c.eflags & ~F_CF)|saved_cf_; }
    c.eip = 0x0495593cu;
    maybe_hook(82u, c);
    { u32 a_=getr(c, R::EAX), b_=0x00000000u; setr(c, R::EAX, sub_op(c, a_, b_, (c.eflags & 1u), 32)); }
    c.eip = 0x04955941u;
    maybe_hook(83u, c);
    { c.esp -= 4u; wr4(c, c.esp, 0x04955946u); c.eip=0x04a369a0u; }
    c.eip = 0x04a369a0u;
    maybe_hook(84u, c);
    { c.esp -= 4u; wr4(c, c.esp, 0x04a369a5u); c.eip=0x04c2a255u; }
    c.eip = 0x04c2a255u;
    maybe_hook(85u, c);
    { c.esp -= 4u; wr4(c, c.esp, 0x04c2a25au); c.eip=0x04aee4c5u; }
    c.eip = 0x04aee4c5u;
    maybe_hook(86u, c);
    setr(c, R::ESP, addr32(getr(c, R::ESP) + 0x00000014u));
    c.eip = 0x04aee4c9u;
    maybe_hook(87u, c);
                                                                 c.eip=0x04ab1b49u;
    c.eip = 0x04aee4cfu;
    maybe_hook(88u, c);
    setr(c, R::EAX, 0xd3965719u);
    c.eip = 0x04aee4d4u;
    maybe_hook(89u, c);
    { u32 a_=getr(c, R::AX), b_=0x0000c8bau; setr(c, R::AX, mask(add_op(c, a_, b_, 0u, 16), 2)); }
    c.eip = 0x04aee4d8u;
    maybe_hook(90u, c);
    c.eip=getr(c, R::EBP);
    c.eip = 0x047a8e96u;
    maybe_hook(91u, c);
    setr(c, R::ECX, 0x6919e7b3u);
    c.eip = 0x047a8e9bu;
    maybe_hook(92u, c);
    setr(c, R::EDX, getr(c, R::ESI));
    c.eip = 0x047a8e9du;
    maybe_hook(93u, c);
    wr4(c, addr32(getr(c, R::ESI) + getr(c, R::ECX)*1u + 0x96e61849u), getr(c, R::EDX));
    c.eip = 0x047a8ea4u;
    maybe_hook(94u, c);
    setr(c, R::ECX, bswap32(getr(c, R::ECX)));
    c.eip = 0x047a8ea6u;
    maybe_hook(95u, c);
    { u32 v_=getr(c, R::ECX); c.esp -= 4u; wr4(c, c.esp, v_); }
    c.eip = 0x047a8ea7u;
    maybe_hook(96u, c);
    { u32 a_=getr(c, R::ECX); u32 n_=0x00000075u; setr(c, R::ECX, shift_op(c, SK_SHR, a_, n_, 32)); }
    c.eip = 0x047a8eaau;
    maybe_hook(97u, c);
    setr(c, R::EAX, rd4(c, addr32(getr(c, R::EDI) + getr(c, R::ECX)*4u + 0xffffe980u)));
    c.eip = 0x047a8eb1u;
    maybe_hook(98u, c);
                                                                  c.eip=0x04af7d0cu;
    c.eip = 0x047a8eb7u;
    maybe_hook(99u, c);
    { u32 v_=getr(c, R::ECX); c.esp -= 4u; wr4(c, c.esp, v_); }
    c.eip = 0x047a8eb8u;
    maybe_hook(100u, c);
    { u32 a_=getr(c, R::ECX), b_=getr(c, R::ECX); setr(c, R::ECX, bit_op(c, a_, b_, 32, BK_BT)); }
    c.eip = 0x047a8ebbu;
    maybe_hook(101u, c);
    { u32 a_=getr(c, R::EAX), b_=getr(c, R::EBX); setr(c, R::EAX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x047a8ebdu;
    maybe_hook(102u, c);
    setr(c, R::EDX, sx1(getr(c, R::CL)));
    c.eip = 0x047a8ec0u;
    maybe_hook(103u, c);
    { u32 a_=rd2(c, addr32(getr(c, R::ESP) + getr(c, R::ECX)*8u + 0xffffd308u)); u32 n_=0x000000c1u; wr2(c, addr32(getr(c, R::ESP) + getr(c, R::ECX)*8u + 0xffffd308u), shift_op(c, SK_ROL, a_, n_, 16)); }
    c.eip = 0x047a8ec9u;
    maybe_hook(104u, c);
    { u32 saved_cf_=c.eflags & F_CF; u32 a_=rd4(c, addr32(getr(c, R::ESP) + getr(c, R::ECX)*1u + 0xfffffa63u)); wr4(c, addr32(getr(c, R::ESP) + getr(c, R::ECX)*1u + 0xfffffa63u), sub_op(c, a_, 1u, 0u, 32)); c.eflags=(c.eflags & ~F_CF)|saved_cf_; }
    c.eip = 0x047a8ed0u;
    maybe_hook(105u, c);
    { u32 saved_cf_=c.eflags & F_CF; u32 a_=getr(c, R::EAX); setr(c, R::EAX, add_op(c, a_, 1u, 0u, 32)); c.eflags=(c.eflags & ~F_CF)|saved_cf_; }
    c.eip = 0x047a8ed1u;
    maybe_hook(106u, c);
    { u32 a_=getr(c, R::EAX); u32 n_=0x00000002u; setr(c, R::EAX, shift_op(c, SK_ROL, a_, n_, 32)); }
    c.eip = 0x047a8ed4u;
    maybe_hook(107u, c);
    { u32 a_=getr(c, R::ECX), b_=0x821ee437u; setr(c, R::ECX, or_op(c, a_, b_, 32)); }
    c.eip = 0x047a8edau;
    maybe_hook(108u, c);
    { u32 a_=getr(c, R::EAX), b_=0x809d2d8bu; setr(c, R::EAX, sub_op(c, a_, b_, (c.eflags & 1u), 32)); }
    c.eip = 0x047a8edfu;
    maybe_hook(109u, c);
    { u32 a_=rd4(c, addr32(getr(c, R::ESP) + 0x00000004u)); u32 n_=0x000000b8u; wr4(c, addr32(getr(c, R::ESP) + 0x00000004u), shift_op(c, SK_SHR, a_, n_, 32)); }
    c.eip = 0x047a8ee4u;
    maybe_hook(110u, c);
    { u32 a_=getr(c, R::EAX); setr(c, R::EAX, sub_op(c, 0u, a_, 0u, 32)); }
    c.eip = 0x047a8ee6u;
    maybe_hook(111u, c);
    { u32 a_=rd4(c, addr32(getr(c, R::ESP) + 0x00000002u)), b_=getr(c, R::EDX); wr4(c, addr32(getr(c, R::ESP) + 0x00000002u), b_); setr(c, R::EDX, a_); }
    c.eip = 0x047a8eeau;
    maybe_hook(112u, c);
    { u32 a_=getr(c, R::EDX), b_=getr(c, R::EDX); setr(c, R::EDX, and_op(c, a_, b_, 32)); }
    c.eip = 0x047a8eecu;
    maybe_hook(113u, c);
    { u32 a_=getr(c, R::EBX), b_=getr(c, R::EAX); setr(c, R::EBX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x047a8eeeu;
    maybe_hook(114u, c);
    { u32 a_=rd4(c, addr32(getr(c, R::ESP) + getr(c, R::EDX)*1u + 0xff4c0005u)); u32 n_=getr(c, R::CL); wr4(c, addr32(getr(c, R::ESP) + getr(c, R::EDX)*1u + 0xff4c0005u), shift_op(c, SK_ROL, a_, n_, 32)); }
    c.eip = 0x047a8ef5u;
    maybe_hook(115u, c);
    { u32 a_=getr(c, R::DX); u32 n_=0x00000029u; setr(c, R::DX, mask(shift_op(c, SK_SHL, a_, n_, 16), 2)); }
    c.eip = 0x047a8ef9u;
    maybe_hook(116u, c);
    { u32 a_=getr(c, R::EBP), b_=getr(c, R::EAX); setr(c, R::EBP, add_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x047a8efbu;
    maybe_hook(117u, c);
    { u32 a_=rd2(c, addr32(getr(c, R::ESP) + getr(c, R::EDX)*1u + 0xff4c0204u)), b_=0x00005533u; wr2(c, addr32(getr(c, R::ESP) + getr(c, R::EDX)*1u + 0xff4c0204u), add_op(c, a_, b_, 0u, 16)); }
    c.eip = 0x047a8f05u;
    maybe_hook(118u, c);
    setr(c, R::ECX, rd4(c, addr32(getr(c, R::EDI) + getr(c, R::EDX)*2u + 0xfe9803f8u)));
    c.eip = 0x047a8f0cu;
    maybe_hook(119u, c);
    setr(c, R::EDI, addr32(getr(c, R::EDI) + getr(c, R::EDX)*2u + 0xfe9803f8u));
    c.eip = 0x047a8f13u;
    maybe_hook(120u, c);
    { u32 a_=getr(c, R::ECX), b_=getr(c, R::EBX); setr(c, R::ECX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x047a8f15u;
    maybe_hook(121u, c);
    { u32 a_=getr(c, R::ECX), b_=0xf5245730u; setr(c, R::ECX, add_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x047a8f1bu;
    maybe_hook(122u, c);
    { u32 a_=getr(c, R::ECX); u32 n_=0x00000001u; setr(c, R::ECX, shift_op(c, SK_ROL, a_, n_, 32)); }
    c.eip = 0x047a8f1du;
    maybe_hook(123u, c);
    { u32 a_=getr(c, R::EDX); setr(c, R::EDX, sub_op(c, 0u, a_, 0u, 32)); }
    c.eip = 0x047a8f1fu;
    maybe_hook(124u, c);
    setr(c, R::ECX, bswap32(getr(c, R::ECX)));
    c.eip = 0x047a8f21u;
    maybe_hook(125u, c);
    setr(c, R::EAX, 0xdc1864a9u);
    c.eip = 0x047a8f26u;
    maybe_hook(126u, c);
    setr(c, R::EDX, (c.edx & 0xffff0000u) | ((getr(c, R::AX) & 0x8000u) ? 0xffffu : 0u));
    c.eip = 0x047a8f28u;
    maybe_hook(127u, c);
    { u32 saved_cf_=c.eflags & F_CF; u32 a_=getr(c, R::ECX); setr(c, R::ECX, sub_op(c, a_, 1u, 0u, 32)); c.eflags=(c.eflags & ~F_CF)|saved_cf_; }
    c.eip = 0x047a8f29u;
    maybe_hook(128u, c);
    setr(c, R::EAX, addr32(getr(c, R::EAX)*8u + 0x230bfcbdu));
    c.eip = 0x047a8f30u;
    maybe_hook(129u, c);
    c.eip=0x04ac283fu;
    c.eip = 0x04ac283fu;
    maybe_hook(130u, c);
    { u32 a_=getr(c, R::DX); u32 n_=0x00000002u; setr(c, R::DX, mask(shift_op(c, SK_ROL, a_, n_, 16), 2)); }
    c.eip = 0x04ac2843u;
    maybe_hook(131u, c);
    { u32 a_=getr(c, R::ECX), b_=0x967ab785u; setr(c, R::ECX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x04ac2849u;
    maybe_hook(132u, c);
    { u32 a_=getr(c, R::ECX), b_=getr(c, R::EDX); setr(c, R::ECX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x04ac284bu;
    maybe_hook(133u, c);
    setr(c, R::EAX, sx2(getr(c, R::AX)));
    c.eip = 0x04ac284cu;
    maybe_hook(134u, c);
    { u32 a_=getr(c, R::AL); setr(c, R::AL, mask(sub_op(c, 0u, a_, 0u, 8), 1)); }
    c.eip = 0x04ac284eu;
    maybe_hook(135u, c);
    { u32 saved_cf_=c.eflags & F_CF; u32 a_=rd1(c, addr32(getr(c, R::ESP) + getr(c, R::EAX)*1u + 0xffffdd08u)); wr1(c, addr32(getr(c, R::ESP) + getr(c, R::EAX)*1u + 0xffffdd08u), sub_op(c, a_, 1u, 0u, 8)); c.eflags=(c.eflags & ~F_CF)|saved_cf_; }
    c.eip = 0x04ac2855u;
    maybe_hook(136u, c);
    { u32 a_=getr(c, R::ECX); setr(c, R::ECX, sub_op(c, 0u, a_, 0u, 32)); }
    c.eip = 0x04ac2857u;
    maybe_hook(137u, c);
    { u32 a_=rd4(c, addr32(getr(c, R::ESP) + getr(c, R::EAX)*2u + 0xffffba0eu)), b_=getr(c, R::EDX); wr4(c, addr32(getr(c, R::ESP) + getr(c, R::EAX)*2u + 0xffffba0eu), add_op(c, a_, b_, 0u, 32)); }
    c.eip = 0x04ac285eu;
    maybe_hook(138u, c);
    { u32 a_=getr(c, R::DL); u32 n_=0x00000065u; setr(c, R::DL, mask(shift_op(c, SK_ROL, a_, n_, 8), 1)); }
    c.eip = 0x04ac2861u;
    maybe_hook(139u, c);
    { u32 a_=getr(c, R::EDX), b_=rd4(c, addr32(getr(c, R::ESP) + getr(c, R::EAX)*1u + 0xffffdd06u)); setr(c, R::EDX, or_op(c, a_, b_, 32)); }
    c.eip = 0x04ac2868u;
    maybe_hook(140u, c);
    { u32 a_=getr(c, R::EBX), b_=getr(c, R::ECX); setr(c, R::EBX, xor_op(c, a_, b_, 32)); }
    c.eip = 0x04ac286au;
    maybe_hook(141u, c);
    wr4(c, addr32(getr(c, R::ESI) + getr(c, R::EAX)*2u + 0xffffba02u), getr(c, R::ECX));
    c.eip = 0x04ac2871u;
    maybe_hook(142u, c);
    setr(c, R::ESI, addr32(getr(c, R::ESI) + getr(c, R::EAX)*1u + 0xffffdcfdu));
    c.eip = 0x04ac2878u;
    maybe_hook(143u, c);
    { u32 a_=getr(c, R::AX), b_=getr(c, R::DX); u32 s_=add_op(c, a_, b_, 0u, 16); setr(c, R::DX, mask(a_, 2)); setr(c, R::AX, mask(s_, 2)); }
    c.eip = 0x04ac287cu;
    maybe_hook(144u, c);
    { u32 v_=rd4(c, c.esp); c.esp += 4u; setr(c, R::EDX, v_); }
    c.eip = 0x04ac287du;
    maybe_hook(145u, c);
    { u32 v_=rd4(c, c.esp); c.esp += 4u; setr(c, R::ECX, v_); }
    c.eip = 0x04ac287eu;
    maybe_hook(146u, c);
                                                                   c.eip=0x04a4a13bu;
    c.eip = 0x04a4a13bu;
    maybe_hook(147u, c);
    setr(c, R::ECX, 0x91377694u);
    c.eip = 0x04a4a140u;
    maybe_hook(148u, c);
    { u32 a_=getr(c, R::ECX); u32 n_=0x000000bbu; setr(c, R::ECX, shift_op(c, SK_SAL, a_, n_, 32)); }
    c.eip = 0x04a4a143u;
    maybe_hook(149u, c);
    { u32 a_=getr(c, R::ECX); setr(c, R::ECX, (~a_) & 0xffffffffu); }
    c.eip = 0x04a4a145u;
    maybe_hook(150u, c);
    setr(c, R::ECX, addr32(getr(c, R::ESP) + getr(c, R::ECX)*1u + 0xa0000095u));
    c.eip = 0x04a4a14cu;
    maybe_hook(151u, c);
    { u32 a_=getr(c, R::ESI), b_=getr(c, R::ECX); (void)sub_op(c, a_, b_, 0u, 32); }
    c.eip = 0x04a4a14eu;
    maybe_hook(152u, c);
    { c.esp -= 4u; wr4(c, c.esp, 0x04a4a153u); c.eip=0x0490f121u; }
    c.eip = 0x0490f121u;
    maybe_hook(153u, c);
    setr(c, R::ESP, addr32(getr(c, R::ESP) + 0x00000004u));
    c.eip = 0x0490f125u;
    maybe_hook(154u, c);
                                                                                          c.eip=0x04a4fee5u;
    c.eip = 0x04a4fee5u;
    maybe_hook(155u, c);
    setr(c, R::EDX, 0x152c1b2du);
    c.eip = 0x04a4feeau;
    maybe_hook(156u, c);
    setr(c, R::ECX, getr(c, R::DL));
    c.eip = 0x04a4feedu;
    maybe_hook(157u, c);
    c.eip=getr(c, R::EBP);
    c.eip = 0x04a4feedu;
    maybe_hook(158u, c);
