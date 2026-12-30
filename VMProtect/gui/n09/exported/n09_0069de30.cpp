n09_any N09_0069DB20(...);
n09_any N09_REC_0069DE30(...);
void __thiscall N09_0069DE30(int param_1,undefined4 param_2)
{
  code *pcVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int *unaff_FS_OFFSET;
  undefined1 auStack_68 [12];
  undefined1 auStack_5c [12];
  int iStack_50;
  undefined4 uStack_4c;
  int iStack_48;
  uint auStack_44 [4];
  undefined4 uStack_34;
  uint uStack_30;
  uint auStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [2];
  n09_u32 iStack_8;
  iStack_8 = 0xffffffff;
  aiStack_10[1] = 0x11d18e4;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  uStack_4c = param_2;
  iVar2 = func_0x010f05f0(0x147efd8,uStack_14);
  iStack_48 = iVar2;
  if (iVar2 == 0) {
    iStack_48 = func_0x0114030a(0x8c);
    if (iStack_48 == 0) {
      iStack_8 = 0xffffffff;
      iStack_48 = 0;
      func_0x010f0680(0);
    }
    else {
      iStack_8 = iVar2;
      iStack_48 = func_0x010eeb40(0x147efd8);
      iStack_8 = 0xffffffff;
      func_0x010f0680(iStack_48);
    }
  }
  else {
    func_0x010ef1b0();
  }
  uVar6 = 0;
  if (*(int *)(param_1 + 8) - *(int *)(param_1 + 4) >> 2 != 0) {
    do {
      iStack_50 = func_0x0114030a(0x8c);
      iStack_8 = 1;
      if (iStack_50 == 0) {
        uVar3 = 0;
      }
      else {
        uVar3 = func_0x010eeb40(0x147efe4);
      }
      iStack_8 = 0xffffffff;
      func_0x010f0680(uVar3);
      uStack_34 = 0;
      uStack_30 = 0xf;
      auStack_44[0] = auStack_44[0] & 0xffffff00;
      func_0x007cc5c0(0x147ea7c,4);
      iStack_8 = 2;
      if ((uint)(*(int *)(param_1 + 8) - *(int *)(param_1 + 4) >> 2) <= uVar6) {
        func_0x007d15d0(0x11fafe0);
        func_0x01142788(auStack_68,0x2575834);
code_r0x00e5e06a:
        func_0x01146f18();
code_r0x00e5e06f:
        func_0x007d15d0(0x11fafe0);
        func_0x01142788(auStack_5c,0x2575834);
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
      func_0x007d9710(*(int *)(*(int *)(param_1 + 4) + uVar6 * 4) + 0x10);
      iStack_8._0_1_ = 3;
      func_0x010f15b0(auStack_44,auStack_2c);
      iStack_8 = CONCAT31(iStack_8._1_3_,2);
      if (0xf < uStack_18) {
        uVar5 = uStack_18 + 1;
        uVar4 = auStack_2c[0];
        if (0xfff < uVar5) {
          uVar4 = *(uint *)(auStack_2c[0] - 4);
          uVar5 = uStack_18 + 0x24;
          if (0x1f < (auStack_2c[0] - uVar4) - 4) goto code_r0x00e5e06a;
        }
        func_0x0114033a(uVar4,uVar5);
      }
      uStack_1c = 0;
      uStack_18 = 0xf;
      auStack_2c[0] = auStack_2c[0] & 0xffffff00;
      iStack_8 = 0xffffffff;
      if (0xf < uStack_30) {
        uVar5 = uStack_30 + 1;
        uVar4 = auStack_44[0];
        if (0xfff < uVar5) {
          uVar4 = *(uint *)(auStack_44[0] - 4);
          uVar5 = uStack_30 + 0x24;
          if (0x1f < (auStack_44[0] - uVar4) - 4) goto code_r0x00e5e06a;
        }
        func_0x0114033a(uVar4,uVar5);
      }
      if ((uint)(*(int *)(param_1 + 8) - *(int *)(param_1 + 4) >> 2) <= uVar6)
      goto code_r0x00e5e06f;
      N09_0069DB20(uVar3);
      uVar6 = uVar6 + 1;
    } while (uVar6 < (uint)(*(int *)(param_1 + 8) - *(int *)(param_1 + 4) >> 2));
  }
  func_0x00ec5eb0();
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
