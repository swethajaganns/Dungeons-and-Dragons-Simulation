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
} Entity;

typedef struct {
  Entity entity;
  ToolItem weapon;
  ArmorItem armor;
} CombatEntity;

typedef struct {
  CombatEntity c_entity;
  HealingItem inventory[INVENTORY_SIZE];
  int inventoryCount;
} Player;

Entity createEntity(char name[], EntityType type, int health);

CombatEntity createCEntity(Entity entity, ToolItem weapon, ArmorItem armor);

Player createPlayer(CombatEntity c_entity, HealingItem inventory[], int inventoryCount);

void useItem(Player *player, int index);

void attack(CombatEntity attacker, CombatEntity *recipient);

#endif