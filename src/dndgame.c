#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include "entities.h"
#include "item.h"
#include "combat.h"
#include "shop.h"

void print_help();

int main(int argc, char *argv[]) {
  // Check for --help flag
  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    print_help();
    return EXIT_SUCCESS;
  }

  srand(time(NULL));

  int startingWealth = 60;
  Player player = createPlayer("Player", 20, startingWealth);
  
  CombatEntity enemy;
  int combatResult = 1;
  int score = 0;
  while (combatResult == 1) {
    Item *weapon;
    while (true) {
      weapon = createItem((rand() % 100) + 200);
      if (weapon != NULL) {
        break;
      }
    }

    Item *armor;
    while (true) {
      armor = createItem((rand() % 100) + 300);
      if (armor != NULL) {
        break;
      }
    }

    while (true) {
      Entity enemy_entity = createEntity((rand() % 100) + 100);
      if (enemy_entity.maxHealth != -1) {
        enemy = createCEntity(enemy_entity, (ToolItem*)weapon, (ArmorItem*)armor);
        break;
      }
    }
    
    combatResult = combat(&player, &enemy);
    if (combatResult == 1) {
      score++;
    }

    printf("Enemies Defeated: %d\n", score);
  }

  clearInventory(player.inventory, player.inventoryCount);
  freeCombatEntity(&player.c_entity);
  freeCombatEntity(&enemy);

  return EXIT_SUCCESS;
}

void print_help() {
  printf("Dungeons & Dragons Combat Game\n"
          "------------------------------\n"
          "Usage: ./dndgame [--help]\n\n"
          "How to play:\n"
          "  Step 1 - Creating your character:\n"
          "  At the beginning of the game you will be able to create your character by\n"
          "  purchasing items from the shop. You start with 60 gold that can be distributed\n"
          "  across a weapon, armor, and bundle of items. The corresponding menus will guide\n"
          "  you through this process.\n\n"
          "  Step 2 - Playing the game:\n"
          "  After creating a character, you will face waves of enemies until you are defeated.\n"
          "  Try to defeat as many enemies as you can to get a highscore! You will take turns,\n"
          "  attempting to defeat the enemy until one of you has run out of health. 3 actions\n"
          "  can be taken on your turn: attacking, using an item, and viewing your inventory.\n"
          "  Attacking will use your chosen weapon to deal damage to the enemy. However, based\n"
          "  on the armor the enemy is wearing, missing your attack is a possibility. Using an\n"
          "  item varies from item to item, however in this game you will mostly have healing\n"
          "  items. These will allow you to regain a certain amount of health. Finally, viewing\n"
          "  your inventory allows you to see what items you have before using them, and does\n"
          "  not take up your turn.\n");
  return;
}