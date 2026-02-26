#include "reg.h"
#include <hack/patch.h>

DEF_IMP(CReg::CReg(
),0x00562A2A)

DEF_IMP(CReg::~CReg(
),0x00562B79)

DEF_IMP(int CReg::Open(
	HKEY hKey, const char* lpSubKey, int a4
),0x00562BE1)

DEF_IMP(int CReg::Close(
),0x00562A37)

DEF_IMP(int CReg::ReadValue(
	const char* key, int* out
),0x00562A5C)

DEF_IMP(int CReg::ReadStr(
	const char* key, char** out
),0x00562AB2)