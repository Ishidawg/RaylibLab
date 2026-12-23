#include "raylib.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define WINDOW_TITLE "Getting Started"
#define FPS 60
#define SPEED 4

// todo: see something about uint16_t from stdint
void movement_player(Texture2D *p, short int *x, short int *y) {
  if (IsKeyDown(KEY_A) && *x >= 0) {
    *x -= SPEED;
  } else if (IsKeyDown(KEY_D) && *x <= SCREEN_WIDTH - (*p).width) {

    *x += SPEED;
  } else if (IsKeyDown(KEY_S) && *y <= SCREEN_HEIGHT - (*p).height) {
    *y += SPEED;
  } else if (IsKeyDown(KEY_W) && *y >= 0) {
    *y -= SPEED;
  } else if (IsKeyDown(KEY_R)) {
    *x = SCREEN_WIDTH / 2 - (*p).width / 2;
    *y = SCREEN_HEIGHT / 2 - (*p).width / 2;
  }
}

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
  SetTargetFPS(FPS);

  Texture2D texture = LoadTexture(ASSETS_PATH "cmake.png");
  short int texture_x = SCREEN_WIDTH / 2 - texture.width / 2;
  short int texture_y = SCREEN_HEIGHT / 2 - texture.height / 2;

  while (!WindowShouldClose()) {
    BeginDrawing();

    ClearBackground(SKYBLUE);

    DrawText("R to Reset", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 40, MAROON);
    DrawTexture(texture, texture_x, texture_y, WHITE);
    movement_player(&texture, &texture_x, &texture_y);

    EndDrawing();
  }

  CloseWindow();

  return 0;
}
