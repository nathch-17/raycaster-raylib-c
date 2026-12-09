#include "renderer.h"
#include <raylib.h>
#include <stdbool.h>

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

void generateProceduralTextures(Renderer *r){
    if(r == NULL)return;
    r->textures[0].width = TEX_SIZE;
    r->textures[0].height = TEX_SIZE;

    r->textures[1].width = TEX_SIZE;
    r->textures[1].height = TEX_SIZE;

    r->textures[2].width = TEX_SIZE;
    r->textures[2].height = TEX_SIZE;




    for(int ty = 0;ty< TEX_SIZE;ty++){
        for(int tx = 0;tx< TEX_SIZE;tx++){
            int idx = ty * TEX_SIZE + tx;

            if(ty == 0 || ty == TEX_SIZE-1 || tx == 0 || tx == TEX_SIZE-1){
                r->textures[0].pixels[idx] = RED;
                 r->textures[1].pixels[idx] = RED;
                  r->textures[2].pixels[idx] = GREEN;
            }
            else if( ((ty / 8) + (tx / 8))%2  == 0){
                r->textures[0].pixels[idx] = BLACK;
                r->textures[1].pixels[idx] = DARKGRAY;
                r->textures[2].pixels[idx] = DARKBROWN;
            }else{

                r->textures[0].pixels[idx] = WHITE;
                r->textures[1].pixels[idx] = GRAY;
                r->textures[2].pixels[idx] = BROWN;
            }
        }
    }
}



bool initRenderer(Renderer *r, int width, int height){
    if(r == NULL || width <= 0 || height <= 0){
        return false;
    }
    if((r->pixels = calloc((size_t)width * (size_t)height,sizeof(Color) )) == NULL)
        return false;
/*Création de texture GPU vierge*/
Image img = GenImageColor(width,height, BLACK);

r->texture = LoadTextureFromImage(img);
r->width = width;
r->height = height;
UnloadImage(img);
/*garantit aucune fuite même en cas d'échec du GPU*/
if(r->texture.id == 0){
    free(r->pixels);
    r->pixels = NULL;
    return false;
}
generateProceduralTextures(r);
return true;

}


void freeRenderer(Renderer *r){
    if(r == NULL){
        return;
    }
    free(r->pixels);
    r->pixels = NULL;

    if(r->texture.id != 0){
        UnloadTexture(r->texture);
        r->texture.id = 0;


        r->width = 0;
        r->height = 0;
    }


}
void putPixel(Renderer *r, int x, int y, Color color){
    if (r == NULL || r->pixels == NULL) return;
    if(x >= 0 && x < r->width && y >= 0 && y < r->height){
        r->pixels[y * r->width + x] = color;
    }
}

void clearFrameBuffer(Renderer *r, Color ceiling, Color floor){
    if(r == NULL || r->pixels == NULL)return;

    int half = r->width * (r->height / 2);
    int total = r->width * r->height;

    for(int i = 0 ; i< half;i++){
        r->pixels[i] = ceiling;
    }

    for(int j = half; j< total;j++){
        r->pixels[j] = floor;
    }
}

void presentFrameBuffer(Renderer *r){
    if(r != NULL && r->pixels != NULL && r->texture.id != 0){
        UpdateTexture(r->texture, r->pixels);
        Rectangle src = { 0, 0, (float)r->width, (float)r->height };
        Rectangle dst = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
        DrawTexturePro(r->texture, src, dst, (Vector2){ 0, 0 }, 0.0f, WHITE);
    }
    else{
        return;
    }


}


void drawTexturedColumn(Renderer *r, int x, float wall_height, float wallX, int side){

    int texX;
    float step;
    float texPos;
    int draw_start = (r->height / 2) - (wall_height / 2);

    int draw_end = (r->height / 2) + (wall_height / 2);

    if (draw_start < 0) {
      draw_start = 0;
    }
    if (draw_end >= r->height) {
      draw_end = r->height - 1;
    }
    texX = (int)(wallX * TEX_SIZE);

   if (texX < 0) texX = 0;
   if (texX >= TEX_SIZE) texX = TEX_SIZE - 1;

   step = (float)TEX_SIZE / wall_height;

   texPos = (draw_start - (r->height / 2.0f) + (wall_height/2.0f)) * step;

   for(int y = draw_start;y <= draw_end; y++){
      int texY = (int)texPos & (TEX_SIZE -1);

      texPos += step;

      Color c = r->textures[0].pixels[texY * TEX_SIZE +  texX];

      if(side == 1){
          c.r /= 2; c.g /= 2; c.b /= 2;
      }
     putPixel(r, x, y, c);


  }
}

void freeTextureCPU(TextureCPU *tex){
    if(tex == NULL) return;

    free(tex->pixels);
    tex->pixels = NULL;
    tex->height = 0;
    tex->width = 0;
}

bool loadTextureFromPNG(TextureCPU *tex, const char *path){

    if(tex == NULL || path == NULL) return false;

    Image img = LoadImage(path);
    if(img.data == NULL) return false;

    if(img.width != TEX_SIZE || img.height != TEX_SIZE) ImageResizeNN(&img, TEX_SIZE, TEX_SIZE);

    Color *raw = LoadImageColors(img);
    int w = img.width;
    int h = img.height;
    UnloadImage(img);
    if(raw == NULL) return false;

    Color *buff = calloc((size_t)w * (size_t)h, sizeof(Color));
    if(buff == NULL){
        UnloadImageColors(raw);
        return false;
    }else{
        memcpy(buff, raw, (size_t)w * (size_t)h * sizeof(Color));
        UnloadImageColors(raw);
    }

   freeTextureCPU(tex);
   tex->pixels = buff;
   tex->width = w;
   tex->height = h;
   return true;






}
