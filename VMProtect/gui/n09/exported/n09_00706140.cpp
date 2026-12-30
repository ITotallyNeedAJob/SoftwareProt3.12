n09_any N09_007056C0(...);
n09_any N09_REC_00706140(...);
void __thiscall N09_00706140(int param_1,undefined4 *param_2)
{
  undefined4 *puVar1;
  short sVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int *piVar7;
  ushort *puVar8;
  int *unaff_ESI;
  int *unaff_FS_OFFSET;
  bool bVar9;
  undefined1 uVar10;
  undefined8 uVar11;
  undefined6 uVar12;
  undefined4 uStack_38;
  uint uStack_34;
  undefined4 uStack_1c;
  int iStack_10;
  undefined4 uStack_c;
  n09_u32 iStack_8;
  iStack_8 = 0xffffffff;
  uStack_c = 0x11d931b;
  iStack_10 = *unaff_FS_OFFSET;
  uStack_34 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&iStack_10;
  uStack_38 = 0xec6175;
  func_0x00ec4e70();
  iStack_8 = 0;
  uStack_38 = 0xec6183;
  N09_007056C0();
  if (*(int *)(param_1 + 0x28) == 0) {
    uStack_38 = uStack_1c;
    uVar10 = 0;
  }
  else {
    uStack_38 = 0x148c220;
    iVar3 = func_0x010f05f0();
    if (iVar3 == 0) {
      iVar3 = func_0x0114030a();
      iStack_8._0_1_ = 1;
      if (iVar3 == 0) {
        iStack_8 = (uint)iStack_8._1_3_ << 8;
        func_0x010f0680();
      }
      else {
        uVar4 = func_0x010eeb40();
        iStack_8 = (uint)iStack_8._1_3_ << 8;
        func_0x010f0680(uVar4);
      }
    }
    else {
      func_0x010ef1b0();
    }
    puVar1 = (undefined4 *)param_2[1];
    for (param_2 = (undefined4 *)*param_2; param_2 != puVar1; param_2 = param_2 + 6) {
      iVar3 = func_0x0114030a(0x8c);
      iStack_8._0_1_ = 2;
      if (iVar3 == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = func_0x010eeb40(0x14802d0);
      }
      iStack_8._0_1_ = 0;
      func_0x010f0680(uVar4);
      puVar5 = (undefined4 *)func_0x0114030a(0x44);
      iStack_8._0_1_ = 3;
      if (puVar5 == (undefined4 *)0x0) {
        puVar5 = (undefined4 *)0x0;
      }
      else {
        func_0x010eec50(4);
        iStack_8._0_1_ = 4;
        *puVar5 = 0x147e7b4;
        if (puVar5 + 8 != param_2) {
          puVar6 = param_2;
          if (0xf < (uint)param_2[5]) {
            puVar6 = (undefined4 *)*param_2;
          }
          func_0x007cc5c0(puVar6,param_2[4]);
        }
        *(undefined1 *)(puVar5 + 0x10) = 0;
      }
      iStack_8 = (uint)iStack_8._1_3_ << 8;
      func_0x010f0680(puVar5);
    }
    func_0x00ec4e70();
    unaff_ESI = (int *)(param_1 + 4);
    iStack_8 = CONCAT31(iStack_8._1_3_,5);
    piVar7 = unaff_ESI;
    if (0xf < *(uint *)(param_1 + 0x18)) {
      piVar7 = (int *)*unaff_ESI;
    }
    func_0x010f1530(piVar7);
    if (0xf < *(uint *)(param_1 + 0x18)) {
      unaff_ESI = (int *)*unaff_ESI;
    }
    while( true ) {
      uVar11 = func_0x00e7f4a0();
      uVar10 = (int)&uStack_38 < 0;
      bVar9 = &stack0x00000000 == (undefined1 *)0x38;
      *(undefined8 *)(param_1 + 0x30) = uVar11;
      uVar12 = func_0x02cb7454();
      puVar8 = (ushort *)uVar12;
      if (bVar9) break;
      *(int *)(param_1 + 0x438904c4) = *(int *)(param_1 + 0x438904c4) + 1;
      *(byte *)((int)puVar8 + 0x75ff3453) = *(byte *)((int)puVar8 + 0x75ff3453) ^ (byte)uVar12;
      sVar2 = ((ushort)((uint6)uVar12 >> 0x20) & 3) - (*puVar8 & 3);
      *puVar8 = *puVar8 + (ushort)(0 < sVar2) * sVar2;
    }
  }
  uVar12 = func_0x02da08df();
  if ((bool)uVar10) {
    do {
    } while( true );
  }
  puVar8 = (ushort *)((int)uVar12 + 0x4046c6ff);
  sVar2 = ((ushort)((uint6)uVar12 >> 0x20) & 3) - (*puVar8 & 3);
  *puVar8 = *puVar8 + (ushort)(0 < sVar2) * sVar2;
  *(byte *)((int)unaff_ESI + -0x75) = ~*(byte *)((int)unaff_ESI + -0x75);
  return;
}
