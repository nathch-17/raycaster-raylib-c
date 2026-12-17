#ifndef RAYCASTER_H
#define RAYCASTER_H
#include "game.h"
#include "map.h"
#include "player.h"
#include "renderer.h"
#include <math.h>
#include <raylib.h>

typedef struct {
  float rawDist;
  float perpDist;
  float wallX;
  int side; // 0 = face verticale (X), 1 = face horizontale (Y)
  int hit;  // 1 si mur touché, 0 si hors-map
} RayHit;

void drawWallSlice(float wall_height, int x);
void castRays(Player *pl, Renderer *r, const Map *map);
void castFloorCeiling(Player *pl, Renderer *r);

#endif
