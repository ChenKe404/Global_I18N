#include <hack/patch.h>
#include <hack/hook.h>
#include <game/texture/TexturePage.h>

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

void patch_text() {
    using namespace ck;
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