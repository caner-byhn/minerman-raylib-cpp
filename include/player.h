#pragma once

struct Player {
    Vector2 pos;
    Vector2 crosshairPos;
    float speed = 2.0f;
    Texture2D playerSprite;

    Player();
    void move();
    void draw();
};