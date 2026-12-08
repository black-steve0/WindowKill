#pragma once

#include "classes.h"
#include "functions.h"
#include "data.h"

CoinEntity::CoinEntity(int p_id, Vector2f p_position, int p_value) {
	position = p_position;
	value = p_value;
	id = p_id;
}

void CoinEntity::update() {
	increment++;
	position += ObjectOffset + Vector2f(log10(increment) / increment, (cos(increment * DEG2RAD) * RAD2DEG) / (increment * 3));
	if (CheckCollisionCircles(position, radius, player.position, player.size)) {
		coin += value;
		for (int i = 0; i < coinEntities.size(); i++) {
			if (coinEntities[i].id == id) {
				coinEntities.erase(coinEntities.begin() + i, coinEntities.begin() + i + 1);
			}
		}
	}
	else if (CheckCollisionCircles(position, player.size * 10, player.position, player.size)) {
		float rotation = 0;
		rotation = bearing(position, player.position);
		Vector2f VectorDirection = Vector2f(cos((rotation + 90) * DEG2RAD), sin((rotation - 90) * DEG2RAD));
		position += VectorDirection * 1 / ((player.position - position).magnitude() / 200);
	}
	else if (!CheckCollisionCircles(position, 1100, player.position, player.size)) {
		for (int i = 0; i < coinEntities.size(); i++) {
			if (coinEntities[i].id == id) {
				coinEntities.erase(coinEntities.begin() + i, coinEntities.begin() + i + 1);
			}
		}
	}
}

void CoinEntity::draw() {
	DrawCircle(position.x, position.y, radius, PURPLE);
}