/* entities.c handles the creation of entities and the actions they can take. It defines two main
 * actions: attack and useItem. These are the main actions that entities can use in combat. It also
 * handles deleting entities at the end of the program or when the run out of health in combat.
 *
 * Jack Wyand, Parvini Coonjoobeeharry & Swetha Jagannath, December 3 2025, v1.0.4
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "entities.h"
#include "shop.h"

/*
 * getEntityType
 * --------------
 * Converts an integer code from the entity data file into an EntityType enum.
 * Parameters:
 *    type_int – integer representing the entity type in the file (0 = BASIC, 1 = ENEMY)
 * Returns:
 *    The corresponding EntityType value.
 */
EntityType getEntityType(int type_int);

/*
 * createCEntity
 * -------------
 * Wraps a base Entity together with dynamically allocated weapon and armor
 * pointers to produce a fully equipped CombatEntity.
 *
 * Parameters:
 *    entity – the base Entity (name, health, type)
 *    weapon – pointer to a ToolItem for attack calculations
 *    armor  – pointer to an ArmorItem for defense calculations
 *
 * Returns:
 *    A CombatEntity struct containing the entity and its equipped items.
 */
CombatEntity createCEntity(Entity entity, ToolItem *weapon, ArmorItem *armor) {
  CombatEntity c_entity;
  c_entity = (CombatEntity){entity, weapon, armor};
  return c_entity;
}

/*
 * createPlayer
 * ------------
 * Initializes a Player struct with:
 *    - a base entity name
 *    - starting max health
 *    - an empty inventory
 *    - a Weapon and Armor chosen through the shop system
 *
 * The function calls shop() to guide the player through equipment purchases.
 *
 * Parameters:
 *    name           – player's chosen name (string of length ≤ 100)
 *    maxHealth      – starting max and current health
 *    startingWealth – amount of gold available for shop purchases
 *
 * Returns:
 *    A fully initialized Player with equipment selected.
 */
Player createPlayer(char name[100], int maxHealth, int startingWealth) {
  Player player;
  
  // initialize base player entity
  player.c_entity.entity.type = PLAYER;
  strcpy(player.c_entity.entity.name, name);
  player.c_entity.entity.maxHealth = maxHealth;
  player.c_entity.entity.health = maxHealth;
  player.inventoryCount = 0;

  // allow the player to purchase items and set up their combat gear
  shop(&player, startingWealth);

  return player;
}

/*
 * attack
 * ------
 * Performs a combat attack from the attacker to the recipient.
 *
 * Process:
 *    - roll a d20 to determine if the attack hits
 *    - compare the roll to the recipient’s armor defence
 *    - if hit: deal random damage up to weapon->damage
 *
 * Parameters:
 *    attacker  – CombatEntity performing the attack
 *    recipient – pointer to the CombatEntity receiving damage
 *
 * Returns:
 *    void (modifies recipient’s health directly)
 */
void attack(CombatEntity attacker, CombatEntity *recipient) {

  int atk = (rand() % 20) + 1;    // roll d20
  printf("%s attacks %s with their %s\n",
      attacker.entity.name, recipient->entity.name, attacker.weapon->item.name);

  // check if attack misses
  if (atk <= recipient->armor->defence) {
    puts("The attack missed!");
    return;
  }

  // calculate random damage
  int damage = (rand() % attacker.weapon->damage) + 1;
  recipient->entity.health -= damage;

  printf("%s dealt %d damage to %s using their %s!\n",
      attacker.entity.name, damage, recipient->entity.name, attacker.weapon->item.name);
  return;
}

/*
 * useItem
 * -------
 * Uses an item from the player's inventory.
 *
 * Behavior:
 *    - verifies the chosen item index is valid
 *    - handles HEALING items (restoring up to maxHealth)
 *    - prints feedback messages
 *    - removes the used item from inventory
 *    - frees memory allocated for the item
 *
 * Parameters:
 *    player – pointer to the Player whose inventory is being modified
 *    item   – 1-based index of the item to use
 *
 * Returns:
 *    void
 */
