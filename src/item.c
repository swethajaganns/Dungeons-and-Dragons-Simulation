#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "entities.h"

/*
 * getItemType
 * Converts integer codes to enum values.
 */
ItemType getItemType(int type_int) {
    switch (type_int) {
        case 0: return TOOL;
        case 1: return ARMOR;
        case 2: return HEALING;
    }
    return TOOL;
}

/*
 * createItem
 * Reads from data/items.txt and allocates the correct item struct.
 */
Item *createItem(int id) {
    FILE *items = fopen("./data/items.txt", "r");
    if (!items) return NULL;

    int currentId;
    while (fscanf(items, "%d", &currentId) != EOF) {
        if (currentId == id) {
            char name[NAMELENGTH];
            int type_int;

            fscanf(items, "%s", name);
            fscanf(items, "%d", &type_int);

            Item item;
            strcpy(item.name, name);
            item.type = getItemType(type_int);

            switch (item.type) {

                case TOOL: {
                    int cost, damage;
                    fscanf(items, "%d %d", &cost, &damage);

                    ToolItem *toolItem = malloc(sizeof(ToolItem));
                    toolItem->item = item;
                    toolItem->cost = cost;
                    toolItem->damage = damage;
                    fclose(items);
                    return (Item*)toolItem;
                }

                case ARMOR: {
                    int cost, defence;
                    fscanf(items, "%d %d", &cost, &defence);

                    ArmorItem *armorItem = malloc(sizeof(ArmorItem));
                    armorItem->item = item;
                    armorItem->cost = cost;
                    armorItem->defence = defence;
                    fclose(items);
                    return (Item*)armorItem;
                }

                case HEALING: {
                    int healing;
                    fscanf(items, "%d", &healing);

                    HealingItem *healingItem = malloc(sizeof(HealingItem));
                    healingItem->item = item;
                    healingItem->healing = healing;
                    fclose(items);
                    return (Item*)healingItem;
                }
            }
        }

        // skip unmatched line
        int c = fgetc(items);
        while (c != '\n' && c != EOF) c = fgetc(items);
    }

    fclose(items);
    return NULL;
}

/*
 * printInventory
 */
void printInventory(Item *inventory[], int inventoryCount) {
    puts("-----Inventory-----");
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        printf("%d. ", i + 1);
        if (i < inventoryCount)
            printItem(inventory[i]);
        puts("");
    }
}

/*
 * printItem
 */
void printItem(Item *item) {
    for (int i = 0; i < strlen(item->name); i++) {
        putchar(item->name[i] == '$' ? ' ' : item->name[i]);
    }
}

/*
 * clearInventory
 */
void clearInventory(Item *inventory[], int inventoryCount) {
    for (int i = 0; i < inventoryCount; i++) {
        free(inventory[i]);
    }
}
