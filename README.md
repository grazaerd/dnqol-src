# dnqol
Dragon Nest Quality of Life

## Features
- Camera
  - Camera Zoom
  - Camera Shake
  - Camera Animation
  - FOV
  - Free Camera
  - Disable NPC Camera Talk
  - Camera Acceleration
- Shader
  - Gray Screen on Dead
  - Outline
  - Weapon Trails
  - Color Post Process
- UI
  - Disable Hit Combo
  - Disable Total Damage
  - Disable Pick Item on Chat
  - Disable Guide Star Alert
  - Disable Equipment Locker
- Misc
  - Window Ghosting
  - Set Process Thread to High
  - Process Priority
  - Bandicam Thread
  - Auto Skip Cutscene (Cutscene that needs to hit ESC)
  - FPS Limiter
  - Auto Click EFM Stone
  - Bypass Pak Size
  - Disable Players Wing, Tail and Ring
## Building

### Requirements
- [ninja](https://github.com/ninja-build/ninja)
- [CMake](https://cmake.org/download/)
- [llvm-mingw](https://github.com/mstorsjo/llvm-mingw/releases) (mingw clang)

Make sure `ninja`, `cmake`, `clang`, `clang++` and `lld` are available on your `PATH`.

### Steps
1. On root folder
```
mkdir build && cd build
```
2.
```sh
cmake .. -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
```
3.
```
ninja
```