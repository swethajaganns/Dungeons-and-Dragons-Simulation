#include <stdlib.h>
#include <stdio.h>
#include "entities.h"

void attack(Entity attacker, Entity *recipient) {
  recipient->health -= attacker.weapon.damage;
  return;
}