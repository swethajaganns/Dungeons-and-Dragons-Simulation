/* item.c handles the logic of creating and displaying items. It is mainly used to read item stats
 * from items.txt, and create a new item on the heap. It also displays items, both individually and
 * as an inventory.
 * 
 * Jack Wyand, Parvini Coonjoobeeharry & Swetha Jagannath, December 3 2025, v1.0.4
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "entities.h"

/*
 * getItemType
 * -----------
 * Converts an integer code from items.txt into an ItemType enum.
 *
 * Parameters:
 *    type_int – raw integer from file (0 = TOOL, 1 = ARMOR, 2 = HEALING)
 *
 * Returns:
 *    Corresponding ItemType value.
 */
ItemType getItemType(int type_int);

/*
 * createItem
 * ----------
 * Creates a dynamically allocated Item, ToolItem, ArmorItem, or HealingItem
 * by reading item data from ./data/items.txt using the provided ID.
 *
 * File Format (per item):
 *    ID  name  type  [extra fields depending on type]
 *
 * TOOL items:
 *    cost damage
 *
 * ARMOR items:
 *    cost defence
 *
 * HEALING items:
 *    healing
 *
 * Behavior:
 *   - searches items.txt for the given ID
 *   - parses the name and type
 *   - allocates the correct struct based on type
 *   - fills its fields based on the data in the file
 *
 * Parameters:
 *    id – numeric ID representing an item in the data file
 *
 * Returns:
 *    (Item*) pointer to a dynamically allocated item struct,
 *    or NULL if not found or if file cannot be opened.
 */
Item *createItem(int id) {
  FILE *items = fopen("./data/items.txt", "r");
  if (items == NULL) {
    return NULL;  // cannot open file
  }

  int currentId;
  while (fscanf(items, "%d", &currentId) != EOF) {

    // check if this line corresponds to the requested item ID
    if (currentId == id) {
      char name[NAMELENGTH];
      int type_int;

      fscanf(items, "%s", name);     // read item name
      fscanf(items, "%d", &type_int); // read item type

      Item item;
      item.type = getItemType(type_int);
      strcpy(item.name, name);

      switch (item.type) {

        case TOOL: {
          // tool format: cost damage
          int cost, damage;
          fscanf(items, "%d", &cost);
          fscanf(items, "%d", &damage);

          ToolItem *toolItem = malloc(sizeof(ToolItem));
          toolItem->item = item;
          toolItem->cost = cost;
          toolItem->damage = damage;

          fclose(items);
          return (Item*)toolItem;
        }

        case ARMOR: {
          // armor format: cost defence
          int cost, defence;
          fscanf(items, "%d", &cost);
          fscanf(items, "%d", &defence);

          ArmorItem *armorItem = malloc(sizeof(ArmorItem));
          armorItem->item = item;
          armorItem->cost = cost;
          armorItem->defence = defence;

          fclose(items);
          return (Item*)armorItem;
        }

        case HEALING: {
          // healing format: healingValue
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

    // skip to end of line if ID does not match
    int c = fgetc(items);
    while (c != '\n' && c != EOF) {
      c = fgetc(items);
    }
  }

  fclose(items);
  return NULL;  // item with given ID not found
}

/*
 * getItemType
 * -----------
 * Helper function for converting integer codes to enum types.
 *
 * Parameters:
 *    type_int – integer representing item type
 *
 * Returns:
 *    TOOL, ARMOR, or HEALING
 */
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

/*
 * printInventory
 * --------------
 * Prints the player's inventory as a numbered list.
 * Empty slots are shown as blank entries.
 *
 * Parameters:
 *    inventory      – array of Item* pointers
 *    inventoryCount – number of valid items currently held
 */
void printInventory(Item *inventory[], int inventoryCount) {
  puts("-----Inventory-----");
  for (int i = 0; i < INVENTORY_SIZE; i++) {
    printf("%d. ", i + 1);

    if (i <= inventoryCount - 1) {
      printItem(inventory[i]);    // print item name
    }

    puts("");
  }

  return;
}

/*
 * printItem
 * ---------
 * Prints an item's name, replacing '$' characters with spaces.
 * Used for formatting item names pulled from the data file.
 *
 * Parameters:
 *    item – pointer to the item to display
 */
void printItem(Item *item) {
  for (int i = 0; i < strlen(item->name); i++) {
    char item_c = item->name[i];

    if (item_c == '$') {
      putchar(' ');  // convert stored format to readable text
    } else {
      putchar(item_c);
    }
  }
}

/*
 * clearInventory
 * --------------
 * Frees all dynamically allocated items in the player's inventory.
 *
 * Parameters:
 *    inventory      – array of Item* pointers
 *    inventoryCount – number of allocated items to free
 */
void clearInventory(Item *inventory[], int inventoryCount) {
  for (int i = 0; i < inventoryCount; i++) {
    free(inventory[i]);  // free each allocated item
  }

  return;
}
