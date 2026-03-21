#include "sprite_render.h"
#include <game/global.h>
#include <game/definitions.h>
#include <game/texture/TextureManager.h>
#include <hack/patch.h>
#include "font.h"
#include <set>

CFont g_font_s;
CFont g_font_m;
CFont g_font_m_hi;
CFont g_font_l;
CFont g_font_l_hi;

Re_CSpriteRender* g_srdr_font_s = nullptr;
Re_CSpriteRender* g_srdr_font_m = nullptr;
Re_CSpriteRender* g_srdr_font_m_hi = nullptr;
Re_CSpriteRender* g_srdr_font_l = nullptr;
Re_CSpriteRender* g_srdr_font_l_hi = nullptr;

inline double normalize(int x, int width) {
	return(double)x / (1.0 / width + width) + 1.0 / (width + width);
}

BOOL Re_CSpriteRender::Load(const char* lpName, int nFlag, int a4, int a5, int a6) {
	_fnt = nullptr;
	_loaded = false;

	auto load = [this](const char* name) {
		auto path = std::string(name) + ".ckf";
		if (_fnt->chrs().empty())
		{
			auto dat = g_zip_loc.read(path.c_str());
			if (!dat) return false;
			return _fnt->load(dat.get(), dat.size(), g_d3d9_dev);
		}
		return true;
	};

	const auto res_small = g_height < 768;

	const char* name = 0;
	if (equal(lpName, "FONT_S.img")) {
		name = res_small ? "font_s_lo" : "font_s";
		_fnt = &g_font_s;
		g_srdr_font_s = this;
	}
	else if (equal(lpName, "FONT_M.img")) {
		name = res_small ? "font_s" : "font_m";
		_fnt = &g_font_m;
		g_srdr_font_m = this;
	}
	else if (equal(lpName, "FONT_M_HR.img")) {
		name = res_small ? "font_m" : "font_m_hi";
		_fnt = &g_font_m_hi;
		g_srdr_font_m_hi = this;
	}
	else if (equal(lpName, "FONT_L.img")) {
		name = res_small ? "font_m" : "font_l";
		_fnt = &g_font_l;
		g_srdr_font_l = this;
	}
	else if (equal(lpName, "FONT_L_HR.img")) {
		name = res_small ? "font_l" : "font_l_hi";
		_fnt = &g_font_l_hi;
		g_srdr_font_l_hi = this;
	}
	else {
		name = "font_m";
		_fnt = &g_font_m;
		g_srdr_font_m = this;
	}
	if(!load(name))
		return H_Load(this, lpName, nFlag, a4, a5, a6);
	nFlag |= 4;
	bValid = true;
	const auto& hdr = _fnt->header();
	const auto& chrs = _fnt->chrs();
	const auto& pages = _fnt->pages();
	const auto count_sprite = (int)chrs.size();
	const auto count_page = (int)pages.size();
	const auto pageSize = _fnt->pageSize();

	const auto bit32 = hdr.flag & ck::Font::FL_BIT32;
	pInfo = Allocate<CSpriteInfo>(1, 55);
	pInfo->field_0 = 28009;	// 可能是什么标志
	pInfo->field_2 = 26215;	// 可能是什么标志
	pInfo->nType = 2;	// 可能指精灵的文件类型
	pInfo->nCountPage = count_page;
	pInfo->nCountSprite = count_sprite;
	pInfo->nColorDepth = bit32 ? 32 : 24;
	memcpy_s(pInfo->lpName, 256, name, strlen(name));
	pSprites = Allocate<CSprite>(count_sprite, 55);
	pRects = Allocate<RectF>(count_sprite, 55);
	char tmp[5];
	for (int i = 0;i < count_sprite;++i)
	{
		auto& c = chrs[i];
		auto& it = pSprites[i];
		it.iPage = c.page;
		it.nX = c.x;
		it.nY = c.y;
		it.nWidth = c.width;
		it.nHeight = c.height;
		it.nXofs = 0;
		//it.nYofs = -(hdr.lineHeight - hdr.padding[1] - hdr.padding[3]) + c.yoffset;
		//it.nYofs = -(hdr.lineHeight + hdr.padding[1] + hdr.padding[3] + c.yoffset);
		it.nYofs = -hdr.lineHeight - hdr.padding[1];// -c.xoffset;

		memcpy(tmp, (void*)&c.code, 4);
		tmp[4] = 0;
		it.nHash = StrHash(tmp);

		pRects[i].left = (double)it.nX / pageSize;
		pRects[i].top = (double)it.nY / pageSize;
		pRects[i].right = (double)(it.nWidth + it.nX) / pageSize;
		pRects[i].bottom = (double)(it.nHeight + it.nY) / pageSize;
	}

	pPages = Allocate<CTexturePage*>(count_page, 55);
	std::string name_tex;
	for (int i = 0;i < count_page;++i)
	{
		name_tex = name;
		name_tex.append("_#").append(std::to_string(i));
		pPages[i] = g_mgr_texture->AddTexture(pages[i], name_tex.c_str(), nFlag);
	}
	return TRUE;
}


// 使游戏创建Re_CSpriteRender对象
NAKED_FUNC_NOINLINE
void patch_new_sprite_render() {
	__asm {
		push 0x10
		push 100	// Re_CSpriteRender的大小
		call DoAllocate1
		mov ecx, 0x005AA36A
		jmp ecx
	}
}

void patch_sprite_render() {
	using namespace ck;
	write_jmp(0x005AA361, patch_new_sprite_render);
	write_call(0x005AA3AA, &Re_CSpriteRender::Load);
}
