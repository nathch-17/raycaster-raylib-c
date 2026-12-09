# KANBAN — `doomcast` (C / Raylib)

> Modèle de gouvernance inspiré de `blade-ball-roblox` + méthode `mentor-80-20-obsidian`.  
> **GitHub Project V2 `#4` :** https://github.com/users/nathch-17/projects/4 (`projectId`: `PVT_kwHODc0kuM4BufOE`, `Status` `fieldId`: `PVTSSF_lAHODc0kuM4BufOEzhsjgi8` — options `Backlog`: `3a624d12`, `In Progress`: `e61940e4`, `Review`: `16f34ff4`, `Done`: `c4d1d892`)  
> **Miroir Obsidian :** `notes_vault/Projets/doomcast/KANBAN.md`

## Suivi des Milestones (Jalons)

| Jalon | Intitulé | Statut | Issues / Branches | Critère de validation (DoD) |
| :---: | :--- | :---: | :--- | :--- |
| **M1** | Socle Moteur 3D | Terminé (Done) | `#4` · `main` (`eae6e83`) | Boucle raycasting/DDA de base, murs unis, collisions glissantes, minimap 2D, `make re` propre |
| **M2** | Rendu Logiciel & Textures | En cours | `#5` (`feat/textures-framebuffer`), `#6` (`feat/floor-ceiling-casting`), `#7` (`feat/png-asset-loader`) | Framebuffer CPU + `UpdateTexture`, murs/sols/plafonds texturés, PNG chargés, 0 fuite Valgrind |
| **M3** | Architecture Système & Outillage | Backlog | `#8` (`feat/map-loader`), `#9` (`feat/telemetry-hud`) | Cartes `.map` dynamiques (`malloc`/`realloc`) + erreurs E/S strictes + HUD `F3` (`clock_gettime`) |
| **M4** | Déploiement Portfolio | Backlog | `#10` (`feat/wasm-demo`) | `make web` Emscripten jouable sur GitHub Pages + `README.md` d'architecture avec GIF |

---

## À faire (Backlog)

- [ ] **#8 [M3] `feat/map-loader`** — Parseur de cartes externes `.map` (texte puis binaire) avec allocation dynamique (`malloc`/`realloc`) et gestion stricte des erreurs d'E/S.
  - *Branche cible :* `feat/map-loader` (depuis `dev`) · [Issue #8](https://github.com/nathch-17/raycaster-raylib-c/issues/8)
- [ ] **#9 [M3] `feat/telemetry-hud`** — Overlay `F3` (`clock_gettime` pour `raycast_ms` / `render_ms`, compteur mémoire tas).
  - *Branche cible :* `feat/telemetry-hud` (depuis `dev`) · [Issue #9](https://github.com/nathch-17/raycaster-raylib-c/issues/9)
- [ ] **#10 [M4] `feat/wasm-demo`** — Cible `make web` avec Emscripten pour démo jouable sur GitHub Pages + `README.md` d'architecture avec GIF.
  - *Branche cible :* `feat/wasm-demo` (depuis `dev`) · [Issue #10](https://github.com/nathch-17/raycaster-raylib-c/issues/10)

---

## En cours (In Progress)

*(Aucune carte en cours d'implémentation — `#7` est en revue/tests ci-dessous.)*

---

## À tester / Valgrind (Review)

- [ ] **#7 [M2] `feat/png-asset-loader`** *(Branche active `feat/png-asset-loader` — prêt pour commit & PR vers `dev`)* — Chargement de textures PNG externes depuis `assets/textures/` dans des tampons CPU `Color *` avec fallback et libération propre. ([Issue #7](https://github.com/nathch-17/raycaster-raylib-c/issues/7))
  - **Zone A (Noyau Dur utilisateur) :** `TextureCPU` (`Color *pixels` dynamique), `enum TextureId`, `loadTextureFromPNG`, `freeTextureCPU`, `generateFallBackTexture`, intégration `initRenderer`/`freeRenderer`, gardes `pixels == NULL` dans `drawTexturedColumn`/`castFloorCeiling`.
  - **Zone B (Plomberie IA) :** `tests/test_png_loader.c` (`make test-assets`, 16 PNG + resize 128->64 + erreurs + fallback + double-free + gardes `NULL` + rendu headless), `make check-assets`, `--preload-file assets` dans `web`, fiche Obsidian `03-Gestion-Memoire-Et-Textures.md`.
  - **Gate vérifié :** `make re` (`-Wall -Wextra -Werror`), `make asan`, `make check-assets` (`16` PNG) et `make test-assets` (ASan/LSan + UBSan) OK (`0` warning, `0` fuite, `0` UB ; `valgrind` et `emcc` absents sur la machine).

---

## Terminé (Done)

- [x] **#6 [M2] `feat/floor-ceiling-casting`** (`PR #14` & `PR #15` mergées dans `dev`) — Raycasting horizontal des sols et plafonds texturés (`castFloorCeiling` dans `src/raycaster.c`, `textures[1..2]` dans `src/renderer.c`, test & benchmark ASan/UBSan `23.420 ms/frame`). ([Issue #6](https://github.com/nathch-17/raycaster-raylib-c/issues/6))
- [x] **#5 [M2] `feat/textures-framebuffer`** (`PR #11` mergée dans `dev` & `main`) — `include/renderer.h`, `src/renderer.c`, `DrawTexturePro`, textures procédurales `64x64`, DDA + `wallX` / `texX` / `texY` dans `src/raycaster.c`. ([Issue #5](https://github.com/nathch-17/raycaster-raylib-c/issues/5))
- [x] **#4 [M1] Socle Moteur 3D** (`main` `eae6e83`) — Boucle DDA / raycasting de base, rendu murs unis, collisions glissantes, minimap 2D *(+ tir hitscan, HUD minimal et portage Web initial compilant sous `-Wall -Wextra -Werror`)*. ([Issue #4](https://github.com/nathch-17/raycaster-raylib-c/issues/4))
