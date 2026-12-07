#pragma once

// Макрос експорту/імпорту символів DLL.
//  - Коли компілюється сама бібліотека (визначено FURNITURELIB_EXPORTS),
//    класи та функції позначаються як __declspec(dllexport).
//  - Коли заголовок підключає клієнт, вони стають __declspec(dllimport).
#if defined(_WIN32)
    #ifdef FURNITURELIB_EXPORTS
        #define FURNITURE_API __declspec(dllexport)
    #else
        #define FURNITURE_API __declspec(dllimport)
    #endif
#else
    // Linux / macOS (збірка через CMake як .so / .dylib)
    #define FURNITURE_API __attribute__((visibility("default")))
#endif
