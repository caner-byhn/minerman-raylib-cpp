#include <iostream>
#include "raylib.h"
#include "player.h"
#include "tileRenderer.h"
#include "game.h"


int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "minerman");
    SetTargetFPS(60);
    HideCursor();

    Game game;

    while (!WindowShouldClose()) {

        switch (game.state) {
            case GameState::ONGOING:
                game.update();
                game.restart();
                break;
            
            case GameState::DEAD:
                game.restart();
                break;
            
            case GameState::WIN:
                game.restart();
                break;
            
            case GameState::RESTART:
                game.reset();
                break;
            
            default:
                break;
        }

        BeginDrawing();
            ClearBackground(BLACK);
                BeginMode2D(game.player.playerCamera);

                game.draw();

                EndMode2D();

            game.drawControls();
        EndDrawing();
    }

}