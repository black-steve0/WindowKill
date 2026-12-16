#pragma once

#include "headers.h"
#include "classes.h"

enum {
	FREEZE = 1,
	BURN = 2,
};

#define TICK2SEC  1000000000
#define TICK2MSEC  1000000
#define in :

Window window(750, 750);
Player player;

Vector2f ObjectOffset;

int ticks;
int coin = 0;
bool shopOn = 0;
Vector2f expansion;
bool devPauseSpawns = false;
bool devPauseShrink = false;
bool devPauseExpand = false;
bool devGuiCapturesMouse = false;
bool devGuiCapturesKeyboard = false;

std::vector<Bullet> bullets;
std::vector<Enemy> enemies;
std::vector<CoinEntity> coinEntities;
std::vector<HexBoss> hexBosses;
std::vector<BossBullet> bossBullets;
std::vector<SnakeBossBody> snakeBossBodies;

int BossBulletIdCount = 0;
int BulletIdCount = 0;
int EnemyIdCount = 0;
int CoinIdCount = 0;
int HexBossIdCount = 0;
int SnakeBossBodyIdCount = 0;

std::chrono::time_point<std::chrono::steady_clock> bulletGoal;
std::chrono::time_point<std::chrono::steady_clock> bulletCurrent;
std::chrono::time_point<std::chrono::steady_clock> tickGoal;
std::chrono::time_point<std::chrono::steady_clock> tickCurrent;

Font font;