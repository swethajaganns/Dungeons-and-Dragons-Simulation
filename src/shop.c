#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "shop.h"
#include "item.h"

// Defined in dndgame.c
void show_help_menu_interactive();

#define WEAPON_OPTIONS 3
#define ARMOR_OPTIONS 3
#define HEALING_OPTIONS 3

/*
 * Reads a valid integer and supports help / h / --help.
 */
int get_valid_int() {
    char buffer[32];

    while (1) {
        int result = scanf("%31s", buffer);
        if (result != 1) {
            fprintf(stderr, "\nEncountered unexpected EOF, exiting...\n");
            return -1;
        }

        if (strcmp(buffer, "help") == 0 ||
            strcmp(buffer, "h") == 0 ||
            strcmp(buffer, "--help") == 0) {
            show_help_menu_interactive();
            printf("Enter choice: ");
            continue;
        }

        char *endptr;
        long val = strtol(buffer, &endptr, 10);
        if (*endptr != '\0') {
            printf("Invalid input. Please enter a number: ");
            continue;
        }

        return (int)val;
    }
}

void shop_display_menu(int wealth) {
    printf("=== Welcome to the Shop ===\n");
    printf("You have %d gold.\n", wealth);
    printf("You must choose: weapon, armor, healing bundle.\n\n");
}

ToolItem *shop_choose_weapon(ToolItem *options[], int numberOfOptions, int *wealth) {
    printf("Choose your weapon:\n");

    for (int i = 0; i < numberOfOptions; i++) {
        printf("%d. %s | %d damage | %d gold\n",
            i + 1, options[i]->item.name, options[i]->damage, options[i]->cost);
    }

    printf("Enter choice: ");
    int choice = get_valid_int();

    while (choice < 1 || choice > numberOfOptions || options[choice - 1]->cost > *wealth) {
        if (choice == -1) {
            return NULL;
        }

        if (choice > 0 && choice <= numberOfOptions && options[choice - 1]->cost > *wealth) {
            printf("Not enough gold.\n");
        } else {
            printf("Invalid choice.\n");
        }

        printf("Enter choice: ");
        choice = get_valid_int();
    }

    for (int i = 0; i < numberOfOptions; i++) {
        if (options[i] != options[choice - 1]) {
            free(options[i]);
        }
    }

    *wealth -= options[choice - 1]->cost;
    return options[choice - 1];
}

ArmorItem *shop_choose_armor(ArmorItem *options[], int numberOfOptions, int *wealth) {
    printf("Choose your armor:\n");

    for (int i = 0; i < numberOfOptions; i++) {
        printf("%d. %s | %d defence | %d gold\n",
            i + 1, options[i]->item.name, options[i]->defence, options[i]->cost);
    }

    printf("Enter choice: ");
    int choice = get_valid_int();

    while (choice < 1 || choice > numberOfOptions || options[choice - 1]->cost > *wealth) {
        if (choice == -1) {
            return NULL;
        }

        if (choice > 0 && choice <= numberOfOptions && options[choice - 1]->cost > *wealth) {
            printf("Not enough gold.\n");
        } else {
            printf("Invalid choice.\n");
        }

        printf("Enter choice: ");
        choice = get_valid_int();
    }

    for (int i = 0; i < numberOfOptions; i++) {
        if (options[i] != options[choice - 1]) {
            free(options[i]);
        }
    }

    *wealth -= options[choice - 1]->cost;
    return options[choice - 1];
}

int shop_choose_healing(Player *player, int numberOfBundles,
        int healingBundles[numberOfBundles][2], int *wealth) {
    printf("Choose your healing item bundle:\n");
    for (int i = 0; i < numberOfBundles; i++) {
        printf("%d. %d gold for %d random items\n",
            i + 1, healingBundles[i][0], healingBundles[i][1]);
    }

    printf("Enter choice: ");
    int choice = get_valid_int();

    while (choice < 1 || choice > numberOfBundles || healingBundles[choice - 1][0] > *wealth) {
        if (choice == -1) {
            return -1;
        }

        if (choice > 0 && choice <= numberOfBundles && healingBundles[choice - 1][0] > *wealth) {
            printf("Not enough gold.\n");
        } else {
            printf("Invalid choice.\n");
        }

        printf("Enter choice: ");
        choice = get_valid_int();
    }

    for (int i = 0; i < healingBundles[choice - 1][1]; i++) {
        Item *item = NULL;
        while (item == NULL) {
            int id = (rand() % 100) + 100;
            item = createItem(id);
        }

        addItem(player, item);
    }

    *wealth -= healingBundles[choice - 1][0];
    return EXIT_SUCCESS;
}

void shop(Player *player, int startingWealth) {
    int wealth = startingWealth;
    shop_display_menu(wealth);

    ToolItem *dagger    = (ToolItem*)createItem(200);
    ToolItem *longsword = (ToolItem*)createItem(201);
    ToolItem *greataxe  = (ToolItem*)createItem(202);
    ToolItem *weaponOptions[WEAPON_OPTIONS] = {dagger, longsword, greataxe};

    int minimumCost = INT_MAX;
    for (int i = 0; i < WEAPON_OPTIONS; i++) {
        int newCost = weaponOptions[i]->cost;
        if (minimumCost > newCost)
            minimumCost = newCost;
    }

    if (wealth < minimumCost) {
        puts("\nOut of gold.");
        return;
    }

    player->c_entity.weapon = shop_choose_weapon(weaponOptions, WEAPON_OPTIONS, &wealth);
    if (player->c_entity.weapon == NULL) {
        for (int i = 0; i < WEAPON_OPTIONS; i++) {
            free(weaponOptions[i]);
        }

        exit(1);
    }

    ArmorItem *leather   = (ArmorItem*)createItem(300);
    ArmorItem *chainmail = (ArmorItem*)createItem(301);
    ArmorItem *plate     = (ArmorItem*)createItem(302);
    ArmorItem *armorOptions[ARMOR_OPTIONS] = {leather, chainmail, plate};

    minimumCost = INT_MAX;
    for (int i = 0; i < ARMOR_OPTIONS; i++) {
        int newCost = armorOptions[i]->cost;
        if (minimumCost > newCost)
            minimumCost = newCost;
    }

    if (wealth < minimumCost) {
        puts("\nOut of gold.");
        return;
    }

    printf("\nRemaining gold: %d\n", wealth);
    player->c_entity.armor = shop_choose_armor(armorOptions, ARMOR_OPTIONS, &wealth);
    if (player->c_entity.armor == NULL) {
        for (int i = 0; i < ARMOR_OPTIONS; i++) {
            free(armorOptions[i]);
        }

        exit(1);
    }

    // Define healing bundle cost and size 0 = cost 1 = size
    int healingBundles[HEALING_OPTIONS][2];
    healingBundles[0][0] = 10; healingBundles[0][1] = 2;
    healingBundles[1][0] = 20; healingBundles[1][1] = 4;
    healingBundles[2][0] = 30; healingBundles[2][1] = 6;

    minimumCost = INT_MAX;
    for (int i = 0; i < HEALING_OPTIONS; i++) {
        int newCost = healingBundles[i][0];
        if (minimumCost > newCost)
            minimumCost = newCost;
    }

    if (wealth < minimumCost) {
        puts("\nOut of gold.");
        return;
    }

    printf("\nRemaining gold: %d\n", wealth);
    int result = shop_choose_healing(player, HEALING_OPTIONS, healingBundles, &wealth);
    if (result == -1)
        exit(1);

    return;
}
