n09_any N09_REC_006FCEA0(...);
void N09_006FCEA0(undefined4 param_1)
{
  code *pcVar1;
  undefined4 ****ppppuVar2;
  uint uVar3;
  undefined4 ***apppuStack_20 [4];
  undefined4 uStack_10;
  uint uStack_c;
  uint uStack_8;
  uStack_8 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  func_0x01108de0(param_1,1,0x147fca8);
  func_0x00e64cf0(apppuStack_20);
  ppppuVar2 = apppuStack_20;
  if (0xf < uStack_c) {
    ppppuVar2 = (undefined4 ****)apppuStack_20[0];
  }
  func_0x01107960(param_1,ppppuVar2,uStack_10);
  if (0xf < uStack_c) {
    uVar3 = uStack_c + 1;
    ppppuVar2 = (undefined4 ****)apppuStack_20[0];
    if (0xfff < uVar3) {
      ppppuVar2 = (undefined4 ****)apppuStack_20[0][-1];
      uVar3 = uStack_c + 0x24;
      if (0x1f < (uint)((int)apppuStack_20[0] + (-4 - (int)ppppuVar2))) {
        func_0x01146f18();
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
    }
    func_0x0114033a(ppppuVar2,uVar3);
  }
  func_0x01140356();
  return;
}
