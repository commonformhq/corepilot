#pragma once

#include <windows.h>
#include <vector>
#include "CpuTopology.h"
#include "RuleManager.h"

class AffinityManager {
public:
    void initialize(const CpuTopology& topology);

    bool apply(DWORD pid, CpuMode mode);

private:
    std::vector<ULONG> pCores;
    std::vector<ULONG> eCores;
};