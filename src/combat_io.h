#ifndef COMBAT_IO_H
#define COMBAT_IO_H

#include "entity.h"

/*
Helper method clear_input_buffer() created to 
check and validate input. This method removes all 
remaining characters in the input stream.
*/
void clear_input_buffer();

/*
Method combat_get_userInt() is used to read valid input from 
player. Clears buffer and returns validated integer.
*/
int combat_get_userInt();

/*
Method combat_get_userAction() is created to display combat menu,
read player choice, validate the choice, and return it.
*/
int combat_get_userAction();

/*
Method combat_rng() generates a random number between the
specified min and max values.
*/
int combat_rng(int min, int max);

/*
Method combat_heal() handles the player's heal action. 
Reduces healsLeft, restores HP, and prints results.
*/
void combat_heal(Entity *player);

/*
Method combat_playerTurn() executes the full player turn logic. 
Displays HP, reads action, performs attack or heal.
*/
void combat_playerTurn(Entity *player, Entity *enemy);

/*
Method combat_enemyTurn() handles enemy attack logic. 
Enemy rolls to hit and deals damage if successful.
*/
void combat_enemyTurn(Entity *enemy, Entity *player);

/*
Method combat_run() controls the full combat loop. 
Alternates between player and enemy until win/lose.
*/
void combat_run(Entity *player, Entity *enemy);

#endif
