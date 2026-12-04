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

/* Three battle display models are created, positioned, and removed by slot state. */
enum BattleDisplaySlotLayout {
    BATTLE_DISPLAY_SLOTS = 0x60, BATTLE_DISPLAY_SLOT_COUNT = 3,
    BATTLE_DISPLAY_SLOT_ID = 0, BATTLE_DISPLAY_SLOT_STATE = 8,
    BATTLE_DISPLAY_SLOT_RESOURCE = 0x20, BATTLE_DISPLAY_SLOT_MODEL = 0x24,
    BATTLE_DISPLAY_CREATE = 1, BATTLE_DISPLAY_UPDATE = 2,
    BATTLE_DISPLAY_REMOVE = 3, BATTLE_DISPLAY_RESET = 4
};

#endif
