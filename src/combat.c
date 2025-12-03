#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "entities.h"
#include "item.h"
#include "combat.h"

// Provided by dndgame.c
void show_help_menu_interactive();

/* ---------------------------------------------------------
 * Safe numbers + help-handling input
 * --------------------------------------------------------- */
int getUserInput() {
    char buf[32];

    while (1) {
        if (scanf("%31s", buf) != 1) return -1;

        if (!strcmp(buf, "help") || !strcmp(buf, "h") || !strcmp(buf, "--help")) {
            show_help_menu_interactive();
            printf("Enter choice: ");
            continue;
        }

        char *end;
        long val = strtol(buf, &end, 10);
        if (*end == '\0') return (int)val;

        printf("Invalid input. Enter a number: ");
    }
}

/* ---------------------------------------------------------
 * Attack
 * --------------------------------------------------------- */
void attack(CombatEntity attacker, CombatEntity *recipient) {
    printf("%s attacks %s with their %s\n",
           attacker.entity.name,
           recipient->entity.name,
           attacker.weapon->item.name);

    int roll = (rand() % 20) + 1;

    if (roll <= recipient->armor->defence) {
        printf("The attack missed!\n");
        return;
    }

    int dmg = (rand() % attacker.weapon->damage) + 1;
    recipient->entity.health -= dmg;

    printf("%s dealt %d damage to %s using their %s!\n",
           attacker.entity.name, dmg,
           recipient->entity.name,
           attacker.weapon->item.name);
}

/* ---------------------------------------------------------
 * Use Item (healing only)
 * --------------------------------------------------------- */
void useItem(Player *player, int index1) {
    int index = index1 - 1;
    if (index < 0 || index >= player->inventoryCount) {
        printf("No item there.\n");
        return;
    }

    Item *it = player->inventory[index];
    if (it->type != HEALING) {
        printf("That item can't be used.\n");
        return;
    }

    HealingItem *h = (HealingItem*)it;

    int missing = player->c_entity.entity.maxHealth - player->c_entity.entity.health;
    if (missing <= 0) {
        printf("You are already at full HP!\n");
        return;
    }

    int heal = h->healing;
    if (heal > missing) heal = missing;

    player->c_entity.entity.health += heal;

    printf("Used ");
    printItem((Item*)h);
    printf(" and restored %d HP!\n", heal);

    free(player->inventory[index]);

    for (int i = index; i < player->inventoryCount - 1; i++)
        player->inventory[i] = player->inventory[i + 1];

    player->inventoryCount--;
}

/* ---------------------------------------------------------
 * Player turn
 * --------------------------------------------------------- */
int getAction() {
    printf("\n========== Your Turn ==========\n");
    printf("Choose an action:\n");
    printf("1. Attack\n");
    printf("2. Use Item\n");
    printf("3. View Inventory\n");
    printf("Enter choice: ");

    int c = getUserInput();
    while (c < 1 || c > 3) {
        printf("Invalid choice. Enter 1–3: ");
        c = getUserInput();
    }
    return c;
}

void playerTurn(Player *p, CombatEntity *e) {
    printf("\nYour HP: %d | Enemy HP: %d\n",
           p->c_entity.entity.health, e->entity.health);

    int action = getAction();

    if (action == 1) {
        attack(p->c_entity, e);
        return;
    }

    if (action == 2) {
        if (p->inventoryCount == 0) {
            printf("You have no items.\n");
            return;
        }
        printInventory(p->inventory, p->inventoryCount);
        printf("Item: ");
        int item = getUserInput();
        useItem(p, item);
        return;
    }

    if (action == 3) {
        printInventory(p->inventory, p->inventoryCount);
        playerTurn(p, e);
    }
}

/* ---------------------------------------------------------
 * Enemy turn
 * --------------------------------------------------------- */
void enemyTurn(CombatEntity *e, Player *p) {
    printf("\n========== Enemy Turn ==========\n");
    attack(*e, &p->c_entity);
}

/* ---------------------------------------------------------
 * Combat Loop
 * --------------------------------------------------------- */
int combat(Player *player, CombatEntity *enemy) {
    printf("\nA %s appeared!\n", enemy->entity.name);

    bool playerTurnFlag = rand() % 2;
    int round = 1;

    while (player->c_entity.entity.health > 0 &&
           enemy->entity.health > 0) {

        printf("\n--------------------Round %d--------------------\n", round);
        round++;

        if (playerTurnFlag)
            playerTurn(player, enemy);
        else
            enemyTurn(enemy, player);

        playerTurnFlag = !playerTurnFlag;
    }

    if (enemy->entity.health <= 0) {
        printf("\n=== You Win! ===\n");
        return 1;
    }
    printf("\n=== You Lose! ===\n");
    return 0;
}
