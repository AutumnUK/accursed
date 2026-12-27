#include <gb/gb.h>
#include "level1_background.h"
#include "player.h"
#include "score.h"
#include "units.h"

struct      Player  player;

uint8_t game(void) {
    uint16_t    frame   = 0;
    
    playerInit(&player);
    
    level1_bkg_init();

    while(1) {
        vsync();
        scoreUpdate();
        level1_bkg_update();
        playerInput(&player);
    }
}