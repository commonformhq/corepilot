#include "PriorityManager.h"
#include <iostream>

bool PriorityManager::apply(DWORD pid, PriorityMode mode) {
    HANDLE hProcess = OpenProcess(PROCESS_SET_INFORMATION, FALSE, pid);
    if (!hProcess) {
        std::cout << "Failed to open process for priority\n";
        return false;
    }

    DWORD priorityClass = NORMAL_PRIORITY_CLASS;

    switch (mode) {
    case PriorityMode::BelowNormal:
        priorityClass = BELOW_NORMAL_PRIORITY_CLASS;
        break;
    case PriorityMode::AboveNormal:
        priorityClass = ABOVE_NORMAL_PRIORITY_CLASS;
        break;
    case PriorityMode::High:
        priorityClass = HIGH_PRIORITY_CLASS;
        break;
    default:
        priorityClass = NORMAL_PRIORITY_CLASS;
        break;
    }

    BOOL result = SetPriorityClass(hProcess, priorityClass);

    if (!result) {
        std::cout << "Failed to set priority\n";
    }
    else {
        std::cout << "Priority applied\n";
    }

    CloseHandle(hProcess);
    return result;
}