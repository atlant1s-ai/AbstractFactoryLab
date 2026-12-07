# Альтернативна збірка (CLion / VS Code / командний рядок).
# У Visual Studio простіше відкрити SingletonLab.sln.
cmake_minimum_required(VERSION 3.16)
project(SingletonLab LANGUAGES CXX)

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

# ---- Бібліотека з Одинаками (DLL / .so) ----
add_library(SingletonLib SHARED
    SingletonLib/dllmain.cpp
    SingletonLib/DbManager.cpp
    SingletonLib/Logger.cpp
    SingletonLib/DocumentSaver.cpp
)
target_include_directories(SingletonLib PUBLIC SingletonLib)
target_compile_definitions(SingletonLib PRIVATE SINGLETONLIB_EXPORTS)

# ---- Консольний застосунок з кількох модулів ----
add_executable(LanInventoryApp
    LanInventoryApp/main.cpp
    LanInventoryApp/InventoryModule.cpp
    LanInventoryApp/ReportModule.cpp
    LanInventoryApp/JournalModule.cpp
    LanInventoryApp/SingletonCheck.cpp
    LanInventoryApp/UiHelpers.cpp
)
target_link_libraries(LanInventoryApp PRIVATE SingletonLib)
