CC = gcc
CFLAGS = -Wall -Wextra -std=c11

SRC = src/dndgame.c \
      src/combat.c \
      src/entities.c \
      src/item.c \
      src/shop.c \
      src/save.c

OBJ = $(SRC:.c=.o)

dndgame: $(OBJ)
	$(CC) $(CFLAGS) -o dndgame $(OBJ)

clean:
	rm -f dndgame src/*.o src/*/*.o
