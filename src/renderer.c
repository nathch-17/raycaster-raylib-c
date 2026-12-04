#include "renderer.h"
#include <raylib.h>
#include <stdbool.h>

#include <stdlib.h>

bool initRenderer(Renderer *r, int width, int height){
    if(r == NULL || width <= 0 || height <= 0){
        return false;
    }
    if((r->pixel = calloc((size_t)width * (size_t)height,sizeof(Color) )) == NULL)
        return false;
/*Création de texture GPU vierge*/
Image img = GenImageColor(width,height, BLACK);
r->texture = LoadTextureFromImage(img);
r->width = width;
r->height = height;
UnloadImage(img);
/*garantit aucune fuite même en cas d'échec du GPU*/
if(r->texture.id == 0){
    free(r->pixel);
    r->pixel = NULL;
    return false;
}

return true;

}
