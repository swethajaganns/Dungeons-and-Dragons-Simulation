#include "item.h"

#define NAMELENGTH 100

#define INVENTORY_SIZE 5

typedef enum {
  PLAYER,
  ENEMY
} EntityType;

typedef struct {
  EntityType type;
  char name[NAMELENGTH+1];
  int health;
  Item_tool weapon;
  Item_armor armor;
} Entity;

typedef struct {
  Entity entity;
  Item inventory[INVENTORY_SIZE];
} Player;