#include "hook_it.h"
#include <assert.h>
#include <stdint.h>

#include "detail/op.h"

using namespace ck;

class HookItImp : public ck::HookIt
{
public:
    ~HookItImp()
    {
        HookItImp::unhook(); 
    }

    HookItImp(const char* dll_name, const char* old_func_name, void* new_func_ptr)
    {
        assert(dll_name && old_func_name);
        _new_ptr = new_func_ptr;
        HMODULE module = GetModuleHandleA(dll_name);
        assert(module != NULL);
        _old_ptr = (void*)GetProcAddress(module, old_func_name);

        memcpy((char*)&_cmd_old, _old_ptr, 5);
    }

#ifdef WIN32
    HookItImp(void* com_obj_ptr, uint32_t com_func_num, void* new_func_ptr)
    {
        assert(com_obj_ptr && new_func_ptr);
        _new_ptr = new_func_ptr;
        _old_ptr = (void*)*(INT_PTR*)(*(INT_PTR*)com_obj_ptr + (com_func_num * 4 - 4));

        memcpy((char*)&_cmd_old, _old_ptr, 5);
    }
#endif

    HookItImp(void* old_func_ptr, void* new_func_ptr)
    {
        assert(old_func_ptr && new_func_ptr);
        _new_ptr = new_func_ptr;
        _old_ptr = old_func_ptr;

        read_cmd((uintptr_t)_old_ptr, (char*)&_cmd_old, sizeof(OPCMD));
    }

    const bool hooked() const override
    {
        return _hooked;
    }

    void unhook() override
    {
        _hooked = false;
        write_cmd((uintptr_t)_old_ptr, (char*)&_cmd_old, sizeof(OPCMD));
    }

    void hook() override
    {
        _hooked = true;
        write_op((uintptr_t)_old_ptr,{ OP_JMP,(uintptr_t)_new_ptr });
    }
private:
    bool _hooked = false;
    OPCMD _cmd_old;         //保存原始地址的指令
    void* _old_ptr = NULL;	//原函数指针
    void* _new_ptr;		    //目标函数地址
};


HookItPtr ck::HookIt::$(const char* dll, const char* srcFunc, void* desFunc)
{
    return HookItPtr(new HookItImp(dll, srcFunc, desFunc));
}

HookItPtr ck::HookIt::$(void* obj, uint32_t comFuncNum, void* desFunc)
{
    return HookItPtr(new HookItImp(obj, comFuncNum, desFunc));
}

HookItPtr ck::HookIt::$(void* srcFunc, void* desFunc)
{
    return HookItPtr(new HookItImp(srcFunc, desFunc));
}
