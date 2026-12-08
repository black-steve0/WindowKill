#pragma once

#include "classes.h"
#include "functions.h"
#include "data.h"

inline Bullet::Bullet(int p_id, Vector2f p_position, Vector2f p_DirVec, float p_damage, int p_punch, int p_pierce) {
	id = p_id;
	position = p_position;
	DirVec = p_DirVec;
	DirVec.normalize();
	damage = p_damage;
	punch = p_punch;
	pierce = p_pierce;
}

void Bullet::update() {
	position += ObjectOffset;
	bool collided = 0;

	if (position.x - size < 1 or position.y - size < 1 or position.y + size > window.size.y - 1 or position.x + size > window.size.x - 1) {
		if (position.x - size < 1) { expansion += Vector2f(punch, 0); };
		if (position.x + size > window.size.x - 1) { expansion += Vector2f(-punch, 0); };
		if (position.y - size < 1) { expansion += Vector2f(0, punch); };
		if (position.y + size > window.size.y - 1) { expansion += Vector2f(0, -punch); };

		collided = true;
		pierce = 0;
	}

	position += DirVec * 13;

	for (Enemy& enemy in enemies) {
		if (CheckCollisionCircles(position, size, enemy.position, enemy.size / 2) && pierce) {
			collided = enemy.collided(id, damage, FREEZE, DirVec);
			pierce--;
		}
	}
	for (HexBoss& hexBoss in hexBosses) {
		if (CheckCollisionCircles(position, size, hexBoss.position, hexBoss.size / 1.8) && pierce) {
			collided = hexBoss.collided(damage, id);
			pierce = 0;
		}
	}
	for (SnakeBossBody& snakeBoss in snakeBossBodies) {
		if (CheckCollisionCircles(position, size, snakeBoss.position, snakeBoss.size) && pierce) {
			collided = snakeBoss.collided(damage, id);
			pierce = 0;
		}
	}

	if (collided) {
		if (!pierce) {
			for (int i = 0; i < bullets.size(); i++) {
				if (bullets[i].id == id) {
					bullets.erase(bullets.begin() + i, bullets.begin() + i + 1);
					break;
				}
			}
		}
	}
}

void Bullet::draw(void) {
	DrawCircle(position.x, position.y, size, WHITE);
}