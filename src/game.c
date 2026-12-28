#include <gb/gb.h>
#include "level1_background.h"
#include "typedefs.h"
#include "score.h"
#include "definitions.h"
#include "player.h"
#include "enemy.h"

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
        playerInput(&player);
        smallEnemyUpdate(&enemy);
        collisionCheck(&player, &enemy);
        

    }
}