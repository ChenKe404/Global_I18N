#include "TextRender.h"
#include <hack/patch.h>

DEF_IMP(CTextRender::CTextRender(
), 0x005AA240)

DEF_IMP(CTextRender::~CTextRender(
), 0x005363FB)

DEF_IMP(int CTextRender::GetID(
	wchar_t
), 0x00536400)

DEF_IMP(double CTextRender::GetScaleCharWidth(
	wchar_t
), 0x00536946)

DEF_IMP(double CTextRender::GetScaleCharWidth(
	wchar_t,
	wchar_t
), 0x005369DB)

DEF_IMP(int CTextRender::GetTextHeight(
	const wchar_t*
), 0x00536443)

DEF_IMP(int16_t CTextRender::GetTextWidth(
	const wchar_t*
), 0x00537AE3)

DEF_IMP(int CTextRender::GetXofs(
	int
), 0x005366C7)

DEF_IMP(int CTextRender::SetColor(
	ARGB32
), 0x0053641C)

DEF_IMP(int CTextRender::SetOpacity(
	int
), 0x0053642C)

DEF_IMP(int CTextRender::SetScale(
	float
), 0x0053635C)

DEF_IMP(int CTextRender::Swap(
	CTextRender*
), 0x005AA450)

DEF_IMP(BOOL CTextRender::LoadKrn(
	const char*
), 0x005364DA)

DEF_IMP(BOOL CTextRender::Load(
	const char*
), 0x005AA310)

DEF_IMP(int CTextRender::Bind(
	CSpriteRender*, 
	int, int, int, 
	int, int
), 0x00536728)

DEF_IMP(void CTextRender::DrawStringW(
	const wchar_t*, 
	int, int, int
), 0x00536A48)

DEF_IMP(int CTextRender::DrawStringA(
	const char*,
	int, int, int
), 0x00537CE4)
