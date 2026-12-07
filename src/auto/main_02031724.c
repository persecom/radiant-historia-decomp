/* 18 functions from 0x02031724 to 0x02032488 (main), found by ds-decomp. */
#include "common.h"
#include "battle_bounds.h"
extern u8 *data_02160a74;
extern void func_0203218c(u8 *);
extern s32 func_02032f80(void *);
extern void func_02032efc(void);
extern void func_020952b4(void *);
extern u8 *func_02032c44(void);
extern void func_021167f0(void *,void *);
extern void func_02116844(void *,void *);
extern void func_02116894(void *,void *,void *);

extern void *data_0216008c;
extern void *data_02160090;
extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_021167ac(void *, s32);
extern void func_02031fcc(s32, s32);
extern void linked_list_remove(void *, void *);
extern void func_02033060(void);
extern void func_02032de8(void);
extern void func_02033010(void);
extern void func_02032f34(void);
extern void func_020c2b98(void);
extern void func_020c2be4(void);
extern void func_020c2c30(void);
extern void func_0210c5dc(void *);
extern u8 *func_02030698(void *, s32);
extern void func_020c2708(u8);
extern void func_020c2870(u8);
void func_0206e7a0(u8,void *,void *,u16);
void func_0206eb80(u16,u8,u8,void *,void *);
int func_0206ec3c(u16);
void func_0206ec84(u16);
void func_0206ed00(u16);
/* Per-frame update for battle skill VFX markers: spawn digits, animate descent, play landing FX, and tear down. */
void func_02031724(void) {
    u8 buf[24], buf2[24];
    u8 *node;
    int two = 2, zero = 0;
    switch (((u8 *)data_0216008c)[0x28]) {
    case 0:
        ((u8 *)data_0216008c)[0x28] = 1;
        return;
    case 1:
        node = *(u8 **)((u8 *)data_0216008c + 0x2c);
        while (node) {
            if (!(node[0x18] & 1)) {
                if (func_0206ec3c((u16)(node[8] + 0x834)))
                    func_0206ec84((u16)(node[8] + 0x834));
                *(s32 *)(buf) = zero;
                *(s32 *)(buf + 4) = -0x10000;
                *(s32 *)(buf + 8) = zero;
                *(u16 *)(buf + 14) = zero;
                buf[16] = zero;
                *(u16 *)(buf + 18) = zero;
                buf[20] = zero;
                buf[12] = 4;
                buf[20] = *(u16 *)(node + 0x20) % 10;
                func_0206eb80((u16)(node[8] + 0x834), 64, (u8)(*(u16 *)(node + 0x20) / 10), node, buf);
                node[0x18] |= 1;
                node[0x18] &= 0xfb;
            }
            if (node[0x18] & 2) {
                if (func_0206ec3c((u16)(node[8] + 0x834)))
                    func_0206ec84((u16)(node[8] + 0x834));
                node[0x18] &= 0xfd;
                node[0x18] &= 0xfb;
            }
            if (node[0x18] & 8) {
                *(s32 *)(buf) = zero;
                *(s32 *)(buf + 4) = -0x10000;
                *(s32 *)(buf + 8) = zero;
                *(u16 *)(buf + 14) = zero;
                buf[16] = zero;
                *(u16 *)(buf + 18) = zero;
                buf[20] = zero;
                buf[12] = 4;
                buf[20] = *(u16 *)(node + 0x20) % 10;
                func_0206eb80((u16)(node[8] + 0x834), 64, (u8)(*(u16 *)(node + 0x20) / 10), node, buf);
                node[0x18] &= 0xf7;
                node[0x18] &= 0xfb;
                node[0x18] |= 16;
            }
            if (node[0x18] & 16) {
                *(s32 *)(node + 0x10) -= 0x4000;
                if (*(s32 *)(node + 0x10) < 0x20000) {
                    switch (node[0x28]) {
                    case 1:
                    case 6:
                        buf[12] = two;
                        *(u16 *)(buf + 14) = zero;
                        buf[16] = zero;
                        *(u16 *)(buf + 18) = zero;
                        buf[20] = zero;
                        *(s32 *)buf = zero;
                        *(s32 *)(buf + 4) = -8192;
                        *(s32 *)(buf + 8) = zero;
                        func_0206e7a0(12, node + 12, buf, zero);
                        break;
                    case 2:
                    case 7:
                        buf[12] = two;
                        *(u16 *)(buf + 14) = zero;
                        buf[16] = zero;
                        *(u16 *)(buf + 18) = zero;
                        buf[20] = zero;
                        *(s32 *)buf = zero;
                        *(s32 *)(buf + 4) = -8192;
                        *(s32 *)(buf + 8) = zero;
                        func_0206e7a0(16, node + 12, buf, zero);
                        break;
                    case 3:
                    case 8:
                        buf[12] = two;
                        *(u16 *)(buf + 14) = zero;
                        buf[16] = zero;
                        *(u16 *)(buf + 18) = zero;
                        buf[20] = zero;
                        *(s32 *)buf = zero;
                        *(s32 *)(buf + 4) = -24576;
                        *(s32 *)(buf + 8) = zero;
                        func_0206e7a0(15, node + 12, buf, zero);
                        break;
                    case 4:
                        buf[12] = two;
                        *(u16 *)(buf + 14) = zero;
                        buf[16] = zero;
                        *(u16 *)(buf + 18) = zero;
                        buf[20] = two;
                        *(s32 *)buf = zero;
                        *(s32 *)(buf + 4) = -8192;
                        *(s32 *)(buf + 8) = zero;
                        func_0206e7a0(11, node + 12, buf, zero);
                        break;
                    case 5:
                        buf[12] = two;
                        *(u16 *)(buf + 14) = zero;
                        buf[16] = zero;
                        *(u16 *)(buf + 18) = zero;
                        buf[20] = 1;
                        *(s32 *)buf = zero;
                        *(s32 *)(buf + 4) = -24576;
                        *(s32 *)(buf + 8) = zero;
                        func_0206e7a0(57, node + 12, buf, zero);
                        break;
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                        buf[12] = two;
                        *(u16 *)(buf + 14) = zero;
                        buf[16] = zero;
                        *(u16 *)(buf + 18) = zero;
                        buf[20] = 1;
                        *(s32 *)buf = zero;
                        *(s32 *)(buf + 4) = 65536;
                        *(s32 *)(buf + 8) = zero;
                        func_0206e7a0(134, node + 12, buf, zero);
                        buf2[12] = two;
                        *(u16 *)(buf2 + 14) = zero;
                        buf2[16] = zero;
                        *(u16 *)(buf2 + 18) = zero;
                        buf2[20] = 1;
                        *(s32 *)buf2 = zero;
                        *(s32 *)(buf2 + 4) = zero;
                        *(s32 *)(buf2 + 8) = zero;
                        func_0206e7a0(134, node + 12, buf2, 1);
                        break;
                    case 0:
                        break;
                    }
                    node[0x18] |= 2;
                    node[0x18] &= 0xef;
                    if (func_0206ec3c((u16)(node[8] + 0x834))) {
                        func_0206ed00((u16)(node[8] + 0x834));
                        func_0206ec84((u16)(node[8] + 0x834));
                    }
                    (*(u8 **)(node + 0x24))[0x38] = node[0x28];
                }
            }
            node = *(u8 **)(node + 4);
        }
        return;
    case 2:
        node = *(u8 **)((u8 *)data_0216008c + 0x2c);
        while (node) {
            if (!(node[0x18] & 4)) {
                if (func_0206ec3c((u16)(node[8] + 0x834))) {
                    func_0206ed00((u16)(node[8] + 0x834));
                    func_0206ec84((u16)(node[8] + 0x834));
                }
                node[0x18] |= 4;
                node[0x18] &= 0xfe;
            }
            node = *(u8 **)(node + 4);
        }
        break;
    case 3:
        break;
    }
}

