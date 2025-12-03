#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "shop.h"
#include "item.h"
#include "entities.h"

/* ---------------------------------------------------------
 * Add item to player inventory
 * --------------------------------------------------------- */
void addItem(Player *p, Item *it) {
    if (p->inventoryCount >= INVENTORY_SIZE) {
        free(it);
        return;
    }
    p->inventory[p->inventoryCount++] = it;
}

/* ---------------------------------------------------------
 * Weapon Selection
 * --------------------------------------------------------- */
static ToolItem *chooseWeapon(int *gold) {
    printf("Choose your weapon:\n");
    printf("1. Dagger | 8 damage | 10 gold\n");
    printf("2. Longsword | 15 damage | 20 gold\n");
    printf("3. Greataxe | 20 damage | 30 gold\n");
    printf("Enter choice: ");

    int choice;
    scanf("%d", &choice);

    int id = (choice == 1) ? 200 :
             (choice == 2) ? 201 : 202;

    ToolItem *w = (ToolItem*)createItem(id);

    if (*gold < w->cost) {
        printf("Not enough gold! Defaulting to Dagger.\n");
        free(w);
        w = (ToolItem*)createItem(200);
    } else {
        *gold -= w->cost;
    }

    return w;
}

/* ---------------------------------------------------------
 * Armor selection
 * --------------------------------------------------------- */
static ArmorItem *chooseArmor(int *gold) {
    printf("\nChoose your armor:\n");
    printf("1. Leather | 8 defence | 10 gold\n");
    printf("2. Chainmail | 10 defence | 20 gold\n");
    printf("3. Plate | 12 defence | 30 gold\n");
    printf("Enter choice: ");

    int ch;
    scanf("%d", &ch);

    int id = (ch == 1) ? 300 :
             (ch == 2) ? 301 : 302;

    ArmorItem *a = (ArmorItem*)createItem(id);

    if (*gold < a->cost) {
        printf("Not enough gold! Defaulting to Leather.\n");
        free(a);
        a = (ArmorItem*)createItem(300);
    } else {
        *gold -= a->cost;
    }

    return a;
}

/* ---------------------------------------------------------
 * Healing bundle
 * --------------------------------------------------------- */
static void chooseHealing(Player *p, int *gold) {
    printf("\nChoose your healing item bundle:\n");
    printf("1. 10 gold for 2 items\n");
    printf("2. 20 gold for 4 items\n");
    printf("3. 30 gold for 6 items\n");
    printf("Enter choice: ");

    int ch;
    scanf("%d", &ch);

    int price = 10 * ch;
    int count = 2 * ch;

    if (*gold < price) {
        printf("Not enough gold for healing items.\n");
        return;
    }
    *gold -= price;

    for (int i = 0; i < count; i++) {
        int id = 100 + (rand() % 7);
        Item *it = createItem(id);
        if (it) addItem(p, it);
    }
}

/* ---------------------------------------------------------
 * Main shop
 * --------------------------------------------------------- */
void shop(Player *p, int startingGold) {
    printf("=== Welcome to the Shop ===\n");
    printf("You have %d gold.\n", startingGold);

    int gold = startingGold;

    p->c_entity.weapon = chooseWeapon(&gold);
    printf("\nRemaining gold: %d\n", gold);

    p->c_entity.armor = chooseArmor(&gold);
    printf("\nRemaining gold: %d\n", gold);

    chooseHealing(p, &gold);
}
