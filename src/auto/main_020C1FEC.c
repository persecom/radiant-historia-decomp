/* 19 functions from 0x020C1FEC to 0x020C2E80 (main), found by ds-decomp. */
#include "common.h"
extern void func_020c32e8(void *,s16,u8);
extern void func_020c30b4(u8,u8);
void *func_020c2a98(u8,u32);
void *func_020c2adc(u8);
void *func_020c2b20(u8);

extern u32 data_02155c3c;
extern u32 gLcgState[3];

extern u8 *func_0210c594(u32,u32);
extern s32 func_020330b8(void *);
extern s32 func_02064cb8(void *,s32);
extern s32 func_02032294(void *);

extern u8 *data_02160090;
extern u8 *data_02160a6c;
extern u8 *data_02160244;
extern void func_020dde88(u8 *);
extern s32 func_020dda2c(s32);
extern s32 func_020c09b0(u8 *, s32, s32);
extern void func_020c0a58(u8 *);
extern s32 func_020c0954(u8 *);

extern u8 *func_020c2584(u8 *, u32);
extern u8 *func_020ddb90(u16);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void func_020c27b4(u8, s8, u32);
extern void func_021167f0(u8 *, u8 *);
extern void func_02108ffc(void);

void func_020c2734(u8 arg0, s8 arg1, u32 arg2);
#pragma push
#pragma optimization_level 3
/* Per-frame field-object update: run trigger logic, attach children to parents, fire interact events. */
void update_field_objects(void) {
    int zero = 0, one = 1;
    u8 *obj, *parent = NULL, *trigger;
    if (data_02160a6c == NULL || (obj = *(u8 **)(data_02160a6c + 0xa0)) == NULL) return;
    do {
        int type_id;
        func_020dde88(obj);
        type_id = *(u16 *)(obj + 0x8e);
        switch (type_id) {
        case 1031:
            if (obj[0x104] == 18) {
                parent = (u8 *)func_020dda2c(*(u16 *)(obj + 0x90) - 150);
                if (parent) {
                    *(s32 *)(obj) = *(s32 *)parent;
                    *(s32 *)(obj + 4) = *(s32 *)(parent + 4);
                    *(s32 *)(obj + 8) = *(s32 *)(parent + 8);
                }
            } else if (obj[0x104] != 14 && obj[0x104] != 13 && obj[0x104] != 12) {
                func_020c0954(obj);
            }
            break;
        case 1081:
            if (obj[0x104] != 14 && obj[0x104] != 13 && obj[0x104] != 12) {
                func_020c0954(obj);
            }
            break;
        case 1092:
            if (obj[0x104] == 12 || obj[0x104] == 13 || obj[0x104] == 14) break;
            if (obj[0x104] >= 9 && obj[0x104] <= 17) {
                trigger = *(u8 **)(obj + 0x19c);
                if (trigger && (*(u16 *)(trigger + 2) & 1) && func_020c09b0(obj, 5, 5)) {
                    *(u16 *)trigger = one;
                    obj[0xa5] = one;
                    if (*(s16 *)(trigger + 14)) {
                        func_0210d27c(*(s16 *)(trigger + 14));
                        *(s16 *)(trigger + 14) = zero;
                    }
                    func_020c0a58(obj);
                }
            }
            break;
        case 1931:
            if (obj[0x104] <= 17) {
                trigger = *(u8 **)(obj + 0x19c);
                if (trigger) {
                    int value = func_020c0954(obj);
                    if (value == *(s16 *)(trigger + 12)) {
                        if (*(s16 *)(trigger + 14)) {
                            func_0210d27c(*(s16 *)(trigger + 14));
                            *(s16 *)(trigger + 14) = zero;
                        }
                        *(u16 *)trigger = one;
                        func_020c0a58(obj);
                    } else if (value == -1) {
                        if (*(u16 *)trigger != 1) func_020c0a58(obj);
                        obj[0xa5] = one;
                    }
                }
            }
            break;
        case 1091:
        case 3002: case 3003: case 3004: case 3005: case 3006:
        case 3009: case 3010: case 3011: case 3012: case 3013:
        case 4082:
            break;
        default:
            if (obj[0x104] >= 9 && obj[0x104] <= 17) {
                trigger = *(u8 **)(obj + 0x19c);
                if (trigger && (*(u16 *)(trigger + 2) & 1) && func_020c09b0(obj, 5, 5)) {
                    if (*(s16 *)(trigger + 14)) {
                        func_0210d27c(*(s16 *)(trigger + 14));
                        *(s16 *)(trigger + 14) = zero;
                    }
                    *(u16 *)trigger = one;
                    obj[0xa5] = one;
                    func_020c0a58(obj);
                }
            }
            if (obj[0x104] <= 8) func_020c0954(obj);
            if (obj[0x104] >= 22 && obj[0x104] <= 24) {
                trigger = *(u8 **)(obj + 0x19c);
                if (trigger) {
                    int value = func_020c0954(obj);
                    if (value == *(s16 *)(trigger + 12)) {
                        if (*(s16 *)(trigger + 14)) {
                            func_0210d27c(*(s16 *)(trigger + 14));
                            *(s16 *)(trigger + 14) = zero;
                        }
                        *(u16 *)trigger = one;
                        func_020c0a58(obj);
                    } else if (value == -1) {
                        if (*(u16 *)trigger != 1) func_020c0a58(obj);
                        obj[0xa5] = one;
                    }
                }
            }
            if (obj[0x104] >= 25 && obj[0x104] <= 31) func_020c0954(obj);
            break;
        }
        switch (*(u16 *)(obj + 0x8e)) {
        case 1091:
            break;
        case 1121:
            break;
        case 3002: case 3003: case 3004: case 3005: case 3006: case 3007:
        case 3008: case 3009: case 3010: case 3011: case 3012: case 3013:
            if (*(u16 *)(obj + 0x90) >= 400 && *(u16 *)(obj + 0x90) <= 405)
                parent = (u8 *)func_020dda2c(*(u16 *)(obj + 0x90) - 400);
            else if (*(u16 *)(obj + 0x90) >= 410 && *(u16 *)(obj + 0x90) <= 428)
                parent = (u8 *)func_020dda2c(*(u16 *)(obj + 0x90) - 309);
            if (parent) {
                if (data_02160244[0x10c] == 0) *(u32 *)(obj + 0x80) |= 2;
                if (parent[0x104] != 0 && parent[0x104] != 13 && parent[0x104] != 7) *(u32 *)(obj + 0x80) &= ~2;
                if (*(u32 *)(obj + 0x80) & 0x2000) *(u32 *)(obj + 0x80) &= ~2;
                {
                    s32 *v = *(s32 **)(parent + 0x1a4);
                    if (v) {
                        *(s32 *)obj = *(s32 *)(parent + 0xfc) - (v[0] * *(s32 *)(obj + 0x54)) / 4096;
                        *(s32 *)(obj + 4) = *(s32 *)(parent + 0x100) - (v[1] * *(s32 *)(obj + 0x54)) / 4096;
                    }
                }
            } else {
                obj[0xa5] = one;
            }
            break;
        }
        obj = *(u8 **)(obj + 0x154);
    } while (obj);
}
#pragma pop
/* Allocate a battle order entry and initialize its actor, speed and random speed bonus. */
u8 *func_020c2584(u8 *actor, u32 suppressSpeedJitter) {
    u8 *entry; s32 actionNode = 0; s16 speedSum;
    entry = func_0210c594(BATTLE_ORDER_ENTRY_SIZE, data_02155c3c);
    *(u8 **)(entry + BATTLE_ORDER_OBJECT) = actor;
    entry[BATTLE_ORDER_RANK] = 255; entry[BATTLE_ORDER_GROUP] = 0; entry[BATTLE_ORDER_TIE_BREAK] = 0; entry[BATTLE_ORDER_NEEDS_NORMALIZATION] = 1;
    if (suppressSpeedJitter == 0) {
        u32 seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
        u16 randomBonus = ((seed >> 16) * 3) >> 16;
        gLcgState[0] = seed;
        *(s16 *)(entry + BATTLE_ORDER_SPEED_JITTER) = randomBonus + 1;
    }
    entry[2] = 1;
    if (*(s32 *)(*(u8 **)(actor + 0x118) + 0x70) != 0) entry[2] = 0;
    if ((*(u8 **)(actor + 0x118))[0] == 0) actionNode = func_020330b8(actor);
    else if ((*(u8 **)(actor + 0x118))[0] == 1) actionNode = func_02064cb8(*(void **)(actor + 0x11c), 11);
    *(s32 *)(entry + 8) = actionNode;
    speedSum = *(s16 *)(entry + BATTLE_ORDER_SPEED_JITTER) + (*(s16 *)(*(u8 **)(actor + 0x118) + 0x18) + *(s16 *)(*(u8 **)(actor + 0x118) + 0xa6) + 1);
    *(s16 *)(entry + BATTLE_ORDER_SPEED) = func_02032294(actor) + speedSum;
    *(s16 *)(entry + BATTLE_ORDER_BASE_SPEED) = *(volatile s16 *)(entry + BATTLE_ORDER_SPEED);
    return entry;
}

