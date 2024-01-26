#pragma once

#include "headers.h"
#include "classes.h"
#include "functions.h"
#include "data.h"

Enemy::Enemy(int p_id, Vector2f p_position, int p_sides) {
	id = p_id;
	position = p_position;
	sides = p_sides;
	health = 5;
	if (sides > 0) {
		health = ((sides == 3) ? 2 : (health * (sides - 3)));
		speed = 7 - sides;
	}

	effects = { 0,0,0,0 };
}

void Enemy::update() {
	position += ObjectOffset;
	if ((position - player.position).abs() > 25) rotation = bearing(position, player.position);
	Vector2f VectorDirection = Vector2f(cos((rotation + ((sides < 0) ? 0 : 90)) * DEG2RAD), sin((rotation - 90) * DEG2RAD));
	if (sides > 0) {
		VectorDirection.normalize();
		position += VectorDirection * speed * (2 - log10(pow(effects[0], 2) * 5 + 10));
		effects[0] -= ((effects[0] > 0) ? .1f : 0);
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
		effects[0] -= ((effects[0] > 0) ? .1f : 0);
	}
}

bool Enemy::collided(int p_id, int damage, int p_effects, Vector2f bulletDirection) {
	bool hit = true;
	for (int b_id in ids) {
		if (b_id == p_id) hit = false;
	}
	if (hit) {
		health -= damage;
		ids.push_back(p_id);
		if (effects.size()) {
			if (p_effects == FREEZE) {
				effects[0] = 5;
			}
			if (p_effects == BURN) {
				effects[1] = 5;
			}
		}
	}

	if (health < 1) {
		for (int i = 0; i < sides - 1; i++) coinEntities.emplace_back(CoinEntity(CoinIdCount++, position, 1));
		for (int j = 0; j < enemies.size(); j++) {
			if (enemies[j].id == id) {
				enemies.erase(enemies.begin() + j, enemies.begin() + j + 1);
				return hit;
			}
		}
	}

	return hit;
}

void Enemy::draw() {
	DrawPolyLinesEx(position, sides, size, rotation + 180, 5, (sides < 0) ? RED : (std::vector<Color>{ YELLOW, RED, SKYBLUE, PURPLE, GREEN } [sides - 3] ));
}