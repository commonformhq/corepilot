#pragma once

#include <string>
#include <vector>
#include <optional>

enum class CpuMode {
    Any,
    PCores,
    ECores
};

enum class PriorityMode {
    Normal,
    BelowNormal,
    AboveNormal,
    High
};

struct Rule {
    std::wstring exe;
    CpuMode cpu;
    PriorityMode priority;
};

class RuleManager {
public:
    bool load(const std::string& path);

    std::optional<Rule> match(const std::wstring& exeName) const;

private:
    std::vector<Rule> rules;

    CpuMode parseCpu(const std::string& val);
    PriorityMode parsePriority(const std::string& val);
};