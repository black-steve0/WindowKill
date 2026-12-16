#pragma once
// Developer tools. Switched on with   ./windowkill --dev   (or WINDOWKILL_DEV=1).
//
//   F1  open an extra window      F2  close the newest one      F3  close all of them
//
// An extra window is a viewport onto the game world at its position on the
// screen: whatever is under it in the main window's coordinate space is drawn in
// it. Replace `onDraw` (see multiwindow.h) to make a window show something else.

#include "multiwindow.h"
#include <cstring>

namespace devtools {
	inline bool enabled = true;

	inline void init(int argc, char** argv) {
		const char* env = getenv("WINDOWKILL_DEV");
		if (env && *env && strcmp(env, "0") != 0) enabled = true;
		for (int i = 1; i < argc; i++)
			if (strcmp(argv[i], "--dev") == 0) enabled = true;
		if (enabled) printf("[dev] F1 = open extra window, F2 = close newest, F3 = close all\n");
	}

	// Default content of an extra window: the world as seen at its screen position.
	inline void drawViewport(extra::ExtraWindow& w) {
		DrawRectangle(1, 1, w.size.x - 2, w.size.y - 2, BLACK);

		Camera2D cam{};
		cam.target = Vector2{ w.position.x - window.position.x, w.position.y - window.position.y };
		cam.zoom = 1.0f;
		BeginMode2D(cam);
		drawWorld();
		EndMode2D();

		DrawTextEx(font, TextFormat("#%d", w.id), Vector2{ 10, 4 }, 24, 0, GRAY);
	}

	inline void openWindow() {
		int n = (int)extra::windows.size();
		const int w = 420, h = 320;
		int x = (int)window.position.x + (int)window.size.x + 16 + n * 30;   // to the right of the game window
		int y = (int)window.position.y + n * 30;

		int mw = GetMonitorWidth(GetCurrentMonitor()), mh = GetMonitorHeight(GetCurrentMonitor());
		if (mw > 0) x = std::max(0, std::min(x, mw - w));                    // keep it on screen
		if (mh > 0) y = std::max(0, std::min(y, mh - h));

		if (extra::ExtraWindow* e = extra::create("Window Kill (extra)", w, h, x, y))
			e->onDraw = drawViewport;
	}

	// Call once per frame, after gameloop() and before extra::renderAll().
	inline void update() {
		if (!enabled) return;
		if (IsKeyPressed(KEY_F1) || extra::keyPressed(KEY_F1)) openWindow();
		if ((IsKeyPressed(KEY_F2) || extra::keyPressed(KEY_F2)) && !extra::windows.empty())
			extra::destroy(extra::windows.back().get());
		if (IsKeyPressed(KEY_F3) || extra::keyPressed(KEY_F3)) extra::destroyAll();
	}
}
