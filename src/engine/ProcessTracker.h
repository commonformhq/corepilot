#pragma once

#include <windows.h>
#include <string>
#include <vector>
#include <optional>

struct ProcessInfo {
    DWORD pid;
    std::wstring name;
};

class ProcessTracker {
public:
    std::vector<ProcessInfo> listProcesses();

    std::optional<ProcessInfo> getProcess(DWORD pid);
};