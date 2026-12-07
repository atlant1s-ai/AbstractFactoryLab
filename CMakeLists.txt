# Альтернативна збірка (CLion / VS Code / командний рядок).
# У Visual Studio простіше відкрити FactoryMethodLab.sln.
cmake_minimum_required(VERSION 3.16)
project(FactoryMethodLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(MSVC)
    add_compile_options(/utf-8 /W3)
else()
    add_compile_options(-Wall -Wextra)
endif()

# ---- Бібліотека з патерном (DLL / .so) ----
add_library(NotificationLib SHARED
    NotificationLib/dllmain.cpp
    NotificationLib/NotificationSender.cpp
    NotificationLib/EmailNotification.cpp
    NotificationLib/SmsNotification.cpp
    NotificationLib/PushNotification.cpp
    NotificationLib/MessengerNotification.cpp
)
target_include_directories(NotificationLib PUBLIC NotificationLib)
target_compile_definitions(NotificationLib PRIVATE NOTIFICATIONLIB_EXPORTS)

# ---- Консольний застосунок ----
add_executable(NotificationApp
    NotificationApp/main.cpp
    NotificationApp/ConsoleIO.cpp
)
target_link_libraries(NotificationApp PRIVATE NotificationLib)
