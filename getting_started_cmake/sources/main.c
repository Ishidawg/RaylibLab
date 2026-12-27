#include "raylib.h"
#include <stdint.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define WINDOW_TITLE "Getting Started"
#define FPS 60
#define SPEED 4

typedef struct {
	Texture2D image;
	uint16_t x;
	uint16_t y;
	int8_t dx;
	int8_t dy;
} Player;

// todo: see something about uint16_t from stdint
void movement_player(Player *player) {

	if (player->x >= SCREEN_WIDTH - player->image.width) {
		player->dx = -1;
	}
	if (player->x <= 1 ){
		player->dx = 1;
	}
	if (player->y >= SCREEN_HEIGHT - player->image.height) {
		player->dy = -1;
	}
	if (player->y <= 1 ){
		player->dy = 1;
	}

	if (player->dx != 0 && player->dy != 0) {
		player->x += SPEED / 2 * player->dx;
		player->y += SPEED / 2 * player->dy;
	}
}

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
  SetTargetFPS(FPS);

  Player player = {
	  LoadTexture(ASSETS_PATH "cmake.png"),
	  SCREEN_WIDTH / 2,
	  SCREEN_HEIGHT / 2,
	  1,
	  1,
  };

  while (!WindowShouldClose()) {
    BeginDrawing();

    ClearBackground(SKYBLUE);
    movement_player(&player);
    DrawTexture(player.image, player.x, player.y, WHITE);

    EndDrawing();
  }

  CloseWindow();

  return 0;
}
