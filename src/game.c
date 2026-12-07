#include "game.h"
#include "hud.h"
#include "player.h"
#include "raycaster.h"
#include <raylib.h>
#include <stdlib.h>
#include "renderer.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

static Player pl;
static Renderer r;


void updateDrawFrame(void) {
  BeginDrawing();
  ClearBackground(BLACK);
  clearFrameBuffer(&r, DARKGRAY, GRAY);
  castFloorCeiling(&pl, &r);
  castRays(&pl,&r);
  presentFrameBuffer(&r);
  movePlayer2(&pl);
  drawHud(&pl);
  EndDrawing();
}

int main(void) {

  InitWindow(SCREEN_W, SCREEN_H, "mini jeu - basic window");
  initRenderer(&r, SCREEN_W, SCREEN_H);
  initPlayer(&pl);

#if defined(PLATFORM_WEB)
  /* 0 = laisse la navigauteur gérer les fps
   * 1 = simule boucle infinie
   */

  emscripten_set_main_loop(updateDrawFrame, 0, 1);
#else
  SetTargetFPS(60);
  while (!WindowShouldClose()) {
    updateDrawFrame();
  }
#endif
freeRenderer(&r);

  CloseWindow();
  return EXIT_SUCCESS;
}
