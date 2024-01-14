#include "game.h"

void main() {

	InitWindow(window.size.x, window.size.y, "Window Kill");
	window.position = Vector2f((int)GetMonitorWidth(0) / 2 - window.size.x / 2, (int)GetMonitorHeight(0) / 2 - window.size.y / 2);
	SetWindowState(FLAG_WINDOW_UNDECORATED);
	SetTargetFPS(GetMonitorRefreshRate(0));
	for (int i = 0; i < 2; i++) {
		enemies.push_back(Enemy(i, player.position, 3));
	}

	std::cout << enemies.size();

	for (Enemy &enemy in enemies) {
		std::cout << enemy.id;
	}

	while (!WindowShouldClose()) {

		if (!shopOn){
			gameloop();
		}
		else {
		}
		renderloop();

		BeginDrawing();
		EndDrawing();
		ClearBackground(DARKGRAY);
	}
}
