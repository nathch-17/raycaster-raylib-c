#include "map.h"
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAP_BIN_HEADER_SIZE 13
#define MAP_MAX_LINE_LEN 65536u

static bool isWhitespaceChar(char c) {
  return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

static bool isBlankLine(const char *line) {
  for (size_t i = 0; line[i] != '\0'; i++) {
    if (!isWhitespaceChar(line[i])) {
      return false;
    }
  }
  return true;
}

static bool validateMapTopology(const uint8_t *tiles, int width, int height) {
  if (tiles == NULL || width < MAP_MIN_DIM || width > MAP_MAX_DIM ||
      height < MAP_MIN_DIM || height > MAP_MAX_DIM) {
    return false;
  }

  for (int x = 0; x < width; x++) {
    if (tiles[x] == 0 ||
        tiles[(size_t)(height - 1) * (size_t)width + (size_t)x] == 0) {
      return false;
    }
  }
  for (int y = 0; y < height; y++) {
    if (tiles[(size_t)y * (size_t)width] == 0 ||
        tiles[(size_t)y * (size_t)width + (size_t)(width - 1)] == 0) {
      return false;
    }
  }

  size_t total = (size_t)width * (size_t)height;
  for (size_t i = 0; i < total; i++) {
    if (tiles[i] == 0) {
      return true;
    }
  }
  return false;
}

/* Retourne 1 si une ligne est lue, 0 sur EOF propre, -1 sur erreur E/S ou
 * memoire. */
static int readDynamicLine(FILE *f, char **buf, size_t *cap) {
  size_t len = 0;

  for (;;) {
    int ch = fgetc(f);
    if (ch == '\0') {
      return -1;
    }
    if (ch == EOF) {
      if (ferror(f)) {
        return -1;
      }
      if (len == 0) {
        return 0;
      }
      break;
    }

    if (len + 2 > *cap) {
      if (*cap >= MAP_MAX_LINE_LEN) {
        return -1;
      }
      size_t newCap = (*cap == 0) ? 128u : (*cap * 2u);
      if (newCap > MAP_MAX_LINE_LEN) {
        newCap = MAP_MAX_LINE_LEN;
      }
      char *grown = realloc(*buf, newCap);
      if (grown == NULL) {
        return -1;
      }
      *buf = grown;
      *cap = newCap;
    }

    (*buf)[len++] = (char)ch;
    if (ch == '\n') {
      break;
    }
  }

  if (len + 1 > *cap) {
    size_t newCap = len + 1;
    char *grown = realloc(*buf, newCap);
    if (grown == NULL) {
      return -1;
    }
    *buf = grown;
    *cap = newCap;
  }
  (*buf)[len] = '\0';
  return 1;
}

static bool parseRowLine(const char *line, uint8_t **rowBuf, size_t *rowCap,
                         int *outCols) {
  const char *p = line;
  int cols = 0;

  for (;;) {
    while (*p != '\0' && isWhitespaceChar(*p)) {
      p++;
    }
    if (*p == '\0') {
      break;
    }

    errno = 0;
    char *end = NULL;
    long val = strtol(p, &end, 10);
    if (end == p) {
      return false;
    }
    if (*end != '\0' && !isWhitespaceChar(*end)) {
      return false;
    }
    if (errno == ERANGE || val < 0 || val > 255) {
      return false;
    }
    if (cols >= MAP_MAX_DIM) {
      return false;
    }

    if ((size_t)cols + 1 > *rowCap) {
      size_t newCap = (*rowCap == 0) ? 32u : (*rowCap * 2u);
      if (newCap > (size_t)MAP_MAX_DIM) {
        newCap = (size_t)MAP_MAX_DIM;
      }
      uint8_t *grown = realloc(*rowBuf, newCap * sizeof(uint8_t));
      if (grown == NULL) {
        return false;
      }
      *rowBuf = grown;
      *rowCap = newCap;
    }

    (*rowBuf)[cols++] = (uint8_t)val;
    p = end;
  }

  if (cols == 0) {
    return false;
  }
  *outCols = cols;
  return true;
}

static void writeU32LE(uint8_t *dst, uint32_t value) {
  dst[0] = (uint8_t)(value & 0xFFu);
  dst[1] = (uint8_t)((value >> 8) & 0xFFu);
  dst[2] = (uint8_t)((value >> 16) & 0xFFu);
  dst[3] = (uint8_t)((value >> 24) & 0xFFu);
}

static uint32_t readU32LE(const uint8_t *src) {
  return (uint32_t)src[0] | ((uint32_t)src[1] << 8) | ((uint32_t)src[2] << 16) |
         ((uint32_t)src[3] << 24);
}

void freeMap(Map *map) {
  if (map == NULL) {
    return;
  }
  free(map->tiles);
  map->tiles = NULL;
  map->width = 0;
  map->height = 0;
}

uint8_t mapGetTile(const Map *map, int x, int y) {
  if (map == NULL || map->tiles == NULL || x < 0 || x >= map->width || y < 0 ||
      y >= map->height) {
    return 1;
  }
  return map->tiles[(size_t)y * (size_t)map->width + (size_t)x];
}

bool loadMapText(Map *map, const char *path) {
  if (map == NULL || path == NULL) {
    return false;
  }

  FILE *f = fopen(path, "r");
  if (f == NULL) {
    fprintf(stderr, "loadMapText(%s): %s\n", path, strerror(errno));
    return false;
  }

  char *line = NULL;
  size_t lineCap = 0;
  uint8_t *rowBuf = NULL;
  size_t rowCap = 0;
  uint8_t *tmpTiles = NULL;
  size_t tileRowCap = 0;
  int width = 0;
  int height = 0;
  int rc = 0;

  while ((rc = readDynamicLine(f, &line, &lineCap)) == 1) {
    if (isBlankLine(line)) {
      continue;
    }

    int cols = 0;
    if (!parseRowLine(line, &rowBuf, &rowCap, &cols)) {
      goto fail;
    }

    if (width == 0) {
      if (cols < MAP_MIN_DIM || cols > MAP_MAX_DIM) {
        goto fail;
      }
      width = cols;
    } else if (cols != width) {
      goto fail;
    }

    if (height >= MAP_MAX_DIM) {
      goto fail;
    }

    if ((size_t)height == tileRowCap) {
      size_t newRowCap = (tileRowCap == 0) ? 8u : (tileRowCap * 2u);
      if (newRowCap > (size_t)MAP_MAX_DIM) {
        newRowCap = (size_t)MAP_MAX_DIM;
      }
      size_t newBytes = newRowCap * (size_t)width * sizeof(uint8_t);
      uint8_t *grown = realloc(tmpTiles, newBytes);
      if (grown == NULL) {
        goto fail;
      }
      tmpTiles = grown;
      tileRowCap = newRowCap;
    }

    memcpy(tmpTiles + (size_t)height * (size_t)width, rowBuf, (size_t)width);
    height++;
  }

  if (rc < 0 || ferror(f)) {
    goto fail;
  }
  if (fclose(f) != 0) {
    f = NULL;
    goto fail;
  }
  f = NULL;

  if (!validateMapTopology(tmpTiles, width, height)) {
    goto fail;
  }

  size_t exactBytes = (size_t)height * (size_t)width * sizeof(uint8_t);
  uint8_t *shrunk = realloc(tmpTiles, exactBytes);
  if (shrunk != NULL) {
    tmpTiles = shrunk;
  }

  free(line);
  free(rowBuf);
  freeMap(map);
  map->tiles = tmpTiles;
  map->width = width;
  map->height = height;
  return true;

fail:
  if (f != NULL) {
    fclose(f);
  }
  free(line);
  free(rowBuf);
  free(tmpTiles);
  return false;
}

bool saveMapBinary(const Map *map, const char *path) {
  if (map == NULL || path == NULL ||
      !validateMapTopology(map->tiles, map->width, map->height)) {
    return false;
  }

  FILE *f = fopen(path, "wb");
  if (f == NULL) {
    fprintf(stderr, "saveMapBinary(%s): %s\n", path, strerror(errno));
    return false;
  }

  uint8_t header[MAP_BIN_HEADER_SIZE];
  memcpy(header, MAP_BIN_MAGIC, 4);
  header[4] = (uint8_t)MAP_BIN_VERSION;
  writeU32LE(header + 5, (uint32_t)map->width);
  writeU32LE(header + 9, (uint32_t)map->height);

  if (fwrite(header, 1, sizeof(header), f) != sizeof(header)) {
    fclose(f);
    return false;
  }

  size_t total = (size_t)map->width * (size_t)map->height;
  if (fwrite(map->tiles, 1, total, f) != total) {
    fclose(f);
    return false;
  }

  if (fclose(f) != 0) {
    return false;
  }
  return true;
}

bool loadMapBinary(Map *map, const char *path) {
  if (map == NULL || path == NULL) {
    return false;
  }

  FILE *f = fopen(path, "rb");
  if (f == NULL) {
    fprintf(stderr, "loadMapBinary(%s): %s\n", path, strerror(errno));
    return false;
  }

  uint8_t *tmpTiles = NULL;
  uint8_t header[MAP_BIN_HEADER_SIZE];
  if (fread(header, 1, sizeof(header), f) != sizeof(header)) {
    goto fail;
  }

  if (memcmp(header, MAP_BIN_MAGIC, 4) != 0 ||
      header[4] != (uint8_t)MAP_BIN_VERSION) {
    goto fail;
  }

  uint32_t w = readU32LE(header + 5);
  uint32_t h = readU32LE(header + 9);
  if (w < MAP_MIN_DIM || w > MAP_MAX_DIM || h < MAP_MIN_DIM ||
      h > MAP_MAX_DIM) {
    goto fail;
  }

  size_t total = (size_t)w * (size_t)h;
  tmpTiles = malloc(total);
  if (tmpTiles == NULL) {
    goto fail;
  }

  if (fread(tmpTiles, 1, total, f) != total) {
    goto fail;
  }

  uint8_t extra = 0;
  if (fread(&extra, 1, 1, f) != 0 || ferror(f)) {
    goto fail;
  }

  if (fclose(f) != 0) {
    f = NULL;
    goto fail;
  }
  f = NULL;

  if (!validateMapTopology(tmpTiles, (int)w, (int)h)) {
    goto fail;
  }

  freeMap(map);
  map->tiles = tmpTiles;
  map->width = (int)w;
  map->height = (int)h;
  return true;

fail:
  if (f != NULL) {
    fclose(f);
  }
  free(tmpTiles);
  return false;
}
