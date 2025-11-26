CC = gcc
CFLAGS = -Wall -Wextra -std=c11

SRC = src/main.c \
      src/shop/shop.c \
      src/entity/entity.c \
      src/combat/combat.c

OBJ = $(SRC:.c=.o)

TARGET = game

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

clean:
	rm -f $(OBJ) $(TARGET)
