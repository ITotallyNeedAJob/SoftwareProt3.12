n09_any N09_REC_00690390(...);
int * N09_00690390(int *param_1)
{
  int iVar1;
  undefined1 uVar2;
  uint uVar3;
  uint uVar4;
  int *unaff_FS_OFFSET;
  int aiStack_10 [3];
  aiStack_10[1] = 0x11d0619;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uVar3 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  aiStack_10[2] = 0;
  uVar3 = func_0x00f2c150(uVar3);
  func_0x00e4aac0(uVar3,param_1);
  uVar4 = 0;
  if (uVar3 != 0) {
    do {
      iVar1 = *param_1;
      uVar2 = func_0x00f2abc0((uVar3 - uVar4) + -1);
      *(undefined1 *)(iVar1 + uVar4) = uVar2;
      uVar4 = uVar4 + 1;
    } while (uVar4 < uVar3);
  }
  *unaff_FS_OFFSET = aiStack_10[0];
  return param_1;
}
