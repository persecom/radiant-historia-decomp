/* 8 functions from 0x020E8358 to 0x020E9354 (main), found by ds-decomp. */
#include "common.h"
#include "battle_command.h"
extern u8 *func_020dd7f0(void);
extern void *func_020e5630(s32,void*,s32);
extern s32 func_020e580c(void*,void*,s32);
extern s32 func_02065c44(void*);
extern void func_020df260(void*,void*);
extern void func_020e47cc(void*,void*),func_020e4a78(void*),func_02032cf4(s32);

extern u8 *data_02160a74;
extern u8 *data_02160078;
extern u8 *func_020e5910(u8 *, s32);
extern void func_020e26f0(s32, s32, s32);
extern void func_020e25fc(s32, s32, s32);

typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
    s32 mC;
} Entry516c4;

extern Entry516c4 data_021516c4[];

/* Check whether the selected battle command is enabled and its resource cost can be paid. */
s32 func_020e8358(u8 *actor) {
    u8 *commandMenu = data_02160a74;
    u16 selectableMask = *(volatile u16 *)(commandMenu + BATTLE_COMMAND_SELECTABLE_MASK);
    s16 selectionIndex = *(volatile s16 *)(commandMenu + BATTLE_COMMAND_SELECTION_INDEX);
    if (selectableMask & (1 << selectionIndex)) {
        switch (*(s16 *)(commandMenu + BATTLE_COMMAND_SELECTION_KIND)) {
        case 0: case 2: case 4: case 5: return 1;
        case 3: return 1;
        case 6: if (*(s16 *)(*(u8 **)(actor + BATTLE_COMMAND_ACTOR_DATA) + BATTLE_COMMAND_ACTOR_GAUGE) >= 100) return 1; break;
        case 1: {
            u8 *skill = func_020e5910(actor, (selectionIndex + *(s16 *)(commandMenu + BATTLE_COMMAND_SKILL_SCROLL_OFFSET)) & 255);
            if (skill && *(s16 *)(*(u8 **)(actor + BATTLE_COMMAND_ACTOR_DATA) + BATTLE_COMMAND_ACTOR_MP) >= *(s16 *)(skill + BATTLE_COMMAND_SKILL_MP_COST)) return 1;
            break;
        }
        }
    }
    return 0;
}

/* Read or update a persistent flag for one of the three party slots. */
s32 func_020e8410(s32 operation, u32 partySlot, s32 enabled) {
    if (operation == BATTLE_PARTY_FLAG_READ) {
        if (partySlot >= 1 && partySlot <= BATTLE_PARTY_SLOT_COUNT) {
            if (data_02160078[BATTLE_PARTY_SLOT_FLAGS] & (1 << (partySlot - 1))) return 1;
        }
        return 0;
    }
    if (operation == BATTLE_PARTY_FLAG_WRITE && partySlot >= 1 && partySlot <= BATTLE_PARTY_SLOT_COUNT) {
        if (enabled != 0) data_02160078[BATTLE_PARTY_SLOT_FLAGS] |= (u8)(1 << (partySlot - 1));
        else data_02160078[BATTLE_PARTY_SLOT_FLAGS] &= (u8)~(1 << (partySlot - 1));
    }
    return 0;
}

/* Return the current turn's actor (0) or its actor entry (1). */
void *func_020e84c0(s32 resultKind) {
    u8 *battleUi = data_02160a74;
    void **currentTurn = *(void **)(battleUi + 0xa0);
    void *actorEntry = *currentTurn;
    void *actor = *(void **)actorEntry;
    switch (resultKind) {
    case 0:
        return actor;
    case 1:
        return actorEntry;
    default:
        return NULL;
    }
}

/* Update party panel states and the optional command label for the current battle turn. */
void func_020e8504(s32 labelId) {
    if (*(u32 *)(data_02160a74 + BATTLE_UI_FLAGS) & 0x4000) {
        func_020e26f0(7, 1, 999);
        func_020e25fc(8, labelId, 1);
    } else {
        func_020e26f0(7, 0, 999);
        func_020e25fc(8, labelId, 0);
        u8 *turn = *(u8 **)(data_02160a74 + BATTLE_UI_CURRENT_TURN);
        u8 *actorEntry = *(u8 **)turn;
        u8 *actor = *(u8 **)actorEntry;
        func_020e26f0(1 << *(u16 *)(actor + BATTLE_COMMAND_ACTOR_ID), 3, 999);
    }
}

