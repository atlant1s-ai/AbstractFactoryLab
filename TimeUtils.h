#pragma once

// Внутрішній допоміжний заголовок DLL: поточна дата і час рядком.

#include <ctime>
#include <string>

namespace Lan {

inline std::string nowString(const char* format = "%Y-%m-%d %H:%M:%S")
{
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[64];
    std::strftime(buf, sizeof(buf), format, &tm);
    return buf;
}

} // namespace Lan
