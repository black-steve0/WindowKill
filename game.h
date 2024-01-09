#pragma once

#include "bullet.h"
#include "player.h"
#include "enemy.h"

void gameloop() {
	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) shoot();
	//if (IsKeyDown(KEY_SPACE)) enemies.push_back(Enemy(EnemyIdCount++, player.position, 3));

	tickCurrent = std::chrono::high_resolution_clock::now();
	if ((tickCurrent - tickGoal).count() > TICK2SEC / 60) {
		ticks++;
		if (ticks % 3 == 1) player.hit = 0;

		ObjectOffset = Vector2f(0, 0);
		expand();
		//shrink();

		if (IsKeyDown(KEY_W)) player.move(Vector2f(0, -1));
		if (IsKeyDown(KEY_A)) player.move(Vector2f(-1, 0));
		if (IsKeyDown(KEY_S)) player.move(Vector2f(0, 1));
		if (IsKeyDown(KEY_D)) player.move(Vector2f(1, 0));

		player.update();
		for (Bullet& bullet : bullets) {
			bullet.update();
		}
		for (Enemy& enemy : enemies) {
			enemy.update();
		}

		SetWindowSize(window.size.x, window.size.y);
		tickGoal = std::chrono::high_resolution_clock::now();
	}
}

void renderloop() {
	DrawRectangle(1, 1, window.size.x - 2, window.size.y - 2, BLACK);

	SetWindowPosition(window.position.x, window.position.y);
	for (Bullet bullet : bullets) {
		bullet.draw();
	}
	for (Enemy enemy : enemies) {
		enemy.draw();
	}
	player.draw();
}