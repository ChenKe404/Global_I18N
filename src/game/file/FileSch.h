#ifndef GAME_FILE_SCH_H
#define GAME_FILE_SCH_H

struct CFileCache2;

/* 323 */
struct CFileSCH
{
	CFileCache2* file;
	int nRemain;
	int nSize;
	int nLength;
};

#endif // !GAME_FILE_SCH_H