n09_any N09_REC_007023C0(...);
void N09_007023C0(undefined4 param_1)
{
  char cVar1;
  code *pcVar2;
  char *pcVar3;
  uint uVar4;
  char *pcVar5;
  uint uVar6;
  int *unaff_FS_OFFSET;
  uint auStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [3];
  aiStack_10[2] = 0xffffffff;
  aiStack_10[1] = 0x11d1a28;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  func_0x01108de0(param_1,1,0x147f764,uStack_14);
  pcVar3 = (char *)func_0x01108c10(param_1,2,0);
  uStack_1c = 0;
  uStack_18 = 0xf;
  auStack_2c[0] = auStack_2c[0] & 0xffffff00;
  pcVar5 = pcVar3;
  do {
    cVar1 = *pcVar5;
    pcVar5 = pcVar5 + 1;
  } while (cVar1 != '\0');
  func_0x007cc5c0(pcVar3,(int)pcVar5 - (int)(pcVar3 + 1));
  aiStack_10[2] = 0;
  func_0x00e5f8c0(auStack_2c);
  if (0xf < uStack_18) {
    uVar6 = uStack_18 + 1;
    uVar4 = auStack_2c[0];
    if (0xfff < uVar6) {
      uVar4 = *(uint *)(auStack_2c[0] - 4);
      uVar6 = uStack_18 + 0x24;
      if (0x1f < (auStack_2c[0] - uVar4) - 4) {
        func_0x01146f18();
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
    }
    func_0x0114033a(uVar4,uVar6);
  }
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
