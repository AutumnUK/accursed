#ifndef PLAYER_H
#define PLAYER_H

#include <gb/gb.h>

// struct Player {
//     uint8_t x,
//             y,
//             id;
//     BOOLEAN shooting;
// };

// struct PlayerBullet {
//     uint8_t x,
//             y,
//             id,
//             tile;

//     BOOLEAN ready;
    
// };

void playerInit(void);
void playerMovement(void);
void bulletUpdate(void);
void playerUpdate(void);
#endif