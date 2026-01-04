#include <hack/patch.h>
#include <hack/hook.h>

std::map<std::string, std::string> g_subs_audio;	// 用于语音字幕存在判断
std::map<std::string, std::string> g_subs_bink;	// 用于过场电影字幕存在判断

BOOL __cdecl patch_available_resolution(int width, int height)
{
	return true;
}
DEF_HOOK(0x0041972D, patch_available_resolution, false, H_available_resolution);

extern void patch_resolution();
extern void patch_render();
extern void patch_text();
extern void patch_text_render();
extern void patch_sprite_render();
extern void patch_video();

void patch()
{
	//H_available_resolution.rehook();

	patch_resolution();
	patch_render();
	//patch_text();
	//patch_text_render();
	//patch_sprite_render();
	patch_video();
	
}
