#include <iostream>
#include "raylib.h"
#include "stvlib.h"
#include <chrono>
#include <ctime>
#include <string>
#include <vector>
#include <cmath>

#define ORIGIN_WINDOW_SIZE Vector2f(400,400)
#define TICK2SEC  1000000000
#define TICK2MSEC  1000000

float bearing(Vector2f position, Vector2f position2) {
	Vector2f distance = position - position2;

	return atan2(distance.x, distance.y) * 57.2957795;
}

struct Window {
	Vector2f position;
	Vector2f size;

	Window(int x, int y) {
		size = Vector2f(x, y);
	}

} window(400,400);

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
		rotation = bearing(position, Vector2f(GetMouseX(), GetMouseY())) * -1;
	}

	void move(Vector2f vector) {
		position += vector * 5;
		if (position.x - size < 1) position.x = size + 1;
		if (position.x + size > window.size.x - 1) position.x = window.size.x - size - 1;
		if (position.y - size < 1) position.y = size + 1;
		if (position.y + size > window.size.y - 1) position.y = window.size.y - size - 1;
	}

} player;

struct Bullet {
	Vector2f position;
	int size = 5;
	int id;
	Vector2f DirVec;
	float damage;

	Bullet(int p_id, Vector2f p_position, Vector2f p_DirVec, float p_damage) {
		id = p_id;
		position = p_position;
		DirVec = p_DirVec;
		damage = p_damage;
	}

	void update();
	void draw() {
		DrawCircle(position.x, position.y, size, WHITE);
	}
};

int ticks;
int BulletIdCount = 0;
int punch = 20;
Vector2f expansion;
std::vector<Bullet> bullets;
std::chrono::time_point<std::chrono::steady_clock> bulletGoal;
std::chrono::time_point<std::chrono::steady_clock> bulletCurrent;
std::chrono::time_point<std::chrono::steady_clock> tickGoal;
std::chrono::time_point<std::chrono::steady_clock> tickCurrent;

void Bullet::update() {
	{
		bool collided = 0;
		position += DirVec * 13;

		if (position.x - size < 1 or position.y - size < 1 or position.y + size > window.size.y - 1 or position.x + size > window.size.x - 1) {
			if (position.x - size < 1)					{ expansion += Vector2f(punch, 0); };
			if (position.x + size > window.size.x - 1)  { expansion += Vector2f(-punch, 0); };
			if (position.y - size < 1)					{ expansion += Vector2f(0, punch); };
			if (position.y + size > window.size.y - 1)  { expansion += Vector2f(0, -punch); };

			collided = true;
		}

		if (collided) {
			for (int i = 0; i < bullets.size(); i++) {
				if (bullets[i].id == id) {
					bullets.erase(bullets.begin() + i, bullets.begin() + i + 1);
					break;
				}
			}
		}
	}
}

void expand() {
	if (expansion.x > 0) {
		int exp = ceil(expansion.x / 8);
		window.size.x += exp;
		expansion.x -= exp;
		window.position.x -= exp;
		player.position.x += exp;
	}
	else if (expansion.x < 0) {
		int exp = ceil(-expansion.x / 8);
		window.size.x += exp;
		expansion.x += exp;
	}
	if (expansion.y > 0) {
		int exp = ceil(expansion.y / 8);
		window.size.y += exp;
		expansion.y -= exp;
		window.position.y -= exp;
		player.position.y += exp;
	}
	else if (expansion.y < 0) {
		int exp = ceil(-expansion.y / 8);
		window.size.y += exp;
		expansion.y += exp;
	}
}

void shrink() {
	if (ticks%5 == 1) {
		if (window.size.x > 150 and window.size.y > 150) {
			window.size -= 2;
			window.position += 1;
			player.position -= 1;

			if (player.position.x < player.size + 1) player.position.x = player.size + 1;
			if (player.position.y < player.size + 1) player.position.y = player.size + 1;
			if (player.position.x + player.size > window.size.x) player.position.x = window.size.x - player.size - 1;
			if (player.position.y + player.size > window.size.y) player.position.y = window.size.y - player.size - 1;
		}
	}
}

void shoot() {
	bulletCurrent = std::chrono::high_resolution_clock::now();
	if ((bulletGoal - bulletCurrent).count() / (TICK2SEC/2)) {
		Vector2f VectorDirection = Vector2f(cos((player.rotation - 90) * DEG2RAD), sin((player.rotation - 90) * DEG2RAD));
		bullets.push_back(Bullet(BulletIdCount++, player.position, VectorDirection, 1));
		bulletGoal = std::chrono::high_resolution_clock::now();
	}
}

void main() {
	InitWindow(ORIGIN_WINDOW_SIZE.x, ORIGIN_WINDOW_SIZE.y, "Window Kill");
	SetWindowState(FLAG_WINDOW_UNDECORATED);
	SetTargetFPS(GetMonitorRefreshRate(0));
	window.position = Vector2f(GetMonitorWidth(0)/2 - window.size.x/2, GetMonitorHeight(0)/2 - window.size.y/2);

	while (!WindowShouldClose()) {

		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) shoot();

		tickCurrent = std::chrono::high_resolution_clock::now();
		if ((tickCurrent - tickGoal).count() > TICK2SEC/60) {
			ticks++;

			if (IsKeyDown(KEY_W)) player.move(Vector2f(0, -1));
			if (IsKeyDown(KEY_A)) player.move(Vector2f(-1, 0));
			if (IsKeyDown(KEY_S)) player.move(Vector2f(0, 1));
			if (IsKeyDown(KEY_D)) player.move(Vector2f(1, 0));

			for (Bullet& bullet : bullets) {
				bullet.update();
			}

			expand();
			shrink();

			SetWindowSize(window.size.x, window.size.y);
			tickGoal = std::chrono::high_resolution_clock::now();
		}	

		DrawRectangle(1, 1, window.size.x - 2, window.size.y - 2, BLACK);

		SetWindowPosition(window.position.x, window.position.y);
		for (Bullet bullet : bullets) {
			bullet.draw();
		}

		player.update();
		player.draw();

		BeginDrawing();
		EndDrawing();
		ClearBackground(DARKGRAY);
	}
}
