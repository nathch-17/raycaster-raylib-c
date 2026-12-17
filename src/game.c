#include "game.h"
#include "hud.h"
#include "map.h"
#include "player.h"
#include "raycaster.h"
#include "renderer.h"
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

static Player pl;
static Renderer r;
static Map currentMap;

void updateDrawFrame(void) {
  BeginDrawing();
  ClearBackground(BLACK);
  clearFrameBuffer(&r, DARKGRAY, GRAY);
  castFloorCeiling(&pl, &r);
  castRays(&pl, &r, &currentMap);
  presentFrameBuffer(&r);
  movePlayer2(&pl, &currentMap);
  drawHud(&pl, &currentMap);
  EndDrawing();
}

int main(void) {
  if (!loadMapText(&currentMap, "assets/maps/level1.map")) {
    fprintf(stderr, "Erreur: impossible de charger assets/maps/level1.map\n");
    return EXIT_FAILURE;
  }

  InitWindow(SCREEN_W, SCREEN_H, "mini jeu - basic window");
  if (!initRenderer(&r, SCREEN_W, SCREEN_H)) {
    freeMap(&currentMap);
    CloseWindow();
    return EXIT_FAILURE;
  }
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
  freeMap(&currentMap);

  CloseWindow();
  return EXIT_SUCCESS;
}
