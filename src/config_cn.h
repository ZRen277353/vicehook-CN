// Portable settings for the Chinese fork. No global or AppData configuration.
#pragma once
#include <windows.h>
#include <string>

namespace vicecn {
inline std::wstring envPath(const wchar_t* name) {
    DWORD n = GetEnvironmentVariableW(name, nullptr, 0);
    if (!n) return {};
    std::wstring value(n, L'\0');
    DWORD copied = GetEnvironmentVariableW(name, value.data(), n);
    if (!copied || copied >= n) return {};
    value.resize(copied);
    while (value.size() > 3 && (value.back() == L'\\' || value.back() == L'/')) value.pop_back();
    return value;
}
inline const std::wstring& home() {
    static const std::wstring root = [] {
        auto value = envPath(L"VICEHOOK_HOME");
        if (value.empty()) value = envPath(L"DARNER_HOME");
        if (!value.empty()) return value;
        HMODULE module = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                          reinterpret_cast<LPCWSTR>(&home), &module);
        wchar_t file[32768]{};
        if (!GetModuleFileNameW(module, file, 32768)) return std::wstring(L".");
        value = file;
        auto slash = value.find_last_of(L"\\/");
        if (slash != std::wstring::npos) value.resize(slash);
        if (value.size() >= 5 && _wcsicmp(value.c_str() + value.size() - 5, L"\\mods") == 0)
            value.resize(value.size() - 5);
        return value;
    }();
    return root;
}
inline std::wstring ini() { return home() + L"\\ViceHook.ini"; }
inline int key(const wchar_t* name, int fallback) {
    const int value = static_cast<int>(GetPrivateProfileIntW(L"Keys", name, fallback, ini().c_str()));
    return value > 0 && value < 255 ? value : fallback;
}
inline const std::wstring& font() {
    static const std::wstring value = [] { wchar_t text[128]{};
        GetPrivateProfileStringW(L"Overlay", L"Font", L"Microsoft YaHei UI", text, 128, ini().c_str());
        return std::wstring(text[0] ? text : L"Microsoft YaHei UI"); }();
    return value;
}
} // namespace vicecn
