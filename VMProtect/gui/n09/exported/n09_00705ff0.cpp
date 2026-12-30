n09_any N09_007056C0(...);
n09_any N09_REC_00705FF0(...);
void __thiscall N09_00705FF0(int param_1,undefined4 *param_2)
{
  undefined4 *puVar1;
  code *pcVar2;
  undefined1 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  uint uVar6;
  uint uVar7;
  int *piVar8;
  int *unaff_FS_OFFSET;
  undefined8 uVar9;
  undefined4 uStack_34;
  undefined4 uStack_30;
  uint auStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [2];
  undefined4 uStack_8;
  uStack_8 = 0xffffffff;
  aiStack_10[1] = 0x11d92a8;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  puVar1 = (undefined4 *)(param_1 + 0x38);
  if (puVar1 != param_2) {
    puVar5 = param_2;
    if (0xf < (uint)param_2[5]) {
      puVar5 = (undefined4 *)*param_2;
    }
    func_0x007cc5c0(puVar5,param_2[4],uStack_14);
  }
  func_0x00e649a0(puVar1);
  func_0x00ec4e70();
  uStack_8 = 0;
  N09_007056C0();
  if (*(int *)(param_1 + 0x28) != 0) {
    uStack_1c = 0;
    uStack_18 = 0xf;
    auStack_2c[0] = auStack_2c[0] & 0xffffff00;
    func_0x007cc5c0(0x147fc9c,8);
    uStack_8._0_1_ = 1;
    func_0x010f15b0(auStack_2c,puVar1);
    uStack_8._0_1_ = 0;
    uVar3 = (undefined1)uStack_8;
    uStack_8._0_1_ = 0;
    if (0xf < uStack_18) {
      uVar7 = uStack_18 + 1;
      uVar6 = auStack_2c[0];
      if (0xfff < uVar7) {
        uVar6 = *(uint *)(auStack_2c[0] - 4);
        uVar7 = uStack_18 + 0x24;
        if (0x1f < (auStack_2c[0] - uVar6) - 4) {
          uStack_8._0_1_ = uVar3;
          func_0x01146f18();
          pcVar2 = (code *)swi(3);
          (*pcVar2)();
          return;
        }
      }
      func_0x0114033a(uVar6,uVar7);
    }
    func_0x00ec4e70();
    piVar8 = (int *)(param_1 + 4);
    uStack_8 = CONCAT31(uStack_8._1_3_,2);
    piVar4 = piVar8;
    if (0xf < *(uint *)(param_1 + 0x18)) {
      piVar4 = (int *)*piVar8;
    }
    func_0x010f1530(piVar4);
    if (0xf < *(uint *)(param_1 + 0x18)) {
      piVar8 = (int *)*piVar8;
    }
    uVar9 = func_0x00e7f4a0(piVar8);
    *(undefined8 *)(param_1 + 0x30) = uVar9;
    func_0x02c55a68((int)uVar9,uStack_30);
  }
  func_0x027c1a8b(&stack0xfffffffc,uStack_34);
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
