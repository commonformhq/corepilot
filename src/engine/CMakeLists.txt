add_library(corepilot_engine STATIC
    ProcessTracker.cpp
    CpuTopology.cpp
    AffinityManager.cpp
    ForegroundWatcher.cpp
    RuleManager.cpp
    PriorityManager.cpp
    ProcessCache.cpp
    RuleExecutor.cpp
    ProcessState.cpp
    ProcessIdentity.cpp
    CorePilotEngine.cpp
    AppPaths.cpp)

target_include_directories(corepilot_engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})