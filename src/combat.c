#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "entities.h"
#include "item.h"
#include "combat.h"

// Defined in dndgame.c
void show_help_menu_interactive();

/*
 * Reads an integer from the user for combat choices.
 * Supports in-game help via:
 *   help / h / --help
 * which does NOT consume a turn.
 */
int getUserInput() {
    char buffer[32];

    while (1) {
        int result = scanf("%31s", buffer);
        if (result != 1) {
            fprintf(stderr, "\nEncountered unexpected EOF, exiting...\n");
            return -1;
        }

        if (strcmp(buffer, "help") == 0 ||
            strcmp(buffer, "h") == 0 ||
            strcmp(buffer, "--help") == 0) {
            show_help_menu_interactive();
            printf("Enter choice: ");
            continue;
        }

        char *endptr;
        long val = strtol(buffer, &endptr, 10);
        if (*endptr != '\0') {
            printf("Invalid input, please enter a valid number: ");
            continue;
        }

        return (int)val;
    }
}

/*
 * Display combat menu and get a valid action 1–3.
 */
int getAction() {
    printf("\n========== Your Turn ==========\n");
    printf("Choose an action:\n");
    printf("1. Attack\n");
    printf("2. Use Item\n");
    printf("3. View inventory\n");
    printf("Enter choice: ");

    int user_choice = getUserInput();
    if (user_choice == -1)
        return -1;

    while (user_choice < 1 || user_choice > 3) {
        printf("Invalid choice. Enter 1-3: ");
        user_choice = getUserInput();
        if (user_choice == -1)
            return -1;
    }

    puts("");
    return user_choice;
}

/*
 * Player's turn: show HP, get action, and execute.
 * Viewing inventory does NOT use a turn (we recursively call playerTurn).
 */
void playerTurn(Player *player, CombatEntity *enemy) {
    printf("\nYour HP: %d | Enemy HP: %d\n",
           player->c_entity.entity.health, enemy->entity.health);

    int action = getAction();
    if (action == -1) {
        clearInventory(player->inventory, player->inventoryCount);
        exit(1);
    }

    switch (action) {
        case 1:
            attack(player->c_entity, enemy);
            return;

        case 2:
            if (player->inventoryCount <= 0) {
                printf("%s reached for an item but realized they have none!\n",
                    player->c_entity.entity.name);
                return;
            }

            printInventory(player->inventory, player->inventoryCount);
            printf("Item: ");
            {
                int item = getUserInput();
                if (item == -1) {
                    clearInventory(player->inventory, player->inventoryCount);
                    exit(1);
                }

                while (item < 1 || item > player->inventoryCount) {
                    printf("No item there.\n");
                    printf("Item: ");
                    item = getUserInput();
                    if (item == -1) {
                        clearInventory(player->inventory, player->inventoryCount);
                        exit(1);
                    }
                }

                useItem(player, item);
            }
            return;

        case 3:
            printInventory(player->inventory, player->inventoryCount);
            // Viewing inventory does not use your turn
            playerTurn(player, enemy);
            return;
    }
}

/*
 * Enemy's turn: purely automatic.
 */
void enemyTurn(CombatEntity *enemy, Player *player) {
    printf("\n========== Enemy Turn ==========\n");
    attack(*enemy, &player->c_entity);
}

/*
 * Main combat loop: alternates between player and enemy until
 * someone reaches 0 HP. Returns 1 if player wins, 0 otherwise.
 */
int combat(Player *player, CombatEntity *enemy) {
    printf("\nA %s appeared!\n", enemy->entity.name);
    bool turn = rand() % 2; // 0 = player, 1 = enemy
    bool startingTurn = turn;
    int round = 1;

    while (player->c_entity.entity.health > 0 && enemy->entity.health > 0) {
        if (turn == startingTurn) {
            printf("\n--------------------Round %d--------------------\n", round);
            round++;
        }

        if (turn == 0) {
            playerTurn(player, enemy);
            turn = 1;
        } else {
            enemyTurn(enemy, player);
            turn = 0;
        }
    }

    if (enemy->entity.health <= 0) {
        printf("\n=== You Win! ===\n");
        return 1;
    } else {
        printf("\n=== You Lose! ===\n");
        return 0;
    }
}
