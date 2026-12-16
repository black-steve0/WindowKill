#!/usr/bin/env bash
# Build WindowKill, then launch it. Any arguments are passed to the game:
#   ./build.sh          normal game
#   ./build.sh --dev    dev mode (F1 = open an extra window, F2 = close one, F3 = close all)
set -e
cd "$(dirname "$(readlink -f "$0")")"
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
exec ./build/windowkill "$@"
