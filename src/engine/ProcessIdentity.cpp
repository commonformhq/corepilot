#include "ProcessIdentity.h"

ProcessIdentity ProcessIdentityManager::getIdentity(
    DWORD pid) const
{
    ProcessIdentity identity;
    identity.pid = pid;

    HANDLE process =
        OpenProcess(
            PROCESS_QUERY_INFORMATION,
            FALSE,
            pid
        );

    if (!process)
    {
        return identity;
    }

    FILETIME creation{};
    FILETIME exit{};
    FILETIME kernel{};
    FILETIME user{};

    if (GetProcessTimes(
        process,
        &creation,
        &exit,
        &kernel,
        &user))
    {
        ULARGE_INTEGER value;

        value.LowPart =
            creation.dwLowDateTime;

        value.HighPart =
            creation.dwHighDateTime;

        identity.creationTime =
            value.QuadPart;
    }

    CloseHandle(process);

    return identity;
}