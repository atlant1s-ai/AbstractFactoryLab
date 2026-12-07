#pragma once

// Макрос експорту/імпорту символів DLL.
//  - Під час збірки бібліотеки визначено SINGLETONLIB_EXPORTS -> dllexport.
//  - У клієнтському проєкті -> dllimport.
#if defined(_WIN32)
    #ifdef SINGLETONLIB_EXPORTS
        #define SINGLETON_API __declspec(dllexport)
    #else
        #define SINGLETON_API __declspec(dllimport)
    #endif
#else
    #define SINGLETON_API __attribute__((visibility("default")))
#endif

// C4251: члени-класи STL (std::string, std::mutex...) в експортованому класі.
// Бібліотека і застосунок збираються одним компілятором, тому це безпечно.
#ifdef _MSC_VER
    #pragma warning(disable: 4251)
#endif
