/* 9 functions from 0x020D7E7C to 0x020D8E5C (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_02160090;
extern u8 *data_02160110[];
extern void *func_020ddbcc(u32);
extern void func_02060408(void *);
extern void func_02093424(void *,s32);
extern void func_0202fad8(void *),func_02064c18(void *),func_02026e64(void *);
extern u8 *func_0202fb50(u32,s32);
extern void *func_02064be8(void),*func_02026e40(u32);
extern u8 *func_02065298(void *,s32,s32,s32,void *);
extern const char data_02151488[];
extern u8 *data_02160204;
extern const char data_021514b0[];
extern const char data_021514b4[];
extern u8 *data_02160a6c;
extern void func_02005e80(char *, const char *, s32, s32);
extern void *func_021092d8(char *);
extern void func_02109444(void *);
extern s32 func_02092994(void *, s32);
extern char *func_02092a40(void *, s32);
extern s32 func_02092a28(char *, const char *);
extern u32 func_020deaf0(void *, u8);
extern u8 *func_0202e548(u8);
extern void func_02022fb0(void *);
extern void func_02030878(void *, void *, void *, u32, u32, s32);
extern void func_0202c7d8(s8);
extern void func_02064c80(void *);
extern void func_0202e874(void *);
extern s32 func_02092a70(char *, s32);
extern u8 *func_020dce1c(u16, s32, s32);
extern void *func_020de160(void);
extern void func_020de190(void *, u16);
extern void func_020ddd5c(void *);
extern void actor_set_anim_state(void *, s32, s32);
extern void *func_020d413c(void);
extern void *func_02026548(void);
extern void func_021093b0(void *);


#include "battle_pending_lists.h"
typedef BattlePendingLists UnkNode_020d60248;
typedef BattlePendingListOwner UnkStruct_020d60248;

extern UnkStruct_020d60248 data_02160248;
extern u32 data_02155c3c;
extern s32 data_02162814;
extern s32 data_02162884;
extern u8 *data_02160260;
extern u8 *data_02160244;

#pragma push
#pragma opt_loop_invariants off
void func_020d7e7c(s32 arg0, s32 arg1) {
    char buf[0x40];
    u8 **list_head;
    u8 *node;
    s32 idx;
    s32 skill_id;
    u8 *skill_tmp;
    u32 pos_mask;

    func_02005e80(buf, data_02151488, arg0, arg1);
    idx = 0;
    list_head = *(u8 ***)(data_02160204 + 0x6c);
    node = *list_head;
    while (node != NULL) {
        if (*(s8 *)(node + 0x10) == 1) {
            void *fp = func_021092d8(buf);
            s32 i;
            for (i = 0; i <= 0x200; i++) {
                if (*(u16 *)(node + 2) != i) {
                    func_02109444(fp);
                } else if (*(u16 *)(node + 2) == i) {
                    break;
                }
            }
            if (i != 0x200) {
                s32 id = 0;
                char *tok;
                func_02092994(fp, 0);
                func_02092994(fp, 0);
                tok = func_02092a40(fp, 0);
                if (tok != NULL) {
                    if (func_02092a28(tok, data_021514b0) != 0) {
                        u8 *actor;
                        u8 *skill_obj;
                        s32 pos;
                        u8 *cell;
                        u16 cell_idx;
                        u32 mask;
                        s32 unit_id;
                        pos = func_02092994(fp, 0);
                        unit_id = func_02092994(fp, 0);
                        skill_id = func_02092994(fp, 0);
                        actor = NULL;
                        skill_tmp = NULL;
                        skill_obj = NULL;
                        if (skill_id != 0) {
                            skill_tmp = func_02065298(NULL, (u16)skill_id, 0xb, 0, NULL);
                        }
                        pos_mask = 1 << pos;
                        mask = ((u32 (*)(void *,u8,s32))func_020deaf0)(skill_tmp, (u8)pos, 1);
                        for (cell_idx = 0; cell_idx < 9; cell_idx++) {
                            if (mask & (1 << cell_idx)) {
                                cell = func_0202e548((u8)cell_idx);
                                if (cell[0x1c] == 0) {
                                    if (unit_id != 0) {
                                        actor = (u8 *)func_0210c594(0x1c8, data_02155c3c);
                                        *(u8 **)(actor + 0x118) = func_0202fb50(unit_id, 0);
                                    }
                                    if (skill_id != 0) {
                                        skill_obj = func_02065298(NULL, (u16)skill_id, 0xb, 0, NULL);
                                    }
                                    func_02022fb0(**(void ***)(skill_obj + 0x2c));
                                    cell[0x30] |= 3;
                                    func_02030878(actor, skill_obj, cell, mask, pos_mask, 0);
                                }
                                func_0202c7d8((s8)cell_idx);
                            }
                        }
                        func_02064c80(skill_tmp);
                    } else if (func_02092a28(tok, data_021514b4) != 0) {
                        u8 *skill_obj;
                        s32 target_id;
                        s32 pos;
                        u8 *cell;
                        u16 cell_idx;
                        u32 mask;
                        s32 skill_id2;
                        void *actor;
                        target_id = func_02092994(fp, 0);
                        pos = func_02092994(fp, 0);
                        skill_id2 = func_02092994(fp, 0);
                        skill_tmp = NULL;
                        skill_obj = NULL;
                        actor = func_020ddbcc((u16)target_id);
                        if (actor != NULL) {
                            s8 pos8 = (s8)pos;
                            if (skill_id2 != 0) {
                                skill_tmp = func_02065298(NULL, (u16)skill_id2, 0xb, 0, NULL);
                            }
                            pos_mask = 1 << pos8;
                            mask = ((u32 (*)(void *,u8,s32))func_020deaf0)(skill_tmp, (u8)pos8, 1);
                            for (cell_idx = 0; cell_idx < 9; cell_idx++) {
                                if (mask & (1 << cell_idx)) {
                                    cell = func_0202e548((u8)cell_idx);
                                    if (cell[0x1c] == 0) {
                                        func_0202e874(cell);
                                        if (skill_id2 != 0) {
                                            skill_obj = func_02065298(NULL, (u16)skill_id2, 0xb, 0, NULL);
                                        }
                                        func_02022fb0(**(void ***)(skill_obj + 0x2c));
                                        cell[0x30] |= 2;
                                        func_02030878(actor, skill_obj, cell, mask, pos_mask, 0);
                                    }
                                    func_0202c7d8((s8)cell_idx);
                                }
                            }
                            func_02064c80(skill_tmp);
                        }
                    } else {
                        id = func_02092a70(tok, 0);
                    }
                }
                if (id >= 0x65) {
                    u8 *actor;
                    u8 *unit;
                    s32 ai_id = func_02092994(fp, 0);
                    void *disp;
                    u16 model_id;
                    func_02092994(fp, 0);
                    unit = func_0202fb50(id, 0);
                    unit[0] = 1;
                    actor = func_020dce1c(*(u16 *)(unit + 0x4c), 0, 0);
                    *(u16 *)(actor + 0x92) = 0;
                    *(u32 *)(actor + 0x0) = 0x1000;
                    *(u32 *)(actor + 0x4) = 0x20000;
                    *(u32 *)(actor + 0x8) = 0x1000;
                    *(u16 *)(actor + 0x8c) = (u16)id;
                    *(u16 *)(actor + 0x90) = (u16)(node[0] + 0x65);
                    actor[0x1a0] = node[0];
                    *(u8 **)(actor + 0x118) = unit;
                    *(u32 *)(actor + 0x78) = 0x640;
                    disp = func_020de160();
                    *(void **)(actor + 0x1a4) = disp;
                    func_020de190(disp, *(u16 *)(actor + 0x8e));
                    func_020ddd5c(actor);
                    actor_set_anim_state(actor, 0, 0);
                    model_id = *(u16 *)(actor + 0x8e);
                    if (model_id < 0x320 || model_id > 0x383) {
                        s32 *p = **(s32 ***)(actor + 0x108);
                        *p += (idx % 4) * 8;
                    }
                    *(void **)(actor + 0x128) = func_020d413c();
                    *(void **)(actor + 0x11c) = func_02064be8();
                    if (*(u16 *)(unit + 0x40) != 0) {
                        u8 *item = func_02065298(*(void **)(actor + 0x11c), *(u16 *)(unit + 0x40), 0xb, 0, unit);
                        item[1] = 0xb;
                    }
                    if (*(u16 *)(unit + 0x42) != 0) {
                        u8 *item = func_02065298(*(void **)(actor + 0x11c), *(u16 *)(unit + 0x42), 0xb, 0, unit);
                        item[1] = 0xc;
                    }
                    if (*(u16 *)(unit + 0x44) != 0) {
                        u8 *item = func_02065298(*(void **)(actor + 0x11c), *(u16 *)(unit + 0x44), 0xb, 0, unit);
                        item[1] = 0xd;
                    }
                    if (*(u16 *)(unit + 0x46) != 0) {
                        u8 *item = func_02065298(*(void **)(actor + 0x11c), *(u16 *)(unit + 0x46), 0xb, 0, unit);
                        item[1] = 0xe;
                    }
                    if (*(u16 *)(unit + 0x48) != 0) {
                        u8 *item = func_02065298(*(void **)(actor + 0x11c), *(u16 *)(unit + 0x48), 0xb, 0, unit);
                        item[1] = 0xf;
                    }
                    if (*(u16 *)(unit + 0x4a) != 0) {
                        u8 *item = func_02065298(*(void **)(actor + 0x11c), *(u16 *)(unit + 0x4a), 0xb, 0, unit);
                        item[1] = 0x10;
                    }
                    *(void **)(actor + 0x12c) = func_02026e40((u16)ai_id);
                    *(void **)(actor + 0x124) = func_02026548();
                    func_021167f0(data_02160a6c + 0xb8, actor);
                }
            }
            if (fp != NULL) {
                func_021093b0(fp);
            }
        }
        node = *(u8 **)(node + 0xc);
        idx++;
    }

    node = *list_head;
    while (node != NULL) {
        u8 *next = *(u8 **)(node + 0xc);
        if (node[0] == 0x63) {
            linked_list_remove(list_head, node);
            if (node != NULL) {
                func_0210c5dc(node);
            }
        }
        node = next;
    }
}
#pragma pop
/* Allocate and initialize the pending affinity and drop record lists once. */
void func_020d850c(void) {
    BattlePendingListOwner *owner = &data_02160248;
    if (owner->unk08 != NULL) {
        return;
    }
    owner->unk08 = func_0210c594(BATTLE_PENDING_LISTS_SIZE, data_02155c3c);
    func_021167ac(owner->unk08, BATTLE_AFFINITY_LINK_OFFSET);
    func_021167ac((u8 *)owner->unk08 + BATTLE_PENDING_DROP_LIST, BATTLE_DROP_LINK_OFFSET);
}

