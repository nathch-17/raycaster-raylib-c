# PROJECT_STATE — Mémoire Compressée (< 50 lignes)

- **Projet :** `doomcast` (Moteur Raycaster 2.5D en C / Raylib / GNU Make / Emscripten)
- **Dépôt :** `https://github.com/nathch-17/raycaster-raylib-c` (`main` <- `dev` <- `feat/*`) · **Project `#4` :** `https://github.com/users/nathch-17/projects/4`
- **Branche active :** `feat/map-loader` (issue `#8`, **À tester / Valgrind (Review)**)
- **Jalon courant :** `M3 — Architecture Système & Outillage` (M1 `#4` sur `main` `eae6e83` ; M2 `#5`, `#6`, `#7` sur `dev`, prêt pour promotion `dev -> main`)
- **Prochaine étape :** Tester `./test` en jeu, commiter, pousser et ouvrir PR vers `dev` (`Closes #8`), puis attaquer `#9` (`feat/telemetry-hud`).

## Architecture & Fichiers Actifs
- **Gouvernance :** `AGENTS.md`, `docs/KANBAN.md`, `PROJECT_STATE.md`, `.gitignore`
- **Obsidian :** `notes_vault/Projets/doomcast/{KANBAN.md,00-Synthese-doomcast.md}`
- **Build :** `Makefile` (`all` -> `test`, `asan` -> `test_asan`, `valgrind`, `web` `--preload-file assets`, `check-assets`, `test-assets`, `test-map`, `clean`, `fclean`, `re`, `-Wall -Wextra -Werror`)
- **Core :**
  - `include/game.h`, `src/game.c` (`SCREEN_W=1920`, `SCREEN_H=1200`, `currentMap`, `updateDrawFrame`, boucle natif/WASM avec `Renderer`)
  - `include/renderer.h`, `src/renderer.c` (`TEX_SIZE=64`, `MAX_TEXTURES=4`, `TextureId`, `TextureCPU *pixels`, `Renderer`, `initRenderer`, `freeRenderer`, `loadTextureFromPNG`, `freeTextureCPU`, `generateFallBackTexture`, `clearFrameBuffer`, `putPixel`, `presentFrameBuffer`, `drawTexturedColumn`)
  - `include/map.h`, `src/map.c` (`TILE_SIZE=8`, `MAP_MIN_DIM=3`, `MAP_MAX_DIM=1024`, `Map {uint8_t *tiles, width, height}`, `freeMap`, `mapGetTile`, `loadMapText`, `loadMapBinary`, `saveMapBinary`)
  - `include/player.h`, `src/player.c` (`Player`, `initPlayer`, `movePlayer2(Player*, const Map*)`, `shootPlayer(Player*, const Map*)`)
  - `include/raycaster.h`, `src/raycaster.c` (`RayHit`, `castSingleRay`, `castRays(Player*, Renderer*, const Map*)`, `castFloorCeiling(Player*, Renderer*)`)
  - `include/hud.h`, `src/hud.c` (`drawHud(Player*, const Map*)`, `drawMinimap(Player*, const Map*)`, `drawWeapon`, `drawCrosshair`)
- **Assets :** `assets/textures/{walls,flats}/` (16 PNG `64x64` RGBA + `CREDITS.md`), `assets/maps/` (`level1.map`, `level1.bmap`, `rect_arena.map`)

## Roadmap Résumée
- **M1 — Socle Moteur 3D :** Terminé (`main` `eae6e83`)
- **M2 — Rendu Logiciel & Textures :** Terminé sur `dev` (`#5` `PR #11`, `#6` `PR #14`/`#15`, `#7` `PR #17` — prêt pour promotion `dev -> main`)
- **M3 — Architecture Système & Outillage :** En cours (`#8` en revue sur `feat/map-loader`, `#9` en backlog `feat/telemetry-hud`)
- **M4 — Déploiement Portfolio :** Backlog (`feat/wasm-demo`)

## Règles Actives (Strict)
1. **80/20 :** Zone A (layout mémoire, framebuffer, DDA/wallX, parsing/alloc) codée 100 % à la main par l'utilisateur.
2. **Gitflow :** Aucun commit direct sur `main` ou `dev` ; branches `feat/*` depuis `dev` ; merge `dev -> main` par Milestone.
3. **Gate Dev :** `make re` (`-Wall -Wextra -Werror`) + Valgrind / ASan sans fuite avant merge vers `dev`.
4. **Sync :** Mettre à jour `docs/KANBAN.md`, `notes_vault/Projets/doomcast/` et ce fichier (`< 50` lignes) à chaque tâche.
