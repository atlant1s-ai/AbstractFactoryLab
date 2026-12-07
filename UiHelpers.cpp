#include "UiHelpers.h"

#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

static bool g_inputEnded = false;

void setupConsole()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

static bool readLine(std::string& out)
{
#ifdef _WIN32
    // У консолі Windows std::cin погано читає кирилицю в UTF-8,
    // тому читаємо через ReadConsoleW і перетворюємо в UTF-8.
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
        if (wide.empty()) return false;
        while (!wide.empty() && (wide.back() == L'\n' || wide.back() == L'\r'))
            wide.pop_back();
        const int len = WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(),
                                            nullptr, 0, nullptr, nullptr);
        out.assign(len, '\0');
        WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(),
                            out.data(), len, nullptr, nullptr);
        return true;
    }
#endif
    if (!std::getline(std::cin, out)) return false;
    if (!out.empty() && out.back() == '\r') out.pop_back();
    return true;
}

static std::string trim(const std::string& s)
{
    const auto b = s.find_first_not_of(" \t");
    if (b == std::string::npos) return "";
    const auto e = s.find_last_not_of(" \t");
    return s.substr(b, e - b + 1);
}

std::string input(const std::string& prompt)
{
    std::cout << prompt << std::flush;
    std::string line;
    if (g_inputEnded || !readLine(line)) {
        g_inputEnded = true;
        std::cout << '\n';
        return "";
    }
    return trim(line);
}

bool inputEnded() { return g_inputEnded; }

std::string inputDefault(const std::string& prompt, const std::string& current)
{
    const std::string value = input(prompt + " [" + current + "]: ");
    return value.empty() ? current : value;
}

int inputInt(const std::string& prompt, int minValue, int defaultValue)
{
    while (true) {
        const std::string text = input(prompt);
        if (inputEnded()) return defaultValue >= 0 ? defaultValue : minValue;
        if (text.empty() && defaultValue >= 0) return defaultValue;
        char* end = nullptr;
        const long v = std::strtol(text.c_str(), &end, 10);
        if (!text.empty() && *end == '\0' && v >= minValue && v < 1000000)
            return static_cast<int>(v);
        std::cout << "    Введіть ціле число, не менше " << minValue << ".\n";
    }
}

bool isValidIp(const std::string& ip)
{
    std::stringstream ss(ip);
    std::string part;
    int parts = 0;
    while (std::getline(ss, part, '.')) {
        if (part.empty() || part.size() > 3) return false;
        for (char c : part)
            if (c < '0' || c > '9') return false;
        if (std::atoi(part.c_str()) > 255) return false;
        ++parts;
    }
    return parts == 4 && ip.back() != '.';
}

static std::size_t utf8Length(const std::string& s)
{
    std::size_t n = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) ++n;
    return n;
}

static std::string utf8Prefix(const std::string& s, std::size_t chars)
{
    std::size_t n = 0;
    for (std::size_t i = 0; i < s.size(); ++i) {
        if ((static_cast<unsigned char>(s[i]) & 0xC0) != 0x80) {
            if (n == chars) return s.substr(0, i);
            ++n;
        }
    }
    return s;
}

std::string fit(const std::string& text, std::size_t width)
{
    const std::size_t len = utf8Length(text);
    if (len > width) return utf8Prefix(text, width - 1) + "~";
    return text + std::string(width - len, ' ');
}

std::string fitRight(const std::string& text, std::size_t width)
{
    const std::size_t len = utf8Length(text);
    if (len >= width) return text;
    return std::string(width - len, ' ') + text;
}

std::string computerTable(const std::vector<Lan::Computer>& computers)
{
    std::ostringstream out;
    out << fitRight("№", 3) << " | " << fit("Хост", 11) << " | " << fit("IP-адреса", 13)
        << " | " << fit("Розміщення", 10) << " | " << fit("Процесор", 19) << " | "
        << fit("ОЗП", 5) << " | " << fit("Накопичувач", 14) << " | " << "Операційна система\n";
    out << "----+-------------+---------------+------------+---------------------+-------+"
           "----------------+--------------------\n";
    for (const Lan::Computer& c : computers) {
        out << fitRight(std::to_string(c.id), 3) << " | " << fit(c.hostname, 11) << " | "
            << fit(c.ip, 13) << " | " << fit(c.room, 10) << " | " << fit(c.cpu, 19) << " | "
            << fitRight(std::to_string(c.ramGb) + "GB", 5) << " | " << fit(c.storage, 14)
            << " | " << c.os << '\n';
    }
    return out.str();
}

std::string addressOf(const void* p)
{
    std::ostringstream out;
    out << "0x" << std::hex << reinterpret_cast<std::uintptr_t>(p);
    return out.str();
}

std::string nowString(const char* format)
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