/* Find a battle value marker by its byte-sized ID. */
void *func_02031c24(u32 markerId) {
    void *marker = *(void **)((u8 *)data_0216008c + BATTLE_VALUE_MARKER_LIST);
    while (marker != NULL) {
        if (*(u8 *)((u8 *)marker + BATTLE_VALUE_MARKER_ID) == markerId) {
            return marker;
        }
        marker = *(void **)((u8 *)marker + BATTLE_VALUE_MARKER_NEXT);
    }
    return NULL;
}

void func_02031c60(void) {
}

/* Allocate the battle queue state once and initialize its intrusive lists. */
void func_02031c64(void) {
    if (data_02160090 != NULL) {
        return;
    }
    data_02160090 = func_0210c594(BATTLE_QUEUE_STATE_SIZE, data_02155c3c);
    func_021167ac((u8 *)data_02160090 + BATTLE_QUEUE_ACTION_LIST, BATTLE_QUEUE_ACTION_LINK);
    func_021167ac((u8 *)data_02160090 + BATTLE_QUEUE_SECONDARY_LIST, BATTLE_QUEUE_SECONDARY_LINK);
    func_021167ac((u8 *)data_02160090 + BATTLE_QUEUE_LIST_24, BATTLE_QUEUE_LINK_10);
    func_021167ac((u8 *)data_02160090 + BATTLE_QUEUE_LIST_30, BATTLE_QUEUE_LINK_08);
    func_021167ac((u8 *)data_02160090 + BATTLE_QUEUE_LIST_3C, BATTLE_QUEUE_LINK_08);
    func_021167ac((u8 *)data_02160090 + BATTLE_QUEUE_GROUP_LIST, BATTLE_QUEUE_SECONDARY_LINK);
    func_021167ac((u8 *)data_02160090 + BATTLE_QUEUE_LIST_54, BATTLE_QUEUE_SECONDARY_LINK);
    func_021167ac((u8 *)data_02160090 + BATTLE_QUEUE_LIST_60, BATTLE_QUEUE_LINK_08);
    func_021167ac((u8 *)data_02160090 + BATTLE_QUEUE_LIST_6C, BATTLE_QUEUE_SECONDARY_LINK);
}

