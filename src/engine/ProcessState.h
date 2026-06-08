#pragma once

#include <windows.h>
#include <string>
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

    bool saveSession(const std::string& path);

    bool loadSession(const std::string& path);

private:
    ProcessIdentityManager identityManager;

    std::unordered_map<
        ProcessIdentity,
        OriginalProcessState,
        ProcessIdentityHash
    > states;
};