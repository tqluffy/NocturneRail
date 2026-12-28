#pragma once
#include "paint.hpp"
namespace rail {
void landscape(Canvas &c, float t, float scroll, int biome, bool cover);
void cover(Canvas &c, float t, bool english, bool lettering = true);
void weather(Canvas &c, float t, int count, float speed, int biome);
void tree(Canvas &c, int x, int y, int height, Ink color, int seed);
void signal(Canvas &c, int x, int y, bool stop);
} // namespace rail
