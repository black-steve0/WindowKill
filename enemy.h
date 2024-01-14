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
	effects = { 0,0,0,0 };
	if (sides < 0) speed *= 2;
}

void Enemy::update() {
	position += ObjectOffset;
	if ((position - player.position).abs() > 25) rotation = bearing(position, player.position);
	Vector2f VectorDirection = Vector2f(cos((rotation + ((sides < 0) ? 0 : 90)) * DEG2RAD), sin((rotation - 90) * DEG2RAD));
	if (sides > 0) {
		VectorDirection.normalize();
		position += VectorDirection * speed * (2 - log10(pow(effects[0], 2) * 5 + 10));
		effects[0] -= ((effects[0] > 0) ? .1 : 0);

	}
	else {
		bool collided = 0;

		position += VectorDirection * speed * (2 - log10(pow(effects[0], 2) * 5 + 10));
		for (Enemy& enemy in enemies) {
			if (CheckCollisionCircles(position, size / 1.5, enemy.position, enemy.size / 1.5) and id != enemy.id) {
				collided = true;
			}
			if (collided) {
				position -= VectorDirection * speed * (2 - log10(pow(effects[0], 2) * 5 + 10));
				enemy.position += 25;
			}
		}
		effects[0] -= ((effects[0] > 0) ? .1 : 0);

	}

	if (health < 5) {
		std::cout << "id: " << id << std::endl;
		for (int j = 0; j < enemies.size(); j++) {
			if (enemies[j].id == id) {
				std::cout << "current: " << enemies[j].id << std::endl;
				enemies.erase(enemies.begin() + j, enemies.begin() + j + 1);
				break;
			}
		}
	}

}

bool Enemy::collided(int p_id, int damage, int p_effects, Vector2f bulletDirection) {

	bool override_hit = false;
	for (int b_id in ids) {
		if (b_id == p_id) override_hit = true;
	}
	if (!override_hit) {
		health -= damage;
		ids.push_back(p_id);
		if (FREEZE == p_effects) {
			effects[0] = 5;
		}
	}
	return override_hit;
}

void Enemy::draw() {
	DrawPolyLinesEx(position, sides, size, rotation + 180, 5, sides == 3 ? YELLOW : RED);
}