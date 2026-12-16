#pragma once

#include "headers.h"
#include "multiwindow.h"

struct Window {
	Vector2f size = Vector2f(400, 400);
	Vector2f position;

	Window(int x, int y) {
		std::cout << position;
		size = Vector2f(x, y);
	}

	void expand(void);
	void shrink(void);

	float rate = 0.0006;
	float exponent = 2.f;
};

struct Player {
	bool hit = 0;
	Vector2f position;
	int size = 20;
	Vector2f push;
	float rotation;

	int punch = 30;
	float damage = 1;
	float pierce = 1;

	Player();

	void move(Vector2f vector);
	void update(void);
	void draw(void);
	void shoot(void);
};

struct Enemy {
	Vector2f position;
	int size = 25;
	int speed = 3;
	int sides;
	float health;
	float rotation = 0;
	int stunned = 0;
	int id = 0;
	std::vector<float> effects;
	std::vector<int> ids;

	Enemy(int p_id, Vector2f p_position, int p_sides);

	void update(void);
	bool collided(int p_id, int damage, int effects, Vector2f bullet_position);
	void draw(void);
};

struct Bullet {
    int id;
	Vector2f position;
	Vector2f DirVec;
	int size = 5;

	float damage;
	int pierce;
	int punch;

	Bullet(int p_id, Vector2f p_position, Vector2f p_DirVec, float p_damage, int p_punch, int p_pierce = 1);

	void update(void);
	void draw(void);
};

struct Button {
	Vector2f position;
	Vector2f size;
	Colorf color;
	std::string text;
	Texture image;

	Button(Vector2f p_position, Vector2f p_size, std::string p_text, Colorf p_color, Texture p_image = Texture());

	void update(void);
};

struct CoinEntity {
	Vector2f position;
	int radius = 5;
	int value;
	int increment = 0;
	int id;

	CoinEntity(int p_id, Vector2f p_position, int value = 1);

	void update(void);
	void draw(void);
};

struct HexBoss {
	Vector2f direction;
	Vector2f position;
	int size = 100;
	int id;
	int rotation = 0;
	int casting = 0;
	int health = 75;
	std::vector<int> ids;
	extra::ExtraWindow* viewport = nullptr;

	HexBoss(int p_id, Vector2f p_position) {
		id = p_id;
		position = p_position;
	}

	void update(void);
	void draw(void);
	bool collided(int damage, int p_id);
};

struct BossBullet {
	Vector2f position;
	int size = 5;
	int id;
	Vector2f DirVec;
	float damage = 1;

	BossBullet(int p_id, Vector2f p_position, Vector2f p_DirVec) {
		id = p_id;
		position = p_position;
		DirVec = p_DirVec;
	}

	void update(void);
	void draw(void);
};

struct SnakeBossBody {
	Vector2f direction;
	Vector2f position;
	int size = 50;
	int id;
	int targetId;
	int rotation = 0;
	int health = 25;
	int leader = 0;
	std::vector<int> ids;
	extra::ExtraWindow* viewport = nullptr;

	SnakeBossBody(int p_id, int p_targetId, bool p_leader, Vector2f p_position) {
		id = p_id;
		position = p_position;
		targetId = p_targetId;
		leader = p_leader;
	}

	void update(void);
	void draw(void);
	bool collided(int damage, int p_id);
};
