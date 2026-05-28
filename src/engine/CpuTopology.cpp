#include "CpuTopology.h"
#include <iostream>

bool CpuTopology::initialize() {
    DWORD len = 0;
    GetSystemCpuSetInformation(nullptr, 0, &len, GetCurrentProcess(), 0);

    std::vector<uint8_t> buffer(len);

    if (!GetSystemCpuSetInformation(
        reinterpret_cast<PSYSTEM_CPU_SET_INFORMATION>(buffer.data()),
        len,
        &len,
        GetCurrentProcess(),
        0)) {
        return false;
    }

    size_t offset = 0;
    while (offset < len) {
        auto* info = reinterpret_cast<PSYSTEM_CPU_SET_INFORMATION>(buffer.data() + offset);

        CpuCore core{};
        core.id = info->CpuSet.Id;

        // EfficiencyClass: 0 = P-core, >0 = E-core (generally)
        core.isPerformance = (info->CpuSet.EfficiencyClass == 0);

        cores.push_back(core);

        offset += info->Size;
    }

    return true;
}

const std::vector<CpuCore>& CpuTopology::getCores() const {
    return cores;
}