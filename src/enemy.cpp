#include <raylib.h>
#include <math.h>
#include "enemy.h"
#include "tileRenderer.h"
#include "m_utils.h"


Enemy::Enemy(TileMap& tileMap, TileSet& tileSet) {
    sprite = LoadTexture("../assets/enemy.png");
    size = sprite.width * 0.5f;

    float tileSize = tileSet.textures[0].width;
    int rndTile = randomInt(0, tileMap.emptyTilesIdx.size());

    float offset = (tileSize - size) * 0.5f;

    float x = (tileMap.emptyTilesIdx[rndTile] % tileMap.width) * tileSize + offset;
    float y = (tileMap.emptyTilesIdx[rndTile] / tileMap.width) * tileSize + offset;
    
    pos = {x,y};
}

void Enemy::chase(Player& player, TileMap& tileMap, TileSet& tileSet) {
    float playerSize = player.playerSprite.width * 0.5f;
    float tileSize = tileSet.textures[0].width;
    float dx = player.pos.x + (playerSize * 0.5f) - (pos.x + (size * 0.5f));
    float dy = player.pos.y + (playerSize * 0.5f) - (pos.y + (size * 0.5f));

    Vector2 predictedMovement = pos;

    if (fabs(dx) < aggroRange && 
        fabs(dy) < aggroRange) {
        
        if (dx < 0) {
            predictedMovement.x -= speed * GetFrameTime();
        }
        else {
            predictedMovement.x += speed * GetFrameTime();
        }

        if(dy < 0) {
            predictedMovement.y -= speed * GetFrameTime();
        }
        else {
            predictedMovement.y += speed * GetFrameTime();
        }
    }

    float pdx = predictedMovement.x - pos.x;
    float pdy = predictedMovement.y - pos.y;

    if (fabs(pdx) > fabs(dx)) {
        predictedMovement.x = pos.x + dx;
    }

    if (fabs(pdy) > fabs(dy)) {
        predictedMovement.y = pos.y + dy;
    }

    if (!isCollidingWall(tileMap, tileSet, predictedMovement.x, pos.y)) {
        pos.x = predictedMovement.x;
    }
    else {
        if (pdx < 0) { // Moving left
            float clampX = (int)(predictedMovement.x / tileSize) * tileSize + tileSize;
            pos.x = clampX;
        }
        else { // Moving right
            float clampX = (int)((predictedMovement.x + size) / tileSize) * tileSize - size;
            pos.x = clampX;
        }
    }

    if (!isCollidingWall(tileMap, tileSet, pos.x, predictedMovement.y)) {
        pos.y = predictedMovement.y;
    }
    else {
        if (pdy < 0) { // Moving up
            float clampY = (int)(predictedMovement.y / tileSize) * tileSize + tileSize;
            pos.y = clampY;
        }
        else { // Moving down
            float clampY = (int)((predictedMovement.y + size) / tileSize) * tileSize - size;
            pos.y = clampY;
        }
    }

    if (pos.x + size > tileSize * tileMap.width) {
        pos.x = tileSize * tileMap.width - size;
    }
    if (pos.x < 0) {
        pos.x = 0;
    } 
    if (pos.y + size > tileSize * tileMap.height) {
        pos.y = tileSize * tileMap.height - size;
    }
    if (pos.y < 0) {
        pos.y = 0;
    }
}

bool Enemy::isCollidingWall(TileMap& tileMap, TileSet& tileSet, float x, float y) {
    float tileSize = tileSet.textures[0].width;
    float epsilon = 0.0001f;

    int enemyTileX = (pos.x + size / 2) / tileSize;
    int enemyTileY = (pos.y + size / 2) / tileSize;
    int enemyTile = enemyTile + enemyTile * tileMap.width;

    Vector2 corners[4] = {{x, y},
                          {x + size - epsilon, y},
                          {x, y + size - epsilon},
                          {x + size - epsilon, y + size - epsilon}};

    for (Vector2 corner : corners) {
        int cornerTile = getCornerTile(corner, tileSize, tileMap.width);

        if (tileMap.tiles[cornerTile].t_type != tileType::EMPTY) {
            return true;
        }
    }

    return false;
}