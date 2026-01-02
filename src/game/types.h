#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include <d3d9.h>
#include "definitions.h"

/* 310 */
enum TextureType
{
	FL_TEXTURE_BMP = 0x1,
	FL_TEXTURE_PNG = 0x2,
	FL_TEXTURE_TGA = 0x3,
	FL_TEXTURE_DDS = 0x4,
};

/* 308 */
enum TextureFlag
{
	FL_TEXTURE_SQUARE = 0x20,
};

/* 298 */
using ARGB32 = uint32_t;
/* 309 */
using TextureFlags = int;

struct RectF {
	double left = 0;
	double top = 0;
	double right = 0;
	double bottom = 0;
};

struct CVertex
{
	float x;
	float y;
	float z;
	float rhw;
	ARGB32 diffuse;
	float u;
	float v;
};

/* 304 */
struct CSprite
{
	__int16 iPage;
	__int16 field_2;
	int field_4;
	__int16 field_8;
	uint16_t nX;	// 纹理坐标x
	uint16_t nY;	// 纹理坐标y
	int16_t nWidth;
	int16_t nHeight;
	__int16 nXofs;
	__int16 nYofs;
	__int16 field_16;
	int nHash;
};

/* 307 */
struct CSpriteInfo
{
	__int16 field_0;
	__int16 field_2;
	__int16 nType;
	uint16_t nCountSprite;
	__int16 nColorDepth;
	__int16 nCountPage;
	char lpName[256];
	int field_10C;
	int field_110;
	int field_114;
	int field_118;
};


#endif // GAME_TYPES_H