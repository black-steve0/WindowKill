#pragma once
// Developer tools. Switched on with   ./windowkill --dev   (or WINDOWKILL_DEV=1).
//
//   F1  open an extra window      F2  close the newest one      F3  close all of them
//   F4  show / hide the dev UI window
//
// An extra window is a viewport onto the game world at its position on the
// screen: whatever is under it in the main window's coordinate space is drawn in
// it. Replace `onDraw` (see multiwindow.h) to make a window show something else.
//
// In dev mode an ImGui panel is shown in its own OS window for pausing spawns /
// window resizing, spawning entities and editing player values.

#include "game.h"
#include "multiwindow.h"
#pragma push_macro("in")
#undef in
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#pragma pop_macro("in")
#include <algorithm>
#include <cstring>

namespace devtools {
	inline bool enabled = false;
	inline bool initialized = false;
	inline GLFWwindow* gameWindow = nullptr;
	inline GLFWwindow* guiWindow = nullptr;
	inline bool guiVisible = true;
	inline bool guiFrameActive = false;
	inline bool toggleGuiRequested = false;

	inline int enemySides = 3;
	inline int coinValue = 1;
	inline int snakeLength = 8;

	inline float clampCoord(float value, float limit, float margin) {
		if (limit <= margin * 2) return limit / 2;
		return std::max(margin, std::min(value, limit - margin));
	}

	inline Vector2f spawnPoint(float margin) {
		Vector2f point = player.position + Vector2f(140, 0);
		if (point.x > window.size.x - margin) point = player.position - Vector2f(140, 0);
		point.x = clampCoord(point.x, window.size.x, margin);
		point.y = clampCoord(point.y, window.size.y, margin);
		return point;
	}

	inline void spawnSnakeBoss(Vector2f position) {
		int count = std::max(1, snakeLength);
		int previous = SnakeBossBodyIdCount++;
		snakeBossBodies.emplace_back(SnakeBossBody(previous, previous + 1, 1, position));
		for (int i = 1; i < count; i++) {
			int bodyId = SnakeBossBodyIdCount++;
			Vector2f bodyPosition = position - Vector2f(i * 25.0f, 0);
			bodyPosition.x = clampCoord(bodyPosition.x, window.size.x, 25);
			bodyPosition.y = clampCoord(bodyPosition.y, window.size.y, 25);
			snakeBossBodies.emplace_back(SnakeBossBody(bodyId, previous, 0, bodyPosition));
			previous = bodyId;
		}
	}

	inline void clearEnemies() {
		enemies.clear();
		bossBullets.clear();
	}

	inline void clearBosses() {
		for (HexBoss& boss : hexBosses) {
			if (boss.viewport) extra::destroy(boss.viewport);
		}
		hexBosses.clear();
		for (SnakeBossBody& body : snakeBossBodies) {
			if (body.viewport) extra::destroy(body.viewport);
		}
		snakeBossBodies.clear();
	}

	inline void onGuiClose(GLFWwindow* window) {
		glfwSetWindowShouldClose(window, GLFW_FALSE);
		guiVisible = false;
		glfwHideWindow(window);
	}

	inline void setGuiVisible(bool visible) {
		if (!guiWindow) return;
		guiVisible = visible;
		if (visible) glfwShowWindow(guiWindow);
		else glfwHideWindow(guiWindow);
	}

