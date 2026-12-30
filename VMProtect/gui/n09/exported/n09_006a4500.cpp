n09_any N09_REC_006A4500(...);
void __thiscall N09_006A4500(int param_1,int *param_2)
{
  code *pcVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined4 *puVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  undefined4 *puVar11;
  int *unaff_FS_OFFSET;
  uint uStack_48;
  int aiStack_44 [5];
  uint uStack_30;
  uint auStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [3];
  aiStack_10[2] = 0xffffffff;
  aiStack_10[1] = 0x11d0e18;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uVar5 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  puVar11 = (undefined4 *)(param_1 + 0x1a70);
  uStack_48 = 0;
  uStack_14 = uVar5;
  do {
    puVar6 = puVar11;
    if (0xf < (uint)puVar11[5]) {
      puVar6 = (undefined4 *)*puVar11;
    }
    puVar6 = (undefined4 *)
             (**(code **)(*param_2 + 0x1c))
                       (aiStack_44,0x1481e2c,*(undefined4 *)(uStack_48 + 0x1480a0c),puVar6,uVar5);
    aiStack_10[2] = 0;
    if (0xf < (uint)puVar6[5]) {
      puVar6 = (undefined4 *)*puVar6;
    }
    puVar6 = (undefined4 *)func_0x00e646d0(auStack_2c,puVar6);
    if (puVar11 + -0x69c != puVar6) {
      uVar10 = puVar11[-0x697];
      if (0xf < uVar10) {
        iVar9 = puVar11[-0x69c];
        uVar8 = uVar10 + 1;
        iVar7 = iVar9;
        if (0xfff < uVar8) {
          iVar7 = *(int *)(iVar9 + -4);
          uVar8 = uVar10 + 0x24;
          if (0x1f < (iVar9 - iVar7) - 4U) goto code_r0x00e646be;
        }
        func_0x0114033a(iVar7,uVar8);
      }
      puVar11[-0x698] = 0;
      puVar11[-0x697] = 0xf;
      *(undefined1 *)(puVar11 + -0x69c) = 0;
      uVar2 = puVar6[1];
      uVar3 = puVar6[2];
      uVar4 = puVar6[3];
      puVar11[-0x69c] = *puVar6;
      puVar11[-0x69b] = uVar2;
      puVar11[-0x69a] = uVar3;
      puVar11[-0x699] = uVar4;
      uVar2 = puVar6[5];
      puVar11[-0x698] = puVar6[4];
      puVar11[-0x697] = uVar2;
      puVar6[4] = 0;
      puVar6[5] = 0xf;
      *(undefined1 *)puVar6 = 0;
    }
    if (0xf < uStack_18) {
      uVar8 = uStack_18 + 1;
      uVar10 = auStack_2c[0];
      if (0xfff < uVar8) {
        uVar10 = *(uint *)(auStack_2c[0] - 4);
        uVar8 = uStack_18 + 0x24;
        if (0x1f < (auStack_2c[0] - uVar10) - 4) goto code_r0x00e646be;
      }
      func_0x0114033a(uVar10,uVar8);
    }
    uStack_1c = 0;
    uStack_18 = 0xf;
    auStack_2c[0] = auStack_2c[0] & 0xffffff00;
    aiStack_10[2] = 0xffffffff;
    if (0xf < uStack_30) {
      uVar10 = uStack_30 + 1;
      iVar9 = aiStack_44[0];
      if (0xfff < uVar10) {
        iVar9 = *(int *)(aiStack_44[0] + -4);
        uVar10 = uStack_30 + 0x24;
        if (0x1f < (aiStack_44[0] - iVar9) - 4U) {
code_r0x00e646be:
          func_0x01146f18();
          pcVar1 = (code *)swi(3);
          (*pcVar1)();
          return;
        }
      }
      func_0x0114033a(iVar9,uVar10);
    }
    puVar11 = puVar11 + 6;
    uStack_48 = uStack_48 + 8;
    if (0x8cf < uStack_48) {
      *unaff_FS_OFFSET = aiStack_10[0];
      func_0x01140356();
      return;
    }
  } while( true );
}
