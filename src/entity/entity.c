#include <string.h>
#include "entity.h"

Entity create_temp_player() {
    Entity p;
    strcpy(p.name, "Player");
    p.max_hp = 20;
    p.hp = 20;
    p.armor_class = 10;
    p.damage_die = 6;
    p.heal_charges = 3;
    return p;
}

Entity create_temp_enemy() {
    Entity e;
    strcpy(e.name, "Enemy");
    e.max_hp = 15;
    e.hp = 15;
    e.armor_class = 8;
    e.damage_die = 4;
    e.heal_charges = 0;
    return e;
}
