#include "game.h"

void main() {
	InitWindow(window.size.x, window.size.y, "Window Kill");
	window.position = Vector2f((int)GetMonitorWidth(0) / 2 - window.size.x / 2, (int)GetMonitorHeight(0) / 2 - window.size.y / 2);
	SetWindowState(FLAG_WINDOW_UNDECORATED);
	SetTargetFPS(GetMonitorRefreshRate(0));

	font = LoadFontEx("fonts/static/SourceCodePro-Medium.ttf", 72, NULL, NULL);

	snakeBossBodies.push_back(SnakeBossBody(SnakeBossBodyIdCount++, SnakeBossBodyIdCount, 1, window.size / 2 + Vector2f(100, 0)));
	for (int i = 0; i < 7; i++) {
		snakeBossBodies.push_back(SnakeBossBody(SnakeBossBodyIdCount++, SnakeBossBodyIdCount - 1, 0, window.size / 2 + Vector2f(i * 110 + 100, 0)));
	}

	while (!WindowShouldClose()) {
		if (!shopOn) {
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