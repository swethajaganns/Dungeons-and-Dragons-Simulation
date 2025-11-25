#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "entities.h"

void combat(Player player, CombatEntity enemy) {
  printf("A %s appeared!\n", enemy.entity.name);
  bool turn = rand() % 2; // 0 = player, 1 = enemy

  while (player.c_entity.entity.health > 0 && enemy.entity.health > 0) {
    switch (turn) {
      case 0:
        attack(player.c_entity, &enemy);
        turn = !turn;
        break;
      case 1:
        attack(enemy, &player.c_entity);
        turn = !turn;
        break;
    }
  }

  if (enemy.entity.health > 0) {
    printf("%s has defeated you!\n", enemy.entity.name);
  } else {
    printf("You defeated the %s!\n", enemy.entity.name);
  }

  return;
}

void playerTurn() {

}

void enemyTurn() {

}