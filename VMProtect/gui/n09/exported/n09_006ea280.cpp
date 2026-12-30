n09_any N09_REC_006EA280(...);
void N09_006EA280(undefined4 param_1)
{
  char cVar1;
  code *pcVar2;
  char *pcVar3;
  int iVar4;
  int *piVar5;
  uint uVar6;
  char *pcVar7;
  uint uVar8;
  int *unaff_FS_OFFSET;
  uint auStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [3];
  aiStack_10[2] = 0xffffffff;
  aiStack_10[1] = 0x11b8cb8;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  func_0x01108de0(param_1,1,0x147fca8,uStack_14);
  pcVar3 = (char *)func_0x01108c10(param_1,2,0);
  uStack_1c = 0;
  uStack_18 = 0xf;
  auStack_2c[0] = auStack_2c[0] & 0xffffff00;
  pcVar7 = pcVar3;
  do {
    cVar1 = *pcVar7;
    pcVar7 = pcVar7 + 1;
  } while (cVar1 != '\0');
  func_0x007cc5c0(pcVar3,(int)pcVar7 - (int)(pcVar3 + 1));
  aiStack_10[2] = 0;
  iVar4 = func_0x00e533e0(auStack_2c);
  if (iVar4 == 0) {
    func_0x011079c0(param_1);
  }
  else {
    piVar5 = (int *)func_0x011076d0(param_1,4);
    *piVar5 = iVar4;
    func_0x01107270(param_1,0xfff0b9d8,0x147e880);
    func_0x01107fb0(param_1,0xfffffffe);
  }
  if (0xf < uStack_18) {
    uVar8 = uStack_18 + 1;
    uVar6 = auStack_2c[0];
    if (0xfff < uVar8) {
      uVar6 = *(uint *)(auStack_2c[0] - 4);
      uVar8 = uStack_18 + 0x24;
      if (0x1f < (auStack_2c[0] - uVar6) - 4) {
        func_0x01146f18();
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
    }
    func_0x0114033a(uVar6,uVar8);
  }
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
