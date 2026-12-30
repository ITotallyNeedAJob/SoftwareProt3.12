n09_any N09_0068DD90(...);
n09_any N09_REC_0068E0F0(...);
void N09_0068E0F0(char *param_1)
{
  char cVar1;
  code *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  char *pcVar5;
  uint uVar6;
  uint uVar7;
  undefined4 *puVar8;
  int *unaff_FS_OFFSET;
  undefined4 *puStack_5c;
  undefined4 *puStack_58;
  undefined4 *puStack_50;
  int *piStack_4c;
  undefined1 auStack_48 [4];
  int iStack_44;
  uint uStack_30;
  uint auStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [2];
  undefined4 uStack_8;
  uStack_8 = 0xffffffff;
  aiStack_10[1] = 0x11d0258;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  if (0xf < *(uint *)(param_1 + 0x14)) {
    param_1 = *(char **)param_1;
  }
  uStack_1c = 0;
  uStack_18 = 0xf;
  auStack_2c[0] = auStack_2c[0] & 0xffffff00;
  pcVar5 = param_1;
  do {
    cVar1 = *pcVar5;
    pcVar5 = pcVar5 + 1;
  } while (cVar1 != '\0');
  func_0x007cc5c0(param_1,(int)pcVar5 - (int)(param_1 + 1),uStack_14);
  uStack_8 = 0;
  func_0x00ec4ee0(auStack_2c);
  uStack_8._0_1_ = 2;
  if (0xf < uStack_18) {
    uVar6 = uStack_18 + 1;
    uVar7 = auStack_2c[0];
    if (0xfff < uVar6) {
      uVar7 = *(uint *)(auStack_2c[0] - 4);
      uVar6 = uStack_18 + 0x24;
      if (0x1f < (auStack_2c[0] - uVar7) - 4) {
        func_0x01146f18();
        goto code_r0x00e4e31e;
      }
    }
    func_0x0114033a(uVar7,uVar6);
  }
  uStack_1c = 0;
  uStack_18 = 0xf;
  auStack_2c[0] = auStack_2c[0] & 0xffffff00;
  func_0x00ec5be0(&puStack_5c,0x147e888,0x147ea7c);
  uStack_8._0_1_ = 3;
  puStack_50 = puStack_58;
  puVar8 = puStack_5c;
  if (puStack_5c != puStack_58) {
    do {
      puVar4 = puVar8;
      if (0xf < (uint)puVar8[5]) {
        puVar4 = (undefined4 *)*puVar8;
      }
      iVar3 = func_0x00ec5510(puVar4 + 1,0xffffffff);
      if (iVar3 != -1) {
        puVar4 = (undefined4 *)func_0x0114030a(0x68);
        if (puVar4 == (undefined4 *)0x0) {
          puVar4 = (undefined4 *)0x0;
        }
        else {
          *puVar4 = 0;
          *puVar4 = 0x147e9ac;
          puVar4[1] = piStack_4c;
          puVar4[2] = 0xffffffff;
          puVar4[7] = 0;
          puVar4[8] = 0xf;
          *(undefined1 *)(puVar4 + 3) = 0;
          puVar4[0xd] = 0;
          puVar4[0xe] = 0xf;
          *(undefined1 *)(puVar4 + 9) = 0;
          puVar4[0xf] = 0;
          *(undefined1 *)(puVar4 + 0x10) = 0;
          puVar4[0x11] = 0;
          puVar4[0x12] = 0;
          puVar4[0x13] = 0;
          puVar4[0x14] = 0;
          puVar4[0x15] = 0;
          puVar4[0x16] = 0;
          puVar4[0x17] = 0;
          puVar4[0x18] = 0;
          puVar4[0x19] = 0;
        }
        (**(code **)(*piStack_4c + 0xc))(puVar4);
        N09_0068DD90(auStack_48,iVar3);
      }
      puVar8 = puVar8 + 6;
    } while (puVar8 != puStack_50);
  }
  func_0x007e18c0();
  if (0xf < uStack_30) {
    uVar7 = uStack_30 + 1;
    iVar3 = iStack_44;
    if (0xfff < uVar7) {
      iVar3 = *(int *)(iStack_44 + -4);
      uVar7 = uStack_30 + 0x24;
      if (0x1f < (iStack_44 - iVar3) - 4U) {
code_r0x00e4e31e:
        func_0x01146f18();
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
    }
    func_0x0114033a(iVar3,uVar7);
  }
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
