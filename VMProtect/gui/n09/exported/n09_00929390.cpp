n09_any N09_REC_00929390(...);
void __thiscall N09_00929390(int *param_1,undefined4 param_2,undefined4 param_3)
{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  if ((char)param_1[0x30e] != '\0') {
    iVar2 = (**(code **)(*param_1 + 0xe8))(0x85c,0,0);
    bVar4 = iVar2 != 0;
    func_0x007c3650();
    if ((iVar2 == 0) && (cVar1 = func_0x010eb9b0(), cVar1 != '\0')) {
      uVar3 = 1;
    }
    else {
      uVar3 = 0;
    }
    (**(code **)(*param_1 + 0xf0))(0x14806b8,10,uVar3);
    if ((bVar4) || (cVar1 = func_0x010eb9a0(), cVar1 == '\0')) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
    (**(code **)(*param_1 + 0xf0))(0x1480364,0xb,uVar3);
    (**(code **)(*param_1 + 0xf0))(0x11fbcd4,0,1);
    if ((bVar4) || (cVar1 = func_0x010ccc80(), cVar1 != '\0')) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
    (**(code **)(*param_1 + 0xf0))(0x147f3d8,0xc,uVar3);
    iVar2 = *param_1;
    cVar1 = func_0x010ccc80();
    (**(code **)(iVar2 + 0xf0))(0x147f34c,0xd,cVar1 == '\0');
    if ((bVar4) || (iVar2 = (**(code **)(*param_1 + 0xe8))(0x87d,0,0), iVar2 == 0)) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
    (**(code **)(*param_1 + 0xf0))(0x148026c,0xe,uVar3);
    if ((bVar4) || (cVar1 = func_0x010ccc80(), cVar1 != '\0')) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
    (**(code **)(*param_1 + 0xf0))(0x1235f5c,0xf,uVar3);
    (**(code **)(*param_1 + 0xf0))(0x11fbcd4,0,1);
    (**(code **)(*param_1 + 0xf0))(0x1235fec,0x10,1);
    func_0x007c5ce0(param_2,param_3,param_1 + 1);
    return;
  }
  return;
}
