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

Item createItem(char *name, ItemType type);

ToolItem createTool(Item item, int damage);

ArmorItem createArmor(Item item, int defence);

HealingItem createHealing(Item item, int healing);

void printInventory(HealingItem inventory[], int *invCount);

#endif