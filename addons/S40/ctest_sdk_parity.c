#define VMP_SDK_IMPLEMENTATION
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "VMProtectSDK.h"
#include "VMProtectKeyGen.h"
#include "VMProtectConstants.h"
enum {
SDK_UNIQUE_EXPORTS=28,
SDK_PE_FIXTURES=4,
SDK_PE_ROWS_4=112,
SDK_MARKER_ROWS=28,
SDK_COFF_DECORATIONS=28,
SDK_POSIX_BINARIES=7,
KEYGEN_UNIQUE_EXPORTS=2,
KEYGEN_OBSERVED_PE_ROWS=2,
KEYGEN_REPORTED_PE_ROWS=4,
TOTAL_DECLARED_EXPORTS=30,
ORIGINAL_EXE_EXPORTS=0
};
static const char *const sdk_exports[SDK_UNIQUE_EXPORTS]={
"VMProtectFunction",
"VMProtectFunctionVirtualization",
"VMProtectFunctionMutation",
"VMProtectFunctionUltra",
"VMProtectFunctionVirtualizationLockByKey",
"VMProtectFunctionUltraLockByKey",
"VMProtectBegin",
"VMProtectBeginVirtualization",
"VMProtectBeginMutation",
"VMProtectBeginUltra",
"VMProtectBeginVirtualizationLockByKey",
"VMProtectBeginUltraLockByKey",
"VMProtectEnd",
"VMProtectIsProtected",
"VMProtectIsDebuggerPresent",
"VMProtectIsVirtualMachinePresent",
"VMProtectIsValidImageCRC",
"VMProtectDecryptStringA",
"VMProtectDecryptStringW",
"VMProtectFreeString",
"VMProtectSetSerialNumber",
"VMProtectGetSerialNumberState",
"VMProtectGetSerialNumberData",
"VMProtectGetCurrentHWID",
"VMProtectActivateLicense",
"VMProtectDeactivateLicense",
"VMProtectGetOfflineActivationString",
"VMProtectGetOfflineDeactivationString"
};
static const char *const keygen_exports[KEYGEN_UNIQUE_EXPORTS]={
"VMProtectGenerateSerialNumber",
"VMProtectFreeSerialNumberMemory"
};
_Static_assert(sizeof(sdk_exports)/sizeof(sdk_exports[0])==SDK_UNIQUE_EXPORTS,"");
_Static_assert(sizeof(keygen_exports)/sizeof(keygen_exports[0])==KEYGEN_UNIQUE_EXPORTS,"");
_Static_assert(SDK_PE_FIXTURES*SDK_UNIQUE_EXPORTS==SDK_PE_ROWS_4,"");
_Static_assert(SDK_POSIX_BINARIES*SDK_UNIQUE_EXPORTS==196,"");
_Static_assert(KEYGEN_UNIQUE_EXPORTS==KEYGEN_OBSERVED_PE_ROWS,"");
_Static_assert(KEYGEN_UNIQUE_EXPORTS*2==KEYGEN_REPORTED_PE_ROWS,"");
_Static_assert(SDK_UNIQUE_EXPORTS+KEYGEN_UNIQUE_EXPORTS==TOTAL_DECLARED_EXPORTS,"");
_Static_assert(sizeof(&VMProtectFunction)==sizeof(void(*)(void)),"");
_Static_assert(sizeof(&VMProtectFunctionVirtualization)==sizeof(void(*)(void)),"");
_Static_assert(sizeof(&VMProtectFunctionMutation)==sizeof(void(*)(void)),"");
_Static_assert(sizeof(&VMProtectFunctionUltra)==sizeof(void(*)(void)),"");
_Static_assert(sizeof(&VMProtectFunctionVirtualizationLockByKey)==sizeof(void(*)(void)),"");
_Static_assert(sizeof(&VMProtectFunctionUltraLockByKey)==sizeof(void(*)(void)),"");
_Static_assert(sizeof(&VMProtectBegin)==sizeof(void(*)(const char *)),"");
_Static_assert(sizeof(&VMProtectBeginVirtualization)==sizeof(void(*)(const char *)),"");
_Static_assert(sizeof(&VMProtectBeginMutation)==sizeof(void(*)(const char *)),"");
_Static_assert(sizeof(&VMProtectBeginUltra)==sizeof(void(*)(const char *)),"");
_Static_assert(sizeof(&VMProtectBeginVirtualizationLockByKey)==sizeof(void(*)(const char *)),"");
_Static_assert(sizeof(&VMProtectBeginUltraLockByKey)==sizeof(void(*)(const char *)),"");
_Static_assert(sizeof(&VMProtectEnd)==sizeof(void(*)(void)),"");
_Static_assert(sizeof(&VMProtectIsProtected)==sizeof(bool(*)(void)),"");
_Static_assert(sizeof(&VMProtectIsDebuggerPresent)==sizeof(bool(*)(bool)),"");
_Static_assert(sizeof(&VMProtectIsVirtualMachinePresent)==sizeof(bool(*)(void)),"");
_Static_assert(sizeof(&VMProtectIsValidImageCRC)==sizeof(bool(*)(void)),"");
_Static_assert(sizeof(&VMProtectDecryptStringA)==sizeof(const char*(*)(const char *)),"");
_Static_assert(sizeof(&VMProtectDecryptStringW)==sizeof(const VMP_WCHAR*(*)(const VMP_WCHAR *)),"");
_Static_assert(sizeof(&VMProtectFreeString)==sizeof(bool(*)(const void *)),"");
_Static_assert(sizeof(&VMProtectSetSerialNumber)==sizeof(int(*)(const char *)),"");
_Static_assert(sizeof(&VMProtectGetSerialNumberState)==sizeof(int(*)(void)),"");
_Static_assert(sizeof(&VMProtectGetSerialNumberData)==sizeof(bool(*)(VMProtectSerialNumberData *,int)),"");
_Static_assert(sizeof(&VMProtectGetCurrentHWID)==sizeof(int(*)(char *,int)),"");
_Static_assert(sizeof(&VMProtectActivateLicense)==sizeof(int(*)(const char *,char *,int)),"");
_Static_assert(sizeof(&VMProtectDeactivateLicense)==sizeof(int(*)(const char *)),"");
_Static_assert(sizeof(&VMProtectGetOfflineActivationString)==sizeof(int(*)(const char *,char *,int)),"");
_Static_assert(sizeof(&VMProtectGetOfflineDeactivationString)==sizeof(int(*)(const char *,char *,int)),"");
_Static_assert(sizeof(&VMProtectGenerateSerialNumber)==sizeof(VMProtectErrors(VMP_KG_API *)(VMProtectProductInfo *,VMProtectSerialNumberInfo *,char **)),"");
_Static_assert(sizeof(&VMProtectFreeSerialNumberMemory)==sizeof(void(VMP_KG_API *)(char *)),"");
_Static_assert(SERIAL_STATE_SUCCESS==0,"");
_Static_assert(SERIAL_STATE_FLAG_CORRUPTED==0x1,"");
_Static_assert(SERIAL_STATE_FLAG_INVALID==0x2,"");
_Static_assert(SERIAL_STATE_FLAG_BLACKLISTED==0x4,"");
_Static_assert(SERIAL_STATE_FLAG_DATE_EXPIRED==0x8,"");
_Static_assert(SERIAL_STATE_FLAG_RUNNING_TIME_OVER==0x10,"");
_Static_assert(SERIAL_STATE_FLAG_BAD_HWID==0x20,"");
_Static_assert(SERIAL_STATE_FLAG_MAX_BUILD_EXPIRED==0x40,"");
_Static_assert(ACTIVATION_OK==0,"");
_Static_assert(ACTIVATION_SMALL_BUFFER==1,"");
_Static_assert(ACTIVATION_NO_CONNECTION==2,"");
_Static_assert(ACTIVATION_BAD_REPLY==3,"");
_Static_assert(ACTIVATION_BANNED==4,"");
_Static_assert(ACTIVATION_CORRUPTED==5,"");
_Static_assert(ACTIVATION_BAD_CODE==6,"");
_Static_assert(ACTIVATION_ALREADY_USED==7,"");
_Static_assert(ACTIVATION_SERIAL_UNKNOWN==8,"");
_Static_assert(ACTIVATION_EXPIRED==9,"");
_Static_assert(ACTIVATION_NOT_AVAILABLE==10,"");
_Static_assert(sizeof(VMProtectDate)==4,"");
_Static_assert(sizeof(VMProtectSerialNumberData)==1296,"");
_Static_assert(ALL_RIGHT==0,"");
_Static_assert(UNSUPPORTED_ALGORITHM==1,"");
_Static_assert(UNSUPPORTED_NUMBER_OF_BITS==2,"");
_Static_assert(USER_NAME_IS_TOO_LONG==3,"");
_Static_assert(EMAIL_IS_TOO_LONG==4,"");
_Static_assert(USER_DATA_IS_TOO_LONG==5,"");
_Static_assert(HWID_HAS_BAD_SIZE==6,"");
_Static_assert(PRODUCT_CODE_HAS_BAD_SIZE==7,"");
_Static_assert(SERIAL_NUMBER_TOO_LONG==8,"");
_Static_assert(BAD_PRODUCT_INFO==9,"");
_Static_assert(BAD_SERIAL_NUMBER_INFO==10,"");
_Static_assert(BAD_SERIAL_NUMBER_CONTAINER==11,"");
_Static_assert(NOT_EMPTY_SERIAL_NUMBER_CONTAINER==12,"");
_Static_assert(BAD_PRIVATE_EXPONENT==13,"");
_Static_assert(BAD_MODULUS==14,"");
_Static_assert(HWID_IS_TOO_LONG==15,"");
_Static_assert(HAS_USER_NAME==0x1,"");
_Static_assert(HAS_EMAIL==0x2,"");
_Static_assert(HAS_EXP_DATE==0x4,"");
_Static_assert(HAS_MAX_BUILD_DATE==0x8,"");
_Static_assert(HAS_TIME_LIMIT==0x10,"");
_Static_assert(HAS_HARDWARE_ID==0x20,"");
_Static_assert(HAS_USER_DATA==0x40,"");
_Static_assert(SN_FLAGS_PADDING==0xFFFFFFFFu,"");
_Static_assert(ALGORITHM_RSA==0,"");
_Static_assert(ALGORITHM_PADDING==0xFFFFFFFFu,"");
_Static_assert(MAKEDATE(2026,11,25)==0x07EA0B19u,"");
_Static_assert(VMP_MARKER_COUNTER_OFFSET==0x34,"");
_Static_assert(VMP_MARKER_ID_FIRST==1,"");
_Static_assert(VMP_KEYGEN_GENERATE_ORDINAL==2,"");
_Static_assert(VMP_KEYGEN_GENERATE_RVA==0x16e0,"");
_Static_assert(VMP_KEYGEN_GENERATE_RET==0xc,"");
_Static_assert(VMP_KEYGEN_FREE_ORDINAL==1,"");
_Static_assert(VMP_KEYGEN_FREE_RVA==0x1a80,"");
_Static_assert(VMP_KEYGEN_FREE_RET==0x4,"");
_Static_assert(sizeof(VMP_MARKER_AUTONAME)==18,"");
_Static_assert(sizeof(VMP_MARKER_NAMED)==21,"");
_Static_assert(VMP_PROTECT_NONE==0,"");
_Static_assert(VMP_PROTECT_PACK==0x100,"");
_Static_assert(VMP_PROTECT_IMPORT_PROTECTION==0x200,"");
_Static_assert(VMP_PROTECT_MEMORY_PROTECTION==0x1000,"");
_Static_assert(VMP_PROTECT_RESOURCE_PROTECTION==0x10000,"");
_Static_assert(VMP_PROTECT_CHECK_DEBUGGER==0x400,"");
_Static_assert(VMP_PROTECT_CHECK_KERNEL_DEBUGGER==0x20000,"");
_Static_assert(VMP_PROTECT_CHECK_VIRTUAL_MACHINE==0x800,"");
_Static_assert(VMP_PROTECT_STRIP_FIXUPS==0x8000,"");
_Static_assert(VMP_PROTECT_STRIP_DEBUG_INFO==0x40000,"");
_Static_assert(VMP_PROTECT_CET_COMPAT==0x100000,"");
_Static_assert(VMP_SECTION_TYPE==0xff,"");
_Static_assert(VMP_SECTION_ATTRIBUTES==0xffffff00u,"");
_Static_assert(VMP_SECTION_S_REGULAR==0,"");
_Static_assert(VMP_SECTION_S_INIT_FUNC_OFFSETS==0x16,"");
_Static_assert(VMP_SECTION_ATTR_USR==0xff000000u,"");
_Static_assert(VMP_SECTION_ATTR_PURE_INSTRUCTIONS==0x80000000u,"");
_Static_assert(VMP_SECTION_ATTR_SYS==0xffff00,"");
_Static_assert(VMP_SECTION_ATTR_LOC_RELOC==0x100,"");
int main(void)
{
size_t i;
int bad=0;
for(i=0;i<SDK_UNIQUE_EXPORTS;++i){
if(sdk_exports[i]==0||strncmp(sdk_exports[i],"VMProtect",9)!=0)bad=1;
}
for(i=0;i<KEYGEN_UNIQUE_EXPORTS;++i){
if(keygen_exports[i]==0||strncmp(keygen_exports[i],"VMProtect",9)!=0)bad=1;
}
return bad;
}
