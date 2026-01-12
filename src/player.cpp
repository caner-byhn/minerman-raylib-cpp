#include <iostream>
#include <m_utils.h>
#include "math.h"
#include "raylib.h"
#include "tileRenderer.h"
#include "player.h"


Player::Player(): pos({0, 350}), crosshairPos({0,0}) ,speed(125.0f) {
    playerSprite = LoadTexture("../assets/player.png");
    playerCamera.target = {pos.x + playerSprite.width, pos.y + playerSprite.height};
    playerCamera.offset = {GetScreenWidth() / 2.f, GetScreenHeight() / 2.f};
    playerCamera.zoom = 1.0f;
    playerCamera.rotation = 0.0f;
}

void Player::setSpawn(TileMap& tileMap, TileSet& tileSet) {
    float tileSize = tileSet.textures[0].width;
    float playerSize = playerSprite.width * 0.5f;

    std::cout << "Empty Tiles: " << tileMap.emptyTilesIdx.size() << "\n";

    int rndTile = randomInt(0, tileMap.emptyTilesIdx.size());

    float x = (tileMap.emptyTilesIdx[rndTile] % tileMap.width) * tileSize + playerSize * 0.5f;
    float y = (tileMap.emptyTilesIdx[rndTile] / tileMap.width) * tileSize + playerSize * 0.5f;
    
    pos = {x,y};
}

void Player::move(TileMap& tileMap, TileSet& tileSet) {
    float tileSize = tileSet.textures[0].width;
    float playerSize = playerSprite.width * 0.5f;
    float miningRange = 60.f;
    Vector2 predictedPos = pos;

    playerCamera.zoom = expf(logf(playerCamera.zoom) + ((float)GetMouseWheelMove()*0.1f));
    crosshairPos = GetScreenToWorld2D(GetMousePosition(), playerCamera);

    if (IsKeyPressed(KEY_R))
    {
        playerCamera.zoom = 1.0f;
        playerCamera.rotation = 0.0f;
    }

    if (playerCamera.zoom > 3.0f) playerCamera.zoom = 3.0f;
    else if (playerCamera.zoom < 0.1f) playerCamera.zoom = 0.1f;

    if (IsKeyDown(KEY_A))
        predictedPos.x -= speed*GetFrameTime();
    
    if (IsKeyDown(KEY_D))
        predictedPos.x += speed*GetFrameTime();

    if (IsKeyDown(KEY_W))
        predictedPos.y -= speed*GetFrameTime();
    
    if (IsKeyDown(KEY_S))
        predictedPos.y += speed*GetFrameTime();

    float dx = predictedPos.x - pos.x;
    float dy = predictedPos.y - pos.y;

    if (!detectCollision(tileMap, tileSet, predictedPos.x, pos.y)) {
        pos.x = predictedPos.x;
    }
    else {
        if (dx < 0) { // Moving left
            float clampX = (int)(predictedPos.x / tileSize) * tileSize + tileSize;
            pos.x = clampX;
        }
        else { // Moving right
            float clampX = (int)((predictedPos.x + playerSize) / tileSize) * tileSize - playerSize;
            pos.x = clampX;
        }
    }

    if (!detectCollision(tileMap, tileSet, pos.x, predictedPos.y)) {
        pos.y = predictedPos.y;
    }
    else {
        if (dy < 0) { // Moving up
            float clampY = (int)(predictedPos.y / tileSize) * tileSize + tileSize;
            pos.y = clampY;
        }
        else { // Moving down
            float clampY = (int)((predictedPos.y + playerSize) / tileSize) * tileSize - playerSize;
            pos.y = clampY;
        }
    }

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && hypotenus(*this) <= miningRange) {
        mineBlock(tileMap, tileSet, tileSize);
    }
    
    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_SPACE)) {
        std::cout << "Teleport::\n";
        pos = crosshairPos;
    }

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
}

void Player::shoot() {
    float playerSize = playerSprite.width * 0.5f;

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        Bullet newBullet;
        newBullet.pos = {pos.x + playerSize * 0.5f, pos.y + playerSize * 0.5f};

        float dx = crosshairPos.x - (pos.x + playerSize * 0.5f);
        float dy = crosshairPos.y - (pos.y + playerSize * 0.5f);

        float vLen = sqrt(dx*dx + dy*dy);

        if (vLen != 0) {
            newBullet.xVel = dx / vLen;
            newBullet.yVel = dy / vLen;
        }

        bullets.push_back(newBullet);
    }
}

void Bullet::move() {
    pos.x += xVel * speed * GetFrameTime();
    pos.y += yVel * speed * GetFrameTime();
}

void Bullet::draw() {
    DrawCircle(pos.x, pos.y, 3.f, GREEN);
}

void Player::moveBullets() {
    if (!bullets.empty()) {
        for (Bullet& bullet : bullets) {
            bullet.move();
        }
    }
}

