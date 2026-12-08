#pragma once
// Moves the window through niri's IPC socket. Wayland clients can't position
// their own windows, but niri lets us do it with the move-floating-window action.
// The window must be floating (window-rule { open-floating true }).
//
// The game finds its own window by giving itself a unique title and looking it
// up in niri's window list. It never moves "the focused window".
// Set WINDOWKILL_DEBUG=1 to print what is happening to stderr.

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <string>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/un.h>
#include <unistd.h>
#include "raylib.h"

namespace niri {
	inline bool enabled = false;   // NIRI_SOCKET present and connected
	inline bool inited = false;
	inline bool debug = false;
	inline int fd = -1;
	inline long long winId = -1;   // -1 = not known yet
	inline int frame = 0;
	inline int lookups = 0;
	inline int logged = 0;
	inline int lastX = INT_MIN, lastY = INT_MIN;
	inline std::string title;

	inline void init() {
		inited = true;
		debug = getenv("WINDOWKILL_DEBUG") != nullptr;
		const char* path = getenv("NIRI_SOCKET");
		if (!path || !*path) { if (debug) fprintf(stderr, "[niri] NIRI_SOCKET not set, using SetWindowPosition\n"); return; }
		fd = socket(AF_UNIX, SOCK_STREAM, 0);
		if (fd < 0) return;
		sockaddr_un addr{};
		addr.sun_family = AF_UNIX;
		strncpy(addr.sun_path, path, sizeof(addr.sun_path) - 1);
		if (connect(fd, (sockaddr*)&addr, sizeof(addr)) != 0) {
			if (debug) perror("[niri] connect");
			close(fd); fd = -1; return;
		}
		timeval tv{0, 50000};
		setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
		title = "Window Kill [" + std::to_string(getpid()) + "]";
		SetWindowTitle(title.c_str());
		enabled = true;
		if (debug) fprintf(stderr, "[niri] connected, window title is \"%s\"\n", title.c_str());
	}

	// Discard pending replies (log the first few in debug mode so errors are visible).
	inline void drain() {
		char buf[4096];
		ssize_t n;
		while ((n = recv(fd, buf, sizeof(buf) - 1, MSG_DONTWAIT)) > 0) {
			if (debug && logged < 8) { buf[n] = 0; fprintf(stderr, "[niri] reply: %s", buf); logged++; }
		}
	}

	inline bool sendLine(const char* s) {
		size_t n = strlen(s);
		return send(fd, s, n, MSG_NOSIGNAL) == (ssize_t)n;
	}

	// Ask niri for all windows and find the one with our unique title.
	inline void findOwnId() {
		drain();
		if (!sendLine("\"Windows\"\n")) { enabled = false; return; }
		std::string reply;
		char buf[65536];
		for (int i = 0; i < 20; i++) {
			ssize_t n = recv(fd, buf, sizeof(buf), 0);
			if (n <= 0) break;
			reply.append(buf, n);
			if (reply.back() == '\n') break;
		}
		std::string needle = "\"title\":\"" + title + "\"";
		size_t t = reply.find(needle);
		if (t == std::string::npos) {
			if (debug) fprintf(stderr, "[niri] own window not in list yet (%zu bytes)\n", reply.size());
			return;
		}
		size_t p = reply.rfind("\"id\":", t);
		if (p == std::string::npos) p = reply.find("\"id\":", t); // in case id comes after title
		if (p == std::string::npos) return;
		winId = atoll(reply.c_str() + p + 5);
		if (debug) fprintf(stderr, "[niri] own window id = %lld\n", winId);
	}

	// Returns true if niri handled the move (caller should not use SetWindowPosition).
	inline bool setPosition(int x, int y) {
		if (!inited) init();
		if (!enabled) return false;
		frame++;

		if (winId < 0) {
			// try every 10 frames for a while; the compositor needs a moment to learn the title
			if (frame % 10 == 1 && lookups < 300) { lookups++; findOwnId(); }
			if (winId < 0) return true;
		}
		if (x == lastX && y == lastY) return true;

		char msg[256];
		snprintf(msg, sizeof(msg),
			"{\"Action\":{\"MoveFloatingWindow\":{\"id\":%lld,\"x\":{\"SetFixed\":%d.0},\"y\":{\"SetFixed\":%d.0}}}}\n", winId, x, y);
		drain();
		if (sendLine(msg)) {
			lastX = x; lastY = y;
			if (debug && logged < 8) fprintf(stderr, "[niri] sent %s", msg);
		} else enabled = false;
		return true;
	}
}