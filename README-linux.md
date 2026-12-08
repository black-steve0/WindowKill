# Window Kill - Linux port

## Dependencies (Debian/Ubuntu)
    sudo apt install build-essential cmake git libgl1-mesa-dev libx11-dev \
         libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libxkbcommon-dev
(Fedora: `sudo dnf install gcc-c++ cmake mesa-libGL-devel libX11-devel libXrandr-devel libXinerama-devel libXcursor-devel libXi-devel libxkbcommon-devel`)

## Build & run
  ./build.sh
  ./run

raylib 5.0 is downloaded and built automatically (or a system raylib >= 5.0 is used if found).
Controls: WASD to move, hold left mouse to shoot.

Note: the game moves/resizes its own window every frame, so it needs X11 (or XWayland).
