#ifndef ENTITY_H
#define ENTITY_H

#include "item.h"

#define INVENTORY_SIZE 6

typedef enum {
  BASIC,
  PLAYER,
  ENEMY
} EntityType;

typedef struct {
  EntityType type;
  char name[NAMELENGTH+1];
  int maxHealth;
  int health;
} Entity;

typedef struct {
  Entity entity;
  ToolItem *weapon;
  ArmorItem *armor;
} CombatEntity;

typedef struct {
  CombatEntity c_entity;
  Item *inventory[INVENTORY_SIZE];
  int inventoryCount;
} Player;

Entity createEntity(int id);

CombatEntity createCEntity(Entity entity, ToolItem *weapon, ArmorItem *armor);

Player createPlayer(char *name, int maxHealth, int startingWealth);

void useItem(Player *player, int index);

void attack(CombatEntity attacker, CombatEntity *recipient);

void addItem(Player *player, Item *item);

void freeCombatEntity(CombatEntity *c_entity);

#endif