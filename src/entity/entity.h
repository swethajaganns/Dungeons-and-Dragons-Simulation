#ifndef ENTITY_H
#define ENTITY_H

typedef struct {
    char name[32];
    int max_hp;
    int hp;
    int armor_class;
    int damage_die;
    int heal_charges;
} Entity;

// Temporary minimal constructors so the program compiles
Entity create_temp_player();
Entity create_temp_enemy();

#endif
