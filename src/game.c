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
static Renderer renderer;


void updateDrawFrame(void) {
  BeginDrawing();
  ClearBackground(BLACK);
  clearFrameBuffer(&renderer, DARKGRAY, GRAY);
  presentFrameBuffer(&renderer);
  castRays(&pl);
  movePlayer2(&pl);
  drawHud(&pl);
  EndDrawing();
}

int main(void) {

  InitWindow(SCREEN_W, SCREEN_H, "mini jeu - basic window");
  initRenderer(&renderer, SCREEN_W, SCREEN_H);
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
freeRenderer(&renderer);

  CloseWindow();
  return EXIT_SUCCESS;
}
