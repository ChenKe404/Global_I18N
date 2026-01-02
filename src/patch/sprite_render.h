#ifndef PATCH_SPRITE_RENDER_H
#define PATCH_SPRITE_RENDER_H

#include <game/render/SpriteRender.h>
#include <hack/hook.h>
#include "../font.h"

struct Re_CSpriteRender : public CSpriteRender
{
	CFont* _fnt;
	bool _loaded;

	BOOL Load(const char* lpName, int nFlag, int a4, int a5, int a6);
	DEF_HOOKMEM(0x00543A61, &Re_CSpriteRender::Load, false, H_Load);
};

#endif // !PATCH_SPRITE_RENDER_H
