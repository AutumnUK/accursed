#ifndef ENTITY_H
#define ENTITY_H

#include "typedefs.h"
#include "definitions.h"


void moveHitbox(Entity * e, uint8_t x_min, uint8_t x_max, uint8_t y_min, uint8_t y_max);
void moveHurtbox(Entity * e, uint8_t x_min, uint8_t x_max, uint8_t y_min, uint8_t y_max);
void moveEntity(Entity * e, uint8_t x, uint8_t y);
uint8_t collisionCheck(BoundingBox * hitbox, BoundingBox * hurtbox);
#endif