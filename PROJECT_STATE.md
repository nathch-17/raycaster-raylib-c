# PROJECT_STATE — Mémoire Compressée (< 50 lignes)

- **Projet :** `doomcast` (Moteur Raycaster 2.5D en C / Raylib / GNU Make / Emscripten)
- **Dépôt :** `https://github.com/nathch-17/raycaster-raylib-c` (`main` <- `dev` <- `feat/*`) · **Project `#4` :** `https://github.com/users/nathch-17/projects/4`
- **Branche active :** `feat/floor-ceiling-casting` (issue `#6`, **En cours (In Progress)**)
- **Jalon courant :** `M2 — Rendu Logiciel & Textures` (M1 `#4` validé sur `main` `eae6e83` ; `#5` mergé via `PR #11`)
- **Prochaine étape :** Implémenter Zone A de `#6` (textures procédurales sol/plafond `textures[1..2]` + `castFloorCeiling` scanline dans `src/raycaster.c`), puis passer le gate `make re` + ASan/Valgrind avant PR vers `dev` (`Closes #6`).

## Architecture & Fichiers Actifs
- **Gouvernance :** `AGENTS.md`, `docs/KANBAN.md`, `PROJECT_STATE.md`, `.gitignore`
- **Obsidian :** `notes_vault/Projets/doomcast/{KANBAN.md,00-Synthese-doomcast.md}`
- **Build :** `Makefile` (`all` -> `test`, `asan` -> `test_asan`, `valgrind`, `web`, `clean`, `fclean`, `re`, `-Wall -Wextra -Werror`)
- **Core :**
  - `include/game.h`, `src/game.c` (`SCREEN_W=1920`, `SCREEN_H=1200`, `updateDrawFrame`, boucle natif/WASM avec `Renderer`)
  - `include/renderer.h`, `src/renderer.c` (`TEX_SIZE=64`, `MAX_TEXTURES=4`, `TextureCPU`, `Renderer`, `initRenderer`, `freeRenderer`, `clearFrameBuffer`, `putPixel`, `presentFrameBuffer` via `DrawTexturePro`, `generateProceduralTextures`, `drawTexturedColumn`)
  - `include/map.h`, `src/map.c` (`MAP_WIDTH=20`, `MAP_HEIGHT=20`, `TILE_SIZE=8`, `extern int map[20][20]`)
  - `include/player.h`, `src/player.c` (`Player`, `initPlayer`, `movePlayer2`, `shootPlayer`)
  - `include/raycaster.h`, `src/raycaster.c` (`RayHit`, `castSingleRay` DDA + `wallX`, `castRays(Player*, Renderer*)`, `drawWallSlice`)
  - `include/hud.h`, `src/hud.c` (`drawHud`, `drawMinimap`, `drawWeapon`, `drawCrosshair`)
- **Assets :** `assets/texture/wall-brick.png`

## Roadmap Résumée
- **M1 — Socle Moteur 3D :** Terminé (`main` `eae6e83`)
- **M2 — Rendu Logiciel & Textures :** En cours (`#5` terminé `PR #11`, `#6` en cours sur `feat/floor-ceiling-casting`, `#7` en backlog `feat/png-asset-loader`)
- **M3 — Architecture Système & Outillage :** Backlog (`feat/map-loader`, `feat/telemetry-hud`)
- **M4 — Déploiement Portfolio :** Backlog (`feat/wasm-demo`)

## Règles Actives (Strict)
1. **80/20 :** Zone A (layout mémoire, framebuffer, DDA/wallX, parsing/alloc) codée 100 % à la main par l'utilisateur.
2. **Gitflow :** Aucun commit direct sur `main` ou `dev` ; branches `feat/*` depuis `dev` ; merge `dev -> main` par Milestone.
3. **Gate Dev :** `make re` (`-Wall -Wextra -Werror`) + Valgrind / ASan sans fuite avant merge vers `dev`.
4. **Sync :** Mettre à jour `docs/KANBAN.md`, `notes_vault/Projets/doomcast/` et ce fichier (`< 50` lignes) à chaque tâche.
