/* 15 functions from 0x020CEC8C to 0x020CFC10 (main), found by ds-decomp. */
#include "common.h"
#include "field_save_snapshot.h"
#include "file_menu_input.h"
extern u16 data_021626a8;
extern void func_0210968c(s32, s32, s32);
extern void func_02109790(s32);
extern u8 *data_02160200;
extern void func_020bd574(void);
extern void func_020bd690(void);
extern void func_0207afc8(void);

extern void func_0210c5dc(void *);
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern u8 *data_02160238;
extern u32 data_0216023c;
extern u8 data_021512f0;
extern u8 *func_020cda08(u32, u16);
extern void func_020ccc30();
extern void func_02021a3c(void);
extern void func_0210dc88(void);
extern s32 func_02021a50(void);
extern void func_020bdd88(void);
extern void func_02021c7c(void);
extern void func_020cf110(void);
extern u32 data_02160240;
extern void *data_02160204;
extern void *data_02160078;
extern u8 *func_020bd438(u32);
extern void func_020bd2fc(u32, u16, u8, u8);
extern void func_020bd8c8(void);
extern void func_02021a28(void);
extern void func_020cf3b4(void);
void func_020cec8c(void) {
    /* Begin leaving slot selection, or dismiss the active confirmation prompt. */
    u8 *menu = data_02160238;
    switch (menu[FILE_MENU_PHASE]) {
    case 0: menu[FILE_MENU_TRANSITION_STATE] = 1; break;
    case 1: { int hidden = 0; func_020ccc30(hidden); menu[FILE_MENU_PHASE] = hidden; } break;
    case 2: case 3: case 4: case 5: break;
    case 6: { int hidden = 0; func_020ccc30(hidden); menu[FILE_MENU_PHASE] = hidden; } break;
    }
}

/* Advance the file menu pulse counter, reversing direction at each byte endpoint. */
void func_020cecfc(void) {
    u8 *menu = data_02160238;
    switch (menu[FILE_MENU_PULSE_DIRECTION]) {
    case FILE_MENU_PULSE_RISING: {
        u32 nextValue = menu[FILE_MENU_PULSE_VALUE] + 1;
        if ((nextValue & 0xff) >= FILE_MENU_PULSE_MAX) {
            menu[FILE_MENU_PULSE_VALUE] = nextValue;
            menu[FILE_MENU_PULSE_DIRECTION] = FILE_MENU_PULSE_FALLING;
        } else {
            menu[FILE_MENU_PULSE_VALUE] = nextValue;
        }
    } break;
    case FILE_MENU_PULSE_FALLING: {
        u32 nextValue = menu[FILE_MENU_PULSE_VALUE] - 1;
        menu[FILE_MENU_PULSE_VALUE] = nextValue;
        if ((nextValue & 0xff) == 0) menu[FILE_MENU_PULSE_DIRECTION] = FILE_MENU_PULSE_RISING;
    } break;
    default: break;
    }
}

void func_020ced5c(void) {
    /* Open the save-slot prompt, or begin loading an occupied selected slot. */
    u8 *menu = data_02160238;
    s32 zero, one;
    if (data_021512f0 == 0) {
        one = 1;
        func_020ccc30(one);
        zero = 0;
        func_020cda64(zero, 0x12000, 0x2d000, 30, zero, one, zero, zero, zero);
        func_020cda64(one, 0x92000, 0x86000, 30, zero, 0x65, zero, zero, zero);
        func_020cda64(2, 0x92000, 0x9a000, 30, zero, 0x66, zero, zero, zero);
        *(s32 *)(*(u8 **)(data_02160238 + SAVE_MENU_TEXT_WINDOWS) + SAVE_CONFIRM_OBJECT_ACTIVE) = one;
        *(s32 *)(*(u8 **)(data_02160238 + 0xb0) + SAVE_CONFIRM_OBJECT_ACTIVE) = one;
        *(s32 *)(*(u8 **)(data_02160238 + 0x100) + SAVE_CONFIRM_OBJECT_ACTIVE) = one;
        menu[SAVE_CONFIRM_STATE] = one;
        func_0210d27c(11);
        return;
    }
    if ((menu + menu[SAVE_PANEL_SELECTED_SLOT] * SAVE_CONFIRM_RECORD_STRIDE)[SAVE_CONFIRM_SLOT_AVAILABLE]) {
        func_0210d27c(11);
        ((u8 *)data_02160204)[SAVE_CONFIRM_GAME_SLOT] = menu[SAVE_PANEL_SELECTED_SLOT];
        func_02021a3c();
        zero = 0;
        func_020cda64(zero, 0x12000, 0x2d000, 30, zero, 9, zero, zero, zero);
        *(s32 *)(*(u8 **)(data_02160238 + SAVE_MENU_TEXT_WINDOWS) + SAVE_CONFIRM_OBJECT_ACTIVE) = 1;
        func_020ccc30(1);
        func_020cda08(2, 7)[SAVE_CONFIRM_WIDGET_VISIBLE] = zero;
        func_020cda08(2, 8)[SAVE_CONFIRM_WIDGET_VISIBLE] = zero;
        menu[SAVE_CONFIRM_STATE] = SAVE_CONFIRM_STATE_LOADING;
    } else func_0210d27c(7);
}

