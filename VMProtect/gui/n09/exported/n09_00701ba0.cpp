n09_any N09_REC_00701BA0(...);
void N09_00701BA0(undefined4 param_1)
{
  code *pcVar1;
  int *piVar2;
  undefined4 ****ppppuVar3;
  uint uVar4;
  undefined4 ***apppuStack_20 [4];
  undefined4 uStack_10;
  uint uStack_c;
  uint uStack_8;
  uStack_8 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  piVar2 = (int *)func_0x01108de0(param_1,1,0x147e880);
  func_0x007d9710(*piVar2 + 0x6c);
  ppppuVar3 = apppuStack_20;
  if (0xf < uStack_c) {
    ppppuVar3 = (undefined4 ****)apppuStack_20[0];
  }
  func_0x01107960(param_1,ppppuVar3,uStack_10);
  if (0xf < uStack_c) {
    uVar4 = uStack_c + 1;
    ppppuVar3 = (undefined4 ****)apppuStack_20[0];
    if (0xfff < uVar4) {
      ppppuVar3 = (undefined4 ****)apppuStack_20[0][-1];
      uVar4 = uStack_c + 0x24;
      if (0x1f < (uint)((int)apppuStack_20[0] + (-4 - (int)ppppuVar3))) {
        func_0x01146f18();
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
    }
    func_0x0114033a(ppppuVar3,uVar4);
  }
  func_0x01140356();
  return;
}
