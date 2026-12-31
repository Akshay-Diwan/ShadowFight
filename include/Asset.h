#pragma once
#include <filesystem>
#include <string>
#define NOMINMAX
#include <windows.h>

inline std::filesystem::path getAssetPath(const std::string& filename)
{
    wchar_t buffer[MAX_PATH];

    GetModuleFileNameW(nullptr, buffer, MAX_PATH);

    std::filesystem::path exePath(buffer);

    std::filesystem::path assetPath =
        exePath.parent_path() / "assets" / filename;

    assetPath.make_preferred();

    return assetPath;
}