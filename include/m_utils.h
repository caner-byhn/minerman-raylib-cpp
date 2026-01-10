#pragma once

#include <iostream>
#include <random>
#include <player.h>
#include <tileRenderer.h>

inline int randomInt(int min, int max) {
    static thread_local std::mt19937 rng{std::random_device{}()};
    int num = std::uniform_int_distribution<int>(min, max)(rng);
    
    std::cout << "Random Empty Tile: " << num << "\n";

    return num;
}

inline float hypotenus(Player& player) {
    float playerSize = player.playerSprite.width * 0.5f;

    float a = player.crosshairPos.x - (player.pos.x + playerSize * 0.5f);
    float b = player.crosshairPos.y - (player.pos.y + playerSize * 0.5f);
    
    return sqrtf(a*a + b*b);
}

inline int getCornerTile(Vector2 corner, float tileSize, int mapWidth) {
    int cornerTileX = corner.x / tileSize;
    int cornerTileY = corner.y / tileSize;
    int cornerTile = cornerTileX + cornerTileY * mapWidth;
    return cornerTile;
}