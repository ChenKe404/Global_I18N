#include "TextureManager.h"
#include <hack/patch.h>

DEF_IMP(CTexturePage* CTextureManager::AddTexture(
	const char*,
	int
), 0x0054B095)

DEF_IMP(CTexturePage* CTextureManager::AddTexture(
	IDirect3DTexture9* pTex,
	const char* lpName,
	int nFlag
), 0x0054AF8E)