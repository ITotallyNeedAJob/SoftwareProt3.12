n09_any N09_REC_00692080(...);
void __thiscall N09_00692080(int param_1,undefined4 *param_2)
{
  code *pcVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 ****ppppuVar5;
  undefined4 *puVar6;
  uint uVar7;
  uint uVar8;
  int *unaff_FS_OFFSET;
  uint auStack_5c [4];
  undefined4 uStack_4c;
  uint uStack_48;
  undefined4 ***apppuStack_44 [4];
  int iStack_34;
  uint uStack_30;
  undefined4 ***apppuStack_2c [4];
  int iStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [2];
  undefined4 uStack_8;
  uStack_8 = 0xffffffff;
  aiStack_10[1] = 0x11d0881;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  func_0x007d9710(param_1 + 0x24,uStack_14);
  uStack_8 = 0;
  ppppuVar5 = apppuStack_44;
  if (0xf < uStack_30) {
    ppppuVar5 = (undefined4 ****)apppuStack_44[0];
  }
  func_0x00e7d9b0(apppuStack_2c,ppppuVar5);
  uStack_8._0_1_ = 1;
  if (iStack_1c == 0) {
    param_2[4] = 0;
    param_2[5] = 0xf;
    uStack_8 = CONCAT31(uStack_8._1_3_,2);
    *(undefined1 *)param_2 = 0;
    func_0x00e5a260(iStack_34 + 4);
    ppppuVar5 = apppuStack_44;
    if (0xf < uStack_30) {
      ppppuVar5 = (undefined4 ****)apppuStack_44[0];
    }
    func_0x0084afb0(ppppuVar5,iStack_34);
    func_0x0084afb0(0x147eafc,4);
  }
  else {
    ppppuVar5 = apppuStack_44;
    if (0xf < uStack_30) {
      ppppuVar5 = (undefined4 ****)apppuStack_44[0];
    }
    func_0x00e7c9c0(auStack_5c,ppppuVar5,0x147eaf4);
    ppppuVar5 = apppuStack_2c;
    if (0xf < uStack_18) {
      ppppuVar5 = (undefined4 ****)apppuStack_2c[0];
    }
    uStack_8 = CONCAT31(uStack_8._1_3_,3);
    puVar6 = (undefined4 *)func_0x0084afb0(ppppuVar5,iStack_1c);
    param_2[4] = 0;
    param_2[5] = 0;
    uVar2 = puVar6[1];
    uVar3 = puVar6[2];
    uVar4 = puVar6[3];
    *param_2 = *puVar6;
    param_2[1] = uVar2;
    param_2[2] = uVar3;
    param_2[3] = uVar4;
    *(undefined8 *)(param_2 + 4) = *(undefined8 *)(puVar6 + 4);
    puVar6[4] = 0;
    puVar6[5] = 0xf;
    *(undefined1 *)puVar6 = 0;
    if (0xf < uStack_48) {
      uVar8 = uStack_48 + 1;
      uVar7 = auStack_5c[0];
      if (0xfff < uVar8) {
        uVar7 = *(uint *)(auStack_5c[0] - 4);
        uVar8 = uStack_48 + 0x24;
        if (0x1f < (auStack_5c[0] - uVar7) - 4) goto code_r0x00e52299;
      }
      func_0x0114033a(uVar7,uVar8);
    }
    uStack_4c = 0;
    uStack_48 = 0xf;
    auStack_5c[0] = auStack_5c[0] & 0xffffff00;
  }
  if (uStack_18 < 0x10) {
code_r0x00e52171:
    iStack_1c = 0;
    uStack_18 = 0xf;
    apppuStack_2c[0] = (undefined4 ***)((uint)apppuStack_2c[0] & 0xffffff00);
    if (uStack_30 < 0x10) goto code_r0x00e52271;
    uVar7 = uStack_30 + 1;
    ppppuVar5 = (undefined4 ****)apppuStack_44[0];
    if (0xfff < uVar7) {
      ppppuVar5 = (undefined4 ****)apppuStack_44[0][-1];
      uVar7 = uStack_30 + 0x24;
      if (0x1f < (uint)((int)apppuStack_44[0] + (-4 - (int)ppppuVar5))) goto code_r0x00e52294;
    }
    func_0x0114033a(ppppuVar5,uVar7);
code_r0x00e52271:
    *unaff_FS_OFFSET = aiStack_10[0];
    func_0x01140356();
    return;
  }
  uVar7 = uStack_18 + 1;
  ppppuVar5 = (undefined4 ****)apppuStack_2c[0];
  if (uVar7 < 0x1000) {
code_r0x00e52167:
    func_0x0114033a(ppppuVar5,uVar7);
    goto code_r0x00e52171;
  }
  ppppuVar5 = (undefined4 ****)apppuStack_2c[0][-1];
  uVar7 = uStack_18 + 0x24;
  if ((uint)((int)apppuStack_2c[0] + (-4 - (int)ppppuVar5)) < 0x20) goto code_r0x00e52167;
  func_0x01146f18();
code_r0x00e52294:
  func_0x01146f18();
code_r0x00e52299:
  func_0x01146f18();
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}
