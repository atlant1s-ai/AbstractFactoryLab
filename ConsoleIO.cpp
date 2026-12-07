#include "ConsoleIO.h"

#include <chrono>
#include <iostream>
#include <thread>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

static bool g_delays = true;

void setupConsole()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

std::optional<std::string> readLine()
{
#ifdef _WIN32
    // У консолі Windows std::cin погано читає кирилицю в UTF-8,
    // тому читаємо через ReadConsoleW і перетворюємо в UTF-8 самі.
    HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(in, &mode)) {
        std::wstring wide;
        wchar_t buf[256];
        DWORD read = 0;
        while (ReadConsoleW(in, buf, 256, &read, nullptr) && read > 0) {
            wide.append(buf, read);
            if (wide.back() == L'\n') break;
        }
        if (wide.empty()) return std::nullopt;
        while (!wide.empty() && (wide.back() == L'\n' || wide.back() == L'\r'))
            wide.pop_back();

        const int len = WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(),
                                            nullptr, 0, nullptr, nullptr);
        std::string utf8(len, '\0');
        WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(),
                            utf8.data(), len, nullptr, nullptr);
        return utf8;
    }
#endif
    std::string line;
    if (!std::getline(std::cin, line)) return std::nullopt;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line;
}

void delayMs(int milliseconds)
{
    if (g_delays)
        std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void setDelaysEnabled(bool enabled)
{
    g_delays = enabled;
}
