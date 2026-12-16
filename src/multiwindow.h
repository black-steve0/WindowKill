#pragma once
// Multi-window support (developer facility).
//
// raylib itself only knows about ONE window. Extra OS windows are created with
// the GLFW that is already built into raylib. To keep raylib happy (it keeps all
// of its GL state in a single context) every extra window draws like this:
//
//   1. you draw into the window's RenderTexture2D with ordinary raylib calls
//      (DrawCircleLinesEx, DrawTextEx, ... in window-local coordinates,
//      origin = top-left of THAT window), in the main GL context;
//   2. after the main window's frame, the texture is blitted into the extra
//      window's own framebuffer and swapped.
//
// Usage:
//
//   auto* w = extra::create("Minimap", 400, 300, 100, 100);   // title, w, h, screen x, y
//   w->onDraw = [](extra::ExtraWindow& win) {
//       DrawCircleLinesEx(Vector2{200, 150}, 50, 5, WHITE);    // local coords
//   };
//   w->setPosition(Vector2f(500, 200));  w->setSize(Vector2f(300, 300));   // any time
//   w->close();                                                            // or extra::destroy(w)
//
// Main loop (see main.cpp):
//
//   extra::renderAll();   // BEFORE BeginDrawing()  - runs every onDraw
//   BeginDrawing(); ...; EndDrawing();
//   extra::presentAll();  // AFTER  EndDrawing()    - shows the windows on screen, moves them,
//                         //                          removes the ones that were closed
//   ...
//   extra::destroyAll();  // BEFORE CloseWindow()
//
// Do not call create()/destroy() from inside an onDraw callback (use w->close()).

#include "headers.h"
#include "niri.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <algorithm>
#include <climits>
#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace extra {

namespace detail {
#if defined(_WIN32)
#define WK_GLAPI __stdcall
#else
#define WK_GLAPI
#endif
	// The handful of GL calls we need, fetched through GLFW (no GL header required).
	enum : unsigned {
		GL_TEXTURE_2D = 0x0DE1, GL_COLOR_BUFFER_BIT = 0x4000,
		GL_NEAREST = 0x2600, GL_LINEAR = 0x2601,
		GL_READ_FRAMEBUFFER = 0x8CA8, GL_DRAW_FRAMEBUFFER = 0x8CA9,
		GL_COLOR_ATTACHMENT0 = 0x8CE0,
	};
	struct GL {
		void (WK_GLAPI *genFramebuffers)(int, unsigned*) = nullptr;
		void (WK_GLAPI *deleteFramebuffers)(int, const unsigned*) = nullptr;
		void (WK_GLAPI *bindFramebuffer)(unsigned, unsigned) = nullptr;
		void (WK_GLAPI *framebufferTexture2D)(unsigned, unsigned, unsigned, unsigned, int) = nullptr;
		void (WK_GLAPI *blitFramebuffer)(int, int, int, int, int, int, int, int, unsigned, unsigned) = nullptr;
		void (WK_GLAPI *finish)() = nullptr;
		void (WK_GLAPI *viewport)(int, int, int, int) = nullptr;
		void (WK_GLAPI *clearColor)(float, float, float, float) = nullptr;
		void (WK_GLAPI *clear)(unsigned) = nullptr;
		bool loaded = false;

		bool load() {   // needs a current GL context
			if (loaded) return true;
			genFramebuffers      = (decltype(genFramebuffers))glfwGetProcAddress("glGenFramebuffers");
			deleteFramebuffers   = (decltype(deleteFramebuffers))glfwGetProcAddress("glDeleteFramebuffers");
			bindFramebuffer      = (decltype(bindFramebuffer))glfwGetProcAddress("glBindFramebuffer");
			framebufferTexture2D = (decltype(framebufferTexture2D))glfwGetProcAddress("glFramebufferTexture2D");
			blitFramebuffer      = (decltype(blitFramebuffer))glfwGetProcAddress("glBlitFramebuffer");
			finish               = (decltype(finish))glfwGetProcAddress("glFinish");
			viewport             = (decltype(viewport))glfwGetProcAddress("glViewport");
			clearColor           = (decltype(clearColor))glfwGetProcAddress("glClearColor");
			clear                = (decltype(clear))glfwGetProcAddress("glClear");
			loaded = genFramebuffers && deleteFramebuffers && bindFramebuffer &&
			         framebufferTexture2D && blitFramebuffer && finish &&
			         viewport && clearColor && clear;
			return loaded;
		}
	};
	inline GL gl;
	inline int nextId = 1;
	inline std::vector<int> keyEvents;   // keys pressed while an extra window had focus

