#include "game/definitions.h"
#include "game/file/FileCache2.h"
#include <hack/hook.h>

/*
struct HashMap : std::map<uint32_t,std::string>
{
	HashMap()
	{
		std::ifstream fi;
		fi.open(g_module_dir + "hash.map");
		std::string line;
		char* end;
		while (std::getline(fi, line))
		{
			auto pos = line.find('|');
			if (pos == line.npos)
				continue;
			auto k = line.substr(0, pos);
			auto v = line.substr(pos + 1);
			trim(k);
			trim(v);
			auto hash = std::strtoul(k.c_str(), &end, 16);
			(*this)[hash] = v;
		}
	}

	~HashMap()
	{
		char tmp[64];
		std::ofstream fo;
		fo.open(g_module_dir + "hash.map");
		for (auto& it: *this)
		{
			snprintf(tmp, 64, "%x | ", it.first);
			fo.write(tmp, strlen(tmp));
			fo.write(it.second.c_str(), it.second.size());
			fo.write("\n", 1);
		}
		fo.close();
	}
};

static HashMap g_hash_map;

// 获取文件名和其对应的hash值
uint32_t __stdcall handle_hash(uint32_t hash,const char* filename)
{
	g_hash_map[hash] = filename;
	return hash;
}

NAKED_FUNC_NOINLINE
int patch_StrHash()
{
	static const char* filename;
	__asm {
		mov filename, eax

		push eax
		mov ecx, 0x0056193A
		call ecx	// StrHash

		mov ecx, [ebp + 8]
		push filename	// filename
		push eax	// hash
		call handle_hash

		mov ecx, 0x00521659
		jmp ecx
	}
}
*/

template<int N>
static wchar_t* __cdecl My_CopyAnsiToWide(wchar_t* dst, const char* src) {
	std::wstring wstr;
	multi_to_wide(src, wstr);
	wcscpy_s(dst, N, wstr.c_str());
	return dst;
}

template<int N>
static char* __cdecl My_CopyWideToAnsi(char* dst, const wchar_t* src) {
	std::string str;
	wide_to_multi(src, str);
	strcpy_s(dst, N, str.c_str());
	return dst;
}

static int __cdecl My_swprintf(char* buffer, const char* fmt, cwstr a1, cwstr a2, int a3) {
	std::wstring wstr;
	multi_to_wide(fmt, wstr);
	return wsprintfW((wchar_t*)buffer, wstr.c_str(), a1, a2, a3);
}

NAKED_FUNC_NOINLINE
static void patch_CopyWideToAnsi() {
	static auto fn = My_CopyWideToAnsi<32>; // 具体多少容量不清楚, 应该有32个字符
	__asm {
		mov  esi, fn
		pop  ecx
		xchg esi, [esp]
		add  dword ptr[esp+4], 0x1D
		retn
	}
}

inline FILE* load_file(const std::string& filename) {
	std::string path;
	if(!query_file(path, filename.c_str()))
		return fopen_h(filename.c_str(), "rb");
	// 优先从本地化目录打开
	// 因为编译器版本差异, 必须使用游戏内标准库实现
	auto hf = fopen_h(path.c_str(), "rb");
	if (hf) return hf;
	return fopen_h(filename.c_str(), "rb");
}

struct Re_CFileCache2 : public CFileCache2
{
	BOOL Open(const char* lpName) {
		std::string name = lpName;
		std::replace(name.begin(), name.end(), '\\', '/');
		auto pos = name.rfind('/');
		if (pos != name.npos)
			name = name.substr(pos + 1);
		std::transform(name.begin(), name.end(), name.begin(), ::toupper);
		if (name.find("C04_INT_OPT0") != name.npos)
			int a = 0;

		FILE* hf = nullptr;
		if (is_wide_screen())	// 加载适用宽屏的文件
			hf = load_file("wide_" + name);
		if (!hf)	// 加载通用的文件
			hf = load_file(name);
		if (hf)
		{
			this->nFlag = 0;
			this->file = hf;
			this->field_20 = 0;
			this->field_1C = 0;
			this->field_10 = 0;
			this->field_2C = 0x7FFFFFFF;
			this->field_28 = 0;
			this->field_24 = 0;
			this->field_14 = 0;
			return TRUE;
		}

		return H_Open(this, lpName);
	}
	DEF_HOOKMEM(0x005214AE, &Re_CFileCache2::Open, false, H_Open)
};

void patch_file() {
	using namespace ck;
	//write_jmp(0x00521654, patch_StrHash);
	write_call(0x0051619F, My_CopyAnsiToWide<255>);	// 读取存档文件列表时将本地多字节编码转换到宽字节

	write_jmp(0x01189E86, My_swprintf);
	write_jmp(0x01189F00, My_CopyWideToAnsi<255>);
	write_op<OP_PUSH_32>(0x01189F55, My_CopyAnsiToWide<128>);
	write_jmp(0x004AAC8D, My_CopyAnsiToWide<255>);
	write_call(0x00515DBB, My_CopyWideToAnsi<255>);

	// 保存游戏时编辑状态的存档名
	write_op<OP_PUSH_32>(0x00413C6D, My_CopyAnsiToWide<32>);	// 具体多少容量不清楚, 应该有32个字符
	// 确定保存后转换为本地多字节
	write_jmp(0x0119B321, patch_CopyWideToAnsi);

	Re_CFileCache2::H_Open.hook();
}