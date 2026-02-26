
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

void patch_file() {
	using namespace ck;
	write_op(0x00521654, patch_StrHash, OP_JMP);
}