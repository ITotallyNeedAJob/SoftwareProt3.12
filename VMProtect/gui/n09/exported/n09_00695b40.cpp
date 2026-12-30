n09_any N09_REC_00695B40(...);
void __thiscall N09_00695B40(int *param_1,int param_2)
{
  uint *puVar1;
  char cVar2;
  code *pcVar3;
  int iVar4;
  undefined4 *puVar5;
  char *pcVar6;
  uint uVar7;
  int *piVar8;
  char *pcVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  undefined4 uStack_24;
  uint uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  uint uStack_c;
  uint uStack_8;
  uStack_8 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  if (*(int *)(param_2 + 0x24) != 0) {
    iVar4 = func_0x010f05f0(0x147e894);
    while (iVar4 != 0) {
      puVar5 = (undefined4 *)func_0x0114030a(0x68);
      if (puVar5 == (undefined4 *)0x0) {
        puVar5 = (undefined4 *)0x0;
      }
      else {
        *puVar5 = 0;
        *puVar5 = 0x147e9ac;
        puVar5[1] = param_1;
        puVar5[2] = 0xffffffff;
        puVar5[7] = 0;
        puVar5[8] = 0xf;
        *(undefined1 *)(puVar5 + 3) = 0;
        puVar5[0xd] = 0;
        puVar5[0xe] = 0xf;
        *(undefined1 *)(puVar5 + 9) = 0;
        puVar5[0xf] = 0;
        *(undefined1 *)(puVar5 + 0x10) = 0;
        puVar5[0x11] = 0;
        puVar5[0x12] = 0;
        puVar5[0x13] = 0;
        puVar5[0x14] = 0;
        puVar5[0x15] = 0;
        puVar5[0x16] = 0;
        puVar5[0x17] = 0;
        puVar5[0x18] = 0;
        puVar5[0x19] = 0;
      }
      uStack_24 = 0;
      func_0x010f1370(0x147ea78,&uStack_24);
      puVar5[2] = uStack_24;
      func_0x00e4dca0(0x147ea7c,puVar5 + 3);
      uStack_24 = 0;
      func_0x010f1370(0x147ea84,&uStack_24);
      puVar5[0xf] = uStack_24;
      *(undefined1 *)(puVar5 + 0x10) = 1;
      func_0x010f1210(0x147ea90,puVar5 + 0x10);
      pcVar6 = (char *)func_0x010f0660();
      if (pcVar6 != (char *)0x0) {
        uStack_10 = 0;
        uStack_c = 0xf;
        uStack_20 = uStack_20 & 0xffffff00;
        pcVar9 = pcVar6;
        do {
          cVar2 = *pcVar9;
          pcVar9 = pcVar9 + 1;
        } while (cVar2 != '\0');
        func_0x007cc5c0(pcVar6,(int)pcVar9 - (int)(pcVar6 + 1));
        puVar1 = puVar5 + 9;
        if (puVar1 == &uStack_20) {
          if (0xf < uStack_c) {
            uVar12 = uStack_c + 1;
            uVar11 = uStack_20;
            if (0xfff < uVar12) {
              uVar11 = *(uint *)(uStack_20 - 4);
              uVar12 = uStack_c + 0x24;
              if (0x1f < (uStack_20 - uVar11) - 4) goto code_r0x00e55d89;
            }
            func_0x0114033a(uVar11,uVar12);
          }
        }
        else {
          uVar11 = puVar5[0xe];
          if (0xf < uVar11) {
            uVar12 = *puVar1;
            uVar10 = uVar11 + 1;
            uVar7 = uVar12;
            if (0xfff < uVar10) {
              uVar7 = *(uint *)(uVar12 - 4);
              uVar10 = uVar11 + 0x24;
              if (0x1f < (uVar12 - uVar7) - 4) {
code_r0x00e55d89:
                func_0x01146f18();
                pcVar3 = (code *)swi(3);
                (*pcVar3)();
                return;
              }
            }
            func_0x0114033a(uVar7,uVar10);
          }
          puVar5[0xd] = 0;
          puVar5[0xe] = 0xf;
          *puVar1 = uStack_20;
          puVar5[10] = uStack_1c;
          puVar5[0xb] = uStack_18;
          puVar5[0xc] = uStack_14;
          puVar5[0xd] = uStack_10;
          puVar5[0xe] = uStack_c;
        }
      }
      func_0x00e51110();
      (**(code **)(*param_1 + 0xc))(puVar5);
      piVar8 = (int *)(iVar4 + 0x20);
      if (0xf < *(uint *)(iVar4 + 0x34)) {
        piVar8 = (int *)*piVar8;
      }
      iVar4 = func_0x010f09e0(piVar8);
    }
  }
  func_0x01140356();
  return;
}
