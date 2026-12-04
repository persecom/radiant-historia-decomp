/* 6 functions from 0x020D655C to 0x020D708C (main), found by ds-decomp. */
#include "common.h"
typedef struct { u8 pad0[0x8c]; u16 id, type; u8 pad90[0x88]; u8 *info; u8 *list; u8 pad120[0x84]; u8 *object; } D67Actor;
extern char data_021513c0[];
void func_021167ac(void *,int);
void linked_list_remove(void *,void *);
u8 *func_020de160(void);
void func_020de190(void *,u16);
u8 *func_0202ffb0(u8);
u8 *func_02064be8(void);
u8 *func_02021f10(int);
void func_02064fd0(void *,int,u8,s16,void *);
extern const char data_021513dc[];
extern s32 func_02092ab0(void *,s32);
extern u8 *func_020dce1c(u16,s32,s32);
extern void func_020ddd5c(void *);
extern s32 func_020d413c(void);

extern const char data_021513a8[];
extern u8 *data_02160204;

extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern s32 func_02092994(void *, s32);
extern void func_020bd2fc(u32, u16, u8, u8);
extern void func_021093b0(void *);
extern void func_020bd574(void);

extern u8 *data_02160248;
extern u8 *data_02160a6c;
extern u16 func_020bd490(s32, u8);
extern void func_020d6f58(s32);
extern void actor_set_anim_state(void *, s32, s32);
extern void *func_0202fb50(s32, s32);
extern void func_021167f0(void *, void *);
#pragma optimization_level 0
/* Spawn the active 3-slot battle party: create actors, attach UserTrick skills, sort, and link into the battle list. */
void func_020d67f8(void) {
    D67Actor *actor = 0;
    u8 *party = 0;
    u8 i;
    u8 *unused = 0;
    u8 *node = 0;
    u8 *next = 0;
    u8 *skill_list = 0;
    u16 char_id;
    u8 slot;
    void *trick_csv = 0;
    u8 sorted[12];
    int unused2;
    u16 sort_index;
    u8 found;

    func_021167ac(sorted, 0x30);
    trick_csv = func_021092d8(data_021513c0);
    for (slot = 0; slot < 3; slot++) {
        if (!func_020bd490(0, slot))
            continue;
        *(u16 *)&data_02160248 = (u16)(s32)slot;
        *(int *)((u8 *)&data_02160248 + 12) = 1;
        char_id = func_020bd490(1, slot);
        func_020d6f58(char_id);
        actor = *(D67Actor **)((u8 *)&data_02160248 + 4);
        actor->id = char_id;
        actor->object = func_020de160();
        func_020de190(actor->object, actor->type);
        if (func_020bd490(2, slot) == 0)
            actor->info = func_0202ffb0((u8)func_020bd490(3, slot));
        else
            actor->info = func_0202ffb0((u8)(char_id - 1));
        if (func_020bd490(4, slot)) {
            actor_set_anim_state(actor, 6, 0);
            *(int *)(actor->info + 0x70) = 0;
            *(int *)(actor->info + 4) = 0;
        }
        *(u16 *)(actor->info + 0x56) = *(u16 *)((u8 *)&data_02160248 + 2);
        *actor->info = 0;
        actor->list = func_02064be8();
        unused2 = 0;
        if (char_id < 99) {
            if (func_020bd490(2, slot) == 0)
                party = func_02021f10(func_020bd490(3, slot));
            else
                party = func_02021f10((u8)(char_id - 1));
            if (party) {
                for (i = 0; i < 30; i++) {
                    if ((party + i)[0x4e]) {
                        if ((party + i)[0x4e] == 11)
                            func_02064fd0(actor->list, char_id, (party + i)[0x4e], -1, trick_csv);
                        else
                            func_02064fd0(actor->list, char_id, (party + i)[0x4e], i, trick_csv);
                    }
                }
                for (i = 0; i < 15; i++) {
                    if ((party + i)[0x6c])
                        func_02064fd0(actor->list, char_id, (party + i)[0x6c], (s16)(i + 100), trick_csv);
                }
            } else
                func_02064fd0(actor->list, char_id, 11, -1, trick_csv);
            if (party) {
                for (i = 0; i < 30; i++) {
                    if ((party + i)[0x4e])
                        ++(*actor->list);
                }
                for (i = 0; i < 15; i++) {
                    if ((party + i)[0x6c])
                        ++(actor->list)[2];
                }
            } else
                *actor->list = 1;
            func_02064fd0(actor->list, char_id, 3, -1, trick_csv);
            func_02064fd0(actor->list, char_id, 4, -1, trick_csv);
            skill_list = actor->list;
            sort_index = 0;
            while (*(u16 *)(skill_list + 12)) {
                found = 0;
                node = *(u8 **)(skill_list + 4);
                while (node) {
                    next = *(u8 **)(node + 0x34);
                    if (*(s16 *)(node + 0x26) == sort_index) {
                        linked_list_remove(skill_list + 4, node);
                        func_021167f0(sorted, node);
                        found = 1;
                        break;
                    }
                    node = next;
                }
                if (!found)
                    sort_index++;
            }
            node = *(u8 **)sorted;
            while (*(u16 *)(sorted + 8)) {
                next = *(u8 **)(node + 0x34);
                linked_list_remove(sorted, node);
                func_021167f0(skill_list + 4, node);
                node = next;
            }
            if (*(u16 *)(sorted + 8)) {
                (void)0;
            }
        }
        func_021167f0(data_02160a6c + 0xac, actor);
    }
    if (trick_csv) {
        func_021093b0(trick_csv);
        trick_csv = 0;
    }
}
#pragma optimization_level 4

