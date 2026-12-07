#pragma once

// Допоміжні функції для роботи з UTF-8 текстом (внутрішні для DLL).

#include <cstddef>
#include <string>

namespace Notify {
namespace Text {

// Кількість символів (а не байтів) у рядку UTF-8.
inline std::size_t length(const std::string& s)
{
    std::size_t n = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) ++n;
    return n;
}

// Обрізати рядок до maxChars символів, не розриваючи UTF-8 послідовності.
inline std::string truncate(const std::string& s, std::size_t maxChars)
{
    std::size_t chars = 0;
    for (std::size_t i = 0; i < s.size(); ++i) {
        if ((static_cast<unsigned char>(s[i]) & 0xC0) != 0x80) {
            if (chars == maxChars) return s.substr(0, i) + "...";
            ++chars;
        }
    }
    return s;
}

inline bool isAscii(const std::string& s)
{
    for (unsigned char c : s)
        if (c >= 0x80) return false;
    return true;
}

// Екранування рядка для JSON.
inline std::string jsonEscape(const std::string& s)
{
    std::string out;
    for (char c : s) {
        switch (c) {
        case '"':  out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\n': out += "\\n";  break;
        case '\r': break;
        case '\t': out += "\\t";  break;
        default:   out += c;
        }
    }
    return out;
}

inline bool isDigit(char c) { return c >= '0' && c <= '9'; }

inline bool isLatinOrDigit(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || isDigit(c);
}

} // namespace Text
} // namespace Notify
