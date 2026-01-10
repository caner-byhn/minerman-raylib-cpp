#pragma once

#include "raylib.h"

struct TileMap;
struct TileSet;
struct Player;

struct Enemy {
    Vector2 pos;
    Texture2D sprite;
    float size;
    float speed = 80.0f;
    float aggroRange = 200.0f;

    Enemy(TileMap& tileMap, TileSet& tileSet);
    void chase(Player& player, TileMap& tileMap, TileSet& tileSet);
    bool isCollidingWall(TileMap& tileMap, TileSet& tileSet, float x, float y);
};