#include <iostream>
#include "raylib.h"
#include "player.h"
#include "tileRenderer.h"


int main() {
    const int screenWidth = 1200;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "minerman");
    SetTargetFPS(60);
    HideCursor();

    Player player;

    bool grid = false;

    while (!WindowShouldClose()) {

        player.move();

        if (IsKeyPressed(KEY_LEFT_ALT))
            grid = !grid;

        BeginDrawing();
            ClearBackground(BLACK);

            player.draw();

        EndDrawing();
    }
}