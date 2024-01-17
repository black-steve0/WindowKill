#pragma once

#include "coins.h"
#include "bullet.h"
#include "player.h"
#include "enemy.h"
#include "HexBoss.h"

void BossBullet::update() {
	position += ObjectOffset;
	bool collided = 0;

	if (position.x - size < 1 or position.y - size < 1 or position.y + size > window.size.y - 1 or position.x + size > window.size.x - 1) {
		collided = true;
	}

	if (CheckCollisionCircles(position, size, player.position, player.size)) {
		collided = true;
	}

	position += DirVec * 10;

	

	if (collided) {
		for (int i = 0; i < bossBullets.size(); i++) {
			if (bossBullets[i].id == id) {
				bossBullets.erase(bossBullets.begin() + i, bossBullets.begin() + i + 1);
				break;
			}
		}
	}

}
void BossBullet::draw() {
	DrawCircleLines(position.x, position.y, size, RED);
}