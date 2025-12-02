#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "entities.h"
#include "shop.h"

EntityType getEntityType(int type_int);

CombatEntity createCEntity(Entity entity, ToolItem *weapon, ArmorItem *armor) {
  CombatEntity c_entity;
  c_entity = (CombatEntity){entity, weapon, armor};
  return c_entity;
}

Player createPlayer(char name[100], int maxHealth, int startingWealth) {
  Player player;
  player.c_entity.entity.type = PLAYER;
  strcpy(player.c_entity.entity.name, name);
  player.c_entity.entity.maxHealth = maxHealth;
  player.c_entity.entity.health = maxHealth;
  player.inventoryCount = 0;

  shop(&player, startingWealth);

  return player;
}

void attack(CombatEntity attacker, CombatEntity *recipient) {

  int atk = (rand() % 20) + 1;
  printf("%s attacks %s with their %s\n",
      attacker.entity.name, recipient->entity.name, attacker.weapon->item.name);
  if (atk <= recipient->armor->defence) {
    puts("The attack missed!");
    return;
  }
  int damage = (rand() % attacker.weapon->damage) + 1;
  recipient->entity.health -= damage;

  printf("%s dealt %d damage to %s using their %s!\n",
      attacker.entity.name, damage, recipient->entity.name, attacker.weapon->item.name);
  return;
}

void useItem(Player *player, int item) {
  int index = item - 1;
  if (index < 0 || index >= player->inventoryCount) {
    printf("%s looked for an item in the wrong place.\n", player->c_entity.entity.name);
    return;
  }

  Item *selectedItem = player->inventory[index];
  switch (selectedItem->type) {
    case HEALING:
      HealingItem *healingItem = (HealingItem*)selectedItem;
      printf("Used ");
      printItem((Item*)healingItem);
      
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
      
      player->c_entity.entity.health += healAmount;
      break;
    default:
      printf("The ");
      printItem(selectedItem);
      printf(" doesn't seem to do much");
  }

  for (int i = index; i < player->inventoryCount; i++) {
    player->inventory[i] = player->inventory[i + 1];
  }

  free(selectedItem);
  player->inventoryCount--;
}

void addItem(Player *player, Item *item) {
  if (player->inventoryCount >= INVENTORY_SIZE) {
    printf("Inventory full.");
    return;
  }

  player->inventory[player->inventoryCount] = item;
  player->inventoryCount++;
  return;
}

/* Format: ID name type maxHealth */
Entity createEntity(int id) {
  FILE *entities = fopen("./data/entities.txt", "r");
  if (entities == NULL) {
    puts("Couldnt open entities file");
    return (Entity){ENEMY, "\0", -1, -1};
  }

  int currentId;
  while (fscanf(entities, "%d", &currentId) != EOF) {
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

    int c = fgetc(entities);
    while (c != '\n' && c != EOF) {
      c = fgetc(entities);
    }
  }

  fclose(entities);
  return (Entity){ENEMY, "\0", -1, -1};

}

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

void freeCombatEntity(CombatEntity *c_entity) {
  free(c_entity->armor);
  free(c_entity->weapon);
  return;
}