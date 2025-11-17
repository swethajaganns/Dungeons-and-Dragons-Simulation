#include <stdio.h>
#include "shop.h"

void shop_display_menu(int currency) {
    printf("=== Welcome to the Shop ===\n");
    printf("You have %d gold.\n", currency);
    printf("You must choose: weapon, armor, healing bundle.\n\n");
}

int shop_choose_weapon() {
    int choice;
    printf("Choose your weapon:\n");
    printf("1. Dagger (10 gold)\n");
    printf("2. Longsword (20 gold)\n");
    printf("3. Great Axe (30 gold)\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 3) {
        printf("Invalid choice. Try again: ");
        scanf("%d", &choice);
    }
    return choice;
}

int shop_choose_armor() {
    int choice;
    printf("\nChoose your armor:\n");
    printf("1. Leather (10 gold)\n");
    printf("2. Chainmail (20 gold)\n");
    printf("3. Plate (30 gold)\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 3) {
        printf("Invalid choice. Try again: ");
        scanf("%d", &choice);
    }
    return choice;
}

int shop_choose_healing() {
    int choice;
    printf("\nChoose your healing item bundle:\n");
    printf("1. Small pack (10 gold, 2 heals)\n");
    printf("2. Medium pack (20 gold, 4 heals)\n");
    printf("3. Large pack (30 gold, 6 heals)\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 3) {
        printf("Invalid choice. Try again: ");
        scanf("%d", &choice);
    }
    return choice;
}
