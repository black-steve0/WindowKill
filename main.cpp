#include "game.h"

void main() {

	InitWindow(ORIGIN_WINDOW_SIZE.x, ORIGIN_WINDOW_SIZE.y, "Window Kill");
	window.position = Vector2f((int)GetMonitorWidth(0) / 2 - window.size.x / 2, (int)GetMonitorHeight(0) / 2 - window.size.y / 2);
	SetWindowState(FLAG_WINDOW_UNDECORATED);
	SetTargetFPS(GetMonitorRefreshRate(0));
	enemies.push_back(Enemy(EnemyIdCount++, player.position, -1));
	enemies.push_back(Enemy(EnemyIdCount++, player.position, -1));
	enemies.push_back(Enemy(EnemyIdCount++, player.position, -1));
	enemies.push_back(Enemy(EnemyIdCount++, player.position, -1));
	enemies.push_back(Enemy(EnemyIdCount++, player.position, -1));
	enemies.push_back(Enemy(EnemyIdCount++, player.position, -1));

	while (!WindowShouldClose()) {

		gameloop();
		renderloop();

		BeginDrawing();
		EndDrawing();
		ClearBackground(DARKGRAY);
	}
}