	// raylib's own GLFWwindow*. (GetWindowHandle() returns the *native* handle - X11 Window,
	// wl_surface, HWND - not this.) raylib's context is current whenever we are called from
	// game code, so we just ask GLFW; create() refreshes this every time.
	inline GLFWwindow* mainWindow = nullptr;

	inline void onKey(GLFWwindow*, int key, int, int action, int) {
		if (action == GLFW_PRESS) keyEvents.push_back(key);
	}
}

struct ExtraWindow {
	int id = 0;
	std::string title;
	Vector2f position;                 // top-left corner on the screen
	Vector2f size;                     // window size in pixels
	Color background = BLACK;       // clear colour each frame
	std::function<void(ExtraWindow&)> onDraw;   // draw here (local coordinates)

	// --- internals ---
	GLFWwindow* handle = nullptr;
	bool alwaysOnTop = false;
	RenderTexture2D target{};
	unsigned fbo = 0;
	int appliedX = INT_MIN, appliedY = INT_MIN;
	niri::Slot niriSlot;

	void setPosition(Vector2f p) { position = p; }
	void setSize(Vector2f s) { size = s; }
	void setTitle(const std::string& t) {
		title = niri::enabled ? niriSlot.title : t;   // under niri the title is the window's identity
		glfwSetWindowTitle(handle, title.c_str());
	}
	void close() { glfwSetWindowShouldClose(handle, GLFW_TRUE); }   // removed at the next presentAll()
	bool closeRequested() const { return glfwWindowShouldClose(handle); }
	bool focused() const { return glfwGetWindowAttrib(handle, GLFW_FOCUSED); }
	void setAlwaysOnTop(bool enabled) {
		alwaysOnTop = enabled;
		glfwSetWindowAttrib(handle, GLFW_FLOATING, enabled ? GLFW_TRUE : GLFW_FALSE);
	}

	// Cursor position in this window's local coordinates (only updates while the cursor is over it).
	Vector2f mouse() const {
		double x = 0, y = 0;
		glfwGetCursorPos(handle, &x, &y);
		return Vector2f(x, y);
	}
};

inline std::vector<std::unique_ptr<ExtraWindow>> windows;   // all open extra windows

// Was `key` (a raylib KEY_* code) pressed while an extra window had focus since the last renderAll()?
// raylib only sees the keyboard of its own window, so use this next to IsKeyPressed().
inline bool keyPressed(int key) {
	return std::find(detail::keyEvents.begin(), detail::keyEvents.end(), key) != detail::keyEvents.end();
}

// Open a new window. Returns nullptr if it could not be created.
inline ExtraWindow* create(const std::string& title, int width, int height, int x, int y, bool decorated = false) {
	GLFWwindow* main = glfwGetCurrentContext();
	if (!main) { fprintf(stderr, "[extra] create() needs raylib's window to exist and be current (call after InitWindow)\n"); return nullptr; }
	detail::mainWindow = main;
	if (!detail::gl.load()) { fprintf(stderr, "[extra] OpenGL 3.0+ framebuffer functions not available\n"); return nullptr; }

	niri::init();
	int id = detail::nextId++;
	auto win = std::make_unique<ExtraWindow>();
	win->id = id;
	win->niriSlot.title = niri::titleFor(id);
	win->title = niri::enabled ? win->niriSlot.title : title;

	// Same kind of GL context as the main window, shared with it (textures are shared).
	glfwDefaultWindowHints();
	glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, glfwGetWindowAttrib(main, GLFW_CONTEXT_VERSION_MAJOR));
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, glfwGetWindowAttrib(main, GLFW_CONTEXT_VERSION_MINOR));
	glfwWindowHint(GLFW_OPENGL_PROFILE, glfwGetWindowAttrib(main, GLFW_OPENGL_PROFILE));
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, glfwGetWindowAttrib(main, GLFW_OPENGL_FORWARD_COMPAT));
	glfwWindowHint(GLFW_DECORATED, decorated ? GLFW_TRUE : GLFW_FALSE);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
	glfwWindowHint(GLFW_FOCUSED, GLFW_FALSE);          // don't steal the keyboard from the game
	glfwWindowHint(GLFW_FOCUS_ON_SHOW, GLFW_FALSE);

	glfwWindowHint(GLFW_FLOATING, GLFW_FALSE);
	win->handle = glfwCreateWindow(width, height, win->title.c_str(), nullptr, main);
	if (!win->handle) { fprintf(stderr, "[extra] glfwCreateWindow failed\n"); return nullptr; }
	glfwSetKeyCallback(win->handle, detail::onKey);

	// Per-window GL objects live in that window's context (framebuffers are not shared).
	glfwMakeContextCurrent(win->handle);
	glfwSwapInterval(0);                               // the game's own FPS cap paces the frame
	detail::gl.genFramebuffers(1, &win->fbo);
	glfwMakeContextCurrent(main);

	win->target = LoadRenderTexture(width, height);
	win->position = Vector2f(x, y);
	win->size = Vector2f(width, height);
	if (!niri::enabled) { glfwSetWindowPos(win->handle, x, y); win->appliedX = x; win->appliedY = y; }

	windows.push_back(std::move(win));
	if (!glfwGetWindowAttrib(main, GLFW_FLOATING))
		glfwSetWindowAttrib(main, GLFW_FLOATING, GLFW_TRUE);   // keep the game window above extra windows
	return windows.back().get();
}

