n09_any N09_007056C0(...);
n09_any N09_REC_007063B0(...);
int __thiscall N09_007063B0(int param_1,int param_2,int param_3)
{
  int iVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int *unaff_FS_OFFSET;
  int iStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  uStack_8 = 0xffffffff;
  uStack_c = 0x11d9382;
  iStack_10 = *unaff_FS_OFFSET;
  uVar2 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&iStack_10;
  N09_007056C0(uVar2);
  if (*(int *)(param_1 + 0x24) == 0) {
    *unaff_FS_OFFSET = iStack_10;
    return 0;
  }
  iVar3 = func_0x010f05f0(0x147e894);
  iVar1 = param_2;
  while (iVar3 != 0) {
    param_2 = 0;
    func_0x010f1370(0x147ea78,&param_2);
    if (iVar1 == param_2) goto code_r0x00ec6488;
    piVar4 = (int *)(iVar3 + 0x20);
    if (0xf < *(uint *)(iVar3 + 0x34)) {
      piVar4 = (int *)*piVar4;
    }
    iVar3 = func_0x010f09e0(piVar4);
  }
  if ((char)param_3 != '\0') {
    param_3 = func_0x0114030a(0x8c);
    uStack_8 = 0;
    if (param_3 == 0) {
      iVar3 = 0;
    }
    else {
      iVar3 = func_0x010eeb40(0x147e894);
    }
    uStack_8 = 0xffffffff;
    func_0x010f0680(iVar3);
  }
code_r0x00ec6488:
  *unaff_FS_OFFSET = iStack_10;
  return iVar3;
}
