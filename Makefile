
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g -I include
LDFLAGS = -lraylib -lm -Wl,-rpath=/usr/local/lib
NAME = test
SRC = src/game.c src/map.c src/player.c src/raycaster.c src/hud.c src/renderer.c
OBJ = $(SRC:.c=.o)

# --- Configuration Web (Emscripten) ---
# Vérifiez que ce chemin pointe bien vers le dossier src de raylib compilé pour le web
RAYLIB_WEB_PATH = $(HOME)/raylib/src
WEB_NAME = index.html

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -o $(NAME)

asan:
	$(CC) -Wall -Wextra -Werror -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer -I include $(SRC) $(LDFLAGS) -o $(NAME)_asan
	@echo "Lancer avec : ./$(NAME)_asan"

valgrind: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(NAME)

# Nouvelle règle pour compiler la version Web
web:
	emcc -o $(WEB_NAME) $(SRC) -Os -Wall -Wextra -Werror \
		-Iinclude \
		-I$(RAYLIB_WEB_PATH) \
		$(RAYLIB_WEB_PATH)/libraylib.web.a \
		-s USE_GLFW=3 \
		-s ASYNCIFY \
		-DPLATFORM_WEB \
		--preload-file assets

check-assets:
	@echo "Vérification des assets PNG et cartes requis..."
	@for f in \
		assets/textures/walls/wall_bricks_rust.png \
		assets/textures/flats/floor_tile_gray.png \
		assets/textures/flats/ceiling_panel_gray.png \
		assets/maps/level1.map \
		assets/maps/level1.bmap; do \
		test -f "$$f" || { echo "ERREUR: asset manquant: $$f" >&2; exit 1; }; \
	done
	@echo "Assets par défaut OK — total PNG sous assets/textures/: $$(find assets/textures -type f -name '*.png' | wc -l)"

test-assets:
	$(CC) -Wall -Wextra -Werror -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer -I include \
		tests/test_png_loader.c src/renderer.c src/raycaster.c src/map.c src/player.c $(LDFLAGS) -o tests/test_png_loader
	./tests/test_png_loader

test-map:
	$(CC) -Wall -Wextra -Werror -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer -I include \
		tests/test_map_loader.c src/map.c src/raycaster.c src/renderer.c src/player.c $(LDFLAGS) -o tests/test_map_loader
	./tests/test_map_loader

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME) $(NAME)_asan tests/test_png_loader tests/test_map_loader index.html index.js index.wasm index.data

re: fclean all

.PHONY: all asan valgrind web check-assets test-assets test-map clean fclean re
