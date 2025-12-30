#pragma once

#include <vector>
#include "raylib.h"


struct TileMap {
    std::vector<Block> blocks;

    void generateInitialTilemap();
};

struct Block {
    float size = 30.f;
    float scale = 1.f;

    Block();
};

void activateGrid(int width, int height, float blockSize);