#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "entities.h"

/*
Helper method clear_input_buffer() created to 
check and validate input. This method removes all 
remaining characters in the input stream until a newline 
or EOF is reached. This prevents leftover input from 
interfering with the next user prompt or scanf() call.
*/
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c!= EOF) {}
}

/*
Method combat_get_userInt() is used to read valid input from 
player. It also clears buffer with helper method clear_input_buffer().
Returns valid player value (user_val).

This method ensures:
- Only integers are accepted  
- Letter/word input does not break the program  
- Buffer is fully cleaned after each entry  
- Re-prompts user until a valid integer is entered
*/
int combat_get_userInt() {
    // initialize variables and read player input
    int user_val;
    int user_res = scanf("%d", &user_val);

    // check input
    while (user_res != 1) {
        if (user_res == -1) {
            fprintf(stderr, "Encountered unexpected EOF, exiting...\n");
            exit(1);
        }
        printf("Invalid input, please enter a valid number: ");
        clear_input_buffer(); // clears invalid characters typed by user
        user_res = scanf("%d", &user_val); // read again after clearing
    } 
    clear_input_buffer(); // clears any leftover characters (ex: trailing spaces)
    return user_val;
}

/*
Method combat_get_userAction() is created to display menu to player. 
It also reads user choice, validates choice and returns if valid. 
Returns valid player choice (user_choice). 

Additional notes:
- Ensures the player can only select actions that exist in combat
- Uses combat_get_userInt() for safe and validated numeric input
- Prevents invalid menu selection from progressing gameplay
*/
int combat_get_userAction() {
    // display menu & prompt for input
    printf("\n=== Your Turn ===\n");
    printf("Choose an action:\n");
    printf("1. Attack\n");
    printf("2. Use Item\n");
    printf("3. View inventory\n");
    printf("Enter choice: ");  // fixed typo

    int user_choice = combat_get_userInt();

    // validate input
    while (user_choice < 1 || user_choice > 3) {
        printf("Invalid choice. Enter 1-3: ");
        user_choice = combat_get_userInt(); // get input again if initial input is determined invalid
        
    }
    return user_choice;
}

/*
Method combat_playerTurn() executes the full player turn. 
Shows HP values, reads action choice, performs either a heal 
action or an attack roll. Attack roll checks if hit roll 
meets/exceeds enemy armor value before applying damage.

Additional notes:
- This method controls all player-driven combat actions
- Uses combat_get_userAction() to safely read and validate input
- Uses combat_rng() for simulating DnD-style dice rolls
- Prints turn-by-turn feedback so player can understand outcomes
*/
void combat_playerTurn(Player *player, CombatEntity *enemy) {
    // display both player and enemy HP at the start of the turn
    printf("\nYour HP: %d | Enemy HP: %d\n",
           player->c_entity.entity.health, enemy->entity.health);

    // get and validate player's chosen action (attack or heal)
    int action = combat_get_userAction();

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

            int item = 0;
            printInventory(player->inventory, player->inventoryCount);
            printf("Item: ");
            item = combat_get_userInt();
            while (item < 1 || item > player->inventoryCount - 1) {
                puts("Invalid item.");
                item = combat_get_userInt();
            }

            useItem(player, item);

            return;

        case 3:
            printInventory(player->inventory, player->inventoryCount);
            combat_playerTurn(player, enemy);
            return;
    }
}

/*
Method combat_enemyTurn() handles enemy turn execution. 
Enemy rolls to hit, checks if roll meets player armor, 
applies damage if successful, and prints results to player.

Additional notes:
- Enemy behavior is fully deterministic except for RNG rolls
- Structure is similar to the player's attack logic for consistency
- Does not require user input, only prints outcomes
- Uses combat_rng() for both hit chance and damage amount
*/
void combat_enemyTurn(CombatEntity *enemy, Player *player) {
    // display turn header for clarity
    printf("\n=== Enemy Turn ===\n");

    attack(*enemy, &player->c_entity);
    return;
}

/*
Method combat_run() is the main loop controlling combat sequence. 
Alternates between player and enemy turns. Checks for win/lose 
conditions after each turn and prints final result.

Additional notes:
- This loop continues until either combatant reaches 0 HP
- Ensures player always acts first each round for consistency
- Calls combat_playerTurn() and combat_enemyTurn() in order
- Returns immediately once a win/lose condition is met
- This method ties together every other combat I/O function
*/
void combat_run(Player player, CombatEntity enemy) {
    printf("A %s appeared!\n", enemy.entity.name);
    bool turn = rand() % 2; // 0 = player, 1 = enemy
    // continue looping while both player and enemy are alive
    while (player.c_entity.entity.health > 0 && enemy.entity.health > 0) {
        switch (turn) {
            case 0:
                // process the player's full turn (attack or heal)
                combat_playerTurn(&player, &enemy);
                turn = !turn;
                break;
            case 1:
                // process the enemy's turn
                combat_enemyTurn(&enemy, &player);
                turn = !turn;
                break;
        }
    }

    if (enemy.entity.health <= 0) {
        printf("\n=== You Win! ===\n");
        return;
    } else {
        printf("\n=== You Lose! ===\n");
        return;
    }
}
