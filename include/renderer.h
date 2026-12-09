#ifndef RENDERER_H
#define RENDERER_H
// FrameBuffer
#include <raylib.h>
#include <stdbool.h>

#define TEX_SIZE 64
#define MAX_TEXTURES 4

typedef enum {TEX_WALL = 0,TEX_FLOOR =  1,TEX_CEIL = 2 } TextureId ;

typedef struct {
    int width;
    int height;
    TextureId texId;
    Color *pixels;


} TextureCPU;

typedef struct {
 int width;
 int height;
 Color *pixels; /* 8 octets sur 64 */
 Texture2D texture;
 TextureCPU textures[MAX_TEXTURES];

}Renderer;

bool initRenderer(Renderer *r, int width, int height);
void freeRenderer(Renderer *r);
void clearFrameBuffer(Renderer *r, Color ceiling, Color floor);
void putPixel(Renderer *r, int x, int y, Color color);
void presentFrameBuffer(Renderer *r);
void generateProceduralTextures(Renderer *r);
void drawTexturedColumn(Renderer *r, int x, float wall_height, float wallX, int side);

bool loadTextureFromPNG(TextureCPU *tex, const char *path);
void freeTextureCPU(TextureCPU *tex);


#endif