/* Accept the save confirmation or cancel it and return to slot selection. */
void func_020cef00(void) {
    u8 *menu = data_02160238;
    if (menu[SAVE_CONFIRM_SELECTION] == 0) {
        func_0210d27c(11);
        if (data_021512f0 != 0) return;
        func_020cda64(0, 0x12000, 0x2d000, 30, 0, 2, 0, 0, 0);
        *(u32 *)(*(u8 **)(data_02160238 + SAVE_MENU_TEXT_WINDOWS) + SAVE_CONFIRM_OBJECT_ACTIVE) = 1;
        func_020a994c(menu + SAVE_CONFIRM_SECOND_TEXT_TASK);
        func_020a994c(menu + SAVE_CONFIRM_THIRD_TEXT_TASK);
        func_020cda08(2, 7)[SAVE_CONFIRM_WIDGET_VISIBLE] = 0;
        func_020cda08(2, 8)[SAVE_CONFIRM_WIDGET_VISIBLE] = 0;
        menu[SAVE_CONFIRM_ACTION] = 4;
        menu[SAVE_CONFIRM_STATE] = 2;
    } else {
        ((void (*)(s32))func_020ccc30)(0);
        menu[SAVE_CONFIRM_ACTION] = 0;
        menu[SAVE_CONFIRM_STATE] = 0;
        func_0210d27c(5);
    }
}

extern void func_020ccb10(void);
void func_020cefe4(void) {
    /* Switch the save confirmation prompt, accept its action, or dismiss it. */
    u8 *menu = data_02160238;
    switch (menu[SAVE_CONFIRM_SELECTION]) {
    case 0:
        func_0210d27c(11);
        if (menu[SAVE_CONFIRM_ACTION] == 0) {
            func_020cda64(0, 0x12000, 0x2d000, 30, 0, 5, 0, 0, 0);
            *(u32 *)(*(u8 **)(data_02160238 + SAVE_MENU_TEXT_WINDOWS) + SAVE_CONFIRM_OBJECT_ACTIVE) = 1;
            menu[SAVE_CONFIRM_ACTION] = 1;
            menu[SAVE_CONFIRM_SELECTION] = 1;
            func_020ccb10();
        } else {
            func_020cda64(0, 0x12000, 0x2d000, 30, 0, 11, 0, 0, 0);
            *(u32 *)(*(u8 **)(data_02160238 + SAVE_MENU_TEXT_WINDOWS) + SAVE_CONFIRM_OBJECT_ACTIVE) = 1;
            func_020a994c(menu + SAVE_CONFIRM_SECOND_TEXT_TASK);
            func_020a994c(menu + SAVE_CONFIRM_THIRD_TEXT_TASK);
            func_020cda08(2, 7)[SAVE_CONFIRM_WIDGET_VISIBLE] = 0;
            func_020cda08(2, 8)[SAVE_CONFIRM_WIDGET_VISIBLE] = 0;
            menu[SAVE_CONFIRM_STATE] = SAVE_CONFIRM_STATE_MESSAGE;
        }
        break;
    case 1:
        ((void (*)(s32))func_020ccc30)(0);
        menu[SAVE_CONFIRM_STATE] = 0;
        func_0210d27c(5);
        break;
    }
}

