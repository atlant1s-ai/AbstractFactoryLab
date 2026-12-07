# Альтернативна збірка (CLion / VS Code / командний рядок).
# У Visual Studio простіше відкрити AbstractFactoryLab.sln.
cmake_minimum_required(VERSION 3.16)
project(AbstractFactoryLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

# DLL і exe кладемо в одну папку, щоб програма знаходила бібліотеку.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(MSVC)
    add_compile_options(/utf-8 /W3)
else()
    add_compile_options(-Wall -Wextra)
endif()

# ---- Бібліотека з патерном (DLL / .so) ----
add_library(FurnitureLib SHARED
    FurnitureLib/src/dllmain.cpp
    FurnitureLib/src/Victorian.cpp
    FurnitureLib/src/Modern.cpp
    FurnitureLib/src/ArtDeco.cpp
    FurnitureLib/src/FactoryProvider.cpp
)
target_include_directories(FurnitureLib PUBLIC FurnitureLib/include)
target_compile_definitions(FurnitureLib PRIVATE FURNITURELIB_EXPORTS)

# ---- Клієнтський консольний застосунок ----
add_executable(ClientApp
    ClientApp/main.cpp
    ClientApp/FurnitureShop.cpp
)
target_link_libraries(ClientApp PRIVATE FurnitureLib)
