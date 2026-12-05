# GorillaVR Online v0.4 — Unified Core Prototype

A single integrated C++17 source file containing the first connected prototype of the GorillaVR creation experience.

## What's implemented in this build
- Gorilla-only avatar configuration (long arms, knuckle hands, no visible legs)
- Starter world with spawnable cubes, spheres, trees, and platforms
- Basic scene editor: select, move, rotate, resize, and paint objects
- Visual-logic block list
- Small text-command interface (`say`, `spawn`, `clear`)
- Edit/play test state
- Local hub/private-room preview and locally saved friend names
- Save/load `.gvr` project files

## Important limitations
This is a **desktop-buildable engine-core prototype**, not yet a 3D VR application or Quest APK. It currently runs in a terminal so the project logic can be compiled and tested first. It does not yet render 3D graphics, read Quest controller/headset tracking, provide real online multiplayer/voice chat, or export playable games. The room system is a local preview only. Those need a renderer, OpenXR/Android integration, and a real network service.

## Build
Requires CMake 3.16+ and a C++17 compiler.

```bash
cmake -S . -B build
cmake --build build --config Release
```

Run the resulting `GorillaVROnline` executable (on Windows: `build\Release\GorillaVROnline.exe` for a Visual Studio generator, or `build\GorillaVROnline.exe` for many MinGW/Ninja setups).

## Quick test
```text
help
avatar
spawn Cube 0 1 2
list
select 3
move 1 0 0
block on_start spawn_tree
blocks
code say Hello from my game!
play
stop
save MyWorld.gvr
quit
```

## Files
- `src/main.cpp` — all integrated prototype systems in one source file
- `CMakeLists.txt` — build configuration
- `docs/ROADMAP.md` — next development milestones
