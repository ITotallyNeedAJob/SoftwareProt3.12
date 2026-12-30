n09_any N09_REC_0068DD90(...);
void __thiscall N09_0068DD90(int param_1,int *param_2,undefined4 param_3)
{
  code *pcVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined1 uVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int *unaff_FS_OFFSET;
  uint auStack_5c [4];
  undefined4 uStack_4c;
  uint uStack_48;
  int aiStack_44 [5];
  uint uStack_30;
  uint auStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [3];
  aiStack_10[2] = 0xffffffff;
  aiStack_10[1] = 0x11d0210;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  *(undefined4 *)(param_1 + 8) = param_3;
  puVar5 = (undefined4 *)func_0x00e653d0(aiStack_44,0x147ea50,param_3,uStack_14);
  aiStack_10[2] = 0;
  if (0xf < (uint)puVar5[5]) {
    puVar5 = (undefined4 *)*puVar5;
  }
  puVar5 = (undefined4 *)(**(code **)(*param_2 + 0x1c))(auStack_2c,0x147e888,puVar5,0);
  if ((undefined4 *)(param_1 + 0xc) != puVar5) {
    func_0x007c9e20();
    uVar6 = puVar5[1];
    uVar2 = puVar5[2];
    uVar3 = puVar5[3];
    *(undefined4 *)(param_1 + 0xc) = *puVar5;
    *(undefined4 *)(param_1 + 0x10) = uVar6;
    *(undefined4 *)(param_1 + 0x14) = uVar2;
    *(undefined4 *)(param_1 + 0x18) = uVar3;
    *(undefined8 *)(param_1 + 0x1c) = *(undefined8 *)(puVar5 + 4);
    puVar5[4] = 0;
    puVar5[5] = 0xf;
    *(undefined1 *)puVar5 = 0;
  }
  if (0xf < uStack_18) {
    uVar8 = uStack_18 + 1;
    uVar9 = auStack_2c[0];
    if (uVar8 < 0x1000) {
code_r0x00e4de61:
      func_0x0114033a(uVar9,uVar8);
      goto code_r0x00e4de6b;
    }
    uVar9 = *(uint *)(auStack_2c[0] - 4);
    uVar8 = uStack_18 + 0x24;
    if ((auStack_2c[0] - uVar9) - 4 < 0x20) goto code_r0x00e4de61;
    func_0x01146f18();
code_r0x00e4e0cf:
    func_0x01146f18();
code_r0x00e4e0d4:
    func_0x01146f18();
code_r0x00e4e0d9:
    func_0x01146f18();
code_r0x00e4e0de:
    func_0x01146f18();
code_r0x00e4e0e3:
    func_0x01146f18();
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
code_r0x00e4de6b:
  uStack_1c = 0;
  uStack_18 = 0xf;
  auStack_2c[0] = auStack_2c[0] & 0xffffff00;
  aiStack_10[2] = 0xffffffff;
  if (0xf < uStack_30) {
    uVar9 = uStack_30 + 1;
    iVar7 = aiStack_44[0];
    if (0xfff < uVar9) {
      iVar7 = *(int *)(aiStack_44[0] + -4);
      uVar9 = uStack_30 + 0x24;
      if (0x1f < (aiStack_44[0] - iVar7) - 4U) goto code_r0x00e4e0cf;
    }
    func_0x0114033a(iVar7,uVar9);
  }
  puVar5 = (undefined4 *)func_0x00e653d0(aiStack_44,0x147ea58,param_3);
  aiStack_10[2] = 1;
  if (0xf < (uint)puVar5[5]) {
    puVar5 = (undefined4 *)*puVar5;
  }
  puVar5 = (undefined4 *)(**(code **)(*param_2 + 0x1c))(auStack_2c,0x147e888,puVar5,0);
  if ((undefined4 *)(param_1 + 0x24) != puVar5) {
    func_0x007c9e20();
    uVar6 = puVar5[1];
    uVar2 = puVar5[2];
    uVar3 = puVar5[3];
    *(undefined4 *)(param_1 + 0x24) = *puVar5;
    *(undefined4 *)(param_1 + 0x28) = uVar6;
    *(undefined4 *)(param_1 + 0x2c) = uVar2;
    *(undefined4 *)(param_1 + 0x30) = uVar3;
    *(undefined8 *)(param_1 + 0x34) = *(undefined8 *)(puVar5 + 4);
    puVar5[4] = 0;
    puVar5[5] = 0xf;
    *(undefined1 *)puVar5 = 0;
  }
  if (0xf < uStack_18) {
    uVar8 = uStack_18 + 1;
    uVar9 = auStack_2c[0];
    if (0xfff < uVar8) {
      uVar9 = *(uint *)(auStack_2c[0] - 4);
      uVar8 = uStack_18 + 0x24;
      if (0x1f < (auStack_2c[0] - uVar9) - 4) goto code_r0x00e4e0d4;
    }
    func_0x0114033a(uVar9,uVar8);
  }
  uStack_1c = 0;
  uStack_18 = 0xf;
  auStack_2c[0] = auStack_2c[0] & 0xffffff00;
  aiStack_10[2] = 0xffffffff;
  if (0xf < uStack_30) {
    uVar9 = uStack_30 + 1;
    iVar7 = aiStack_44[0];
    if (0xfff < uVar9) {
      iVar7 = *(int *)(aiStack_44[0] + -4);
      uVar9 = uStack_30 + 0x24;
      if (0x1f < (aiStack_44[0] - iVar7) - 4U) goto code_r0x00e4e0d9;
    }
    func_0x0114033a(iVar7,uVar9);
  }
  puVar5 = (undefined4 *)func_0x00e653d0(aiStack_44,0x147ea60,param_3);
  aiStack_10[2] = 2;
  if (0xf < (uint)puVar5[5]) {
    puVar5 = (undefined4 *)*puVar5;
  }
  uVar6 = (**(code **)(*param_2 + 8))(0x147e888,puVar5,0);
  aiStack_10[2] = 0xffffffff;
  *(undefined4 *)(param_1 + 0x3c) = uVar6;
  if (0xf < uStack_30) {
    uVar9 = uStack_30 + 1;
    iVar7 = aiStack_44[0];
    if (0xfff < uVar9) {
      iVar7 = *(int *)(aiStack_44[0] + -4);
      uVar9 = uStack_30 + 0x24;
      if (0x1f < (aiStack_44[0] - iVar7) - 4U) goto code_r0x00e4e0de;
    }
    func_0x0114033a(iVar7,uVar9);
  }
  puVar5 = (undefined4 *)func_0x00e653d0(auStack_5c,0x147ea6c,param_3);
  aiStack_10[2] = 3;
  if (0xf < (uint)puVar5[5]) {
    puVar5 = (undefined4 *)*puVar5;
  }
  uVar4 = (**(code **)(*param_2 + 0x14))(0x147e888,puVar5,1);
  *(undefined1 *)(param_1 + 0x40) = uVar4;
  aiStack_10[2] = 0xffffffff;
  if (0xf < uStack_48) {
    uVar8 = uStack_48 + 1;
    uVar9 = auStack_5c[0];
    if (0xfff < uVar8) {
      uVar9 = *(uint *)(auStack_5c[0] - 4);
      uVar8 = uStack_48 + 0x24;
      if (0x1f < (auStack_5c[0] - uVar9) - 4) goto code_r0x00e4e0e3;
    }
    func_0x0114033a(uVar9,uVar8);
  }
  uStack_4c = 0;
  uStack_48 = 0xf;
  auStack_5c[0] = auStack_5c[0] & 0xffffff00;
  func_0x00e51110();
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