void func_02031d2c(void) {
    /* Detach the current action batch, destroy all battle queues, and free their context. */
    void *actionEntry = *(void **)((u8 *)data_02160090 + BATTLE_SIDE_BATCH_LIST);
    while (actionEntry != NULL) {
        void *nextEntry = *(void **)((u8 *)actionEntry + BATTLE_SIDE_BATCH_NEXT);
        linked_list_remove((u8 *)data_02160090 + BATTLE_SIDE_BATCH_LIST, actionEntry);
        actionEntry = nextEntry;
    }
    func_02033060();
    func_02032de8();
    func_02033010();
    func_02032f34();
    func_020c2b98();
    func_020c2be4();
    func_020c2c30();
    if (data_02160090 != NULL) {
        func_0210c5dc(data_02160090);
        data_02160090 = NULL;
    }
}

/* Insert a battle request by ascending priority, breaking ties by the actor's order. */
u8 *func_02031da0(u8 *actor, s32 argument, u8 *request, s32 auxiliary, u16 priority) {
    u8 *entry = func_02032c44(); u8 *current;
    *(u8 **)(entry + BATTLE_INSERT_ACTOR) = actor;
    *(s32 *)(entry + BATTLE_INSERT_ARGUMENT) = argument;
    *(u8 **)(entry + BATTLE_INSERT_REQUEST) = request;
    *(u8 **)(entry + BATTLE_INSERT_SAVED_REQUEST) = request;
    *(s32 *)(entry + BATTLE_INSERT_SAVED_ARGUMENT) = argument;
    *(u8 **)(entry + BATTLE_INSERT_SAVED_ACTOR) = actor;
    *(u16 *)(entry + BATTLE_INSERT_PRIORITY) = priority;
    *(s32 *)(entry + BATTLE_INSERT_AUXILIARY) = auxiliary;
    if (request && request[BATTLE_INSERT_REQUEST_KIND] == 1) *(u16 *)(entry + BATTLE_INSERT_FLAGS) |= BATTLE_INSERT_SPECIAL_REQUEST;
    if (*(u16 *)data_02160090 == 0) {
        func_021167f0((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST, entry);
        *(u16 *)data_02160090 += 1;
    } else {
        current = *(u8 **)((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST);
        while (current) {
            if (priority == *(u16 *)(current + BATTLE_INSERT_PRIORITY)) {
                if ((*(u8 **)(actor + BATTLE_INSERT_UNIT_DATA))[BATTLE_INSERT_TIE_ORDER] < (*(u8 **)(*(u8 **)current + BATTLE_INSERT_UNIT_DATA))[BATTLE_INSERT_TIE_ORDER]) break;
            }
            if (priority < *(u16 *)(current + BATTLE_INSERT_PRIORITY)) break;
            current = *(u8 **)(current + BATTLE_INSERT_NEXT);
        }
        if (current == NULL) func_021167f0((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST, entry);
        else if (current == *(u8 ** volatile)((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST)) func_02116844((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST, entry);
        else func_02116894((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST, current, entry);
        *(u16 *)data_02160090 += 1;
    }
    return entry;
}

extern u8 *func_02032c44(void);
extern void func_021167f0(void *, void *);
extern void func_02116844(void *, void *);
extern void func_02116894(void *, void *, void *);
/* Insert a battle queue entry at the requested zero-based position, retaining its original request. */
u8 *func_02031ec8(s32 actorAddress, s32 argument, u8 *request, s32 auxiliary, u16 position) {
    u8 *entry = func_02032c44();
    u8 *current;
    u16 index;
    *(s32 *)(entry + BATTLE_INSERT_ACTOR) = actorAddress;
    *(s32 *)(entry + BATTLE_INSERT_ARGUMENT) = argument;
    *(u8 **)(entry + BATTLE_INSERT_REQUEST) = request;
    *(u8 **)(entry + BATTLE_INSERT_SAVED_REQUEST) = request;
    *(s32 *)(entry + BATTLE_INSERT_SAVED_ARGUMENT) = argument;
    *(s32 *)(entry + BATTLE_INSERT_SAVED_ACTOR) = actorAddress;
    *(u16 *)(entry + BATTLE_INSERT_PRIORITY) = position;
    *(s32 *)(entry + BATTLE_INSERT_AUXILIARY) = auxiliary;
    if (request != NULL) {
        if (request[BATTLE_INSERT_REQUEST_KIND] == 1) {
            *(u16 *)(entry + BATTLE_INSERT_FLAGS) |= BATTLE_INSERT_SPECIAL_REQUEST;
        }
    }
    current = *(u8 **)((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST);
    index = 0;
    while (current != NULL) {
        if (position == index) {
            break;
        }
        index++;
        current = *(u8 **)(current + BATTLE_INSERT_NEXT);
    }
    if (current == NULL) {
        func_021167f0((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST, entry);
    } else if (current == *(u8 ** volatile)((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST)) {
        func_02116844((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST, entry);
    } else {
        func_02116894((u8 *)data_02160090 + BATTLE_INSERT_QUEUE_LIST, current, entry);
    }
    *(u16 *)data_02160090 += 1;
    return entry;
}

void func_02031fbc(s32 arg0, s32 arg1, s32 arg2) {
    func_02031fcc(arg0, arg2);
}

/* Remove a battle queue entry and its links, disposing or marking its action according to removalMode. */
void func_02031fcc(s32 entryAddress, s32 removalMode) {
    u8 *entry=(u8 *)entryAddress;
    u8 *reference=*(u8 **)(data_02160a74+0x4c);
    while (reference) {
        u8 *nextReference=*(u8 **)(reference+0x10);
        if (*(u8 **)reference==entry) {
            linked_list_remove(data_02160a74+0x4c,reference);
            if (reference) func_0210c5dc(reference);
            break;
        }
        reference=nextReference;
    }
    func_0203218c(entry);
    if (removalMode==0) {
        u8 *action=*(u8 **)(entry+0x14);
        if (action) {
            if (func_02032f80(action)) func_02032efc();
            func_020952b4(action);
        }
    } else if (removalMode==1) {
        u8 *action=*(u8 **)(entry+0x14);
        if (action) action[0x17]=1;
    } else if (removalMode==2) {
        u8 *action=*(u8 **)(entry+0x14);
        if (action) action[0x17]=2;
    } else if (removalMode==3) {
        u8 *action=*(u8 **)(entry+0x14);
        if (action && action[0x17]==0) action[0x17]=3;
    } else if (removalMode==4) {
        u8 *action=*(u8 **)(entry+0x14);
        if (action) {
            if (func_02032f80(action)) func_02032efc();
            func_020952b4(action);
        }
    }
    if (entry[0xc]==1) linked_list_remove((u8 *)data_02160090+0x14,entry);
    if (removalMode!=4) {
        u8 *auxiliaryEntry=*(u8 **)(entry+0x48);
        if (auxiliaryEntry) {
            ((u8 *)data_02160090)[0x7f]=auxiliaryEntry[0];
            linked_list_remove((u8 *)data_02160090+0x48,auxiliaryEntry);
            if (auxiliaryEntry) func_0210c5dc(auxiliaryEntry);
        }
    }
    linked_list_remove((u8 *)data_02160090+8,entry);
    if (entry) func_0210c5dc(entry);
    --*(u16 *)data_02160090;
}

void func_0203218c(u8 *actionEntry) {
    /* Unlink and free every target owned by this battle action. */
    void *target;
    if (actionEntry == NULL) {
        return;
    }
    while ((target = *(void **)(actionEntry + BATTLE_ACTION_TARGET_LIST)) != NULL) {
        linked_list_remove(actionEntry + BATTLE_ACTION_TARGET_LIST, target);
        if (target != NULL) {
            func_0210c5dc(target);
        }
    }
}

/* Remove every queued battle action using the requested removal mode. */
void func_020321cc(s32 removalMode) {
    void *entry;
    while ((entry = *(void **)((u8 *)data_02160090 + BATTLE_ACTION_QUEUE_LIST)) != NULL) {
        func_02031fcc((s32)entry, removalMode);
    }
}

void func_02032208(u8 *actionEntry, void *target) {
    /* Unlink and free one target owned by a battle action. */
    linked_list_remove(actionEntry + BATTLE_ACTION_TARGET_LIST, target);
    if (target != NULL) {
        func_0210c5dc(target);
    }
}

void *func_0203222c(void) {
    return *(void **)((u8 *)data_02160090 + 8);
}

void *func_02032240(void) {
    return *(void **)((u8 *)data_02160090 + 0x14);
}

void *func_02032254(u16 queueIndex) {
    /* Find the action at a zero-based position in the battle queue. */
    u16 index = 0;
    u8 *actionEntry = (u8 *)func_0203222c();
    while (actionEntry != NULL) {
        if (index == queueIndex) {
            return actionEntry;
        }
        index++;
        actionEntry = *(u8 **)(actionEntry + BATTLE_ACTION_QUEUE_NEXT);
    }
    return NULL;
}

/* Sum the actor's speed bonuses from effect 8 and penalties from effect 9. */
s32 func_02032294(u8 *actor) {
    s32 firstModifier = 0;
    s32 secondModifier = 0;
    u8 *effect = func_02030698(*(void **)(actor + BATTLE_AUX_ACTOR_DATA), 8);
    if (effect != NULL) {
        firstModifier += *(s16 *)(effect + 2);
        secondModifier += *(s16 *)(effect + 4);
    }
    effect = func_02030698(*(void **)(actor + BATTLE_AUX_ACTOR_DATA), 9);
    if (effect != NULL) {
        firstModifier -= *(s16 *)(effect + 2);
        secondModifier -= *(s16 *)(effect + 4);
    }
    return firstModifier + secondModifier;
}

/* Fill upcoming battle turn groups and clamp the next group index. */
void func_020322ec(s16 previewCount) {
    u8 *battleOrder = (u8 *)data_02160090;
    if (previewCount >= BATTLE_ORDER_PREVIEW_COUNT) {
        return;
    }
    do {
        func_020c2708((u8)*(u16 *)(battleOrder + BATTLE_ORDER_NEXT_GROUP));
        func_020c2870((u8)*(u16 *)(battleOrder + BATTLE_ORDER_NEXT_GROUP));
        *(volatile u16 *)(battleOrder + BATTLE_ORDER_NEXT_GROUP) += 1;
        if (*(volatile u16 *)(battleOrder + BATTLE_ORDER_NEXT_GROUP) > BATTLE_ORDER_LAST_GROUP) {
            *(volatile u16 *)(battleOrder + BATTLE_ORDER_NEXT_GROUP) = BATTLE_ORDER_LAST_GROUP;
        }
        previewCount++;
    } while (previewCount <= BATTLE_ORDER_PREVIEW_COUNT);
}

void func_020c2694(void);
s16 func_020c2c7c(void);
void func_020c31f0(void);
void func_020c3244(s32);
/* Rebuild the battle turn queue, remove obsolete groups, and normalize the next group. */
void func_02032354(s32 resetQueue) {
u8 *nextTurn;
u8 firstGroup;
u8 *battleState=data_02160090;
u8 *turn;
s32 zero=0;
if(resetQueue) {battleState[0x7d]=0;*(u16 *)(battleState+0x78)=0;
func_020c2694();}
if(((u8 *)data_02160090)[0x7e]==1) {

((u8 *)data_02160090)[0x7e]=0;
((u8 *)data_02160090)[0x80]=1;
func_020c2694();
turn=*(u8 **)((u8 *)data_02160090+0x48);
firstGroup=turn[0];
while(turn) {
nextTurn=*(u8 **)(turn+0x24);
if(firstGroup!=turn[0] && !(*(u16 *)(turn+0x18)&1)) {
u8 *unit=*(u8 **)((u8 *)data_02160090+8);
while(unit) {
if(*(u8 **)(unit+0x48)==turn) *(u8 **)(unit+0x48)=0;
unit=*(u8 **)(unit+0x1c);
}
linked_list_remove((u8 *)data_02160090+0x48,turn);
if(turn)func_0210c5dc(turn);
}
turn=nextTurn;
}
*(u16 *)(battleState+0x78)=firstGroup;
if(*(u16 *)(battleState+0x78)==199) *(u16 *)(battleState+0x78)=0;
else ++*(u16 *)(battleState+0x78);
}
func_020322ec(func_020c2c7c());
func_020c31f0();
s32 decrementGroups=0;
if(**(u8 **)((u8 *)data_02160090+0x54)>1) {
decrementGroups=1;--*(u16 *)(battleState+0x78);
}
func_020c3244(decrementGroups);
((u8 *)data_02160090)[0x80]=zero;
}

