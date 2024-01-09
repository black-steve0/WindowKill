#pragma once

#include "headers.h"
#include "classes.h"

#define ORIGIN_WINDOW_SIZE Vector2f(400,400)
#define TICK2SEC  1000000000
#define TICK2MSEC  1000000
#define in :

Window window(400, 400);
Player player;

Vector2f ObjectOffset;

int ticks;
int BulletIdCount = 0;
int EnemyIdCount = 0;
int punch = 20;
Vector2f expansion;
std::vector<Bullet> bullets;
std::vector<Enemy> enemies;
std::chrono::time_point<std::chrono::steady_clock> bulletGoal;
std::chrono::time_point<std::chrono::steady_clock> bulletCurrent;
std::chrono::time_point<std::chrono::steady_clock> tickGoal;
std::chrono::time_point<std::chrono::steady_clock> tickCurrent;