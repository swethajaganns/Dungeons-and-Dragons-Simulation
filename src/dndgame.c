#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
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
  
  Item *sword = createItem(200);
  Item *plate = createItem(300);
  Item *dog_residue = createItem(103);

  Entity player_entity = createEntity("Player", PLAYER, 20);
  CombatEntity player_combat = createCEntity(player_entity, (ToolItem*)sword, (ArmorItem*)plate);
  Player player = createPlayer(player_combat);
  addItem(&player, dog_residue);

  Entity orc_entity = createEntity("Orc", ENEMY, 10);
  CombatEntity orc = createCEntity(orc_entity, (ToolItem*)sword, (ArmorItem*)plate);

  combat(&player, &orc);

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