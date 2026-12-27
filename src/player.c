#include <gb/gb.h>
#include "units.h"
#include "definitions.h"

uint8_t     currentBullet;
uint8_t     reload;
uint8_t     current_input;
struct      Player          player;
struct      PlayerBullet    bullets[NUM_BULLETS];

void playerInit(void) {
    reload          = 0;
    currentBullet   = 1;
    player.x        = 0;
    player.y        = 0;
    player.id       = 20;
    player.shooting = FALSE;  
    
    for (int i = 0; i < NUM_BULLETS; i++) {
        bullets[i].ready = TRUE;
        bullets[i].x     = 200;   
        bullets[i].y     = 0;
        bullets[i].id    = i + 1;  
        bullets[i].tile  = 2;
        set_sprite_tile(bullets[i].id, bullets[i].tile);
    }
}

void playerMovement(void) {
    current_input = joypad();
  
    if (current_input & JOY_UP   )       { player.y -= (SPEED / 100) ; }
    if (current_input & JOY_DOWN )       { player.y += (SPEED / 100) ; }

    if (current_input & JOY_LEFT )       { player.x -= (SPEED / 100) ;  }
    if (current_input & JOY_LEFT )       { set_sprite_tile(player.id,0);} else { set_sprite_tile(player.id,1) ; }

    if (current_input & JOY_RIGHT)       { player.x += (SPEED / 100) ;  }

    if (current_input & JOY_DOWNLEFT)    { player.y += (N_SPEED / 100); player.x -= (N_SPEED / 100) ; } 
    if (current_input & JOY_DOWNRIGHT)   { player.y += (N_SPEED / 100); player.x += (N_SPEED / 100) ; } 
    if (current_input & JOY_UPLEFT)      { player.y -= (N_SPEED / 100); player.x -= (N_SPEED / 100) ; } 
    if (current_input & JOY_UPRIGHT)     { player.y -= (N_SPEED / 100); player.x += (N_SPEED / 100) ; } 

    if (current_input & J_A)             { player.shooting = TRUE; } else { player.shooting = FALSE; } 

    if ( player.y < MIN_Y ) { player.y = MIN_Y; } 
    if ( player.y > MAX_Y ) { player.y = MAX_Y; } 
    if ( player.x < MIN_X ) { player.x = MIN_X; }
    if ( player.x > MAX_X ) { player.x = MAX_X; }

    move_sprite( player.id , player.x , player.y );
}

void bulletUpdate(void) {
    if (reload > 0) { reload --; }
    if (player.shooting && reload == 0) {
        for (int i = 0; i < NUM_BULLETS; i++) {
            if (currentBullet == i + 1) {
                bullets[i].x     = player.x;
                bullets[i].y     = player.y;
                bullets[i].ready = FALSE;
                reload += RELOAD;
                currentBullet = (currentBullet % NUM_BULLETS) + 1;
                break;
            }
        }
    }
    for (int i = 0; i < NUM_BULLETS; i++) {
        if (bullets[i].x >= MAX_X) { 
            bullets[i].x = 200; bullets[i].ready = TRUE; 
        }

        bullets[i].x += 5;
        move_sprite(bullets[i].id, bullets[i].x, bullets[i].y);
    }
}

void playerUpdate(void) { 
    playerMovement(); 
    bulletUpdate(); 
}
