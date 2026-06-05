#pragma once

#include <windows.h>
#include <cstdint>
#include <functional>
#include <cstddef>

struct ProcessIdentity
{
    DWORD pid = 0;
    uint64_t creationTime = 0;

    bool operator==(const ProcessIdentity& other) const
    {
        return pid == other.pid &&
            creationTime == other.creationTime;
    }
};

struct ProcessIdentityHash
{
    std::size_t operator()(const ProcessIdentity& id) const
    {
        auto h1 = std::hash<DWORD>{}(id.pid);
        auto h2 = std::hash<uint64_t>{}(id.creationTime);

        return h1 ^ (h2 << 1);
    }
};

class ProcessIdentityManager
{
public:
    ProcessIdentity getIdentity(DWORD pid) const;
};