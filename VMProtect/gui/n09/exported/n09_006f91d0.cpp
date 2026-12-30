n09_any N09_REC_006F91D0(...);
undefined4 N09_006F91D0(undefined4 param_1)
{
  int iVar1;
  int *piVar2;
  func_0x01108de0(param_1,1,0x147e880);
  iVar1 = func_0x00e53f00();
  if (iVar1 == 0) {
    func_0x011079c0(param_1);
    return 1;
  }
  piVar2 = (int *)func_0x011076d0(param_1,4);
  *piVar2 = iVar1;
  func_0x01107270(param_1,0xfff0b9d8,0x1489acc);
  func_0x01107fb0(param_1,0xfffffffe);
  return 1;
}
