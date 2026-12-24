#include <gb/gb.h>
// #include "game.h"
#include "res/titleScreen.h"
#include "res/titleSprites.h"
#include "res/sprites.h"

void main_menu(void) {
    const   uint8_t JOY_UP          = 0x08U;
    const   uint8_t JOY_DOWN        = 0x04U;
    const   uint8_t JOY_NEUT        = 0x00U;
    const   uint8_t JOY_A           = 0x10U;
            uint8_t last_input      = JOY_NEUT;
            uint8_t current_input   = JOY_NEUT;
            uint8_t selection       = 1;

    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;

    set_sprite_data (0,128,sprites);
    set_bkg_data    (0,127,titleSprites);
    set_bkg_tiles   (0,0,20,18,titleScreen);
    set_sprite_tile (0,1);

    while(1) {
        vsync();
        current_input = joypad();

        if (last_input == JOY_NEUT && current_input == JOY_DOWN) { selection ++; }
        if (last_input == JOY_NEUT && current_input == JOY_UP)   { selection --; }
        if (last_input == JOY_NEUT && current_input == JOY_A && selection == 1) {  
            scoreUpdate(); 
            game(); 
            break; 
        } 

        if (selection == 1) { move_sprite (0, 100, 112); }
        if (selection == 2) { move_sprite (0, 100, 128); }
        if (selection == 3) { move_sprite (0, 100, 144); }

        if (selection < 1) { selection = 3; }
        if (selection > 3) { selection = 1; }

        last_input = current_input;   
    }
}
