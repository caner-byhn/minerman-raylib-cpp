#pragma once

#include <vector>
#include <array>
#include "raylib.h"
#include "enemy.h"

struct TileMap;
struct TileSet;

enum class tileType : int {
    EMPTY = 0,
    DIRT,
    STONE,
    COUNT
};

constexpr int TILE_COUNT = (int)tileType::COUNT;

struct TileSet {
    std::array<Texture2D, TILE_COUNT> textures;

    TileSet();
    ~TileSet();
    void load();
};

struct Tile {
    tileType t_type = tileType::EMPTY;
};

struct Gold {
    Vector2 pos;
    float size = 10.f;
    bool collected = false;
    Rectangle rect;

    Gold(TileMap& tileMap, TileSet& tileSet);
};

struct TileMap {
    std::vector<Tile> tiles;
    std::vector<int> emptyTilesIdx;
    int width;
    int height;
    int size;
    int goldAmount = 10;
    std::vector<Gold> golds;
    int enemyAmount = 10;
    std::vector<Enemy> enemies;

    TileMap(TileSet& tileSet , int size = 2500, int width = 50);
    void drawTileMap(TileSet& tileSet);
};

void activateGrid(int width, int height, float blockSize);

float perlin(Vector2 vec);
Vector2 randomGradient(int ix, int iy);
float dotGridGradient(int ix, int iy, float x, float y);
float interpolate(float a0, float a1, float w);