#pragma once

#include "headers.h"

struct Window {
	Vector2f size = Vector2f(400, 400);
	Vector2f position;

	Window(int x, int y) {
		std::cout << position;
		size = Vector2f(x, y);
	}
};

struct Player {
	bool hit = 0;
	Vector2f position;
	int size = 25;
	Vector2f push;
	float rotation;

	Player();

	void move(Vector2f vector);
	void update(void);
	void draw(void);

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
	int pierce;
	Vector2f position;
	int size = 5;
	int id;
	Vector2f DirVec;
	float damage;

	Bullet(int p_id, Vector2f p_position, Vector2f p_DirVec, float p_damage, int p_pierce = 1);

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