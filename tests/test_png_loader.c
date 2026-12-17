#include "map.h"
#include "player.h"
#include "raycaster.h"
#include "renderer.h"
#include <assert.h>
#include <raylib.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static bool hasNonZeroPixel(const TextureCPU *tex) {
    size_t count = (size_t)tex->width * (size_t)tex->height;
    for (size_t i = 0; i < count; i++) {
        Color c = tex->pixels[i];
        if (c.r != 0 || c.g != 0 || c.b != 0 || c.a != 0) {
            return true;
        }
    }
    return false;
}

static void testLoadAllProjectPNGs(void) {
    static const char *const kPngPaths[16] = {
        "assets/textures/walls/wall_brick_panel.png",
        "assets/textures/walls/wall_bricks_rust.png",
        "assets/textures/walls/wall_concrete_dark.png",
        "assets/textures/walls/wall_concrete_rust.png",
        "assets/textures/walls/wall_corroded.png",
        "assets/textures/walls/wall_hazard_red.png",
        "assets/textures/walls/wall_hazard_yellow.png",
        "assets/textures/walls/wall_metal_panel.png",
        "assets/textures/flats/ceiling_light_cool.png",
        "assets/textures/flats/ceiling_light_cross.png",
        "assets/textures/flats/ceiling_panel_gray.png",
        "assets/textures/flats/ceiling_plate.png",
        "assets/textures/flats/floor_grunge_red.png",
        "assets/textures/flats/floor_metal_gray.png",
        "assets/textures/flats/floor_tile_gray.png",
        "assets/textures/flats/floor_tile_sand.png",
    };

    for (size_t i = 0; i < sizeof(kPngPaths) / sizeof(kPngPaths[0]); i++) {
        TextureCPU tex = {0};
        assert(loadTextureFromPNG(&tex, kPngPaths[i]) == true);
        assert(tex.width == TEX_SIZE);
        assert(tex.height == TEX_SIZE);
        assert(tex.pixels != NULL);
        assert(hasNonZeroPixel(&tex) == true);

        freeTextureCPU(&tex);
        assert(tex.pixels == NULL);
        assert(tex.width == 0);
        assert(tex.height == 0);
    }
    printf("[PASS] 16 PNG (walls + flats) chargés, vérifiés et libérés\n");
}

static void testResize128To64(void) {
    const char *tmpPath = "/tmp/doomcast_test_resize_128.png";
    Image big = GenImageColor(128, 128, PURPLE);
    assert(big.data != NULL);
    assert(ExportImage(big, tmpPath) == true);
    UnloadImage(big);

    TextureCPU tex = {0};
    assert(loadTextureFromPNG(&tex, tmpPath) == true);
    assert(tex.width == TEX_SIZE);
    assert(tex.height == TEX_SIZE);
    assert(tex.pixels != NULL);

    Color sample = tex.pixels[0];
    assert(sample.r == PURPLE.r && sample.g == PURPLE.g &&
           sample.b == PURPLE.b && sample.a == PURPLE.a);

    freeTextureCPU(&tex);
    remove(tmpPath);
    printf("[PASS] Redimensionnement automatique 128x128 -> 64x64 OK\n");
}

static void testErrorPathsAndAtomicity(void) {
    TextureCPU tex = {0};

    assert(loadTextureFromPNG(NULL, "assets/textures/walls/wall_bricks_rust.png") == false);
    assert(loadTextureFromPNG(&tex, NULL) == false);
    assert(loadTextureFromPNG(&tex, "assets/textures/does_not_exist.png") == false);
    assert(tex.pixels == NULL);
    assert(tex.width == 0);
    assert(tex.height == 0);

    assert(loadTextureFromPNG(&tex, "assets/textures/walls/wall_bricks_rust.png") == true);
    Color *originalPtr = tex.pixels;
    assert(originalPtr != NULL);

    /* Commit à la fin : un échec de rechargement doit préserver l'ancienne texture */
    assert(loadTextureFromPNG(&tex, "assets/textures/does_not_exist.png") == false);
    assert(tex.pixels == originalPtr);
    assert(tex.width == TEX_SIZE);
    assert(tex.height == TEX_SIZE);

    /* Rechargement valide par-dessus un slot déjà occupé : 0 fuite ASan/LSan */
    assert(loadTextureFromPNG(&tex, "assets/textures/flats/floor_tile_gray.png") == true);
    assert(tex.pixels != NULL);
    assert(tex.width == TEX_SIZE);
    assert(tex.height == TEX_SIZE);

    freeTextureCPU(&tex);
    printf("[PASS] Gestion d'erreurs NULL/absent, atomicité et rechargement OK\n");
}

