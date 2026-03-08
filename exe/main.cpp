#include "inject.h"
#include <windows.h>
#pragma comment(linker, "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")

int main()
{
	if (do_inject("I:\\Global_I18N\\out\\debug\\Global.bin", "Global.dll"))
		return 0;
	MessageBoxA(NULL, "Failed to start game!", "Error", MB_OK | MB_ICONERROR);
	return 1;
}