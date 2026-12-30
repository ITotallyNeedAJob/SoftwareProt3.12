n09_any N09_REC_006FC130(...);
undefined4 N09_006FC130(undefined4 param_1)
{
  uint uVar1;
  int iVar2;
  code *pcVar3;
  int *piVar4;
  int iVar5;
  undefined8 *puVar6;
  undefined4 uVar7;
  undefined8 uVar8;
  undefined1 auStack_10 [8];
  undefined4 uStack_8;
  piVar4 = (int *)func_0x01108de0(param_1,1,0x148036c);
  iVar2 = *piVar4;
  iVar5 = func_0x01108500(param_1,2);
  if (iVar5 == 7) {
    puVar6 = (undefined8 *)func_0x01108de0(param_1,2,0x1489404);
    uVar8 = *puVar6;
  }
  else {
    uVar8 = func_0x01108b90(param_1,2);
  }
  uStack_8 = (undefined4)((ulonglong)uVar8 >> 0x20);
  uVar1 = (int)uVar8 - 1;
  iVar5 = *(int *)(iVar2 + 4);
  if (uVar1 < (uint)(*(int *)(iVar2 + 8) - iVar5 >> 2)) {
    iVar2 = *(int *)(iVar5 + uVar1 * 4);
    if (iVar2 == 0) {
      func_0x011079c0(param_1);
      return 1;
    }
    piVar4 = (int *)func_0x011076d0(param_1,4);
    *piVar4 = iVar2;
    func_0x01107270(param_1,0xfff0b9d8,0x1489954);
    func_0x01107fb0(param_1,0xfffffffe);
    return 1;
  }
  func_0x007d15d0(0x11fafe0);
  func_0x01142788(auStack_10,0x2575834);
  pcVar3 = (code *)swi(3);
  uVar7 = (*pcVar3)();
  return uVar7;
}
