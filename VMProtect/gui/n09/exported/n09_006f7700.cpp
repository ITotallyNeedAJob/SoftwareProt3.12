n09_any N09_REC_006F7700(...);
undefined4 N09_006F7700(undefined4 param_1)
{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  puVar1 = (undefined4 *)func_0x01108de0(param_1,1,0x1489704);
  iVar2 = (**(code **)(*(int *)*puVar1 + 200))();
  iVar2 = *(int *)(iVar2 + 0x4c);
  if (iVar2 == 0) {
    func_0x011079c0(param_1);
    return 1;
  }
  piVar3 = (int *)func_0x011076d0(param_1,4);
  *piVar3 = iVar2;
  func_0x01107270(param_1,0xfff0b9d8,0x147e860);
  func_0x01107fb0(param_1,0xfffffffe);
  return 1;
}
