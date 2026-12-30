n09_any N09_REC_00694390(...);
void __fastcall N09_00694390(int param_1)
{
  short sVar1;
  short *psVar2;
  int iVar3;
  code *pcVar4;
  int iVar5;
  short *psVar6;
  int *piVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int *piVar11;
  int *unaff_FS_OFFSET;
  uint uStack_48;
  uint auStack_44 [4];
  undefined4 uStack_34;
  uint uStack_30;
  uint auStack_2c [4];
  undefined4 uStack_1c;
  uint uStack_18;
  uint uStack_14;
  int aiStack_10 [3];
  aiStack_10[2] = 0xffffffff;
  aiStack_10[1] = 0x11d0c48;
  aiStack_10[0] = *unaff_FS_OFFSET;
  uStack_14 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  *unaff_FS_OFFSET = (int)aiStack_10;
  *(undefined4 *)(param_1 + 0xc) = 0x51300;
  func_0x007cc5c0(0x147eff0,4,uStack_14);
  piVar11 = (int *)(param_1 + 0x40);
  uStack_48 = 0;
  do {
    psVar2 = *(short **)(uStack_48 + 0x25c6d08);
    auStack_2c[0] = auStack_2c[0] & 0xffff0000;
    uStack_1c = 0;
    uStack_18 = 7;
    psVar6 = psVar2;
    do {
      sVar1 = *psVar6;
      psVar6 = psVar6 + 1;
    } while (sVar1 != 0);
    func_0x00e4ffd0(psVar2,(int)psVar6 - (int)(psVar2 + 1) >> 1);
    aiStack_10[2] = 0;
    piVar7 = (int *)func_0x00e80ae0(auStack_44,auStack_2c);
    if (piVar11 != piVar7) {
      uVar10 = piVar11[5];
      if (0xf < uVar10) {
        iVar3 = *piVar11;
        uVar9 = uVar10 + 1;
        iVar8 = iVar3;
        if (0xfff < uVar9) {
          iVar8 = *(int *)(iVar3 + -4);
          uVar9 = uVar10 + 0x24;
          if (0x1f < (iVar3 - iVar8) - 4U) goto code_r0x00e5454e;
        }
        func_0x0114033a(iVar8,uVar9);
      }
      piVar11[4] = 0;
      piVar11[5] = 0xf;
      *(undefined1 *)piVar11 = 0;
      iVar3 = piVar7[1];
      iVar8 = piVar7[2];
      iVar5 = piVar7[3];
      *piVar11 = *piVar7;
      piVar11[1] = iVar3;
      piVar11[2] = iVar8;
      piVar11[3] = iVar5;
      iVar3 = piVar7[5];
      piVar11[4] = piVar7[4];
      piVar11[5] = iVar3;
      piVar7[4] = 0;
      piVar7[5] = 0xf;
      *(undefined1 *)piVar7 = 0;
    }
    if (0xf < uStack_30) {
      uVar9 = uStack_30 + 1;
      uVar10 = auStack_44[0];
      if (0xfff < uVar9) {
        uVar10 = *(uint *)(auStack_44[0] - 4);
        uVar9 = uStack_30 + 0x24;
        if (0x1f < (auStack_44[0] - uVar10) - 4) goto code_r0x00e5454e;
      }
      func_0x0114033a(uVar10,uVar9);
    }
    uStack_34 = 0;
    uStack_30 = 0xf;
    auStack_44[0] = auStack_44[0] & 0xffffff00;
    aiStack_10[2] = 0xffffffff;
    if (7 < uStack_18) {
      uVar10 = uStack_18 * 2 + 2;
      uVar9 = auStack_2c[0];
      if (0xfff < uVar10) {
        uVar9 = *(uint *)(auStack_2c[0] - 4);
        uVar10 = uStack_18 * 2 + 0x25;
        if (0x1f < (auStack_2c[0] - uVar9) - 4) {
code_r0x00e5454e:
          func_0x01146f18();
          pcVar4 = (code *)swi(3);
          (*pcVar4)();
          return;
        }
      }
      func_0x0114033a(uVar9,uVar10);
    }
    piVar11 = piVar11 + 6;
    uStack_48 = uStack_48 + 4;
    if (0x13 < uStack_48) {
      *unaff_FS_OFFSET = aiStack_10[0];
      func_0x01140356();
      return;
    }
  } while( true );
}
