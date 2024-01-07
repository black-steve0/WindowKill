#include <iostream>
#include "raylib.h"
#include "stvlib.h"

#define ORIGIN_WINDOW_SIZE Vector2f(400,400)

struct Player {
	Vector2f position;
	int size = 25;
	float rotation;

	Player() {
		position = Vector2f(ORIGIN_WINDOW_SIZE.x / 2, ORIGIN_WINDOW_SIZE.y / 2);
	}

	void draw() {
		DrawCircleLines(position.x, position.y, size, WHITE);
	}

	void update() {

	}

	void move(Vector2f vector) {
		if (!(position.x + vector.x * 5 < size)) {
			position += vector * 5;
		}
		else { position.x = size; }
		if (!(position.x + vector.x * 5 > size)) {
			position += vector * 5;
		}
		else { position.x = size; }
	}

} player;

void main() {
	InitWindow(ORIGIN_WINDOW_SIZE.x, ORIGIN_WINDOW_SIZE.y, "Window Kill");
	SetWindowState(FLAG_WINDOW_UNDECORATED);
	SetTargetFPS(60);

	while (!WindowShouldClose()) {

		if (IsKeyDown(KEY_W)) player.move(Vector2f(0, -1));
		if (IsKeyDown(KEY_A)) player.move(Vector2f(-1, 0));
		if (IsKeyDown(KEY_S)) player.move(Vector2f(0, 1));
		if (IsKeyDown(KEY_D)) player.move(Vector2f(1, 0));

		player.update();
		player.draw();

		BeginDrawing();
		EndDrawing();
		ClearBackground(BLACK);
	}
}
