#include <iostream>
#include "math.h"
#include "raylib.h"
#include "player.h"


Player::Player(): pos({0, 350}), crosshairPos({0,0}) ,speed(125.0f) {
    playerSprite = LoadTexture("../assets/player.png");
    playerCamera.target = {pos.x + playerSprite.width, pos.y + playerSprite.height};
    playerCamera.offset = {GetScreenWidth() / 2.f, GetScreenHeight() / 2.f};
    playerCamera.zoom = 1.0f;
    playerCamera.rotation = 0.0f;
}

void Player::move() {
    playerCamera.zoom = expf(logf(playerCamera.zoom) + ((float)GetMouseWheelMove()*0.1f));
    crosshairPos = GetMousePosition();

    crosshairPos.x += playerCamera.target.x;
    crosshairPos.y += playerCamera.target.y;

    if (IsKeyPressed(KEY_R))
    {
        playerCamera.zoom = 1.0f;
        playerCamera.rotation = 0.0f;
    }

    if (playerCamera.zoom > 3.0f) playerCamera.zoom = 3.0f;
    else if (playerCamera.zoom < 0.1f) playerCamera.zoom = 0.1f;

    if (IsKeyDown(KEY_A))
        pos.x -= speed*GetFrameTime();
    
    if (IsKeyDown(KEY_D))
        pos.x += speed*GetFrameTime();

    if (IsKeyDown(KEY_W))
        pos.y -= speed*GetFrameTime();
    
    if (IsKeyDown(KEY_S))
        pos.y += speed*GetFrameTime();
}

void Player::draw() {
    playerCamera.target = {pos.x + playerSprite.width, pos.y + playerSprite.height};
    DrawTextureEx(playerSprite, pos, 0.0f, 0.5f, WHITE);

    DrawCircleLines(crosshairPos.x, crosshairPos.y, 5.f, WHITE);
}

bool Player::detectCollision(TileMap& tileMap, TileSet& tileSet) {
    float tileSize = tileSet.textures[0].width;
    float playerSize = playerSprite.width * 0.5f;

    if (pos.x + playerSize > tileSize * tileMap.width) {
        pos.x = tileSize * tileMap.width - playerSize;
    }
    if (pos.x < 0) {
        pos.x = 0;
    } 
    if (pos.y + playerSize > tileSize * tileMap.height) {
        pos.y = tileSize * tileMap.height - playerSize;
    }
    if (pos.y < 0) {
        pos.y = 0;
    }

    int playerTileX = (pos.x + playerSize / 2) / tileSize;
    int playerTileY = (pos.y + playerSize / 2) / tileSize;

    playerTile = playerTileX + playerTileY * tileMap.width;
    
    if (tileMap.tiles[playerTile].t_type != tileType::EMPTY) {
        return true;
    }

    return false;
}