dndgame: src/dndgame.c src/combat.c src/entities.c src/item.c src/shop.c\
				 src/combat.h src/entities.h src/item.h src/shop.h
	gcc -o dndgame src/dndgame.c src/combat.c src/entities.c src/item.c src/shop.c

gametest: src/dndgame_debug.c src/combat.c src/entities.c src/item.c src/shop.c\
				 src/combat.h src/entities.h src/item.h src/shop.h
	gcc -o gametest --coverage src/dndgame_debug.c src/combat.c src/entities.c src/item.c src/shop.c