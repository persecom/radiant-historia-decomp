/* 38 functions from 0x02032488 to 0x020333B8 (main), found by ds-decomp. */
#include "common.h"
#include "battle_bounds.h"
#include "field_save_snapshot.h"
#include "actor_motion.h"
#include "battle_actor_work.h"
#include "actor_row_ui.h"
extern void func_020c2694(s32);
extern void func_020c2734(s32,s32,s32);
extern void func_020c2870(s32);
extern u8 *func_020c2a98(s32,s32);
extern u8 *func_020c2584(void *,s32);
extern void func_020c31f0(void);
extern void func_020c27b4(s32,s32,s32);
extern void func_020322ec(s32);
extern void func_020c3244(s32);
extern void func_020c30f8(s32);
extern void func_020c2824(s32,s32,s32,s32);
static inline u16 count_020327b4(u8 *p) {
u16 n=0;
while(p) { n++; p=*(u8 **)(p+0x24); }
return n;
}
extern u8 *data_02160244;
extern u8 *data_02160204;
extern void func_020321cc(s32);
extern void func_02032488(s32);
extern void func_02032354(s32);
extern u8 *func_020c2dd8(u16);
extern u8 *func_02031da0(u8 *, s32, u8 *, s32, u16);

extern u8 *data_02160a6c;
extern u8 *data_02160090;
extern u8 *data_02160110;
extern void linked_list_remove(void *, void *);
extern void func_021167f0(void *, void *);
extern void *func_0203222c(void);
extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_021167ac(void *, s32);
s32 func_02032c14(u8 *, void *);
extern void func_02031c60(s32, s32);
extern void func_0209568c(s32, s32);
extern void func_0209625c(void);
extern void func_02031fcc(void *, s32);
extern void *func_020de56c(void *);
extern void func_0210c5dc(void *);
extern void func_0203218c(void *);
extern s32 func_020bd490(s32, u8);
extern u8 *func_02021f10(s32);
extern void *func_02064cb8(void *, s32);
extern void func_0205bc60(void *, u8 *, s32);
extern void func_020020f8(void *, void *, void *);

extern void func_020c2e80(void);

void func_020328fc(void) {
    /* Rebuild the current side's batch from at most ten consecutive queued actions. */
    u8 *actionEntry = *(u8 **)(data_02160090 + BATTLE_SIDE_BATCH_LIST);
    s32 actionCount;
    while (actionEntry != NULL) {
        u8 *nextEntry = *(u8 **)(actionEntry + BATTLE_SIDE_BATCH_NEXT);
        linked_list_remove(data_02160090 + BATTLE_SIDE_BATCH_LIST, actionEntry);
        actionEntry = nextEntry;
    }
    actionCount = 0;
    actionEntry = func_0203222c();
    while (actionEntry != NULL) {
        if (*(s8 *)(data_02160110 + BATTLE_SIDE_BATCH_SIDE) != **(u8 **)(*(u8 **)actionEntry + BATTLE_ACTOR_UNIT)) {
            break;
        }
        if (actionCount >= BATTLE_SIDE_BATCH_LIMIT) {
            break;
        }
        actionEntry[BATTLE_SIDE_BATCH_SELECTED] = 1;
        func_021167f0(data_02160090 + BATTLE_SIDE_BATCH_LIST, actionEntry);
        actionEntry = *(u8 **)(actionEntry + BATTLE_FLOW_TURN_NODE_NEXT);
        actionCount++;
    }
}

/* Count actions in the current side's batch, truncating the result to eight bits. */
u8 func_020329a0(void) {
    u8 actionCount = 0;
    u8 *actionEntry = *(u8 **)(data_02160090 + BATTLE_SIDE_BATCH_LIST);
    while (actionEntry != NULL) {
        if (actionEntry != NULL) {
            actionCount++;
        }
        actionEntry = *(u8 **)(actionEntry + BATTLE_SIDE_BATCH_NEXT);
    }
    return actionCount;
}