void func_020d6c9c(void) {
    /* Create and position preview actors for the three occupied party slots. */
    s32 slot;
    for (slot = 0; slot < 3; slot++) {
        if (func_020bd490(0, (u8)slot) != 0) {
            u8 *actor;
            u8 *unit;
            *(u16 *)((u8 *)&data_02160248 + 0) = slot;
            *(u32 *)((u8 *)&data_02160248 + 0xc) = 0;
            func_020d6f58(func_020bd490(1, (u8)slot));
            actor = *(u8 **)((u8 *)&data_02160248 + 4);
            *(u16 *)(actor + 0x92) = 0;
            *(u32 *)(actor + 0) = slot * 20 + 0x80;
            *(u32 *)(actor + 4) = slot * 0x39 + 0x3e;
            *(u32 *)(actor + 8) = 0;
            *(u16 *)(actor + 0x8c) = func_020bd490(1, (u8)slot);
            *(u32 *)(actor + PARTY_PREVIEW_ACTOR_SCALE) = 0x2bc;
            *(u8 *)(actor + PARTY_PREVIEW_ACTOR_FLAGS) |= 1;
            *(u16 *)(actor + PARTY_PREVIEW_ACTOR_ALPHA) = 0x1f;
            actor_set_anim_state(actor, 1, 0);
            unit = func_0202fb50(func_020bd490(1, (u8)slot), 0);
            *(u8 **)(actor + 0x118) = unit;
            *unit = 0;
            func_021167f0(*(u8 **)&data_02160a6c + PARTY_PREVIEW_LIST, actor);
        }
    }
}

