#ifndef BATTLE_POPUP_H
#define BATTLE_POPUP_H
#include "common.h"

/* Popup screen coordinates are pixels; motion offsets and velocities are 20.12 fixed point. */
typedef struct BattlePopup {
    s32 screenX, screenY;
    u16 depth, pad0a;
    s32 kind, age, value, hold;
    s32 offsetX, offsetY, velocityX, velocityY, gravity;
    u16 reverse, key, paused, phase;
    s32 finished;
    u8 *owner;
    u16 delay;
    u8 links[10];
} BattlePopup;

#endif
