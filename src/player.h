#pragma once

#include "classes.h"
#include "functions.h"
#include "data.h"

Player::Player() {
	position = Vector2f(window.size.x / 2, window.size.y / 2);
}

void Player::update() {
	position += ObjectOffset;
	rotation = bearing(position, Vector2f(GetMouseX(), GetMouseY())) * -1;
	for (Enemy enemy in enemies) {
		if (CheckCollisionCircles(position, size, enemy.position, enemy.size) and !hit) {
			if (position.x - enemy.position.x > 0 and position.y - enemy.position.y > 0) {
				push -= (enemy.position - position) * 2;
			}
			else {
				push += (position - enemy.position) * 2;
			}
			hit = true;
		}
	}
	for (SnakeBossBody snakeBody in snakeBossBodies) {
		if (CheckCollisionCircles(position, size, snakeBody.position, snakeBody.size) and !hit) {
			if (position.x - snakeBody.position.x > 0 and position.y - snakeBody.position.y > 0) {
				push -= (snakeBody.position - position) * 1;
			}
			else {
				push += (position - snakeBody.position) * 1;
			}
			hit = true;
		}
	}

	position += push / 2;
	push /= 2;

	if (position.x < size + 1) position.x = size + 1;
	if (position.y < size + 1) position.y = size + 1;
	if (position.x + size > window.size.x) position.x = window.size.x - size - 1;
	if (position.y + size > window.size.y) position.y = window.size.y - size - 1;
}

void Player::move(Vector2f vector) {
	position += vector * 5;
	if (position.x - size < 1) position.x = size + 1;
	if (position.x + size > window.size.x - 1) position.x = window.size.x - size - 1;
	if (position.y - size < 1) position.y = size + 1;
	if (position.y + size > window.size.y - 1) position.y = window.size.y - size - 1;
}

void Player::draw() {
	DrawCircleLines(position.x, position.y, size, WHITE);
}

void Player::shoot() {
	bulletCurrent = std::chrono::steady_clock::now();
	if ((bulletGoal - bulletCurrent).count() / (TICK2SEC / 2)) {
		Vector2f VectorDirection = Vector2f(cos((player.rotation - 90) * DEG2RAD), sin((player.rotation - 90) * DEG2RAD));
		bullets.push_back(Bullet(BulletIdCount++, player.position, VectorDirection, damage, punch, pierce));
		bulletGoal = std::chrono::steady_clock::now();
	}
}