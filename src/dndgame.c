#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "entities.h"
#include "item.h"
#include "combat_io.h"

int main() {
  srand(time(NULL));

  Item sword_item = createItem("Sword", EQUIPMENT);
  Item plate_item = createItem("Plate", EQUIPMENT);
  Item soup_item = createItem("Soup", HEALING);
  ToolItem sword = createTool(sword_item, 10);
  ArmorItem plate = createArmor(plate_item, 10);
  HealingItem soup = createHealing(soup_item, 10);


  Entity player_entity = createEntity("Player", PLAYER, 20);
  CombatEntity player_combat = createCEntity(player_entity, sword, plate);
  HealingItem inventory[INVENTORY_SIZE];
  for (int i = 0; i < INVENTORY_SIZE; i++) {
    inventory[i] = soup;
  }
  Player player = createPlayer(player_combat, inventory, INVENTORY_SIZE);

  Entity orc_entity = createEntity("Orc", ENEMY, 10);
  CombatEntity orc = createCEntity(orc_entity, sword, plate);

  combat_run(&player, &orc);
  return EXIT_SUCCESS;
}