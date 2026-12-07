// Точка входу DLL (стандартний шаблон Visual Studio).

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

BOOL APIENTRY DllMain(HMODULE /*hModule*/, DWORD /*reason*/, LPVOID /*lpReserved*/)
{
    return TRUE;
}
#endif
