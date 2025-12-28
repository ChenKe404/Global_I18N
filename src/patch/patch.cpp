#include <hack/patch.h>
#include <hack/hook.h>

BOOL __cdecl patch_available_resolution(int width, int height)
{
	return true;
}
DEF_HOOK(0x0041972D, patch_available_resolution, false, H_available_resolution);


extern void patch_resolution();
extern void patch_text();

void patch()
{
	//H_available_resolution.rehook();

	patch_resolution();
	patch_text();
}
