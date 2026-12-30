n09_any N09_REC_006F86F0(...);
void N09_006F86F0(undefined4 param_1)
{
  code *pcVar1;
  undefined4 ****ppppuVar2;
  uint uVar3;
  int iVar4;
  int *unaff_FS_OFFSET;
  int aiStack_38 [2];
  int iStack_30;
  undefined4 ***apppuStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [3];
  aiStack_10[2] = 0xffffffff;
  aiStack_10[1] = 0x11d8eb8;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  func_0x01108de0(param_1,1,0x147fca8,uStack_14);
  func_0x00e53b60(aiStack_38);
  aiStack_10[2] = 0;
  func_0x00e64cf0(apppuStack_2c);
  if (aiStack_38[0] != 0) {
    uVar3 = iStack_30 - aiStack_38[0];
    iVar4 = aiStack_38[0];
    if (0xfff < uVar3) {
      iVar4 = *(int *)(aiStack_38[0] + -4);
      uVar3 = uVar3 + 0x23;
      if (0x1f < (aiStack_38[0] - iVar4) - 4U) {
        func_0x01146f18();
        goto code_r0x00eb87e5;
      }
    }
    func_0x0114033a(iVar4,uVar3);
  }
  ppppuVar2 = apppuStack_2c;
  if (0xf < uStack_18) {
    ppppuVar2 = (undefined4 ****)apppuStack_2c[0];
  }
  func_0x01107960(param_1,ppppuVar2,uStack_1c);
  if (0xf < uStack_18) {
    uVar3 = uStack_18 + 1;
    ppppuVar2 = (undefined4 ****)apppuStack_2c[0];
    if (0xfff < uVar3) {
      ppppuVar2 = (undefined4 ****)apppuStack_2c[0][-1];
      uVar3 = uStack_18 + 0x24;
      if (0x1f < (uint)((int)apppuStack_2c[0] + (-4 - (int)ppppuVar2))) {
code_r0x00eb87e5:
        func_0x01146f18();
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
    }
    func_0x0114033a(ppppuVar2,uVar3);
  }
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
