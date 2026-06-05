#include <windows.h>
#include <iostream>
#include <atomic>

#include "CorePilotEngine.h"

std::atomic<bool> shutdownRequested(false);

BOOL WINAPI ConsoleHandler(DWORD signal)
{
    if (signal == CTRL_C_EVENT || signal == CTRL_CLOSE_EVENT)
    {
        std::cout << "\nShutdown signal received." << std::endl;
        shutdownRequested.store(true);
        return TRUE;
    }
    return FALSE;
}

int main()
{
    if (!SetConsoleCtrlHandler(ConsoleHandler, TRUE))
    {
        std::cerr << "Failed to set console handler." << std::endl;
        return 1;
    }

    CorePilotEngine engine;

    if (!engine.initialize())
    {
        std::cout
            << "Initialization failed."
            << std::endl;

        return 1;
    }

    std::cout
        << "CorePilot started. Press Ctrl+C to stop."
        << std::endl;

    while (engine.isRunning() && !shutdownRequested.load())
    {
        engine.tick();

        // Process Windows messages for WinEventHook
        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        Sleep(1000);
    }

    engine.shutdown();

    return 0;
}