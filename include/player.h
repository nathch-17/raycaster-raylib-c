#ifndef PLAYER_H
#define PLAYER_H

#include "map.h"

struct joueur {
  // Position sur le tableau en 2D
  float pos_x;
  float pos_y;
  // Vecteur de direction
  float dir_x;
  float dir_y;

  // Vitesse joueur déplacement
  float spd;

  char joueur;

  float rot_spd;

  // Angle du joueur
  float angle;
  float shoot_timer;
};

typedef struct joueur Player;
void initPlayer(Player *pl);
void shootPlayer(Player *pl, const Map *map);
void movePlayer2(Player *pl, const Map *map);
#endif
