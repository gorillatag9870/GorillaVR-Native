GORILLAVR ONLINE - ONE FILE BUILD

WHAT'S INCLUDED
- main.cpp: all connected prototype systems in one source file
- CMakeLists.txt: build instructions
- README.txt: this guide

IMPORTANT HONEST LIMITATION
This ZIP is a connected C++17 gameplay prototype. It is not yet a finished
3D VR game, Quest APK, real internet multiplayer service, or Meta payment
integration. It currently runs as a terminal prototype so the game rules
and systems can be tested together. The gorilla movement and wrist computer
are simulations, not tracked Quest controllers or rendered 3D objects.

BUILD IN GITHUB CODESPACES (iPad Safari)
1. Upload the contents of this ZIP into the root of your GorillaVR-Native repo.
2. Open the Codespaces terminal.
3. Run:
   cmake -S . -B build
   cmake --build build
   ./build/GorillaVR

FIRST TEST
help
screen
type spawn BlueCube 0 2 0
type say Hello from my wrist computer
run
list
lessons
lesson-done 1
seeds
cosmetic-create MyHat Hat Gold
cosmetics
tool-create GrappleHook PullPlayer
tools
private FriendsRoom
room
quit

WRIST SCRIPT LANGUAGE
The wrist editor's RUN key currently runs a small SAFE prototype language:
  spawn NAME X Y Z
  color OBJECT_ID COLOR
  move OBJECT_ID X Y Z
  say TEXT
  playercolor COLOR
  help

It does not execute arbitrary native C++ code yet. That is deliberate: running
untrusted native C++ inside a multiplayer game would be unsafe. The next
development step is to implement a real C++-compatible sandbox/compiler or a
restricted scripting API, then connect it to a real 3D engine.

GAME DESIGN RULES
- C++ lessons are free.
- World building is free.
- Creating tools and game mechanics is free.
- Banana Seeds are easy-to-earn free currency.
- Custom cosmetic creation costs 50 Banana Seeds.
- Optional game passes never unlock world building, lessons, or tool creation.
- Copy and paste controls are absent from the wrist UI.
- The shop is a preview only; no real purchase is processed.

QUEST ROADMAP
A real Meta Quest 2 build still needs a 3D engine/rendering layer, OpenXR
controller tracking, gorilla avatar rig and hand locomotion, VR wrist UI,
networked rooms/voice, server-authoritative currency and entitlements,
Meta Platform SDK purchase integration, and Quest APK packaging/testing.
