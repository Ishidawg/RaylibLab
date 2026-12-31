#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define WINDOW_TITLE "Platforming"
#define FPS 60

#define SPEED_WALK 150.f
#define SPEED_RUN 300.f
#define SPEED_BREAK 125.f
#define JUMP_HEIGHT 100.0f
#define TIME_TO_APEX 0.6f
#define GRAVITY ((2.0f * JUMP_HEIGHT) / (TIME_TO_APEX * TIME_TO_APEX))
#define JUMP_VELOCITY (GRAVITY * TIME_TO_APEX)
#define KNOCKBACK_FORCE 1.5f
#define DOUBLE_JUMP 4.f

#define CENTER_X ((float)SCREEN_WIDTH / 2)
#define CENTER_Y ((float)SCREEN_HEIGHT / 2)

typedef struct
{
    int hp;
    Vector2 dir;
    Vector2 pos;
    Vector2 size;
    Vector2 vel;
    Color color;
    bool isGrounded;
    bool isInvincible;
    bool isDoubleJumping;
    bool isBouncing;
    double timerInvincible;
    double timerBouncing;
} Player;

typedef struct
{
    int hp;
    Vector2 dir;
    Vector2 pos;
    Vector2 size;
    Vector2 vel;
    Color color;
    bool isGrounded;
} Enemy;

Rectangle rect_player(Player *player)
{
    return (Rectangle){player->pos.x, player->pos.y, player->size.x, player->size.y};
}

Rectangle rect_enemy(Enemy *enemy)
{
    return (Rectangle){enemy->pos.x, enemy->pos.y, enemy->size.x, enemy->size.y};
}

Rectangle rect_floor(void) { return (Rectangle){0, 680, SCREEN_WIDTH, 40}; }

void player_movement(Player *player, float dt)
{

    float current_speed = IsKeyDown(KEY_LEFT_SHIFT) ? SPEED_RUN : SPEED_WALK;

    if (IsKeyDown(KEY_A) && !player->isBouncing)
    {
        player->dir.x = -1;
    }
    else if (IsKeyDown(KEY_D) && !player->isBouncing)
    {
        player->dir.x = 1;
    }
    else
    {
        player->dir.x = 0;
    }

    if (player->dir.x != 0)
    {
        player->vel.x = current_speed * player->dir.x;
    }
    else
    {
        if (player->vel.x > 0)
        {
            player->vel.x -= SPEED_BREAK * dt;
        }
        else if (player->vel.x < 0)
        {
            player->vel.x += SPEED_BREAK * dt;
        }
        else
        {
            player->vel.x = 0;
        }
    }

    player->pos.x += player->vel.x * dt;
    player->pos.y += player->vel.y * dt;

    if (IsKeyPressed(KEY_SPACE))
    {
        if (player->isGrounded)
        {
            player->vel.y = -JUMP_VELOCITY;
            player->isGrounded = false;
        }
        else if (!player->isGrounded && !player->isDoubleJumping)
        {
            player->vel.y = -JUMP_VELOCITY + DOUBLE_JUMP;
            player->isDoubleJumping = true;
        }
    }

    if (CheckCollisionRecs(rect_player(player), rect_floor()))
    {
        player->isGrounded = true;
        player->isDoubleJumping = false;
        player->pos.y = 680 - player->size.y;
    }
    else
    {
        player->vel.y += GRAVITY * dt;
        player->isGrounded = false;
    }
}

void update_enemy(Enemy *enemy, float dt)
{
    enemy->pos.x += enemy->vel.x * dt;
    enemy->pos.y += enemy->vel.y * dt;

    if (CheckCollisionRecs(rect_enemy(enemy), rect_floor()))
    {
        enemy->isGrounded = true;
        enemy->pos.y = 680 - enemy->size.y;
    }
    else
    {
        enemy->vel.y += GRAVITY * dt;
        enemy->isGrounded = false;
    }

    if (enemy->pos.x <= 0)
    {
        enemy->dir.x = 1;
    }
    else if (enemy->pos.x >= SCREEN_WIDTH - enemy->size.x)
    {
        enemy->dir.x = -1;
    }

    enemy->vel.x = SPEED_RUN * enemy->dir.x;
}

void handle_collision(Player *player, Enemy *enemy)
{
    if (CheckCollisionRecs(rect_player(player), rect_enemy(enemy)))
    {
        player->vel.x = (SPEED_RUN * enemy->dir.x) * KNOCKBACK_FORCE;
        player->vel.y = -JUMP_VELOCITY;

        if (!player->isInvincible)
        {
            player->isInvincible = true;
            player->hp--;
            player->timerInvincible = GetTime();
        }
    }

    player->color = player->isInvincible ? YELLOW : WHITE;

    if ((GetTime() - player->timerInvincible) > 2.0f)
    {
        player->isInvincible = false;
        player->timerInvincible = 0.0f;
    }
}

void handle_boundaries(Player *player)
{
    if (player->isInvincible)
    {
        if (player->pos.x <= 0 || player->pos.x >= SCREEN_WIDTH - player->size.x)
        {
            player->dir.x = 0;
            player->isBouncing = true;
            player->timerBouncing = GetTime();
            player->vel.x = -player->vel.x * KNOCKBACK_FORCE;
        }
    }

    if (!player->isInvincible)
    {
        if (player->pos.x <= 0)
        {
            player->pos.x = 0;
        }
        else if (player->pos.x >= SCREEN_WIDTH - player->size.x)
        {
            player->pos.x = SCREEN_WIDTH - player->size.x;
        }
    }

    if ((GetTime() - player->timerBouncing) > 0.5f)
    {
        player->isBouncing = false;
        player->timerBouncing = 0.0f;
    }
}

void handle_hud(Player *player)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, 40, DARKPURPLE);
    DrawText(TextFormat("HP: %d", player->hp), 40, 5, 32, WHITE);
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(FPS);

    // ***INIT***
    Player player = {.hp = 3,
                     .dir = {1, 0},
                     .pos = {CENTER_X, CENTER_Y},
                     .size = {40, 40},
                     .vel = {0, 0},
                     .color = WHITE,
                     .isGrounded = false,
                     .isInvincible = false,
                     .isBouncing = false,
                     .timerInvincible = 0.0f,
                     .timerBouncing = 0.0f

    };

    Enemy enemy = {.hp = 3,
                   .dir = {1, 0},
                   .pos = {CENTER_X + 80.f, CENTER_Y},
                   .size = {40, 40},
                   .vel = {0, 0},
                   .color = RED};

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // ***Update**
        player_movement(&player, dt);
        update_enemy(&enemy, dt);
        handle_collision(&player, &enemy);
        handle_boundaries(&player);

        // ***Draw***
        BeginDrawing();
        ClearBackground(BLUE);
        DrawRectangleRec(rect_player(&player), player.color);
        DrawRectangleRec(rect_enemy(&enemy), enemy.color);
        DrawRectangleRec(rect_floor(), GREEN);
        handle_hud(&player);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
