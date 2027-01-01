#ifndef UNITS_H
#define UNITS_H

#include <gb/gb.h>
#include "definitions.h"


typedef struct { 
    uint8_t x_min, x_max;
    uint8_t y_min, y_max;
} BoundingBox;

typedef struct {
    BoundingBox hurtbox;
    BoundingBox hitbox;
    uint8_t     x, y, id;
} Entity;

typedef struct {
    Entity      entity;
    uint8_t     tile;
    BOOLEAN     ready;
} PlayerBullet;

typedef struct {
    Entity      entity;
    uint8_t 	currentBullet;
    uint8_t 	reload;
    BOOLEAN     shooting;
    PlayerBullet playerBullets[PLAYER_BULLETS];
} Player;

typedef struct {
    Entity      entity;
    uint8_t     hp;
    uint8_t     tile;
    BOOLEAN     active;    
} SmallEnemy;

#endif