#include <stdlib.h>
#include <stdio.h>
#include "entities.h"

void attack(Entity attacker, Entity *recipient) {
  char *attackerName = (attacker.type == PLAYER) ? "You" : attacker.name;
  char *recipientName = (recipient->type == PLAYER) ? "you" : recipient->name;

  int atk = (rand() % 20) + 1;
  if (atk <= recipient->armor.defence) {
    printf("The attack missed!");
    return;
  }
  int damage = (rand() % attacker.weapon.damage) + 1;
  recipient->health -= attacker.weapon.damage;

  printf("%s dealt %d damage to %s using their %s!\n",
      attackerName, damage, recipientName, attacker.weapon.item.name);
  return;
}

void useItem(Player *player, Item *item) {
  switch (item->type) {
    case HEALING:
      Item_healing *healingItem = (Item_healing*)item;
      player->entity.health += healingItem->healing;
      printf("You regained %d health from the %s!\n", healingItem->healing, healingItem->item.name);
      break;
    default:
      printf("The %s doesn't seem to do much.", healingItem->item.name);
      break;
  }

  return;
}

void printInventory(Player player) {
  int inventoryLength = sizeof(player.inventory) / sizeof(player.inventory[0]);
  puts("-----Inventory-----");
  for (int i = 0; i < inventoryLength; i++) {
    printf("%d. %s\n", i + 1, player.inventory[i]);
  }
  return;
}