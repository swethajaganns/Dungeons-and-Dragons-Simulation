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
  recipient->health -= damage;

  printf("%s dealt %d damage to %s using their %s!\n",
      attackerName, damage, recipientName, attacker.weapon.item.name);
  return;
}

void useItem(Player *player, int index) {
  if (index < 0 || index >= player->inventoryCount) {
    printf("Invalid item.\n");
    return;
  }
  HealingItem *healingItem = &player->inventory[index];
  printf("Used %s and regained %d health!", healingItem->item.name, healingItem->healing);

  player->entity.health += healingItem->healing;
  for (int i = index; i < player->inventoryCount - 1; i++) {
    player->inventory[i] = player->inventory[i + 1];
  }

  player->inventoryCount--;
}