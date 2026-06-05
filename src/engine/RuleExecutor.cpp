#include "RuleExecutor.h"

#include <iostream>

RuleExecutor::RuleExecutor(
    AffinityManager& affinity,
    PriorityManager& priority,
    ProcessState& state)
    : affinityManager(affinity),
    priorityManager(priority),
    stateManager(state)
{
}

RuleResult RuleExecutor::execute(
    DWORD pid,
    const Rule& rule)
{
    //
    // Prevent duplicate application.
    //
    auto identity =
        identityManager.getIdentity(pid);

    if (alreadyApplied.contains(identity))
    {
        return RuleResult::AlreadyApplied;
    }

    std::cout
        << "Applying rule to PID "
        << pid
        << std::endl;

    //
    // Capture original process state before
    // making any modifications.
    //
    if (!stateManager.capture(pid))
    {
        std::cout
            << "Warning: Failed to capture state"
            << std::endl;
    }

    //
    // Apply CPU placement.
    //
    affinityManager.apply(
        pid,
        rule.cpu
    );

    //
    // Apply priority.
    //
    priorityManager.apply(
        pid,
        rule.priority
    );

    //
    // Mark process as handled.
    //
    alreadyApplied.insert(identity);
    return RuleResult::Applied;

}
void RuleExecutor::cleanup()
{
    for (auto it = alreadyApplied.begin();
        it != alreadyApplied.end();)
    {
        HANDLE process =
            OpenProcess(
                PROCESS_QUERY_INFORMATION,
                FALSE,
                it->pid
            );

        if (!process)
        {
            it =
                alreadyApplied.erase(it);

            continue;
        }

        CloseHandle(process);

        ++it;
    }
}

void RuleExecutor::markForReapply(DWORD pid)
{
    auto identity = identityManager.getIdentity(pid);
    alreadyApplied.erase(identity);
}