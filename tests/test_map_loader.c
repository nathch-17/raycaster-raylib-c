#include "map.h"
#include "player.h"
#include "raycaster.h"
#include "renderer.h"
#include <assert.h>
#include <raylib.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void writeTextFile(const char *path, const char *content) {
  FILE *f = fopen(path, "wb");
  assert(f != NULL);
  size_t len = strlen(content);
  assert(fwrite(content, 1, len, f) == len);
  assert(fclose(f) == 0);
}

static void writeBinaryBytes(const char *path, const uint8_t *data, size_t len) {
  FILE *f = fopen(path, "wb");
  assert(f != NULL);
  if (len > 0) {
    assert(fwrite(data, 1, len, f) == len);
  }
  assert(fclose(f) == 0);
}

static void testNominalTextAndBounds(void) {
  Map m = {0};
  assert(loadMapText(&m, "assets/maps/level1.map") == true);
  assert(m.width == 20);
  assert(m.height == 20);
  assert(m.tiles != NULL);

  assert(mapGetTile(&m, 0, 0) == 1);
  assert(mapGetTile(&m, 3, 3) == 0);
  assert(mapGetTile(&m, 6, 1) == 1);
  assert(mapGetTile(&m, 19, 19) == 1);

  /* Gardes hors bornes et NULL -> mur solide (1) */
  assert(mapGetTile(NULL, 0, 0) == 1);
  assert(mapGetTile(&m, -1, 0) == 1);
  assert(mapGetTile(&m, 0, -1) == 1);
  assert(mapGetTile(&m, 20, 0) == 1);
  assert(mapGetTile(&m, 0, 20) == 1);

  freeMap(&m);
  assert(m.tiles == NULL);
  assert(m.width == 0);
  assert(m.height == 0);
  assert(mapGetTile(&m, 0, 0) == 1);

  /* Idempotence freeMap */
  freeMap(&m);
  freeMap(NULL);

  /* Carte rectangulaire non carree 12x7 */
  assert(loadMapText(&m, "assets/maps/rect_arena.map") == true);
  assert(m.width == 12);
  assert(m.height == 7);
  assert(mapGetTile(&m, 5, 2) == 2);
  assert(mapGetTile(&m, 3, 3) == 0);
  assert(mapGetTile(&m, 11, 6) == 1);
  freeMap(&m);

  printf("[PASS] Chargement nominal (.map 20x20 & 12x7), bornes et idempotence freeMap\n");
}

static void testReallocGrowthStress(void) {
  const char *tmpPath = "/tmp/doomcast_test_realloc_40x15.map";
  FILE *f = fopen(tmpPath, "w");
  assert(f != NULL);

  const int w = 15;
  const int h = 40; /* Force plusieurs doublements row_cap : 8 -> 16 -> 32 -> 64 */
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      int val = (y == 0 || y == h - 1 || x == 0 || x == w - 1) ? 1 : ((x + y) % 2 == 0 ? 0 : 3);
      fprintf(f, "%d%s", val, (x == w - 1) ? "\n" : " ");
    }
  }
  assert(fclose(f) == 0);

  Map m = {0};
  assert(loadMapText(&m, tmpPath) == true);
  assert(m.width == w);
  assert(m.height == h);
  assert(mapGetTile(&m, 1, 1) == 0);
  assert(mapGetTile(&m, 2, 1) == 3);
  assert(mapGetTile(&m, 14, 39) == 1);

  freeMap(&m);
  remove(tmpPath);
  printf("[PASS] Stress test realloc dynamique (40x15, 8->16->32->64)\n");
}

static void testBinaryRoundTripAndAsset(void) {
  const char *tmpBin = "/tmp/doomcast_test_roundtrip.bmap";
  Map txt = {0};
  assert(loadMapText(&txt, "assets/maps/rect_arena.map") == true);
  assert(saveMapBinary(&txt, tmpBin) == true);

  Map bin = {0};
  assert(loadMapBinary(&bin, tmpBin) == true);
  assert(bin.width == txt.width);
  assert(bin.height == txt.height);
  assert(memcmp(bin.tiles, txt.tiles, (size_t)txt.width * (size_t)txt.height) == 0);

  freeMap(&txt);
  freeMap(&bin);
  remove(tmpBin);

  /* Verification de l'asset binaire level1.bmap si present */
  Map levelTxt = {0};
  Map levelBin = {0};
  assert(loadMapText(&levelTxt, "assets/maps/level1.map") == true);
  assert(loadMapBinary(&levelBin, "assets/maps/level1.bmap") == true);
  assert(levelBin.width == levelTxt.width);
  assert(levelBin.height == levelTxt.height);
  assert(memcmp(levelBin.tiles, levelTxt.tiles,
                (size_t)levelTxt.width * (size_t)levelTxt.height) == 0);
  freeMap(&levelTxt);
  freeMap(&levelBin);

  printf("[PASS] Aller-retour binaire DMAP v1 et validation assets/maps/level1.bmap\n");
}

