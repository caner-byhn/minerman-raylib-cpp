#include "raylib.h"
#include "player.h"
#include "tileRenderer.h"
#include "game.h"

Game::Game() : tileMap(tileSet) {
    player.setSpawn(tileMap, tileSet);
}

void Game::reset() {
    tileMap = TileMap(tileSet);
    player = Player();
    player.setSpawn(tileMap, tileSet);
    state = GameState::ONGOING;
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

    if (!player.alive) {
        state = GameState::DEAD;
    }

    if (player.goldCollected == tileMap.goldAmount) {
        state = GameState::WIN;
    }
}

void Game::restart() {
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
    DrawText("Use RMB to shoot", 10, 70, 30, WHITE);
    DrawText("'R' to restart game", 10, 100, 30, WHITE);
    DrawText("ESC to quit game", 10, 130, 30, WHITE);
    DrawText(TextFormat("Gold: %i", player.goldCollected), 10, 550, 40, WHITE);

    if (state == GameState::DEAD) {
        DrawText("GAME OVER", 300, 250, 50, WHITE);
    }
    else if (state == GameState::WIN) {
        DrawText("VICTORY", 320, 250, 50, WHITE);
    }
}