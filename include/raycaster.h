#include <raylib.h>
#include "player.h"

#ifdef RAYCASTER_H
#define RAYCASTER_H

void drawWallSlice(float wall_height, int x );
void castRays(Player *pl);

#endif
