#include <gb/gb.h>
#include "typedefs.h"
#include "definitions.h"
#include "entity.h"

void playerBulletInit(PlayerBullet * b,uint8_t id) {
    b -> entity.x       = 250;
    b -> entity.y       = 0;
    b -> entity.id      = id;
    b -> tile           = 2;
    b -> ready          = TRUE;
    set_sprite_tile(b -> entity.id, b -> tile);
}

void playerInit(Player * p) {
    p -> shooting       = FALSE;  
    p -> reload         = 0;
    p -> currentBullet  = 0;
    for (uint8_t i = 0; i < PLAYER_BULLETS; i++) { 
        playerBulletInit(&p -> playerBullets[i],i+1);
    }
}

void playerClamping(Player *p ){
    if ( p -> entity.y < MIN_Y ) { p -> entity.y = MIN_Y; } 
    if ( p -> entity.y > MAX_Y ) { p -> entity.y = MAX_Y; } 
    if ( p -> entity.x < MIN_X ) { p -> entity.x = MIN_X; }
    if ( p -> entity.x > MAX_X ) { p -> entity.x = MAX_X; } 
}

void playerInput(Player * p, uint8_t current_input) {
    int8_t  dir[] = { 0,0 };
    if (current_input & JOY_LEFT )  { set_sprite_tile(p -> entity.id,0);} else { set_sprite_tile(p -> entity.id,1) ; }
    if (current_input & JOY_LEFT)   { dir[0] = -1; } else if (current_input & JOY_RIGHT ) { dir[0] =  1; }
    if (current_input & JOY_UP)     { dir[1] = -1; } else if (current_input & JOY_DOWN  ) { dir[1] =  1; }
    p -> entity.x += (dir[0] * SPEED) / 100;
    p -> entity.y += (dir[1] * SPEED) / 100;      
}

void playerShooting(Player * p, uint8_t current_input) {
    
    if (current_input & J_A)    { p -> shooting = TRUE; } else { p -> shooting = FALSE; } 
    if (p -> reload > 0)        { p -> reload --; }

    if (p -> shooting && p -> reload == 0) {
            if ( p -> playerBullets[ p -> currentBullet].ready) {
                p -> playerBullets[p -> currentBullet].entity.x = p -> entity.x;
                p -> playerBullets[p -> currentBullet].entity.y = p -> entity.y;
                p -> reload += RELOAD;
                p -> playerBullets[ p -> currentBullet].ready = FALSE;
                p -> currentBullet ++;
                if (p -> currentBullet == PLAYER_BULLETS ) { p -> currentBullet = 0; }
            }
    }

    // TODO : Bullets are entities, players are entities. We should have a single function placing the object and bounding boxes.
    for (uint8_t i = 0; i < PLAYER_BULLETS; i++) {
        if ( p -> playerBullets[i].ready == FALSE ) { 
            if (p -> playerBullets[i].entity.x <= MAX_X + 10) { 
                p -> playerBullets[i].entity.x += 5;
                move_sprite(p -> playerBullets[i].entity.id, p -> playerBullets[i].entity.x, p -> playerBullets[i].entity.y);
                moveHitbox(&p->playerBullets[i].entity,2,6,2,6);
            }

            else {
                move_sprite(p -> playerBullets[i].entity.id, p -> playerBullets[i].entity.x, p -> playerBullets[i].entity.y);
                moveHitbox(&p->playerBullets[i].entity,2,6,2,6);
                p-> playerBullets[i].entity.x = 250;
                p -> playerBullets[i].ready = TRUE; 
            }
        }

    }
}

void playerUpdate(Player *p) {
    uint8_t current_input = joypad();
    playerInput(p,current_input);

    playerClamping(p);
    move_sprite( p -> entity.id , p -> entity.x , p -> entity.y );
    moveHitbox(&p -> entity, 2,5,2,5);

    playerShooting(p,current_input);

}