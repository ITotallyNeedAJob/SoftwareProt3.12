n09_any N09_0068E330(...);
n09_any N09_REC_006983D0(...);
void __thiscall N09_006983D0(int param_1,int param_2,int param_3,undefined4 param_4)
{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int *unaff_FS_OFFSET;
  int aiStack_10 [3];
  aiStack_10[2] = 0xffffffff;
  aiStack_10[1] = 0x11d1088;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uVar2 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  if (param_3 != 0) {
    iVar3 = func_0x01143c8e(param_3,0,0x25cd074,0x25cd090,0,uVar2);
    if (iVar3 == 0) {
      iVar3 = func_0x01143c8e(param_3,0,0x25cd074,0x25cd0a8,0);
      if ((iVar3 != 0) && (param_2 - 3U < 3)) {
        uVar5 = func_0x00ec6310();
        func_0x00e5de30(uVar5);
      }
    }
    else if (2 < param_2) {
      if (param_2 < 5) {
        func_0x00ec6310();
        if ((*(int *)(*(int *)(unaff_FS_OFFSET[0xb] + iRam025e86d4 * 4) + 8) < iRam025e276c) &&
           (func_0x01140c35(0x25e276c), iRam025e276c == -1)) {
          func_0x02f5bd83(0,0,0x147e848);
          func_0x01140beb();
        }
        uVar5 = uRam025e2768;
        func_0x0304a29a(iVar3,uRam025e2768,10000);
        iVar4 = *(int *)(iVar3 + 8);
        aiStack_10[2] = 0;
        if (iVar4 == -1) {
          iVar4 = func_0x00ec55e0();
          *(int *)(iVar3 + 8) = iVar4;
        }
        iVar3 = func_0x00ec63b0(iVar4,1);
        if (iVar3 != 0) {
          N09_0068E330(iVar3);
          func_0x00ec5eb0();
        }
        aiStack_10[2] = 0xffffffff;
        func_0x02a6907e(uVar5,uVar5);
      }
      else if (param_2 == 5) {
        func_0x00ec6310();
        iVar3 = func_0x00ec63b0(*(undefined4 *)(iVar3 + 8),0);
        if ((iVar3 != 0) && (cVar1 = func_0x010f14d0(iVar3), cVar1 != '\0')) {
          func_0x00ec5eb0();
        }
      }
    }
  }
  if (*(int **)(param_1 + 0x110) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x110) + 8))(param_2,param_3,param_4);
  }
  *unaff_FS_OFFSET = aiStack_10[0];
  return;
}
