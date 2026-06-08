#pragma once

#include <windows.h>
#include <string>
#include <unordered_map>
#include <vector>

class AppPaths
{
public:
    AppPaths();

    std::wstring getFullPath(DWORD pid);

    void addKnownPath(const std::wstring& exeName, const std::wstring& path);

    bool isKnownPath(const std::wstring& exeName) const;

    static std::string resolveConfigPath(const std::string& filename);

    static void setConfigDirectory(const std::string& path);

private:
    static std::string configDirectory;
    std::unordered_map<std::wstring, std::wstring> pathCache;
};
