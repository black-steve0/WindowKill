#pragma once

#include "game.h"

inline Button::Button(Vector2f p_position, Vector2f p_size, std::string p_text, Colorf p_color, Texture p_image) {
	position = p_position;
	size = p_size;
	text = p_text;
	image = p_image;
	color = p_color;
}

Button close(Vector2f(), Vector2f(), "1"s, WHITE);
using namespace std;
void shop123() {

	DrawRectangleRoundedLines(Rectf(close.position, close.size), 5, 0, 10, WHITE);
}