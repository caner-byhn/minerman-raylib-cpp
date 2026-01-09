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


    while (!WindowShouldClose()) {

        Game game;

        while (!WindowShouldClose()) {

            if (game.state == GameState::RESTART) {
                break;
            }

            game.update();

                BeginDrawing();
                    ClearBackground(BLACK);
                        BeginMode2D(game.player.playerCamera);

                        game.draw();

                        EndMode2D();

                    game.drawControls();
                EndDrawing();
        }
    }
}