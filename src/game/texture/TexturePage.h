#ifndef GAME_TEXTUREPAGE_H
#define GAME_TEXTUREPAGE_H

#include "../types.h"

struct CTexturePage
{
	int nType;
	int nHash;
	char* lpName;
	IDirect3DTexture9* pD3dTexture;
	int16_t field_10;
	int16_t field_12;
	uint32_t nWidth;
	uint32_t nHeight;
	D3DFORMAT format;
	int nIndex;
	int nFlag1;
	TextureFlags nFlag;
	BOOL bFlag;
	int field_30;
	int field_34;

	void ReadTextureSize();
};

struct ListNode_CTexturePage
{
	ListNode_CTexturePage* pPrev;
	ListNode_CTexturePage* pNext;
	CTexturePage* pCur;
};

#endif // GAME_TEXTUREPAGE_H