#ifndef RAYCASTER_H
#define RAYCASTER_H
#include <raylib.h>
#include <math.h>
#include "player.h"
#include "game.h"

void drawWallSlice(float wall_height, int x );
void castRays(Player *pl);


#endif