u16 func_020329d8(void *actionEntry) {
    /* Find an action's queue position, returning 0x100 when it is absent. */
    u16 queueIndex = 0;
    u8 *queuedAction = func_0203222c();
    while (queuedAction != NULL) {
        if (queuedAction == actionEntry) {
            return queueIndex;
        }
        queueIndex++;
        queuedAction = *(u8 **)(queuedAction + BATTLE_FLOW_TURN_NODE_NEXT);
    }
    return 0x100;
}

void func_02032db0(void *);
void *func_02032e34(u32);
void func_02032e70(void *);
extern void func_02060328(void *);
extern void func_020db4ac(void *);
extern s32 func_02065c44(void *);
extern void *func_0202e260(s32);
extern void *func_020ddab4(s32);
/* Remove defeated actors' queued actions and replace targets that are no longer eligible. */
void func_02032a1c(void) {
    u8 *actor = *(u8 **)(data_02160a6c + 0x70);
    while (actor) {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        if (*(u32 *)(unit + BATTLE_UNIT_TARGET_ELIGIBILITY) != 0 && *(s32 *)(unit + BATTLE_UNIT_HP) > 0) goto next_actor;
        if (unit[0] == 0) func_02060328(actor);
        unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        if (*(u32 *)(unit + BATTLE_UNIT_TARGET_ELIGIBILITY) != 0 && *(s32 *)(unit + BATTLE_UNIT_HP) > 0) goto next_actor;
        {
            u8 *actionEntry = func_0203222c();
            while (actionEntry) {
                u8 *owner = *(u8 **)actionEntry;
                u8 *nextEntry = *(u8 **)(actionEntry + BATTLE_FLOW_TURN_NODE_NEXT);
                if (actor == owner) {
                    func_02031fcc(actionEntry, 2);
                    func_020db4ac(actor);
                } else if (actor == *(u8 **)(actionEntry + 4)) {
                    if (**(u8 **)(actor + BATTLE_ACTOR_UNIT) == 0) {
                        if (**(u8 **)(owner + BATTLE_ACTOR_UNIT) == 1) {
                            func_020db4ac(actor);
                            *(void **)(actionEntry + 4) = func_020ddab4(0);
                        }
                    } else {
                        func_020db4ac(actor);
                        owner = *(u8 **)actionEntry;
                        if (**(u8 **)(owner + BATTLE_ACTOR_UNIT) == 0) {
                            *(void **)(actionEntry + 4) = func_020de56c(owner);
                            if (func_02065c44(*(void **)(actionEntry + 8)) == 0) {
                                *(void **)(actionEntry + 4) = func_0202e260(1);
                            }
                            *(void **)(*(u8 **)(*(u8 **)actionEntry + BATTLE_ACTOR_ACTION_CONTEXT) + 4) = *(void **)(actionEntry + 4);
                        } else if (**(u8 **)(owner + BATTLE_ACTOR_UNIT) == 1) {
                            *(void **)(actionEntry + 4) = func_020ddab4(0);
                        }
                    }
                }
                actionEntry = nextEntry;
            }
        }
        func_02032db0(func_02032e34((u32)actor));
        func_02032e70(actor);
next_actor:
        actor = *(u8 **)(actor + 0x13c);
    }
}

void *func_02032b98(u8 *action, u8 *targetActor, s32 primaryTarget) {
    /* Append a target once, recording primary-target flags when requested. */
    if (func_02032c14(action, targetActor) != 0) {
        u8 *targetEntry = func_0210c594(BATTLE_ACTION_TARGET_SIZE, data_02155c3c);
        *(u8 **)targetEntry = targetActor;
        if (primaryTarget == 1) {
            u8 *unit;
            *(u16 *)(targetEntry + BATTLE_ACTION_TARGET_FLAGS) |= BATTLE_ACTION_TARGET_PRIMARY;
            unit = *(u8 **)(targetActor + BATTLE_ACTOR_UNIT);
            if (*(u32 *)(unit + BATTLE_UNIT_TARGET_FLAGS) & BATTLE_UNIT_TARGET_FLAG_8)
                *(u32 *)(unit + BATTLE_UNIT_TARGET_FLAGS) |= BATTLE_UNIT_PRIMARY_TARGET_FLAG;
        }
        func_021167f0(action + BATTLE_ACTION_TARGET_LIST, targetEntry);
        return targetEntry;
    }
    return NULL;
}