static void testFallbackAndIdempotence(void) {
    assert(generateFallBackTexture(NULL, TEX_WALL) == false);

    const TextureId ids[4] = {TEX_WALL, TEX_FLOOR, TEX_CEIL, (TextureId)99};

    for (size_t i = 0; i < 4; i++) {
        TextureCPU tex = {0};
        assert(generateFallBackTexture(&tex, ids[i]) == true);
        assert(tex.width == TEX_SIZE);
        assert(tex.height == TEX_SIZE);
        assert(tex.pixels != NULL);
        assert(tex.pixels[0].a == 255);
        assert(tex.pixels[(TEX_SIZE - 1) * TEX_SIZE].a == 255);

        /* Idempotence de freeTextureCPU */
        freeTextureCPU(&tex);
        freeTextureCPU(&tex);
        assert(tex.pixels == NULL);
        assert(tex.width == 0);
        assert(tex.height == 0);
    }
    freeTextureCPU(NULL);
    printf("[PASS] Fallback procédural (TEX_WALL/FLOOR/CEIL/default) & idempotence OK\n");
}

static void testHeadlessRendererPipeline(void) {
    Renderer r = {0};
    r.width = 320;
    r.height = 200;
    r.pixels = calloc((size_t)r.width * (size_t)r.height, sizeof(Color));
    assert(r.pixels != NULL);

    assert(loadTextureFromPNG(&r.textures[TEX_WALL],
                              "assets/textures/walls/wall_bricks_rust.png") == true);
    assert(loadTextureFromPNG(&r.textures[TEX_FLOOR],
                              "assets/textures/flats/floor_tile_gray.png") == true);
    assert(loadTextureFromPNG(&r.textures[TEX_CEIL],
                              "assets/textures/flats/ceiling_panel_gray.png") == true);

    Map map = {0};
    assert(loadMapText(&map, "assets/maps/level1.map") == true);

    Player pl;
    initPlayer(&pl);

    clearFrameBuffer(&r, DARKGRAY, GRAY);
    castFloorCeiling(&pl, &r);
    castRays(&pl, &r, &map);

    freeMap(&map);
    /* Double freeRenderer : idempotence et 0 fuite ASan/LSan */
    freeRenderer(&r);
    freeRenderer(&r);
    freeRenderer(NULL);

    /* Garde-fous pixels == NULL (aucun crash après freeRenderer) */
    drawTexturedColumn(&r, 0, 100.0f, 0.5f, 0);
    drawTexturedColumn(NULL, 0, 100.0f, 0.5f, 0);
    castFloorCeiling(&pl, &r);
    castFloorCeiling(&pl, NULL);

    assert(r.pixels == NULL);
    assert(r.width == 0);
    assert(r.height == 0);
    for (int i = 0; i < MAX_TEXTURES; i++) {
        assert(r.textures[i].pixels == NULL);
        assert(r.textures[i].width == 0);
        assert(r.textures[i].height == 0);
    }
    printf("[PASS] Pipeline headless (castFloorCeiling + castRays) & double freeRenderer OK\n");
}

int main(void) {
    SetTraceLogLevel(LOG_NONE);
    testLoadAllProjectPNGs();
    testResize128To64();
    testErrorPathsAndAtomicity();
    testFallbackAndIdempotence();
    testHeadlessRendererPipeline();
    printf("ALL PNG LOADER TESTS PASSED (0 leaks / 0 UB expected under ASan+UBSan)\n");
    return 0;
}
