#pragma once

// Макрос експорту/імпорту символів DLL.
//  - Під час збірки бібліотеки визначено NOTIFICATIONLIB_EXPORTS
//    -> класи позначаються __declspec(dllexport).
//  - Клієнт підключає цей заголовок без макросу -> __declspec(dllimport).
#if defined(_WIN32)
    #ifdef NOTIFICATIONLIB_EXPORTS
        #define NOTIFY_API __declspec(dllexport)
    #else
        #define NOTIFY_API __declspec(dllimport)
    #endif
#else
    #define NOTIFY_API __attribute__((visibility("default")))
#endif
