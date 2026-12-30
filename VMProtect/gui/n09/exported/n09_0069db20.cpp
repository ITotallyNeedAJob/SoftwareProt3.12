n09_any N09_REC_0069DB20(...);
void __fastcall N09_0069DB20(int param_1)
{
  short sVar1;
  short *psVar2;
  code *pcVar3;
  char cVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  short *psVar9;
  undefined4 *puVar10;
  uint uVar11;
  uint uVar12;
  undefined4 *puVar13;
  int *unaff_FS_OFFSET;
  uint uStack_64;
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
  aiStack_10[1] = 0x11d188b;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  func_0x010f1630(0x147eb48,*(undefined4 *)(param_1 + 0xc),uStack_14);
  uStack_34 = 0;
  uStack_30 = 0xf;
  auStack_44[0] = auStack_44[0] & 0xffffff00;
  func_0x007cc5c0(0x147eb70,0x11);
  uStack_8 = 0;
  func_0x010f15b0(auStack_44,param_1 + 0x28);
  uStack_8 = 0xffffffff;
  if (0xf < uStack_30) {
    uVar11 = uStack_30 + 1;
    uVar12 = auStack_44[0];
    if (0xfff < uVar11) {
      uVar12 = *(uint *)(auStack_44[0] - 4);
      uVar11 = uStack_30 + 0x24;
      if (0x1f < (auStack_44[0] - uVar12) - 4) {
code_r0x00e5de24:
        func_0x01146f18();
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
    }
    func_0x0114033a(uVar12,uVar11);
  }
  iVar5 = func_0x010f05f0(0x147ebe8);
  if (iVar5 == 0) {
    iVar5 = func_0x0114030a(0x8c);
    uStack_8 = 1;
    if (iVar5 == 0) {
      uVar6 = 0;
    }
    else {
      uVar6 = func_0x010eeb40(0x147ebe8);
    }
    uStack_8 = 0xffffffff;
    func_0x010f0680(uVar6);
  }
  else {
    func_0x010ef1b0();
  }
  puVar13 = (undefined4 *)(param_1 + 0x40);
  uStack_64 = 0;
  do {
    psVar2 = *(short **)(uStack_64 * 4 + 0x25c6d08);
    uStack_1c = 0;
    uStack_18 = 7;
    auStack_2c[0] = auStack_2c[0] & 0xffff0000;
    psVar9 = psVar2;
    do {
      sVar1 = *psVar9;
      psVar9 = psVar9 + 1;
    } while (sVar1 != 0);
    func_0x00e4ffd0(psVar2,(int)psVar9 - (int)(psVar2 + 1) >> 1);
    uStack_8 = 2;
    puVar7 = (undefined4 *)func_0x00e80ae0(auStack_5c,auStack_2c);
    puVar8 = puVar7;
    if (0xf < (uint)puVar7[5]) {
      puVar8 = (undefined4 *)*puVar7;
    }
    puVar10 = puVar13;
    if (0xf < (uint)puVar13[5]) {
      puVar10 = (undefined4 *)*puVar13;
    }
    cVar4 = func_0x00804a80(puVar10,puVar13[4],puVar8,puVar7[4]);
    if (0xf < uStack_48) {
      uVar11 = uStack_48 + 1;
      uVar12 = auStack_5c[0];
      if (0xfff < uVar11) {
        uVar12 = *(uint *)(auStack_5c[0] - 4);
        uVar11 = uStack_48 + 0x24;
        if (0x1f < (auStack_5c[0] - uVar12) - 4) goto code_r0x00e5de24;
      }
      func_0x0114033a(uVar12,uVar11);
    }
    uStack_4c = 0;
    uStack_48 = 0xf;
    auStack_5c[0] = auStack_5c[0] & 0xffffff00;
    uStack_8 = 0xffffffff;
    if (7 < uStack_18) {
      uVar12 = uStack_18 * 2 + 2;
      uVar11 = auStack_2c[0];
      if (0xfff < uVar12) {
        uVar11 = *(uint *)(auStack_2c[0] - 4);
        uVar12 = uStack_18 * 2 + 0x25;
        if (0x1f < (auStack_2c[0] - uVar11) - 4) goto code_r0x00e5de24;
      }
      func_0x0114033a(uVar11,uVar12);
    }
    uStack_1c = 0;
    uStack_18 = 7;
    auStack_2c[0] = auStack_2c[0] & 0xffff0000;
    if (cVar4 == '\0') {
      iVar5 = func_0x0114030a(0x8c);
      uStack_8 = 3;
      if (iVar5 == 0) {
        uVar6 = 0;
      }
      else {
        uVar6 = func_0x010eeb40(0x147ebf4);
      }
      uStack_8 = 0xffffffff;
      func_0x010f0680(uVar6);
      func_0x010f1630(0x147ea78,uStack_64);
      puVar8 = (undefined4 *)func_0x0114030a(0x44);
      uStack_8 = 4;
      if (puVar8 == (undefined4 *)0x0) {
        puVar8 = (undefined4 *)0x0;
      }
      else {
        func_0x010eec50(4);
        uStack_8 = CONCAT31(uStack_8._1_3_,5);
        *puVar8 = 0x147e7b4;
        if (puVar8 + 8 != puVar13) {
          puVar7 = puVar13;
          if (0xf < (uint)puVar13[5]) {
            puVar7 = (undefined4 *)*puVar13;
          }
          func_0x007cc5c0(puVar7,puVar13[4]);
        }
        *(undefined1 *)(puVar8 + 0x10) = 0;
      }
      uStack_8 = 0xffffffff;
      func_0x010f0680(puVar8);
    }
    uStack_64 = uStack_64 + 1;
    puVar13 = puVar13 + 6;
    if (4 < uStack_64) {
      *unaff_FS_OFFSET = aiStack_10[0];
      func_0x01140356();
      return;
    }
  } while( true );
}
