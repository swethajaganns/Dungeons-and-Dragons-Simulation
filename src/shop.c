#include <stdio.h>
#include <stdlib.h>
#include "shop.h"

/* Reads a valid integer and clears input buffer */
int get_valid_int() {
    int value;
    int result;

    result = scanf("%d", &value);

    // If scanf fails (user typed letters/blank/etc.)
    while (result != 1) {
        printf("Invalid input. Please enter a number: ");

        // Clear invalid input from buffer
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}

        result = scanf("%d", &value);
    }

    // Clear trailing characters in buffer
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    return value;
}

void shop_display_menu(int wealth) {
    printf("=== Welcome to the Shop ===\n");
    printf("You have %d gold.\n", wealth);
    printf("You must choose: weapon, armor, healing bundle.\n\n");
}

int shop_choose_weapon() {
    printf("Choose your weapon:\n");
    printf("1. Dagger (10 gold)\n");
    printf("2. Longsword (20 gold)\n");
    printf("3. Great Axe (30 gold)\n");
    printf("Enter choice: ");

    int choice = get_valid_int();

    while (choice < 1 || choice > 3) {
        printf("Invalid choice. Try again: ");
        choice = get_valid_int();
    }

    return choice;
}

int shop_choose_armor() {
    printf("\nChoose your armor:\n");
    printf("1. Leather (10 gold)\n");
    printf("2. Chainmail (20 gold)\n");
    printf("3. Plate (30 gold)\n");
    printf("Enter choice: ");

    int choice = get_valid_int();

    while (choice < 1 || choice > 3) {
        printf("Invalid choice. Try again: ");
        choice = get_valid_int();
    }

    return choice;
}

int shop_choose_healing() {
    printf("\nChoose your healing item bundle:\n");
    printf("1. Small pack (10 gold, 2 heals)\n");
    printf("2. Medium pack (20 gold, 4 heals)\n");
    printf("3. Large pack (30 gold, 6 heals)\n");
    printf("Enter choice: ");

    int choice = get_valid_int();

    while (choice < 1 || choice > 3) {
        printf("Invalid choice. Try again: ");
        choice = get_valid_int();
    }

    return choice;
}

void shop() {

}

