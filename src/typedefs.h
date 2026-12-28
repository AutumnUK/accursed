#ifndef UNITS_H
#define UNITS_H

#include <gb/gb.h>
#include "definitions.h"

// Generic types.
typedef struct {
    uint8_t     x_min;
    uint8_t     x_max;
    uint8_t     y_min;
    uint8_t     y_max;
} BoundingBox;

typedef Entity {
    uint8_t x;
    uint8_t y;
    uint8_t     id;
    BoundingBox hurtbox;
    BoundingBox hitbox;
}

// Gameplay types.
typedef struct {
    uint8_t     x;
    uint8_t     y;
    uint8_t     id;
    BoundingBox hurtbox;
    BoundingBox hitbox;

    uint8_t     tile;
    BOOLEAN     ready;
} PlayerBullet;


typedef struct {
    // uint8_t     x;
    // uint8_t     y;
    // uint8_t     id;
    // BoundingBox hurtbox;
    // BoundingBox hitbox;
    Entity      entity;
    uint8_t 	currentBullet;
    uint8_t 	reload;
    BOOLEAN     shooting;
    PlayerBullet playerBullets[PLAYER_BULLETS];
} Player;


typedef struct {
    uint8_t     x;
    uint8_t     y;
    uint8_t     id;
    uint8_t     hp;
    uint8_t     tile;

    BOOLEAN     active;
    
    BoundingBox hurtbox;
    BoundingBox hitbox;
    
} SmallEnemy;

#endif