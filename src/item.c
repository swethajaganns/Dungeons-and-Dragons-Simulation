#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "entities.h"

ItemType getType(int type_int);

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
      item.type = getType(type_int);
      strcpy(item.name, name);
      switch (item.type) {
        case TOOL:
          int damage;
          fscanf(items, "%d", &damage);

          ToolItem *toolItem = malloc(sizeof(ToolItem));
          toolItem->item = item;
          toolItem->damage = damage;
          fclose(items);
          return (Item*)toolItem;
          
        case ARMOR:
          int defence;
          fscanf(items, "%d", &defence);

          ArmorItem *armorItem = malloc(sizeof(ArmorItem));
          armorItem->item = item;
          armorItem->defence = defence;
          return (Item*)armorItem;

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

ItemType getType(int type_int) {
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
      for (int c = 0; c < strlen(inventory[i]->name); c++)  {
        char item_c = inventory[i]->name[c];
        if (item_c == '$') {
          putchar(' ');
        } else {
          putchar(item_c);
        }
      }
    }

    puts("");
  }
  
  return;
}