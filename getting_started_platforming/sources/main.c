#include "raylib.h"
#include <stdbool.h>

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define WINDOW_TITLE "Platforming"
#define FPS 60

#define SPEED_PLAYER 100.f
#define JUMP_HEIGHT 50.0f
#define TIME_TO_APEX 0.4f
#define GRAVITY ((2.0f * JUMP_HEIGHT) / (TIME_TO_APEX * TIME_TO_APEX))
#define JUMP_VELOCITY (GRAVITY * TIME_TO_APEX)

typedef struct
{
    Vector2 pos;
    Vector2 size;
    Vector2 vel;
    Color color;
    bool isGrounded;
} Player;

Rectangle rect_player(Player *player)
{
    return (Rectangle){player->pos.x, player->pos.y, player->size.x, player->size.y};
}

Rectangle rect_floor(void) { return (Rectangle){0, 680, SCREEN_WIDTH, 40}; }

void player_movement(Player *player, float dt)
{

    if (CheckCollisionRecs(rect_player(player), rect_floor()))
    {
        player->isGrounded = true;
        player->pos.y = 680 - player->size.y;
    }
    else
    {
        player->vel.y += GRAVITY * dt;
        player->isGrounded = false;
    }

    player->pos.x += player->vel.x * dt;
    player->pos.y += player->vel.y * dt;

    if (IsKeyDown(KEY_A))
    {
        player->vel.x = -SPEED_PLAYER;
    }
    else if (IsKeyDown(KEY_D))
    {
        player->vel.x = SPEED_PLAYER;
    }
    else
    {
        player->vel.x = 0;
    }

    if (IsKeyPressed(KEY_SPACE) && player->isGrounded)
    {
        player->vel.y = -JUMP_VELOCITY;
        player->isGrounded = false;
    }
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(FPS);

    Player player = {(float)SCREEN_WIDTH / 2, (float)SCREEN_HEIGHT / 2, 40, 40, 0, 0, WHITE};

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // == Update ==
        player_movement(&player, dt);

        // == Draw ==
        BeginDrawing();
        ClearBackground(BLUE);
        DrawRectangleRec(rect_player(&player), player.color);
        DrawRectangleRec(rect_floor(), GREEN);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