static void testAtomicityAndReload(void) {
  Map m = {0};
  assert(loadMapText(&m, "assets/maps/level1.map") == true);
  uint8_t *origPtr = m.tiles;
  assert(origPtr != NULL);

  /* Un echec de rechargement doit laisser l'ancienne carte intacte */
  assert(loadMapText(&m, "/tmp/doomcast_does_not_exist_12345.map") == false);
  assert(loadMapBinary(&m, "/tmp/doomcast_does_not_exist_12345.bmap") == false);
  assert(m.tiles == origPtr);
  assert(m.width == 20);
  assert(m.height == 20);

  /* Rechargement valide par-dessus une carte existante : 0 fuite ASan/LSan */
  assert(loadMapText(&m, "assets/maps/rect_arena.map") == true);
  assert(m.width == 12);
  assert(m.height == 7);

  freeMap(&m);
  printf("[PASS] Atomicite sur erreur et rechargement sans fuite\n");
}

static void testTextErrorPaths(void) {
  const char *tmpPath = "/tmp/doomcast_bad_text.map";
  Map m = {0};

  assert(loadMapText(NULL, "assets/maps/level1.map") == false);
  assert(loadMapText(&m, NULL) == false);
  assert(loadMapText(&m, "/tmp/doomcast_missing_xyz.map") == false);

  const char *const badTexts[] = {
      "",
      "   \n\t\r\n",
      "1 1 1\n1 0\n1 1 1\n",                  /* non rectangulaire */
      "1 1 1\n1 abc 1\n1 1 1\n",              /* token non numerique */
      "1 1 1\n1 1x 1\n1 1 1\n",               /* suffixe invalide */
      "1 1 1\n1 -1 1\n1 1 1\n",               /* negatif */
      "1 1 1\n1 256 1\n1 1 1\n",              /* > 255 */
      "1 1 1\n1 99999999999999999999999 1\n1 1 1\n", /* ERANGE */
      "1 1\n1 1\n",                           /* < MAP_MIN_DIM */
      "1 0 1\n1 0 1\n1 1 1\n",                /* bordure haut ouverte */
      "1 1 1\n1 0 1\n1 0 1\n",                /* bordure bas ouverte */
      "1 1 1\n0 0 1\n1 1 1\n",                /* bordure gauche ouverte */
      "1 1 1\n1 0 0\n1 1 1\n",                /* bordure droite ouverte */
      "1 1 1\n1 1 1\n1 1 1\n",                /* aucune case vide */
  };

  for (size_t i = 0; i < sizeof(badTexts) / sizeof(badTexts[0]); i++) {
    writeTextFile(tmpPath, badTexts[i]);
    assert(loadMapText(&m, tmpPath) == false);
    assert(m.tiles == NULL);
  }

  /* Octet nul au milieu d'un fichier texte */
  const uint8_t nulPayload[] = {'1', ' ', '1', ' ', '1', '\n', '1', '\0', '1', '\n', '1', ' ', '1', ' ', '1', '\n'};
  writeBinaryBytes(tmpPath, nulPayload, sizeof(nulPayload));
  assert(loadMapText(&m, tmpPath) == false);
  assert(m.tiles == NULL);

  remove(tmpPath);
  printf("[PASS] Tous les chemins d'erreur du parseur texte (15 cas)\n");
}

