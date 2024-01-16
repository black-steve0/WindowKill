#include "game.h"

void main() {

	InitWindow(window.size.x, window.size.y, "Window Kill");
	window.position = Vector2f((int)GetMonitorWidth(0) / 2 - window.size.x / 2, (int)GetMonitorHeight(0) / 2 - window.size.y / 2);
	SetWindowState(FLAG_WINDOW_UNDECORATED);
	SetTargetFPS(GetMonitorRefreshRate(0));

	font = LoadFontEx("fonts/SimpleStylist-Yz2ML.otf", 72, NULL, NULL);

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
