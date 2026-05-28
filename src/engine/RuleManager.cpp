#include "RuleManager.h"
#include <fstream>
#include <iostream>
#include <filesystem>
#include "../../third_party/json.hpp"

using json = nlohmann::json;

bool RuleManager::load(const std::string& path) {
    std::cout << "Attempting to load rules from: " << path << std::endl;

    std::ifstream file(path);
    if (!file.is_open()) {
        std::cout << "Failed to open rules file: " << path << std::endl;
        return false;
    }

    json j;
    file >> j;

    rules.clear();

    for (auto& r : j["rules"]) {
        Rule rule;

        std::string exe = r["exe"];
        rule.exe = std::wstring(exe.begin(), exe.end());

        rule.cpu = parseCpu(r.value("cpu", "any"));
        rule.priority = parsePriority(r.value("priority", "normal"));

        rules.push_back(rule);
    }

    std::cout << "Loaded " << rules.size() << " rules\n";
    return true;
}

std::optional<Rule> RuleManager::match(const std::wstring& exeName) const {
    for (const auto& r : rules) {
        if (_wcsicmp(r.exe.c_str(), exeName.c_str()) == 0) {
            return r;
        }
    }
    return std::nullopt;
}

CpuMode RuleManager::parseCpu(const std::string& val) {
    if (val == "pcores") return CpuMode::PCores;
    if (val == "ecores") return CpuMode::ECores;
    return CpuMode::Any;
}

PriorityMode RuleManager::parsePriority(const std::string& val) {
    if (val == "below_normal") return PriorityMode::BelowNormal;
    if (val == "above_normal") return PriorityMode::AboveNormal;
    if (val == "high") return PriorityMode::High;
    return PriorityMode::Normal;
}