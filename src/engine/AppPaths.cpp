#include "AppPaths.h"
#include <iostream>
#include <filesystem>

std::string AppPaths::configDirectory = "";

AppPaths::AppPaths()
{
}

std::wstring AppPaths::getFullPath(DWORD pid)
{
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
    {
        return L"";
    }

    wchar_t path[MAX_PATH * 2];
    DWORD size = MAX_PATH * 2;

    BOOL result = QueryFullProcessImageNameW(process, 0, path, &size);
    CloseHandle(process);

    if (!result || size == 0)
    {
        return L"";
    }

    return std::wstring(path, size);
}

void AppPaths::addKnownPath(const std::wstring& exeName, const std::wstring& path)
{
    pathCache[exeName] = path;
}

bool AppPaths::isKnownPath(const std::wstring& exeName) const
{
    return pathCache.find(exeName) != pathCache.end();
}

void AppPaths::setConfigDirectory(const std::string& path)
{
    configDirectory = path;
}

std::string AppPaths::resolveConfigPath(const std::string& filename)
{
    // If config directory is set, use it
    if (!configDirectory.empty())
    {
        return configDirectory + "/" + filename;
    }

    std::string primaryPath = "config/" + filename;
    std::string fallbackPath = "../../../../../config/" + filename;

    // Try primary path first
    if (std::filesystem::exists(primaryPath))
    {
        return primaryPath;
    }

    // Try fallback path
    if (std::filesystem::exists(fallbackPath))
    {
        return fallbackPath;
    }

    // Return primary path for creation
    return primaryPath;
}
