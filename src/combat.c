#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "entities.h"

void playerTurn(Player *player, CombatEntity *enemy);

void enemyTurn(Player *player, CombatEntity *enemy);

void combat(Player player, CombatEntity enemy) {
  printf("A %s appeared!\n", enemy.entity.name);
  bool turn = rand() % 2; // 0 = player, 1 = enemy

  while (player.c_entity.entity.health > 0 && enemy.entity.health > 0) {
    switch (turn) {
      case 0:
        playerTurn(&player, &enemy);
        turn = !turn;
        break;
      case 1:
        enemyTurn(&player, &enemy);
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

void playerTurn(Player *player, CombatEntity *enemy) {
  printf("\n%s's turn:\n", player->c_entity.entity.name);
  puts("1. Attack");
  puts("2. Use item");
  puts("3. View inventory");

  int action = 0;
  while (true) {
    printf("Action: ");
    int result = scanf("%d", &action);
    if (result != 1 || action < 1 || action > 3) {
      puts("Invalid action.");
      if (result == -1) {
        fprintf(stderr, "Encountered unexpected EOF, exiting...\n");
        exit(1);
      }
      // Clear buffer
      int clear;
      while ((clear = getchar()) != '\n' && clear != EOF);
    } else {
      break;
    }
  }

  switch (action) {
    case 1:
      attack(player->c_entity, enemy);
      return;
    case 2:
      if (player->inventoryCount <= 0) {
        printf("%s reached for an item but realized they have none!\n",
            player->c_entity.entity.name);
      }

      for (int i = 0; i < player->inventoryCount; i++) {
        int item = 0;
        while (true) {
          printInventory(player->inventory, player->inventoryCount);
          printf("Item: ");
          int result = scanf("%d", &item);
          if (result != 1 || item < 1 || item > player->inventoryCount) {
            puts("Invalid item.");
            if (result == -1) {
              fprintf(stderr, "Encountered unexpected EOF, exiting...\n");
              exit(1);
            }

            int clear;
            while ((clear = getchar()) != '\n' && clear != EOF);
          } else {
            break;
          }
        }

        useItem(player, item);
      }

      return;
    case 3:
      printInventory(player->inventory, player->inventoryCount);
      playerTurn(player, enemy);
      return;
  }
}

void enemyTurn(Player *player, CombatEntity *enemy) {
  puts("");
  attack(*enemy, &player->c_entity);
  return;
}