/* Return the first battle grid touch rectangle containing the point, or -1. */
s32 func_020e85a0(s32 touchX, s32 touchY) {
    u8 rectangleIndex;

    for (rectangleIndex = 0; rectangleIndex < BATTLE_GRID_TOUCH_COUNT; rectangleIndex++) {
        s32 *rectangle = (s32 *)data_021516c4 + rectangleIndex * BATTLE_TOUCH_RECT_WORDS;
        s16 left = (s16)rectangle[BATTLE_TOUCH_RECT_X];
        s16 top = (s16)rectangle[BATTLE_TOUCH_RECT_Y];
        s16 right = (s16)(rectangle[BATTLE_TOUCH_RECT_X] + rectangle[BATTLE_TOUCH_RECT_WIDTH]);
        s16 bottom = (s16)(rectangle[BATTLE_TOUCH_RECT_Y] + rectangle[BATTLE_TOUCH_RECT_HEIGHT]);

        if (touchX >= left && touchX <= right && top <= touchY && touchY <= bottom) {
            return (s8)rectangleIndex;
        }
    }
    return -1;
}

/* Return the party-row touch rectangle containing the point, or -1. */
s32 func_020e861c(s32 touchX, s32 touchY) {
    u8 rectangleIndex;

    for (rectangleIndex = BATTLE_GRID_TOUCH_COUNT; rectangleIndex < BATTLE_TOUCH_RECT_COUNT; rectangleIndex++) {
        s32 *rectangle = (s32 *)data_021516c4 + rectangleIndex * BATTLE_TOUCH_RECT_WORDS;
        s16 left = (s16)rectangle[BATTLE_TOUCH_RECT_X];
        s16 top = (s16)rectangle[BATTLE_TOUCH_RECT_Y];
        s16 right = (s16)(rectangle[BATTLE_TOUCH_RECT_X] + rectangle[BATTLE_TOUCH_RECT_WIDTH]);
        s16 bottom = (s16)(rectangle[BATTLE_TOUCH_RECT_Y] + rectangle[BATTLE_TOUCH_RECT_HEIGHT]);

        if (touchX >= left && touchX <= right && top <= touchY && touchY <= bottom) {
            return (s8)rectangleIndex;
        }
    }
    return -1;
}

void func_020e8698(void) {
    /* Clear battle UI flags and its word and halfword state fields at 0x98 and 0x9c. */
    *(u32 *)(data_02160a74 + 0x98) = 0;
    *(u32 *)(data_02160a74 + BATTLE_UI_FLAGS) = 0;
    *(u16 *)(data_02160a74 + 0x9c) = 0;
}

extern u8 *data_02160258;
extern u8 *data_02160110;
extern void func_020d91bc(s32);
extern void func_020e25c4(void);
extern void func_020d0a40(s32);
extern void func_02032d74(s32);
extern void func_02095f68(void *);
extern void func_020a9544(void *);
extern void battle_ui_setup_panel(void *, s32);
extern s32 func_020e2be4(void *, u16, s32);
extern void func_0202eac4(s32, u16);
extern void func_020e9d64(s32);
extern void func_020960f4(void);
extern void func_02095fe8(void *);
extern void func_020de0a8(void *);
extern void func_020e95d0(void);
extern void func_020d61b8(s32, u16);
extern void func_020e9384(void *);
extern u8 *func_020e1ccc(void *);
extern u8 *func_020e1c88(void *);
extern void func_020da0c8(u16);
extern void func_020de078(void);
extern void func_020d9058(void *);
extern void func_020d907c(void *);
extern void func_020a5ce4(void *);
extern void func_020df164(void);
extern void func_02095a9c(void *, void *, u16, s32);
extern void func_02096360(s32);
extern void func_020d3c98(s32);
#pragma push
#pragma optimization_level 3
