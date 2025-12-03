#ifndef ITEM_H
#define ITEM_H

#define NAMELENGTH 100   // maximum allowed length of an item name

/*
 * ItemType
 * --------
 * Enumerates the possible categories of items in the game:
 *   TOOL   – weapons used for dealing damage
 *   ARMOR  – defensive items that reduce hit chance
 *   HEALING – consumables that restore health
 *
 * These types determine how item data is parsed and what struct is allocated.
 */
typedef enum {
  TOOL,
  ARMOR,
  HEALING
} ItemType;

/*
 * Item
 * ----
 * Base item structure shared by all item types.
 * Stores:
 *   - name: display name of the item
 *   - type: indicates which kind of specialized item this is
 *
 * Specialized items (ToolItem, ArmorItem, HealingItem) embed this struct.
 */
typedef struct {
  char name[NAMELENGTH + 1];
  ItemType type;
} Item;

/*
 * ArmorItem
 * ---------
 * Represents a piece of armor with:
 *   - underlying Item metadata
 *   - cost: price in the shop
 *   - defence: number used in hit-chance calculations
 */
typedef struct {
  Item item;
  int cost;
  int defence;
} ArmorItem;

/*
 * ToolItem
 * --------
 * Represents a weapon with:
 *   - underlying Item metadata
 *   - cost: price in the shop
 *   - damage: maximum damage rolled during attacks
 */
typedef struct {
  Item item;
  int cost;
  int damage;
} ToolItem;

/*
 * HealingItem
 * -----------
 * Represents a consumable healing item with:
 *   - underlying Item metadata
 *   - healing: amount of HP restored when used
 */
typedef struct {
  Item item;
  int healing;
} HealingItem;

/*
 * createItem
 * ----------
 * Dynamically allocates and returns an Item* based on data from items.txt.
 * The function determines the item type and allocates the correct specialized struct.
 *
 * Parameters:
 *   id – item ID used to locate the item in the data file
 *
 * Returns:
 *   A pointer to a dynamically allocated Item (ToolItem, ArmorItem, or HealingItem),
 *   or NULL if the item could not be loaded.
 */
Item *createItem(int id);

/*
 * printInventory
 * --------------
 * Prints the player’s inventory as a numbered list.
 * Empty slots are shown as blank entries.
 *
 * Parameters:
 *   inventory – array of Item* pointers
 *   invCount  – number of valid items in the inventory
 */
void printInventory(Item *inventory[], int invCount);

/*
 * printItem
 * ---------
 * Prints an item's name, replacing '$' with spaces to format items
 * loaded from the text file.
 *
 * Parameters:
 *   item – pointer to the Item to print
 */
void printItem(Item *item);

/*
 * clearInventory
 * --------------
 * Frees all dynamically allocated items stored in the player’s inventory.
 * Should be called when the player is finished using the inventory.
 *
 * Parameters:
 *   inventory      – array of Item* pointers
 *   inventoryCount – number of allocated items to free
 */
void clearInventory(Item *inventory[], int inventoryCount);

#endif