/* Create and evenly space active party actors for the party preview display. */
void func_020d6d88(void) {
    s32 displayIndex = 0;
    s32 activeCount = 0;
    s32 countSlot = 0;
    s32 zero = 0;
    s32 baseY = PARTY_PREVIEW_BASE_Y;
    s32 previewScale = PARTY_PREVIEW_SCALE;
    u8 *actor;
    u8 *unit;

    for (countSlot = 0; countSlot < BATTLE_MANAGER_PARTY_COUNT; countSlot++) {
        if (func_020bd490(zero, (u8)countSlot) != 0) {
            activeCount++;
        }
    }
    {
        s32 partySlot;
        for (partySlot = 0; partySlot < BATTLE_MANAGER_PARTY_COUNT; partySlot++) {
            if (func_020bd490(zero, (u8)partySlot) == 0) {
                continue;
            }
            *(u16 *)((u8 *)&data_02160248 + PARTY_PREVIEW_SLOT) = partySlot;
            *(u32 *)((u8 *)&data_02160248 + PARTY_PREVIEW_MODE) = zero;
            func_020d6f58(func_020bd490(1, (u8)partySlot));
            actor = *(u8 **)((u8 *)&data_02160248 + PARTY_PREVIEW_ACTOR);
            *(u16 *)(actor + 0x92) = zero;
            *(u32 *)(actor + 0) = zero;
            *(u32 *)(actor + 4) = baseY;
            *(u32 *)(actor + 8) = zero;
            *(u32 *)(actor + 0) += (PARTY_PREVIEW_SPAN / (activeCount + 1)) * (displayIndex + 1) - PARTY_PREVIEW_X_OFFSET;
            switch (*(u16 *)(actor + 0x8e)) {
            case 1:
                *(u32 *)(actor + 4) += 0xc;
                break;
            case 21: 
                *(u32 *)(actor + 4) += 0x10;
                break;
            case 31: case 32:
                *(u32 *)(actor + 4) += 0x10;
                break;
            case 61: 
                *(u32 *)(actor + 4) += 0x10;
                break;
            case 81: 
                *(u32 *)(actor + 4) += 0x10;
                break;
            case 91: 
                *(u32 *)(actor + 4) += 0x10;
                break;
            case 11:
                *(u32 *)(actor + 4) += 0x10;
                break;
            case 71:
                *(u32 *)(actor + 4) += 0x10;
                break;
            case 41:
                *(u32 *)(actor + 4) += 0x10;
                break;
            case 51:
                *(u32 *)(actor + 0) -= 2;
adjustPreviewY:
                *(u32 *)(actor + 4) += 0x10;
                break;
            }
            *(u32 *)(actor + PARTY_PREVIEW_ACTOR_SCALE) = previewScale;
            *(u8 *)(actor + PARTY_PREVIEW_ACTOR_FLAGS) |= 1;
            *(u16 *)(actor + PARTY_PREVIEW_ACTOR_ALPHA) = 0x1f;
            actor_set_anim_state(actor, 6, zero);
            unit = func_0202fb50(func_020bd490(1, (u8)partySlot), zero);
            *(u8 **)(actor + BATTLE_ACTOR_UNIT) = unit;
            *(u8 *)unit = zero;
            func_021167f0(*(u8 **)&data_02160a6c + PARTY_PREVIEW_LIST, actor);
            displayIndex++;
        }
    }
}

/* Create a party battle actor from the character's _User.csv record. */
void func_020d6f58(s32 characterId) {
    char path[32];
    void *userCsv;
    s32 fieldIndex, resourceCount, actorType, modelId, field1c0;
    u8 *actor;
    s32 zero = 0;
    if ((u32)characterId > 0 && (u32)characterId < 9) func_02005e80(path, data_021513dc);
    userCsv = func_021092d8(path);
    if (func_02092ab0(userCsv, characterId) != -1) {
        for (fieldIndex = 0; fieldIndex < 19; fieldIndex++) func_02092994(userCsv, zero);
        resourceCount = func_02092994(userCsv, zero);
        actorType = func_02092994(userCsv, zero);
        modelId = func_02092994(userCsv, zero);
        field1c0 = func_02092994(userCsv, zero);
        *(s32 *)((u8 *)&data_02160248 + 4) = zero;
        actor = func_020dce1c((u16)modelId, resourceCount << 5, zero);
        *(u16 *)(actor + 0x90) = *(u16 *)&data_02160248;
        *(s32 *)(actor + 0x1c0) = field1c0;
        *(u16 *)(actor + 0x92) = zero;
        *(s32 *)(actor + 0) = 0x1000;
        *(s32 *)(actor + 4) = 0x20000;
        *(s32 *)(actor + 8) = 0x1000;
        *(u16 *)((u8 *)&data_02160248 + 2) = actorType;
        *(s32 *)(actor + 0x78) = 0x8fc;
        func_020ddd5c(actor);
        actor_set_anim_state(actor, zero, zero);
        *(s32 *)(actor + 0x128) = func_020d413c();
        *(u8 **)((u8 *)&data_02160248 + 4) = actor;
    }
    if (userCsv) func_021093b0(userCsv);
}

