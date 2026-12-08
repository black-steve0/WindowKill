#!/usr/bin/env bash
# Build WindowKill, then launch it.
set -e
cd "$(dirname "$(readlink -f "$0")")"
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
exec ./build/windowkill