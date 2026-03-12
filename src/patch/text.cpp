#include <array>
#include <hack/patch.h>
#include <hack/hook.h>
#include <game/texture/TexturePage.h>
#include <game/texture/TextureManager.h>

static std::recursive_mutex g_mtx;
static std::map<int, std::wstring> g_cache;

struct Fetch
{
    const wchar_t* Fetch_Message(int rid) {
        const auto src = H_Fetch_Message(this, rid);
        std::lock_guard<std::recursive_mutex> lck(g_mtx);
        auto& loc = g_cache[rid];
        if (loc.compare(L"#") == 0) // 保持原文的字符串
            return src;
        if (!loc.empty())   // 有翻译
            return loc.c_str();

        auto grp = g_text.get();
        if (grp) {
            std::string u8;
            wide_to_u8(src, u8);
            auto trs = grp->u8(u8.c_str());
            if (trs) u8_to_wide(trs, loc);
        }
        if (loc.empty()) {  // 没有翻译
            loc = L"#";
            return src;
        }
		return loc.c_str();
    }
    DEF_HOOKMEM(0x00686A10, &Fetch::Fetch_Message, false, H_Fetch_Message)

    // 多人游戏角色选择
    const wchar_t* GetRoleName(int16_t id) {
        static std::map<std::wstring, std::wstring> map;
        auto src = H_GetRoleName(this, id);
        auto iter = map.find(src);
        if (iter != map.end())
            return iter->second.c_str();

        auto grp = g_text.get();
        if (!grp) return src;
        std::string u8;
        wide_to_u8(src, u8);
        auto trs = grp->u8(u8.c_str());
        if (!trs) return src;
        auto& it = map[src];
        u8_to_wide(trs, it);
        return it.c_str();
    }
    DEF_HOOKMEM(0x004EC7A0, &Fetch::GetRoleName, false, H_GetRoleName)

    // 原本返回const char*
    const wchar_t* GetRoleName1(bool lower) {
        using wstr_t = const wchar_t*;
        static std::map<std::string, std::wstring> map;
        auto src = (const char*)H_GetRoleName1(this, lower);
        auto iter = map.find(src);
        if (iter != map.end())
            return iter->second.c_str();
        auto& it = map[src];
        u8_to_wide(src, it);

        auto grp = g_text.get();
        if (grp) {
            auto trs = grp->u8(src);
            if (trs) u8_to_wide(trs, it);
        }

        return it.c_str();
    }
    DEF_HOOKMEM(0x0048E7B0, &Fetch::GetRoleName1, false, H_GetRoleName1)
};

struct RenderDevice {
    int InitGuiTexture(CTextureManager* a2) {
        // 因为不同关卡的字符串ID可能存在重复, 这里在切换关卡时清空字符串缓存
        g_mtx.lock();
        g_cache.clear();
        g_mtx.unlock();
        return H_InitGuiTexture(this, a2);
    }
    DEF_HOOKMEM(0x0053C45A, &RenderDevice::InitGuiTexture, false, H_InitGuiTexture)
};


struct CTextRender {
    // 地面道具等名称用到
    void CTextRender::DrawStringW(wchar_t* lpString, int a3, int a4, int a5) {
        H_DrawStringW(this, lpString, a3, a4, a5);
    }
    DEF_HOOKMEM(0x00536A48, &CTextRender::DrawStringW, false, H_DrawStringW)

    int CTextRender::DrawStringA(char* lpString, int a3, int a4, int a5) {
        return 0;
    }
    DEF_HOOKMEM(0x00537CE4, &CTextRender::DrawStringA, false, H_DrawStringA)

	//CTexturePage* AddTexture(
	//	IDirect3DTexture9* pTex,
	//	const char* lpName,
	//	signed int nFlag
	//) 
 //   {
 //       auto ret = H_AddTexture(this, pTex, lpName, nFlag);
 //       return ret;
	//}
	//DEF_HOOKMEM(0x0054554E, &CTextRender::AddTexture, false, H_AddTexture)
};

// 菜单文本等, 会有文本从左到右闪烁出现的效果
NAKED_FUNC_NOINLINE
void DrawStringW(
    wchar_t* lpString,
    int* a4, int a5, int a6, int a7, int a8, int a9, 
    int a10, int a11, int a12, int a13, int a14, int a15
)
{
    __asm {
        //mov eax, 0x00536B6A
        //jmp eax

        //pop     edi
        //pop     ebx
        //pop     esi
        leave  // 恢复调用者栈帧
        retn 34h
    }
}
DEF_HOOK(0x00413E3E, DrawStringW, false, H_DrawStringW);

static int __cdecl patch_wsprintf(wchar_t* buf, cwstr fmt, cwstr key, cwstr action, cwstr name) {
    return wsprintfW(buf, L"<%s> %s %s", key, action, name);
}

static int __cdecl patch_wsprintf1(wchar_t* buf, cwstr fmt, cwstr a1, cwstr name) {
    return wsprintfW(buf, L"%s %s", a1, name);
}

static int __cdecl patch_snwprintf1(wchar_t* buf, int max, cwstr fmt, cwstr a1, cwstr a2, cwstr name) {
    return _snwprintf(buf, max, L"%s\t%s %s\n", a1, a2, name);
}

static wchar_t* __cdecl patch_ansi2wide(wchar_t* a1, cwstr str) {
    memcpy_s(a1, 18 * sizeof(wchar_t), str, wcslen(str) * sizeof(wchar_t));
    return a1;
}


void patch_text() {
    using namespace ck;
    Fetch::H_Fetch_Message.hook();
    Fetch::H_GetRoleName.hook();
    //Fetch::H_GetRoleName1.hook(); // 按需启用
    RenderDevice::H_InitGuiTexture.hook();

    // 禁用按单词换行, 强制断词换行
    write_nop<4>(0x00536E44);
    write_nop<2>(0x00536E4B);

    auto fp = whatever_cast<void*>(&Fetch::GetRoleName1);
    write_call(0x004FE14D, fp);
    write_call(0x004FE178, patch_wsprintf);  // 站在角色旁边的动作

    write_call(0x00500BDF, fp);
    write_call(0x00500BF8, patch_wsprintf1); // 

    write_jmp(0x011A0BCA, fp);
    write_op<OP_PUSH_32>(0x011A0BF0, patch_wsprintf1);  // 启动命令时右下角动作中的人名

    write_call(0x004FE572, fp); 
    write_call(0x004FE596, patch_snwprintf1);   // 命令菜单中的角色名称

    //write_call(0x0046CE6B, fp);
    //write_call(0x0046CE76, patch_ansi2wide);    // 指向角色头顶显示的名称

    //write_call(0x004FC70C, fp);
    //write_call(0x004FC717, patch_ansi2wide);    // 指向角色头顶显示的名称

    write_call(0x0118DAD8, fp); // 载入任务时读取
    

    
}