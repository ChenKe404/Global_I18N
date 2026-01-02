#ifndef GAME_SPRITERENDER_H
#define GAME_SPRITERENDER_H

#include "../types.h"

struct CSpriteInfo;
struct CSprite;
struct CTexturePage;
struct CSpriteRender
{
	CSpriteInfo* pInfo;
	CSprite* pSprites;
	RectF* pRects;
	CTexturePage** pPages;
	int field_10;
	float fOX;
	float fOY;
	float field_1C;
	BOOL bScaled;
	float fScaleH;
	float fScaleV;
	float field_2C;
	float field_30;
	float field_34;
	float fOpacity;
	ARGB32 nColorOriginal;
	ARGB32 nColor;
	ARGB32 nColorOld;
	int field_48;
	int field_4C;
	int field_50;
	int bValid;
	CSpriteRender* pOld;

	BOOL Load(const char* lpText, int nFlag, int a4, int a5, int a6);
};

#endif // !GAME_SPRITERENDER_H
