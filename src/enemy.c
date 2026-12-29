// ###########################
// # MAX ENEMY SIZES ALLOWED #
// ###########################
// #  Small Enemies : 8x8    #
// # Medium Enemies : 16x16  #
// #  Large Enemies : 32x32  #
// #   Boss Enemies : 64x64  #
// ###########################

#include <gb/gb.h>
#include "typedefs.h"
#include "definitions.h"
#include "entity.h"

void activateEnemy(SmallEnemy * m)	{ m -> active = 1; }
void deactivateEnemy(SmallEnemy * m)	{ m -> active = 0; }
void smallEnemyInit(SmallEnemy * m, uint8_t id, uint8_t x, uint8_t y, uint8_t sprite, uint8_t hp) {
    m -> active 		=	1;
    m -> hp             =   hp;
    m -> entity.id      =   id;
    m -> entity.x = x;
    m -> entity.y = y;

    set_sprite_tile(m -> entity.id , sprite);
    

}

void smallEnemyUpdate(SmallEnemy * m) {
    moveHurtbox(&m -> entity,0,8,0,8);
    move_sprite(m -> entity.id, m -> entity.x, m -> entity.y);
}

