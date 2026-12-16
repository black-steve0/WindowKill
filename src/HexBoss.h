#pragma once

#include "coins.h"
#include "bullet.h"
#include "player.h"
#include "enemy.h"

void drawWorld();

namespace hexboss {
	inline constexpr float viewportSize = 250.0f;
	void drawViewport(extra::ExtraWindow& viewport);

	inline void syncViewports() {
		for (HexBoss& boss : hexBosses) {
			if (!boss.viewport) continue;
			boss.viewport->setPosition(Vector2f(
				window.position.x + boss.position.x - viewportSize / 2,
				window.position.y + boss.position.y - viewportSize / 2));
		}
	}
}

void HexBoss::update() {
	position += ObjectOffset;
	direction += ObjectOffset;
	rotation += 1 + min(max(2 * sin(casting / 15.91) + 2, 0), 2) * 5;

	if (ticks % (60 * 2) == 0) {
		casting = 100;
	}

	std::cout << ticks % (60 * 4) << std::endl;
	if (ticks % (60 * 4) > 200) {
		size++;
	}

	if (ticks % (60 * 4) < 40) {
		if (!(size == 100)) size--;
	}

	if (ticks % (60 * 4) == 0) {
		position = Vector2f(rand() % (int)window.size.x, rand() % (int)window.size.y);
	}

	if (rotation % 60 == 0 && casting) {
		for (int i = 0; i < 6; i++) {
			Vector2f ver = Vector2f(cos((rotation + 90 + i * 60) * DEG2RAD), sin((rotation + 90 + i * 60) * DEG2RAD));
			bossBullets.push_back(BossBullet(BossBulletIdCount++, position, ver));
		}
	}

	if (casting) {
		casting--;
		if (casting == 15) {
			direction = player.position;
			float rotation2 = 0;
			rotation2 = bearing(position, player.position) * -1;
			Vector2f VectorDirection = Vector2f(cos((rotation2 + 90) * DEG2RAD), sin((rotation2 + 90) * DEG2RAD));
			direction = VectorDirection * -1000;
		}
	}

	if (!viewport) {
		viewport = extra::create("Hex Boss View", (int)hexboss::viewportSize, (int)hexboss::viewportSize,
			(int)(window.position.x + position.x - hexboss::viewportSize / 2),
			(int)(window.position.y + position.y - hexboss::viewportSize / 2));
		if (viewport) viewport->onDraw = hexboss::drawViewport;
	}
	if (viewport) {
		viewport->setPosition(Vector2f(
			window.position.x + position.x - hexboss::viewportSize / 2,
			window.position.y + position.y - hexboss::viewportSize / 2));
	}
}

void HexBoss::draw() {
	if (casting) {
		int length = 15;
		DrawCircleLines(position.x, position.y, 20, WHITE);
		for (int i = 0; i < 25; i += 2) {
			DrawCircleSectorLines(position, 20, length * i + rotation, length * (i + 1) + rotation - 2, 0, BLACK);
		}
		DrawLineEx(position, position + direction, min(5 - min(casting, 5), 5), WHITE);
	}
	DrawPolyLinesEx(position, 6, size, rotation, 5, Colorf(RED.r, RED.g, RED.b, (int)255 / 50 * (50 - (size - 100))));
}

bool HexBoss::collided(int damage, int p_id) {
	bool hit = true;
	for (int b_id in ids) {
		if (b_id == p_id) hit = false;
	}
	if (hit) {
		health -= damage;
		ids.push_back(p_id);
	}

	if (health < 1) {
		for (int i = 0; i < 15; i++) coinEntities.emplace_back(CoinEntity(CoinIdCount++, position, 5));
		for (int j = 0; j < hexBosses.size(); j++) {
			if (hexBosses[j].id == id) {
				if (hexBosses[j].viewport) extra::destroy(hexBosses[j].viewport);
				hexBosses.erase(hexBosses.begin() + j, hexBosses.begin() + j + 1);
				return hit;
			}
		}
	}

	return hit;
}

namespace hexboss {
	inline void drawViewport(extra::ExtraWindow& viewport) {
		Camera2D camera{};
		camera.target = Vector2{ viewport.position.x + viewportSize / 2 - window.position.x, viewport.position.y + viewportSize / 2 - window.position.y };
		camera.offset = Vector2{ viewportSize / 2, viewportSize / 2 };
		camera.zoom = 1.0f;
		BeginMode2D(camera);
		drawWorld();
		EndMode2D();
	}
}