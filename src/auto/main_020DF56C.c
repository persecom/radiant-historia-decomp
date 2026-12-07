/* 10 functions from 0x020DF56C to 0x020DFF7C (main), found by ds-decomp. */
#include "common.h"
#include "battle_ui_turn_entry.h"

extern void func_020e5968(void);
s32 func_020e291c(void);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern u8 *data_02160a74;
extern u8 *data_02160a6c;
extern u8 *data_02160244;
typedef struct { s16 unk[10]; } UnkBuf10_020dfa0c;
extern const UnkBuf10_020dfa0c data_02144984;
extern void func_020a3d8c(u8 *, u8 *);
extern s32 func_020df38c(s32, s32);
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
extern void func_020e3a9c(void);
extern void func_020e3310(void);
extern void func_020e4028(u16 *, s32, s32, s32);
extern void func_020e410c(u16 *, s32, s32);
extern void func_020e419c(u16 *, s32);
extern void func_020e421c(u16 *);
extern void func_020e3f30(s32, s32, s32);
extern void func_020e1bc4(s32, s32);
extern void func_020e1d08(u16);
extern void func_020e441c(void);
extern u32 data_02155c3c;
extern void *func_0210c594(s32, u32);
extern void func_021167f0(void *, void *);
extern void func_020df9dc(void *, void *);
/* Clear party actors' flag 2 except for the selected actor, or set it on every actor. */
void func_020df56c(void *selectedActor, s32 excludeSelected) {
    u8 *partyActor;

    if (excludeSelected != 0) {
        partyActor = *(u8 **)(data_02160a6c + 0xb8);
        while (partyActor != NULL) {
            if (selectedActor != partyActor) {
                *(u32 *)(partyActor + BATTLE_ACTOR_FLAGS) &= ~2;
            }
            partyActor = *(u8 **)(partyActor + BATTLE_ACTOR_NEXT_B8);
        }
    } else {
        partyActor = *(u8 **)(data_02160a6c + 0xb8);
        while (partyActor != NULL) {
            *(u32 *)(partyActor + BATTLE_ACTOR_FLAGS) |= 2;
            partyActor = *(u8 **)(partyActor + BATTLE_ACTOR_NEXT_B8);
        }
    }
}

extern u8 *func_020ddb90(u16);
void func_020df5dc(s32 setFlag) {
    /* Toggle flag 0x2000 on both auxiliary actors associated with each party actor. */
    u8 *partyActor;
    u8 *auxiliaryActor;
    if (setFlag != 0) {
        partyActor = *(u8 **)(data_02160a6c + 0xb8);
        while (partyActor != NULL) {
            auxiliaryActor = func_020ddb90((u16)(*(u16 *)(partyActor + BATTLE_ACTOR_ID_OFFSET) + 0x135));
            if (auxiliaryActor != NULL) {
                *(u32 *)(auxiliaryActor + BATTLE_ACTOR_FLAGS) |= 0x2000;
            }
            auxiliaryActor = func_020ddb90((u16)(*(u16 *)(partyActor + BATTLE_ACTOR_ID_OFFSET) + 0x13f));
            if (auxiliaryActor != NULL) {
                *(u32 *)(auxiliaryActor + BATTLE_ACTOR_FLAGS) |= 0x2000;
            }
            partyActor = *(u8 **)(partyActor + BATTLE_ACTOR_NEXT_B8);
        }
    } else {
        partyActor = *(u8 **)(data_02160a6c + 0xb8);
        while (partyActor != NULL) {
            auxiliaryActor = func_020ddb90((u16)(*(u16 *)(partyActor + BATTLE_ACTOR_ID_OFFSET) + 0x135));
            if (auxiliaryActor != NULL) {
                *(u32 *)(auxiliaryActor + BATTLE_ACTOR_FLAGS) &= ~0x2000;
            }
            auxiliaryActor = func_020ddb90((u16)(*(u16 *)(partyActor + BATTLE_ACTOR_ID_OFFSET) + 0x13f));
            if (auxiliaryActor != NULL) {
                *(u32 *)(auxiliaryActor + BATTLE_ACTOR_FLAGS) &= ~0x2000;
            }
            partyActor = *(u8 **)(partyActor + BATTLE_ACTOR_NEXT_B8);
        }
    }
}