/* Return whether the actor is absent from the battle action's target list. */
s32 func_02032c14(u8 *action, void *targetActor) {
    u8 *targetEntry = *(u8 **)(action + BATTLE_ACTION_TARGET_LIST);
    while (targetEntry != NULL) {
        if (*(void **)targetEntry == targetActor) {
            return 0;
        }
        targetEntry = *(u8 **)(targetEntry + BATTLE_ACTION_TARGET_LINK_OFFSET + 4);
    }
    return 1;
}

void *func_02032c44(void) {
    /* Allocate a cleared battle action and initialize its intrusive target list. */
    u8 *actionEntry = func_0210c594(BATTLE_ACTION_ENTRY_BYTES, data_02155c3c);
    func_021167ac(actionEntry + BATTLE_ACTION_TARGET_LIST, BATTLE_ACTION_TARGET_LINK_OFFSET);
    actionEntry[BATTLE_ACTION_UNK12] = 0;
    *(u32 *)(actionEntry + 0x14) = 0;
    return actionEntry;
}

/* Restore the default turn-row layout after the first entry and refresh turn numbers. */
s32 func_02032c80(void) {
    func_02031c60(1, 0x64);
    func_0209568c(ACTOR_ROW_MODE_DEFAULT, 1);
    func_0209625c();
    return 1;
}

/* Remove all managed action entries using normal cleanup, then invoke the completion hook. */
void func_02032cac(void) {
    u8 *entry = *(u8 **)(data_02160090 + 8);
    while (entry != NULL) {
        func_02031fcc(entry, 0);
        entry = *(u8 **)(data_02160090 + 8);
    }
    func_02031c60(2, 0x64);
}

/* Mark only the queued actions owned by actor; NULL clears every actor mark. */
void func_02032cf4(void *actor) {
    u8 *actionEntry;
    if (actor != NULL) {
        actionEntry = *(u8 **)(data_02160090 + BATTLE_ACTION_QUEUE_LIST);
        while (actionEntry != NULL) {
            actionEntry[BATTLE_ACTION_MARK_FLAGS] &= BATTLE_ACTION_ACTOR_MARK_CLEAR;
            if (*(void **)actionEntry == actor) {
                actionEntry[BATTLE_ACTION_MARK_FLAGS] |= BATTLE_ACTION_ACTOR_MARK;
            }
            actionEntry = *(u8 **)(actionEntry + BATTLE_ACTION_QUEUE_NEXT);
        }
    } else {
        actionEntry = *(u8 **)(data_02160090 + BATTLE_ACTION_QUEUE_LIST);
        while (actionEntry != NULL) {
            actionEntry[BATTLE_ACTION_MARK_FLAGS] &= BATTLE_ACTION_ACTOR_MARK_CLEAR;
            actionEntry = *(u8 **)(actionEntry + BATTLE_ACTION_QUEUE_NEXT);
        }
    }
}

/* Clear mark bit 4 on every queued action when no actor is supplied. */
void func_02032d74(void *actor) {
    u8 *actionEntry;
    if (actor != NULL) {
        return;
    }
    actionEntry = *(u8 **)(data_02160090 + BATTLE_ACTION_QUEUE_LIST);
    while (actionEntry != NULL) {
        actionEntry[BATTLE_ACTION_MARK_FLAGS] &= BATTLE_ACTION_UNK_MARK_4_CLEAR;
        actionEntry = *(u8 **)(actionEntry + BATTLE_ACTION_QUEUE_NEXT);
    }
}

/* Unlink and free a cached actor-target entry when one is supplied. */
void func_02032db0(void *targetEntry) {
    if (targetEntry == NULL) {
        return;
    }
    linked_list_remove(data_02160090 + BATTLE_QUEUE_LIST_24, targetEntry);
    if (targetEntry != NULL) {
        func_0210c5dc(targetEntry);
    }
}

