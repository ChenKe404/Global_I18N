#include "definitions.h"
#include "global.h"
#include "game/render/TextRender.h"
#include <hack/patch.h>

using namespace ck;

IDirect3D9*& g_d3d9 = make_global<IDirect3D9*>(0x007606C4);
IDirect3DDevice9*& g_d3d9_dev = make_global<IDirect3DDevice9*>(0x007606C8);
CTextureManager*& g_mgr_texture = make_global<CTextureManager*>(0x00761084);
//CWaveDataDecoder& g_wave_decoder = make_global<CWaveDataDecoder>(0x006F6338);
CTextRender*& g_trdr_s = make_global<CTextRender*>(0x00727C50);
CTextRender*& g_trdr_m = make_global<CTextRender*>(0x00727C54);
CTextRender*& g_trdr_l = make_global<CTextRender*>(0x00727C58);
float& g_fTexWidth = make_global<float>(0x006FE6CC);
float& g_fTexHeight = make_global<float>(0x006FE6D0);

DEF_IMP(double __cdecl XtoU(
	int
), 0x005435F9)

DEF_IMP(double __cdecl YtoV(
	int
), 0x0054361A)

DEF_IMP(int __cdecl StrHash(
	const char* a1
), 0x0056193A)

DEF_IMP(void* __cdecl DoAllocate(
	int, int
), 0x0055EB67)

DEF_IMP(void __cdecl DoFree(
	void*
), 0x0055EB5A)

DEF_IMP(void* __cdecl DoAllocate1(
	int a1, int a2
), 0x005A1E10);

DEF_IMP(FILE* __cdecl fopen_h(
	const char*, const char* mode
), 0x006A7F10)