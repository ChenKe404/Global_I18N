#include "SpriteRender.h"
#include <hack/patch.h>

DEF_IMP(BOOL CSpriteRender::Load(
	const char*, 
	int, int, int, int
),0x00543A61)
