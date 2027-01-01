#include <gb/gb.h>

#include "score.h"
#include "typedefs.h"
#include "definitions.h"

void moveHitbox(Entity * e, uint8_t x_min, uint8_t x_max, uint8_t y_min, uint8_t y_max) {
    e -> hitbox.x_min = e -> x + x_min;
    e -> hitbox.x_max = e -> x + x_max;
    e -> hitbox.y_min = e -> y + y_min;
    e -> hitbox.y_max = e -> y + y_max;
}

void moveHurtbox(Entity * e, uint8_t x_min, uint8_t x_max, uint8_t y_min, uint8_t y_max) {
    e -> hurtbox.x_min = e -> x + x_min;
    e -> hurtbox.x_max = e -> x + x_max;
    e -> hurtbox.y_min = e -> y + y_min;
    e -> hurtbox.y_max = e -> y + y_max;
}

void moveEntity(Entity * e, uint8_t x, uint8_t y) {
    e -> x = x;
    e -> y = y;
}

uint8_t collisionCheck(BoundingBox * hitbox, BoundingBox * hurtbox) {
    return (hitbox -> x_max >= hurtbox -> x_min &&
            hitbox -> x_min <= hurtbox -> x_max &&
            hitbox -> y_max >= hurtbox -> y_min &&
            hitbox -> y_min <= hurtbox -> y_max);
}