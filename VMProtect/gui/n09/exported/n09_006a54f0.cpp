n09_any N09_REC_006A54F0(...);
void N09_006A54F0(int *param_1)
{
  uint uVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  code *pcVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  uint uVar10;
  char *pcVar11;
  uint uVar12;
  char acStack_6c [100];
  uint uStack_8;
  uStack_8 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  uVar6 = func_0x01153af4(&stack0x00000008);
  func_0x01158c99(acStack_6c,100,0x1481e50,uVar6);
  pcVar11 = acStack_6c;
  param_1[4] = 0;
  param_1[5] = 0xf;
  *(undefined1 *)param_1 = 0;
  do {
    cVar2 = *pcVar11;
    pcVar11 = pcVar11 + 1;
  } while (cVar2 != '\0');
  uVar12 = (int)pcVar11 - (int)(acStack_6c + 1);
  uVar3 = param_1[5];
  if (uVar12 <= uVar3) {
    piVar9 = param_1;
    if (0xf < uVar3) {
      piVar9 = (int *)*param_1;
    }
    param_1[4] = uVar12;
    func_0x01143120(piVar9,acStack_6c,uVar12);
    *(undefined1 *)((int)piVar9 + uVar12) = 0;
    func_0x01140356();
    return;
  }
  if (0x7fffffff < uVar12) {
code_r0x00e65636:
    func_0x007cc3c0();
    pcVar5 = (code *)swi(3);
    (*pcVar5)();
    return;
  }
  uVar10 = uVar12 | 0xf;
  if (uVar10 < 0x80000000) {
    if (0x7fffffff - (uVar3 >> 1) < uVar3) {
      uVar10 = 0x7fffffff;
    }
    else {
      uVar1 = (uVar3 >> 1) + uVar3;
      if (uVar10 < uVar1) {
        uVar10 = uVar1;
      }
    }
  }
  else {
    uVar10 = 0x7fffffff;
  }
  iVar7 = func_0x007cc400(uVar10 + 1);
  param_1[5] = uVar10;
  param_1[4] = uVar12;
  func_0x01142ba0(iVar7,acStack_6c,uVar12);
  *(undefined1 *)(iVar7 + uVar12) = 0;
  if (0xf < uVar3) {
    uVar12 = uVar3 + 1;
    iVar4 = *param_1;
    iVar8 = iVar4;
    if (0xfff < uVar12) {
      iVar8 = *(int *)(iVar4 + -4);
      uVar12 = uVar3 + 0x24;
      if (0x1f < (iVar4 - iVar8) - 4U) {
        func_0x01146f18();
        goto code_r0x00e65636;
      }
    }
    func_0x0114033a(iVar8,uVar12);
  }
  *param_1 = iVar7;
  func_0x01140356();
  return;
}
