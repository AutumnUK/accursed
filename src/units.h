#ifndef UNITS_H
#define UNITS_H

#include <gb/gb.h>

struct Hitbox {
    // Hitbox dimensions are for the size. Not the location.
    uint8_t x_min;
    uint8_t x_max;
    uint8_t y_min;
    uint8_t y_max;
};

struct Enemy {
    uint8_t x;
    uint8_t startx;
    uint8_t y;
    uint8_t starty;
    uint8_t id;
    uint8_t hp;

    BOOLEAN active;

    struct Hitbox hitbox;
};

struct Player {
    uint8_t x,
            y,
            id;
    BOOLEAN shooting;

    struct Hitbox hitbox;

};

struct PlayerBullet {
    uint8_t x,
            y,
            id,
            tile;

    BOOLEAN ready;

    struct Hitbox hitbox;
};
#endif

