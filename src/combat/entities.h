#ifndef ENTITY_H
#define ENTITY_H

#include "item.h"

#define INVENTORY_SIZE 5

typedef enum {
  PLAYER,
  ENEMY
} EntityType;

typedef struct {
  EntityType type;
  char name[NAMELENGTH+1];
  int health;
  ToolItem weapon;
  ArmorItem armor;
} Entity;

typedef struct {
  Entity entity;
  HealingItem inventory[INVENTORY_SIZE];
  int inventoryCount;
} Player;

#endif