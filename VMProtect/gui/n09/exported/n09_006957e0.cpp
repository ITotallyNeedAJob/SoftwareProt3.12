n09_any N09_REC_006957E0(...);
void __fastcall N09_006957E0(int *param_1)
{
  int iVar1;
  char cVar2;
  code *pcVar3;
  undefined4 ***pppuVar4;
  int iVar5;
  char *pcVar6;
  undefined4 ****ppppuVar7;
  undefined4 *puVar8;
  int *piVar9;
  char *pcVar10;
  undefined4 ****ppppuVar11;
  uint uVar12;
  undefined4 uVar13;
  int *unaff_FS_OFFSET;
  undefined4 ***pppuStack_5c;
  int iStack_50;
  uint uStack_4c;
  char cStack_46;
  char cStack_45;
  undefined4 ***pppuStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  uint uStack_30;
  undefined4 ***pppuStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int iStack_10;
  undefined4 uStack_c;
  n09_u32 iStack_8;
  iStack_8 = -1;
  uStack_c = 0x11d0e5a;
  iStack_10 = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&iStack_10;
  iVar5 = func_0x010f05f0(0x147efd8,uStack_14);
  if (iVar5 != 0) {
    iVar5 = func_0x010f05f0(0x147efe4);
    while (iVar5 != 0) {
      uStack_30 = 0xf;
      uStack_34 = 0;
      pppuStack_44 = (undefined4 ***)((uint)pppuStack_44 & 0xffffff00);
      iStack_8 = 0;
      pcVar6 = (char *)func_0x010ef180(0x147ea7c);
      uVar13 = 0;
      if (pcVar6 != (char *)0x0) {
        uStack_1c = 0;
        uStack_18 = 0xf;
        pppuStack_2c = (undefined4 ***)((uint)pppuStack_2c & 0xffffff00);
        pcVar10 = pcVar6;
        do {
          cVar2 = *pcVar10;
          pcVar10 = pcVar10 + 1;
        } while (cVar2 != '\0');
        func_0x007cc5c0(pcVar6,(int)pcVar10 - (int)(pcVar6 + 1));
        pppuStack_44 = pppuStack_2c;
        uStack_40 = uStack_28;
        uStack_3c = uStack_24;
        uStack_38 = uStack_20;
        uStack_34 = uStack_1c;
        uStack_30 = uStack_18;
        uVar13 = uStack_1c;
      }
      uStack_1c = 0;
      uStack_18 = 0xf;
      pppuStack_2c = (undefined4 ***)((uint)pppuStack_2c & 0xffffff00);
      func_0x007cc5c0(0x147ea00,9);
      pppuVar4 = pppuStack_2c;
      ppppuVar11 = &pppuStack_2c;
      if (0xf < uStack_18) {
        ppppuVar11 = (undefined4 ****)pppuStack_2c;
      }
      ppppuVar7 = &pppuStack_44;
      if (0xf < uStack_30) {
        ppppuVar7 = (undefined4 ****)pppuStack_44;
      }
      pppuStack_5c = pppuStack_44;
      cStack_46 = func_0x00804a80(ppppuVar7,uVar13,ppppuVar11,uStack_1c);
      if (0xf < uStack_18) {
        uVar12 = uStack_18 + 1;
        ppppuVar11 = (undefined4 ****)pppuVar4;
        if (0xfff < uVar12) {
          ppppuVar11 = (undefined4 ****)pppuVar4[-1];
          uVar12 = uStack_18 + 0x24;
          if (0x1f < (uint)((int)pppuVar4 + (-4 - (int)ppppuVar11))) goto code_r0x00e55b2b;
        }
        func_0x0114033a(ppppuVar11,uVar12);
      }
      if (cStack_46 == '\0') {
        iVar5 = func_0x0114030a(0xb8);
        iStack_8._0_1_ = 1;
        if (iVar5 == 0) {
          iStack_50 = 0;
        }
        else {
          iStack_50 = func_0x00e4bb70(param_1,&pppuStack_44,0);
          pppuStack_5c = pppuStack_44;
        }
        iStack_8 = (uint)iStack_8._1_3_ << 8;
        (**(code **)(*param_1 + 0xc))(iStack_50);
      }
      else {
        if (param_1[2] - param_1[1] >> 2 == 0) {
          func_0x007d15d0(0x11fafe0);
          func_0x01142788(&uStack_20,0x2575834);
          goto code_r0x00e55b2b;
        }
        iStack_50 = *(int *)param_1[1];
      }
      uStack_4c = *(uint *)(iStack_50 + 0xc);
      func_0x010f1370(0x147eb48,&uStack_4c);
      *(uint *)(iStack_50 + 0xc) = uStack_4c;
      cStack_45 = '\0';
      func_0x010f1210(0x147eb5c,&cStack_45);
      if (cStack_45 != '\0') {
        *(uint *)(iStack_50 + 0xc) = *(uint *)(iStack_50 + 0xc) | 0x20000;
      }
      func_0x00e4dca0(0x147eb70,iStack_50 + 0x28);
      iVar5 = func_0x010f05f0(0x147ebe8);
      if (iVar5 != 0) {
        iVar5 = func_0x010f05f0(0x147ebf4);
        while (iVar5 != 0) {
          uStack_4c = 0;
          func_0x010f1370(0x147ea78,&uStack_4c);
          if (uStack_4c < 5) {
            pcVar6 = (char *)func_0x010f0660();
            if (pcVar6 == (char *)0x0) {
              iVar1 = uStack_4c * 3 + 8;
              uVar12 = *(uint *)(iStack_50 + 0x14 + iVar1 * 8);
              puVar8 = (undefined4 *)(iStack_50 + iVar1 * 8);
              puVar8[4] = 0;
              if (0xf < uVar12) {
                puVar8 = (undefined4 *)*puVar8;
              }
              *(undefined1 *)puVar8 = 0;
            }
            else {
              pcVar10 = pcVar6;
              do {
                cVar2 = *pcVar10;
                pcVar10 = pcVar10 + 1;
              } while (cVar2 != '\0');
              func_0x007cc5c0(pcVar6,(int)pcVar10 - (int)(pcVar6 + 1));
            }
          }
          piVar9 = (int *)(iVar5 + 0x20);
          if (0xf < *(uint *)(iVar5 + 0x34)) {
            piVar9 = (int *)*piVar9;
          }
          iVar5 = func_0x010f09e0(piVar9);
        }
      }
      iVar5 = func_0x010f0a70();
      iStack_8 = -1;
      if (0xf < uStack_30) {
        uVar12 = uStack_30 + 1;
        ppppuVar11 = (undefined4 ****)pppuStack_5c;
        if (0xfff < uVar12) {
          ppppuVar11 = (undefined4 ****)pppuStack_5c[-1];
          uVar12 = uStack_30 + 0x24;
          if (0x1f < (uint)((int)pppuStack_5c + (-4 - (int)ppppuVar11))) {
code_r0x00e55b2b:
            func_0x01146f18();
            pcVar3 = (code *)swi(3);
            (*pcVar3)();
            return;
          }
        }
        func_0x0114033a(ppppuVar11,uVar12);
      }
    }
  }
  *unaff_FS_OFFSET = iStack_10;
  func_0x01140356();
  return;
}
