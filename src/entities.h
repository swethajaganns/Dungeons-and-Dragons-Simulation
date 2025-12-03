#ifndef ENTITY_H
#define ENTITY_H

#include "item.h"

#define INVENTORY_SIZE 6   // max number of items the player can hold

/*
 * EntityType
 * ----------
 * Enumeration representing the type/category of an entity in the game.
 *   BASIC  – used for generic, non-player, non-enemy definitions
 *   PLAYER – the human-controlled player character
 *   ENEMY  – any AI-controlled opponent in combat
 *
 * These values are used to interpret and categorize entities loaded from files.
 */
typedef enum {
  BASIC,
  PLAYER,
  ENEMY
} EntityType;

/*
 * Entity
 * ------
 * Base struct representing any living being in the game.
 * Stores:
 *   - type: the entity category (BASIC, PLAYER, ENEMY)
 *   - name: display name (limited by NAMELENGTH)
 *   - maxHealth: the maximum HP the entity can have
 *   - health: the current HP of the entity
 *
 * This struct is extended by CombatEntity for battle-specific data.
 */
typedef struct {
  EntityType type;
  char name[NAMELENGTH+1];
  int maxHealth;
  int health;
} Entity;

/*
 * CombatEntity
 * ------------
 * Extends a base Entity with combat equipment.
 * Stores:
 *   - entity: the core entity (name, type, HP)
 *   - weapon: pointer to a ToolItem used for damage rolls
 *   - armor: pointer to an ArmorItem used for defence rolls
 *
 * Used during combat() for attack calculations and damage resolution.
 */
typedef struct {
  Entity entity;
  ToolItem *weapon;
  ArmorItem *armor;
} CombatEntity;

/*
 * Player
 * ------
 * Represents the player's complete state.
 * Stores:
 *   - c_entity: the player's combat entity (HP, weapon, armor)
 *   - inventory: array of dynamically allocated Item* pointers
 *   - inventoryCount: how many items are currently held
 *
 * The Player struct is passed by pointer during combat and shop interactions.
 */
typedef struct {
  CombatEntity c_entity;
  Item *inventory[INVENTORY_SIZE];
  int inventoryCount;
} Player;

/*
 * createEntity
 * ------------
 * Loads an entity from ./data/entities.txt based on its numeric ID.
 * Returns a fully initialized Entity with name, type, and health.
 * Returns a placeholder invalid entity if the ID is not found.
 */
Entity createEntity(int id);

/*
 * createCEntity
 * -------------
 * Wraps a base Entity with a weapon and armor pointer to produce a CombatEntity.
 * The caller must ensure weapon and armor are dynamically allocated when needed.
 */
CombatEntity createCEntity(Entity entity, ToolItem *weapon, ArmorItem *armor);

/*
 * createPlayer
 * ------------
 * Creates a Player with:
 *   - a name string
 *   - given health values
 *   - an empty inventory
 *   - weapon and armor chosen in the shop()
 *
 * The shop menu is invoked inside this function.
 */
Player createPlayer(char *name, int maxHealth, int startingWealth);

/*
 * useItem
 * -------
 * Uses an item from the player's inventory at the given index.
 * Applies effects (such as healing) and removes the item from inventory.
 */
void useItem(Player *player, int index);

/*
 * attack
 * ------
 * Performs a combat attack from one CombatEntity to another.
 * Rolls hit chance, calculates damage, and reduces the recipient's health.
 */
void attack(CombatEntity attacker, CombatEntity *recipient);

/*
 * addItem
 * -------
 * Inserts a dynamically allocated Item* into the first available inventory slot.
 * Does nothing if the inventory is already full.
 */
void addItem(Player *player, Item *item);

/*
 * freeCombatEntity
 * ----------------
 * Frees the dynamically allocated weapon and armor associated with a CombatEntity.
 * Does NOT free the CombatEntity struct itself.
 */
void freeCombatEntity(CombatEntity *c_entity);

#endif
