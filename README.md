# CorePilot

A lightweight process scheduler and CPU topology manager for modern Windows systems.

Built by Commonform.

---

⚠️ **CorePilot is currently in early development.**

The scheduling engine is functional and actively being developed, but the WinUI 3 interface, state restoration system, and several planned features are still under construction.

Expect bugs, rough edges, and rapid changes as development continues.

---

## Why?

CorePilot exists because I was increasingly frustrated with the current state of process optimization tools on Windows.

Many existing solutions have evolved into large suites with dozens of features, background services, startup prompts, and increasingly complex interactions with the Windows scheduler.

At the same time, modern Windows systems have changed dramatically.

Windows 11, Intel Thread Director, CPU Sets, EcoQoS, hybrid CPU architectures, Game Mode, and scheduler improvements all exist for a reason. Modern operating systems already have a significant amount of scheduling intelligence built in.

CorePilot is an attempt to explore a different approach.

Instead of trying to replace the Windows scheduler, the goal is to provide lightweight policy-based guidance:

* Put known background applications where they belong.
* Give important applications a small boost when appropriate.
* Stay out of the way whenever possible.
* Avoid constantly reapplying settings.
* Work with the scheduler rather than fighting it.

CorePilot is intentionally small in scope.

---

## Why Not Process Lasso?

First, this project would not exist without the work that came before it.

Process Lasso has been around for many years and introduced a lot of users to concepts such as CPU affinity, process priorities, and scheduler tuning. It remains a mature and capable piece of software.

CorePilot exists because my goals are different.

Over time, I found myself wanting something smaller, simpler, and more focused on modern Windows systems. In particular, I became interested in how Windows 11, CPU Sets, Intel Thread Director, and hybrid CPU architectures interact with user-defined scheduling policies.

Rather than trying to override every scheduler decision, CorePilot is being designed to work alongside the Windows scheduler whenever possible.

Some of the ideas driving the project include:

* Favoring CPU Sets over traditional affinity masks where appropriate.
* Applying rules only when necessary instead of continuously.
* Keeping the codebase small enough for a single developer to understand.
* Building around hybrid CPU architectures from the beginning.
* Avoiding feature creep whenever possible.

If Process Lasso already solves your problem, that's perfectly fine.

CorePilot is not trying to be a clone. It is an experiment in exploring a different design philosophy.

---

## Project Goals

### Lightweight

CorePilot should consume very little CPU time and memory.

If the scheduler utility itself becomes a noticeable resource consumer, something has gone wrong.

### Hybrid CPU Aware

Modern processors are no longer homogeneous.

CorePilot should understand:

* Performance cores
* Efficiency cores
* CPU Sets
* Processor groups
* Intel Thread Director
* Windows hybrid scheduling behavior

### Rule Based

Simple rules should be able to express most desired behavior.

Example:

```json
{
  "exe": "chrome.exe",
  "cpu": "ecores",
  "priority": "below_normal"
}
```

### Scheduler Friendly

CorePilot should cooperate with Windows rather than constantly fighting it.

### Transparent

Users should be able to understand exactly what CorePilot is doing and why.

### No Subscription Nags

No startup reminders.

No countdown timers.

No artificial limitations.

No "upgrade now" dialogs.

---

## Current Features

### Implemented

* Process enumeration
* Foreground application detection
* JSON-based rule loading
* Rule matching engine
* CPU topology detection
* CPU Set assignment
* Process priority assignment
* Rule deduplication
* Process caching
* Hybrid CPU awareness foundation

### In Progress

* Process state preservation
* Process state restoration
* PID reuse handling
* Direct process lookup
* Rule rollback support

### Planned

* WinUI 3 interface
* Profile management
* Event viewer
* Foreground boost policies
* EcoQoS integration
* Automatic profile switching

---

## Roadmap

### Phase 1 — Foundation

* [x] Project architecture
* [x] Build system setup
* [x] Process enumeration
* [x] Rule system
* [x] Configuration loading

### Phase 2 — Scheduling Engine

* [x] CPU topology detection
* [x] CPU Set management
* [x] Priority management
* [x] Foreground process monitoring
* [x] Rule execution

### Phase 3 — State Management

* [ ] Process state capture
* [ ] Process state restoration
* [ ] PID reuse handling
* [ ] Rule rollback support
* [ ] Session persistence

### Phase 4 — Performance Improvements

* [ ] Direct PID lookup
* [ ] Reduced process enumeration
* [ ] Smarter process caching
* [ ] Event optimization
* [ ] Memory usage reduction

### Phase 5 — WinUI 3 Interface

* [ ] Dashboard
* [ ] Rule editor
* [ ] Event log viewer
* [ ] CPU topology visualization
* [ ] Profile management
* [ ] Settings interface

### Phase 6 — Hybrid CPU Features

* [ ] Foreground boost policies
* [ ] Background application profiles
* [ ] EcoQoS integration
* [ ] Gaming profiles
* [ ] Workstation profiles
* [ ] Laptop power profiles

### Phase 7 — Advanced Scheduling

* [ ] Automatic profile switching
* [ ] Process groups
* [ ] Resource balancing
* [ ] Scheduler diagnostics
* [ ] Rule analytics

### Phase 8 — Production Release

* [ ] Installer
* [ ] Auto-start support
* [ ] Logging system
* [ ] Configuration migration
* [ ] Documentation
* [ ] Public release

---

## Non-Goals

CorePilot is intentionally **not** trying to become:

* A system cleaner
* A registry optimizer
* A driver updater
* An antivirus
* A benchmarking suite
* A gaming launcher
* An RGB controller
* A system tweaking megasuite
* An "AI optimizer"

There are already plenty of tools trying to do those things.

The goal is to remain focused on process scheduling and CPU topology management.

---

## Technology

CorePilot is currently built using:

* C++
* Win32 APIs
* WinUI 3
* CMake
* Visual Studio

The long-term goal is to keep external dependencies to a minimum and rely primarily on Windows-native APIs wherever practical.

---

## Open Source

CorePilot is open source software released under the Mozilla Public License 2.0 (MPL-2.0).

The MPL was chosen because it encourages collaboration while still allowing CorePilot to be incorporated into larger projects without requiring those projects to become fully open source.

Contributions, bug reports, testing, and feedback are welcome.

---

## Development Philosophy

I believe software ages better when it remains understandable.

The goal is not to build the biggest scheduler utility on Windows.

The goal is to build one that remains useful five years from now without requiring a manual to understand what it is doing.

If CorePilot becomes successful, I would rather add a small number of well-understood features than endlessly expand its scope.

Every feature should justify its existence.

---

## License

This project is licensed under the Mozilla Public License Version 2.0.

A copy of the license can be found in the LICENSE file included with this repository.

SPDX Identifier:

```text
MPL-2.0
```

---

## Contributing

CorePilot is currently developed by a single developer as part of the Commonform project ecosystem.

Issues, bug reports, suggestions, testing feedback, and pull requests are appreciated.

If you encounter unexpected behavior, especially on modern hybrid CPU systems, please open an issue and include as much information as possible about your hardware and Windows version.

