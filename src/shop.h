#pragma once

#include "game.h"

inline Button::Button(Vector2f p_position, Vector2f p_size, std::string p_text, Colorf p_color, Texture p_image) {
	position = p_position;
	size = p_size;
	text = p_text;
	image = p_image;
	color = p_color;
}

Button closeButton(Vector2f(), Vector2f(), std::string("1"), Colorf(255, 255, 255));   // not "close": clashes with POSIX close()
void shop123() {
	DrawRectangleRoundedLinesEx(Rectf(closeButton.position, closeButton.size), 5, 0, 10, WHITE);   // raylib >= 5.5: the thick variant is ...Ex
}