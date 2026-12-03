#ifndef HUD_H
#define HUD_H

#include "player.h"

// regroupement des fonctions de dessin

void drawMinimap(Player *pl);
void drawWeapon(Player *pl);
void drawCrosshair();
void drawHud(Player *pl);

#endif
