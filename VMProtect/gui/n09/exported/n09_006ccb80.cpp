n09_any N09_REC_006CCB80(...);
void __thiscall N09_006CCB80(int param_1,int *param_2)
{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 auStack_48 [16];
  int iStack_38;
  undefined4 uStack_34;
  uint uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined1 uStack_18;
  uint uStack_14;
  int aiStack_10 [3];
  aiStack_10[2] = 0xffffffff;
  aiStack_10[1] = 0x11d4a18;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  uVar1 = (**(code **)(*param_2 + 0x80))(uStack_14);
  *(uint *)(param_1 + 0x54) = uVar1 & 0x80ff;
  uVar1 = (**(code **)(*param_2 + 0x78))();
  *(uint *)(param_1 + 0x50) = uVar1 & 0xff;
  uVar1 = (**(code **)(*param_2 + 0x78))();
  uVar1 = uVar1 & 0xff;
  if (uVar1 == 1) {
    iStack_38 = 0;
    uStack_34 = 0xf;
    auStack_48[0] = 0;
    func_0x007cc5c0(0x1483e3c,0xd);
    aiStack_10[2] = 0;
  }
  else if (uVar1 == 2) {
    iStack_38 = 0;
    uStack_34 = 0xf;
    auStack_48[0] = 0;
    func_0x007cc5c0(0x1483e4c,0x12);
    aiStack_10[2] = 1;
  }
  else {
    if (uVar1 - 3 != 0) goto code_r0x00e8ccc0;
    uStack_34 = 0xf;
    auStack_48[0] = 0;
    iStack_38 = uVar1 - 3;
    func_0x007cc5c0(0x147f058,6);
    aiStack_10[2] = 2;
  }
  func_0x007d9710(auStack_48);
  uStack_18 = 6;
  if ((uint *)(param_1 + 0x34) != &uStack_30) {
    func_0x007c9e20();
    uVar1 = uStack_30;
    uStack_30 = uStack_30 & 0xffffff00;
    *(uint *)(param_1 + 0x34) = uVar1;
    *(undefined4 *)(param_1 + 0x38) = uStack_2c;
    *(undefined4 *)(param_1 + 0x3c) = uStack_28;
    *(undefined4 *)(param_1 + 0x40) = uStack_24;
    *(ulonglong *)(param_1 + 0x44) = CONCAT44(uStack_1c,uStack_20);
    uStack_20 = 0;
    uStack_1c = 0xf;
  }
  *(undefined1 *)(param_1 + 0x4c) = 6;
  func_0x007c9e20();
  func_0x007c9e20();
code_r0x00e8ccc0:
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
