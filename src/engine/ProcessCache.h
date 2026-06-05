#pragma once

#include <windows.h>
#include <unordered_map>
#include <optional>

#include "ProcessTracker.h"

class ProcessCache {
public:
    void refresh();

    std::optional<ProcessInfo> get(DWORD pid);

private:
    std::unordered_map<DWORD, ProcessInfo> cache;
    ProcessTracker tracker;
};