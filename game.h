#pragma once

#include "coins.h"
#include "bullet.h"
#include "player.h"
#include "enemy.h"
#include "HexBoss.h"
#include "bossbullet.h"
#include "SnakeBoss.h"

void gameloop() {
	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) shoot();

	tickCurrent = std::chrono::high_resolution_clock::now();
	if ((tickCurrent - tickGoal).count() > TICK2SEC / 60) {
		ticks++;
		if (ticks % 3 == 1) player.hit = 0;
		if (ticks % 100 == 1)  enemies.push_back(
			Enemy(EnemyIdCount++,
				player.position + Vector2f(window.size.x * (rand() % 2 * -2 + 1) + rand() % 100, window.size.y * (rand() % 2 * -2 + 1) + rand() % 100),
				rand() % 4 + 3));
		ObjectOffset = Vector2f(0, 0);
		expand();
		shrink();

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
		for (CoinEntity& coinEntity : coinEntities) {
			coinEntity.update();
		}
		for (HexBoss& hexBoss : hexBosses) {
			hexBoss.update();
		}
		for (BossBullet& bossBullet : bossBullets) {
			bossBullet.update();
		}
		for (SnakeBossBody& snakeBossBody : snakeBossBodies) {
			snakeBossBody.update();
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
	for (CoinEntity coinEntity : coinEntities) {
		coinEntity.draw();
	}
	for (HexBoss hexBoss : hexBosses) {
		hexBoss.draw();
	}
	for (BossBullet bossBullet : bossBullets) {
		bossBullet.draw();
	}
	for (SnakeBossBody snakeBossBody : snakeBossBodies) {
		snakeBossBody.draw();
	}

	player.draw();
	DrawCircle(27.5, 27.5, 5, PURPLE);
	DrawTextEx(font, std::to_string(coin).c_str(), Vector2f(50, 0), 72, 0, PURPLE);
}