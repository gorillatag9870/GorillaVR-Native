# GorillaVR Online — one-source-file edition

All current prototype code is in `main.cpp`. `CMakeLists.txt` is the tiny build
instruction file CMake needs; it is not another source-code module.

Build on a desktop with:
    cmake -S . -B build
    cmake --build build

Run:
    ./build/GorillaVR

This is a C++ command-line prototype, not yet a Quest APK or rendered VR app.
Online multiplayer, headset tracking, and 3D rendering still need implementation.
