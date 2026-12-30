n09_any N09_REC_007058B0(...);
void __thiscall N09_007058B0(int param_1,undefined4 *param_2)
{
  char cVar1;
  uint *puVar2;
  code *pcVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  int *piVar8;
  uint uVar9;
  uint uVar10;
  int *unaff_FS_OFFSET;
  undefined4 *puVar11;
  uint uStack_2c;
  uint uStack_28;
  uint uStack_24;
  uint uStack_20;
  uint uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int iStack_10;
  undefined4 uStack_c;
  uint uStack_8;
  uStack_c = 0x11d91b1;
  iStack_10 = *unaff_FS_OFFSET;
  uVar4 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)&iStack_10;
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  uStack_8 = 0;
  puVar11 = param_2;
  uStack_14 = uVar4;
  if ((*(int *)(param_1 + 0x28) != 0) && (iVar5 = func_0x010f05f0(0x148c220,uVar4), iVar5 != 0)) {
    iVar5 = func_0x010f05f0(0x14802d0,uVar4);
    while (iVar5 != 0) {
      pcVar6 = (char *)func_0x010f0660();
      if (pcVar6 != (char *)0x0) {
        uStack_1c = 0;
        uStack_18 = 0xf;
        uStack_2c = uStack_2c & 0xffffff00;
        pcVar7 = pcVar6;
        do {
          cVar1 = *pcVar7;
          pcVar7 = pcVar7 + 1;
        } while (cVar1 != '\0');
        func_0x007cc5c0(pcVar6,(int)pcVar7 - (int)(pcVar6 + 1));
        uVar4 = uStack_2c;
        puVar2 = (uint *)param_2[1];
        uStack_8 = 1;
        if ((uint *)param_2[2] == puVar2) {
          func_0x007e0030(puVar2,&uStack_2c);
          uVar4 = uStack_18;
        }
        else {
          uStack_2c = uStack_2c & 0xffffff00;
          *puVar2 = uVar4;
          puVar2[1] = uStack_28;
          puVar2[2] = uStack_24;
          puVar2[3] = uStack_20;
          puVar2[4] = uStack_1c;
          puVar2[5] = uStack_18;
          param_2[1] = param_2[1] + 0x18;
          uVar4 = 0xf;
        }
        uStack_8 = uStack_8 & 0xffffff00;
        if (0xf < uVar4) {
          uVar10 = uVar4 + 1;
          uVar9 = uStack_2c;
          if (0xfff < uVar10) {
            uVar9 = *(uint *)(uStack_2c - 4);
            uVar10 = uVar4 + 0x24;
            if (0x1f < (uStack_2c - uVar9) - 4) {
              func_0x01146f18();
              pcVar3 = (code *)swi(3);
              (*pcVar3)();
              return;
            }
          }
          func_0x0114033a(uVar9,uVar10);
        }
      }
      piVar8 = (int *)(iVar5 + 0x20);
      if (0xf < *(uint *)(iVar5 + 0x34)) {
        piVar8 = (int *)*piVar8;
      }
      iVar5 = func_0x010f09e0(piVar8);
    }
  }
  *unaff_FS_OFFSET = iStack_10;
  func_0x01140356(puVar11);
  return;
}
