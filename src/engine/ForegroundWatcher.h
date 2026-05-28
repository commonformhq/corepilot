#pragma once

#include <windows.h>
#include <functional>

class ForegroundWatcher {
public:
    using Callback = std::function<void(DWORD pid)>;

    bool start(Callback cb);
    void stop();

private:
    static void CALLBACK WinEventProc(
        HWINEVENTHOOK hook,
        DWORD event,
        HWND hwnd,
        LONG idObject,
        LONG idChild,
        DWORD dwEventThread,
        DWORD dwmsEventTime
    );

    static Callback callback;
    HWINEVENTHOOK hookHandle = nullptr;
};