#pragma once

#include "coins.h"
#include "bullet.h"
#include "player.h"
#include "enemy.h"
#include "bossbullet.h"

void drawWorld();

namespace snakeboss {
	inline constexpr float viewportSize = 150.0f;
	void drawViewport(extra::ExtraWindow& viewport);

	inline void syncViewports() {
		for (SnakeBossBody& body : snakeBossBodies) {
			if (!body.viewport) continue;
			body.viewport->setPosition(Vector2f(
				window.position.x + body.position.x - viewportSize / 2,
				window.position.y + body.position.y - viewportSize / 2));
		}
	}
}

void SnakeBossBody::update() {
	position += ObjectOffset;
	Vector2f VerDir;
	if (leader) {
		float rotation2 = bearing(position, player.position) * -1;
		VerDir = Vector2f(cos((rotation2 + 90 + 80) * DEG2RAD), sin((rotation2 + 90 + 80) * DEG2RAD));
		VerDir.normalize();
		position += VerDir * -5;
		direction = VerDir;
	}
	else {
		Vector2f target;
		for (SnakeBossBody snakeBody in snakeBossBodies) {
			if (targetId == snakeBody.id) {
				target = snakeBody.position;
				direction = snakeBody.direction;

				float rotation2 = bearing(position, target + direction * size * 1.25) * -1;
				VerDir = Vector2f(cos((rotation2 + 90) * DEG2RAD), sin((rotation2 + 90) * DEG2RAD));
				position += VerDir * -5;
				direction = VerDir;
				break;
			}
		}
	}

	if (ticks % 50 == 0) {
		float rotation2 = bearing(position, player.position) * -1;
		Vector2f look = Vector2f(cos((rotation2 + 90) * DEG2RAD), sin((rotation2 + 90) * DEG2RAD));
		bossBullets.push_back(BossBullet(BossBulletIdCount++, position, look * -1));
	}

	if (!viewport) {
		viewport = extra::create("Snake Boss View", snakeboss::viewportSize, snakeboss::viewportSize,
			(int)(window.position.x + position.x - snakeboss::viewportSize / 2),
			(int)(window.position.y + position.y - snakeboss::viewportSize / 2));
		if (viewport) {
			viewport->onDraw = snakeboss::drawViewport;
			viewport->setAlwaysOnTop(true);
		}
	}
	if (viewport) {
		viewport->setPosition(Vector2f(
			window.position.x + position.x - snakeboss::viewportSize / 2,
			window.position.y + position.y - snakeboss::viewportSize / 2));
	}
}

bool SnakeBossBody::collided(int damage, int p_id) {
	bool hit = true;
	for (int b_id in ids) {
		if (b_id == p_id) hit = false;
	}
	if (hit) {
		health -= damage;
		ids.push_back(p_id);
	}

	if (health < 1 && hit) {
		for (int i = 0; i < 7; i++) coinEntities.emplace_back(CoinEntity(CoinIdCount++, position, 5));
		for (int j = 0; j < snakeBossBodies.size(); j++) {
			if (snakeBossBodies[j].id == id) {
				bool lead = 1;
				int highestId = -1;
				for (SnakeBossBody snakeBody in snakeBossBodies) {
					highestId = max(highestId, snakeBody.id);
				}
				for (SnakeBossBody snakeBody in snakeBossBodies) {
					if (snakeBody.id < id) {
						if (highestId != id) snakeBossBodies[j + 1].targetId = snakeBody.id;
						lead = 0;
					}
				}
				if (highestId != id) snakeBossBodies[j + 1].leader = lead;
				if (snakeBossBodies[j].viewport) extra::destroy(snakeBossBodies[j].viewport);
				snakeBossBodies.erase(snakeBossBodies.begin() + j, snakeBossBodies.begin() + j + 1);
				return hit;
			}
		}
	}

	return hit;
}

void SnakeBossBody::draw() {
	DrawCircleLines(position.x, position.y, size, RED);
	float rotation2 = bearing(position, player.position) * -1;
	Vector2f look = Vector2f(cos((rotation2 + 90) * DEG2RAD), sin((rotation2 + 90) * DEG2RAD));
	DrawCircleLines(position.x + look.x * -1 * (size - 20), position.y + look.y * -1 * (size - 20), 15, RED);
}

namespace snakeboss {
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
