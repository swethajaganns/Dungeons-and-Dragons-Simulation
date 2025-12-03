#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "save.h"
#include "item.h"
#include "entities.h"

static void make_saves_dir() {
    // Try to create the saves directory. Ignore error if it already exists.
    mkdir("saves", 0777);
}

static void build_save_path(char *buffer, size_t size, const char *basename) {
    snprintf(buffer, size, "saves/%s.txt", basename);
}

// ----------------------------------------
// SAVE GAME - human-readable format
// ----------------------------------------
int save_game(Player *player, const char *basename) {
    make_saves_dir();

    char path[256];
    build_save_path(path, sizeof(path), basename);

    FILE *f = fopen(path, "w");
    if (f == NULL) {
        fprintf(stderr, "Error: Could not open save file '%s' for writing.\n", path);
        return -1;
    }

    int hp = player->c_entity.entity.health;
    if (hp < 0) {
        hp = 0;
    }

    fprintf(f, "NAME %s\n", player->c_entity.entity.name);
    fprintf(f, "MAXHP %d\n", player->c_entity.entity.maxHealth);
    fprintf(f, "HP %d\n", hp);

    const char *weaponStr = (player->c_entity.weapon != NULL) ? "TOOL" : "NONE";
    const char *armorStr  = (player->c_entity.armor  != NULL) ? "ARMOR" : "NONE";

    fprintf(f, "WEAPON %s\n", weaponStr);
    fprintf(f, "ARMOR %s\n", armorStr);

    fprintf(f, "INVENTORYCOUNT %d\n", player->inventoryCount);
    fprintf(f, "INVENTORY");

    for (int i = 0; i < player->inventoryCount; i++) {
        // In this game, inventory items are all healing items.
        (void)player; // suppress unused warnings in some compilers
        fprintf(f, " HEALING");
    }
    fprintf(f, "\n");

    fclose(f);
    return 0;
}

// ----------------------------------------
// LOAD GAME - reads human-readable format
// ----------------------------------------
int load_game(Player *player, const char *basename) {
    char path[256];
    build_save_path(path, sizeof(path), basename);

    FILE *f = fopen(path, "r");
    if (f == NULL) {
        fprintf(stderr, "Error: Could not open save file '%s'.\n", path);
        return -1;
    }

    char label[32];
    char name[100];
    int maxHP = 0;
    int HP = 0;
    char weaponTypeStr[32];
    char armorTypeStr[32];
    int invCount = 0;

    // NAME <name>
    if (fscanf(f, "%31s %99s", label, name) != 2 || strcmp(label, "NAME") != 0) {
        fprintf(stderr, "Error: Invalid save file format (NAME).\n");
        fclose(f);
        return -1;
    }

    // MAXHP <int>
    if (fscanf(f, "%31s %d", label, &maxHP) != 2 || strcmp(label, "MAXHP") != 0) {
        fprintf(stderr, "Error: Invalid save file format (MAXHP).\n");
        fclose(f);
        return -1;
    }

    // HP <int>
    if (fscanf(f, "%31s %d", label, &HP) != 2 || strcmp(label, "HP") != 0) {
        fprintf(stderr, "Error: Invalid save file format (HP).\n");
        fclose(f);
        return -1;
    }

    // WEAPON <string>
    if (fscanf(f, "%31s %31s", label, weaponTypeStr) != 2 || strcmp(label, "WEAPON") != 0) {
        fprintf(stderr, "Error: Invalid save file format (WEAPON).\n");
        fclose(f);
        return -1;
    }

    // ARMOR <string>
    if (fscanf(f, "%31s %31s", label, armorTypeStr) != 2 || strcmp(label, "ARMOR") != 0) {
        fprintf(stderr, "Error: Invalid save file format (ARMOR).\n");
        fclose(f);
        return -1;
    }

    // INVENTORYCOUNT <int>
    if (fscanf(f, "%31s %d", label, &invCount) != 2 || strcmp(label, "INVENTORYCOUNT") != 0) {
        fprintf(stderr, "Error: Invalid save file format (INVENTORYCOUNT).\n");
        fclose(f);
        return -1;
    }

    // INVENTORY <tokens...>
    if (fscanf(f, "%31s", label) != 1 || strcmp(label, "INVENTORY") != 0) {
        fprintf(stderr, "Error: Invalid save file format (INVENTORY).\n");
        fclose(f);
        return -1;
    }

    // Initialize player WITHOUT calling createPlayer (no shop on load)
    Player loaded;
    loaded.c_entity.entity.type = PLAYER;
    strncpy(loaded.c_entity.entity.name, name, NAMELENGTH);
    loaded.c_entity.entity.name[NAMELENGTH] = '\0';
    loaded.c_entity.entity.maxHealth = maxHP;
    loaded.c_entity.entity.health = HP;
    if (loaded.c_entity.entity.health > loaded.c_entity.entity.maxHealth) {
        loaded.c_entity.entity.health = loaded.c_entity.entity.maxHealth;
    }
    if (loaded.c_entity.entity.health < 0) {
        loaded.c_entity.entity.health = 0;
    }

    loaded.c_entity.weapon = NULL;
    loaded.c_entity.armor = NULL;
    loaded.inventoryCount = 0;
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        loaded.inventory[i] = NULL;
    }

    // Restore weapon (random of correct type)
    if (strcmp(weaponTypeStr, "TOOL") == 0) {
        // IDs 200–202 are tools in items.txt
        loaded.c_entity.weapon = (ToolItem*)createItem(200 + (rand() % 3));
    }

    // Restore armor (random of correct type)
    if (strcmp(armorTypeStr, "ARMOR") == 0) {
        // IDs 300–302 are armor
        loaded.c_entity.armor = (ArmorItem*)createItem(300 + (rand() % 3));
    }

    // Restore inventory items (all HEALING in this game)
    for (int i = 0; i < invCount && i < INVENTORY_SIZE; i++) {
        char typeStr[32];
        if (fscanf(f, "%31s", typeStr) != 1) {
            fprintf(stderr, "Error: Invalid save file format (INVENTORY item).\n");
            fclose(f);
            return -1;
        }

        // All items are HEALING → pick random 100–106
        if (strcmp(typeStr, "HEALING") == 0) {
            Item *it = NULL;
            while (it == NULL) {
                int id = 100 + (rand() % 7); // 100–106
                it = createItem(id);
            }
            loaded.inventory[loaded.inventoryCount] = it;
            loaded.inventoryCount++;
        }
    }

    fclose(f);

    // Copy back into caller's Player
    *player = loaded;

    printf("Loaded game successfully from %s\n", path);
    return 0;
}
