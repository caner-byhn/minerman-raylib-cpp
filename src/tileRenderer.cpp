#include <iostream>
#include <math.h>
#include <m_utils.h>
#include "raylib.h"
#include "tileRenderer.h"
#include "enemy.h"


TileMap::TileMap(TileSet& tileSet , int size, int w): size(size), width(w){
    height = size / width;
    tiles.resize(size);

    float scale = 0.16f;

    for (int i = 0; i < size; i++) {
        int x = i % width;
        int y = i / width;

        float n = perlin({x*scale, y*scale});

        if (n < -0.2f) {
            tiles[i].t_type = tileType::EMPTY;
            emptyTilesIdx.push_back(i);
        }
        else if (n < 0.3f)
            tiles[i].t_type = tileType::DIRT;
        else
            tiles[i].t_type = tileType::STONE;
    }

    for (int i = 0; i < goldAmount; i++) {
        Gold newGold(*this, tileSet);
        golds.push_back(newGold);
    }

    for (int i = 0; i < enemyAmount; i++) {
        Enemy newEnemy(*this, tileSet);
        enemies.push_back(newEnemy);
    }
}

void TileMap::drawTileMap(TileSet& tileSet) {
    float tileSize = tileSet.textures[1].width;

    for (int i = 0; i < size; i++) {
        int x = i % width;
        int y = i / width;
        Vector2 position = {(float)(x*tileSize), (float)(y*tileSize)};

        if (tiles[i].t_type == tileType::EMPTY) {
            continue;
        }
        else if (tiles[i].t_type == tileType::DIRT) {
            DrawTextureEx(tileSet.textures[(int)tileType::DIRT], position, 0.f, 1.f, WHITE);
        }
        else {
            DrawTextureEx(tileSet.textures[(int)tileType::STONE], position, 0.f, 1.f, WHITE);
        }
    }

    for (int x = -tileSize; x < width * tileSize; x += tileSize) {
        float y = -tileSize;
        
        DrawTextureEx(tileSet.textures[(int)tileType::STONE], {(float)x, y}, 0.f, 1.f, WHITE);
    }

    for (int x = -tileSize; x < width * tileSize; x += tileSize) {
        float y = tileSize*height;
        
        DrawTextureEx(tileSet.textures[(int)tileType::STONE], {(float)x, y}, 0.f, 1.f, WHITE);
    }

    for (int y = 0; y < (height * tileSize); y += tileSize) {
        DrawTextureEx(tileSet.textures[(int)tileType::STONE], {-tileSize, (float)y}, 0.f, 1.f, WHITE);
    }

    for (int y = -tileSize; y < (height * tileSize + tileSize); y += tileSize) {
        float x = tileSize * width;

        DrawTextureEx(tileSet.textures[(int)tileType::STONE], {x, (float)y}, 0.f, 1.f, WHITE);
    }

    for (Gold& gold : golds) {
        if (!gold.collected) {
            DrawRectanglePro(
                gold.rect,
                {gold.size * 0.5f, gold.size * 0.5f},
                45.0f,
                GOLD
            );
        }
    }

    for (Enemy& enemy : enemies) {
        DrawTextureEx(enemy.sprite, enemy.pos, 0.f, 0.5f, WHITE);
    }
}

TileSet::TileSet() {
    load();
}

TileSet::~TileSet() {
    for (auto& t : textures) {
        UnloadTexture(t);
    }
}

void TileSet::load() {
    textures[(int)tileType::EMPTY] = LoadTexture("../assets/empty.png");
    textures[(int)tileType::DIRT] = LoadTexture("../assets/dirt.png");
    textures[(int)tileType::STONE] = LoadTexture("../assets/stone.png");
}

Gold::Gold(TileMap& tileMap, TileSet& tileSet) {
    float tileSize = tileSet.textures[0].width;
    int rndTile = randomInt(0, tileMap.emptyTilesIdx.size());

    float x = (tileMap.emptyTilesIdx[rndTile] % tileMap.width) * tileSize + size * 1.5f;
    float y = (tileMap.emptyTilesIdx[rndTile] / tileMap.width) * tileSize + size * 1.5f;
    
    pos = {x,y};

    rect = {
        pos.x,
        pos.y,
        size,
        size
    };
}

void activateGrid(int width, int height, float blockSize) {
    int blockSizeInt = static_cast<int>(blockSize);

    for (int i = blockSizeInt; i < width; i += blockSizeInt) {
        DrawLine(i, 0, i, height, LIGHTGRAY);
    }

    for (int i = blockSizeInt; i < height; i += blockSizeInt) {
        DrawLine(0, i, width, i, LIGHTGRAY);
    }
}

Vector2 randomGradient(int ix, int iy) {
    const unsigned w = 8 * sizeof(unsigned);
    const unsigned s = w / 2;
    unsigned a = ix, b = iy;
    a *= 3284157443;

    b ^= a << s | a >> w - s;
    b *= 1911520717;

    a ^= b << s | b >> w - s;
    a *= 2048419325;
    float random = a * (3.14159265 / ~(~0u >> 1));

    Vector2 v;
    v.x = sin(random);
    v.y = cos(random);

    return v;
}

float dotGridGradient(int ix, int iy, float x, float y) {
    Vector2 gradient = randomGradient(ix, iy);

    float dx = x - (float)ix;
    float dy = y - (float)iy;

    return (dx * gradient.x + dy * gradient.y);
}

float interpolate(float a0, float a1, float w) {
    return (a1 - a0) * (3.0 - w * 2.0) * w * w + a0;
}

float perlin(Vector2 vec) {
    int x0 = (int)vec.x;
    int y0 = (int)vec.y;
    int x1 = x0 + 1;
    int y1 = y0 + 1;

    float sx = vec.x - (float)x0;
    float sy = vec.y - (float)y0;

    float n0 = dotGridGradient(x0, y0, vec.x, vec.y);
    float n1 = dotGridGradient(x1, y0, vec.x, vec.y);
    float ix0 = interpolate(n0, n1, sx);

    n0 = dotGridGradient(x0, y1, vec.x, vec.y);
    n1 = dotGridGradient(x1, y1, vec.x, vec.y);
    float ix1 = interpolate(n0, n1, sx);

    float value = interpolate(ix0, ix1, sy);

    return value;
}