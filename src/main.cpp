#include <iostream>
#include "raylib.h"
#include "player.h"
#include "tileRenderer.h"


int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "minerman");
    SetTargetFPS(60);
    HideCursor();

    Player player;
    TileSet tileSet;
    TileMap t_map(tileSet);

    player.setSpawn(t_map, tileSet);

    bool grid = false;
    bool colliding = false;

    while (!WindowShouldClose()) {

        player.move(t_map, tileSet);
        player.gatherGold(t_map);
        colliding = detectCollisionDebug(player, t_map, tileSet);

        if (IsKeyPressed(KEY_LEFT_ALT))
            grid = !grid;

        BeginDrawing();
            ClearBackground(BLACK);

            BeginMode2D(player.playerCamera);
                t_map.drawTileMap(tileSet);
                player.draw();

            EndMode2D();

            DrawRectangleLines(0, 0, 220, 60, RED);
            if (colliding) {
                DrawText("Colliding: TRUE", 15, 7.5f, 20, RED);
            }
            else {
                DrawText("Colliding: FALSE", 15, 7.5f, 20, RED);
            }
            DrawText(TextFormat("Current Tile: %i", player.playerTile), 15, 30, 20, RED);

        EndDrawing();
    }
}