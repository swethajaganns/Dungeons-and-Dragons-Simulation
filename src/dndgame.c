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
    return 0;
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
    printf("Dungeons & Dragons Combat Simulator – Increment 1\n");
    printf("-------------------------------------------------\n");
    printf("Usage: ./game [--help]\n\n");

    printf("Components Included in Increment 1:\n\n");

    printf("  Shop System (Parvini):\n");
    printf("    - Displays shop menu\n");
    printf("    - Collects user input\n");
    printf("    - Validates input safely\n\n");

    printf("  Shop Logic (Tianyu):\n");
    printf("    - NOT implemented in Increment 1\n");
    printf("    - Will assign stats in Increment 2\n\n");

    printf("  Combat System (Jack + Swetha):\n");
    printf("    - Placeholder only for Increment 1\n");
    printf("    - Full combat in Increment 2\n\n");

    printf("  Entity System:\n");
    printf("    - Creates temporary Player and Enemy structs\n");
    printf("    - Used to demonstrate end-to-end compilation\n\n");

}