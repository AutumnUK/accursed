#include <gb/gb.h>
#include "level1_background.h"
#include "typedefs.h"
#include "definitions.h"
#include "score.h"
#include "player.h"
#include "enemy.h"
#include "entity.h"

Player      player;
SmallEnemy  enemy;


uint8_t game(void) {
    uint16_t    frame   = 0;
    playerInit(&player);
    smallEnemyInit(&enemy, 10, 140,  50, 3,1);
    
    level1_bkg_init();

    while(1) {
        vsync();
        scoreUpdate();
        level1_bkg_update();
        playerUpdate(&player);
        smallEnemyUpdate(&enemy);
        if (collisionCheck(&player.entity.hitbox, &enemy.entity.hurtbox)) { player.entity.x -= 20; }
        for (uint8_t i = 0; i < PLAYER_BULLETS; i++) {
            if (collisionCheck(&player.playerBullets[i].entity.hitbox, &enemy.entity.hurtbox)) {
                player.playerBullets[i].entity.x = 200;
                enemy.entity.x = 200;
            
            }
        }
    }
}