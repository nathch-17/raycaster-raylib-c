#ifndef RAYCASTER_H
#define RAYCASTER_H
#include <raylib.h>
#include <math.h>
#include "player.h"
#include "game.h"
#include "renderer.h"

typedef struct {
    float rawDist;
    float perpDist;
    float wallX;
    int side;      // 0 = face verticale (X), 1 = face horizontale (Y)
    int hit;       // 1 si mur touché, 0 si hors-map
} RayHit;


void drawWallSlice(float wall_height, int x );
void castRays(Player *pl, Renderer *r);
void castFloorCeiling(Player * pl, Renderer *r);


#endif
