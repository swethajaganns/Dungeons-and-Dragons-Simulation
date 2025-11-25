#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "entities.h"

Item createItem(char *name, ItemType type) {
  Item item;
  if (strlen(name) > NAMELENGTH || strlen(name) <= 0) {
    fprintf(stderr, "Invalid name\n");
    item = (Item){'\0', type};
    return item;
  }

  item.type = type;
  strcpy(item.name, name);
  
  return item;
}

ToolItem createTool(Item item, int damage) {
  ToolItem tool;
  tool = (ToolItem){item, damage};
  return tool;
}

ArmorItem createArmor(Item item, int defence) {
  ArmorItem armor;
  armor = (ArmorItem){item, defence};
  return armor;
}

HealingItem createHealing(Item item, int healing) {
  HealingItem healingItem;
  healingItem = (HealingItem){item, healing};
  return healingItem;
}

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