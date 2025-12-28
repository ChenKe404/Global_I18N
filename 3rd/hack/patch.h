#ifndef PATCH_H
#define PATCH_H

#include "detail/op.h"

namespace ck
{

//// 读取目标地址的指令
//inline void read_op(uintptr_t address, OPCMD& out) {
//    read_cmd(address,(char*)&out,sizeof(out));
//}

// 向目标地址写入操作指令
template<class T>
inline void write_op(uintptr_t address, T op_address, OPCODE code) {
    write_op(address,{ uint8_t(code), (uintptr_t)op_address });
}

template<typename T>
__forceinline T& make_global(const uintptr_t address)
{
    return *reinterpret_cast<T*>(address);
}

template<typename T>
__forceinline T* make_pointer(const uintptr_t address)
{
    return reinterpret_cast<T*>(address);
}

#define DEF_IMP(prototype, address, ...) \
/*[[ noreturn ]]*/ __declspec(noinline) __declspec(naked) \
    prototype { \
        _asm { mov eax, address } \
        _asm { jmp eax } \
}

#define DEF_IMP_INLINE(prototype, address, ...) \
/*[[ noreturn ]]*/ inline __declspec(naked) \
    prototype { \
        _asm { mov eax, address } \
        _asm { jmp eax } \
}

#define NAKED_FUNC_NOINLINE __declspec(noinline) __declspec(naked)

}

#endif // !PATCH_H
