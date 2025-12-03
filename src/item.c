#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "entities.h"

ItemType getItemType(int type_int);

/* Format: ID name type [data] */
Item *createItem(int id) {
  FILE *items = fopen("./data/items.txt", "r");
  if (items == NULL) {
    return NULL;
  }

  int currentId;
  while (fscanf(items, "%d", &currentId) != EOF) {
    if (currentId == id) {
      char name[NAMELENGTH];
      int type_int;
      fscanf(items, "%s", name);
      fscanf(items, "%d", &type_int);

      Item item;
      item.type = getItemType(type_int);
      strcpy(item.name, name);
      switch (item.type) {
        // data format: cost damage
        case TOOL:
          int damage, cost;
          fscanf(items, "%d", &cost);
          fscanf(items, "%d", &damage);

          ToolItem *toolItem = malloc(sizeof(ToolItem));
          toolItem->item = item;
          toolItem->cost = cost;
          toolItem->damage = damage;
          fclose(items);
          return (Item*)toolItem;
        // data format: cost damage
        case ARMOR:
          int defence;
          fscanf(items, "%d", &cost);
          fscanf(items, "%d", &defence);

          ArmorItem *armorItem = malloc(sizeof(ArmorItem));
          armorItem->item = item;
          armorItem->cost = cost;
          armorItem->defence = defence;
          fclose(items);
          return (Item*)armorItem;
        // data format: healing
        case HEALING:
          int healing;
          fscanf(items, "%d", &healing);

          HealingItem *healingItem = malloc(sizeof(HealingItem));
          healingItem->item = item;
          healingItem->healing = healing;
          fclose(items);
          return (Item*)healingItem;
      }
    }

    int c = fgetc(items);
    while (c != '\n' && c != EOF) {
      c = fgetc(items);
    }
  }

  fclose(items);
  return NULL;
}

ItemType getItemType(int type_int) {
  ItemType type;
  switch (type_int) {
    case 0:
      type = TOOL;
      break;
    case 1:
      type = ARMOR;
      break;
    case 2:
      type = HEALING;
      break;
  }

  return type;
}

void printInventory(Item *inventory[], int inventoryCount) {
  puts("-----Inventory-----");
  for (int i = 0; i < INVENTORY_SIZE; i++) {
    printf("%d. ", i + 1);
    if (i <= inventoryCount - 1) {
      printItem(inventory[i]);
    }

    puts("");
  }
  
  return;
}

void printItem(Item *item) {
  for (int i = 0; i < strlen(item->name); i++) {
    char item_c = item->name[i];
    if (item_c == '$') {
      putchar(' ');
    } else {
      putchar(item_c);
    }
  }
}

void clearInventory(Item *inventory[], int inventoryCount) {
  for (int i = 0; i < inventoryCount; i++) {
    free(inventory[i]);
  }

  return;
}
