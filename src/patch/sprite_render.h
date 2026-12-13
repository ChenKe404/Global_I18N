#ifndef PATCH_SPRITE_RENDER_H
#define PATCH_SPRITE_RENDER_H

#include <game/render/SpriteRender.h>
#include <hack/hook.h>
#include "../font.h"

struct Re_CSpriteRender : public CSpriteRender
{
	CFont* _fnt;

	Re_CSpriteRender* constructor(
		void* a1,
		void* a2,
		void* a3
	) {
		H_constructor(this, a1, a2, a3);
		_fnt = nullptr;
		return this;
	}
	DEF_HOOKMEM(0x005437C2, &Re_CSpriteRender::constructor, false, H_constructor)

	BOOL Load(
		const char* lpName, 
		int nFlag, 
		int a4,
		int a5,
		int a6
	);
	DEF_HOOKMEM(0x00543A61, &Re_CSpriteRender::Load, false, H_Load);

	BOOL Load1(
		const char* lpName,
		int nFlag,
		int a4,
		int a5,
		int a6
	);

	void UpdateUV_Begin();
	void UpdateUV_End();
};

#endif // !PATCH_SPRITE_RENDER_H
