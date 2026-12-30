#include "raylib.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define WINDOW_TITLE "Scenary"
#define FPS 60

#define COUNT_STARS 60
#define COUNT_WAVES 16

#define SPEED_WAVE 8
#define SPEED_GLOWING 4

typedef struct
{
    Vector2 position;
} Star;

void DrawOcean(Color color_ocean, Color color_waves, float time)
{

    DrawRectangle(0, ((int)(SCREEN_HEIGHT / 2) + 100) + sinf(time * SPEED_WAVE) * 2.f, SCREEN_WIDTH,
                  SCREEN_HEIGHT, color_ocean);

    for (int8_t i = 0; i < COUNT_WAVES; i++)
    {
        int16_t base_y = (SCREEN_HEIGHT / 2) + 120 + i * 26;
        int16_t y = base_y + sinf(time * SPEED_WAVE + i) * 4.f;

        DrawLine(0, y + 8, SCREEN_WIDTH, y, color_waves);
    }
}

void DrawSky(float time, Star *stars, Star *stars_ocean)
{
    for (int8_t i = 0; i < COUNT_STARS; i++)
    {
        // I don't understand math, but I know that sinf returns -1 ~ 1
        // 1.8f is like a threshold (if I understand it correctly)
        // so 1.8 + 1 = 2.8 or 1.8 - 1 = 0.8
        // It means that my radius it's in between 0.8 ~ 2.8
        float radius = 1.8f + sinf(time * SPEED_GLOWING + i);

        printf("star %d: radius = %.2f\n", i, radius);

        DrawCircleV(stars[i].position, radius, RAYWHITE);
        DrawCircleV(stars_ocean[i].position, radius, RAYWHITE);
    }
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(FPS);

    Color d_purple = {35, 30, 80, 255};
    Color l_purple = {50, 48, 79, 150};
    Color l_white = {255, 255, 255, 50};

    Star stars[COUNT_STARS];
    Star stars_ocean[COUNT_STARS];

    for (int8_t i = 0; i < COUNT_STARS; i++)
    {
        stars[i] = (Star){{GetRandomValue(0, SCREEN_WIDTH), GetRandomValue(0, SCREEN_HEIGHT / 2)}};
        stars_ocean[i] =
            (Star){{stars[i].position.x, ((stars[i].position.y + (int)(SCREEN_HEIGHT / 2))) + 110}};
    }

    while (!WindowShouldClose())
    {
        float time = GetTime();

        BeginDrawing();
        ClearBackground(d_purple);
        DrawSky(time, stars, stars_ocean);
        DrawOcean(l_purple, l_white, time);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
