#include "raylib.h"
#include "player.h"
#include "tileRenderer.h"
#include "game.h"

Game::Game() : tileMap(tileSet) {
    player.setSpawn(tileMap, tileSet);
}

void Game::update() {
    player.move(tileMap, tileSet);
}

void Game::draw() {
    tileMap.drawTileMap(tileSet);
    player.draw();

    DrawText("Use WASD to move.", 10, 10, 30, WHITE);
}