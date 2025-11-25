#ifndef ENTITY_H
#define ENTITY_H

/*
Entity struct stores all combat-related stats for both 
player and enemy. Shared across shop and combat modules.
*/
typedef struct {
    int maxHP;
    int currentHP;
    int armorClass;
    int damageMin;
    int damageMax;
    int healsLeft;
    int healMin;
    int healMax;
} Entity;

#endif
