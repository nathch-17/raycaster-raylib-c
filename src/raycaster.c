#include "raycaster.h"
#include "map.h"
#include "player.h"
#include "renderer.h"
#include <math.h>
#include <raylib.h>
#include <stddef.h>


static RayHit castSingleRay(const Player *pl, const Map *map, float ray_angle){
   if (pl == NULL || map == NULL || map->tiles == NULL) {
       RayHit empty = {0};
       return empty;
   }
   int mapX = (int)floorf(pl->pos_x);
   int mapY = (int)floorf(pl->pos_y);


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

      if (mapX < 0 || mapX >= map->width || mapY < 0 || mapY >= map->height) break;

      if(mapGetTile(map, mapX, mapY) > 0 ) hit = 1;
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
void castRays(Player *pl, Renderer *r, const Map *map) {
  if (pl == NULL || r == NULL || map == NULL || map->tiles == NULL) {
      return;
  }

  int screenWidth = r->width;
  float angle_step = PI / 3 / screenWidth;

  float start_angle = pl->angle - PI / 6;

  for (int i = 0; i < r->width; i++) {
      float ray_angle = start_angle + i * angle_step;
      RayHit hit = castSingleRay(pl, map, ray_angle);
      if (!hit.hit || hit.perpDist <= 0.0001f)
          continue;

      float wall_height = r->height / hit.perpDist;
      drawTexturedColumn(r, i, wall_height,hit.wallX, hit.side);

      }
}
void castFloorCeiling(Player *pl, Renderer *r){

    if (r == NULL || pl == NULL || r->pixels == NULL ||
        r->textures[TEX_FLOOR].pixels == NULL || r->textures[TEX_CEIL].pixels == NULL) return;

    float dirX = cosf(pl->angle);
    float dirY = sinf(pl->angle);

    float planeX = (-dirY * tanf(PI/6.0f));
    float planeY = (dirX*tanf(PI/6.0f));


    float rayDirX0 = (dirX - planeX);
    float rayDirY0 = (dirY - planeY);

    float rayDirX1 = (dirX + planeX);
    float rayDirY1 = (dirY + planeY);



    float posZ = 0.5 * r->height;

    for(int y = r->height / 2 + 1;y < r->height -1; y++){

        float p = y - posZ;
        float rowDist = posZ/p;

        float floorX = pl->pos_x + rowDist * rayDirX0;
        float floorY = pl->pos_y + rowDist * rayDirY0;

        float floorStepX = (rowDist/ r->width)*(rayDirX1 - rayDirX0);
        float floorStepY = (rowDist / r->width)* (rayDirY1 - rayDirY0);
        int y_ceil = r->height -1 - y ;


        for(int x = 0 ; x < r->width -1;x++){


            float fracX = floorX - floorf(floorX);
            float fracY = floorY - floorf(floorY);


            int tx = (int)(fracX * TEX_SIZE) & (TEX_SIZE - 1);
            int ty = (int)(fracY * TEX_SIZE) & (TEX_SIZE -1);

            floorX += floorStepX;
            floorY += floorStepY;

            Color c1 = r->textures[TEX_FLOOR].pixels[ty * TEX_SIZE + tx];
            Color c2 = r->textures[TEX_CEIL].pixels[ty * TEX_SIZE + tx];

            putPixel(r, x, y, c1);
            putPixel(r,x,y_ceil,c2);
        }


    }

}
