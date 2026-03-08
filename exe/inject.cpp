#include "inject.h"
#include <iostream>
#include <vector>
#include <functional>

#define Out std::cout
#define Err std::cerr
#define End std::endl

struct free_gaurd {
    free_gaurd(std::function<void()> func) noexcept
        : _func(std::move(func))
    {}
    free_gaurd(free_gaurd&& o) noexcept
        : _func(std::move(o._func)) 
    { o._func = nullptr; }
    ~free_gaurd() {
        if(_func) _func();
    }
private:
    std::function<void()> _func;
};
template<typename Func>
free_gaurd make_free_guard(Func&& func) {
    return free_gaurd{ std::forward<Func>(func) };
}

static std::string get_module_filename(HMODULE hModule) {
    DWORD size = MAX_PATH;
    while (1) {
        std::vector<char> buf(size);
        // 调用 API
        auto ret = GetModuleFileNameA(hModule, buf.data(), size);
        if (ret == 0)
            return "";
        if (ret < size)
            return buf.data();
        size += 256;    // 缓冲区不足
    }
}

static bool create_process(const std::string& path, PROCESS_INFORMATION& pi, STARTUPINFOA& si) {
    ZeroMemory(&pi, sizeof(pi));
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOW;

    size_t pos = path.find_last_of("/\\");
    std::string work_dir = path.substr(0, pos + 1);
    if (pos == path.npos)
        work_dir = ".";
    Out << "工作目录: " << work_dir << End;

    auto _path = (LPSTR)path.c_str();
    return ::CreateProcessA(NULL, _path, NULL, NULL, FALSE, CREATE_SUSPENDED, NULL, work_dir.c_str(), &si, &pi) && pi.hProcess;
}

PROCESS_INFORMATION create_process(const std::string& exe_path) {
    //启动目标进程
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    if (!create_process(exe_path, pi, si));
        Err << "创建进程失败!" << End;
    return pi;
}

bool do_inject(PROCESS_INFORMATION pi, const std::string& dll_path) {
    // 创建虚拟内存,放置dll路径
    LPVOID path = VirtualAllocEx(pi.hProcess, NULL, dll_path.size() + 1, MEM_COMMIT, PAGE_READWRITE);
    if (!path) {
        Err << "开辟虚拟内存空间失败,内存空间不足或权限不够!" << End;
        return false;
    }
    auto fg1_path = make_free_guard([path, &pi]() { VirtualFreeEx(pi.hProcess, path, 0, MEM_RELEASE); });

    // 写入dll路径
    auto ret = WriteProcessMemory(pi.hProcess, path, dll_path.data(), dll_path.size() + 1, NULL);
    if (!ret) {
        Err << "写入数据到进程内存失败!" << End;
        return false;
    }
    // 获取LoadLibraryA模块:用于加载dll;
    HMODULE module = GetModuleHandleA("kernel32");
    if (!module) {
        Err << "kernel32模块加载失败!" << End;
        return false;
    }

    auto pfn = (PTHREAD_START_ROUTINE)GetProcAddress(module, "LoadLibraryA");
    // 在线程中执行dll中的入口函数：即导入dll
    HANDLE remoteThread = CreateRemoteThread(pi.hProcess, NULL, 0, pfn, path, 0, NULL);
    if (!remoteThread) {
        Err << "创建远程线程失败!" << End;
        return false;
    }

    WaitForSingleObject(remoteThread, INFINITE);
    CloseHandle(remoteThread);
    return true;
}