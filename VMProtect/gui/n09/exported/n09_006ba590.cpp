n09_any N09_REC_006BA590(...);
int N09_006BA590(undefined4 *param_1)
{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  iVar6 = 0x14829f0;
  while( true ) {
    pcVar2 = *(char **)(iVar6 + 4);
    pcVar3 = pcVar2;
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    puVar5 = param_1;
    if (0xf < (uint)param_1[5]) {
      puVar5 = (undefined4 *)*param_1;
    }
    iVar4 = func_0x00e4ae60(puVar5,param_1[4],pcVar2,(int)pcVar3 - (int)(pcVar2 + 1));
    if (iVar4 == 0) break;
    iVar6 = iVar6 + 0x10;
    if (iVar6 == 0x1482bb0) {
      return 0;
    }
  }
  return iVar6;
}
