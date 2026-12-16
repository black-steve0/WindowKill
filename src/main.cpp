#include "game.h"
#include "devtools.h"

int main(int argc, char** argv) {
	InitWindow(window.size.x, window.size.y, "Window Kill");
	window.position = Vector2f((int)GetMonitorWidth(0) / 2 - window.size.x / 2, (int)GetMonitorHeight(0) / 2 - window.size.y / 2);
	SetWindowState(FLAG_WINDOW_UNDECORATED);
	int refresh = GetMonitorRefreshRate(0);
	SetTargetFPS(refresh > 0 ? refresh : 60);

	font = LoadFontEx(TextFormat("%sfonts/static/SourceCodePro-Medium.ttf", GetApplicationDirectory()), 72, NULL, 0);

	devtools::init(argc, argv);

	snakeBossBodies.push_back(SnakeBossBody(SnakeBossBodyIdCount++, SnakeBossBodyIdCount, 1, window.size / 2 + Vector2f(100, 0)));
	for (int i = 0; i < 7; i++) {
		snakeBossBodies.push_back(SnakeBossBody(SnakeBossBodyIdCount++, SnakeBossBodyIdCount - 1, 0, window.size / 2 + Vector2f(i * 110 + 100, 0)));
	}

	while (!WindowShouldClose()) {
		devtools::beginFrame();
		if (!shopOn) {
			gameloop();
		}
		else {
		}

		devtools::update();
		extra::renderAll();          // extra windows draw into their textures (before BeginDrawing)

		BeginDrawing();
		ClearBackground(DARKGRAY);
		renderloop();
		EndDrawing();

		devtools::renderGui();       // separate ImGui window
		extra::presentAll();         // ...and are shown on screen (after EndDrawing)
	}

	extra::destroyAll();             // must happen before CloseWindow()
	devtools::shutdown();
	CloseWindow();
	return 0;
}