#pragma optimization_level 0
/* Restore saved field state and clear transient flags, retaining coordinates only when requested. */
void func_020cf110(void) {
    func_020bd574();
    *(s16 *)((u8 *)data_02160204 + 0xf6) = *(s16 *)((u8 *)data_02160078 + 0x30);
    *(u16 *)((u8 *)data_02160204 + 0x14a) = *(u16 *)((u8 *)data_02160078 + 0x20);
    func_020bd690();
    func_0207afc8();
    *((u8 *)data_02160204 + 0x7a) = 0;
    *((u8 *)data_02160204 + 0x7e) = 0;
    *((u8 *)data_02160204 + 0x11d) = 0;
    *((u8 *)data_02160204 + 0x85) = 0;
    *((u8 *)data_02160204 + 0xde) = 0;
    *(u16 *)((u8 *)data_02160204 + 0xda) = 0;
    *(u16 *)((u8 *)data_02160204 + 0xdc) = 0;
    if (*(u32 *)(data_02160200 + FIELD_RUNTIME_FLAGS) & FIELD_RUNTIME_SAVE_POSITION) {
        *(u32 *)(data_02160200 + FIELD_RUNTIME_FLAGS) &= ~FIELD_RUNTIME_SAVE_POSITION;
    } else {
        *(u16 *)((u8 *)data_02160204 + FIELD_RUNTIME_PLAYER_X) = 0;
        *(u16 *)((u8 *)data_02160204 + FIELD_RUNTIME_PLAYER_Z) = 0;
    }
}
#pragma optimization_level 4

#pragma optimization_level 0
/* Wait for save loading, restoring field state on success or initializing defaults on failure. */
void func_020cf228(void) {
    s32 unused = 0;
    func_02021a3c();
    do {
        func_0210dc88();
    } while (func_02021a50() == FILE_MENU_LOAD_BUSY);
    if (func_02021a50() != SAVE_RESULT_OK) {
        func_020bdd88();
        func_02021c7c();
        data_0216023c = FILE_MENU_LOAD_DEFAULTS;
    } else {
        func_020cf110();
        data_0216023c = FILE_MENU_LOAD_RESTORED;
    }
    (void)unused;
}
#pragma optimization_level 4
/* Handle save-slot selection and confirmation, then fade out on cancellation. */
s32 func_020cf284(void) {
    func_0210968c(3, 0, 30);
    data_0216023c = 0;
    for (;;) {
        func_0210dc88();
        if (data_021626a8 & 1) {
            if (data_0216023c) data_0216023c = 0;
            else {
                func_020bdd88();
                func_02021c7c();
                func_020cf228();
            }
        } else if (data_021626a8 & FIELD_KEY_B) break;
        if (data_0216023c) continue;
        if (data_021626a8 & FIELD_KEY_RIGHT) {
            ((u8 *)data_02160204)[0x7f]++;
            ((u8 *)data_02160204)[0x7f] %= 3;
        } else if (data_021626a8 & FIELD_KEY_LEFT) {
            ((u8 *)data_02160204)[0x7f]--;
            ((u8 *)data_02160204)[0x7f] %= 3;
        }
    }
    func_0210968c(3, -16, 1);
    func_02109790(3);
    *(u16 *)((u8 *)data_02160204 + 0x102) = 1;
    return 36;
}

