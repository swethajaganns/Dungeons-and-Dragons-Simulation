#include <stdlib.h>
#include <stdio.h>
#include "combat_io.h"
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
    printf("2. Heal\n");
    printf("Enter choice: ");  // fixed typo

    int user_choice = combat_get_userInt();

    // validate input
    while (user_choice < 1 || user_choice > 2) {
        printf("Invalid choice. Enter 1 or 2: ");
        user_choice = combat_get_userInt(); // get input again if initial input is determined invalid
    }
    return user_choice;
}

/*
Method combat_rng() is used to generate a random 
value between given min and max values. Used for 
hit rolls, damage rolls, and healing actions.
*/
int combat_rng(int min, int max) {
    int gen_val = rand() % (max - min + 1) + min;
    return gen_val;
}

/*
Method combat_heal() handles the player's heal action. 
Reduces healsLeft, restores a random amount of health, 
ensures HP does not exceed max HP, and prints updated values.

This method also prevents healing when no items remain and 
uses combat_rng() to calculate a random healing amount based on 
defined min/max healing values for the player.
*/
void combat_heal(Entity *player) {
    // display message if player does not have healing items left
    if (player->healsLeft <= 0) {
        printf("You cannot heal anymore!\n");
        return;
    }
    
    // assign random values using method combat_rng() for player's 
    // min healing (healMin) and max healing (healMax)
    int heal_amt = combat_rng(player->healMin, player->healMax);
    // update player's HP by adding healing amount
    player->currentHP += heal_amt;

    // ensure the player's HP does not exceed the maximum HP allowed
    if (player->currentHP > player->maxHP) player->currentHP = player->maxHP;

    // reduce the number of heals left after performing the heal action
    player->healsLeft--;

    // display the amount healed and player's new HP after healing
    printf("You healed for %d HP. \nCurrent HP: %d\n", heal_amt, player->currentHP);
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
void combat_playerTurn(Entity *player, Entity *enemy) {
    // display both player and enemy HP at the start of the turn
    printf("\nYour HP: %d | Enemy HP: %d\n",
           player->currentHP, enemy->currentHP);

    // get and validate player's chosen action (attack or heal)
    int action = combat_get_userAction();

    // handle attack action
    if (action == 1) {
        // roll to hit using combat_rng
        int hit_roll = combat_rng(1, 20);
        printf("You roll a %d to hit.\n", hit_roll);

        // compare hit roll with enemy armorClass to determine hit/miss
        if (hit_roll >= enemy->armorClass) {
            // successful hit → roll damage and apply it to enemy HP
            int damage = combat_rng(player->damageMin, player->damageMax);
            enemy->currentHP -= damage;
            printf("You hit the enemy for %d damage!\n", damage);
        } else {
            // if the hit roll is lower than enemy armorClass
            printf("You miss!\n");
        }
    } 
    else {
        // handle heal action if user selects option 2
        combat_heal(player);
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
void combat_enemyTurn(Entity *enemy, Entity *player) {
    // display turn header for clarity
    printf("\n=== Enemy Turn ===\n");

    // enemy rolls to determine if attack hits
    int hit_roll = combat_rng(1, 20);
    printf("Enemy rolls a %d to hit.\n", hit_roll);

    // compare hit roll with player's armorClass
    if (hit_roll >= player->armorClass) {
        // successful hit; roll damage and apply to player HP
        int damage = combat_rng(enemy->damageMin, enemy->damageMax);
        player->currentHP -= damage;
        printf("Enemy hits you for %d damage!\n", damage);
    } else {
        // enemy misses if roll is too low
        printf("Enemy misses!\n");
    }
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
void combat_run(Entity *player, Entity *enemy) {
    // continue looping while both player and enemy are alive
    while (player->currentHP > 0 && enemy->currentHP > 0) {

        // process the player's full turn (attack or heal)
        combat_playerTurn(player, enemy);

        // check if enemy is defeated after player turn
        if (enemy->currentHP <= 0) {
            printf("\n=== You Win! ===\n");
            return;
        }

        // process the enemy's turn
        combat_enemyTurn(enemy, player);

        // check if player is defeated after enemy turn
        if (player->currentHP <= 0) {
            printf("\n=== You Lose! ===\n");
            return;
        }
    }
}







