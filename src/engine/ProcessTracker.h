#pragma once

#include <cstdint>
#include <vector>
#include <string>

struct ProcessInfo {
    uint32_t pid;          // instead of DWORD
    std::wstring name;
};

class ProcessTracker {
public:
    std::vector<ProcessInfo> listProcesses();
};