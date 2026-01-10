#pragma once

#include "raylib.h"

struct TileMap;
struct TileSet;
struct Player;

struct Enemy {
    Vector2 pos;
    Texture2D sprite;
    float size;
    float speed = 60.0f;
    float aggroRange = 60.f;

    Enemy(TileMap& tileMap, TileSet& tileSet);
    void chase(Player& player);
    void checkAABB(Player& player);
};