n09_any N09_REC_006B2440(...);
void __thiscall N09_006B2440(int param_1,undefined4 *param_2)
{
  char cVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int *piVar9;
  int *unaff_FS_OFFSET;
  undefined4 uVar10;
  undefined1 auStack_2c [24];
  uint uStack_14;
  int iStack_10;
  undefined4 uStack_c;
  uint uStack_8;
  uStack_c = 0x11d2f79;
  iStack_10 = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&iStack_10;
  param_2[4] = 0;
  param_2[5] = 0xf;
  *(undefined1 *)param_2 = 0;
  uStack_8 = 0;
  uVar10 = 1;
  switch(*(undefined1 *)(param_1 + 0x2c)) {
  case 0:
    uVar6 = func_0x00e653d0(auStack_2c,0x1483220,*(undefined4 *)(param_1 + 0x30),
                            *(undefined4 *)(param_1 + 0x34));
    func_0x00e4d000(uVar6);
    func_0x007c9e20();
    break;
  case 1:
    uVar6 = func_0x00e653d0(auStack_2c,0x1483228,*(undefined4 *)(param_1 + 0x30),
                            *(undefined4 *)(param_1 + 0x34));
    func_0x00e4d000(uVar6);
    func_0x007c9e20();
    break;
  case 2:
    uVar6 = func_0x00e653d0(auStack_2c,0x14829dc,*(undefined4 *)(param_1 + 0x30),
                            *(undefined4 *)(param_1 + 0x34));
    func_0x00e4d000(uVar6);
    func_0x007c9e20();
    break;
  case 3:
    uVar6 = func_0x00e653d0(auStack_2c,0x14829d4,*(undefined4 *)(param_1 + 0x30),
                            *(undefined4 *)(param_1 + 0x34));
    func_0x00e4d000(uVar6);
    func_0x007c9e20();
    break;
  case 4:
    piVar2 = *(int **)(param_1 + 8);
    for (piVar9 = *(int **)(param_1 + 4); piVar9 != piVar2; piVar9 = piVar9 + 1) {
      iVar3 = *piVar9;
      cVar1 = *(char *)(iVar3 + 0x2c);
      if (cVar1 == '\x01') {
        puVar8 = (undefined4 *)
                 func_0x00e653d0(auStack_2c,0x1483228,
                                 CONCAT11((char)*(undefined2 *)(iVar3 + 0x30),
                                          (char)((ushort)*(undefined2 *)(iVar3 + 0x30) >> 8)));
        uStack_8 = 1;
      }
      else if (cVar1 == '\x02') {
        uVar4 = *(uint *)(iVar3 + 0x30);
        puVar8 = (undefined4 *)
                 func_0x00e653d0(auStack_2c,0x14829dc,
                                 uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 |
                                 uVar4 << 0x18);
        uStack_8 = 2;
      }
      else if (cVar1 == '\x03') {
        uVar4 = *(uint *)(iVar3 + 0x30);
        uVar5 = *(uint *)(iVar3 + 0x34);
        puVar8 = (undefined4 *)
                 func_0x00e653d0(auStack_2c,0x14829d4,
                                 uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff00) << 8 |
                                 uVar5 << 0x18,
                                 uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 |
                                 uVar4 << 0x18);
        uStack_8 = 3;
      }
      else {
        puVar8 = (undefined4 *)N09_REC_006B2440(auStack_2c);
        uStack_8 = 4;
      }
      puVar7 = puVar8;
      if (0xf < (uint)puVar8[5]) {
        puVar7 = (undefined4 *)*puVar8;
      }
      func_0x0084afb0(puVar7,puVar8[4]);
      uStack_8 = uStack_8 & 0xffffff00;
      func_0x007c9e20();
    }
    break;
  default:
    puVar8 = (undefined4 *)(param_1 + 0x38);
    if (param_2 != puVar8) {
      if (0xf < *(uint *)(param_1 + 0x4c)) {
        puVar8 = (undefined4 *)*puVar8;
      }
      func_0x007cc5c0(puVar8,*(undefined4 *)(param_1 + 0x48),uStack_14);
    }
  }
  *unaff_FS_OFFSET = iStack_10;
  func_0x01140356(param_2,uVar10);
  return;
}
