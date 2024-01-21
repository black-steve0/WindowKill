#pragma once

#include "coins.h"
#include "bullet.h"
#include "player.h"
#include "enemy.h"
#include "HexBoss.h"
#include "bossbullet.h"

void SnakeBossBody::update() {
	position += ObjectOffset;
	Vector2f VerDir;
	if (leader) {
		float rotation2 = bearing(position, player.position) * -1;
		VerDir = Vector2f(cos((rotation2 + 90 + 80) * DEG2RAD), sin((rotation2 + 90 + 80) * DEG2RAD));
		VerDir.normalize();
		position += VerDir * -5;
	}
	else {
		Vector2f target;
		for (SnakeBossBody snakeBody in snakeBossBodies) {
			if (targetId == snakeBody.id) {
				target = snakeBody.position;
				break;
			}
		}
		direction = target;
		float rotation2 = bearing(position, target) * -1;
		VerDir = Vector2f(cos((rotation2 + 90) * DEG2RAD), sin((rotation2 + 90) * DEG2RAD));
		position += VerDir * -5;
		
	}

	if (ticks % 50 == 0) {
		float rotation2 = bearing(position, player.position) * -1;
		Vector2f look = Vector2f(cos((rotation2 + 90) * DEG2RAD), sin((rotation2 + 90) * DEG2RAD));
		bossBullets.push_back(BossBullet(BossBulletIdCount++, position, look*-1));
	}

}

void SnakeBossBody::draw() {
	DrawCircleLines(position.x, position.y, size, RED);
	float rotation2 = bearing(position, player.position)*-1;
	Vector2f look = Vector2f(cos((rotation2 + 90) * DEG2RAD), sin((rotation2 + 90) * DEG2RAD));
	DrawCircleLines(position.x + look.x*-1 * (size - 20), position.y + look.y * -1 * (size - 20), 15, RED);
}
