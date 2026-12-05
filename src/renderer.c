#include "renderer.h"
#include <raylib.h>
#include <stdbool.h>

#include <stddef.h>
#include <stdlib.h>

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
            DrawTexture(r->texture, 0, 0, WHITE);
    }
    else{
        return;
    }


}
