#include <game/global.h>
#include <game/render/TextRender.h>
#include <hack/patch.h>
#include "font.h"
#include "sprite_render.h"

extern Re_CSpriteRender* g_srdr_font_s;
extern Re_CSpriteRender* g_srdr_font_m;
extern Re_CSpriteRender* g_srdr_font_m_hi;
extern Re_CSpriteRender* g_srdr_font_l;
extern Re_CSpriteRender* g_srdr_font_l_hi;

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
		return ch.xadvance * rdr->fScaleH + krn.nSpcaing;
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

	BOOL LoadKrn(const char* lpName) {
		// 禁用LoadKrn, 否则游戏会使用从.krn读取到的原始字体字符水平偏移(kerning)
		// 导致字符布局不正确
		return true;
	}
	DEF_HOOKMEM(0x005364DA, &Re_TextRender::LoadKrn, false, H_LoadKrn);

	int Bind(CSpriteRender* render, int chStart, int chEnd, int nDefaultWidth, int nSpacing, int bIsHiFont) {
		_fnt = nullptr;
		if (render == g_srdr_font_s)
			_fnt = g_srdr_font_s->_fnt;
		else if (render == g_srdr_font_m)
			_fnt = g_srdr_font_m->_fnt;
		else if (render == g_srdr_font_m_hi)
			_fnt = g_srdr_font_m_hi->_fnt;
		else if (render == g_srdr_font_l)
			_fnt = g_srdr_font_l->_fnt;
		else if (render == g_srdr_font_l_hi)
			_fnt = g_srdr_font_l_hi->_fnt;

		auto ret = H_Bind(this, render, chStart, chEnd, nDefaultWidth, nSpacing, bIsHiFont);
		if (_fnt) {
			auto& hdr = _fnt->header();
			krn.nSpcaing = hdr.spacingX;
			krn.nDefaultWidth = hdr.maxWidth * 0.5;
			krn.nLineHeight = hdr.lineHeight + hdr.padding[1] + hdr.padding[3];
		}
		return ret;
	}
	DEF_HOOKMEM(0x00536728, &Re_TextRender::Bind, false, H_Bind);

};

namespace DrawTitleW
{

enum {
	AL_LEFT = 1 << 1,
	AL_RIGHT = 1 << 2,
	// 
	AL_TOP = 1 << 4,
	AL_BOTTOM = 1 << 5
};

static void __stdcall handle_before(CTextRender* that, const wchar_t*& text, int& align) {
	align = AL_TOP;
}


static void __stdcall handle_after(CTextRender* that, const wchar_t* text, RECT* rc, int align) {
	const auto text1 = (const char*)text;
}

NAKED_FUNC_NOINLINE
static void patch_before() {
	__asm {
		sub esp, 0x00000464

		//lea eax, [ebp + 0x10]
		//push eax
		//lea eax, [ebp + 0x8]
		//push eax
		//push ecx
		//call handle_before

		push [ebp + 0x10]
		push [ebp + 0xC]
		push [ebp + 8]
		push ecx

		mov eax, 0x00413E3E
		jmp eax
	}
}

NAKED_FUNC_NOINLINE
static void patch_after() {
	__asm {
		pop esi

		call handle_after

		leave
		retn 0x34
	}
}

void patch() {
	ck::write_jmp(0x00413E38, patch_before);
	ck::write_jmp(0x00537539, patch_after);
}

}


void* __cdecl patch_DoAllocate(int size, int a2) {
	return Allocate<Re_TextRender>(1, a2);
}

void patch_text_render() {
	using namespace ck;
	Re_TextRender::H_GetID.hook();
	Re_TextRender::H_GetScaleCharWidth.hook();
	Re_TextRender::H_GetScaleCharWidth1.hook();
	Re_TextRender::H_GetTextHeight.hook();
	Re_TextRender::H_LoadKrn.hook();
	Re_TextRender::H_Bind.hook();
	//DrawTitleW::patch();

	// 使游戏创建Re_TextRender对象
	write_call(0x0059AAC6, patch_DoAllocate);
	write_call(0x0059AB57, patch_DoAllocate);
}