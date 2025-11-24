#include "item.h"

#define NAMELENGTH 100

#define INVENTORY_SIZE 5

typedef struct {
  char name[NAMELENGTH+1];
  int health;
  Item_tool weapon;
} Entity;

typedef struct {
  Entity entity;
  Item inventory[INVENTORY_SIZE];
} Player;