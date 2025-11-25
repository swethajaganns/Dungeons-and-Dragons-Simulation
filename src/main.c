#include <stdio.h>
#include <string.h>
#include "shop/shop.h"
#include "entity/entity.h"
#include "combat/combat.h"
#include "items/items.h"

// ---------------- HELP FLAG ----------------

void print_help() {
    printf("Dungeons & Dragons Combat Simulator – Increment 1\n");
    printf("-------------------------------------------------\n");
    printf("Usage: ./game [--help]\n\n");

    printf("Components Included in Increment 1:\n\n");

    printf("  Shop System (Parvini):\n");
    printf("    - Displays shop menu\n");
    printf("    - Collects user input\n");
    printf("    - Validates input safely\n\n");

    printf("  Shop Logic (Tianyu):\n");
    printf("    - NOT implemented in Increment 1\n");
    printf("    - Will assign stats in Increment 2\n\n");

    printf("  Combat System (Jack + Swetha):\n");
    printf("    - Placeholder only for Increment 1\n");
    printf("    - Full combat in Increment 2\n\n");

    printf("  Entity System:\n");
    printf("    - Creates temporary Player and Enemy structs\n");
    printf("    - Used to demonstrate end-to-end compilation\n\n");

}

// ---------------- MAIN PROGRAM ----------------

int main(int argc, char *argv[]) {

    // Check for --help flag
    if (argc > 1 && strcmp(argv[1], "--help") == 0) {
        print_help();
        return 0;
    }

    int currency = 50;

    // Display shop
    shop_display_menu(currency);
    int weapon_choice = shop_choose_weapon();
    int armor_choice  = shop_choose_armor();
    int heal_choice   = shop_choose_healing();

    // Temporary entity creation for Increment 1
    Entity player = create_temp_player();
    Entity enemy  = create_temp_enemy();

    printf("\n--- Increment 1 Summary ---\n");
    printf("Shop choices collected:\n");
    printf("  Weapon choice: %d\n", weapon_choice);
    printf("  Armor choice:  %d\n", armor_choice);
    printf("  Heal choice:   %d\n\n", heal_choice);

    printf("Entities created (placeholder values):\n");
    printf("  Player HP: %d/%d\n", player.hp, player.max_hp);
    printf("  Enemy  HP: %d/%d\n", enemy.hp, enemy.max_hp);

    printf("\nCombat system not implemented yet (as expected for Increment 1).\n");
    printf("Program reached the end successfully.\n");

    return 0;
}