/* Free both pending battle record lists and their shared list container. */
void func_020d8558(void) {
    while (data_02160248.unk08->unk00 != NULL) {
        void *sixValueRecord = data_02160248.unk08->unk00;
        linked_list_remove(&data_02160248.unk08->unk00, sixValueRecord);
        if (sixValueRecord != NULL) {
            func_0210c5dc(sixValueRecord);
        }
    }
    while (data_02160248.unk08->unk0c != NULL) {
        void *fourValueRecord = data_02160248.unk08->unk0c;
        linked_list_remove(&data_02160248.unk08->unk0c, fourValueRecord);
        if (fourValueRecord != NULL) {
            func_0210c5dc(fourValueRecord);
        }
    }
    if (data_02160248.unk08 != NULL) {
        func_0210c5dc(data_02160248.unk08);
        data_02160248.unk08 = NULL;
    }
}

/* Copy a unit's paired affinity values into an owned pending battle record. */
void func_020d85f4(u16 *affinityValues) {
    u16 *record = func_0210c594(BATTLE_AFFINITY_RECORD_SIZE, data_02155c3c);
    u16 index;
    for (index = 0; index < BATTLE_AFFINITY_VALUE_COUNT; index++) {
        record[index] = affinityValues[index];
        record[index + BATTLE_AFFINITY_VALUE_COUNT] = affinityValues[index + BATTLE_AFFINITY_VALUE_COUNT];
    }
    func_021167f0(data_02160248.unk08, record);
}

