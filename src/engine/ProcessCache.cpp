#include "ProcessCache.h"

void ProcessCache::refresh() {
    cache.clear();

    auto processes = tracker.listProcesses();

    for (const auto& p : processes) {
        cache[p.pid] = p;
    }
}

std::optional<ProcessInfo> ProcessCache::get(DWORD pid) {
    auto it = cache.find(pid);

    if (it == cache.end()) {
        return std::nullopt;
    }

    return it->second;
}