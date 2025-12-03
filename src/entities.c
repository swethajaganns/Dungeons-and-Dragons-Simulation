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
    FILE *f = fopen("./data/entities.txt", "r");
    if (!f) {
        printf("Could not open entities file.\n");
        return (Entity){ENEMY, "\0", -1, -1};
    }

    int currentId;
    while (fscanf(f, "%d", &currentId) != EOF) {
        if (currentId == id) {
            char name[NAMELENGTH];
            int type_int, maxHP;

            fscanf(f, "%s %d %d", name, &type_int, &maxHP);

            Entity e;
            e.type = (type_int == 1 ? ENEMY : BASIC);
            strncpy(e.name, name, NAMELENGTH);
            e.name[NAMELENGTH] = '\0';
            e.maxHealth = maxHP;
            e.health    = maxHP;

            fclose(f);
            return e;
        }

        int c = fgetc(f);
        while (c != '\n' && c != EOF)
            c = fgetc(f);
    }

    fclose(f);
    return (Entity){ENEMY, "\0", -1, -1};
}

/*
 * ---------------------------------------------------------
 *                Use Item (Updated Healing Logic)
 * ---------------------------------------------------------
 * - Does NOT consume the item if HP is already full.
 * - Properly prints HP restored.
 * - Correct handling of full-restore behavior.
 */
void useItem(Player *player, int choiceIndex) {
    int index = choiceIndex - 1;

    if (index < 0 || index >= player->inventoryCount) {
        printf("%s looked for an item in the wrong place.\n",
               player->c_entity.entity.name);
        return;
    }

    Item *selected = player->inventory[index];

    if (selected->type != HEALING) {
        printf("That item cannot be used right now.\n");
        return;
    }

    HealingItem *h = (HealingItem*)selected;

    int maxHP = player->c_entity.entity.maxHealth;
    int hp    = player->c_entity.entity.health;

    // Case 1 – Already full HP
    if (hp >= maxHP) {
        printf("You are already at full HP!\n");
        return;  // item NOT consumed
    }

    // Apply healing
    int oldHP = hp;
    hp += h->healing;

    if (hp > maxHP) {
        hp = maxHP;
    }

    int gained = hp - oldHP;
    player->c_entity.entity.health = hp;

    printf("Used ");
    printItem((Item*)h);

    if (gained == 0) {
        printf(", but it had no effect.\n");
    } else if (hp == maxHP) {
        printf("! HP fully restored.\n");
    } else {
        printf(" and regained %d HP!\n", gained);
    }

    // Remove item from inventory ONLY AFTER successful use
    Item *toDelete = player->inventory[index];
    for (int i = index; i < player->inventoryCount - 1; i++) {
        player->inventory[i] = player->inventory[i + 1];
    }
    player->inventory[player->inventoryCount - 1] = NULL;
    player->inventoryCount--;

    free(toDelete);
}

/*
 * ---------------------------------------------------------
 *                 Attack Logic (unchanged)
 * ---------------------------------------------------------
 */
void attack(CombatEntity attacker, CombatEntity *recipient) {
    if (attacker.weapon == NULL) {
        printf("%s tries to attack, but has no weapon!\n",
               attacker.entity.name);
        return;
    }

    int roll = (rand() % 20) + 1;

    printf("%s attacks %s with their %s\n",
           attacker.entity.name,
           recipient->entity.name,
           attacker.weapon->item.name);

    if (roll <= recipient->armor->defence) {
        printf("The attack missed!\n");
        return;
    }

    int damage = (rand() % attacker.weapon->damage) + 1;
    recipient->entity.health -= damage;

    printf("%s dealt %d damage to %s using their %s!\n",
           attacker.entity.name,
           damage,
           recipient->entity.name,
           attacker.weapon->item.name);
}

/*
 * ---------------------------------------------------------
 *                   Add Item to Inventory
 * ---------------------------------------------------------
 */
void addItem(Player *player, Item *item) {
    if (player->inventoryCount >= INVENTORY_SIZE) {
        printf("Inventory full.\n");
        return;
    }

    player->inventory[player->inventoryCount] = item;
    player->inventoryCount++;
}

/*
 * ---------------------------------------------------------
 *                   Free Combat Entity
 * ---------------------------------------------------------
 */
void freeCombatEntity(CombatEntity *c) {
    if (c->weapon) free(c->weapon);
    if (c->armor)  free(c->armor);
}
