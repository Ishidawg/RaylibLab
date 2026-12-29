#include "raylib.h"
#include <stdint.h>

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define WINDOW_TITLE "Scenary"
#define FPS 5

#define STARS_COUNT 60
#define WAVE_COUNT 20

void DrawOcean(Color ocean, Color waves) {
  DrawRectangle(0, (SCREEN_HEIGHT / 2) + 100, SCREEN_WIDTH, SCREEN_HEIGHT,
                ocean);

  for (int i = 0; i < WAVE_COUNT; i++) {
    DrawLine(0, (SCREEN_HEIGHT / 2) + (GetRandomValue(0, 200) + 100),
             SCREEN_WIDTH, (SCREEN_HEIGHT / 2) + (GetRandomValue(0, 200) + 100),
             waves);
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
    BeginDrawing();

    ClearBackground(dark_purple);

    for (int i = 0; i < STARS_COUNT; i++) {
      DrawCircleV(stars[i].position, GetRandomValue(10, 40) / 10.f, RAYWHITE);
      DrawCircleV(stars_ocean[i].position, GetRandomValue(10, 40) / 10.f,
                  RAYWHITE);
    }

    DrawOcean(light_purple, light_white);

    EndDrawing();
  }

  CloseWindow();

  return 0;
}