/* Copy a unit's drop values into an owned record and append it to the pending list. */
u16 *func_020d865c(u16 *dropValues) {
    u16 *record = func_0210c594(BATTLE_DROP_RECORD_SIZE, data_02155c3c);
    u16 index;
    for (index = 0; index < BATTLE_DROP_VALUE_COUNT; index++) {
        record[index] = dropValues[index];
        record[index + BATTLE_DROP_VALUE_COUNT] = dropValues[index + BATTLE_DROP_VALUE_COUNT];
    }
    func_021167f0(&data_02160248.unk08->unk0c, record);
    return record;
}

#pragma push
#pragma opt_common_subs off
/* Advance actors 60005-60007 through their scripted battle forms, rebuilding unit data, tricks, and queues. */
void func_020d86d0(void) {
    u8 *battleState;
    u8 *actor;
    s32 foundPhaseActor = 0;
    s32 phaseActorId;
    u8 *battleContext;
    u8 *queueEntry;

    battleContext = data_02160244;
    battleState = *(u8 **)battleContext;
    actor = func_020ddbcc(0xea67);
    if (actor != 0) {
        *(u16 *)(battleContext + 0x112) = 0;
        *(u16 *)(battleContext + 0x114) = 0;
        func_020d91bc(6);
        func_020d9e7c();
        queueEntry = *(u8 **)(data_02160090 + 8);
        while (queueEntry != 0) {
            if (*(u8 **)(queueEntry + 0x14) != 0) {
                func_02093424(*(void **)(*(u8 **)(queueEntry + 0x14) + 8), 0);
            }
            queueEntry = *(u8 **)(queueEntry + 0x1c);
        }
        battleContext[0xe8] = 1;
        func_02060408(actor);
        func_020d0a40(0x1c);
        return;
    }

    actor = func_020ddbcc(0xea65);
    if (actor != 0) {
        func_02060408(actor);
        phaseActorId = 0xea65;
        foundPhaseActor = 1;
    } else {
        actor = func_020ddbcc(0xea66);
        if (actor != 0) {
            func_02060408(actor);
            phaseActorId = 0xea66;
            foundPhaseActor = 1;
        }
    }

    if (!foundPhaseActor) {
        return;
    }

    actor = func_020ddbcc((u16)phaseActorId);
    *(u32 *)(actor + BATTLE_ACTOR_FLAGS) &= ~0x10000;
    if (*(void **)(actor + BATTLE_ACTOR_UNIT) != 0) {
        func_0202fad8(*(void **)(actor + BATTLE_ACTOR_UNIT));
        *(void **)(actor + BATTLE_ACTOR_UNIT) = 0;
    }
    if (*(void **)(actor + BATTLE_ACTOR_TRICKS) != 0) {
        func_02064c18(*(void **)(actor + BATTLE_ACTOR_TRICKS));
        *(void **)(actor + BATTLE_ACTOR_TRICKS) = 0;
    }
    if (*(void **)(actor + BATTLE_ACTOR_SCRIPT) != 0) {
        func_02026e64(*(void **)(actor + BATTLE_ACTOR_SCRIPT));
        *(void **)(actor + BATTLE_ACTOR_SCRIPT) = 0;
    }

    *(u16 *)(actor + BATTLE_ACTOR_UNIT_ID) = (u16)(phaseActorId + 1);
    *(u8 **)(actor + BATTLE_ACTOR_UNIT) = func_0202fb50((u16)(phaseActorId + 1), 1);
    **(u8 **)(actor + BATTLE_ACTOR_UNIT) = 1;
    *(void **)(actor + BATTLE_ACTOR_TRICKS) = func_02064be8();

    {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        s32 trickId = *(u16 *)(unit + 0x40);
        if (trickId != 0) {
            u8 *trick = func_02065298(*(void **)(actor + BATTLE_ACTOR_TRICKS), trickId, 0xb, 0, unit);
            trick[1] = 0xb;
        }
    }
    {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        s32 trickId = *(u16 *)(unit + 0x42);
        if (trickId != 0) {
            u8 *trick = func_02065298(*(void **)(actor + BATTLE_ACTOR_TRICKS), trickId, 0xb, 0, unit);
            trick[1] = 0xc;
        }
    }
    {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        s32 trickId = *(u16 *)(unit + 0x44);
        if (trickId != 0) {
            u8 *trick = func_02065298(*(void **)(actor + BATTLE_ACTOR_TRICKS), trickId, 0xb, 0, unit);
            trick[1] = 0xd;
        }
    }
    {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        s32 trickId = *(u16 *)(unit + 0x46);
        if (trickId != 0) {
            u8 *trick = func_02065298(*(void **)(actor + BATTLE_ACTOR_TRICKS), trickId, 0xb, 0, unit);
            trick[1] = 0xe;
        }
    }
    {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        s32 trickId = *(u16 *)(unit + 0x48);
        if (trickId != 0) {
            u8 *trick = func_02065298(*(void **)(actor + BATTLE_ACTOR_TRICKS), trickId, 0xb, 0, unit);
            trick[1] = 0xf;
        }
    }
    {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        s32 trickId = *(u16 *)(unit + 0x4a);
        if (trickId != 0) {
            u8 *trick = func_02065298(*(void **)(actor + BATTLE_ACTOR_TRICKS), trickId, 0xb, 0, unit);
            trick[1] = 0x10;
        }
    }

    *(void **)(actor + BATTLE_ACTOR_SCRIPT) = func_02026e40((u16)(phaseActorId + 1));
    queueEntry = *(u8 **)(data_02160090 + 0x14);
    while (queueEntry != 0) {
        u8 *nextEntry = *(u8 **)(queueEntry + 0x24);
        linked_list_remove(data_02160090 + 0x14, queueEntry);
        queueEntry = nextEntry;
    }

    func_02033060();
    func_02032de8();
    func_02033010();
    func_02032f34();
    *(u16 *)data_02160090 = 0;
    func_020327b4();
    func_0202b754();
    func_02094bf4();
    *(u16 *)(battleState + 8) = 0;
    func_020df9c8(0);

    queueEntry = *(u8 **)(data_02160090 + 8);
    while (queueEntry != 0) {
        if (*(u8 **)(queueEntry + 0x14) != 0) {
            func_02093424(*(void **)(*(u8 **)(queueEntry + 0x14) + 8), 0);
        }
        queueEntry = *(u8 **)(queueEntry + 0x1c);
    }

    if (phaseActorId == 0xea65) {
        *(u16 *)(battleContext + 0x116) = 0xea66;
    } else if (phaseActorId == 0xea66) {
        *(u16 *)(battleContext + 0x116) = 0xea67;
    }
    func_020d0a40(0x1a);
    *(u16 *)(battleContext + 0x112) = 0;
    *(u16 *)(battleContext + 0x114) = 0;
    *(u16 *)(battleContext + 0x118) = 0;
    battleContext[0xe8] = 1;
    *(u16 *)(data_02160110[0] + 0x72) &= 0xf7ff;
}
#pragma pop
void *func_020ddbcc(u32);
void func_020d8a5c(void) {
    /* Pulse the selected actor and advance actors EA66/EA67 toward their sequence endpoints. */
    u8 *battle = data_02160244;
    u8 *actor;
    s32 frame;
    if (!(*(u16 *)(battle + BATTLE_PULSE_FLAGS) & BATTLE_PULSE_INITIALIZED)) {
        *(u16 *)(battle + BATTLE_PULSE_TIMER) = 0;
        func_020d91bc(6);
        func_020d9e7c();
        *(u16 *)(battle + BATTLE_PULSE_FLAGS) |= BATTLE_PULSE_INITIALIZED;
    }
    actor = func_020ddbcc(*(u16 *)(battle + BATTLE_PULSE_ACTOR_ID));
    func_020d907c();
    func_020d9090();
    ++*(s16 *)(battle + BATTLE_PULSE_TIMER);
    frame = *(volatile s16 *)(battle + BATTLE_PULSE_TIMER);
    if ((u32)frame < 30) return;
    if (frame >= 30 && frame <= 90) {
        if (frame % 7 == 0) func_0210d27c(0x91);
        *(u32 *)(actor + ACTOR_FLAGS_OFFSET) |= BATTLE_PULSE_ACTOR_FLAG;
        if (!(*(u16 *)(battle + BATTLE_PULSE_FLAGS) & BATTLE_PULSE_DECREASING)) {
            if (++data_02162814 > 16) {
                data_02162814 = 16;
                *(u16 *)(battle + BATTLE_PULSE_FLAGS) |= BATTLE_PULSE_DECREASING;
            }
        } else {
            if (--data_02162814 < 0) {
                data_02162814 = 0;
                *(u16 *)(battle + BATTLE_PULSE_FLAGS) &= 0xfffd;
            }
        }
        if (*(u16 *)(battle + BATTLE_PULSE_ACTOR_ID) == 0xea66) {
            ++*(u16 *)(battle + BATTLE_PULSE_MOVE_TIMER);
            *(s32 *)(actor + BATTLE_PULSE_ACTOR_OFFSET_70) = *(volatile u16 *)(battle + BATTLE_PULSE_MOVE_TIMER) / 2 - 110;
            if (*(s32 *)(actor + BATTLE_PULSE_ACTOR_OFFSET_70) > -60) {
                *(s32 *)(actor + BATTLE_PULSE_ACTOR_OFFSET_70) = -60;
                func_020d0a40(27);
            }
        } else if (*(u16 *)(battle + BATTLE_PULSE_ACTOR_ID) == 0xea67) {
            ++*(u16 *)(battle + BATTLE_PULSE_MOVE_TIMER);
            *(s32 *)(actor + BATTLE_PULSE_ACTOR_OFFSET_70) = *(volatile u16 *)(battle + BATTLE_PULSE_MOVE_TIMER) / 2 - 60;
            if (*(s32 *)(actor + BATTLE_PULSE_ACTOR_OFFSET_70) > 60) {
                *(s32 *)(actor + BATTLE_PULSE_ACTOR_OFFSET_70) = 60;
                func_020d0a40(27);
            }
        }
    } else {
        *(s16 *)(battle + BATTLE_PULSE_TIMER) = 30;
    }
}

