#include "sprite_render.h"
#include <map>
#include <game/global.h>
#include <game/definitions.h>
#include <game/texture/TextureManager.h>
#include <hack/patch.h>
#include "font.h"
#include "imgr.h"
using namespace ck;

CFont g_font_s;
CFont g_font_m;
CFont g_font_m_hi;
CFont g_font_l;
CFont g_font_l_hi;

Re_CSpriteRender* g_srdr_font_s = nullptr;
Re_CSpriteRender* g_srdr_font_m = nullptr;
Re_CSpriteRender* g_srdr_font_m_hi = nullptr;
Re_CSpriteRender* g_srdr_font_l = nullptr;
Re_CSpriteRender* g_srdr_font_l_hi = nullptr;

//struct Re_CSpriteRenderProps {
//	uint32_t origin_size = 0;
//};
//static std::map<Re_CSpriteRender*, Re_CSpriteRenderProps> g_map;	// 用来决定是否跑自定义UpdateUV
Re_CSpriteRender* Re_CSpriteRender::constructor(void* a1, void* a2, void* a3) {
	H_constructor(this, a1, a2, a3);
	_fnt = nullptr;
	return this;
}

/*
Re_CSpriteRender* Re_CSpriteRender::constructor1(void* a1, void* a2, void* a3) {
	H_constructor(this, a1, a2, a3);
	//g_map[this];
	return this;
}
*/

BOOL Re_CSpriteRender::Load(const char* lpName, int nFlag, int a4, int a5, int a6) {
	_fnt = nullptr;

	auto load = [this](const char* name) {
		auto path = std::string(name) + ".ckf";
		if (_fnt->chrs().empty())
		{
			auto dat = g_zip_loc.read(path.c_str());
			if (!dat) return false;
			return _fnt->load(dat.get(), dat.size(), g_d3d9_dev);
		}
		return true;
	};

	const auto res_small = g_height < 768;

	const char* name = 0;
	if (equal(lpName, "FONT_S.img")) {
		name = res_small ? "font_s_lo" : "font_s";
		_fnt = &g_font_s;
		g_srdr_font_s = this;
	}
	else if (equal(lpName, "FONT_M.img")) {
		name = res_small ? "font_s" : "font_m";
		_fnt = &g_font_m;
		g_srdr_font_m = this;
	}
	else if (equal(lpName, "FONT_M_HR.img")) {
		name = res_small ? "font_m" : "font_m_hi";
		_fnt = &g_font_m_hi;
		g_srdr_font_m_hi = this;
	}
	else if (equal(lpName, "FONT_L.img")) {
		name = res_small ? "font_m" : "font_l";
		_fnt = &g_font_l;
		g_srdr_font_l = this;
	}
	else if (equal(lpName, "FONT_L_HR.img")) {
		name = res_small ? "font_l" : "font_l_hi";
		_fnt = &g_font_l_hi;
		g_srdr_font_l_hi = this;
	}
	else {
		name = "font_m";
		_fnt = &g_font_m;
		g_srdr_font_m = this;
	}
	if(!load(name))
		return Load1(lpName, nFlag, a4, a5, a6);
	nFlag |= 4;
	bValid = true;
	const auto& hdr = _fnt->header();
	const auto& chrs = _fnt->chrs();
	const auto& pages = _fnt->pages();
	const auto count_sprite = (int)chrs.size();
	const auto count_page = (int)pages.size();
	const auto pageSize = _fnt->pageSize();

	const auto bit32 = hdr.flag & ckf::FL_BIT32;
	pInfo = Allocate<CSpriteInfo>(1, 55);
	pInfo->field_0 = 28009;	// 可能是什么标志
	pInfo->field_2 = 26215;	// 可能是什么标志
	pInfo->nType = 2;	// 可能指精灵的文件类型
	pInfo->nCountPage = count_page;
	pInfo->nCountSprite = count_sprite;
	pInfo->nColorDepth = bit32 ? 32 : 24;
	memcpy_s(pInfo->lpName, 256, name, strlen(name));
	pSprites = Allocate<CSprite>(count_sprite, 55);
	pRects = Allocate<RectF>(count_sprite, 55);
	char tmp[5];
	for (int i = 0;i < count_sprite;++i)
	{
		auto& c = chrs[i];
		auto& it = pSprites[i];
		it.iPage = c.page;
		it.nX = c.x;
		it.nY = c.y;
		it.nWidth = c.width;
		it.nHeight = c.height;
		it.nXofs = 0;
		//it.nYofs = -(hdr.lineHeight - hdr.padding[1] - hdr.padding[3]) + c.yoffset;
		//it.nYofs = -(hdr.lineHeight + hdr.padding[1] + hdr.padding[3] + c.yoffset);
		it.nYofs = -hdr.lineHeight - hdr.padding[1];// -c.xoffset;

		memcpy(tmp, (void*)&c.code, 4);
		tmp[4] = 0;
		it.nHash = StrHash(tmp);

		pRects[i].left = (double)it.nX / pageSize;
		pRects[i].top = (double)it.nY / pageSize;
		pRects[i].right = (double)(it.nWidth + it.nX) / pageSize;
		pRects[i].bottom = (double)(it.nHeight + it.nY) / pageSize;
	}

	pPages = Allocate<CTexturePage*>(count_page, 55);
	std::string name_tex;
	for (int i = 0;i < count_page;++i)
	{
		name_tex = name;
		name_tex.append("_#").append(std::to_string(i));
		pPages[i] = g_mgr_texture->AddTexture(pages[i], name_tex.c_str(), nFlag);
	}
	return TRUE;
}

