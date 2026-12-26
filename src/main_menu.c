#include <gb/gb.h>
#include "game.h"
#include "res/titleScreen.h"
#include "res/titleSprites.h"
#include "res/sprites.h"
#include "score.h"
#include "input.h"

void main_menu(void) {
    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;

    uint8_t last_input      = JOY_NEUT;
    uint8_t current_input   = JOY_NEUT;
    uint8_t selection       = 1;

    set_sprite_data (0,128,sprites);
    set_bkg_data    (0,127,titleSprites);
    set_bkg_tiles   (0,0,20,18,titleScreen);
    set_sprite_tile (0,1);

    while(1) {
        vsync();

        if (selection < 1) { selection = 3; }
        if (selection > 3) { selection = 1; }

        current_input = joypad();

        if (last_input == JOY_NEUT && current_input == JOY_DOWN) { selection ++; }
        if (last_input == JOY_NEUT && current_input == JOY_UP)   { selection --; }
        if (last_input == JOY_NEUT && current_input == JOY_A && selection == 1) {  
            move_sprite(0,200,100);
            game(); 
        } 

        if (selection == 1) { move_sprite (0, 100, 112); }
        if (selection == 2) { move_sprite (0, 100, 128); }
        if (selection == 3) { move_sprite (0, 100, 144); }

        last_input = current_input;   
    }
}
