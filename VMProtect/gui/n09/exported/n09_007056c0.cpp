n09_any N09_REC_007056C0(...);
void __fastcall N09_007056C0(int param_1)
{
  char cVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  int *piVar6;
  int *unaff_FS_OFFSET;
  longlong lVar7;
  undefined8 uVar8;
  undefined4 uStack_14;
  int aiStack_10 [2];
  n09_u32 iStack_8;
  iStack_8 = 0xffffffff;
  aiStack_10[1] = 0x11d9170;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uVar2 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  func_0x00ec4e70(uVar2);
  piVar6 = (int *)(param_1 + 4);
  iStack_8 = 0;
  piVar3 = piVar6;
  if (0xf < *(uint *)(param_1 + 0x18)) {
    piVar3 = (int *)*piVar6;
  }
  lVar7 = func_0x00e7f4a0(piVar3);
  if (((lVar7 == 0) || (*(int *)(param_1 + 0x30) != (int)lVar7)) ||
     (*(int *)(param_1 + 0x34) != (int)((ulonglong)lVar7 >> 0x20))) {
    piVar3 = piVar6;
    if (0xf < *(uint *)(param_1 + 0x18)) {
      piVar3 = (int *)*piVar6;
    }
    cVar1 = func_0x010f0860(piVar3,0);
    if (cVar1 == '\0') {
      func_0x010ef1b0();
      iVar4 = func_0x0114030a(0x88);
      iStack_8._0_1_ = 1;
      if (iVar4 == 0) {
        uVar5 = 0;
      }
      else {
        uVar5 = func_0x010ee910(0x147edb8,0x11f7bec,0x11fbcd4);
      }
      iStack_8 = (uint)iStack_8._1_3_ << 8;
      func_0x010f0680(uVar5);
    }
    iVar4 = func_0x010f05f0(0x147eac0);
    *(int *)(param_1 + 0x20) = iVar4;
    if (iVar4 == 0) {
      iVar4 = func_0x0114030a(0x8c);
      iStack_8._0_1_ = 2;
      if (iVar4 == 0) {
        uVar5 = 0;
      }
      else {
        uVar5 = func_0x010eeb40(0x147eac0);
      }
      iStack_8 = (uint)iStack_8._1_3_ << 8;
      *(undefined4 *)(param_1 + 0x20) = uVar5;
      func_0x010f0680(uVar5);
    }
    iVar4 = func_0x010f05f0(0x14805d8);
    *(int *)(param_1 + 0x28) = iVar4;
    if (iVar4 == 0) {
      iVar4 = func_0x0114030a(0x8c);
      iStack_8._0_1_ = 3;
      if (iVar4 == 0) {
        uVar5 = 0;
      }
      else {
        uVar5 = func_0x010eeb40(0x14805d8);
      }
      iStack_8 = (uint)iStack_8._1_3_ << 8;
      *(undefined4 *)(param_1 + 0x28) = uVar5;
      func_0x010f0680(uVar5);
    }
    iVar4 = func_0x010f05f0(0x147e888);
    *(int *)(param_1 + 0x24) = iVar4;
    if (iVar4 == 0) {
      iVar4 = func_0x0114030a(0x8c);
      iStack_8._0_1_ = 4;
      if (iVar4 == 0) {
        uVar5 = 0;
      }
      else {
        uVar5 = func_0x010eeb40(0x147e888);
      }
      iStack_8 = (uint)iStack_8._1_3_ << 8;
      *(undefined4 *)(param_1 + 0x24) = uVar5;
      func_0x010f0680(uVar5);
      *(undefined1 *)(param_1 + 0x54) = 1;
    }
    else {
      *(undefined1 *)(param_1 + 0x54) = 0;
    }
    if (0xf < *(uint *)(param_1 + 0x18)) {
      piVar6 = (int *)*piVar6;
    }
    uVar8 = func_0x00e7f4a0(piVar6);
    *(undefined8 *)(param_1 + 0x30) = uVar8;
  }
  func_0x02fabb10(uStack_14);
  *unaff_FS_OFFSET = aiStack_10[0];
  return;
}
