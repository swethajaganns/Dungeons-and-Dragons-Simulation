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

/* HealingItem *createHealing(int id) {
  HealingItem *healingItem = malloc(sizeof(HealingItem));
  healingItem = createItem(id);
  return healingItem;
} */

void printInventory(Item *inventory[], int inventoryCount) {
  puts("-----Inventory-----");
  for (int i = 0; i < INVENTORY_SIZE; i++) {
    if (i > inventoryCount - 1) {
      printf("%d. \n", i + 1);
    } else {
      printf("%d. %s\n", i + 1, inventory[i]->name);
    }
  }
  
  return;
}

Item *createItem2(int id) {
  FILE *items = fopen("./data/items.txt", "r");
  if (items == NULL) {
    return NULL;
  }

  int currentId;
  while (fscanf(items, "%d,", &currentId) != -1) {
    if (currentId == id) {
      char name[NAMELENGTH];
      int type;
      fscanf(items, "%[^,],%d,", name, &type);

      Item item;
      item.type = type;
      strcpy(item.name, name);

      switch (type) {
        case 0:
          break;
        case 1:
          int healing;
          fscanf(items, "%d", &healing);

          HealingItem *healingItem = malloc(sizeof(HealingItem));
          healingItem->item = item;
          healingItem->healing = healing;
          fclose(items);
          return (Item*)healingItem;
      }
    }
  }

  fclose(items);
  return NULL;
}
