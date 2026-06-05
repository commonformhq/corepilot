#pragma once

#include <windows.h>
#include <string>
#include <unordered_map>

class AppPaths
{
public:
    AppPaths();

    std::wstring getFullPath(DWORD pid);

    void addKnownPath(const std::wstring& exeName, const std::wstring& path);

    bool isKnownPath(const std::wstring& exeName) const;

private:
    std::unordered_map<std::wstring, std::wstring> pathCache;
};
