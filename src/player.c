#include <gb/gb.h>
#include "units.h"
#include "definitions.h"

uint8_t     currentBullet;
uint8_t     reload;
uint8_t     current_input;
struct      PlayerBullet    bullets[NUM_BULLETS];

void playerInit(struct Player * p) {
    reload          = 0;
    currentBullet   = 1;
    p -> x          = 30;
    p -> y          = 30;
    p -> id         = 20;
    p -> shooting   = FALSE;  
    
    // Hitbox relative position. 0x0 is top left.
    p -> hitbox.y_min = 2;
    p -> hitbox.y_max = 5;
    p -> hitbox.x_min = 2;
    p -> hitbox.x_max = 5;

    // for (int i = 0; i < NUM_BULLETS; i++) {
    //     bullets[i].ready = TRUE;
    //     bullets[i].x     = 200;   
    //     bullets[i].y     = 0;
    //     bullets[i].id    = i + 1;  
    //     bullets[i].tile  = 2;
    //     set_sprite_tile(bullets[i].id, bullets[i].tile);
    // }
    move_sprite( p -> id , p -> x , p -> y );
}

void playerMovement(struct Player * p) {
    current_input = joypad();
  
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
}

// void bulletUpdate(void) {
//     if (reload > 0) { reload --; }
//     if (player.shooting && reload == 0) {
//         for (int i = 0; i < NUM_BULLETS; i++) {
//             if (currentBullet == i + 1) {
//                 bullets[i].x     = player.x;
//                 bullets[i].y     = player.y;
//                 bullets[i].ready = FALSE;
//                 reload += RELOAD;
//                 currentBullet = (currentBullet % NUM_BULLETS) + 1;
//                 break;
//             }
//         }
//     }
//     for (int i = 0; i < NUM_BULLETS; i++) {
//         if (bullets[i].x >= MAX_X) { 
//             bullets[i].x = 200; bullets[i].ready = TRUE; 
//         }

//         bullets[i].x += 5;
//         move_sprite(bullets[i].id, bullets[i].x, bullets[i].y);
//     }
// }
