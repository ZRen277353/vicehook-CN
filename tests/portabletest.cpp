#include "../src/config_cn.h"
#include <filesystem>
#include <cstdio>
int wmain(int argc, wchar_t** argv) {
    if (argc != 2) return 2;
    std::wstring root = std::filesystem::absolute(argv[1]).wstring();
    std::filesystem::create_directories(root);
    SetEnvironmentVariableW(L"VICEHOOK_HOME", (root + L"\\").c_str());
    const auto file = root + L"\\ViceHook.ini";
    FILE* out = nullptr;
    if (_wfopen_s(&out, file.c_str(), L"wb") || !out) return 3;
    const unsigned char bom[] = {0xff, 0xfe};
    fwrite(bom, 1, sizeof(bom), out); fclose(out);
    if (!WritePrivateProfileStringW(L"Keys", L"Menu", L"116", file.c_str())) return 4;
    WritePrivateProfileStringW(L"Keys", L"Console", L"999", file.c_str());
    WritePrivateProfileStringW(L"Overlay", L"Font", L"微软雅黑", file.c_str());
    if (vicecn::home() != root || vicecn::ini() != file) return 5;
    if (vicecn::key(L"Menu", VK_F4) != VK_F5) return 6;
    if (vicecn::key(L"Console", VK_OEM_3) != VK_OEM_3) return 7;
    if (vicecn::key(L"Reload", VK_INSERT) != VK_INSERT) return 8;
    if (vicecn::font() != L"微软雅黑") return 9;
    puts("PASS portable configuration: Unicode directory/font, INI location, key override, invalid-key fallback.");
    return 0;
}
