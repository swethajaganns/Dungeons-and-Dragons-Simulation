#ifndef ITEM_H
#define ITEM_H

#define NAMELENGTH 100

typedef enum {
  TOOL,
  ARMOR,
  HEALING
} ItemType;

typedef struct {
  char name[NAMELENGTH + 1];
  ItemType type;
} Item;

/* Equipment */
typedef struct {
  Item item;
  int cost;
  int defence;
} ArmorItem;

typedef struct {
  Item item;
  int cost;
  int damage;
} ToolItem;

/* General items */
typedef struct {
  Item item;
  int healing;
} HealingItem;

Item *createItem(int id);

void printInventory(Item *inventory[], int invCount);

void printItem(Item *item);

void clearInventory(Item *inventory[], int inventoryCount);

#endif