void func_020c2694(void) {
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_AC);
    /* Add both battle actor lists to the existing actor count. */
    while (actor != NULL) {
        ((s8 *)data_02160090)[BATTLE_ACTOR_COUNT]++;
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC);
    }
    actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    while (actor != NULL) {
        ((s8 *)data_02160090)[BATTLE_ACTOR_COUNT]++;
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
    }
}

/* Append both actor lists to this battle-order group, starting the second list at tie-break 3. */
void func_020c2708(u8 groupId) {
    func_020c2734(groupId, 0, 0);
    func_020c27b4(groupId, 3, 0);
}

void func_020c2734(u8 groupId, s8 tieBreak, u32 suppressSpeedJitter) {
    /* Append order entries for actors whose unit state field 0x70 is nonzero. */
    u8 *actor = *(u8 **)(data_02160a6c + 0xac);
    while (actor != NULL) {
        if (*(u32 *)(*(u8 **)(actor + 0x118) + 0x70) != 0) {
            u8 *entry = func_020c2584(actor, suppressSpeedJitter);
            entry[BATTLE_ORDER_GROUP] = groupId;
            entry[BATTLE_ORDER_TIE_BREAK] = tieBreak;
            func_021167f0(data_02160090 + BATTLE_ORDER_ACTIVE_LIST, entry);
            tieBreak++;
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC);
    }
}

