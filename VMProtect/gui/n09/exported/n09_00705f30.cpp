n09_any N09_007056C0(...);
n09_any N09_REC_00705F30(...);
void __thiscall N09_00705F30(int param_1,undefined4 param_2)
{
  uint uVar1;
  int *piVar2;
  int *piVar3;
  int *unaff_FS_OFFSET;
  undefined8 uVar4;
  int aiStack_10 [2];
  undefined4 uStack_8;
  uStack_8 = 0xffffffff;
  aiStack_10[1] = 0x11d9270;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uVar1 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  *(undefined1 *)(param_1 + 0x55) = (undefined1)param_2;
  func_0x00ec4e70(uVar1);
  uStack_8 = 0;
  N09_007056C0();
  if (*(int *)(param_1 + 0x28) != 0) {
    func_0x010f1630(0x1481358,*(undefined1 *)(param_1 + 0x55));
    func_0x00ec4e70();
    piVar3 = (int *)(param_1 + 4);
    uStack_8 = CONCAT31(uStack_8._1_3_,1);
    piVar2 = piVar3;
    if (0xf < *(uint *)(param_1 + 0x18)) {
      piVar2 = (int *)*piVar3;
    }
    func_0x010f1530(piVar2);
    if (0xf < *(uint *)(param_1 + 0x18)) {
      piVar3 = (int *)*piVar3;
    }
    uVar4 = func_0x00e7f4a0(piVar3);
    *(undefined8 *)(param_1 + 0x30) = uVar4;
    func_0x02eda7eb(param_1,param_2);
  }
  func_0x02b39626(param_1);
  *unaff_FS_OFFSET = aiStack_10[0];
  return;
}
