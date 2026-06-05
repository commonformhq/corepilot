#pragma once

#include <windows.h>
#include <string>
#include <vector>

struct ProcessInfo {
    DWORD pid;
    std::wstring name;
};

class ProcessTracker {
public:
    std::vector<ProcessInfo> listProcesses();
};