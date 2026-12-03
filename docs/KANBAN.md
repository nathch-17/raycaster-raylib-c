# KANBAN — `doomcast` (C / Raylib)

> Modèle de gouvernance inspiré de `blade-ball-roblox` + méthode `mentor-80-20-obsidian`.  
> Miroir Obsidian : `notes_vault/Projets/doomcast/KANBAN.md`

## Suivi des Milestones (Jalons)

| Jalon | Intitulé | Statut | Branches / Livrables | Critère de validation (DoD) |
| :---: | :--- | :---: | :--- | :--- |
| **M1** | Socle Moteur 3D | Terminé (Done) | `main` (`eae6e83`) | Boucle raycasting/DDA de base, murs unis, collisions glissantes, minimap 2D, `make re` propre |
| **M2** | Rendu Logiciel & Textures | En cours | `feat/textures-framebuffer`, `feat/floor-ceiling-casting`, `feat/png-asset-loader` | Framebuffer CPU + `UpdateTexture`, murs/sols/plafonds texturés, PNG chargés, 0 fuite Valgrind |
| **M3** | Architecture Système & Outillage | Backlog | `feat/map-loader`, `feat/telemetry-hud` | Cartes `.map` dynamiques (`malloc`/`realloc`) + erreurs E/S strictes + HUD `F3` (`clock_gettime`) |
| **M4** | Déploiement Portfolio | Backlog | `feat/wasm-demo` | `make web` Emscripten jouable sur GitHub Pages + `README.md` d'architecture avec GIF |

---

## À faire (Backlog)

- [ ] **[M2] `feat/floor-ceiling-casting`** — Raycasting horizontal des sols et plafonds texturés dans le framebuffer CPU.
  - *Branche cible :* `feat/floor-ceiling-casting` (depuis `dev`)
- [ ] **[M2] `feat/png-asset-loader`** — Chargement de textures PNG externes depuis `assets/textures/` *(harmoniser `assets/texture/wall-brick.png`)* avec libération propre (`UnloadImage` / `free`).
  - *Branche cible :* `feat/png-asset-loader` (depuis `dev`)
- [ ] **[M3] `feat/map-loader`** — Parseur de cartes externes `.map` (texte puis binaire) avec allocation dynamique (`malloc`/`realloc`) et gestion stricte des erreurs d'E/S.
  - *Branche cible :* `feat/map-loader` (depuis `dev`)
- [ ] **[M3] `feat/telemetry-hud`** — Overlay `F3` (`clock_gettime` pour `raycast_ms` / `render_ms`, compteur mémoire tas).
  - *Branche cible :* `feat/telemetry-hud` (depuis `dev`)
- [ ] **[M4] `feat/wasm-demo`** — Cible `make web` avec Emscripten pour démo jouable sur GitHub Pages + `README.md` d'architecture avec GIF.
  - *Branche cible :* `feat/wasm-demo` (depuis `dev`)

---

## En cours (In Progress)

- [ ] **[M2] `feat/textures-framebuffer`** *(Branche active)* — Création de `include/renderer.h` et `src/renderer.c`, framebuffer CPU (`Color*`) + `UpdateTexture`, textures procédurales `64x64`, calcul de `wallX` / `texX` / `texY` dans `raycaster.c`.
  - **Zone A (Noyau Dur utilisateur) :** Layout mémoire framebuffer (`Color*` + `Texture2D`), générateur procédural `64x64`, calcul `wallX`/`texX`/`texY` + tracé colonne par colonne.
  - **Zone B (Plomberie IA après Zone A) :** Cibles Valgrind/ASan dans `Makefile`, tests unitaires de bornes et revue finale.
  - **DoD :** `make re` (`-Wall -Wextra -Werror`) sans warning + Valgrind/ASan 0 fuite.

---

## À tester / Valgrind (Review)

*(Aucune carte en revue pour le moment — déplacer ici après implémentation pour passage `make re` + Valgrind / ASan avant merge sur `dev`.)*

---

## Terminé (Done)

- [x] **[M1] Socle Moteur 3D** (`main` `eae6e83`) — Boucle DDA / raycasting de base, rendu murs unis, collisions glissantes, minimap 2D *(+ tir hitscan, HUD minimal et portage Web initial compilant sous `-Wall -Wextra -Werror`)*.
