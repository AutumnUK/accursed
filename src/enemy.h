#ifndef ENEMY_H
#define ENEMY_H
#include "typedefs.h"
void moveEnemy(SmallEnemy * m);
void activateEnemy(SmallEnemy * m);
void deactivateEnemy(SmallEnemy * m);
void smallEnemyInit(SmallEnemy * m, uint8_t id, uint8_t x, uint8_t y, uint8_t sprite, uint8_t hp);
void enemyUpdate(SmallEnemy * m);
void smallEnemyUpdate(SmallEnemy * m);
#endif