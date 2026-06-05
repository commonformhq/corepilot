#include "ProcessState.h"

bool ProcessState::capture(DWORD pid)
{
    auto identity =
        identityManager.getIdentity(pid);

    if (states.contains(identity))
    {
        return true;
    }

    HANDLE process =
        OpenProcess(
            PROCESS_QUERY_INFORMATION,
            FALSE,
            pid
        );

    if (!process)
    {
        return false;
    }

    DWORD priority =
        GetPriorityClass(process);

    if (priority == 0)
    {
        CloseHandle(process);
        return false;
    }

    OriginalProcessState state;
    state.priorityClass = priority;

    DWORD_PTR affinity = 0;
    DWORD_PTR systemAffinity = 0;
    if (GetProcessAffinityMask(process, &affinity, &systemAffinity))
    {
        state.affinityMask = affinity;
        state.affinityCaptured = true;
    }

    CloseHandle(process);

    states[identity] = state;

    return true;
}

bool ProcessState::restore(DWORD pid)
{
    auto identity =
        identityManager.getIdentity(pid);

    auto it =
        states.find(identity);

    if (it == states.end())
    {
        return false;
    }

    HANDLE process =
        OpenProcess(
            PROCESS_SET_INFORMATION,
            FALSE,
            pid
        );

    if (!process)
    {
        return false;
    }

    bool success =
        SetPriorityClass(
            process,
            it->second.priorityClass
        );

    if (success && it->second.affinityCaptured)
    {
        success = SetProcessAffinityMask(
            process,
            it->second.affinityMask
        );
    }

    CloseHandle(process);

    if (success)
    {
        states.erase(it);
    }

    return success;
}

bool ProcessState::hasState(DWORD pid) const
{
    auto identity =
        identityManager.getIdentity(pid);

    return states.contains(identity);
}

void ProcessState::cleanup()
{
    for (auto it = states.begin();
        it != states.end();)
    {
        HANDLE process =
            OpenProcess(
                PROCESS_QUERY_INFORMATION,
                FALSE,
                it->first.pid
            );

        if (!process)
        {
            it = states.erase(it);
            continue;
        }

        CloseHandle(process);

        ++it;
    }
}

void ProcessState::restoreAll()
{
    for (auto& [identity, state] : states)
    {
        HANDLE process =
            OpenProcess(
                PROCESS_SET_INFORMATION,
                FALSE,
                identity.pid
            );

        if (!process)
        {
            continue;
        }

        SetPriorityClass(
            process,
            state.priorityClass
        );

        if (state.affinityCaptured)
        {
            SetProcessAffinityMask(
                process,
                state.affinityMask
            );
        }

        CloseHandle(process);
    }

    states.clear();
}