/* Append turn-order entries for every actor in the scene's B8 list. */
void func_020c27b4(u8 groupId, s8 tieBreak, u32 suppressSpeedJitter) {
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    while (actor != NULL) {
        u8 *entry = func_020c2584(actor, suppressSpeedJitter);
        entry[BATTLE_ORDER_GROUP] = groupId;
        entry[BATTLE_ORDER_TIE_BREAK] = tieBreak;
        func_021167f0(data_02160090 + BATTLE_ORDER_ACTIVE_LIST, entry);
        tieBreak++;
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
    }
}

void func_020c2824(u8 groupId, u8 tieBreak, u32 suppressSpeedJitter, u16 actorId) {
    /* Append a turn-order entry for the actor with the requested ID. */
    u8 *actor = func_020ddb90(actorId);
    if (actor != NULL) {
        u8 *entry = func_020c2584(actor, suppressSpeedJitter);
        entry[BATTLE_ORDER_GROUP] = groupId;
        entry[BATTLE_ORDER_TIE_BREAK] = tieBreak;
        func_021167f0(data_02160090 + BATTLE_ORDER_ACTIVE_LIST, entry);
    }
}

/* Rank a battle action group by speed, then randomly insert its bonus actions. */
void func_020c2870(u8 groupId) {
    s16 memberCount = 0, totalSpeed = 0, averageSpeed, index, rank;
    u8 *entry = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST), *nextEntry, *otherEntry;
    s32 zero = 0, clear = 0;
    while (entry) {
        if (entry[0] == groupId && !(*(u16 *)(entry + BATTLE_ORDER_FLAGS) & 1)) {
            totalSpeed += *(s16 *)(entry + BATTLE_ORDER_SPEED);
            memberCount++;
        }
        entry = *(u8 **)(entry + BATTLE_ORDER_NEXT);
    }
    averageSpeed = totalSpeed / memberCount;
    for (index = 0; index < 20; index++) {
        entry = func_020c2adc(groupId);
        if (entry) {
            void *actor = *(void **)(entry + BATTLE_ORDER_OBJECT);
            *(s16 *)(entry + BATTLE_ORDER_EXCESS_SPEED) =
                *(s16 *)(entry + BATTLE_ORDER_SPEED) - averageSpeed;
            if (*(volatile s16 *)(entry + BATTLE_ORDER_EXCESS_SPEED) < 0)
                *(s16 *)(entry + BATTLE_ORDER_EXCESS_SPEED) = zero;
            func_020c32e8(actor, *(s16 *)(entry + BATTLE_ORDER_EXCESS_SPEED), entry[0]);
            entry[BATTLE_ORDER_NEEDS_NORMALIZATION] = clear;
            *(s16 *)(entry + BATTLE_ORDER_EXCESS_SPEED) = clear;
        }
    }
    rank = 1;
