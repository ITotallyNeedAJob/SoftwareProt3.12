n09_any N09_REC_006A5280(...);
void __thiscall N09_006A5280(int param_1,uint param_2)
{
  code *pcVar1;
  uint uVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined1 *puVar6;
  byte *pbVar7;
  undefined1 uVar8;
  undefined1 auStack_10 [12];
  uVar2 = param_2;
  uVar8 = (undefined1)param_2;
  if (param_2 < 0x80) {
    puVar6 = *(undefined1 **)(param_1 + 4);
    param_2 = uVar2;
  }
  else {
    bVar3 = (byte)(param_2 >> 8);
    if (param_2 < 0x4000) {
      pbVar7 = *(byte **)(param_1 + 4);
      param_2._0_1_ = bVar3 | 0x80;
      if (*(byte **)(param_1 + 8) != pbVar7) {
        *pbVar7 = bVar3 | 0x80;
        *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
        puVar6 = *(undefined1 **)(param_1 + 4);
        param_2 = uVar2;
        goto code_r0x00e6529b;
      }
    }
    else {
      if (0x1ffffff < param_2) {
        func_0x007d15d0(0x1481e34);
        func_0x01142788(auStack_10,0x2575834);
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
      pbVar7 = *(byte **)(param_1 + 4);
      bVar4 = (byte)(param_2 >> 0x18);
      param_2 = CONCAT31(param_2._1_3_,bVar4) | 0xc0;
      if (*(byte **)(param_1 + 8) == pbVar7) {
        func_0x00e48670(pbVar7,&param_2);
      }
      else {
        *pbVar7 = bVar4 | 0xc0;
        *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
      }
      puVar6 = *(undefined1 **)(param_1 + 4);
      uVar5 = (undefined1)(uVar2 >> 0x10);
      if (*(undefined1 **)(param_1 + 8) == puVar6) {
        param_2._0_1_ = uVar5;
        func_0x00e48670(puVar6,&param_2);
      }
      else {
        *puVar6 = uVar5;
        *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
      }
      pbVar7 = *(byte **)(param_1 + 4);
      param_2._0_1_ = bVar3;
      if (*(byte **)(param_1 + 8) != pbVar7) {
        *pbVar7 = bVar3;
        *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
        puVar6 = *(undefined1 **)(param_1 + 4);
        param_2 = CONCAT31(param_2._1_3_,uVar8);
        goto code_r0x00e6529b;
      }
    }
    func_0x00e48670(pbVar7,&param_2);
    puVar6 = *(undefined1 **)(param_1 + 4);
    param_2 = CONCAT31(param_2._1_3_,uVar8);
  }
code_r0x00e6529b:
  if (*(undefined1 **)(param_1 + 8) != puVar6) {
    *puVar6 = uVar8;
    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
    return;
  }
  func_0x00e48670(puVar6,&param_2);
  return;
}
