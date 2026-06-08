#include "ProcessState.h"
#include <fstream>
#include <filesystem>
#include <iostream>
#include "../../third_party/json.hpp"

using json = nlohmann::json;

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
            PROCESS_SET_INFORMATION | PROCESS_QUERY_INFORMATION,
            FALSE,
            pid
        );

    if (!process)
    {
        return false;
    }

    // Verify creationTime matches to handle PID reuse
    FILETIME creationTime, exitTime, kernelTime, userTime;
    if (!GetProcessTimes(process, &creationTime, &exitTime, &kernelTime, &userTime))
    {
        CloseHandle(process);
        return false;
    }

    ULARGE_INTEGER uli;
    uli.LowPart = creationTime.dwLowDateTime;
    uli.HighPart = creationTime.dwHighDateTime;
    uint64_t currentCreationTime = uli.QuadPart;

    if (currentCreationTime != identity.creationTime)
    {
        // PID has been reused by a different process
        states.erase(it);
        CloseHandle(process);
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
                PROCESS_SET_INFORMATION | PROCESS_QUERY_INFORMATION,
                FALSE,
                identity.pid
            );

        if (!process)
        {
            continue;
        }

        // Verify creationTime matches to handle PID reuse
        FILETIME creationTime, exitTime, kernelTime, userTime;
        if (!GetProcessTimes(process, &creationTime, &exitTime, &kernelTime, &userTime))
        {
            CloseHandle(process);
            continue;
        }

        ULARGE_INTEGER uli;
        uli.LowPart = creationTime.dwLowDateTime;
        uli.HighPart = creationTime.dwHighDateTime;
        uint64_t currentCreationTime = uli.QuadPart;

        if (currentCreationTime != identity.creationTime)
        {
            // PID has been reused by a different process
            std::cout << "Skipping restore for PID " << identity.pid << " (creationTime mismatch)" << std::endl;
            CloseHandle(process);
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

bool ProcessState::saveSession(const std::string& path)
{
    json j;
    j["processes"] = json::array();

    for (const auto& [identity, state] : states)
    {
        json process;
        process["pid"] = identity.pid;
        process["creationTime"] = identity.creationTime;
        process["priorityClass"] = state.priorityClass;
        process["affinityMask"] = state.affinityMask;
        process["affinityCaptured"] = state.affinityCaptured;
        j["processes"].push_back(process);
    }

    // Create directory if it doesn't exist
    std::filesystem::path filePath(path);
    std::filesystem::path dirPath = filePath.parent_path();
    if (!dirPath.empty() && !std::filesystem::exists(dirPath))
    {
        std::filesystem::create_directories(dirPath);
    }

    std::ofstream file(path);
    if (!file.is_open())
    {
        std::cout << "Failed to open session file for writing: " << path << std::endl;
        return false;
    }

    file << j.dump(4);
    file.close();

    std::cout << "Saved session state to: " << path << std::endl;
    return true;
}

bool ProcessState::loadSession(const std::string& path)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cout << "No session file found at: " << path << std::endl;
        return false;
    }

    json j;
    try
    {
        file >> j;
    }
    catch (const json::exception& e)
    {
        std::cout << "Failed to parse session file: " << e.what() << std::endl;
        return false;
    }

    states.clear();

    for (const auto& p : j["processes"])
    {
        ProcessIdentity identity;
        identity.pid = p["pid"];
        identity.creationTime = p["creationTime"];

        OriginalProcessState state;
        state.priorityClass = p["priorityClass"];
        state.affinityMask = p["affinityMask"];
        state.affinityCaptured = p["affinityCaptured"];

        states[identity] = state;
    }

    std::cout << "Loaded session state from: " << path << " (" << states.size() << " processes)" << std::endl;
    return true;
}