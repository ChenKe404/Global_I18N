#ifndef GAME_REG_H
#define GAME_REG_H

struct CReg {
	CReg();
	~CReg();
	int Open(HKEY hKey, const char* lpSubKey, int a4);
	int Close();
	int ReadValue(const char* key, int* out);
	int ReadStr(const char* key, char** out);
};

#endif // GAME_REG_H