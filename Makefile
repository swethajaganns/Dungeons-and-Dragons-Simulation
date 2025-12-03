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

gametest: $(SRC)
	$(CC) $(CFLAGS) --coverage -o gametest $(SRC)

clean:
	rm -f dndgame gametest src/*.o *.gcda *.gcno *.gcov
