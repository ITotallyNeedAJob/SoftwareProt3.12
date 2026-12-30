n09_any N09_REC_006F1770(...);
void N09_006F1770(undefined4 param_1)
{
  char cVar1;
  code *pcVar2;
  bool bVar3;
  bool bVar4;
  char *pcVar5;
  int iVar6;
  uint *puVar7;
  int *piVar8;
  uint uVar9;
  uint uVar10;
  int *unaff_FS_OFFSET;
  uint uStack_74;
  uint uStack_70;
  uint uStack_6c;
  uint uStack_68;
  undefined8 uStack_64;
  uint uStack_5c;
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
  aiStack_10[1] = 0x11d8d21;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  func_0x01108de0();
  pcVar5 = (char *)func_0x01108c10();
  uStack_34 = 0;
  uStack_30 = 0xf;
  auStack_44[0] = auStack_44[0] & 0xffffff00;
  do {
    cVar1 = *pcVar5;
    pcVar5 = pcVar5 + 1;
  } while (cVar1 != '\0');
  func_0x007cc5c0();
  uStack_8 = 0;
  iVar6 = func_0x01107440();
  if (iVar6 < 3) {
    puVar7 = (uint *)func_0x00e51250();
    bVar4 = true;
    bVar3 = false;
  }
  else {
    pcVar5 = (char *)func_0x01108c10();
    uStack_1c = 0;
    uStack_18 = 0xf;
    auStack_2c[0] = auStack_2c[0] & 0xffffff00;
    do {
      cVar1 = *pcVar5;
      pcVar5 = pcVar5 + 1;
    } while (cVar1 != '\0');
    func_0x007cc5c0();
    puVar7 = auStack_2c;
    bVar4 = false;
    bVar3 = true;
  }
  uStack_74 = *puVar7;
  uStack_70 = puVar7[1];
  uStack_6c = puVar7[2];
  uStack_68 = puVar7[3];
  uStack_64 = *(undefined8 *)(puVar7 + 4);
  puVar7[4] = 0;
  puVar7[5] = 0xf;
  *(undefined1 *)puVar7 = 0;
  uStack_8._0_1_ = 2;
  uStack_8._1_3_ = 0;
  if (bVar4) {
    if (uStack_48 < 0x10) {
code_r0x00eb18ce:
      uStack_4c = 0;
      uStack_48 = 0xf;
      uStack_5c = uStack_5c & 0xffffff00;
      goto code_r0x00eb18e0;
    }
    if (uStack_48 + 1 < 0x1000) {
code_r0x00eb18c1:
      func_0x0114033a();
      goto code_r0x00eb18ce;
    }
    if ((uStack_5c - *(int *)(uStack_5c - 4)) - 4 < 0x20) goto code_r0x00eb18c1;
    func_0x01146f18();
code_r0x00eb1a0a:
    func_0x01146f18();
code_r0x00eb1a0f:
    func_0x01146f18();
code_r0x00eb1a14:
    func_0x01146f18();
    pcVar2 = (code *)swi(3);
    (*pcVar2)();
    return;
  }
code_r0x00eb18e0:
  uStack_8._0_1_ = 3;
  if ((bVar3) && (0xf < uStack_18)) {
    if (0xfff < uStack_18 + 1) {
      if (0x1f < (auStack_2c[0] - *(int *)(auStack_2c[0] - 4)) - 4) goto code_r0x00eb1a0a;
    }
    func_0x0114033a();
  }
  func_0x007d9710(&uStack_74);
  uStack_8._0_1_ = 4;
  func_0x007d9710(auStack_44);
  uStack_8._0_1_ = 3;
  iVar6 = func_0x00e4fbe0();
  if (iVar6 == 0) {
    func_0x011079c0(param_1);
  }
  else {
    piVar8 = (int *)func_0x011076d0(param_1,4);
    *piVar8 = iVar6;
    func_0x01107270(param_1,0xfff0b9d8,0x147e894);
    func_0x01107fb0(param_1,0xfffffffe);
  }
  if (0xf < uStack_64._4_4_) {
    uVar10 = uStack_64._4_4_ + 1;
    uVar9 = uStack_74;
    if (0xfff < uVar10) {
      uVar9 = *(uint *)(uStack_74 - 4);
      uVar10 = uStack_64._4_4_ + 0x24;
      if (0x1f < (uStack_74 - uVar9) - 4) goto code_r0x00eb1a0f;
    }
    func_0x0114033a(uVar9,uVar10);
  }
  if (0xf < uStack_30) {
    uVar10 = uStack_30 + 1;
    uVar9 = auStack_44[0];
    if (0xfff < uVar10) {
      uVar9 = *(uint *)(auStack_44[0] - 4);
      uVar10 = uStack_30 + 0x24;
      if (0x1f < (auStack_44[0] - uVar9) - 4) goto code_r0x00eb1a14;
    }
    func_0x0114033a(uVar9,uVar10);
  }
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
