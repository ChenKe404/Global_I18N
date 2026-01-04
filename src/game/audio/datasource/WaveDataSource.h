#ifndef GAME_WAVEDATASOURCE_H
#define GAME_WAVEDATASOURCE_H

#include "WaveDecodeContext.h"

/* 317 */
struct CFileSCH;
struct CWaveDataSource
{
	CWaveDataSource* pLeft;
	CWaveDataSource* pRight;
	uint32_t nID;

	virtual ~CWaveDataSource() = 0;
	virtual BOOL ReadFromSoundCache(CFileSCH* hf) = 0;
	virtual int GetPcmRemain(CWaveDecodeContext* a2) = 0;
	virtual bool WriteTo(CWaveDecodeContext* ctx, char* memDst, uint32_t sourceSize) = 0;
	virtual bool Next(CWaveDecodeContext* a2, BOOL a3) = 0;
	virtual int sub_52A437(FILE** a1) = 0;
	virtual int GetSize() = 0;
};

#endif // !GAME_WAVEDATASOURCE_H
