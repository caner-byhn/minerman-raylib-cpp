#pragma once

#include "raylib.h"
#include "tileRenderer.h"

struct Player {
    Vector2 pos;
    Vector2 crosshairPos;
    float speed = 2.0f;
    Texture2D playerSprite;
    Camera2D playerCamera = { 0 };
    int playerTile = 0;

    Player();
    void move();
    void draw();
    bool detectCollision(TileMap& tileMap, TileSet& tileSet);
};