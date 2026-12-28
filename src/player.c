#include <gb/gb.h>
#include <gb/drawing.h>
#include "player.h"
#include "score.h"
#include "units.h"
#include "enemy.h"
#include "definitions.h"

uint8_t     current_input;

void playerInit(struct Player * p) {
    p -> x              = 30;
    p -> y              = 30;
    p -> id             = 20;
    p -> shooting       = FALSE;  
    p -> reload         = 0;
    p -> currentBullet  = 1;

    // Hitbox relative position. 0x0 is top left.
    p -> hitbox.y_min = p -> y + 2;
    p -> hitbox.y_max = p -> y + 5;
    p -> hitbox.x_min = p -> x + 2;
    p -> hitbox.x_max = p -> x + 5;

    for (int i = 0; i < PLAYER_BULLETS; i++) {
        p -> playerBullets[i].ready = TRUE;
        p -> playerBullets[i].x     = 250;   
        p -> playerBullets[i].y     = 0;
        p -> playerBullets[i].id    = i + 1;  
        p -> playerBullets[i].tile  = 2;
        set_sprite_tile(p -> playerBullets[i].id, p -> playerBullets[i].tile);
    }
    move_sprite( p -> id , p -> x , p -> y );
}

void playerInput(struct Player * p) {
    current_input = joypad();

    // Movement
  
    if (current_input & JOY_UP   )       { p -> y -= (SPEED / 100) ; }
    if (current_input & JOY_DOWN )       { p -> y += (SPEED / 100) ; }

    if (current_input & JOY_LEFT )       { p -> x -= (SPEED / 100) ;  }
    if (current_input & JOY_LEFT )       { set_sprite_tile(p -> id,0);} else { set_sprite_tile(p -> id,1) ; }

    if (current_input & JOY_RIGHT)       { p -> x += (SPEED / 100) ;  }

    if (current_input & JOY_DOWNLEFT)    { p -> y += (N_SPEED / 100); p -> x -= (N_SPEED / 100) ; } 
    if (current_input & JOY_DOWNRIGHT)   { p -> y += (N_SPEED / 100); p -> x += (N_SPEED / 100) ; } 
    if (current_input & JOY_UPLEFT)      { p -> y -= (N_SPEED / 100); p -> x -= (N_SPEED / 100) ; } 
    if (current_input & JOY_UPRIGHT)     { p -> y -= (N_SPEED / 100); p -> x += (N_SPEED / 100) ; } 

    if (current_input & J_A)             { p -> shooting = TRUE; } else { p -> shooting = FALSE; } 

    if ( p -> y < MIN_Y ) { p -> y = MIN_Y; } 
    if ( p -> y > MAX_Y ) { p -> y = MAX_Y; } 
    if ( p -> x < MIN_X ) { p -> x = MIN_X; }
    if ( p -> x > MAX_X ) { p -> x = MAX_X; }

    move_sprite( p -> id , p -> x , p -> y );

    p -> hitbox.y_min = p -> y + 2;
    p -> hitbox.y_max = p -> y + 5;
    p -> hitbox.x_min = p -> x + 2;
    p -> hitbox.x_max = p -> x + 5;

    // Shooting
    if (p -> reload > 0) { p -> reload --; }
    if (p -> shooting &&  p -> reload == 0) {
        for (int i = 0; i < PLAYER_BULLETS; i++) {
            if (p -> currentBullet == i + 1) {
                p -> playerBullets[i].x     = p -> x;
                p -> playerBullets[i].y     = p -> y;
                p -> playerBullets[i].ready = FALSE;
                p -> reload += RELOAD;
                p -> currentBullet = (p -> currentBullet % PLAYER_BULLETS) + 1;
                break;
            }
        }
    }
    for (int i = 0; i < PLAYER_BULLETS; i++) {
        if (p -> playerBullets[i].x >= MAX_X) { 
            p -> playerBullets[i].x = 200; 
            p -> playerBullets[i].ready = TRUE; 
        }

        p -> playerBullets[i].x += 5;
        move_sprite(p -> playerBullets[i].id, p -> playerBullets[i].x, p -> playerBullets[i].y);
    }
}

void collisionCheck(struct Player * p, struct SmallEnemy * e) {
    #define Ax_min p -> hitbox.x_min
    #define Ax_max p -> hitbox.x_max
    #define Ay_min p -> hitbox.y_min
    #define Ay_max p -> hitbox.y_max

    #define Bx_min e -> hurtbox.x_min
    #define Bx_max e -> hurtbox.x_max
    #define By_min e -> hurtbox.y_min
    #define By_max e -> hurtbox.y_max

    if (e -> x > 20) { e -> x --; }

    if (Ax_max >= Bx_min && 
        Ax_min <= Bx_max && 
        Ay_max >= By_min && 
        Ay_min <= By_max) {
            e -> x = 100;
    }
}