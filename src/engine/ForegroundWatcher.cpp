#include "ForegroundWatcher.h"
#include <iostream>

ForegroundWatcher::Callback ForegroundWatcher::callback = nullptr;

bool ForegroundWatcher::start(Callback cb) {
    callback = cb;

    hookHandle = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND,
        EVENT_SYSTEM_FOREGROUND,
        nullptr,
        WinEventProc,
        0,
        0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS
    );

    if (!hookHandle) {
        std::cout << "Failed to install WinEvent hook\n";
        return false;
    }

    std::cout << "WinEvent hook installed successfully\n";
    return true;
}

void ForegroundWatcher::stop() {
    if (hookHandle) {
        UnhookWinEvent(hookHandle);
        hookHandle = nullptr;
    }
}

void CALLBACK ForegroundWatcher::WinEventProc(
    HWINEVENTHOOK,
    DWORD event,
    HWND hwnd,
    LONG,
    LONG,
    DWORD,
    DWORD
) {
    if (event != EVENT_SYSTEM_FOREGROUND || !hwnd) {
        return;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);

    std::cout << "[DEBUG] WinEvent fired. HWND: " << hwnd << ", PID: " << pid << std::endl;

    if (callback && pid != 0) {
        callback(pid);
    }
}