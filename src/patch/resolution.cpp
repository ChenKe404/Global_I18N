#include <d3d9.h>
#include <hack/patch.h>
#include <hack/hook.h>

ck::HookItPtr H_Direct3DCreate9;
ck::HookItPtr H_CreateDevice;

HRESULT
WINAPI
New_CreateDevice(LPDIRECT3D9 pDx9,
	UINT					Adapter,
	D3DDEVTYPE				DeviceType,
	HWND					hFocusWindow,
	DWORD					BehaviorFlags,
	D3DPRESENT_PARAMETERS* pPresentsentationParameters,
	IDirect3DDevice9** pPresentturnedDeviceInterface
)
{
	pPresentsentationParameters->Windowed = g_windowed;
	H_CreateDevice->unhook();
	return pDx9->CreateDevice(Adapter, DeviceType, hFocusWindow, BehaviorFlags, pPresentsentationParameters, pPresentturnedDeviceInterface);
}

IDirect3D9*
WINAPI
New_Direct3DCreate9(UINT SDKVersion)
{
	H_Direct3DCreate9->unhook();
	IDirect3D9* pD3D = Direct3DCreate9(SDKVersion);
	if (!pD3D) H_Direct3DCreate9->hook();
	else
	{
		H_CreateDevice = ck::make_hook(pD3D, 17, New_CreateDevice);
		H_CreateDevice->hook();
	}
	return pD3D;
}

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
	H_Direct3DCreate9 = ck::make_hook("d3d9.dll", "Direct3DCreate9", New_Direct3DCreate9);
	H_Direct3DCreate9->hook();

	H_SetRect.hook();
	//H_patch_set_rect.hook();
}