#include "raycaster.h"
#include "map.h"
#include "player.h"
#include "renderer.h"
#include <math.h>
#include <raylib.h>


static RayHit castSingleRay(const Player *pl, float ray_angle){
   int mapX = (int)pl->pos_x;
   int mapY = (int)pl->pos_y;


   float ray_dir_x = cos(ray_angle);
   float ray_dir_y = sin(ray_angle);

   float deltaDistX = (ray_dir_x == 0) ? 1e30f : fabsf(1.0f / ray_dir_x);
   float deltaDistY = (ray_dir_y == 0) ? 1e30f : fabsf(1.0f / ray_dir_y);

  int stepX =0;
  int stepY = 0;
  float sideDistX = 0.0f;
  float sideDistY = 0.0f;
  int side;
  int hit = 0;
  float rawDist;
  float perpDist;
  float wallX;

  if(ray_dir_x < 0){
      stepX = -1;
      sideDistX = (pl->pos_x - mapX) * deltaDistX;
  }else{
      stepX = +1;
      sideDistX = (mapX + 1.0f - pl->pos_x) * deltaDistX;
  }
  if(ray_dir_y < 0){
      stepY = -1;
      sideDistY = (pl->pos_y -mapY)*deltaDistY;

  }else{
      stepY = +1;
      sideDistY = (mapY + 1.0f - pl->pos_y) * deltaDistY;
  }

  while(!hit){

      if(sideDistX < sideDistY){
          sideDistX += deltaDistX;
          mapX += stepX;
          side = 0;
      }else{
          sideDistY += deltaDistY;
          mapY += stepY;
          side = 1;
      }

      if (mapX < 0 || mapX >= MAP_WIDTH || mapY < 0 || mapY >= MAP_HEIGHT) break;

      if(map[mapY][mapX] > 0 ) hit = 1;
  }
if(!hit){
    RayHit rayHit = {0};
    return rayHit;
}


  if(side == 0){
    rawDist = sideDistX - deltaDistX;
    wallX = pl->pos_y + rawDist * ray_dir_y;
  }else{
      rawDist = sideDistY - deltaDistY;
      wallX = pl->pos_x + rawDist * ray_dir_x;

  }
 wallX -= floorf(wallX);

  perpDist = rawDist *cosf(pl->angle - ray_angle);


  RayHit rayHit;
  rayHit.hit = hit;
  rayHit.perpDist = perpDist;
  rayHit.rawDist = rawDist;
  rayHit.side = side;
  rayHit.wallX = wallX;

  return rayHit;
}

void drawWallSlice(float wall_height, int x) {
  int screenHeight = GetScreenHeight();

  int draw_start = (screenHeight / 2) - (wall_height / 2);
  int draw_end = (screenHeight / 2) + (wall_height / 2);

  if (draw_start < 0) {
    draw_start = 0;
  }
  if (draw_end >= screenHeight) {
    draw_end = screenHeight - 1;
  }

  DrawLine(x, draw_start, x, draw_end, BLUE);
}

void castRays(Player *pl, Renderer *r) {

  int screenWidth = GetScreenWidth();
  float angle_step = PI / 3 / screenWidth;

  float start_angle = pl->angle - PI / 6;

  float ray_angle, ray_dir_x, ray_dir_y;

  float wall_height, distance_mur, dx, dy;

  for (int i = 0; i < r->width; i++) {
      float ray_angle = start_angle + i * angle_step;
      RayHit hit = castSingleRay(pl, ray_angle);
      if (!hit.hit || hit.perpDist <= 0.0001f)
          continue;

      float wall_height = r->height / hit.perpDist;
      // Brique 4 : dessiner la colonne texturée dans le framebuffer r (à la place de drawWallSlice)
  }

}
