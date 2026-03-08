#ifndef REG_HPP
#define REG_HPP

struct CReg {
	~CReg() {
		Close();
	}

	inline bool Create(HKEY hKey, const char* subKey) {
		Close();
		DWORD lpdwDisposition = REG_OPENED_EXISTING_KEY;
		return RegCreateKeyExA(hKey, subKey, 0, NULL, 0, KEY_ALL_ACCESS, NULL, &this->hKey, &lpdwDisposition) == ERROR_SUCCESS;
	}

	inline bool Open(HKEY hKey, const char* subKey, int samDesired = KEY_ALL_ACCESS) {
		Close();
		return RegOpenKeyExA(hKey, subKey, 0, samDesired, &this->hKey) == ERROR_SUCCESS;
	}

	inline void Close() {
		if (hKey ) RegCloseKey(hKey);
		hKey = 0;
	}

	inline bool Read(const char* name, int& out) {
		if (!hKey) return false;
		DWORD type = REG_DWORD, cbData = 4;
		return RegQueryValueExA(hKey, name, 0, &type, (BYTE*) & out, &cbData) == ERROR_SUCCESS;
	}

	inline int Read(const char* name, char* out, int capacity) {
		if (!hKey) return false;
		DWORD type = REG_SZ, cbData = capacity;
		return RegGetValueA(hKey, 0, name, RRF_RT_REG_SZ, &type, out, &cbData) == ERROR_SUCCESS ? cbData : 0;
	}

	inline bool Set(const char* name, DWORD value) {
		if (!hKey) return false;
		return RegSetValueExA(hKey, name, 0, REG_DWORD, (const BYTE*)&value, sizeof(DWORD)) == ERROR_SUCCESS;
	}

	inline bool Set(const char* name, const char* data, int size) {
		if (!hKey) return false;
		return RegSetKeyValueA(hKey, 0, name, REG_SZ, (const BYTE*)data, size) == ERROR_SUCCESS;
	}
private:
	HKEY hKey = 0;
};

constexpr auto GAME_REG_SETTINGS = "SOFTWARE\\Pivotal\\Conflict Global\\Device Settings";
inline bool OpenGameReg(CReg& reg) {
	return reg.Open(HKEY_LOCAL_MACHINE, GAME_REG_SETTINGS);
}

#endif // REG_HPP