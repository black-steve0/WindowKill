#pragma once

#include "coins.h"
#include "bullet.h"
#include "player.h"
#include "enemy.h"
#include "HexBoss.h"
#include "bossbullet.h"
#include "SnakeBoss.h"
#include "niri.h"
#include "window.h"

void gameloop() {
	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && !devGuiCapturesMouse) player.shoot();

	tickCurrent = std::chrono::steady_clock::now();
	if ((tickCurrent - tickGoal).count() > TICK2SEC / 60) {
		ticks++;
		if (ticks % 3 == 1) player.hit = 0;
		if (!devPauseSpawns) spawn();
		ObjectOffset = Vector2f(0, 0);
		window.expand();
		window.shrink();

		if (!devGuiCapturesKeyboard) {
			if (IsKeyDown(KEY_W)) player.move(Vector2f(0, -1));
			if (IsKeyDown(KEY_A)) player.move(Vector2f(-1, 0));
			if (IsKeyDown(KEY_S)) player.move(Vector2f(0, 1));
			if (IsKeyDown(KEY_D)) player.move(Vector2f(1, 0));
		}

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
		tickGoal = std::chrono::steady_clock::now();
	}
}

// Everything that lives in the world (not the HUD). Positions are local to the
// main window; extra windows (devtools.h) draw this with a shifted camera.
void drawWorld() {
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
}

void renderloop() {
	DrawRectangle(1, 1, window.size.x - 2, window.size.y - 2, BLACK);

	if (!niri::setPosition((int)window.position.x, (int)window.position.y))
		SetWindowPosition(window.position.x, window.position.y);

	drawWorld();
	snakeboss::syncViewports();
	hexboss::syncViewports();
	DrawCircle(27.5, 27.5, 5, PURPLE);
	DrawTextEx(font, std::to_string(coin).c_str(), Vector2f(50, 0), 72, 0, PURPLE);
}