struct Re_CSpriteRenderProps {
	struct Size {
		uint16_t rw, rh;
		uint16_t w, h;
	};
	std::vector<Size> sizes;
};
static std::map<Re_CSpriteRender*, Re_CSpriteRenderProps> g_map;	// 用来决定是否跑自定义UpdateUV
BOOL Re_CSpriteRender::Load1(const char* lpName, int nFlag, int a4, int a5, int a6) {
	const auto ret = H_Load(this, lpName, nFlag, a4, a5, a6);
	if (!ret) return ret;
	using Size = Re_CSpriteRenderProps::Size;

	const auto len = strlen(lpName);
	if (len < 4 || strcmp(lpName + len - 4, ".img") != 0)
		return ret;
	std::string name(pInfo->lpName);
	name.append(".imgr");
	std::string path;
	if (!query_file(path, name.c_str()))
		return ret;

	// 读取自定义精灵文件
	imgr::file fi;
	if (!fi.load(path) || fi.size() != pInfo->nCountSprite)
		return ret;

	auto& prop = g_map[this];
	auto& sizes = prop.sizes;
	sizes.clear();
	auto spr = pSprites;
	for (auto& it : fi) {
		sizes.emplace_back(Size{ it.show.w, it.show.h, it.rc.w, it.rc.h });
		spr->nX = it.rc.x;
		spr->nY = it.rc.y;
		spr->nWidth = it.rc.w;
		spr->nHash = it.rc.h;
		++spr;
	}
	return ret;
}

