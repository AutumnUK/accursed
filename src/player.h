#ifndef PLAYER_H
#define PLAYER_H

#include "units.h"
#include "enemy.h"

#define PLAYER_BULLETS 5

struct PlayerBullet {
    uint8_t x;
    uint8_t y;
    uint8_t id;
    uint8_t tile;

    BOOLEAN ready;
};

struct Player {
    uint8_t     x;
    uint8_t     y;
    uint8_t     id;
    uint8_t 	currentBullet;
    uint8_t 	reload;
    BOOLEAN     shooting;

    struct Hurtbox      hurtbox;
    struct Hitbox       hitbox;
    struct PlayerBullet playerBullets[PLAYER_BULLETS];
};

void playerInit(struct Player * p);
void playerInput(struct Player * p);
void collisionCheck(struct Player * p, struct SmallEnemy * e);
// void bulletUpdate(void);
#endif