extern s32 func_020df9fc(void);
extern void battle_ui_draw(void);
extern void func_020dff7c(void);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_0210dae0(void *);
extern void func_021167ac(void *, s32);
extern void func_020e1da0(void);
extern void func_020e8698(void);
/* Allocate battle UI state, register its callbacks and initialize owned lists and records. */
void func_020df6d4(void) {
    u16 recordIndex;

    data_02160a74 = func_0210c594(BATTLE_UI_STATE_SIZE, data_02155c3c);
    *(void **)(data_02160a74 + BATTLE_UI_UPDATE_TASK) = (void *)func_020df9fc;
    *(u32 *)(data_02160a74 + 0x4) = BATTLE_UI_UPDATE_PRIORITY;
    func_0210d9e4(data_02160a74);
    *(void **)(data_02160a74 + BATTLE_UI_DRAW_TASK) = (void *)battle_ui_draw;
    *(u32 *)(data_02160a74 + 0x18) = BATTLE_UI_DRAW_PRIORITY;
    func_0210db70(data_02160a74 + BATTLE_UI_DRAW_TASK);
    *(void **)(data_02160a74 + BATTLE_UI_GRID_DRAW_TASK) = (void *)func_020dff7c;
    *(u32 *)(data_02160a74 + 0x2c) = BATTLE_UI_UPDATE_PRIORITY;
    func_0210dae0(data_02160a74 + BATTLE_UI_GRID_DRAW_TASK);
    func_021167ac(data_02160a74 + BATTLE_UI_OBJECT_LIST, 0x20);
    func_021167ac(data_02160a74 + BATTLE_UI_ENTRY_LIST, 0xc);
    func_020e1da0();
    func_020e8698();
    *(void **)(data_02160a74 + 0xb8) = func_0210c594(0x1c, data_02155c3c);
    for (recordIndex = 0; recordIndex < BATTLE_UI_AUX_RECORD_COUNT; recordIndex++) {
        *(void **)(data_02160a74 + recordIndex * 4 + BATTLE_UI_AUX_RECORDS) = func_0210c594(BATTLE_UI_AUX_RECORD_SIZE, data_02155c3c);
    }
    func_021167ac(data_02160a74 + BATTLE_UI_LIST_1A4, 0xc);
    *(u16 *)(data_02160a74 + 0x1b6) = 0xffff;
    *(u16 *)(data_02160a74 + 0x1b8) = 0xff;
    *(u16 *)(data_02160a74 + 0x1ba) = 7;
}

extern void func_020df99c(void **);
extern void func_020e1c3c(void);
extern void func_020e1e80(void);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210db10(void *);
void func_020df824(void) {
    /* Free battle UI objects and buffers, unregister its tasks, and release its state. */
    u16 bufferIndex;

    if (data_02160a74 == NULL) {
        return;
    }
    while (*(void **)(data_02160a74 + BATTLE_UI_OBJECT_LIST) != NULL) {
        u8 *object = *(u8 **)(data_02160a74 + BATTLE_UI_OBJECT_LIST);
        linked_list_remove(data_02160a74 + BATTLE_UI_OBJECT_LIST, object);
        if (*(void **)(object + 0x1c) != NULL) {
            func_0210c5dc(*(void **)(object + 0x1c));
            *(void **)(object + 0x1c) = NULL;
        }
        if (object != NULL) {
            func_0210c5dc(object);
        }
    }
    func_020df99c((void **)(data_02160a74 + BATTLE_UI_ENTRY_LIST));
    func_020e1c3c();
    func_020e1e80();
    if (*(void **)(data_02160a74 + 0xb8) != NULL) {
        if (*(void **)(data_02160a74 + 0xb8) != NULL) {
            func_0210c5dc(*(void **)(data_02160a74 + 0xb8));
            *(void **)(data_02160a74 + 0xb8) = NULL;
        }
        *(void **)(data_02160a74 + 0xb8) = NULL;
    }
    for (bufferIndex = 0; bufferIndex < BATTLE_UI_AUX_RECORD_COUNT; bufferIndex++) {
        if (*(void **)(data_02160a74 + bufferIndex * 4 + BATTLE_UI_AUX_RECORDS) != NULL) {
            func_0210c5dc(*(void **)(data_02160a74 + bufferIndex * 4 + BATTLE_UI_AUX_RECORDS));
            *(void **)(data_02160a74 + bufferIndex * 4 + BATTLE_UI_AUX_RECORDS) = NULL;
        }
        *(void **)(data_02160a74 + bufferIndex * 4 + BATTLE_UI_AUX_RECORDS) = NULL;
    }
    func_0210da14(data_02160a74);
    func_0210dba0(data_02160a74 + BATTLE_UI_DRAW_TASK);
    func_0210db10(data_02160a74 + BATTLE_UI_GRID_DRAW_TASK);
    if (data_02160a74 != NULL) {
        func_0210c5dc(data_02160a74);
        data_02160a74 = NULL;
    }
}