/* Fade the screen brightness back to neutral, clear the battle flag, and resume state 3. */
s32 func_020d8c30(void) {
    s32 brightness = --data_02162814;
    if (brightness >= 0) {
        return brightness;
    }
    data_02162814 = 0;
    data_02160244[0xe8] = 0;
    return func_020d0a40(3);
}

/* Shake the camera and pulse brightness, then fade both screens to white and advance battle flow. */
void func_020d8c70(void) {
    u8 *battle = data_02160244;
    u8 *actor = func_020ddbcc(*(u16 *)(battle + BATTLE_FLASH_ACTOR_ID));
    s32 frame;
    func_020d907c();
    func_020d9090();
    if (!(*(u16 *)(battle + BATTLE_FLASH_FLAGS) & 1)) {
        *(u16 *)(battle + BATTLE_FLASH_FRAME) = 0;
        func_020d9d10(3, 0, 5);
        *(u32 *)(actor + 0x80) |= 0x80;
        *(u16 *)(battle + BATTLE_FLASH_FLAGS) |= 1;
    }
    if (*(s16 *)(battle + BATTLE_FLASH_FRAME) == 90) func_0210d27c(0x92);
    else if (*(s16 *)(battle + BATTLE_FLASH_FRAME) == 105) func_0210d27c(0x92);
    else if (*(s16 *)(battle + BATTLE_FLASH_FRAME) == 120) func_0210d27c(0x93);
    ++*(s16 *)(battle + BATTLE_FLASH_FRAME);
    frame = *(volatile s16 *)(battle + BATTLE_FLASH_FRAME);
    if (frame < BATTLE_FLASH_FINAL_FRAME) {
        if (frame % 7 == 0 && frame < 60) func_0210d27c(0x91);
        if (!(*(u16 *)(battle + BATTLE_FLASH_FLAGS) & 2)) {
            if (++data_02162814 > 16) {
                data_02162814 = 16;
                *(u16 *)(battle + BATTLE_FLASH_FLAGS) |= 2;
            }
        } else {
            if (--data_02162814 < 0) {
                data_02162814 = 0;
                *(u16 *)(battle + BATTLE_FLASH_FLAGS) &= 0xfffd;
            }
        }
    } else {
        if (++data_02162884 > 16) data_02162884 = 16;
        if (++data_02162814 > 16) data_02162814 = 16;
        if (data_02162814 == 16 && data_02162884 == 16) {
            *(u16 *)(*(u8 **)battle + 2) = 14;
            func_020d0a40(13);
            data_02160260[0x94] = 1;
            *(u32 *)(data_02160260 + 0x60) |= 0x20;
        }
    }
}

