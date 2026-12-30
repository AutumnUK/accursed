#include <gb/gb.h>
#include "typedefs.h"
#include "definitions.h"
#include "entity.h"

void playerInit(Player * p) {
    p -> shooting       = FALSE;  
    p -> reload         = 0;
    p -> currentBullet  = 1;
    for (int i = 0; i < PLAYER_BULLETS; i++) {
        p -> playerBullets[i].ready = TRUE;
        p -> playerBullets[i].entity.x     = 250;   
        p -> playerBullets[i].entity.y     = 0;
        p -> playerBullets[i].entity.id    = i + 1;  
        p -> playerBullets[i].tile  = 2;
        set_sprite_tile(p -> playerBullets[i].entity.id, p -> playerBullets[i].tile);
    }
}

void playerClamping(Player *p ){
    if ( p -> entity.y < MIN_Y ) { p -> entity.y = MIN_Y; } 
    if ( p -> entity.y > MAX_Y ) { p -> entity.y = MAX_Y; } 
    if ( p -> entity.x < MIN_X ) { p -> entity.x = MIN_X; }
    if ( p -> entity.x > MAX_X ) { p -> entity.x = MAX_X; } 
}

void playerInput(Player * p) {
    uint8_t current_input = joypad();
    int8_t  dir[] = { 0,0 };
    if (current_input & JOY_LEFT )  { set_sprite_tile(p -> entity.id,0);} else { set_sprite_tile(p -> entity.id,1) ; }
    if (current_input & JOY_LEFT)   { dir[0] = -1; } else if (current_input & JOY_RIGHT ) { dir[0] =  1; }
    if (current_input & JOY_UP)     { dir[1] = -1; }   else if (current_input & JOY_DOWN  ) { dir[1] =  1; }
    p -> entity.x += (dir[0] * SPEED) / 100;
    p -> entity.y += (dir[1] * SPEED) / 100;      
}

void playerShooting(Player * p) {
    uint8_t current_input = joypad();
    if (current_input & J_A) { p -> shooting = TRUE; } else { p -> shooting = FALSE; } 

    for (int i = 0; i < PLAYER_BULLETS; i++) {
        p -> playerBullets[i].entity.hitbox.x_min = p -> playerBullets[i].entity.x + 2;
        p -> playerBullets[i].entity.hitbox.x_max = p -> playerBullets[i].entity.x + 6;
        p -> playerBullets[i].entity.hitbox.y_min = p -> playerBullets[i].entity.y + 2;
        p -> playerBullets[i].entity.hitbox.y_max = p -> playerBullets[i].entity.x + 6;
    }

    if (p -> reload > 0) { p -> reload --; }
    if (p -> shooting &&  p -> reload == 0) {
        for (int i = 0; i < PLAYER_BULLETS; i++) {
            if (p -> currentBullet == i + 1) {
                p -> playerBullets[i].entity.x     = p -> entity.x;
                p -> playerBullets[i].entity.y     = p -> entity.y;
                p -> playerBullets[i].ready         = FALSE;
                p -> reload += RELOAD;
                p -> currentBullet = (p -> currentBullet % PLAYER_BULLETS) + 1;
                break;
            }
        }
    }
    for (int i = 0; i < PLAYER_BULLETS; i++) {
        if (p -> playerBullets[i].entity.x >= MAX_X) { 
            p -> playerBullets[i].entity.x = 200; 
            p -> playerBullets[i].ready = TRUE; 
        }
        p -> playerBullets[i].entity.x += 5;
        move_sprite(p -> playerBullets[i].entity.id, p -> playerBullets[i].entity.x, p -> playerBullets[i].entity.y);
    }
}

void playerUpdate(Player *p) {
    playerInput(p);
    playerClamping(p);
    move_sprite( p -> entity.id , p -> entity.x , p -> entity.y );
    moveHitbox(&p -> entity, 2,5,2,5);
    playerShooting(p);
}