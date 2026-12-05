/* 13 functions from 0x020DAA60 to 0x020DB864 (main), found by ds-decomp. */
#include "common.h"

extern void func_020321cc(s32);
extern void func_020951b4(void);
extern s32 func_020deaf0(void *, s32, s32);
extern s32 func_0202e548(u8);
extern void func_02030878(void *, void *, s32, s32, s32, s32);
extern void func_020db35c(void *, s32);
extern void func_020de0a8(void *);
extern u8 *data_02160a6c;

/* Clear a removed actor's references from every active battle action context. */
void func_020db4ac(void *removedActor) {
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_70);
    while (actor != NULL) {
        u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
        if (*(void **)(action + BATTLE_ACTION_TARGET_ACTOR) == removedActor) {
            *(void **)(action + BATTLE_ACTION_TARGET_ACTOR) = NULL;
        }
        if (*(void **)(action + BATTLE_ACTION_ACTOR_REFERENCE_0) == removedActor) {
            *(void **)(action + BATTLE_ACTION_ACTOR_REFERENCE_0) = NULL;
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
}

/* Handle defeated enemies and refresh idle animations for the remaining enemies. */
void func_020db4fc(void) {
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_70);
    while (actor != NULL) {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        if (unit[BATTLE_IDLE_UNIT_SIDE] == 1) {
            if (*(s32 *)(unit + BATTLE_UNIT_STATUS_ENABLED) != 0 && *(s32 *)(unit + BATTLE_UNIT_HP) <= 0) {
                func_020db35c(actor, 0);
            } else {
                func_020de0a8(actor);
            }
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
}

extern void actor_set_anim_state(void *, s32, s32);
/* Handle defeated actors and restore eligible actors to their saved positions and idle animation. */
void func_020db56c(void) {
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_IDLE_ACTOR_LIST);
    while (actor != NULL) {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        if (*(s32 *)(unit + ACTOR_ANIMATION_UNIT_ENABLED) != 0 && *(s32 *)(unit + BATTLE_UNIT_HP) <= 0) {
            func_020db35c(actor, 0);
        } else {
            u8 animationState = actor[ACTOR_ANIMATION_STATE];
            if (animationState != BATTLE_IDLE_ANIMATION && animationState != BATTLE_IDLE_PRESERVED_STATE_13 && (*(u32 *)(unit + BATTLE_IDLE_UNIT_FLAGS) & BATTLE_IDLE_UNIT_INHIBIT) == 0) {
                if (*(s32 *)(actor + BATTLE_IDLE_RESTORE_POSITION) == 1) {
                    *(u32 *)(actor + BATTLE_IDLE_POSITION_X) = *(u32 *)(actor + BATTLE_IDLE_SAVED_X);
                    *(u32 *)(actor + BATTLE_IDLE_POSITION_Z) = *(u32 *)(actor + BATTLE_IDLE_SAVED_Z);
                    *(s32 *)(actor + BATTLE_IDLE_RESTORE_POSITION) = 0;
                }
                if (*(s16 *)(actor + BATTLE_IDLE_ACTOR_FIELD_98) == 0) {
                    actor[BATTLE_IDLE_ACTOR_FLAGS] &= ~4;
                    actor_set_anim_state(actor, BATTLE_IDLE_ANIMATION, 0);
                }
            }
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
    }
}

extern void func_0206e7a0(u8, void *, void *, u16);
extern void func_0210d27c(s32);
/* Report whether every living actor in the B8 list is idle or in preserved state 0x13. */
s32 func_020db630(void) {
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    while (actor != NULL) {
        if (*(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_HP) >= 1) {
            u8 animationState = actor[ACTOR_ANIMATION_STATE];
            if (animationState != BATTLE_IDLE_ANIMATION && animationState != BATTLE_IDLE_PRESERVED_STATE_13) {
                return 0;
            }
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
    }
    return 1;
}

/* Process defeated enemies and report whether any were found. */
s32 func_020db680(void) {
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_70);
    s32 foundDefeatedEnemy = 0;
    while (actor != NULL) {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        if (unit[BATTLE_IDLE_UNIT_SIDE] == 1 && *(void **)(unit + BATTLE_UNIT_STATUS_ENABLED) != NULL && *(s32 *)(unit + BATTLE_UNIT_HP) <= 0) {
            func_020db35c(actor, 0);
            foundDefeatedEnemy = 1;
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
    return foundDefeatedEnemy;
}

extern void func_0205b710(void *, s32);
extern void func_020bfd78(s32, s32, s32, s32, s32, void *, s32, s32);
extern void func_020da8c0(void *, s32);
