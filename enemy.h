#pragma once

#include "headers.h"
#include "classes.h"
#include "functions.h"
#include "data.h"

Enemy::Enemy(int p_id, Vector2f p_position, int p_sides) {
	id = p_id;
	position = p_position;
	sides = p_sides;
	health = ((sides < 4) ? 5 : 7);
	if (sides < 0) speed *= 2;
}

void Enemy::update() {
	position += ObjectOffset;
	if ((position - player.position).abs() > 25) rotation = bearing(position, player.position);
	Vector2f VectorDirection = Vector2f(cos((rotation + ((sides < 0) ? 0 : 90)) * DEG2RAD), sin((rotation - 90) * DEG2RAD));
	if (sides > 0) {
		position += VectorDirection * speed;
	}
	else {
		bool collided = 0;

		position += VectorDirection * speed;
		for (Enemy& enemy in enemies) {
			if (CheckCollisionCircles(position, size / 1.5, enemy.position, enemy.size / 1.5) and id != enemy.id) {
				collided = true;
			}
			if (collided) {
				position -= VectorDirection * speed;
				enemy.position += 25;
			}
		}

	}
}

bool Enemy::collided(int p_id, int damage, int effects, Vector2f bullet_position) {

	bool override_hit = false;
	for (int b_id in ids) {
		if (b_id == p_id) override_hit = true;
	}
	if (!override_hit) health -= damage;
	ids.push_back(p_id);

	std::cout << health << " " << override_hit << std::endl;


	if (health < 1) {
		for (int i = 0; i < enemies.size(); i++) {
			if (enemies[i].id == id) {
				enemies.erase(enemies.begin() + i, enemies.begin() + i + 1);
				return override_hit;
			}
		}
	}
	return override_hit;
}

void Enemy::draw() {
	DrawPolyLinesEx(position, sides, size, rotation + 180, 5, sides == 3 ? YELLOW : RED);
}