#ifndef HUD_H
#define HUD_H

#include "map.h"
#include "player.h"

// regroupement des fonctions de dessin

void drawMinimap(Player *pl, const Map *map);
void drawWeapon(Player *pl);
void drawCrosshair(void);
void drawHud(Player *pl, const Map *map);

#endif
