#include "raylib.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define WINDOW_TITLE "Scenary"
#define FPS 60

#define STARS_COUNT 60
#define WAVE_COUNT 20

#define SPEED_WAVE .5f
#define SPEED_GLOWING 4

void DrawOcean(Color ocean, Color waves, float time) {
  DrawRectangle(0, (SCREEN_HEIGHT / 2) + 100, SCREEN_WIDTH, SCREEN_HEIGHT,
                ocean);

  for (int i = 0; i < WAVE_COUNT; i++) {
    int base_y = (SCREEN_HEIGHT / 2) + (GetRandomValue(0, 200) + 100) + i;
    int y = base_y + sinf(time * SPEED_WAVE + i) * 2.f;

    DrawLine(0, y, SCREEN_WIDTH, y, waves);
    // DrawLine(0, (SCREEN_HEIGHT / 2) + (GetRandomValue(0, 200) + 100),
    //          SCREEN_WIDTH, (SCREEN_HEIGHT / 2) + (GetRandomValue(0, 200) +
    //          100), waves);
  }
}

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
  SetTargetFPS(FPS);

  Color dark_purple = {35, 30, 80, 255};
  Color light_purple = {50, 48, 79, 250};
  Color light_white = {255, 255, 255, 10};

  typedef struct {
    Vector2 position;
  } Star;

  Star stars[STARS_COUNT];
  Star stars_ocean[STARS_COUNT];

  for (int i = 0; i < STARS_COUNT; i++) {
    stars[i] = (Star){{GetRandomValue(0, SCREEN_WIDTH),
                       GetRandomValue(0, SCREEN_HEIGHT / 2)}};
    stars_ocean[i] =
        (Star){{stars[i].position.x,
                ((stars[i].position.y + (SCREEN_HEIGHT / 2))) + 110}};
  }

  while (!WindowShouldClose()) {
    float time = GetTime();
    float dt = GetFrameTime();

    BeginDrawing();
    ClearBackground(dark_purple);

    for (int i = 0; i < STARS_COUNT; i++) {
      // I don't understand math, but I know that sinf returns -1 ~ 1
      // 1.8f is like a threshold (if I understand it correctly)
      // so 1.8 + 1 = 2.8 or 1.8 - 1 = 0.8
      // It means that my radius it's in between 0.8 ~ 2.8
      float radius = 1.8f + sinf(time * SPEED_GLOWING + i);

      printf("star %d: radius = %.2f\n", i, radius);

      DrawCircleV(stars[i].position, radius, RAYWHITE);
      DrawCircleV(stars_ocean[i].position, radius, RAYWHITE);
    }

    DrawOcean(light_purple, light_white, time);
    EndDrawing();
  }

  CloseWindow();

  return 0;
}
