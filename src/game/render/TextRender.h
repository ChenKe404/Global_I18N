#ifndef GAME_TEXT_RENDER_H
#define GAME_TEXT_RENDER_H

#include "KrnData.h"

/* 253 */
struct CTextRender
{
	CKrnData krn;
	CSpriteRender* rdr;
	char aName[32];
	int field_84;
	int field_88;
	int field_8C;
	int field_90;
	int field_94;
	int field_98;
	int field_9C;
	int field_A0;
	int field_A4;
	int field_A8;
	int field_AC;
	int field_B0;
	int field_B4;
	int field_B8;
	int field_BC;
	int field_C0;
	int field_C4;
	int nHash;

	CTextRender();
	~CTextRender();

	int GetID(wchar_t);
	double GetScaleCharWidth(wchar_t ch);
	double GetScaleCharWidth(wchar_t ch, wchar_t chNext);
	int GetTextHeight(const wchar_t* text);
	int16_t GetTextWidth(const wchar_t* text);
	int GetXofs(int cid);
	int SetColor(ARGB32 color);
	int SetOpacity(int opacity);
	int SetScale(float percent);
	int Swap(CTextRender* a2);

	int LoadKrn(const char* name);
	BOOL Load(const char* name);
	int Bind(CSpriteRender* a2, int chStart, int chEnd, int a5, int a6, int a7);

	void DrawStringW(const wchar_t* text, int x, int y, int flag);
	int DrawStringA(const char* text, int a3, int a4, int flag);
};

#endif // GAME_TEXT_RENDER_H