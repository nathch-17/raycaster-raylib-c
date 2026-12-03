# AGENTS.md — Pointeur Universel d'Orchestration IA (`doomcast`)

Tout agent IA (`agy`, sous-agents ou assistants de code) opérant sur ce dépôt **DOIT** suivre cet ordre avant toute action :

1. **Lire les sources de vérité :**
   - `PROJECT_STATE.md` (mémoire compressée `< 50` lignes : état courant, jalon actif, signatures publiques)
   - `docs/KANBAN.md` (roadmap par Milestones et état des tâches)
   - `/home/nath/.gemini/config/skills/mentor-80-20-obsidian/SKILL.md` (méthode 80/20 + mémoire Obsidian)

---

## Règle 1 — Mentorat 80/20 Obligatoire (`mentor-80-20-obsidian`)

- **Zone A — Noyau Dur (20 % du code = 80 % de la valeur cognitive) -> 100 % À LA MAIN PAR L'UTILISATEUR :**
  - Interdiction stricte de livrer la solution algorithmique complète (ex. maths DDA, calcul de `wallX` / `texX` / `texY`, raycasting horizontal sol/plafond, parseur binaire/texte avec `malloc`/`realloc`, gestion du framebuffer `Color *` et des ressources CPU/GPU).
  - Fournir uniquement : spécifications, schéma du layout mémoire, signatures/squelettes de headers (`.h`) et guidage socratique étape par étape.
  - En cas de bug ou d'erreur de compilation/Valgrind : expliquer la cause mécanique (mémoire, pointeurs, compilateur) et poser une question ciblée avant toute correction partielle.
- **Zone B — Accélération & Plomberie (80 % du volume = 20 % de valeur cognitive) -> DÉLÉGUÉ À L'IA APRÈS VALIDATION ZONE A :**
  - Une fois que l'utilisateur a écrit et fait compiler son prototype Zone A, l'IA peut générer ou compléter : `Makefile`, cibles de diagnostic (`valgrind`, ASan/UBSan), tests, outillage CLI/benchmarks, formatage HUD secondaire et documentation.

---

## Règle 2 — Protocole Git Obligatoire (Gitflow Simplifié)

Architecture des branches : **`main` <- `dev` <- `feat/*` | `fix/*` | `refactor/*` | `docs/*`**

- **Interdiction absolue** de commiter ou pousser directement sur `main` ou `dev`.
- Chaque carte du Kanban doit être développée sur une branche dédiée créée depuis `dev` à jour :
  - `feat/<nom>` (fonctionnalité), `fix/<nom>` (correctif), `refactor/<nom>` (refactoring), `docs/<nom>` (documentation).
- **Commits conventionnels obligatoires :**
  - `feat(<scope>): ...`, `fix(<scope>): ...`, `refactor(<scope>): ...`, `docs(<scope>): ...`, `chore(<scope>): ...`.
- **Gate Qualité avant tout `merge` vers `dev` :**
  1. Compilation native propre avec `make re` (`-Wall -Wextra -Werror`, zéro warning, zéro erreur).
  2. Vérification mémoire sans fuite ni erreur d'accès sous Valgrind (`valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./test`) et/ou AddressSanitizer (`-fsanitize=address,undefined`).
  3. Mise à jour de `PROJECT_STATE.md` (`< 50` lignes) et des tableaux Kanban.
- **Promotion `dev` -> `main` :** uniquement lors de la validation complète d'un Milestone (**M2**, **M3**, **M4**).

---

## Règle 3 — Synchronisation Automatique Kanban (GitHub Project `#4`), `PROJECT_STATE.md` & Obsidian

À chaque **début** et **fin** de tâche, mettre à jour simultanément :
1. **`docs/KANBAN.md`**, **`notes_vault/Projets/doomcast/KANBAN.md`** et le **GitHub Project `#4`** (`https://github.com/users/nathch-17/projects/4`, `projectId`: `PVT_kwHODc0kuM4BufOE`, `Status` `fieldId`: `PVTSSF_lAHODc0kuM4BufOEzhsjgi8`) via `gh project item-edit` :
   - Début de tâche : déplacer la carte vers **`En cours (In Progress)`** (`e61940e4`).
   - Fin d'implémentation (code prêt pour contrôle) : déplacer vers **`À tester / Valgrind (Review)`** (`16f34ff4`), pousser la branche et ouvrir une PR ciblant **`dev`** avec `Closes #<X>`.
   - Après passage `make re` + Valgrind/ASan et merge dans `dev` : vérifier le passage vers **`Terminé (Done)`** (`c4d1d892`) et cocher les cases dans l'issue `#<X>`.
2. **`PROJECT_STATE.md`** : garder strictement sous 50 lignes (compacter les jalons clôturés).
3. **Mémoire Obsidian (`notes_vault/Projets/doomcast/`) :**
   - Mettre à jour la fiche de synthèse `00-Synthese-doomcast.md` à chaque clôture de tâche.
   - Si un concept système/C clé est validé, créer ou enrichir une note dans `notes_vault/` selon le modèle `templates/fiche-concept-obsidian.md` du skill `mentor-80-20-obsidian`.