void Player::bulletCollisions(TileMap& tileMap, TileSet& tileSet) {
    float tileSize = tileSet.textures[0].width;

    if (!bullets.empty()) {
        for (auto it = bullets.begin(); it != bullets.end(); ) {
            int bulletTileX = it->pos.x / tileSize;
            int bulletTileY = it->pos.y / tileSize;
            int bulletTile = bulletTileX + bulletTileY * tileMap.width;

            if (tileMap.tiles[bulletTile].t_type != tileType::EMPTY) {
                it = bullets.erase(it);
            }
            else if (it->pos.x < 0 ||
                     it->pos.x > tileMap.width * tileSize ||
                     it->pos.y < 0 ||
                     it->pos.y > tileMap.height * tileSize) {
                it = bullets.erase(it);
            }
            else {
                it++;
            }
        }
    }

    if (!bullets.empty() && !tileMap.enemies.empty()) {
        for (auto it = bullets.begin(); it != bullets.end(); ) {
            bool hit = false;
            int bulletTileX = it->pos.x / tileSize;
            int bulletTileY = it->pos.y / tileSize;
            int bulletTile = bulletTileX + bulletTileY * tileMap.width;

            for (auto itEnemy = tileMap.enemies.begin(); itEnemy != tileMap.enemies.end(); ) {
                if (it->pos.x > itEnemy->pos.x &&
                    it->pos.x < itEnemy->pos.x + itEnemy->size &&
                    it->pos.y > itEnemy->pos.y &&
                    it->pos.y < itEnemy->pos.y + itEnemy->size) 
                    {
                        itEnemy = tileMap.enemies.erase(itEnemy);
                        it = bullets.erase(it);
                        hit = true;
                        break;
                }
                else {
                    itEnemy++;
                }
            }
            if(!hit)
                it++;
        }
    }
}

void Player::gatherGold(TileMap& tileMap) {
    float playerSize = playerSprite.width * 0.5f;

    Vector2 playerCorners[2] = {{pos.x, pos.y},
                                {pos.x + playerSize, pos.y + playerSize}};
    
    for (Gold& gold : tileMap.golds) {
        Vector2 goldCenter = {gold.pos.x + gold.size * 0.5f, gold.pos.y + gold.size * 0.5f};

        if (goldCenter.x > playerCorners[0].x &&
            goldCenter.x < playerCorners[1].x &&
            goldCenter.y > playerCorners[0].y &&
            goldCenter.y < playerCorners[1].y &&
            gold.collected == false)
        {
            gold.collected = true;
            goldCollected++;
            std::cout << "Gathered gold at position: {" << gold.pos.x << "," << gold.pos.y << "}\n";
        }
    }
}

void Player::mineBlock(TileMap& tileMap ,TileSet& tileSet, float tileSize) {
    int crosshairTile = getCornerTile(crosshairPos, tileSize, tileMap.width);

    if (tileMap.tiles[crosshairTile].t_type == tileType::DIRT) {
        tileMap.tiles[crosshairTile].t_type = tileType::EMPTY;

        float targetTileX = (crosshairTile % tileMap.width) * tileSize;
        float targetTileY = (crosshairTile / tileMap.width) * tileSize;

        std::cout << "Dug dirt tile at position: {"
                  << targetTileX << "," << targetTileY
                  << "}" << "\n";
    }
}

void Player::draw() {
    playerCamera.target = {pos.x + playerSprite.width, pos.y + playerSprite.height};
    DrawTextureEx(playerSprite, pos, 0.0f, 0.5f, WHITE);
    DrawRectangleLines(pos.x, pos.y, playerSprite.width * 0.5f, playerSprite.height * 0.5f, RED);

    DrawCircleLines(crosshairPos.x, crosshairPos.y, 5.f, WHITE);

    if (!bullets.empty()) {
        for (Bullet& bullet : bullets) {
            bullet.draw();
        }
    }
}

bool Player::detectCollision(TileMap& tileMap, TileSet& tileSet, float x, float y) {
    float tileSize = tileSet.textures[0].width;
    float playerSize = playerSprite.width * 0.5f;
    float epsilon = 0.0001f;

    int playerTileX = (pos.x + playerSize / 2) / tileSize;
    int playerTileY = (pos.y + playerSize / 2) / tileSize;
    playerTile = playerTileX + playerTileY * tileMap.width;

    Vector2 corners[4] = {{x, y},
                          {x + playerSize - epsilon, y},
                          {x, y + playerSize - epsilon},
                          {x + playerSize - epsilon, y + playerSize - epsilon}};

    for (Enemy& enemy : tileMap.enemies) {
        if (enemy.pos.x > pos.x &&
            enemy.pos.x < pos.x + playerSize &&
            enemy.pos.y > pos.y &&
            enemy.pos.y < pos.y + playerSize) 
            {

            alive = false;
            }
    }

    for (Vector2 corner : corners) {
        int cornerTile = getCornerTile(corner, tileSize, tileMap.width);

        if (tileMap.tiles[cornerTile].t_type != tileType::EMPTY) {
            return true;
        }
    }

    return false;
}