void func_020cf3b4(void) {
    /* Save frontline party slots, formation selection and field state before writing a save. */
    u8 slot;
    u8 *partySlot;
    void **runtimeState;
    void **saveState;
    for (slot = 0; slot < PARTY_SLOT_FRONTLINE_COUNT; slot++) {
        partySlot = func_020bd438(slot);
        func_020bd2fc(slot, *(u16 *)partySlot, *(u8 *)(partySlot + PARTY_SLOT_CHARACTER_INDEX), *(u8 *)(partySlot + PARTY_SLOT_OVERRIDE_CHARACTER_ID));
    }
    runtimeState = &data_02160204;
    saveState = &data_02160078;
    *(s16 *)((u8 *)*saveState + FIELD_SAVE_SELECTED_FORMATION) = *(s16 *)((u8 *)*runtimeState + BATTLE_FORMATION_SELECTED_ID);
    *(u16 *)((u8 *)*saveState + FIELD_SAVE_FIELD_ID) = *(u16 *)((u8 *)*runtimeState + FIELD_RUNTIME_FIELD_ID);
    func_020bd8c8();
}

/* Snapshot the party, wait for the save operation, and record success or failure. */
void func_020cf424(void) {
    func_020cf3b4();
    func_02021a28();
    do {
        func_0210dc88();
    } while (func_02021a50() == 1);
    if (func_02021a50() == 0) {
        *(u32 *)&data_02160240 = 1;
    } else {
        *(u32 *)&data_02160240 = 2;
    }
}

extern void func_020cf424(void);
extern s32 data_0215138c;
s32 func_020cf464(void) {
    /* Run the save-slot input loop, dismissing status messages before accepting another save. */
    func_0210968c(3, 0, SAVE_SCREEN_FADE_FRAMES);
    data_02160240 = 0;

    while (1) {
        func_0210dc88();
        if (data_021626a8 & MENU_INPUT_CONFIRM) {
            if (data_02160240 != 0) {
                data_02160240 = 0;
            } else {
                func_020cf424();
            }
        } else if (data_021626a8 & MENU_INPUT_CANCEL) {
            if (*(s16 *)((u8 *)data_02160204 + 0xf6) != 0) {
                data_0215138c = 4;
            }
            break;
        }

        if (data_02160240 == 0) {
            if (data_021626a8 & MENU_INPUT_RIGHT) {
                ((u8 *)data_02160204)[SAVE_SELECTED_SLOT_OFFSET]++;
                ((u8 *)data_02160204)[SAVE_SELECTED_SLOT_OFFSET] %= SAVE_SLOT_COUNT;
            } else if (data_021626a8 & MENU_INPUT_LEFT) {
                ((u8 *)data_02160204)[SAVE_SELECTED_SLOT_OFFSET]--;
                ((u8 *)data_02160204)[SAVE_SELECTED_SLOT_OFFSET] %= SAVE_SLOT_COUNT;
            }
        }
    }

    func_0210968c(3, -16, SAVE_SCREEN_FADE_FRAMES);
    func_02109790(3);
    return data_0215138c;
}

void *func_020cf5a0(void) {
    return func_0210c594(0x20, data_02155c3c);
}

