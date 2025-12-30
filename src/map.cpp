#include <iostream>
#include "raylib.h"
#include "map.h"

Block::Block(): size(30.f), scale(1.f) {}

void activateGrid(int width, int height, float blockSize) {
    int blockSizeInt = static_cast<int>(blockSize);

    for (int i = blockSizeInt; i < width; i += blockSizeInt) {
        DrawLine(i, 0, i, height, LIGHTGRAY);
    }

    for (int i = blockSizeInt; i < height; i += blockSizeInt) {
        DrawLine(0, i, width, i, LIGHTGRAY);
    }
}