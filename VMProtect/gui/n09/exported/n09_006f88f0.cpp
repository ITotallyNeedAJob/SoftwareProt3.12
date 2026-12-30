n09_any N09_REC_006F88F0(...);
void N09_006F88F0(undefined4 param_1)
{
  code *pcVar1;
  char cVar2;
  char *pcVar3;
  int iVar4;
  int *piVar5;
  char *pcVar6;
  uint uVar7;
  uint uVar8;
  int *unaff_FS_OFFSET;
  bool bVar9;
  undefined4 uStack_cc;
  undefined1 auStack_c8 [16];
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined1 auStack_b0 [16];
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined1 uStack_94;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined1 uStack_7c;
  undefined4 uStack_7a;
  undefined1 uStack_74;
  undefined4 uStack_64;
  undefined4 uStack_60;
  uint auStack_5c [4];
  undefined4 uStack_4c;
  uint uStack_48;
  uint auStack_44 [4];
  undefined4 uStack_34;
  uint uStack_30;
  uint auStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [2];
  undefined4 uStack_8;
  uStack_8 = 0xffffffff;
  aiStack_10[1] = 0x11d8f31;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  func_0x01108de0(param_1,1,0x147fca8,uStack_14);
  pcVar3 = (char *)func_0x01108c10(param_1,2,0);
  uStack_34 = 0;
  uStack_30 = 0xf;
  auStack_44[0] = auStack_44[0] & 0xffffff00;
  pcVar6 = pcVar3;
  do {
    cVar2 = *pcVar6;
    pcVar6 = pcVar6 + 1;
  } while (cVar2 != '\0');
  func_0x007cc5c0(pcVar3,(int)pcVar6 - (int)(pcVar3 + 1));
  uStack_cc = 0;
  uStack_b8 = 0;
  uStack_b4 = 0xf;
  auStack_c8[0] = 0;
  uStack_a0 = 0;
  uStack_9c = 0xf;
  auStack_b0[0] = 0;
  uStack_98 = 0;
  uStack_84 = 0;
  uStack_80 = 0xf;
  uStack_94 = 0;
  uStack_7c = 0;
  uStack_7a = 0;
  uStack_64 = 0;
  uStack_60 = 0xf;
  uStack_74 = 0;
  uStack_8._0_1_ = 1;
  uStack_8._1_3_ = 0;
  cVar2 = func_0x00e519c0(auStack_44,&uStack_cc);
  bVar9 = cVar2 == '\0';
  if (bVar9) {
    iVar4 = 0;
  }
  else {
    uStack_4c = 0;
    uStack_48 = 0xf;
    auStack_5c[0] = auStack_5c[0] & 0xffffff00;
    func_0x007cc5c0(0x11fbcd4,0);
    uStack_8 = CONCAT31(uStack_8._1_3_,2);
    uStack_1c = 0;
    uStack_18 = 0xf;
    auStack_2c[0] = auStack_2c[0] & 0xffffff00;
    func_0x007cc5c0(0x11fbcd4,0);
    uStack_8._0_1_ = 3;
    uStack_8._1_3_ = 0;
    iVar4 = func_0x00e4f850(0,auStack_c8,auStack_b0,auStack_2c,auStack_5c,auStack_44,0);
  }
  if (!bVar9) {
    if (uStack_18 < 0x10) {
code_r0x00eb8ae8:
      uStack_1c = 0;
      uStack_18 = 0xf;
      auStack_2c[0] = auStack_2c[0] & 0xffffff00;
      goto code_r0x00eb8afa;
    }
    uVar8 = uStack_18 + 1;
    uVar7 = auStack_2c[0];
    if (uVar8 < 0x1000) {
code_r0x00eb8ade:
      func_0x0114033a(uVar7,uVar8);
      goto code_r0x00eb8ae8;
    }
    uVar7 = *(uint *)(auStack_2c[0] - 4);
    uVar8 = uStack_18 + 0x24;
    if ((auStack_2c[0] - uVar7) - 4 < 0x20) goto code_r0x00eb8ade;
    func_0x01146f18();
code_r0x00eb8bc8:
    func_0x01146f18();
code_r0x00eb8bcd:
    func_0x01146f18();
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
code_r0x00eb8afa:
  if ((!bVar9) && (0xf < uStack_48)) {
    uVar8 = uStack_48 + 1;
    uVar7 = auStack_5c[0];
    if (0xfff < uVar8) {
      uVar7 = *(uint *)(auStack_5c[0] - 4);
      uVar8 = uStack_48 + 0x24;
      if (0x1f < (auStack_5c[0] - uVar7) - 4) goto code_r0x00eb8bc8;
    }
    func_0x0114033a(uVar7,uVar8);
  }
  if (iVar4 == 0) {
    func_0x011079c0(param_1);
  }
  else {
    piVar5 = (int *)func_0x011076d0(param_1,4);
    *piVar5 = iVar4;
    func_0x01107270(param_1,0xfff0b9d8,0x147e880);
    func_0x01107fb0(param_1,0xfffffffe);
  }
  func_0x007dc630();
  if (0xf < uStack_30) {
    uVar8 = uStack_30 + 1;
    uVar7 = auStack_44[0];
    if (0xfff < uVar8) {
      uVar7 = *(uint *)(auStack_44[0] - 4);
      uVar8 = uStack_30 + 0x24;
      if (0x1f < (auStack_44[0] - uVar7) - 4) goto code_r0x00eb8bcd;
    }
    func_0x0114033a(uVar7,uVar8);
  }
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