	inline void initImGui() {
		if (!enabled || initialized) return;
		GLFWwindow* main = glfwGetCurrentContext();
		if (!main) {
			fprintf(stderr, "[dev] ImGui needs the game window to exist first\n");
			return;
		}
		gameWindow = main;
		if (!extra::detail::gl.load()) {
			fprintf(stderr, "[dev] OpenGL functions are not available\n");
			return;
		}

		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
		io.IniFilename = nullptr;
		ImGui::StyleColorsDark();

		// The dev UI is its own decorated, resizable OS window sharing GL objects with the game.
		glfwDefaultWindowHints();
		glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, glfwGetWindowAttrib(main, GLFW_CONTEXT_VERSION_MAJOR));
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, glfwGetWindowAttrib(main, GLFW_CONTEXT_VERSION_MINOR));
		glfwWindowHint(GLFW_OPENGL_PROFILE, glfwGetWindowAttrib(main, GLFW_OPENGL_PROFILE));
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, glfwGetWindowAttrib(main, GLFW_OPENGL_FORWARD_COMPAT));
		glfwWindowHint(GLFW_DECORATED, GLFW_TRUE);
		glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
		glfwWindowHint(GLFW_FOCUSED, GLFW_FALSE);
		glfwWindowHint(GLFW_FOCUS_ON_SHOW, GLFW_FALSE);
		glfwWindowHint(GLFW_FLOATING, GLFW_TRUE);

		// Keep the game window above boss viewports; the UI window is created after it so it sits above.
		glfwSetWindowAttrib(main, GLFW_FLOATING, GLFW_TRUE);

		const int width = 360, height = 600;
		guiWindow = glfwCreateWindow(width, height, "Window Kill Dev Tools", nullptr, main);
		if (!guiWindow) {
			fprintf(stderr, "[dev] failed to create the ImGui window\n");
			ImGui::DestroyContext();
			return;
		}
		glfwSetWindowSizeLimits(guiWindow, 260, 320, GLFW_DONT_CARE, GLFW_DONT_CARE);
		glfwSetWindowCloseCallback(guiWindow, onGuiClose);

		int monitorW = GetMonitorWidth(0), monitorH = GetMonitorHeight(0);
		int x = (int)window.position.x + (int)window.size.x + 16;
		int y = (int)window.position.y;
		if (monitorW > 0 && x + width > monitorW) x = (int)window.position.x - width - 16;
		if (monitorW > 0) x = std::max(0, std::min(x, monitorW - width));
		if (monitorH > 0) y = std::max(0, std::min(y, monitorH - height));
		glfwSetWindowPos(guiWindow, x, y);

		glfwMakeContextCurrent(guiWindow);
		glfwSwapInterval(0);
		ImGui_ImplGlfw_InitForOpenGL(guiWindow, true);
		ImGui_ImplOpenGL3_Init("#version 330 core");
		glfwMakeContextCurrent(main);

		initialized = true;
	}

	inline void init(int argc, char** argv) {
		const char* env = getenv("WINDOWKILL_DEV");
		if (env && *env && strcmp(env, "0") != 0) enabled = true;
		for (int i = 1; i < argc; i++)
			if (strcmp(argv[i], "--dev") == 0) enabled = true;
		if (enabled) {
			printf("[dev] F1 = open extra window, F2 = close newest, F3 = close all, F4 = toggle dev UI\n");
			initImGui();
		}
	}

	inline void shutdown() {
		if (!initialized) return;
		if (guiWindow) glfwMakeContextCurrent(guiWindow);
		ImGui_ImplOpenGL3_Shutdown();
		ImGui_ImplGlfw_Shutdown();
		ImGui::DestroyContext();
		if (guiWindow) {
			glfwDestroyWindow(guiWindow);
			guiWindow = nullptr;
		}
		if (gameWindow) glfwMakeContextCurrent(gameWindow);
		guiFrameActive = false;
		initialized = false;
	}

	inline void buildGui() {
		ImGuiIO& io = ImGui::GetIO();
		ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
		ImGui::SetNextWindowSize(io.DisplaySize, ImGuiCond_Always);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
		const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings |
			ImGuiWindowFlags_NoBringToFrontOnFocus;
		if (!ImGui::Begin("Dev Tools", nullptr, flags)) {
			ImGui::End();
			ImGui::PopStyleVar(2);
			return;
		}

		if (ImGui::IsKeyPressed(ImGuiKey_F4, false)) toggleGuiRequested = true;

		ImGui::Checkbox("Pause spawns", &devPauseSpawns);
		ImGui::Checkbox("Pause window shrink", &devPauseShrink);
		ImGui::Checkbox("Pause window expansion", &devPauseExpand);

		ImGui::SeparatorText("Player");
		ImGui::SliderInt("Size", &player.size, 1, 100);
		ImGui::SliderFloat("Damage", &player.damage, 0.0f, 100.0f);
		ImGui::SliderFloat("Pierce", &player.pierce, 0.0f, 20.0f);
		ImGui::SliderInt("Punch", &player.punch, 0, 200);
		ImGui::InputInt("Coins", &coin);

		ImGui::SeparatorText("Spawn");
		ImGui::SliderInt("Enemy sides", &enemySides, 3, 7);
		if (ImGui::Button("Spawn enemy")) {
			enemies.emplace_back(Enemy(EnemyIdCount++, spawnPoint(30), enemySides));
		}
		ImGui::SameLine();
		if (ImGui::Button("Spawn red enemy")) {
			enemies.emplace_back(Enemy(EnemyIdCount++, spawnPoint(30), -1));
		}

		ImGui::SliderInt("Coin value", &coinValue, 1, 10);
		if (ImGui::Button("Spawn coin")) {
			coinEntities.emplace_back(CoinEntity(CoinIdCount++, spawnPoint(10), coinValue));
		}
		if (ImGui::Button("Spawn Hex Boss")) {
			hexBosses.emplace_back(HexBoss(HexBossIdCount++, spawnPoint(110)));
		}
		ImGui::SliderInt("Snake segments", &snakeLength, 1, 16);
		if (ImGui::Button("Spawn Snake Boss")) {
			spawnSnakeBoss(spawnPoint(30));
		}

		ImGui::SeparatorText("World");
		if (ImGui::Button("Clear enemies")) clearEnemies();
		ImGui::SameLine();
		if (ImGui::Button("Clear bosses")) clearBosses();

		ImGui::Separator();
		if (ImGui::Button("Hide (F4)")) toggleGuiRequested = true;

		ImGui::End();
		ImGui::PopStyleVar(2);
	}

	// Call once per frame before gameloop().
	inline void beginFrame() {
		guiFrameActive = false;
		if (!enabled || !initialized || !guiWindow || !guiVisible) {
			devGuiCapturesMouse = false;
			devGuiCapturesKeyboard = false;
			return;
		}
		glfwMakeContextCurrent(guiWindow);
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		buildGui();
		ImGuiIO& io = ImGui::GetIO();
		devGuiCapturesMouse = io.WantCaptureMouse;
		devGuiCapturesKeyboard = io.WantTextInput;
		guiFrameActive = true;
		glfwMakeContextCurrent(gameWindow);
	}

	// Call after EndDrawing().
	inline void renderGui() {
		if (!enabled || !initialized || !guiWindow || !guiFrameActive) return;
		glfwMakeContextCurrent(guiWindow);
		int fbw = 0, fbh = 0;
		glfwGetFramebufferSize(guiWindow, &fbw, &fbh);
		if (fbw > 0 && fbh > 0) {
			extra::detail::gl.viewport(0, 0, fbw, fbh);
			extra::detail::gl.clearColor(0.10f, 0.10f, 0.11f, 1.0f);
			extra::detail::gl.clear(extra::detail::GL_COLOR_BUFFER_BIT);
			ImGui::Render();
			ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
			glfwSwapBuffers(guiWindow);
		} else {
			ImGui::Render();   // minimised: still finish the frame
		}
		guiFrameActive = false;
		glfwMakeContextCurrent(gameWindow);

		if (toggleGuiRequested) {
			toggleGuiRequested = false;
			setGuiVisible(!guiVisible);
		}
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
		if (initialized && guiWindow && (IsKeyPressed(KEY_F4) || extra::keyPressed(KEY_F4))) {
			if (!guiVisible) setGuiVisible(true);
			else toggleGuiRequested = true;
		}
	}
}