rank_next:
    entry = func_020c2b20(groupId);
    if (entry) {
        entry[1] = rank;
        rank++;
        goto rank_next;
    }
    func_020c30b4(groupId, 254);
    entry = *(u8 **)(data_02160090 + BATTLE_ORDER_PENDING_LIST);
    while (entry) {
        s16 insertRank;
        u16 slotCount;
        u32 randomSlot, seed;
        nextEntry = *(u8 **)(entry + BATTLE_ORDER_NEXT);
        linked_list_remove(data_02160090 + BATTLE_ORDER_PENDING_LIST, entry);
        index = 0;
        otherEntry = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST);
        while (otherEntry) {
            if (otherEntry[0] == entry[0])
                index++;
            otherEntry = *(u8 **)(otherEntry + BATTLE_ORDER_NEXT);
        }
        slotCount = index + 1;
        seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
        gLcgState[0] = seed;
        if (slotCount)
            randomSlot = ((seed >> 16) * slotCount) >> 16;
        else
            randomSlot = seed >> 16;
        insertRank = (u16)randomSlot + 1;
        otherEntry = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST);
        while (otherEntry) {
            if (otherEntry[0] == entry[0] && otherEntry[1] >= insertRank)
                otherEntry[1]++;
            otherEntry = *(u8 **)(otherEntry + BATTLE_ORDER_NEXT);
        }
        entry[1] = insertRank;
        func_021167f0(data_02160090 + BATTLE_ORDER_ACTIVE_LIST, entry);
        entry = nextEntry;
    }
    for (rank = 1; rank < 10; rank++)
        func_020c2a98(groupId, rank);
}

/* Find the active turn-order entry with the requested group and rank. */
void *func_020c2a98(u8 groupId, u32 rank) {
    u8 *entry = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST);
    while (entry != NULL) {
        if (entry[BATTLE_ORDER_GROUP] == groupId && entry[BATTLE_ORDER_RANK] == rank) {
            return entry;
        }
        entry = *(u8 **)(entry + BATTLE_ORDER_NEXT);
    }
    return NULL;
}

/* Find the first group turn-order entry that still needs speed normalization. */
void *func_020c2adc(u8 groupId) {
    u8 *entry = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST);
    while (entry != NULL) {
        if (entry[BATTLE_ORDER_GROUP] == groupId && entry[BATTLE_ORDER_NEEDS_NORMALIZATION] == 1) {
            return entry;
        }
        entry = *(u8 **)(entry + BATTLE_ORDER_NEXT);
    }
    return NULL;
}

/* Pick an unassigned group action with highest score, breaking ties by lowest rank. */
void *func_020c2b20(u8 groupId) {
    u8 *action = *(u8 **)(data_02160090 + BATTLE_QUEUE_GROUP_LIST);
    u8 *bestAction = NULL;
    while (action != NULL) {
        if (action[0] == groupId && action[BATTLE_GROUP_ACTION_ASSIGNMENT] == BATTLE_GROUP_ACTION_UNASSIGNED) {
            if (bestAction == NULL) {
                bestAction = action;
            } else if (*(s16 *)(action + BATTLE_GROUP_ACTION_SCORE) == *(s16 *)(bestAction + BATTLE_GROUP_ACTION_SCORE)) {
                if (*(s8 *)(action + BATTLE_GROUP_ACTION_TIE_RANK) < *(s8 *)(bestAction + BATTLE_GROUP_ACTION_TIE_RANK)) {
                    bestAction = action;
                }
            } else if (*(s16 *)(action + BATTLE_GROUP_ACTION_SCORE) > *(s16 *)(bestAction + BATTLE_GROUP_ACTION_SCORE)) {
                bestAction = action;
            }
        }
        action = *(u8 **)(action + BATTLE_GROUP_ACTION_NEXT);
    }
    return bestAction;
}

