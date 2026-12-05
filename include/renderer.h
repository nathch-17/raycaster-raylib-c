#ifndef RENDERER_H
#define RENDERER_H
// FrameBuffer
#include <raylib.h>
#include <stdbool.h>

struct Renderer {
 int width;
 int height;
 Color *pixels; /* 8 octets sur 64 */
 Texture2D texture;
};
typedef struct Renderer Renderer ;


bool initRenderer(Renderer *r, int width, int height);
void freeRenderer(Renderer *r);
void clearFrameBuffer(Renderer *r, Color ceiling, Color floor);
void putPixel(Renderer *r, int x, int y, Color color);
void presentFrameBuffer(Renderer *r);
#endif
