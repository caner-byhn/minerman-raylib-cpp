#pragma once

#include "raylib.h"
#include <vector>

struct TileMap;
struct TileSet;
struct Enemy;

struct Bullet {
    float xVel = 0;
    float yVel = 0;
    float speed = 300.f;;
    Vector2 pos;

    void move();
    void draw();
};

struct Player {
    Vector2 pos;
    Vector2 crosshairPos;
    float speed = 2.0f;
    Texture2D playerSprite;
    Camera2D playerCamera = { 0 };
    int playerTile = 0;
    bool alive = true;
    std::vector<Bullet> bullets;
    int goldCollected = 0;

    Player();
    void setSpawn(TileMap& tileMap, TileSet& tileSet);
    void move(TileMap& tileMap, TileSet& tileSet);
    void moveBullets();
    void bulletCollisions(TileMap& tileMap, TileSet& tileSet);
    void shoot();
    void draw();
    void mineBlock(TileMap& tileMap , TileSet& tileSet, float tileSize);
    void gatherGold(TileMap& tileMap);
    bool detectCollision(TileMap& tileMap, TileSet& tileSet, float x, float y);
};