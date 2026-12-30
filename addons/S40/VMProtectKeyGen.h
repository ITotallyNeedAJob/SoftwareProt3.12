#ifndef VMPROTECT_KEYGEN_H
#define VMPROTECT_KEYGEN_H
#include <stddef.h>
#include <wchar.h>
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef unsigned char vmp_byte;
#if defined(_M_IX86) || defined(__i386__)
#define VMP_KG_API __stdcall
#else
#define VMP_KG_API
#endif
typedef enum {
ALL_RIGHT=0,
UNSUPPORTED_ALGORITHM=1,
UNSUPPORTED_NUMBER_OF_BITS=2,
USER_NAME_IS_TOO_LONG=3,
EMAIL_IS_TOO_LONG=4,
USER_DATA_IS_TOO_LONG=5,
HWID_HAS_BAD_SIZE=6,
PRODUCT_CODE_HAS_BAD_SIZE=7,
SERIAL_NUMBER_TOO_LONG=8,
BAD_PRODUCT_INFO=9,
BAD_SERIAL_NUMBER_INFO=10,
BAD_SERIAL_NUMBER_CONTAINER=11,
NOT_EMPTY_SERIAL_NUMBER_CONTAINER=12,
BAD_PRIVATE_EXPONENT=13,
BAD_MODULUS=14,
HWID_IS_TOO_LONG=15
} VMProtectErrors;
typedef enum {
HAS_USER_NAME=0x1,
HAS_EMAIL=0x2,
HAS_EXP_DATE=0x4,
HAS_MAX_BUILD_DATE=0x8,
HAS_TIME_LIMIT=0x10,
HAS_HARDWARE_ID=0x20,
HAS_USER_DATA=0x40,
SN_FLAGS_PADDING=0xFFFFFFFF
} VMProtectSerialNumberFlags;
typedef enum {
ALGORITHM_RSA=0,
ALGORITHM_PADDING=0xFFFFFFFF
} VMProtectAlgorithms;
#define MAKEDATE(y,m,d) (DWORD)(((y)<<16)+((m)<<8)+(d))
#pragma pack(push,1)
typedef struct {
VMProtectAlgorithms algorithm;
size_t nBits;
size_t nPrivateSize;
vmp_byte *pPrivate;
size_t nModulusSize;
vmp_byte *pModulus;
size_t nProductCodeSize;
vmp_byte *pProductCode;
} VMProtectProductInfo;
typedef struct {
INT flags;
wchar_t *pUserName;
wchar_t *pEMail;
DWORD dwExpDate;
DWORD dwMaxBuildDate;
BYTE nRunningTimeLimit;
char *pHardwareID;
size_t nUserDataLength;
BYTE *pUserData;
} VMProtectSerialNumberInfo;
#pragma pack(pop)
VMProtectErrors VMP_KG_API VMProtectGenerateSerialNumber(VMProtectProductInfo *pProductInfo,VMProtectSerialNumberInfo *pSerialInfo,char **pSerialNumber);
void VMP_KG_API VMProtectFreeSerialNumberMemory(char *pSerialNumber);
#endif
