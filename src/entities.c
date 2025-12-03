#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "entities.h"
#include "item.h"
#include "combat.h"
#include "shop.h"

/* ---------------------------------------------------------
 * Create a CombatEntity wrapper
 * --------------------------------------------------------- */
CombatEntity createCEntity(Entity entity, ToolItem *weapon, ArmorItem *armor) {
    CombatEntity c;
    c.entity = entity;
    c.weapon = weapon;
    c.armor  = armor;
    return c;
}

/* ---------------------------------------------------------
 * Create Player
 * --------------------------------------------------------- */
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
    for (int i = 0; i < INVENTORY_SIZE; i++)
        player.inventory[i] = NULL;

    shop(&player, startingWealth);
    return player;
}

/* ---------------------------------------------------------
 * Create Enemy Entity from data/entities.txt
 * --------------------------------------------------------- */
Entity createEntity(int id) {
    FILE *file = fopen("./data/entities.txt", "r");
    if (!file) return (Entity){ .maxHealth = -1 };

    int currentId;
    Entity e = { .maxHealth = -1 };

    while (fscanf(file, "%d", &currentId) != EOF) {

        if (currentId == id) {
            fscanf(file, "%s %d %d",
                   e.name, (int*)&e.type, &e.maxHealth);
            e.health = e.maxHealth;
            fclose(file);
            return e;
        }

        int c = fgetc(file);
        while (c != '\n' && c != EOF) c = fgetc(file);
    }

    fclose(file);
    return e;
}

/* ---------------------------------------------------------
 * Free CombatEntity weapons/armor
 * --------------------------------------------------------- */
void freeCombatEntity(CombatEntity *c) {
    if (c->weapon) free(c->weapon);
    if (c->armor)  free(c->armor);
    c->weapon = NULL;
    c->armor  = NULL;
}
