n09_any N09_REC_006B1700(...);
void __thiscall N09_006B1700(int param_1,undefined4 param_2,undefined4 param_3)
{
  int *piVar1;
  int iVar2;
  code *pcVar3;
  char cVar4;
  undefined4 uVar5;
  undefined4 ****ppppuVar6;
  uint uVar7;
  int *piVar8;
  int *unaff_FS_OFFSET;
  undefined4 ***apppuStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int iStack_10;
  undefined4 uStack_c;
  uint uStack_8;
  uStack_c = 0x11d2d79;
  iStack_10 = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&iStack_10;
  uStack_8 = 0;
  cVar4 = (**(code **)(**(int **)(*(int *)(param_1 + 4) + 0x10) + 0x10))(uStack_14);
  func_0x007d9710(param_3);
  uStack_8 = 0;
  uVar5 = 0x14829d4;
  if (cVar4 != '\x03') {
    uVar5 = 0x14829dc;
  }
  func_0x00e653d0(apppuStack_2c,uVar5,*(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc));
  ppppuVar6 = apppuStack_2c;
  if (0xf < uStack_18) {
    ppppuVar6 = (undefined4 ****)apppuStack_2c[0];
  }
  uStack_8 = 1;
  func_0x0084afb0(ppppuVar6,uStack_1c);
  uStack_8 = uStack_8 & 0xffffff00;
  if (0xf < uStack_18) {
    uVar7 = uStack_18 + 1;
    ppppuVar6 = (undefined4 ****)apppuStack_2c[0];
    if (0xfff < uVar7) {
      ppppuVar6 = (undefined4 ****)apppuStack_2c[0][-1];
      uVar7 = uStack_18 + 0x24;
      if (0x1f < (uint)((int)apppuStack_2c[0] + (-4 - (int)ppppuVar6))) {
code_r0x00e718ad:
        func_0x01146f18();
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
    }
    func_0x0114033a(ppppuVar6,uVar7);
  }
  piVar8 = *(int **)(*(int *)(param_1 + 0x3c) + 4);
  piVar1 = *(int **)(*(int *)(param_1 + 0x3c) + 8);
  do {
    if (piVar8 == piVar1) {
      *unaff_FS_OFFSET = iStack_10;
      func_0x01140356();
      return;
    }
    iVar2 = *piVar8;
    func_0x0084afb0(0x11fce20,2);
    func_0x00e653d0(apppuStack_2c,uVar5,*(undefined4 *)(iVar2 + 8),*(undefined4 *)(iVar2 + 0xc));
    ppppuVar6 = apppuStack_2c;
    if (0xf < uStack_18) {
      ppppuVar6 = (undefined4 ****)apppuStack_2c[0];
    }
    uStack_8 = 2;
    func_0x0084afb0(ppppuVar6,uStack_1c);
    uStack_8 = uStack_8 & 0xffffff00;
    if (0xf < uStack_18) {
      uVar7 = uStack_18 + 1;
      ppppuVar6 = (undefined4 ****)apppuStack_2c[0];
      if (0xfff < uVar7) {
        ppppuVar6 = (undefined4 ****)apppuStack_2c[0][-1];
        uVar7 = uStack_18 + 0x24;
        if (0x1f < (uint)((int)apppuStack_2c[0] + (-4 - (int)ppppuVar6))) goto code_r0x00e718ad;
      }
      func_0x0114033a(ppppuVar6,uVar7);
    }
    piVar8 = piVar8 + 1;
  } while( true );
}
