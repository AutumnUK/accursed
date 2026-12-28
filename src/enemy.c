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


void moveEnemy(SmallEnemy * m) { 
    move_sprite( m-> id , m -> x , m -> y); 
}
void activateEnemy(SmallEnemy * m)	{ m -> active = 1; }
void deactivateEnemy(SmallEnemy * m)	{ m -> active = 0; }
void smallEnemyInit(SmallEnemy * m, uint8_t id, uint8_t x, uint8_t y, uint8_t sprite, uint8_t hp) {
    m -> active 		=	1;
    m -> x      		=	x;
    m -> y      		=	y;
    m -> id     		=	id;
    m -> hp             =   hp;

    m -> hurtbox.x_min = m -> x;
    m -> hurtbox.x_max = m -> x + 8;
    m -> hurtbox.y_min = m -> y;
    m -> hurtbox.y_max = m -> y + 8;

    set_sprite_tile(m -> id , sprite);
    move_sprite(m -> id, m -> x, m -> y);


}

void smallEnemyUpdate(SmallEnemy * m) {
    m -> hurtbox.x_min = m -> x;
    m -> hurtbox.x_max = m -> x + 8;
    m -> hurtbox.y_min = m -> y;
    m -> hurtbox.y_max = m -> y + 8;
    move_sprite(m -> id, m -> x, m -> y);
}
