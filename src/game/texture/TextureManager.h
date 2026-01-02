#ifndef GAME_TEXTUREMANAGER_H
#define GAME_TEXTUREMANAGER_H

#include "TexturePage.h"

/* 314 */
struct CTextureManager
{
	int field_0;
	int field_4;
	int nCount;
	ListNode_CTexturePage* pPageList;
	int field_10;
	int field_14;
	BOOL bNotEmpty;

	CTexturePage* AddTexture(
		const char* lpName,
		int nFlag
	);

	CTexturePage* AddTexture(
		IDirect3DTexture9* pTex,
		const char* lpName,
		int nFlag
	);
};

#endif // !GAME_TEXTUREMANAGER_H
