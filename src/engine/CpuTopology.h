#pragma once
#include <vector>
#include <windows.h>

struct CpuCore {
    ULONG id;
    bool isPerformance;
};

class CpuTopology {
public:
    bool initialize();
    const std::vector<CpuCore>& getCores() const;

private:
    std::vector<CpuCore> cores;
};