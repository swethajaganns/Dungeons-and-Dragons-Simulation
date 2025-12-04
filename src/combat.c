/* This file handles all of the combat logic for the D&D game. It is mainly an arbiter for the
 * turn logic, keeping track of which turn it is and what actions are taken depending on either
 * NPC algorithms or user input. It then calls the corresponding combat commands.
 * 
 * Jack Wyand & Swetha Jagannath, December 3 2025, v1.0.4
 */
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "entities.h"
#include "item.h"

/*
Function getUserInput() is used to read valid input from 
player. It also clears buffer with helper function
Returns valid player value (user_val).

This function ensures:
- Only integers are accepted  
- Letter/word input does not break the program  
- Buffer is fully cleaned after each entry  
- Re-prompts user until a valid integer is entered
*/
int getUserInput() {
    // initialize variables and read player input
    int userInput;
    int result = scanf("%d", &userInput);

    // check input
    while (result != 1) {
        if (result == -1) {
            fprintf(stderr, "\nEncountered unexpected EOF, exiting...\n");
            return -1;
        }
        printf("Invalid input, please enter a valid number: ");
        
        int clear;
        while ((clear = getchar()) != '\n' && clear != EOF);

        result = scanf("%d", &userInput); // read again after clearing
    } 

    return userInput;
}

/*
function getAction() is created to display menu to player. 
It also reads user choice, validates choice and returns if valid. 
Returns valid player choice (user_choice). 

Additional notes:
- Ensures the player can only select actions that exist in combat
- Uses getUserInput() for safe and validated numeric input
- Prevents invalid menu selection from progressing gameplay
*/
int getAction() {
    // display menu & prompt for input
    printf("\n========== Your Turn ==========\n");
    printf("Choose an action:\n");
    printf("1. Attack\n");
    printf("2. Use Item\n");
    printf("3. View inventory\n");
    printf("Enter choice: "); 

    int user_choice = getUserInput();
    if (user_choice == -1)
        return -1;

    // validate input
    while (user_choice < 1 || user_choice > 3) {
        printf("Invalid choice. Enter 1-3: ");
        user_choice = getUserInput(); // get input again if initial input is determined invalid
        if (user_choice == -1)
            return -1;
        
    }

    puts("");
    return user_choice;
}

/*
function combat_playerTurn() executes the full player turn. 
Shows HP values, reads action choice, performs either a heal 
action or an attack roll. Attack roll checks if hit roll 
meets/exceeds enemy armor value before applying damage.

Additional notes:
- This function controls all player-driven combat actions
- Uses combat_get_userAction() to safely read and validate input
- Uses combat_rng() for simulating DnD-style dice rolls
- Prints turn-by-turn feedback so player can understand outcomes
*/
void playerTurn(Player *player, CombatEntity *enemy) {
    // display both player and enemy HP at the start of the turn
    printf("\nYour HP: %d | Enemy HP: %d\n",
           player->c_entity.entity.health, enemy->entity.health);

    // get and validate player's chosen action (attack or heal)
    int action = getAction();
    if (action == -1) {
        clearInventory(player->inventory, player->inventoryCount);
        exit(1);
    }

    // handle attack action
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

            return;

        case 3:
            printInventory(player->inventory, player->inventoryCount);
            playerTurn(player, enemy);
            return;
    }
}

/*
function combat_enemyTurn() handles enemy turn execution. 
Enemy rolls to hit, checks if roll meets player armor, 
applies damage if successful, and prints results to player.

Additional notes:
- Enemy behavior is fully deterministic except for RNG rolls
- Structure is similar to the player's attack logic for consistency
- Does not require user input, only prints outcomes
- Uses combat_rng() for both hit chance and damage amount
*/
void enemyTurn(CombatEntity *enemy, Player *player) {
    // display turn header for clarity
    printf("\n========== Enemy Turn ==========\n");

    attack(*enemy, &player->c_entity);
    return;
}

/*
function combat() is the main loop controlling combat sequence. 
Alternates between player and enemy turns. Checks for win/lose 
conditions after each turn and prints final result.

Additional notes:
- This loop continues until either combatant reaches 0 HP
- Ensures player always acts first each round for consistency
- Calls combat_playerTurn() and combat_enemyTurn() in order
- Returns immediately once a win/lose condition is met
- This function ties together every other combat I/O function
*/
int combat(Player *player, CombatEntity *enemy) {
    printf("\nA %s appeared!\n", enemy->entity.name);
    bool turn = rand() % 2; // 0 = player, 1 = enemy
    int startingTurn = turn;
    int round = 1;
    // continue looping while both player and enemy are alive
    while (player->c_entity.entity.health > 0 && enemy->entity.health > 0) {
        if (turn == startingTurn) {
            printf("\n--------------------Round %d--------------------\n", round);
            round++;
        }

        switch (turn) {
            case 0:
                // process the player's full turn (attack or heal)
                playerTurn(player, enemy);
                turn = !turn;
                break;
            case 1:
                // process the enemy's turn
                enemyTurn(enemy, player);
                turn = !turn;
                break;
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
