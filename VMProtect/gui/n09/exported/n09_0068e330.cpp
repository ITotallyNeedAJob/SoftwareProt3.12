n09_any N09_REC_0068E330(...);
void __thiscall N09_0068E330(int param_1,int param_2)
{
  code *pcVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  int *unaff_FS_OFFSET;
  uint auStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [2];
  undefined4 uStack_8;
  uStack_8 = 0xffffffff;
  aiStack_10[1] = 0x11d029f;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  if (param_2 != 0) {
    func_0x010ef1b0(uStack_14);
    func_0x010f1630(0x147ea78,*(undefined4 *)(param_1 + 8));
    uStack_1c = 0;
    uStack_18 = 0xf;
    auStack_2c[0] = auStack_2c[0] & 0xffffff00;
    func_0x007cc5c0(0x147ea7c,4);
    uStack_8 = 0;
    func_0x010f15b0(auStack_2c,param_1 + 0xc);
    uStack_8 = 0xffffffff;
    if (0xf < uStack_18) {
      uVar4 = uStack_18 + 1;
      uVar3 = auStack_2c[0];
      if (0xfff < uVar4) {
        uVar3 = *(uint *)(auStack_2c[0] - 4);
        uVar4 = uStack_18 + 0x24;
        if (0x1f < (auStack_2c[0] - uVar3) - 4) {
          func_0x01146f18();
          pcVar1 = (code *)swi(3);
          (*pcVar1)();
          return;
        }
      }
      func_0x0114033a(uVar3,uVar4);
    }
    uStack_1c = 0;
    uStack_18 = 0xf;
    auStack_2c[0] = auStack_2c[0] & 0xffffff00;
    func_0x010f1630(0x147ea84,*(undefined4 *)(param_1 + 0x3c));
    if (*(char *)(param_1 + 0x40) == '\0') {
      func_0x010f1630(0x147ea90,0);
    }
    else {
      func_0x010f1420(0x147ea90);
    }
    puVar2 = (undefined4 *)func_0x0114030a(0x44);
    uStack_8 = 1;
    if (puVar2 == (undefined4 *)0x0) {
      puVar2 = (undefined4 *)0x0;
    }
    else {
      puVar5 = (undefined4 *)(param_1 + 0x24);
      func_0x010eec50(4);
      uStack_8 = CONCAT31(uStack_8._1_3_,2);
      *puVar2 = 0x147e7b4;
      if (puVar2 + 8 != puVar5) {
        if (0xf < *(uint *)(param_1 + 0x38)) {
          puVar5 = (undefined4 *)*puVar5;
        }
        func_0x007cc5c0(puVar5,*(undefined4 *)(param_1 + 0x34));
      }
      *(undefined1 *)(puVar2 + 0x10) = 0;
    }
    uStack_8 = 0xffffffff;
    func_0x010f0680(puVar2);
  }
  *unaff_FS_OFFSET = aiStack_10[0];
  func_0x01140356();
  return;
}
