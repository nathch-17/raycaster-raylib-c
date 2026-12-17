#include "player.h"
#include "map.h"
#include <math.h>
#include <raylib.h>
#include <stddef.h>

void initPlayer(Player *pl) {
  pl->joueur = 'P';
  pl->pos_x = 3.5f;
  pl->pos_y = 3.5f;
  pl->dir_x = 1;
  pl->dir_y = 0;
  pl->spd = 0.2f;
  pl->rot_spd = 0.05f;
  pl->angle = 0.0f;
  pl->shoot_timer = 0;
}

void shootPlayer(Player *pl, const Map *map) {
  if (pl == NULL || map == NULL || map->tiles == NULL) {
    return;
  }
  /*definition de départ de la balle que le joueur tirera*/

  /*position depuis laquelle la balle partira*/
  float ray_x = pl->pos_x;
  float ray_y = pl->pos_y;

  /*direction dans laquelle la balle partira*/
  float dir_x = cos(pl->angle);
  float dir_y = sin(pl->angle);

  /*la balle avance jusqu'a trouver un mur (plus tard un enemy)*/

  while (mapGetTile(map, (int)floorf(ray_x), (int)floorf(ray_y)) == 0) {
    ray_x += dir_x * 0.05f;
    ray_y += dir_y * 0.05f;
  }

  pl->shoot_timer = 10;
}

void movePlayer2(Player *pl, const Map *map) {
  if (pl == NULL || map == NULL || map->tiles == NULL) {
    return;
  }

  int target_y;
  int target_x;

  float step_x = pl->spd * pl->dir_x;
  float step_y = pl->spd * pl->dir_y;
  float hitbox_x = 0.5f * pl->dir_x;
  float hitbox_y = 0.5f * pl->dir_y;

  if (IsKeyDown(KEY_W)) {

    target_y = (int)floorf(pl->pos_y + step_y + hitbox_y);
    target_x = (int)floorf(pl->pos_x + step_x + hitbox_x);

    /*verfier les collisions sur l'axe x et y*/
    if (mapGetTile(map, target_x, (int)floorf(pl->pos_y)) == 0) {
      pl->pos_x += step_x;
    }
    if (mapGetTile(map, (int)floorf(pl->pos_x), target_y) == 0) {
      pl->pos_y += step_y;
    }
  }
  if (IsKeyDown(KEY_S)) {

    target_y = (int)floorf(pl->pos_y - step_y - hitbox_y);
    target_x = (int)floorf(pl->pos_x - step_x - hitbox_x);

    /*Vérifier les collisions sur l'axe x et y*/
    if (mapGetTile(map, target_x, (int)floorf(pl->pos_y)) == 0) {
      pl->pos_x -= step_x;
    }
    if (mapGetTile(map, (int)floorf(pl->pos_x), target_y) == 0) {
      pl->pos_y -= step_y;
    }
  }

  if (IsKeyDown(KEY_A)) {
    pl->angle -= pl->rot_spd;
  }
  if (IsKeyDown(KEY_D)) {
    pl->angle += pl->rot_spd;
  }

  // Mise à jour de la direction basée uniquement sur le nouvel angle
  pl->dir_x = cos(pl->angle);
  pl->dir_y = sin(pl->angle);

  if ((IsKeyPressed(KEY_SPACE) || IsMouseButtonDown(MOUSE_BUTTON_LEFT)) &&
      pl->shoot_timer == 0) {
    shootPlayer(pl, map);
  }
  if (pl->shoot_timer > 0) {
    pl->shoot_timer--;
  }
}
