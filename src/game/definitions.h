#ifndef GAME_DEFINITIONS_H
#define GAME_DEFINITIONS_H

double __cdecl XtoU(int x);
double __cdecl YtoV(int x);
int __cdecl StrHash(const char* a1);

void* __cdecl DoAllocate(int Size, int a2);
void __cdecl DoFree(void* Block);
void* __cdecl DoAllocate1(int a1, int a2);

template<typename T>
T* Allocate(size_t count, size_t a2) {
	auto sz = count * sizeof(T);
	auto mem = (T*)DoAllocate(sz, a2);
	memset(mem, 0, sz);
	return mem;
}

template<typename T>
T* Allocate1(size_t count, int a2) {
	auto sz = count * sizeof(T);
	auto mem = (T*)DoAllocate1(sz, a2);
	memset(mem, 0, sz);
	return mem;
}

#endif // GAME_DEFINITIONS_H