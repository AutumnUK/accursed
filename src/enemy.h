#ifndef ENEMY_H
#define ENEMY_H
#include "units.h"
struct SmallEnemy {
    uint8_t x;
    uint8_t y;
    uint8_t id;
    uint8_t hp;

    BOOLEAN active;
    
    struct Hurtbox  hurtbox;
    struct Hitbox   hitbox;
};


void moveEnemy(struct SmallEnemy * m);
void activateEnemy(struct SmallEnemy * m);
void deactivateEnemy(struct SmallEnemy * m);
void smallEnemyInit(struct SmallEnemy * m, uint8_t id, uint8_t x, uint8_t y, uint8_t sprite, uint8_t hp);
void enemyUpdate(struct SmallEnemy * m);
void smallEnemyUpdate(struct SmallEnemy * m);
#endif