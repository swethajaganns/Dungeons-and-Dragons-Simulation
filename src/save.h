#ifndef SAVE_H
#define SAVE_H

#include "entities.h"

// Save the game to saves/<basename>.txt
int save_game(Player *player, const char *basename);

// Load the game from saves/<basename>.txt
int load_game(Player *player, const char *basename);

#endif
