#ifndef ENEMY_H
#define ENEMY_H
#include "units.h"
struct SmallEnemy {
    uint8_t x;
    uint8_t startx;
    uint8_t y;
    uint8_t starty;
    uint8_t id;
    uint8_t hp;

    BOOLEAN active;

    struct Hitbox hitbox;
};


void moveEnemy(struct Enemy * m);
void activateEnemy(struct Enemy * m);
void deactivateEnemy(struct Enemy * m);
void goToNode(struct Enemy * m, struct Node * n);
void enemyInit(struct Enemy * m, uint8_t id, uint8_t x, uint8_t y, uint8_t sprite, uint8_t hp);
void enemyUpdate(struct Enemy * m);
void homingPattern(struct Enemy * m);
void squarePattern(struct Enemy * m, uint8_t distance);
void squarePatternR(struct Enemy * m, uint8_t distance);
#endif