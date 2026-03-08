#ifndef INJECT_H
#define INJECT_H

#include <windows.h>
#include <processthreadsapi.h>
#include <string>

// 从文件创建挂起进程
PROCESS_INFORMATION create_process(const std::string& exe_path);

// 释放进程句柄
inline void free_process(PROCESS_INFORMATION pi) {
	CloseHandle(pi.hProcess);
}

// 恢复挂起进程运行
inline void resume_thread(PROCESS_INFORMATION pi) {
	ResumeThread(pi.hThread);
}

bool do_inject(PROCESS_INFORMATION pi, const std::string& dll_path);

inline bool do_inject(const std::string& exe_path, const std::string& dll_path) {
	auto pi = create_process(exe_path);
	if (!pi.hProcess)
		return false;
	if (do_inject(pi, dll_path)) {
		resume_thread(pi);
		free_process(pi);
		return true;
	}
	else 
	{
		free_process(pi);
		return false;
	}
}

#endif // INJECT_H
