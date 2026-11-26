# 1337 NETRUNNERS
Cyberpunk netrunner RPG prototype written in C11 with raylib.

## Targets
- Linux and Windows desktop builds with CMake + raylib.
- Browser build with Emscripten/WebAssembly.
- GitHub Actions builds the WebAssembly game and deploys it to GitHub Pages.

## Controls
- Up/Down or W/S: navigate.
- Enter: select/open.
- Left/Right: change loadout or OS profile.
- Escape/Tab: back.

## Local desktop build
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/netrunners
```

## Web build
Install Emscripten and raylib's Web platform build, then configure with `emcmake cmake -S . -B build-web` and build.

## Current scope
The menus, four character backgrounds, background-specific starting PC/cyberspace/implant choices, fictional Linux/Windows desktop profiles, and app launcher are implemented as a playable UI skeleton. Apps and camera feeds are placeholders. Multiplayer menu is a placeholder: real matchmaking requires a signaling service and WebRTC data channels; P2P is not yet implemented.
