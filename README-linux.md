# Window Kill - Linux port

## Dependencies (Debian/Ubuntu)
    sudo apt install build-essential cmake git libgl1-mesa-dev libx11-dev \
         libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libxkbcommon-dev
(Fedora: `sudo dnf install gcc-c++ cmake mesa-libGL-devel libX11-devel libXrandr-devel libXinerama-devel libXcursor-devel libXi-devel libxkbcommon-devel`)

CMake >= 3.22 is required (raylib 6.2's own build needs it).

## Build & run
    ./build.sh            # build + run
    ./build.sh --dev      # build + run in dev mode (see below)

Controls: WASD to move, hold left mouse to shoot.

Note: the game moves/resizes its own window every frame, so it needs X11 (or XWayland).
On niri it moves its windows through niri's IPC (`src/niri.h`; set `WINDOWKILL_DEBUG=1` to see what it does).

## raylib (vendored)
raylib **6.2** lives in `third_party/raylib/` and is always built from there - nothing is downloaded and
the system raylib is never used. So `raylib.h` is a real file in the project:

    third_party/raylib/src/raylib.h

Why 6.2: `DrawCircleLinesEx` (used for the player) only exists since raylib 6.2; raylib 5.0 does not have it.
`src/headers.h` has a `#error` if the compiler ever finds an older `raylib.h`.

Editor / error checker setup (so nothing is underlined in red):
- **clangd** (VS Code clangd, Neovim, Zed, CLion Nova): `compile_flags.txt` works immediately. After the first
  build, clangd automatically prefers `build/compile_commands.json`.
- **VS Code C/C++ (ms-vscode.cpptools)**: `.vscode/c_cpp_properties.json` is included.
- **CLion**: open the folder, it reads `CMakeLists.txt`.

If the editor still shows errors, restart its language server once.

## Dev mode: multiple windows
raylib only supports one window, so `src/multiwindow.h` opens extra OS windows through the GLFW that is
built into raylib. Run with `./build.sh --dev` (or `WINDOWKILL_DEV=1`):

| key | action                      |
|-----|-----------------------------|
| F1  | open an extra window        |
| F2  | close the newest one        |
| F3  | close all extra windows     |

Dev mode also shows an ImGui panel in its own separate OS window for pausing spawns/window shrinking/expansion,
spawning enemies, coins and bosses, and changing player values. It is only shown when the game is started in
dev mode. F4 shows/hides it.

(Works while the game window **or** an extra window has focus.) By default an extra window is a viewport
onto the game world: it shows whatever is under it on the screen.

From code:

```cpp
auto* w = extra::create("Minimap", 400, 300, /*screen x*/ 100, /*screen y*/ 100);
w->onDraw = [](extra::ExtraWindow& win) {
    // ordinary raylib calls, coordinates local to THIS window (0,0 = its top-left)
    DrawCircleLinesEx(Vector2{200, 150}, 50, 5, WHITE);
};
w->setPosition(Vector2f(500, 200));   // move it any time
w->setSize(Vector2f(300, 300));       // resize it any time
w->close();                           // or extra::destroy(w)
```

Main loop (already wired up in `main.cpp`): `extra::renderAll()` before `BeginDrawing()`,
`extra::presentAll()` after `EndDrawing()`, `extra::destroyAll()` before `CloseWindow()`.
Also available: `w->mouse()`, `w->focused()`, `w->background`, `extra::keyPressed(KEY_X)`,
`extra::create(..., decorated = true)` for a window with a title bar.
Don't call `create()`/`destroy()` from inside an `onDraw` callback (use `w->close()`).
Under niri each extra window gets its own unique title (`Window Kill [pid] #n`) so it can be found and moved.