void *func_020df944(void *entryList, u16 initialValue, u32 turnNodeAddress) {
    /* Allocate a battle UI turn entry with default state and append it to the list. */
    BattleUiTurnEntry *entry = func_0210c594(sizeof(BattleUiTurnEntry), data_02155c3c);

    entry->turnNodeAddress = turnNodeAddress;
    entry->unk_04 = 0;
    entry->unk_06 = BATTLE_UI_TURN_ENTRY_INITIAL_06;
    entry->unk_08 = 0;
    entry->unk_0a = initialValue;
    func_021167f0(entryList, entry);
    return entry;
}

/* Remove and free each node until the list is empty. */
void func_020df99c(void **list) {
    while (*list != NULL) {
        func_020df9dc(list, *list);
    }
}

void func_020df9c8(u32 arg0) {
    *(u32 *)(data_02160a74 + 0xa0) = arg0;
}

/* Unlink a battle UI entry and release its allocation. */
void func_020df9dc(void *list, void *entry) {
    linked_list_remove(list, entry);
    if (entry != NULL) {
        func_0210c5dc(entry);
    }
}

s32 func_020df9fc(void) {
    func_020e5968();
    return func_020e291c();
}

/* Draws battle UI overlays (buttons, unit markers, prompts) based on mode flags. */
void battle_ui_draw(void) {
    u8 *battle = data_02160a74;
    UnkBuf10_020dfa0c sprite = data_02144984;
    s32 one = 1;
    s32 zero = 0;
    s32 slot3 = 3;
    u8 *node, *actors, *unit, *unit_data;
    u16 stage;
    s32 arg;

    if (battle == NULL) return;

    for (node = *(u8 **)(battle + 0x40); node != NULL; node = *(u8 **)(node + 0x24)) {
        unit = *(u8 **)(node + 0x18);
        unit_data = *(u8 **)(node + 0x1c);
        if (unit != NULL && *(u8 **)(unit + 0x118) != NULL)
            func_020a3d8c(unit_data, *(u8 **)(unit + 0x118));
    }

    if (*(u32 *)(battle + 0x58) & 0x1000) {func_020e3a9c();

    stage = *(u8 *)(*(u8 **)data_02160244 + 0x8c);
    if (stage == 0) {
        if (!(*(u16 *)(battle + 0x1b0) & 0x80)) goto skip1;
        func_020e410c(sprite.unk, 0x2c8, 0);
    } else {
        if (stage != 1) goto skip1;
        func_020e410c(sprite.unk, 0x2c8, 1);
    }
skip1:
    if (*(s16 *)(battle + 0xc8) >= 1 && (*(u16 *)(battle + 0x1b0) & 0x100) && !(*(u8 *)(battle + 0x1c0) & 1)) {
        if (func_020df38c(3, 0x8000)) func_020e4028(sprite.unk, 1, 0x2c6, 1);
        else func_020e4028(sprite.unk, 0, 0x2c6, 1);
    }
    if (*(u16 *)(battle + 0x1b0) & 0x200) func_020e419c(sprite.unk, 0x2c8);

    }
    if (*(u32 *)(battle + 0x58) & 2) {func_020e3310();
    if (*(u16 *)(battle + 0x1b8) & 0x40) {
        if (func_020df38c(3, 1)) func_020e4028(sprite.unk, 1, 0x2c8, 2);
        else func_020e4028(sprite.unk, 0, 0x2c8, 2);
    }
    if (*(u16 *)(battle + 0x1b8) & 0x80) func_020e419c(sprite.unk, 0x2c8);

    }
    if (*(u32 *)(battle + 0x58) & 0x100) {
        if (*(u16 *)(battle + 0x1ba) & 1) {
            if (func_020df38c(slot3, 0x100)) func_020e4028(sprite.unk, 1, 0x2c6, slot3);
            else func_020e4028(sprite.unk, 0, 0x2c6, slot3);
        }
        if (*(u16 *)(battle + 0x1ba) & 4)
            func_020e419c(sprite.unk, 0x2c8);

    func_020e421c(sprite.unk);

    *(volatile u32 *)0x40004a4 = 0x1f00c0;
    func_020a3bbc(0x48);
    sprite.unk[1] = zero;
    sprite.unk[2] = zero;
    sprite.unk[3] = 0x40;
    sprite.unk[4] = 0x20;
    sprite.unk[8] = 0x40;
    sprite.unk[9] = 0x20;
    sprite.unk[7] = 0x2b9;
    {u8 *node;
    actors = data_02160a6c;
    for (node = *(u8 **)(actors + 0x70); node != NULL; node = *(u8 **)(node + 0x13c)) {
        if (*(u32 *)(node + 0x80) & 0x1000) {
            sprite.unk[5] = (s16)(*(u32 *)(node + 0xfc) - 0x20);
            sprite.unk[6] = (s16)(*(u32 *)(node + 0x100) - 0x40);
            stage = *(u16 *)(node + 0x90);
            if (stage < 3) sprite.unk[7] = (s16)(stage + 0xb9 + 0x200);else sprite.unk[7]=0x2b9;
            func_021098ac(sprite.unk);
        }
    }
    }

    }
    if (*(u32 *)(battle + 0x58) & 0x2000) func_020e1bc4(0x1f4, zero);
    if (*(u32 *)(battle + 0x58) & 0x80000) func_020e1bc4(0x1f4, one);

    if ((*(u32 *)(battle + 0x58) & 0x4000) && !(*(u8 *)(battle + 0x1cb) & 2) &&
        *(u32 *)(*(u8 **)(data_02160a74 + 0x80) + 0x7c) == 1) {
        *(volatile u32 *)0x40004a4 = 0x1f00c0;
        func_020e3f30(zero, -6, 0x2cc);
    }

    if (!(*(u8 *)(battle + 0x1c0) & 4) && (*(u8 *)(battle + 0x1c0) & 1)) {
        *(volatile u32 *)0x40004a4 = 0x1f00c0;
        slot3 = zero;
        func_020a3bbc(0x62);
        if (*(u8 *)(battle + 0x1c0) & 2) {
            func_020a3bbc(0x63);
            slot3 = one;
        }
        sprite.unk[1] = zero;
        sprite.unk[2] = zero;
        sprite.unk[3] = 0x4c;
        sprite.unk[4] = 0xe;
        sprite.unk[8] = 0x4c;
        sprite.unk[9] = 0xe;
        sprite.unk[7] = 0x2cc;
        sprite.unk[5] = (s16)(slot3 + 6);
        sprite.unk[6] = (s16)(slot3 + 5);
        func_021098ac(sprite.unk);
    }

    if (*(u32 *)(battle + 0x58) & 0x100000) {
        func_020e441c();
        if (*(u16 *)(battle + 0x1b8) & 0x40) {
            if (func_020df38c(3, one)) func_020e4028(sprite.unk, 1, 0x2c6, 4);
            else func_020e4028(sprite.unk, 0, 0x2c6, 4);
        }
        if (*(u16 *)(battle + 0x1b8) & 0x80) func_020e419c(sprite.unk, 0x2c8);
    }

    if (*(u32 *)(battle + 0x58) & 0x200000) {
        func_020e421c(sprite.unk);
        func_020e441c();
        if (func_020df38c(3, one)) func_020e4028(sprite.unk, 1, 0x2c6, 4);
        else func_020e4028(sprite.unk, 0, 0x2c6, 4);
        if (*(u16 *)(battle + 0x1b8) & 0x80) func_020e419c(sprite.unk, 0x2c8);
    }

    if (*(u8 *)(battle + 0x1cb) & 1) func_020e1d08((u16)(s8)*(u8 *)(battle + 0x1cc));
    if (*(u8 *)(battle + 0x1cb) & 2) {
        *(volatile u32 *)0x40004a4 = 0x1f0080;
        func_020e3f30(zero, -0x60, 0x2ce);
    }

    if (*(u16 *)(battle + 0x9c) != 0x1b) return;
    if (*(s16 *)(battle + 0xc8) < 1) return;
    if (func_020df38c(3, one)) {
        func_020e4028(sprite.unk, 1, 0x2c6, one);
    } else {
        func_020e4028(sprite.unk, 0, 0x2c6, one);
    }
}

