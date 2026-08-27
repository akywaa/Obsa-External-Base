#pragma once
#include <string>
#include <array>
#include <cstdint>

template <size_t N>
struct ObfStr {
    char data[N];
    static constexpr char Key = 0x5A;

    constexpr ObfStr(const char(&str)[N]) {
        for (size_t i = 0; i < N; ++i)
            data[i] = str[i] ^ Key;
    }

    std::string dec() const {
        std::string res(N - 1, '\0');
        for (size_t i = 0; i < N - 1; ++i)
            res[i] = data[i] ^ Key;
        return res;
    }
};

template <size_t N>
struct ObfWStr {
    wchar_t data[N];
    static constexpr wchar_t Key = 0x5A;

    constexpr ObfWStr(const wchar_t(&str)[N]) {
        for (size_t i = 0; i < N; ++i)
            data[i] = str[i] ^ Key;
    }

    std::wstring dec() const {
        std::wstring res(N - 1, L'\0');
        for (size_t i = 0; i < N - 1; ++i)
            res[i] = data[i] ^ Key;
        return res;
    }
};

#define OBF_STR(s) (ObfStr<sizeof(s)>(s).dec().c_str())
#define OBF_WSTR(s) (ObfWStr<sizeof(s)/sizeof(wchar_t)>(s).dec().c_str())
