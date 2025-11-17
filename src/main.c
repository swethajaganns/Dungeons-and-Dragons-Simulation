#include <stdio.h>
#include "shop/shop.h"
#include "entity/entity.h"
#include "combat/combat.h"
#include "items/items.h"

int main() {
    int currency = 50;

    // Shop System (your part + Tianyu’s part later)
    shop_display_menu(currency);

    int weapon_choice = shop_choose_weapon();
    int armor_choice  = shop_choose_armor();
    int heal_choice   = shop_choose_healing();

    // Placeholder entity creation until Tianyu completes his part
    Entity player = create_temp_player();   // in entity.c
    Entity enemy  = create_temp_enemy();    // in entity.c

    // Combat System placeholder
    printf("\nCombat system not implemented yet.\n");
    printf("Player and enemy structures created successfully.\n");

    return 0;
}
