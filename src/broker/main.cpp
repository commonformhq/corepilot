#include "../engine/ForegroundWatcher.h"
#include "../engine/ProcessTracker.h"
#include "../engine/RuleManager.h"
#include "../engine/AffinityManager.h"
#include "../engine/PriorityManager.h"
#include "../engine/CpuTopology.h"

#include <windows.h>
#include <iostream>
#include <filesystem>

std::optional<std::filesystem::path> findConfig() {
    namespace fs = std::filesystem;
    fs::path current = fs::current_path();

    for (int i = 0; i < 10; i++) {
        fs::path candidate = current / "config" / "rules.json";
        if (fs::exists(candidate)) return candidate;

        if (current.has_parent_path())
            current = current.parent_path();
        else
            break;
    }

    return std::nullopt;
}

int main() {
    std::cout << "CorePilot Execution Engine Test\n";

    // Load config
    RuleManager rules;
    auto configPath = findConfig();

    if (!configPath || !rules.load(configPath->string())) {
        std::cout << "Failed to load rules\n";
        return 1;
    }

    // Init CPU topology
    CpuTopology topology;
    if (!topology.initialize()) {
        std::cout << "Failed to detect CPU topology\n";
        return 1;
    }

    AffinityManager affinity;
    affinity.initialize(topology);

    PriorityManager priority;
    ProcessTracker tracker;
    ForegroundWatcher watcher;

    watcher.start([&](DWORD pid) {
        auto processes = tracker.listProcesses();

        for (auto& p : processes) {
            if (p.pid == pid) {
                std::wcout << L"[FOREGROUND] " << p.name << std::endl;

                auto match = rules.match(p.name);
                if (match) {
                    std::wcout << L"  -> Applying rule\n";

                    affinity.apply(pid, match->cpu);
                    priority.apply(pid, match->priority);

                }
                else {
                    std::wcout << L"  -> No rule\n";
                }

                break;
            }
        }
        });

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}