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

/*
std::mutex g_mtx;
ck::HookItPtr H_CreateBuffer;
ck::HookItPtr H_Play;

HRESULT WINAPI patch_Play(LPDIRECTSOUNDBUFFER that, DWORD dwReserved1, DWORD dwPriority, DWORD dwFlags) {
    std::lock_guard<std::mutex> lock(g_mtx);
    H_Play->unhook();
    auto hr = that->Play(dwReserved1, dwPriority, dwFlags);
    H_Play->hook();
    return hr;
}

HRESULT WINAPI patch_CreateSoundBuffer(LPDIRECTSOUND8 that, __in LPCDSBUFFERDESC pcDSBufferDesc, __out LPDIRECTSOUNDBUFFER* ppDSBuffer, __null LPUNKNOWN pUnkOuter) {
    H_CreateBuffer->unhook();
    auto hr = that->CreateSoundBuffer(pcDSBufferDesc, ppDSBuffer, pUnkOuter);
    if (ppDSBuffer && *ppDSBuffer) {
        std::lock_guard<std::mutex> lock(g_mtx);
        H_Play = ck::make_hook(*ppDSBuffer, 13, patch_Play);
        H_Play->hook();
    }
    return hr;
}

HRESULT WINAPI patch_DirectSoundCreate8(__in_opt LPCGUID pcGuidDevice, __deref_out LPDIRECTSOUND8* ppDS8, __null LPUNKNOWN pUnkOuter);
DEF_HOOK(0x006B9480, patch_DirectSoundCreate8, false, H_DirectSoundCreate8);
HRESULT WINAPI patch_DirectSoundCreate8(__in_opt LPCGUID pcGuidDevice, __deref_out LPDIRECTSOUND8* ppDS8, __null LPUNKNOWN pUnkOuter) {
    auto hr = H_DirectSoundCreate8(pcGuidDevice, ppDS8, pUnkOuter);
    if (ppDS8 && *ppDS8) {
        H_CreateBuffer = ck::make_hook(*ppDS8, 4, patch_CreateSoundBuffer);
        H_CreateBuffer->hook();
    }

    return hr;
}
*/

void patch_text() {
    using namespace ck;
    Fetch::H_Fetch_Message.hook();
    RenderDevice::H_InitGuiTexture.hook();

    // 禁用按单词换行, 强制断词换行
    write_nop<4>(0x00536E44);
    write_nop<2>(0x00536E4B);

    //CTextRender::H_DrawStringW.hook();
    //CTextRender::H_DrawStringA.hook();
    //H_DrawStringW.hook();
    //CTextRender::H_Func01.hook();
    //CTextRender::H_Func02.hook();
    //CTextRender::H_Func03.hook();
     //CTextRender::H_Func04.hook();
    //write_op(0x005366E2, sub_5366E2, OP_JMP);

    //CTextRender::H_AddTexture.hook();
}