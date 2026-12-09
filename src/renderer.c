#include "renderer.h"
#include <raylib.h>
#include <stdbool.h>

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

bool initRenderer(Renderer *r, int width, int height){
    if(r == NULL || width <= 0 || height <= 0){

        return false;
    }
     memset(r, 0, sizeof(*r));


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
if (!loadTextureFromPNG(&r->textures[TEX_WALL], "assets/textures/walls/wall_bricks_rust.png")) {
    if (!generateFallBackTexture(&r->textures[TEX_WALL], TEX_WALL)) {
        freeRenderer(r);
        return false;
    }
}
if (!loadTextureFromPNG(&r->textures[TEX_FLOOR], "assets/textures/flats/floor_tile_gray.png")) {
    if (!generateFallBackTexture(&r->textures[TEX_FLOOR], TEX_FLOOR)) {
        freeRenderer(r);
        return false;
    }
}
if (!loadTextureFromPNG(&r->textures[TEX_CEIL], "assets/textures/flats/ceiling_panel_gray.png")) {
    if (!generateFallBackTexture(&r->textures[TEX_CEIL], TEX_CEIL)) {
        freeRenderer(r);
        return false;
    }
}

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



    }
    r->width = 0;
    r->height = 0;
    for(int i = 0 ; i< MAX_TEXTURES; i ++){
        freeTextureCPU(&r->textures[i]);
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

    if (r == NULL || r->pixels == NULL || r->textures[TEX_WALL].pixels == NULL) return;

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

      Color c = r->textures[TEX_WALL].pixels[texY * TEX_SIZE + texX];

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
bool generateFallBackTexture(TextureCPU *tex, TextureId id){
    if(tex == NULL) return false;

    Color *buff = calloc((size_t) TEX_SIZE * (size_t)TEX_SIZE,sizeof(Color));
    if(buff == NULL)return false;

    Color border;
    Color c_even;
    Color c_odd;

    switch (id) {
        case TEX_WALL:
            border = RED;
            c_even = BLACK;
            c_odd  = WHITE;
            break;
        case TEX_FLOOR:
            /* affecte border, c_even, c_odd pour le sol */
            border = GREEN;
            c_even = DARKGRAY;
            c_odd = GRAY;
            break;
        case TEX_CEIL:
            /* affecte border, c_even, c_odd pour le plafond */
            border = GREEN;
            c_even = DARKBROWN;
            c_odd = BROWN;
            break;
        default:
            /* couleur de secours si id est inconnu (ex. MAGENTA / BLACK) */
            border = BLACK;
            c_even = BLACK;
            c_odd = BLACK;
            break;
    }


    for(int ty = 0; ty < TEX_SIZE; ty ++){
        for(int tx = 0; tx < TEX_SIZE; tx ++){
            int idx = ty * TEX_SIZE + tx;
            if(ty == 0 || ty == TEX_SIZE-1 || tx == 0 || tx == TEX_SIZE-1){
                    buff[idx] = border;
            }else if( ((ty / 8) + (tx / 8))%2  == 0){
                    buff[idx] = c_even;
            }else{
                buff[idx] = c_odd;
            }
        }
    }
    freeTextureCPU(tex);
    tex->pixels = buff;
    tex->width = TEX_SIZE;
    tex->height = TEX_SIZE;

    return true;
}
