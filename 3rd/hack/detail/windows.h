#ifndef PLATFORM_WIN32_H
#define PLATFORM_WIN32_H

#include <cstdint>
#include <windows.h>

namespace ck
{

enum OPCODE {
    OP_CALL = 0xE8,     // call
    OP_JMP = 0xE9,      // jmp

    OP_JZ = 0x74,       // jz xx; 2字节,地址为相对下一句指令的偏移
    OP_JNP = 0x7B       // jnp xx; 2字节,
};

#pragma pack(1)     // 1字节对齐
struct OPCMD
{
    uint8_t op = 0;     // 操作
    uintptr_t address = 0;  // 操作地址
};
#pragma pack()

// 读取目标地址的指令
inline void read_cmd(uintptr_t address, char* cmd,int size)
{
    DWORD oldpro = 0, pro = 0;
    VirtualProtect((void*&)address, size, PAGE_EXECUTE_READ, &oldpro);
    memcpy(cmd, (void*&)address, size);
    VirtualProtect((void*&)address, size, oldpro, &pro);  // 还原保护
}

// 向目标地址写入指令
inline void write_cmd(uintptr_t address, const char* cmd,int size)
{
    DWORD oldpro = 0, pro = 0;
    VirtualProtect((void*&)address, size, PAGE_EXECUTE_READWRITE, &oldpro);
    memcpy((void*&)address, cmd, size);
    VirtualProtect((void*&)address, size, oldpro, &pro);  // 还原保护
}

// 向目标地址写入操作
inline void write_op(uintptr_t address, OPCMD op)
{
#ifdef WIN64
    TODO
#else
    op.address = op.address - address - sizeof(op);
#endif
    write_cmd(address,(char*)&op,sizeof(op));
}

}

#endif // PLATFORM_WIN32_H
