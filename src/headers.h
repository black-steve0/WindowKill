#pragma once

#include <iostream>
#include "raylib.h"

// DrawCircleLinesEx (used by player.h) only exists since raylib 6.2. If you see this
// error your editor/compiler found some other raylib.h than third_party/raylib/src/raylib.h.
#if RAYLIB_VERSION_MAJOR < 6 || (RAYLIB_VERSION_MAJOR == 6 && RAYLIB_VERSION_MINOR < 2)
#error "WindowKill needs raylib >= 6.2 (for DrawCircleLinesEx). Use third_party/raylib/src - see README-linux.md."
#endif

#include "stvlib.h"
#include <chrono>
#include <ctime>
#include <string>
#include <vector>
#include <cmath>