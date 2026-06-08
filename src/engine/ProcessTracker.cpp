#include "ProcessTracker.h"
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>

std::vector<ProcessInfo> ProcessTracker::listProcesses() {
    std::vector<ProcessInfo> processes;

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if (snapshot == INVALID_HANDLE_VALUE)
        return processes;

    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);

    if (Process32FirstW(snapshot, &entry)) {
        do {
            ProcessInfo info;
            info.pid = entry.th32ProcessID;
            info.name = std::wstring(entry.szExeFile);

            processes.push_back(info);
        } while (Process32NextW(snapshot, &entry));
    }

    CloseHandle(snapshot);
    return processes;
}

std::optional<ProcessInfo> ProcessTracker::getProcess(DWORD pid) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return std::nullopt;
    }

    wchar_t path[MAX_PATH * 2];
    DWORD size = MAX_PATH * 2;

    if (!QueryFullProcessImageNameW(process, 0, path, &size)) {
        CloseHandle(process);
        return std::nullopt;
    }

    // Extract just the filename from the full path
    std::wstring fullPath(path, size);
    size_t lastSlash = fullPath.find_last_of(L"\\/");
    std::wstring filename = (lastSlash != std::wstring::npos) ? fullPath.substr(lastSlash + 1) : fullPath;

    CloseHandle(process);

    ProcessInfo info;
    info.pid = pid;
    info.name = filename;
    return info;
}