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

void Enemy::chase(Player& player) {
float playerSize = player.playerSprite.width * 0.5f;
    
    float dx = player.pos.x + (playerSize * 0.5f) - (pos.x + (size * 0.5f));
    float dy = player.pos.y + (playerSize * 0.5f) - (pos.y + (size * 0.5f));

    if (fabs(dx) < aggroRange && 
        fabs(dy) < aggroRange &&
        dx != 0 &&
        dy != 0) {
        
        if (dx < 0) {
            pos.x -= speed * GetFrameTime();
        }
        else {
            pos.x += speed * GetFrameTime();
        }

        if(dy < 0) {
            pos.y -= speed * GetFrameTime();
        }
        else {
            pos.y += speed * GetFrameTime();
        }
    }
}