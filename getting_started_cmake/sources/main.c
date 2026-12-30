#include "raylib.h"
#include <stdint.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define WINDOW_TITLE "Getting Started (Cmake)"
#define FPS 60
#define SPEED 4

typedef struct
{
    Texture2D image;
    Vector2 pos;
    Vector2 dir;
} Player;

void movement_player(Player *player)
{

    if (player->pos.x >= SCREEN_WIDTH - player->image.width)
    {
        player->dir.x = -1;
    }
    if (player->pos.x <= 1)
    {
        player->dir.x = 1;
    }
    if (player->pos.y >= SCREEN_HEIGHT - player->image.height)
    {
        player->dir.y = -1;
    }
    if (player->pos.y <= 1)
    {
        player->dir.y = 1;
    }

    if (player->dir.x != 0 && player->dir.y != 0)
    {
        player->pos.x += (float)SPEED / 2 * player->dir.x;
        player->pos.y += (float)SPEED / 2 * player->dir.y;
    }
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(FPS);

    Player player = {
        LoadTexture(ASSETS_PATH "cmake.png"),
        (float)SCREEN_WIDTH / 2,
        (float)SCREEN_HEIGHT / 2,
        1,
        1,
    };

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(SKYBLUE);
        movement_player(&player);
        DrawTexture(player.image, player.pos.x, player.pos.y, WHITE);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
