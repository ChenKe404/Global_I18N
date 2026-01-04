#include <d3d9.h>
#include <hack/patch.h>
#include <hack/hook.h>


BOOL __stdcall patch_SetRect(LPRECT lprc, int l, int t, int r, int b)
{
	lprc->left = l;
	lprc->top = t;
	lprc->right = r;
	lprc->bottom = b;
	return true;
}
DEF_HOOK(SetRect, patch_SetRect, false, H_SetRect)

__declspec(noinline) __declspec(naked)
void patch_set_rect()
{
	static int adr = 0x00435E0F;
	__asm {
		lea edx, [ecx + eax + 0x148]
		lea eax, [ecx + eax + 0x144]
		mov ecx, g_height
		mov dword ptr [edx], ecx
		mov ecx, g_width
		mov dword ptr [eax], ecx
		push dword ptr[edx]	// bottom
		push dword ptr[eax]	// right
		jmp adr
	}
}
DEF_HOOK(0x00435DFD, patch_set_rect, false, H_patch_set_rect)


void patch_resolution()
{
	H_SetRect.hook();
	//H_patch_set_rect.hook();
}