inline void destroy(ExtraWindow* w) {
	auto it = std::find_if(windows.begin(), windows.end(), [&](auto& p) { return p.get() == w; });
	if (it == windows.end()) return;
	GLFWwindow* main = detail::mainWindow;
	glfwMakeContextCurrent(w->handle);
	detail::gl.deleteFramebuffers(1, &w->fbo);
	glfwMakeContextCurrent(main);
	UnloadRenderTexture(w->target);
	glfwDestroyWindow(w->handle);
	windows.erase(it);
}

inline void destroyAll() {
	while (!windows.empty()) destroy(windows.back().get());
}

// Run every window's onDraw into its texture. Call BEFORE BeginDrawing().
inline void renderAll() {
	std::vector<ExtraWindow*> list;
	for (auto& w : windows) list.push_back(w.get());
	for (ExtraWindow* w : list) {
		int ww = std::max(1, (int)w->size.x), hh = std::max(1, (int)w->size.y);
		if (ww != w->target.texture.width || hh != w->target.texture.height) {
			UnloadRenderTexture(w->target);
			w->target = LoadRenderTexture(ww, hh);
			glfwSetWindowSize(w->handle, ww, hh);
		}
		BeginTextureMode(w->target);
		ClearBackground(w->background);
		if (w->onDraw) w->onDraw(*w);
		EndTextureMode();
	}
	detail::keyEvents.clear();
}

// Put the textures on screen, move the windows, drop closed ones. Call AFTER EndDrawing().
inline void presentAll() {
	if (windows.empty()) return;
	GLFWwindow* main = detail::mainWindow;
	auto& gl = detail::gl;
	gl.finish();   // our texture writes must be complete before another context reads them

	for (auto& w : windows) {
		int x = (int)w->position.x, y = (int)w->position.y;
		if (!niri::setPosition(w->niriSlot, x, y) && (x != w->appliedX || y != w->appliedY)) {
			glfwSetWindowPos(w->handle, x, y);
			w->appliedX = x; w->appliedY = y;
		}

		int tw = w->target.texture.width, th = w->target.texture.height;
		int fw = 0, fh = 0;
		glfwGetFramebufferSize(w->handle, &fw, &fh);
		if (fw <= 0 || fh <= 0) continue;   // minimised

		glfwMakeContextCurrent(w->handle);
		gl.bindFramebuffer(detail::GL_READ_FRAMEBUFFER, w->fbo);
		gl.framebufferTexture2D(detail::GL_READ_FRAMEBUFFER, detail::GL_COLOR_ATTACHMENT0,
		                        detail::GL_TEXTURE_2D, w->target.texture.id, 0);
		gl.bindFramebuffer(detail::GL_DRAW_FRAMEBUFFER, 0);
		// raylib render textures are stored bottom-up, exactly like the window framebuffer: no flip needed.
		gl.blitFramebuffer(0, 0, tw, th, 0, 0, fw, fh, detail::GL_COLOR_BUFFER_BIT,
		                   (tw == fw && th == fh) ? detail::GL_NEAREST : detail::GL_LINEAR);
		gl.bindFramebuffer(detail::GL_READ_FRAMEBUFFER, 0);
		glfwSwapBuffers(w->handle);
	}
	glfwMakeContextCurrent(main);

	// Windows closed by the compositor / window manager.
	std::vector<ExtraWindow*> closed;
	for (auto& w : windows) if (w->closeRequested()) closed.push_back(w.get());
	for (ExtraWindow* w : closed) destroy(w);
}

} // namespace extra
