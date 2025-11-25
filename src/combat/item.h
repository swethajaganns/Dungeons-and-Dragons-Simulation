#ifndef ITEM_H
#define ITEM_H

#define NAMELENGTH 100

typedef enum {
  EQUIPMENT,
  HEALING
} ItemType;

typedef struct {
  char name[NAMELENGTH + 1];
  ItemType type;
} Item;

/* Equipment */
typedef struct {
  Item item;
  int defence;
} ArmorItem;

typedef struct {
  Item item;
  int damage;
} ToolItem;

/* General items */
typedef struct {
  Item item;
  int healing;
} HealingItem;

void printInventory(HealingItem inventory[], int *invCount);

#endif