void useItem(Player *player, int item) {
  int index = item - 1; // convert to 0-based index

  // validate index
  if (index < 0 || index >= player->inventoryCount) {
    printf("%s looked for an item in the wrong place.\n", player->c_entity.entity.name);
    return;
  }

  Item *selectedItem = player->inventory[index];

  switch (selectedItem->type) {

    case HEALING: {
      HealingItem *healingItem = (HealingItem*)selectedItem;

      printf("Used ");
      printItem((Item*)healingItem);

      // calculate valid heal amount
      int healAmount = 0;
      if (healingItem->healing + player->c_entity.entity.health >
          player->c_entity.entity.maxHealth) {

        healAmount = player->c_entity.entity.maxHealth - player->c_entity.entity.health;
      } else {
        healAmount = healingItem->healing;
      }

      printf(" and regained %d health!", healAmount);

      if (healAmount < healingItem->healing) {
        puts(" (health maxed out)");
      } else {
        puts("");
      }

      // apply healing
      player->c_entity.entity.health += healAmount;
      break;
    }

    default:
      printf("The ");
      printItem(selectedItem);
      printf(" doesn't seem to do much");
  }

  // remove used item from inventory
  for (int i = index; i < player->inventoryCount; i++) {
    player->inventory[i] = player->inventory[i + 1];
  }

  free(selectedItem); // free dynamic item allocation
  player->inventoryCount--;
}

/*
 * addItem
 * -------
 * Adds a dynamically allocated Item pointer into the player's inventory.
 *
 * Parameters:
 *    player – pointer to the Player receiving the item
 *    item   – dynamically allocated Item* to add
 *
 * Notes:
 *    - does nothing if inventory is full
 */
void addItem(Player *player, Item *item) {
  if (player->inventoryCount >= INVENTORY_SIZE) {
    printf("Inventory full.");
    return;
  }

  player->inventory[player->inventoryCount] = item;  // add item
  player->inventoryCount++;                         // increment count
  return;
}

/*
 * createEntity
 * ------------
 * Reads the file ./data/entities.txt to create an Entity based on a given ID.
 *
 * File format (per row):
 *    ID  name  type_int  maxHealth
 *
 * Process:
 *    - open file and search for matching ID
 *    - parse name, type, and maxHealth
 *    - convert type_int using getEntityType()
 *    - return Entity struct with health initialized
 *
 * Parameters:
 *    id – integer representing a row in entities.txt
 *
 * Returns:
 *    A valid Entity if ID is found, or an invalid placeholder on failure.
 */
Entity createEntity(int id) {
  FILE *entities = fopen("./data/entities.txt", "r");
  if (entities == NULL) {
    puts("Couldnt open entities file");
    return (Entity){ENEMY, "\0", -1, -1};
  }

  int currentId;
  while (fscanf(entities, "%d", &currentId) != EOF) {

    // check if this line matches the desired entity ID
    if (currentId == id) {
      char name[NAMELENGTH];
      int type_int, maxHealth;

      fscanf(entities, "%s", name);
      fscanf(entities, "%d", &type_int);
      fscanf(entities, "%d", &maxHealth);

      Entity entity;
      entity.type = getEntityType(type_int);
      strcpy(entity.name, name);
      entity.maxHealth = maxHealth;
      entity.health = maxHealth;

      fclose(entities);
      return entity;
    }

    // skip the rest of the line
    int c = fgetc(entities);
    while (c != '\n' && c != EOF) {
      c = fgetc(entities);
    }
  }

  fclose(entities);
  return (Entity){ENEMY, "\0", -1, -1};
}

/*
 * getEntityType
 * -------------
 * Internal helper used during entity creation.
 * Maps integer type codes to enum values.
 */
EntityType getEntityType(int type_int) {
  EntityType type;
  switch (type_int) {
    case 0:
      type = BASIC;
      break;
    case 1:
      type = ENEMY;
      break;
  }

  return type;
}

/*
 * freeCombatEntity
 * ----------------
 * Frees dynamically allocated equipment from a CombatEntity.
 *
 * Parameters:
 *    c_entity – pointer to the CombatEntity whose weapon and armor must be freed
 *
 * Notes:
 *    - Only frees weapon and armor, not the entity itself.
 */
void freeCombatEntity(CombatEntity *c_entity) {
  free(c_entity->armor);   // free armor pointer
  free(c_entity->weapon);  // free weapon pointer
  return;
}
