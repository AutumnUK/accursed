#ifndef PLAYER_H
#define PLAYER_H

#include "typedefs.h"

void playerInit(Player * p);
void playerInput(Player * p);
void collisionCheck(Player * p, SmallEnemy * e);
// void bulletUpdate(void);
#endif