#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "entities.h"
#include "item.h"
#include "shop.h"

/*
 * ---------------------------------------------------------
 *          Create a Combat Entity (Player or Enemy)
 * ---------------------------------------------------------
 */
CombatEntity createCEntity(Entity entity, ToolItem *weapon, ArmorItem *armor) {
    CombatEntity c;
    c.entity = entity;
    c.weapon = weapon;
    c.armor  = armor;
    return c;
}

/*
 * ---------------------------------------------------------
 *                      Create Player
 * ---------------------------------------------------------
 * Player starts with given max HP and visits the shop.
 */
Player createPlayer(char *name, int maxHealth, int startingWealth) {
    Player player;

    player.c_entity.entity.type = PLAYER;
    strncpy(player.c_entity.entity.name, name, NAMELENGTH);
    player.c_entity.entity.name[NAMELENGTH] = '\0';

    player.c_entity.entity.maxHealth = maxHealth;
    player.c_entity.entity.health    = maxHealth;

    player.c_entity.weapon = NULL;
    player.c_entity.armor  = NULL;

    player.inventoryCount = 0;
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        player.inventory[i] = NULL;
    }

    // Shop assigns weapon, armor, and healing items
    shop(&player, startingWealth);

    return player;
}

/*
 * ---------------------------------------------------------
 *                   Create Enemy Entity
 * ---------------------------------------------------------
 * Reads from data/entities.txt using an ID.
 *
 * Expected file format:
 *     ID name type maxHealth
 */
Entity createEntity(int id) {
    FILE *entities = fopen("./data/entities.txt", "r");
    if (!entities) return (Entity){ .maxHealth = -1 };

    int currentId;
    Entity e;

    while (fscanf(entities, "%d", &currentId) != EOF) {
        if (currentId == id) {
            char name[NAMELENGTH];
            int type;
            int maxHP;

            fscanf(entities, "%s %d %d", name, &type, &maxHP);

            strncpy(e.name, name, NAMELENGTH);
            e.name[NAMELENGTH] = '\0';

            e.type = (type == 1 ? ENEMY : BASIC);
            e.maxHealth = maxHP;
            e.health = maxHP;

            fclose(entities);
            return e;
        }

        // skip rest of line
        int c = fgetc(entities);
        while (c != '\n' && c != EOF) c = fgetc(entities);
    }

    fclose(entities);
    return (Entity){ .maxHealth = -1 };
}

/*
 * ---------------------------------------------------------
 *                     Free Combat Entity
 * ---------------------------------------------------------
 */
void freeCombatEntity(CombatEntity *c) {
    if (c->weapon) free(c->weapon);
    if (c->armor) free(c->armor);
}
