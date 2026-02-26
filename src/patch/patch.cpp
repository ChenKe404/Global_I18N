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
extern void patch_audio();
extern void patch_file();

void on_start();
void patch()
{
	//H_available_resolution.rehook();

	patch_resolution();
	patch_render();
	//patch_text();
	patch_text_render();
	patch_sprite_render();
	patch_video();
	patch_audio();
	patch_file();
	on_start();
}

void on_start() {
	if (g_english)
		return;

	std::vector<std::string> ls;
	if (g_cfg.sub_audio)
	{
		g_zip_loc.enumerate("subs_audio", ls);
		for (auto& it : ls)
		{
			auto name = it.substr(0, it.rfind('.'));
			g_subs_audio[name] = "subs_audio/" + it;
		}
	}

	if (g_cfg.sub_movie)
	{
		g_zip_loc.enumerate("subs_bink", ls);
		for (auto& it : ls)
		{
			auto name = it.substr(0, it.rfind('.'));
			std::transform(name.begin(), name.end(), name.begin(), ::tolower);
			g_subs_bink[name] = "subs_bink/" + it;
		}
	}
}