/* Unlink and free every cached actor-target entry in the battle queue. */
void func_02032de8(void) {
    void *targetEntry;
    while ((targetEntry = *(void **)(data_02160090 + BATTLE_QUEUE_LIST_24)) != NULL) {
        linked_list_remove(data_02160090 + BATTLE_QUEUE_LIST_24, targetEntry);
        if (targetEntry != NULL) {
            func_0210c5dc(targetEntry);
        }
    }
}

void *func_02032e34(u32 ownerActorAddress) {
    /* Find the cached target record belonging to the specified battle actor. */
    u8 *targetEntry = *(u8 **)(data_02160090 + BATTLE_QUEUE_LIST_24);
    while (targetEntry != NULL) {
        if (*(u32 *)targetEntry == ownerActorAddress) {
            return targetEntry;
        }
        targetEntry = *(u8 **)(targetEntry + BATTLE_CACHED_TARGET_NEXT);
    }
    return NULL;
}

/* Replace cached references to an actor with an eligible target for each owner. */
void func_02032e70(void *removedActor) {
    u8 *targetEntry = *(u8 **)(data_02160090 + BATTLE_QUEUE_LIST_24);
    while (targetEntry != NULL) {
        if (removedActor == *(void **)(targetEntry + BATTLE_CACHED_TARGET_ACTOR)) {
            *(void **)(targetEntry + BATTLE_CACHED_TARGET_ACTOR) = func_020de56c(*(void **)(targetEntry + BATTLE_CACHED_TARGET_OWNER));
        }
        targetEntry = *(u8 **)(targetEntry + BATTLE_CACHED_TARGET_NEXT);
    }
}

void func_02032eb8(void *actor, u16 turnId) {
    /* Append an actor and its turn identifier to the cached-turn list. */
    u8 *turnEntry = func_0210c594(0x10, data_02155c3c);
    *(void **)turnEntry = actor;
    *(u16 *)(turnEntry + 4) = turnId;
    func_021167f0(data_02160090 + BATTLE_CACHED_TURN_LIST, turnEntry);
}

/* Unlink and free a cached battle-turn entry when one is supplied. */
void func_02032efc(void *turnEntry) {
    if (turnEntry == NULL) {
        return;
    }
    linked_list_remove(data_02160090 + BATTLE_CACHED_TURN_LIST, turnEntry);
    if (turnEntry != NULL) {
        func_0210c5dc(turnEntry);
    }
}

/* Unlink and free all cached battle-turn entries. */
void func_02032f34(void) {
    void *turnEntry;
    while ((turnEntry = *(void **)(data_02160090 + BATTLE_CACHED_TURN_LIST)) != NULL) {
        linked_list_remove(data_02160090 + BATTLE_CACHED_TURN_LIST, turnEntry);
        if (turnEntry != NULL) {
            func_0210c5dc(turnEntry);
        }
    }
}

void *func_02032f80(u32 actorAddress) {
    /* Find the cached turn entry associated with the specified battle actor. */
    u8 *turnEntry = *(u8 **)(data_02160090 + BATTLE_CACHED_TURN_LIST);
    while (turnEntry != NULL) {
        if (*(u32 *)turnEntry == actorAddress) {
            return turnEntry;
        }
        turnEntry = *(u8 **)(turnEntry + BATTLE_CACHED_TURN_NEXT);
    }
    return NULL;
}

void *func_02032fbc(u16 turnIndex) {
    /* Find the cached battle-turn entry with the requested queue index. */
    u8 *turnEntry = *(u8 **)(data_02160090 + BATTLE_CACHED_TURN_LIST);
    while (turnEntry != NULL) {
        if (*(u16 *)(turnEntry + BATTLE_CACHED_TURN_INDEX) == turnIndex) {
            return turnEntry;
        }
        turnEntry = *(u8 **)(turnEntry + BATTLE_CACHED_TURN_NEXT);
    }
    return NULL;
}

void func_02032ff8(void) {
    data_02160090[0x7e] = 1;
}

