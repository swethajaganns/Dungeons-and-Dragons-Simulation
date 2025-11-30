#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "entities.h"
#include "item.h"
#include "combat.h"

int main(int argc, char *argv[]) {
  // Check for --help flag
  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    print_help();
    return 0;
  }

  srand(time(NULL));
  
  Item *sword = createItem(1);
  Item *plate = createItem(2);
  Item *soup = createItem(0);

  Entity player_entity = createEntity("Player", PLAYER, 20);
  CombatEntity player_combat = createCEntity(player_entity, (ToolItem*)sword, (ArmorItem*)plate);
  Player player = createPlayer(player_combat);
  addItem(&player, soup);

  Entity orc_entity = createEntity("Orc", ENEMY, 10);
  CombatEntity orc = createCEntity(orc_entity, (ToolItem*)sword, (ArmorItem*)plate);

  combat(&player, &orc);

  return EXIT_SUCCESS;
}