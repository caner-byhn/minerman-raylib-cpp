#include "raylib.h"
#include "player.h"
#include "tileRenderer.h"

struct Game {
    Player player;
    TileSet tileSet;
    TileMap tileMap;

    Game();
    void update();
    void draw();
};