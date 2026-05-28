#include "AffinityManager.h"
#include <iostream>

void AffinityManager::initialize(const CpuTopology& topology) {
    for (const auto& core : topology.getCores()) {
        if (core.isPerformance) {
            pCores.push_back(core.id);
        }
        else {
            eCores.push_back(core.id);
        }
    }

    std::cout << "Detected " << pCores.size() << " P-cores and "
        << eCores.size() << " E-cores\n";
}

bool AffinityManager::apply(DWORD pid, CpuMode mode) {
    HANDLE hProcess = OpenProcess(PROCESS_SET_INFORMATION, FALSE, pid);
    if (!hProcess) {
        std::cout << "Failed to open process for affinity\n";
        return false;
    }

    const std::vector<ULONG>* target = nullptr;

    switch (mode) {
    case CpuMode::PCores:
        target = &pCores;
        break;
    case CpuMode::ECores:
        target = &eCores;
        break;
    default:
        CloseHandle(hProcess);
        return true; // no change
    }

    if (target->empty()) {
        std::cout << "No cores available for selected mode\n";
        CloseHandle(hProcess);
        return false;
    }

    BOOL result = SetProcessDefaultCpuSets(
        hProcess,
        target->data(),
        static_cast<ULONG>(target->size())
    );

    if (!result) {
        std::cout << "Failed to set CPU sets\n";
    }
    else {
        std::cout << "CPU affinity applied\n";
    }

    CloseHandle(hProcess);
    return result;
}