void Re_CSpriteRender::UpdateUV_Begin() {
	auto it = g_map.find(this);
	if (it == g_map.end())
		return;
	const auto& sizes = it->second.sizes;
	for (int i = 0; i < pInfo->nCountSprite; ++i) {
		auto& spr = pSprites[i];
		// 还原为纹理大小
		spr.nWidth = sizes[i].w;
		spr.nHeight = sizes[i].h;
	}

	/*
	auto& _origin_size = g_map[this].origin_size;
	if (_origin_size == 0) {
		metadata_img d;
		if (!g_metadata.get(d, pInfo->lpName) || d.origin_w < 1 || d.origin_h < 1)
			_origin_size = 1;
		else
			_origin_size = (d.origin_w << 16) | d.origin_h;
	}
	else if (_origin_size > 1) {
		const double w = uint16_t(_origin_size >> 16), h = uint16_t(_origin_size);
		for (int i = 0; i < pInfo->nCountSprite;++i) {
			auto& spr = pSprites[i];
			if (spr.iPage >= pInfo->nCountPage)
				continue;
			const auto pg = pPages[spr.iPage];
			if (!pg) continue;
			// 还原为相对当前纹理大小
			spr.nWidth = round(spr.nWidth * (pg->nWidth / w));
			spr.nHeight = round(spr.nHeight * (pg->nHeight / h));
		}
	}
	*/
}

void Re_CSpriteRender::UpdateUV_End() {
	auto it = g_map.find(this);
	if (it == g_map.end())
		return;
	const auto& sizes = it->second.sizes;
	for (int i = 0; i < pInfo->nCountSprite;++i) {
		auto& spr = pSprites[i];
		// 设置为渲染大小
		spr.nWidth = sizes[i].rw;
		spr.nHeight = sizes[i].rh;
	}
	/*
	auto& _origin_size = g_map[this].origin_size;
	if (_origin_size > 1) {
		const double w = uint16_t(_origin_size >> 16), h = uint16_t(_origin_size);
		for (int i = 0; i < pInfo->nCountSprite;++i) {
			auto& spr = pSprites[i];
			if (spr.iPage >= pInfo->nCountPage)
				continue;
			const auto pg = pPages[spr.iPage];
			if (!pg) continue;
			// 设置为相对原始纹理大小
			spr.nWidth = round(spr.nWidth * (w / pg->nWidth));
			spr.nHeight = round(spr.nHeight * (h / pg->nHeight));
		}
	}
	*/
}

NAKED_FUNC_NOINLINE
void patch_UpdateUV_Begin() {
	__asm {
		mov ecx, esi
		push ebx
		call Re_CSpriteRender::UpdateUV_Begin
		xor ecx, ecx
		xor eax, eax
		// 循环开始
		mov edx, 0x0054406E
		jmp edx
	}
}

NAKED_FUNC_NOINLINE
void patch_UpdateUV_End() {
	__asm {
		cmp edi, edx
		jb LOC_CONTINUE
		// 循环结束
		mov ecx, esi
		call Re_CSpriteRender::UpdateUV_End
		pop ebx
		mov ecx, 0x005440E4
		jmp ecx
		// 继续循环
	LOC_CONTINUE :
		mov edx, 0x0054406E
		jmp edx
	}
}

static void* __cdecl patch_DoAllocate01(int size, int a1) {
	using Fx = void* (*)(int, int);
	return Fx(0x0055EB67)(sizeof(Re_CSpriteRender), a1);
}

void patch_sprite_render() {
	using namespace ck;
	write_call(0x005AA365, patch_DoAllocate01);		// font
	write_call(0x005AA38E, &Re_CSpriteRender::constructor);
	write_call(0x005AA3AA, &Re_CSpriteRender::Load);

	write_jmp(0x00544069, patch_UpdateUV_Begin);
	write_jmp(0x005440DF, patch_UpdateUV_End);

	// 使游戏创建Re_CSpriteRender对象
	
	////write_op<OP_PUSH_32>(0x0042777A, patch_DoAllocate01);	// C04_INT_RET
	//write_jmp(0x004277CE, &Re_CSpriteRender::constructor1);
	////write_call(0x00436F37, patch_DoAllocate01);				// Effects
	//write_call(0x00436F60, &Re_CSpriteRender::constructor1);
	////write_call(0x00436F88, patch_DoAllocate01);				// TrailsFX
	//write_call(0x00436FB1, &Re_CSpriteRender::constructor1);
	//write_call(0x005AB464, &Re_CSpriteRender::constructor1);
}
