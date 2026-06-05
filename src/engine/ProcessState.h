#pragma once

#include <windows.h>

#include <unordered_map>

#include "ProcessIdentity.h"

struct OriginalProcessState
{
    DWORD priorityClass = NORMAL_PRIORITY_CLASS;
    DWORD_PTR affinityMask = 0;
    bool affinityCaptured = false;
};

class ProcessState
{
public:
    bool capture(DWORD pid);

    bool restore(DWORD pid);

    bool hasState(DWORD pid) const;

    void cleanup();

    void restoreAll();

private:
    ProcessIdentityManager identityManager;

    std::unordered_map<
        ProcessIdentity,
        OriginalProcessState,
        ProcessIdentityHash
    > states;
};