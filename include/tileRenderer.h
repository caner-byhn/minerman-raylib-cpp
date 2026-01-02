#pragma once

#include <vector>
#include "raylib.h"

enum class tileType {
    EMPTY,
    DIRT,
    STONE
};

struct Tile {
    tileType t_type = tileType::EMPTY;
    Tile();
};

struct TileMap {
    std::vector<Tile> tiles;
};

void activateGrid(int width, int height, float blockSize);
float perlin(Vector2 gradientVector);
unsigned int hash(int x, int y);
Vector2 gradient(int x, int y);