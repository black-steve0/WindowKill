#pragma once

#include "headers.h"
#include "data.h"
#include "stvlib.h"
#include <vector>

void Window::expand() {
	if (devPauseExpand) return;
	if (expansion.x > 0) {
		float exp = ceil(expansion.x / 8);
		window.size.x += exp;
		expansion.x -= exp;
		window.position.x -= exp;
		ObjectOffset.x += exp;
	}
	else if (expansion.x < 0) {
		float exp = ceil(-expansion.x / 8);
		window.size.x += exp;
		expansion.x += exp;
	}
	if (expansion.y > 0) {
		float exp = ceil(expansion.y / 8);
		window.size.y += exp;
		expansion.y -= exp;
		window.position.y -= exp;
		ObjectOffset.y += exp;
	}
	else if (expansion.y < 0) {
		float exp = ceil(-expansion.y / 8);
		window.size.y += exp;
		expansion.y += exp;
	}
}

void Window::shrink() {
    if (devPauseShrink) return;
    if (ticks % 5 != 1) return;

    if (window.size.x > 150 && window.size.y > 150) {
        auto diff = Vector2f(
            std::pow(window.size.x, exponent) * rate / 100.f,
            std::pow(window.size.y, exponent) * rate / 100.f
        );

        diff.x = std::min(diff.x, window.size.x - 150.f);
        diff.y = std::min(diff.y, window.size.y - 150.f);

        window.size -= diff;
        ObjectOffset -= diff / 2.f;
        window.position += diff / 2.f;

        if (player.position.x < player.size + 1)
            player.position.x = player.size + 1;

        if (player.position.y < player.size + 1)
            player.position.y = player.size + 1;

        if (player.position.x + player.size > window.size.x)
            player.position.x = window.size.x - player.size - 1;

        if (player.position.y + player.size > window.size.y)
            player.position.y = window.size.y - player.size - 1;
    }
}