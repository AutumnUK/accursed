#ifndef UNITS_H
#define UNITS_H

#include <gb/gb.h>

struct Hitbox {
    uint8_t x_min;
    uint8_t x_max;
    uint8_t y_min;
    uint8_t y_max;
};

struct Hurtbox {
    uint8_t x_min;
    uint8_t x_max;
    uint8_t y_min;
    uint8_t y_max;
};

#endif