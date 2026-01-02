#include <game/global.h>
#include <game/render/TextRender.h>
#include <hack/patch.h>
#include "font.h"
#include "sprite_render.h"

extern Re_CSpriteRender* g_srdr_font_s;
extern Re_CSpriteRender* g_srdr_font_m;
extern Re_CSpriteRender* g_srdr_font_l;

struct Re_TextRender : public CTextRender
{
	CFont* _fnt;

	int GetID(wchar_t c) {
		if (_fnt)
			return _fnt->id(c);
		return H_GetID(this, c);
	}
	DEF_HOOKMEM(0x00536400, &Re_TextRender::GetID, false, H_GetID);

	double GetScaleCharWidth(wchar_t c) {
		if (!_fnt)
			return H_GetScaleCharWidth(this, c);
		auto& ch = _fnt->c(c);
		return ch.xadvance * rdr->fScaleH;
	}
	DEF_HOOKMEM(0x00536946, &Re_TextRender::GetScaleCharWidth, false, H_GetScaleCharWidth);

	double GetScaleCharWidth1(wchar_t c, wchar_t nc) {
		return GetScaleCharWidth(c);
	}
	DEF_HOOKMEM(0x005369DB, &Re_TextRender::GetScaleCharWidth1, false, H_GetScaleCharWidth1);

	int GetTextHeight(const wchar_t* text) {
		if(!_fnt)
			return H_GetTextHeight(this, text);
		CFontDrawer dwr;
		dwr.setFont(_fnt);
		return dwr.draw(dwr.cs(text), true, 0, 0).h;
	}
	DEF_HOOKMEM(0x00536443, &Re_TextRender::GetTextHeight, false, H_GetTextHeight);

	BOOL LoadKrn(const char*) {
		// 禁用LoadKrn, 否则游戏会使用从.krn读取到的原始字体字符水平偏移(kerning)
		// 导致字符布局不正确
		return false;
	}
	DEF_HOOKMEM(0x005364DA, &Re_TextRender::LoadKrn, false, H_LoadKrn);

	int Bind(CSpriteRender* render, int chStart, int chEnd, int nCharWidth, int nSpacing, int bIsHiFont) {
		_fnt = nullptr;
		if (render == g_srdr_font_s)
			_fnt = g_srdr_font_s->_fnt;

		else if (render == g_srdr_font_m)
		{
			_fnt = g_srdr_font_m->_fnt;
			g_font_dwr.initialize(g_d3d9_dev);
			g_font_dwr.setFont(_fnt);
		}

		else if (render == g_srdr_font_l)
			_fnt = g_srdr_font_l->_fnt;

		if (_fnt)
			nSpacing = _fnt->header().spacingX;

		return H_Bind(this, render, chStart, chEnd, nCharWidth, nSpacing, bIsHiFont);
	}
	DEF_HOOKMEM(0x00536728, &Re_TextRender::Bind, false, H_Bind);

	void DrawStringW(const wchar_t* text, int x, int y, int flag) {

	}
	DEF_HOOKMEM(0x00536A48, &Re_TextRender::DrawStringW, false, H_DrawStringW);
};

void* __cdecl patch_DoAllocate(int size, int a2) {
	return Allocate<Re_TextRender>(1, a2);
}

void patch_text_render() {
	using namespace ck;
	//Re_TextRender::H_constructor.hook();
	Re_TextRender::H_GetID.hook();
	Re_TextRender::H_GetScaleCharWidth.hook();
	Re_TextRender::H_GetScaleCharWidth1.hook();
	Re_TextRender::H_GetTextHeight.hook();
	Re_TextRender::H_LoadKrn.hook();
	//Re_TextRender::H_Load.hook();
	Re_TextRender::H_Bind.hook();
	//Re_TextRender::H_DrawStringW.hook();

	// 使游戏创建Re_TextRender对象
	write_op(0x0059AAC6, patch_DoAllocate, OP_CALL);
	write_op(0x0059AB57, patch_DoAllocate, OP_CALL);
}