void func_020cf5bc(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

extern u8 *data_02160a6c;
extern const s16 gSinCosTable[];
extern void func_020d91bc(s32);
extern s32 func_020d0200(void *);
extern void func_020ddfd0(void *, s32);
extern s32 *func_0202c5a0(void *);
extern s32 func_020d9e38(void);
extern void func_020d907c(void *);
extern void func_020d9090(void);
extern void actor_set_anim_state(void *, s32, s32);
void func_020cf5d0(u8 *view, s32 mode) {
    /* Select the battle view and restore actor positions relative to camera yaw. */
    s32 one = 1;
    if (view == NULL) {
        return;
    }
    switch (mode) {
    case BATTLE_VIEW_DEFAULT:
        *(u16 *)(view + BATTLE_VIEW_MODE) = 0;
        *(s32 *)(view + BATTLE_VIEW_ACTIVE) = one;
        *(s32 *)(view + BATTLE_VIEW_DISTANCE) = 0xa000;
        *(s32 *)(view + BATTLE_VIEW_HEIGHT) = -0x2000;
        func_020d91bc(2);
        break;
    case BATTLE_VIEW_MODE_1: {
        u8 *actor;
        *(u16 *)(view + BATTLE_VIEW_MODE) = one;
        actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
        while (actor != NULL) {
            if (func_020d0200(actor) != 0) {
                func_020ddfd0(actor, one);
            }
            actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
        }
        actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_AC);
        while (actor != NULL) {
            s32 *basePosition = func_0202c5a0(actor);
            *(s32 *)(actor + 0) = basePosition[0] - ((const s16 (*)[2])gSinCosTable)[func_020d9e38() >> 4][1] * (s16)-0xa4;
            *(s32 *)(actor + 4) = basePosition[1];
            *(s32 *)(actor + 8) = basePosition[2] - ((const s16 (*)[2])gSinCosTable)[func_020d9e38() >> 4][0] * (s16)-0xa4;
            *(u32 *)(actor + 0x80) |= 2;
            actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC);
        }
        *(s32 *)(view + BATTLE_VIEW_TARGET) = 0x1ae000;
        *(s32 *)(view + 0x18) = 0x30000;
        *(s32 *)(view + 0x1c) = 0x200000;
        func_020d91bc(0xe);
        func_020d907c(view + BATTLE_VIEW_TARGET);
        func_020d9090();
        func_020d91bc(6);
        break;
    }
    case BATTLE_VIEW_MODE_2: {
        u8 *actor;
        *(u16 *)(view + BATTLE_VIEW_MODE) = 2;
        actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
        while (actor != NULL) {
            if (func_020d0200(actor) != 0) {
                s32 *basePosition = func_0202c5a0(actor);
                *(s32 *)(actor + 0) = basePosition[0] - ((const s16 (*)[2])gSinCosTable)[func_020d9e38() >> 4][1] * (s16)0x94;
                *(s32 *)(actor + 4) = basePosition[1];
                *(s32 *)(actor + 8) = basePosition[2] - ((const s16 (*)[2])gSinCosTable)[func_020d9e38() >> 4][0] * (s16)0x94;
                actor_set_anim_state(actor, one, 0);
            }
            *(u32 *)(actor + 0x80) |= 2;
            actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
        }
        actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_AC);
        while (actor != NULL) {
            s32 *basePosition = func_0202c5a0(actor);
            *(s32 *)(actor + 0) = basePosition[0];
            *(s32 *)(actor + 4) = basePosition[1];
            *(s32 *)(actor + 8) = basePosition[2];
            func_020ddfd0(actor, 1);
            actor_set_anim_state(actor, 0, 0);
            actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC);
        }
        *(s32 *)(view + BATTLE_VIEW_TARGET) = 0x294000;
        *(s32 *)(view + 0x18) = 0x30000;
        *(s32 *)(view + 0x1c) = 0x200000;
        func_020d91bc(0xf);
        func_020d907c(view + BATTLE_VIEW_TARGET);
        func_020d9090();
        func_020d91bc(6);
        break;
    }
    }
}

