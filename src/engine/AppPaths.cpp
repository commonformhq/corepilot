#include "AppPaths.h"
#include <iostream>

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