/* Unlink and free every record in the battle queue's list at offset 0x3c. */
void func_02033010(void) {
    void *entry;
    while ((entry = *(void **)(data_02160090 + BATTLE_QUEUE_LIST_3C)) != NULL) {
        linked_list_remove(data_02160090 + BATTLE_QUEUE_LIST_3C, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
}

void func_0203305c(void) {
}

/* Free every queued battle action and its target entries. */
void func_02033060(void) {
    void *actionEntry;
    while ((actionEntry = *(void **)(data_02160090 + BATTLE_ACTION_QUEUE_LIST)) != NULL) {
        func_0203218c(actionEntry);
        linked_list_remove(data_02160090 + BATTLE_ACTION_QUEUE_LIST, actionEntry);
        if (actionEntry != NULL) {
            func_0210c5dc(actionEntry);
        }
    }
}

void *func_020330b8(u8 *actor) {
    /* Find the actor's first learned skill, honoring party-slot character overrides. */
    s32 characterIndex;
    u8 *partyBody;
    void *skillEntry;
    if (func_020bd490(PARTY_SLOT_QUERY_OVERRIDE, *(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET)) != 0) {
        characterIndex = func_020bd490(PARTY_SLOT_QUERY_CHARACTER_ID, *(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET)) - 1;
    } else {
        characterIndex = func_020bd490(PARTY_SLOT_QUERY_CHARACTER_INDEX, *(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET));
    }
    partyBody = func_02021f10(characterIndex);
    if (partyBody != NULL) {
        skillEntry = func_02064cb8(*(void **)(actor + BATTLE_ACTOR_TRICKS), partyBody[PARTY_BODY_SKILLS]);
    } else {
        skillEntry = func_02064cb8(*(void **)(actor + BATTLE_ACTOR_TRICKS), BATTLE_ACTOR_SKILL_FALLBACK);
    }
    if (skillEntry == NULL) {
        return NULL;
    }
    return skillEntry;
}

void func_0203312c(void) {
    func_020c2e80();
}

extern void func_020c3134(void);
void func_02033138(void) {
    func_020c3134();
}

extern void func_020c319c(void);
void func_02033144(void) {
    func_020c319c();
}

/* Allocate and initialize the auxiliary state used by battle action handlers. */
void *func_02033150(void) {
    u8 *auxiliaryState = func_0210c594(sizeof(BattleActionAuxiliaryState), data_02155c3c);
    *(u16 *)(auxiliaryState + 0) = 0;
    *(u16 *)(auxiliaryState + 2) = 0;
    *(u16 *)(auxiliaryState + 4) = 0;
    *(u16 *)(auxiliaryState + 6) = 0;
    *(u16 *)(auxiliaryState + 8) = 0;
    *(u32 *)(auxiliaryState + 0x18) = 0;
    *(u32 *)(auxiliaryState + 0x1c) = 0;
    *(u32 *)(auxiliaryState + 0x20) = 0;
    *(u32 *)(auxiliaryState + 0x24) = 0;
    *(u32 *)(auxiliaryState + 0x28) = 0;
    *(u32 *)(auxiliaryState + 0x2c) = 0;
    return auxiliaryState;
}

extern void func_0210c5dc(void *);
void func_0203319c(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

/* Change the action handler state and clear its halfword control fields. */
void func_020331b0(BattleActionAuxiliaryState *auxiliaryState, u16 state) {
    auxiliaryState->state = state;
    auxiliaryState->unk_02 = 0;
    auxiliaryState->unk_04 = 0;
    auxiliaryState->unk_06 = 0;
    auxiliaryState->flags = 0;
    *(u16 *)auxiliaryState->unk_0a = 0;
}

/* Set or clear the requested auxiliary battle action flags. */
void func_020331d0(BattleActionAuxiliaryState *auxiliaryState, u16 flagMask, s32 enabled) {
    if (enabled != 0) {
        auxiliaryState->flags |= flagMask;
    } else {
        auxiliaryState->flags &= (u16)~flagMask;
    }
}

/* Stop near the target on each axis group, or advance the actor by its velocity. */
s32 func_020331f0(u8 *actor) {
    u8 completedAxes = 0;
    s32 verticalDistance;
    func_0205bc60(actor, &completedAxes, BATTLE_ACTOR_XZ_ARRIVAL_RANGE);
    verticalDistance = (*(s32 *)(actor + BATTLE_ACTOR_TARGET_Y) - *(s32 *)(actor + BATTLE_ACTOR_POSITION_Y)) >> BATTLE_ACTOR_FIXED_SHIFT;
    if (verticalDistance < 0) {
        verticalDistance = -verticalDistance;
    }
    if (verticalDistance < BATTLE_ACTOR_Y_ARRIVAL_RANGE) {
        *(s32 *)(actor + BATTLE_ACTOR_POSITION_Y) = *(s32 *)(actor + BATTLE_ACTOR_TARGET_Y);
        *(s32 *)(actor + BATTLE_ACTOR_VELOCITY_Y) = 0;
        completedAxes++;
    }
    if (completedAxes >= 2) {
        return 1;
    }
    func_020020f8(actor, actor + BATTLE_ACTOR_VELOCITY, actor);
    return 0;
}

extern void func_020ddd5c(void *);
extern void func_020d2c54(void *, void *);
extern void func_0205baf8(void *);
void func_02033274(u8 *actor, u32 destinationX, u32 destinationY, u32 destinationZ) {
    /* Start moving toward the action destination with freshly computed velocity. */
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    u8 *moveState = *(u8 **)(action + BATTLE_ACTION_MOVE_STATE);
    *(u32 *)(moveState + BATTLE_ACTION_MOVE_X) = 0;
    *(u32 *)(moveState + BATTLE_ACTION_MOVE_Y) = 0;
    *(u32 *)(moveState + BATTLE_ACTION_MOVE_Z) = 0;
    *(u32 *)(actor + ACTOR_VELOCITY_X) = 0;
    *(u32 *)(actor + ACTOR_VELOCITY_Y) = 0;
    *(u32 *)(actor + ACTOR_VELOCITY_Z) = 0;
    *(u32 *)(moveState + BATTLE_ACTION_MOVE_X) = destinationX;
    *(u32 *)(moveState + BATTLE_ACTION_MOVE_Y) = destinationY;
    *(u32 *)(moveState + BATTLE_ACTION_MOVE_Z) = destinationZ;
    func_020ddd5c(actor);
    func_020d2c54(actor, moveState + BATTLE_ACTION_MOVE_X);
    func_0205baf8(actor);
}

extern s32 func_02117d80(void *);
/* Return the effect's current animation frame, or zero for a missing effect. */
s32 func_020332c8(void *effect) {
    if (effect == NULL) {
        return 0;
    }
    return func_02117d80(*(void **)(*(void **)effect + 8));
}

extern u8 *data_02160a6c;
/* Find the center of the bounding box of the battle scene B8 actor list (must be nonempty). */
BattleBoundsCenter func_020332e8(void) {
    s32 maxX, minX, maxY, minY, maxZ, minZ;
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    s32 first = 1;
    BattleBoundsCenter center;

    while (actor != NULL) {
        if (first != 0) {
            minX = maxX = *(s32 *)(actor + 0);
            minY = maxY = *(s32 *)(actor + 4);
            minZ = maxZ = *(s32 *)(actor + 8);
            first = 0;
        } else {
            if (*(s32 *)(actor + 0) > maxX) {
                maxX = *(s32 *)(actor + 0);
            }
            if (*(s32 *)(actor + 0) < minX) {
                minX = *(s32 *)(actor + 0);
            }
            if (*(s32 *)(actor + 4) > maxY) {
                maxY = *(s32 *)(actor + 4);
            }
            if (*(s32 *)(actor + 4) < minY) {
                minY = *(s32 *)(actor + 4);
            }
            if (*(s32 *)(actor + 8) > maxZ) {
                maxZ = *(s32 *)(actor + 8);
            }
            if (*(s32 *)(actor + 8) < minZ) {
                minZ = *(s32 *)(actor + 8);
            }
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
    }

    center.x = (maxX + minX) >> 1;
    center.y = (maxY + minY) >> 1;
    center.z = (maxZ + minZ) >> 1;
    return center;
}

