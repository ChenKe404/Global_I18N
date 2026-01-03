#ifndef GAME_KRNDATA_H
#define GAME_KRNDATA_H

#include "../types.h"

struct CSpriteRender;

/* 254 */
struct CKrnData
{
	CSpriteRender* rdr;
	int idStart;
	int idEnd;
	int nDefaultWidth;
	int nColorDepth;
	int field_14;
	int field_18;
	int nLineHeight;
	int nY;
	int field_24;
	int nSpcaing;
	int field_2C;
	uint16_t** CharIdTable;
	__int16 nRow;
	__int16 chMax;
	__int16 field_38;
	int field_3C;
	int field_40;
	char* field_44; // char[10]
	char* field_48;	// char[3072]
	int bValid;
	int nColorOld;
	int bColorFlag;
	__int16 field_58;
	__int16 field_5A;
	int field_5C;
};

#endif // GAME_KRNDATA_H