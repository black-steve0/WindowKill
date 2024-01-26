#pragma once

#include "classes.h"
#include "data.h"

static inline float bearing(Vector2f position, Vector2f position2) {
	return atan2(position.x - position2.x, position.y - position2.y) * 57.2957795;
}

void expand() {
	if (expansion.x > 0) {
		int exp = ceil(expansion.x / 8);
		window.size.x += exp;
		expansion.x -= exp;
		window.position.x -= exp;
		ObjectOffset.x += exp;
	}
	else if (expansion.x < 0) {
		int exp = ceil(-expansion.x / 8);
		window.size.x += exp;
		expansion.x += exp;
	}
	if (expansion.y > 0) {
		int exp = ceil(expansion.y / 8);
		window.size.y += exp;
		expansion.y -= exp;
		window.position.y -= exp;
		ObjectOffset.y += exp;
	}
	else if (expansion.y < 0) {
		int exp = ceil(-expansion.y / 8);
		window.size.y += exp;
		expansion.y += exp;
	}
}

void shrink() {
	if (ticks % 5 == 1) {
		if (window.size.x > 150 and window.size.y > 150) {
			window.size -= 2;
			window.position += 1;
			ObjectOffset -= 1;

			if (player.position.x < player.size + 1) player.position.x = player.size + 1;
			if (player.position.y < player.size + 1) player.position.y = player.size + 1;
			if (player.position.x + player.size > window.size.x) player.position.x = window.size.x - player.size - 1;
			if (player.position.y + player.size > window.size.y) player.position.y = window.size.y - player.size - 1;
		}
	}
}

void shoot() {
	bulletCurrent = std::chrono::high_resolution_clock::now();
	if ((bulletGoal - bulletCurrent).count() / (TICK2SEC / 2)) {
		Vector2f VectorDirection = Vector2f(cos((player.rotation - 90) * DEG2RAD), sin((player.rotation - 90) * DEG2RAD));
		bullets.push_back(Bullet(BulletIdCount++, player.position, VectorDirection, 10, 10));
		bulletGoal = std::chrono::high_resolution_clock::now();
	}
}

static inline float min(float x, float y) {
	return x < y ? x : y;
}

static inline float max(float x, float y) {
	return x > y ? x : y;
}