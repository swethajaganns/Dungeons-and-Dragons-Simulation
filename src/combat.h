#ifndef COMBAT_H
#define COMBAT_H

#include "entities.h"

/*
 * combat
 * ------
 * Runs the full combat loop between the player and the enemy.
 * This function:
 *   - announces the encounter
 *   - alternates turns between the player and the enemy
 *   - processes attack, item use, and enemy actions
 *   - continues until either the player or the enemy reaches 0 health
 *
 * Parameters:
 *   player: pointer to the Player struct so health and inventory can be updated
 *   enemy:  pointer to the CombatEntity enemy so health can be modified
 *
 * Returns:
 *   0 if the player is defeated
 *   1 if the enemy is defeated
 *
 * All combat logic (turn order, input, and damage calculation) is handled inside
 * this function. The caller only receives the win/lose result.
 */
int combat(Player *player, CombatEntity *enemy);

#endif
