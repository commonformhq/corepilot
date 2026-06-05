#pragma once

#include <windows.h>

#include <unordered_set>

#include "RuleManager.h"
#include "AffinityManager.h"
#include "PriorityManager.h"
#include "ProcessState.h"
#include "ProcessIdentity.h"

enum class RuleResult {
    Applied,
    AlreadyApplied,
    Failed
};

class RuleExecutor {
public:
    RuleExecutor(
        AffinityManager& affinity,
        PriorityManager& priority,
        ProcessState& state
    );

    RuleResult execute(
        DWORD pid,
        const Rule& rule
    );

    void cleanup();

    void markForReapply(DWORD pid);
private:
    AffinityManager& affinityManager;
    PriorityManager& priorityManager;
    ProcessState& stateManager;
    ProcessIdentityManager identityManager;

    std::unordered_set<
        ProcessIdentity,
        ProcessIdentityHash
    > alreadyApplied;
};