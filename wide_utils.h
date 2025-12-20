// wide_utils.h
#ifndef WIDE_UTILS_H
#define WIDE_UTILS_H

#include <string>
#include <locale>
#include <codecvt>

inline std::string ws2s(const std::wstring& wstr) {
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    return converter.to_bytes(wstr);
}

inline std::wstring s2ws(const std::string& str) {
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    return converter.from_bytes(str);
}

#endif // WIDE_UTILS_H