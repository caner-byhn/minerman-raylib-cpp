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
    void setSpawn(TileMap& tileMap, TileSet& tileSet);
    void move(TileMap& tileMap, TileSet& tileSet);
    void draw();
    void mineBlock(TileMap& tileMap ,TileSet& tileSet, float tileSize);
    bool detectCollision(TileMap& tileMap, TileSet& tileSet, float x, float y);
};

float hypotenus(Player& player);
int getCornerTile(Vector2 corner, float tileSize, int mapWidth);
bool detectCollisionDebug(Player& player ,TileMap& tileMap, TileSet& tileSet);
int randomInt(int min, int max);