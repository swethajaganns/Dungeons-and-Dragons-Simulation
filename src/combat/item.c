#include <stdlib.h>
#include <stdio.h>
#include "entities.h"

void printInventory(HealingItem inventory[], int *count) {
  puts("-----Inventory-----");
  for (int i = 0; i < *count; i++) {
    printf("%d. %s", i, inventory[i].item.name);
  }
  
  return;
}

void addItem(Player *player, HealingItem item) {
  if (player->inventoryCount >= INVENTORY_SIZE) {
    printf("Inventory full.");
    return;
  }

  player->inventory[player->inventoryCount] = item;
  player->inventoryCount++;
  return;
}