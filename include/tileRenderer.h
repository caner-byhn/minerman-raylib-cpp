#pragma once

#include <vector>
#include "raylib.h"
#include "tile.h"

struct TileMap {
    std::vector<Tile> blocks;
};

void activateGrid(int width, int height, float blockSize);