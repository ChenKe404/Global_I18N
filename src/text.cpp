#include <hack/patch.h>
#include <hack/hook.h>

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

    int CTextRender::sub_53635C(float a2) {
        return H_Func01(this, 20);
    }
    DEF_HOOKMEM(0x0053635C, &CTextRender::sub_53635C, false, H_Func01)

    double CTextRender::GetKerning(wchar_t ch) {
        return H_Func02(this, ch) * 2;
    }
    DEF_HOOKMEM(0x00536946, &CTextRender::GetKerning, false, H_Func02)

    int test(wchar_t** aa) {
        __asm {
            push aa
            mov eax, 0x005366E2
            call eax
        }
    };

    double CTextRender::GetKerning1(wchar_t a2, wchar_t a3) {
        auto ret = H_Func03(this, a2, a3);
        return ret;
    }
    DEF_HOOKMEM(0x005369DB, &CTextRender::GetKerning1, false, H_Func03)

    int CTextRender::sub_5366E2(wchar_t** a2) {
        
        //auto ret = H_Func04(this, (wchar_t**)&tt);
        return 0;
    }
    DEF_HOOKMEM(0x005366E2, &CTextRender::sub_5366E2, false, H_Func04)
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

NAKED_FUNC_NOINLINE
void sub_5366E2() {
    //CTextRender* rd = 0;
    //__asm {
    //    mov rd, ecx
    //    //jmp ds:0x0117E278
    //}
    //return 4;
}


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
}