static void testBinaryErrorPaths(void) {
  const char *tmpPath = "/tmp/doomcast_bad_bin.bmap";
  Map m = {0};

  assert(loadMapBinary(NULL, "assets/maps/level1.bmap") == false);
  assert(loadMapBinary(&m, NULL) == false);
  assert(saveMapBinary(NULL, tmpPath) == false);
  assert(saveMapBinary(&m, tmpPath) == false); /* map vide */
  assert(saveMapBinary(&m, NULL) == false);

  /* 1. En-tete tronque */
  const uint8_t shortHdr[] = {'D', 'M', 'A', 'P', 1, 3};
  writeBinaryBytes(tmpPath, shortHdr, sizeof(shortHdr));
  assert(loadMapBinary(&m, tmpPath) == false);

  /* 2. Mauvais magic */
  const uint8_t badMagic[] = {'B', 'A', 'D', '!', 1, 3, 0, 0, 0, 3, 0, 0, 0,
                              1, 1, 1, 1, 0, 1, 1, 1, 1};
  writeBinaryBytes(tmpPath, badMagic, sizeof(badMagic));
  assert(loadMapBinary(&m, tmpPath) == false);

  /* 3. Mauvaise version */
  const uint8_t badVer[] = {'D', 'M', 'A', 'P', 2, 3, 0, 0, 0, 3, 0, 0, 0,
                            1, 1, 1, 1, 0, 1, 1, 1, 1};
  writeBinaryBytes(tmpPath, badVer, sizeof(badVer));
  assert(loadMapBinary(&m, tmpPath) == false);

  /* 4. Dimensions trop petites (< 3) */
  const uint8_t smallDim[] = {'D', 'M', 'A', 'P', 1, 2, 0, 0, 0, 3, 0, 0, 0,
                              1, 1, 1, 1, 1, 1};
  writeBinaryBytes(tmpPath, smallDim, sizeof(smallDim));
  assert(loadMapBinary(&m, tmpPath) == false);

  /* 5. Dimensions gigantesques / integer overflow (0xFFFFFFFF x 0xFFFFFFFF) */
  const uint8_t hugeDim[] = {'D', 'M', 'A', 'P', 1, 0xFF, 0xFF, 0xFF, 0xFF,
                             0xFF, 0xFF, 0xFF, 0xFF};
  writeBinaryBytes(tmpPath, hugeDim, sizeof(hugeDim));
  assert(loadMapBinary(&m, tmpPath) == false);

  /* 6. EOF premature dans le payload (3x3 mais 8 octets au lieu de 9) */
  const uint8_t eofEarly[] = {'D', 'M', 'A', 'P', 1, 3, 0, 0, 0, 3, 0, 0, 0,
                              1, 1, 1, 1, 0, 1, 1, 1};
  writeBinaryBytes(tmpPath, eofEarly, sizeof(eofEarly));
  assert(loadMapBinary(&m, tmpPath) == false);

  /* 7. Octet superflu en fin de fichier */
  const uint8_t extraByte[] = {'D', 'M', 'A', 'P', 1, 3, 0, 0, 0, 3, 0, 0, 0,
                               1, 1, 1, 1, 0, 1, 1, 1, 1, 99};
  writeBinaryBytes(tmpPath, extraByte, sizeof(extraByte));
  assert(loadMapBinary(&m, tmpPath) == false);

  /* 8. Carte ouverte dans binaire */
  const uint8_t openMap[] = {'D', 'M', 'A', 'P', 1, 3, 0, 0, 0, 3, 0, 0, 0,
                             1, 0, 1, 1, 0, 1, 1, 1, 1};
  writeBinaryBytes(tmpPath, openMap, sizeof(openMap));
  assert(loadMapBinary(&m, tmpPath) == false);

  assert(m.tiles == NULL);
  remove(tmpPath);
  printf("[PASS] Tous les chemins d'erreur du parseur binaire DMAP (8 cas)\n");
}

static void testEngineIntegrationHeadless(void) {
  Map m = {0};
  assert(loadMapText(&m, "assets/maps/rect_arena.map") == true);

  Renderer r = {0};
  r.width = 320;
  r.height = 200;
  r.pixels = calloc((size_t)r.width * (size_t)r.height, sizeof(Color));
  assert(r.pixels != NULL);
  assert(generateFallBackTexture(&r.textures[TEX_WALL], TEX_WALL) == true);
  assert(generateFallBackTexture(&r.textures[TEX_FLOOR], TEX_FLOOR) == true);
  assert(generateFallBackTexture(&r.textures[TEX_CEIL], TEX_CEIL) == true);

  Player pl;
  initPlayer(&pl);

  clearFrameBuffer(&r, DARKGRAY, GRAY);
  castFloorCeiling(&pl, &r);
  castRays(&pl, &r, &m);
  shootPlayer(&pl, &m);
  assert(pl.shoot_timer == 10);

  /* Gardes NULL sur le moteur */
  castRays(&pl, &r, NULL);
  shootPlayer(&pl, NULL);
  movePlayer2(&pl, NULL);

  freeRenderer(&r);
  freeMap(&m);
  printf("[PASS] Integration moteur headless sur carte dynamique 12x7\n");
}

int main(void) {
  SetTraceLogLevel(LOG_NONE);
  testNominalTextAndBounds();
  testReallocGrowthStress();
  testBinaryRoundTripAndAsset();
  testAtomicityAndReload();
  testTextErrorPaths();
  testBinaryErrorPaths();
  testEngineIntegrationHeadless();
  printf("ALL MAP LOADER TESTS PASSED (0 leaks / 0 UB expected under ASan+UBSan)\n");
  return 0;
}
