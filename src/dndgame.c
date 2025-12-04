/* dndgame is the main file where the program is entered. It handles any flags used (--help) and
 * initializes the shop and combat system. It creates a player using the shop, and creates a random
 * enemy for the player to fight
 * 
 * Jack Wyand, Parvini Coonjoobeeharry & Swetha Jagannath, December 3 2025, v2.0.0
 */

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

/*
 * main
 * ----
 * Entry point for the D&D combat game.
 *
 * Responsibilities:
 *   - handle the --help flag and display usage instructions
 *   - initialize random seed
 *   - create the player with starting wealth and health
 *   - repeatedly generate enemies, weapons, and armor for each combat wave
 *   - run combat() until the player loses
 *   - track and display the number of enemies defeated
 *   - free all allocated memory before exiting
 *
 * Returns:
 *   EXIT_SUCCESS when the program finishes normally.
 */
int main(int argc, char *argv[]) {
  // check for --help flag
  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    print_help();
    return EXIT_SUCCESS;
  }

  srand(time(NULL));  // seed random generator

  int startingWealth = 60;
  
  // create the player with a name, health, and gold
  Player player = createPlayer("Player", 20, startingWealth);
  
  CombatEntity enemy;
  int combatResult = 1;  // 1 = win, 0 = loss
  int score = 0;         // counts enemies defeated
  
  while (combatResult == 1) {

    // generate a valid random weapon
    Item *weapon;
    while (true) {
      weapon = createItem((rand() % 100) + 200);  // weapon id range
      if (weapon != NULL) {
        break;
      }
    }

    // generate a valid random armor
    Item *armor;
    while (true) {
      armor = createItem((rand() % 100) + 300);   // armor id range
      if (armor != NULL) {
        break;
      }
    }

    // generate a valid enemy entity
    while (true) {
      Entity enemy_entity = createEntity((rand() % 100) + 100);  // enemy id range
      if (enemy_entity.maxHealth != -1) {
        // cast item types and create combat entity for enemy
        enemy = createCEntity(enemy_entity, (ToolItem*)weapon, (ArmorItem*)armor);
        break;
      }
    }
    
    // run combat sequence
    combatResult = combat(&player, &enemy);
    if (combatResult == 1) {
      score++;  // increment score on victory
    }

    printf("Enemies Defeated: %d\n", score);
  }

  // free all allocated items before exiting
  clearInventory(player.inventory, player.inventoryCount);
  freeCombatEntity(&player.c_entity);
  freeCombatEntity(&enemy);

  return EXIT_SUCCESS;
}

/*
 * print_help
 * ----------
 * Displays instructions on how to run and play the game.
 *
 * This function prints:
 *   - usage instructions for the program
 *   - description of character creation
 *   - explanation of shop system and starting gold
 *   - overview of combat flow and available player actions
 *
 * Called when the user passes the --help flag.
 */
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
          "  take up your turn.\n");
  return;
}