extern u8 *data_021601e8;
extern void func_020a8810(void *, s32);
extern void func_020bb294(void *, s32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern void func_020e26f0(s32, s32, s32);
/* Animate the battle camera and actors through approach, presentation, and release phases. */
s32 func_020cf884(u8 *transition)
{
    s32 zero = 0;
    u8 *actor;
    s32 *homePosition;
    s32 approachDistance;

    if (*(u16 *)(transition + BATTLE_TRANSITION_MODE) != 2) {
        return zero;
    }

    switch (*(u16 *)(transition + BATTLE_TRANSITION_PHASE)) {
    case 0:
        if (++*(s32 *)(transition + BATTLE_TRANSITION_TIMER) > 16) {
            *(u16 *)(transition + BATTLE_TRANSITION_PHASE) = 1;
            *(s32 *)(transition + BATTLE_TRANSITION_TIMER) = 16;
        }
        *(s32 *)(transition + BATTLE_TRANSITION_CAMERA_POSITION) = (*(s32 *)(transition + BATTLE_TRANSITION_TIMER) * (-0x94) / 16 + 0x294) << 12;
        *(s32 *)(transition + 0x18) = 0x30000;
        *(s32 *)(transition + 0x1c) = 0x200000;
        func_020d907c(transition + BATTLE_TRANSITION_CAMERA_POSITION);
        func_020d9090();
        for (actor = *(u8 **)(data_02160a6c + 0xb8); actor; actor = *(u8 **)(actor + 0x174)) {
            if (func_020d0200(actor) != 0) {
                homePosition = func_0202c5a0(actor);
                approachDistance = *(s32 *)(transition + BATTLE_TRANSITION_TIMER) * 0x94 / 16 - 0x94;
                {
                    s32 yawCosine = ((const s16 (*)[2])gSinCosTable)[func_020d9e38() >> 4][1];
                    approachDistance = -approachDistance;
                    *(s32 *)actor = homePosition[0] - approachDistance * yawCosine;
                }
                *(s32 *)(actor + 4) = homePosition[1];
                *(s32 *)(actor + 8) = homePosition[2] - gSinCosTable[(func_020d9e38() >> 4) * 2] * approachDistance;
            }
            *(u32 *)(actor + 0x80) |= 2;
        }
        if (*(u16 *)(transition + BATTLE_TRANSITION_PHASE) != 0) {
            *(s32 *)(transition + BATTLE_TRANSITION_TIMER) = zero;
        }
        break;

    case 1:
        if (!(*(u32 *)transition & 1)) {
            *(u32 *)transition |= 1;
            for (actor = *(u8 **)(data_02160a6c + 0xb8); actor; actor = *(u8 **)(actor + 0x174)) {
                if (func_020d0200(actor) != 0) {
                    actor_set_anim_state(actor, zero, zero);
                }
                *(u32 *)(actor + 0x80) |= 2;
            }
        }
        if (!(*(u32 *)transition & 2)) {
            *(u32 *)transition |= 2;
            for (actor = *(u8 **)(data_02160a6c + 0xac); actor; actor = *(u8 **)(actor + 0x16c)) {
                *(u32 *)(actor + 0x80) |= 0x4000;
                *(s32 *)(actor + 0xf8) = 1;
            }
        }
        if (++*(s32 *)(transition + BATTLE_TRANSITION_TIMER) >= 10) {
            *(u16 *)(transition + BATTLE_TRANSITION_PHASE) = 2;
            *(s32 *)(transition + BATTLE_TRANSITION_TIMER) = zero;
        }
        break;

    case 2: {
        u8 *presentation = *(u8 **)(data_021601e8 + 0x14);
        if (!(*(u32 *)transition & 4)) {
            *(u32 *)transition |= 4;
            *(u32 *)(presentation + 0x108) |= 0x10;
            *(s32 *)(presentation + 0x104) = 2;
            *(s32 *)(*(u8 **)(presentation + 8) + 0x4c) = 0x2bd000;
            *(s32 *)(*(u8 **)(presentation + 8) + 0x44) = 0x50000;
            *(s32 *)(*(u8 **)(presentation + 8) + 0x48) = 0x7000;
            func_020a8810(*(u8 **)(presentation + 8), 0x16);
            func_020bb294(presentation, 2);
            func_020a994c(presentation + 0x80);
            func_020a98ac(presentation + 0x80);
            func_020a98f4(presentation + 0x80);
        }
        if (++*(s32 *)(transition + BATTLE_TRANSITION_TIMER) >= 20) {
            *(u32 *)(presentation + 0x108) &= ~0x10;
            func_020a994c(presentation + 0x80);
            *(s32 *)(transition + BATTLE_TRANSITION_TIMER) = zero;
            *(u16 *)(transition + BATTLE_TRANSITION_PHASE) = 3;
        }
        break;
    }

    case 3:
        if (!(*(u32 *)transition & 8)) {
            *(u32 *)transition |= 8;
            for (actor = *(u8 **)(data_02160a6c + 0xac); actor; actor = *(u8 **)(actor + 0x16c)) {
                *(u32 *)(actor + 0x80) &= ~0x4000;
                func_020ddfd0(actor, zero);
                *(s32 *)(actor + 0xf8) = zero;
            }
        }
        if (++*(s32 *)(transition + BATTLE_TRANSITION_TIMER) >= 20) {
            func_020e26f0(7, 0, 999);
        }
        if (*(s32 *)(transition + BATTLE_TRANSITION_TIMER) > 25) {
            *(s32 *)(transition + BATTLE_TRANSITION_TIMER) = 25;
            return 1;
        }
        break;
    }

    return 0;
}

