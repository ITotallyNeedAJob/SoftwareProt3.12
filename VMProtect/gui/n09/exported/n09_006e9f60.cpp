n09_any N09_REC_006E9F60(...);
undefined4 N09_006E9F60(undefined4 param_1)
{
  int iVar1;
  undefined4 *puVar2;
  code *pcVar3;
  int *piVar4;
  int iVar5;
  undefined8 *puVar6;
  undefined4 uVar7;
  uint uVar8;
  undefined8 uVar9;
  undefined1 auStack_10 [8];
  undefined4 uStack_8;
  piVar4 = (int *)func_0x01108de0(param_1,1,0x147fca8);
  iVar1 = *piVar4;
  iVar5 = func_0x01108500(param_1,2);
  if (iVar5 == 7) {
    puVar6 = (undefined8 *)func_0x01108de0(param_1,2,0x1489404);
    uVar9 = *puVar6;
  }
  else {
    uVar9 = func_0x01108b90(param_1,2);
  }
  uStack_8 = (undefined4)((ulonglong)uVar9 >> 0x20);
  uVar8 = (int)uVar9 - 1;
  iVar5 = *(int *)(iVar1 + 4);
  if (uVar8 < (uint)(*(int *)(iVar1 + 8) - iVar5 >> 2)) {
    puVar2 = *(undefined4 **)(iVar5 + uVar8 * 4);
    if (puVar2 != (undefined4 *)0x0) {
      (**(code **)*puVar2)(1);
    }
    return 0;
  }
  func_0x007d15d0(0x11fafe0);
  func_0x01142788(auStack_10,0x2575834);
  pcVar3 = (code *)swi(3);
  uVar7 = (*pcVar3)();
  return uVar7;
}
