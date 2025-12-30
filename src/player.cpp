#include <iostream>
#include "raylib.h"
#include "player.h"


Player::Player(): pos({0, 350}), crosshairPos({0,0}) ,speed(125.0f) {}


void Player::move() {
    crosshairPos = GetMousePosition();

    if (IsKeyDown(KEY_A))
        pos.x -= speed*GetFrameTime();
    
    if (IsKeyDown(KEY_D))
        pos.x += speed*GetFrameTime();

    if (IsKeyDown(KEY_W))
        pos.y -= speed*GetFrameTime();
    
    if (IsKeyDown(KEY_S))
        pos.y += speed*GetFrameTime();
}

void Player::draw() {
    DrawRectangle(pos.x, pos.y, 30, 30, RED);

    DrawCircleLines(crosshairPos.x, crosshairPos.y, 5.f, WHITE);
}