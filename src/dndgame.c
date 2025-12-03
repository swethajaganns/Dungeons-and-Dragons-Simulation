#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#include "entities.h"
#include "item.h"
#include "combat.h"
#include "shop.h"
#include "save.h"

// Forward declarations
void print_help();
void print_quick_help();
void show_help_menu_interactive();

/*
 * ---------------------------------------------------------
 *                        MAIN PROGRAM
 * ---------------------------------------------------------
 */
int main(int argc, char *argv[]) {

    // -----------------------------------------------------
    // COMMAND LINE FLAGS (before starting the game)
    // -----------------------------------------------------
    if (argc > 1) {

        // Full long help menu
        if (strcmp(argv[1], "--help") == 0) {
            print_help();
            return EXIT_SUCCESS;
        }

        // Load saved game (demonstration of file management)
        else if (strcmp(argv[1], "--load") == 0) {
            if (argc < 2) {
                fprintf(stderr, "Error: No save name specified.\n");
                return EXIT_FAILURE;
            }

            Player loaded;
            if (load_game(&loaded, argv[2]) == 0) {
                // We just demonstrate loading; we don't jump into combat
                return EXIT_SUCCESS;
            } else {
                return EXIT_FAILURE;
            }
        }

        // Save is done interactively at game over, not via CLI
        else if (strcmp(argv[1], "--save") == 0) {
            fprintf(stderr, "Error: Saving is done at the end of a game.\n");
            return EXIT_FAILURE;
        }
    }

    // -----------------------------------------------------
    // GAME START DISPLAY
    // -----------------------------------------------------
    printf("\n=============================================\n");
    printf("     WELCOME TO THE DUNGEONS & DRAGONS GAME  \n");
    printf("=============================================\n\n");

    srand(time(NULL));

    int startingWealth = 60;

    // Player creation through shop
    Player player = createPlayer("Player", 20, startingWealth);

    CombatEntity enemy;
    int score = 0;
    int combatResult = 1;

    // -----------------------------------------------------
    // MAIN GAME LOOP
    // -----------------------------------------------------
    while (combatResult == 1) {

        // Random weapon
        Item *weapon;
        while (true) {
            weapon = createItem((rand() % 100) + 200);
            if (weapon != NULL) break;
        }

        // Random armor
        Item *armor;
        while (true) {
            armor = createItem((rand() % 100) + 300);
            if (armor != NULL) break;
        }

        // Random enemy entity
        while (true) {
            Entity enemy_entity = createEntity((rand() % 100) + 100);
            if (enemy_entity.maxHealth != -1) {
                enemy = createCEntity(enemy_entity,
                                      (ToolItem*)weapon,
                                      (ArmorItem*)armor);
                break;
            }
        }

        // Combat
        combatResult = combat(&player, &enemy);
        if (combatResult == 1)
            score++;

        printf("Enemies defeated: %d\n", score);
    }

    // -----------------------------------------------------
    // GAME OVER & SAVE PROMPT
    // -----------------------------------------------------
    printf("\nGAME OVER!\n");
    printf("Final Score: %d\n", score);

    char input[32];

    while (1) {
        printf("\nWould you like to save your game? (y/n or help): ");
        if (scanf("%31s", input) != 1) {
            printf("\nNo input detected. Exiting without saving.\n");
            break;
        }

        if (strcmp(input, "help") == 0 ||
            strcmp(input, "h") == 0 ||
            strcmp(input, "--help") == 0) {

            show_help_menu_interactive();
            continue;
        }

        if (input[0] == 'y' || input[0] == 'Y') {
            char basename[100];
            printf("Enter a save name (no extension): ");
            if (scanf("%99s", basename) != 1) {
                printf("Invalid save name. Exiting without saving.\n");
                break;
            }

            if (save_game(&player, basename) == 0) {
                printf("Game saved successfully to saves/%s.txt\n", basename);
            } else {
                printf("Failed to save game.\n");
            }
            break;
        }

        if (input[0] == 'n' || input[0] == 'N') {
            break;
        }

        printf("Please enter 'y', 'n', or 'help'.\n");
    }

    // Cleanup
    clearInventory(player.inventory, player.inventoryCount);
    freeCombatEntity(&player.c_entity);
    freeCombatEntity(&enemy);

    return EXIT_SUCCESS;
}

/*
 * ---------------------------------------------------------
 *                 FULL HELP MENU (--help)
 * ---------------------------------------------------------
 */
void print_help() {
    printf("Dungeons & Dragons Combat Game\n");
    printf("----------------------------------------\n");
    printf("Usage: ./dndgame [--help] [--load NAME]\n\n");

    printf("How to play:\n");
    printf("  Step 1 – Creating Your Character:\n");
    printf("    You begin with 60 gold and will visit the shop to purchase\n");
    printf("    a weapon, armor, and a bundle of healing items. Menus will\n");
    printf("    guide you through each of these choices.\n\n");

    printf("  Step 2 – Playing the Game:\n");
    printf("    After character creation, you will face waves of enemies\n");
    printf("    until you are defeated. Try to survive as long as possible\n");
    printf("    to earn a higher score.\n\n");

    printf("    Each turn, you may:\n");
    printf("      1. Attack – Use your weapon to deal damage.\n");
    printf("      2. Use Item – Heal yourself using an item in your inventory.\n");
    printf("      3. View Inventory – See your available items.\n\n");

    printf("    Attacks may hit or miss depending on enemy armor. Healing items\n");
    printf("    restore your health. Viewing inventory does NOT consume your turn.\n\n");

    printf("  Additional Commands:\n");
    printf("      help / h / --help   Show help at any time (does NOT use turn)\n");
    printf("      save (at game end)  Save your character and score to saves/NAME.txt\n\n");

    printf("Good luck, adventurer!\n\n");
}

/*
 * ---------------------------------------------------------
 *         QUICK IN-GAME HELP (short reference)
 * ---------------------------------------------------------
 */
void print_quick_help() {
    printf("\n=== HELP MENU ===\n");
    printf("Commands:\n");
    printf("  1 – Attack\n");
    printf("  2 – Use Item\n");
    printf("  3 – View Inventory\n");
    printf("  help / h / --help – Show this help menu\n\n");

    printf("Quick Reminder:\n");
    printf("  • You and the enemy take turns.\n");
    printf("  • Attacking may hit or miss.\n");
    printf("  • Healing items restore health.\n");
    printf("  • Viewing inventory does NOT use your turn.\n");
    printf("  • Survive to increase your score.\n\n");
}

/*
 * ---------------------------------------------------------
 *   INTERACTIVE HELP CHOICE (short vs full) used IN-GAME
 * ---------------------------------------------------------
 */
void show_help_menu_interactive() {
    char buf[8];

    printf("\nShow Help:\n");
    printf("  1. Short quick reference\n");
    printf("  2. Full instructions\n");
    printf("Enter choice: ");

    while (1) {
        if (scanf("%7s", buf) != 1) {
            printf("\nNo input detected. Returning to game.\n");
            return;
        }

        if (strcmp(buf, "1") == 0) {
            print_quick_help();
            return;
        }

        if (strcmp(buf, "2") == 0) {
            print_help();
            return;
        }

        printf("Please enter 1 or 2: ");
    }
}
