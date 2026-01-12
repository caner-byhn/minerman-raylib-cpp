#include "raylib.h"
#include "player.h"
#include "tileRenderer.h"
#include "game.h"

Game::Game() : tileMap(tileSet) {
    player.setSpawn(tileMap, tileSet);
}

void Game::update() {
    player.move(tileMap, tileSet);
    player.moveBullets();
    player.shoot();
    player.gatherGold(tileMap);
    player.bulletCollisions(tileMap, tileSet);

    for (Enemy& enemy : tileMap.enemies) {
        enemy.chase(player, tileMap, tileSet);
    }

    if (IsKeyPressed(KEY_R)) {
        state = GameState::RESTART;
    }
}

void Game::draw() {
    tileMap.drawTileMap(tileSet);
    player.draw();
}

void Game::drawControls() {
    DrawText("Use WASD to move", 10, 10, 30, WHITE);
    DrawText("Use LMB to break tiles", 10, 40, 30, WHITE);
    DrawText("'R' to restart game", 10, 70, 30, WHITE);
    DrawText("ESC to quit game", 10, 100, 30, WHITE);
    DrawText(TextFormat("Gold: %i", player.goldCollected), 10, 550, 40, WHITE);
}