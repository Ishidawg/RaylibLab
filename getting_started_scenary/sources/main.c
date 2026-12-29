#include "raylib.h"
#include <stdint.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define WINDOW_TITLE "Scenary"
#define FPS 60

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
  SetTargetFPS(FPS);

  typedef struct {
    Vector2 position;
    float radius;
  } Star;

  Vector2 star_pos[30];

  for (int i = 0; i < 30; i++) {
    star_pos[i] = (Vector2){GetRandomValue(0, SCREEN_WIDTH),
                            GetRandomValue(0, SCREEN_HEIGHT)};
  }

  while (!WindowShouldClose()) {
    BeginDrawing();

    ClearBackground(WHITE);

    for (int pos = 0; pos <= 30; pos++) {
      DrawCircleV(star_pos[pos], 1.4f, BLACK);
    }

    EndDrawing();
  }

  CloseWindow();

  return 0;
}
