#pragma once

#include "RuleManager.h"
#include "ProcessTracker.h"
#include "CpuTopology.h"
#include "AffinityManager.h"
#include "PriorityManager.h"
#include "ProcessState.h"
#include "RuleExecutor.h"
#include "AppPaths.h"
#include "ForegroundWatcher.h"
#include <atomic>

class CorePilotEngine
{
public:
    CorePilotEngine();

    bool initialize();

    void tick();

    void shutdown();

    bool isRunning() const { return running; }

private:
    static const int PROCESS_ENUMERATION_INTERVAL_TICKS = 5; // Enumerate every 5 ticks (5 seconds)
    int ticksSinceLastEnumeration = 0;
    std::vector<ProcessInfo> cachedProcesses;
    RuleManager ruleManager;

    ProcessTracker processTracker;

    CpuTopology cpuTopology;

    AffinityManager affinityManager;

    PriorityManager priorityManager;

    ProcessState processState;

    RuleExecutor ruleExecutor;

    AppPaths appPaths;

    ForegroundWatcher foregroundWatcher;

    bool running = true;

    std::atomic<DWORD> currentForegroundPid{0};

    void onForegroundChange(DWORD pid);
};