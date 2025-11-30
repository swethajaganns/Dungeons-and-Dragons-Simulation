#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "entities.h"

Entity createEntity(char *name, EntityType type, int health) {
  Entity entity;
  if (strlen(name) > NAMELENGTH || strlen(name) <= 0) {
    fprintf(stderr, "Invalid name\n");
    entity = (Entity){type, '\0', health};
    return entity;
  }

  entity.type = type;
  strcpy(entity.name, name);
  entity.health = health;
  return entity;
}

CombatEntity createCEntity(Entity entity, ToolItem *weapon, ArmorItem *armor) {
  CombatEntity c_entity;
  c_entity = (CombatEntity){entity, weapon, armor};
  return c_entity;
}

Player createPlayer(CombatEntity c_entity) {
  Player player;
  player.c_entity = c_entity;
  player.inventoryCount = 0;

  return player;
}

void attack(CombatEntity attacker, CombatEntity *recipient) {

  int atk = (rand() % 20) + 1;
  printf("%s attacks %s with their %s\n",
      attacker.entity.name, recipient->entity.name, attacker.weapon->item.name);
  if (atk <= recipient->armor->defence) {
    puts("The attack missed!");
    return;
  }
  int damage = (rand() % attacker.weapon->damage) + 1;
  recipient->entity.health -= damage;

  printf("%s dealt %d damage to %s using their %s!\n",
      attacker.entity.name, damage, recipient->entity.name, attacker.weapon->item.name);
  return;
}

void useItem(Player *player, int item) {
  int index = item - 1;
  if (index < 0 || index >= player->inventoryCount) {
    printf("%s looked for an item in the wrong place.\n", player->c_entity.entity.name);
    return;
  }

  Item *selectedItem = player->inventory[index];
  switch (selectedItem->type) {
    case HEALING:
      HealingItem *healingItem = (HealingItem*)selectedItem;
      printf("Used %s and regained %d health!\n", healingItem->item.name, healingItem->healing);
      player->c_entity.entity.health += healingItem->healing;
      break;
  }

  for (int i = index; i < player->inventoryCount; i++) {
    player->inventory[i] = player->inventory[i + 1];
  }

  free(selectedItem);
  player->inventoryCount--;
}

void addItem(Player *player, Item *item) {
  if (player->inventoryCount >= INVENTORY_SIZE) {
    printf("Inventory full.");
    return;
  }

  player->inventory[player->inventoryCount] = item;
  player->inventoryCount++;
  return;
}

void freeCombatEntity(CombatEntity *c_entity) {
  free(c_entity->armor);
  free(c_entity->weapon);
  return;
}