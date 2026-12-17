#ifndef MAP_H
#define MAP_H

#include <stdbool.h>
#include <stdint.h>

#define TILE_SIZE 8
#define MAP_MIN_DIM 3
#define MAP_MAX_DIM 1024
#define MAP_BIN_MAGIC "DMAP"
#define MAP_BIN_VERSION 1

typedef struct {
  uint8_t *tiles;
  int width;
  int height;
} Map;

void freeMap(Map *map);
uint8_t mapGetTile(const Map *map, int x, int y);
bool loadMapText(Map *map, const char *path);
bool loadMapBinary(Map *map, const char *path);
bool saveMapBinary(const Map *map, const char *path);

#endif