void func_020c2b98(void) {
    /* Remove and free all active battle turn-order entries. */
    void *entry;
    while ((entry = *(void **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST)) != NULL) {
        linked_list_remove(data_02160090 + BATTLE_ORDER_ACTIVE_LIST, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
}

void func_020c2be4(void) {
    /* Remove and free every excess-speed battle turn-order entry. */
    void *entry;
    while ((entry = *(void **)(data_02160090 + BATTLE_ORDER_EXCESS_LIST)) != NULL) {
        linked_list_remove(data_02160090 + BATTLE_ORDER_EXCESS_LIST, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
}

void func_020c2c30(void) {
    /* Remove and free all pending bonus-action turn-order entries. */
    void *entry;
    while ((entry = *(void **)(data_02160090 + BATTLE_ORDER_PENDING_LIST)) != NULL) {
        linked_list_remove(data_02160090 + BATTLE_ORDER_PENDING_LIST, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
}

u8 func_020c2c7c(void) {
    /* Count distinct IDs in the active field-node list. */
    s16 distinctIds[FIELD_NODE_DISTINCT_CAPACITY] = {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
    u16 slot, usedSlots;
    u32 distinctCount = 0;
    u8 *node = *(u8 **)(data_02160090 + FIELD_NODE_LIST_HEAD);
    while (node) {
        u8 id = node[0]; s32 alreadySeen = 0;
        for (slot = 0; slot < FIELD_NODE_DISTINCT_CAPACITY; slot++) {
            if (id == distinctIds[slot]) { alreadySeen = 1; break; }
        }
        if (!alreadySeen) {
            distinctIds[distinctCount] = id; distinctCount = (u16)(distinctCount + 1);
            if (distinctCount > FIELD_NODE_DISTINCT_CAPACITY) break;
        }
        node = *(u8 **)(node + FIELD_NODE_NEXT);
    }
    usedSlots = 0;
    for (slot = 0; slot < FIELD_NODE_DISTINCT_CAPACITY; slot++) if (distinctIds[slot] != -1) usedSlots++;
    return usedSlots;
}

void *func_020c2d80(void) {
    return *(void **)(data_02160090 + 0x48);
}

/* Find the active turn-order entry with the requested byte-sized group and rank. */
void *func_020c2d94(u8 groupId, u8 rank) {
    u8 *entry = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST);
    while (entry != NULL) {
        if (entry[BATTLE_ORDER_GROUP] == groupId && entry[BATTLE_ORDER_RANK] == rank) {
            return entry;
        }
        entry = *(u8 **)(entry + BATTLE_ORDER_NEXT);
    }
    return NULL;
}

/* Scan field-entry keys until the requested ordinal is reached, periodically servicing audio. */
void func_020c2dd8(u16 entryOrdinal) {
    u16 groupId;
    u16 entryId;
    u16 entriesFound;
    s16 audioPollCounter;
    audioPollCounter = 0;
    groupId = 0;
    entriesFound = 0;
    entryId = 1;
    while (1) {
        if (++audioPollCounter > 50) {
            audioPollCounter = 0;
            func_02108ffc();
        }
        if (func_020c2d94((u8)groupId, (u8)entryId) != NULL) {
            if (entriesFound == entryOrdinal) return;
            entriesFound = (u16)(entriesFound + 1);
            entryId = (u16)(entryId + 1);
        } else {
            entryId = (u16)(entryId + 1);
            if (entryId > 30) {
                groupId = (u16)(groupId + 1);
                entryId = 1;
                if (groupId > 30) groupId = 0;
            }
        }
    }
}

