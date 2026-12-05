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
    u8 links[10]; /* Intrusive list: previous at 0x44, next at 0x48. */
} BattlePopup;

/* Update and draw task nodes precede the intrusive popup list. */
typedef struct BattlePopupManager {
    void (*update)(void);
    s32 updatePriority;
    u8 updateLinks[0xc];
    void (*draw)(void);
    s32 drawPriority;
    u8 drawLinks[0xc];
    u8 popups[0xc];
    s32 unk34; /* Active popup count. */
} BattlePopupManager;
enum BattlePopupManagerConstants {
    BATTLE_POPUP_MANAGER_SIZE = 0x38, BATTLE_POPUP_NODE_SIZE = 0x44,
    BATTLE_POPUP_UPDATE_PRIORITY = 0x3f6, BATTLE_POPUP_DRAW_PRIORITY_DELTA = 0xc,
    BATTLE_POPUP_DRAW_TASK_OFFSET = 0x14
};

/* Three battle display models are created, positioned, and removed by slot state. */
enum BattleDisplaySlotLayout {
    BATTLE_DISPLAY_SLOTS = 0x60, BATTLE_DISPLAY_SLOT_COUNT = 3,
    BATTLE_DISPLAY_SLOT_ID = 0, BATTLE_DISPLAY_SLOT_PARTY_INDEX = 4,
    BATTLE_DISPLAY_SLOT_BYTES = 0x28, BATTLE_DISPLAY_SLOT_STATE = 8,
    BATTLE_DISPLAY_SLOT_RESOURCE = 0x20, BATTLE_DISPLAY_SLOT_MODEL = 0x24,
    BATTLE_DISPLAY_CREATE = 1, BATTLE_DISPLAY_UPDATE = 2,
    BATTLE_DISPLAY_REMOVE = 3, BATTLE_DISPLAY_RESET = 4
};

#endif
