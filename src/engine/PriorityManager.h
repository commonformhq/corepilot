#pragma once

#include <windows.h>
#include "RuleManager.h"

class PriorityManager {
public:
    bool apply(DWORD pid, PriorityMode mode);
};