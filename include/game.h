#pragma once

#include "raylib.h"
#include "tileRenderer.h"
#include "player.h"

enum class GameState {
    ONGOING,
    WIN,
    DEAD,
    RESTART
};

struct Game {
    Player player;
    TileSet tileSet;
    TileMap tileMap;
    GameState state = GameState::ONGOING;

    Game();
    void update();
    void restart();
    void draw();
    void drawControls();
    void reset();
};