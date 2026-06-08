#include "CorePilotEngine.h"

#include <iostream>
#include <filesystem>

CorePilotEngine::CorePilotEngine()
    : ruleExecutor(
        affinityManager,
        priorityManager,
        processState)
{
}

void CorePilotEngine::onForegroundChange(DWORD pid)
{
    DWORD oldForegroundPid = currentForegroundPid.exchange(pid);

    // Mark both old and new foreground processes for rule re-application
    if (oldForegroundPid != 0) {
        ruleExecutor.markForReapply(oldForegroundPid);
    }
    if (pid != 0) {
        ruleExecutor.markForReapply(pid);
    }

    std::wcout << L"Foreground process changed to PID: " << pid << std::endl;
}

void CorePilotEngine::shutdown()
{
    running = false;

    std::cout << "Shutting down CorePilot..." << std::endl;

    std::string sessionPath = AppPaths::resolveConfigPath("session.json");
    processState.saveSession(sessionPath);

    processState.restoreAll();

    foregroundWatcher.stop();

    std::cout << "CorePilot shutdown complete." << std::endl;
}

bool CorePilotEngine::initialize()
{
    if (!cpuTopology.initialize())
    {
        std::cout
            << "Failed to initialize CPU topology"
            << std::endl;

        return false;
    }

    affinityManager.initialize(cpuTopology);

    // Load session state before applying rules
    std::string sessionPath = AppPaths::resolveConfigPath("session.json");
    processState.loadSession(sessionPath);

    // Load rules
    std::string rulesPath = AppPaths::resolveConfigPath("rules.json");
    bool loaded = ruleManager.load(rulesPath);

    if (!loaded)
    {
        std::cout
            << "Failed to load rules.json"
            << std::endl;

        return false;
    }

    // Set config directory based on where rules.json was loaded from
    std::filesystem::path rulesFilePath(rulesPath);
    if (rulesFilePath.has_parent_path())
    {
        AppPaths::setConfigDirectory(rulesFilePath.parent_path().string());
    }

    std::cout
        << "CorePilot initialized"
        << std::endl;

    // Initialize currentForegroundPid with the actual foreground window
    HWND foregroundWindow = GetForegroundWindow();
    if (foregroundWindow)
    {
        DWORD foregroundPid = 0;
        GetWindowThreadProcessId(foregroundWindow, &foregroundPid);
        if (foregroundPid != 0)
        {
            currentForegroundPid.store(foregroundPid);
            std::wcout << L"Initial foreground PID: " << foregroundPid << std::endl;
        }
    }

    if (!foregroundWatcher.start([this](DWORD pid) {
        this->onForegroundChange(pid);
    }))
    {
        std::cout << "Failed to start foreground watcher" << std::endl;
    }

    return true;
}

void CorePilotEngine::tick()
{
    processState.cleanup();

    ruleExecutor.cleanup();

    // Only enumerate processes periodically to reduce overhead
    if (ticksSinceLastEnumeration >= PROCESS_ENUMERATION_INTERVAL_TICKS)
    {
        cachedProcesses = processTracker.listProcesses();
        cachedProcesses.shrink_to_fit(); // Reduce memory usage
        ticksSinceLastEnumeration = 0;
    }

    ticksSinceLastEnumeration++;

    for (const auto& process : cachedProcesses)
    {
        auto rule =
            ruleManager.match(
                process.name);

        if (!rule.has_value())
        {
            continue;
        }

        DWORD currentForeground = currentForegroundPid.load();
        bool isForeground = (process.pid == currentForeground);

        Rule modifiedRule = *rule;

        if (isForeground)
        {
            if (modifiedRule.priority == PriorityMode::BelowNormal)
            {
                modifiedRule.priority = PriorityMode::Normal;
            }
        }
        else
        {
            if (modifiedRule.priority == PriorityMode::Normal)
            {
                modifiedRule.priority = PriorityMode::BelowNormal;
            }
        }

        auto result =
            ruleExecutor.execute(
                process.pid,
                modifiedRule);

        switch (result)
        {
        case RuleResult::Applied:
            std::wcout
                << L"Applied rule to "
                << process.name
                << L" ("
                << process.pid
                << L")"
                << (isForeground ? L" [FOREGROUND]" : L" [BACKGROUND]")
                << std::endl;
            break;

        case RuleResult::AlreadyApplied:
            break;

        case RuleResult::Failed:
            std::wcout
                << L"Failed rule for "
                << process.name
                << L" ("
                << process.pid
                << L")"
                << std::endl;
            break;
        }
    }
}