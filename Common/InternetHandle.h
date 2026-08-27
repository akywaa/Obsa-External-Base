#pragma once
#include <Windows.h>
#include <wininet.h>
#include <memory>

struct InternetHandleDeleter {
    void operator()(void* handle) const {
        if (handle) InternetCloseHandle((HINTERNET)handle);
    }
};

using InternetHandle = std::unique_ptr<void, InternetHandleDeleter>;

inline InternetHandle MakeInternetHandle(HINTERNET raw) {
    return InternetHandle((void*)raw);
}
