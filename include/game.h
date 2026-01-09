#include "raylib.h"
#include "player.h"
#include "tileRenderer.h"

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
    void draw();
    void drawControls();
};