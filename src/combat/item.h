#define NAMELENGTH 100

typedef enum {
  EQUIPMENT,
  HEALING
} ItemType;

typedef struct {
  char name[NAMELENGTH + 1];
  ItemType type;
} Item;

/* Equipment */
typedef struct {
  Item item;
  int defence;
} Item_armor;

typedef struct {
  Item item;
  int damage;
} Item_tool;

/* General items */
typedef struct {
  Item item;
  int healing;
} Item_healing;