#pragma once

#include "classes.h"
#include "data.h"
#include "stvlib.h"
#include <vector>
#include <random>
#include <algorithm>

static inline float bearing(Vector2f position, Vector2f position2) {
	return atan2(position.x - position2.x, position.y - position2.y) * 57.2957795;
}

int maxPool = 1;

float phaseTime = 30.f;
float phaseTimeLeaniance = 0.95f;

float spawnRate = 15.f;              // Spawns per minute
float spawnAcceleration = 1.20f;    // Rate multiplier per phase

float phaseTimer = 0.f;
float spawnTimer = 0.f;
float nextSpawn = 0.f;

std::vector<int> enemyPool = {1};

std::mt19937 rng(std::random_device{}());

// Add a new enemy type or increase an existing type's weight
void increasePool() {
    if (enemyPool.size() == 1) {
        enemyPool.back() = 2;
        enemyPool.push_back(1);
    } else
    if (enemyPool.back() == 1 && enemyPool[enemyPool.size() - 2] == 2) {
        if (enemyPool.size() < 6) {
            enemyPool.push_back(1);
        } else {
            enemyPool.back() = 2;
        }
    } else
    if (enemyPool.back() == 1 && enemyPool[enemyPool.size() - 2] == 1) {
        enemyPool[enemyPool.size() - 2] = 2;
    }
    for (int weight : enemyPool) {
        std::cout << weight << " ";
    }
    std::cout << '\n';
}

// Select enemy using weighted probability
int chooseEnemy() {
    std::discrete_distribution<int> distribution(
        enemyPool.begin(), enemyPool.end()
    );

    return distribution(rng) + 3;
}

void spawn() {

    // Phase progression (60 ticks per second)
    phaseTimer++;

    if (phaseTimer >= phaseTime * 60.f) {
        phaseTimer = 0;

        increasePool();

        phaseTime *= phaseTimeLeaniance;
        spawnRate *= spawnAcceleration;
    }

    // Spawn timing
    spawnTimer++;

    if (spawnTimer >= nextSpawn) {
        spawnTimer = 0;

        float averageInterval = 3600.f / spawnRate;

        std::uniform_real_distribution<float> variation(
            averageInterval * 0.8f,
            averageInterval * 1.2f
        );

        nextSpawn = variation(rng);

        int sides = chooseEnemy();

        enemies.push_back(
            Enemy(
                EnemyIdCount++,
                player.position + Vector2f(
                    window.size.x * (rand() % 2 * -2 + 1) + rand() % 100,
                    window.size.y * (rand() % 2 * -2 + 1) + rand() % 100
                ),
                sides
            )
        );
    }
}


static inline float min(float x, float y) {
	return x < y ? x : y;
}

static inline float max(float x, float y) {
	return x > y ? x : y;
}
