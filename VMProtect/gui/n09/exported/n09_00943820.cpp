n09_any N09_REC_00943820(...);
void N09_00943820(int param_1,undefined4 param_2,undefined4 param_3)
{
  char cVar1;
  char *pcVar2;
  char acStack_20 [24];
  uint uStack_8;
  uStack_8 = uRam025cbeb4 ^ (uint)&stack0xfffffffc;
  func_0x00e2b1e0(acStack_20,0x15,0x147edbc,param_2,param_3);
  pcVar2 = acStack_20;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if ((*(int *)(param_1 + 0x14) == 0) && (*(int *)(param_1 + 0x18) == 0)) {
    (**(code **)(param_1 + 0xc))
              (acStack_20,(int)pcVar2 - (int)(acStack_20 + 1),*(undefined4 *)(param_1 + 8));
  }
  func_0x01140356();
  return;
}
