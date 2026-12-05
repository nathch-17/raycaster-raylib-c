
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
		-DPLATFORM_WEB

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME) $(NAME)_asan index.html index.js index.wasm index.data

re: fclean all

.PHONY: all asan valgrind web clean fclean re
