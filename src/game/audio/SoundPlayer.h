#ifndef GAME_SOUND_PLAYER_H
#define GAME_SOUND_PLAYER_H

#include <mmeapi.h>
#include <dsound.h>
#include "datasource/WaveDataSource.h"
#include "datasource/WaveDecodeContext.h"
#include "AudioListener.h"

struct CAudioEnvironment;

/* 332 */
struct CSoundPlayerSub2
{
	int field_0;
	int field_4;
	float field_8;
	float field_C;
	float field_10;
	float field_14;
	float field_18;
	int nFlag;
	int field_20;
	float field_24;
	float flt_28;
	float field_2C;
	CWaveDataSource* pDS;
	float field_34;
	int field_38;
	int field_3C;
};

/* 334 */
struct CSoundPlayerSub
{
	int* vft;
	int field_4;
	int field_8;
	int field_C;
	float field_10;
	int field_14;
	int field_18;
	int field_1C;
	float field_20;
	int field_24;
	float field_28;
	int field_2C;
	int field_30;
	int field_34;
	float field_38;
	int field_3C;
	int field_40;
	int field_44;
	int field_48;
	int field_4C;
	int field_50;
	float field_54;
	float field_58;
	float field_5C;
	float field_60;
	float field_64;
	float field_68;
	int field_6C;
};

/* 333 */
struct CSoundPlayerSub1
{
	float flt_0;
	float flt_4;
	float field_8;
	float field_C;
	float field_10;
	int field_14;
	float field_18;
	int field_1C;
};

/* 331 */
struct CSoundPlayerSub4
{
	float field_0;
	float field_4;
	int field_8;
	int field_C;
	int field_10;
	int field_14;
	int field_18;
	int field_1C;
	float fVolume;
	int field_24;
};

/* 335 */
struct CSoundPlayer
{
	int* vft;
	float flt_4;
	float fMaxVolmue;
	float field_C;
	int nState;
	int nLastState;
	int field_18;
	int dwFrequency;
	int field_20;
	int field_24;
	CAudioEnvironment* pAudioEnv;
	CAudioListener* pListener;
	int field_30;
	float field_34;
	float flt_38;
	float flt_3C;
	float flt_40;
	float flt_44;
	int field_48;
	int field_4C;
	int field_50;
	CSoundPlayerSub2 sub2;
	CSoundPlayerSub sub;
	float field_104;
	int field_108;
	int field_10C;
	CSoundPlayerSub1 sub1;
	int field_130;
	IDirectSoundBuffer* pDSB;
	IDirectSound3DBuffer* pDSB3D;
	int field_13C;
	int nBlockAlign;
	int field_144;
	CWaveDecodeContext ctx;
	int iBlock;
	int nEndCur;
	int nLastCur;
	int field_174;
	int field_178;
	CSoundPlayerSub4 sub4;
	int field_1A4;
	IKsPropertySet* pKPS;
};

/* 337 */
struct CSoundPlayer2 : public CSoundPlayer
{
	int field_1AC;
	int field_1B0;
	int field_1B4;
	int field_1B8;
	int field_1BC;
	int field_1C0;
	int field_1C4;
	int field_1C8;
	int field_1CC;
	int field_1D0;
	int field_1D4;
	int field_1D8;
	int field_1DC;
	int field_1E0;
	int field_1E4;
	int field_1E8;
	int field_1EC;
	int field_1F0;
};

#endif // GAME_SOUND_PLAYER_H
