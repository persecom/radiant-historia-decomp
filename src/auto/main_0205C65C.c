/* 8 functions from 0x0205C65C to 0x0205D644 (main), found by ds-decomp. */
#include "common.h"
#include "battle_action_wait.h"
typedef struct { s32 x,y,z; } Vec_0205d204;
extern s32 func_020dddf0(void *,void *);
extern void func_020ddd5c(void *);
extern void func_020d2bf0(void *,void *,s32,s32);
extern s16 func_020ddcb0(void *,void *);
extern void func_020ddd8c(void *);
extern void func_0202bcd4(void *,s32);
extern u8 *data_02160a6c;
extern u8 **data_02160244;
extern s32 func_0205bcb0(void *, u16);
extern void func_0205baf8(void *);

extern void func_0205bc60(void *, u8 *, s32);
extern void actor_set_anim_state(void *, s32, s32);
extern void actor_apply_dot_effects(void *, s32);
extern void func_020020f8(void *, void *, void *);
extern void *func_0205bad4(void *);
extern s32 func_020dde4c(s32);
extern void func_02060110(void *, void *, void *, s32, void *);
extern void func_020d4eb8(void *);
void func_0205c65c(u8 *action, s32 state) {
    /* Advance recovery states after a delay, idle actors, or completed target work. */
    u8 *entry;
    s32 ready;
    switch (state) {
    case BATTLE_WAIT_DELAY:
        (*(volatile u16 *)(action + BATTLE_WAIT_TIMER))++;
        if (*(volatile u16 *)(action + BATTLE_WAIT_TIMER) > BATTLE_WAIT_DELAY_FRAMES) {
            *(volatile u16 *)(action + BATTLE_WAIT_TIMER) = 0;
            *(s32 *)(action + BATTLE_ACTION_NEXT_STATE) = BATTLE_WAIT_ACTORS;
        }
        break;
    case BATTLE_WAIT_ACTORS:
        *(u16 *)(action + BATTLE_WAIT_FLAGS) &= BATTLE_WAIT_CLEAR_ACTORS;
        entry = *(u8 **)(data_02160a6c + BATTLE_WAIT_ACTOR_LIST);
        ready = 1;
        while (entry) {
            if (entry && *(s32 *)(entry + BATTLE_WAIT_ACTOR_BUSY) == 1) ready = 0;
            entry = *(u8 **)(entry + BATTLE_ACTOR_NEXT_B8);
        }
        if (ready) *(s32 *)(action + BATTLE_ACTION_NEXT_STATE) = BATTLE_WAIT_ACTORS_DONE;
        break;
    case BATTLE_WAIT_SKIP:
        *(s32 *)(action + BATTLE_ACTION_NEXT_STATE) = BATTLE_WAIT_ACTORS_DONE;
        break;
    case BATTLE_WAIT_TARGETS:
        ready = 1;
        entry = func_0205bad4(action);
        while (entry) {
            if (*(u16 *)(entry + BATTLE_WAIT_TARGET_PENDING) != 0) ready = 0;
            entry = *(u8 **)(entry + BATTLE_WAIT_TARGET_NEXT);
        }
        if (ready) {
            *(u16 *)(action + BATTLE_WAIT_FLAGS) &= BATTLE_WAIT_CLEAR_TARGETS;
            *(s32 *)(action + BATTLE_ACTION_NEXT_STATE) = BATTLE_WAIT_TARGETS_DONE;
        }
        break;
    }
}

extern void func_020d3fe8(void *, void *, void *);
extern s32 func_020d3160(s32, s32, s32, s32);
extern void func_02030468(void *, s32);
extern void *func_020d56d8(void *, void *, void *, s32);
extern void func_020d2b78(void *, void *, s32, s32);
extern void func_0202f41c(void *, void *, void *, void *, void *, s32, s32);
extern void func_0210d27c(s32);
extern u16 func_020d9df4(void);
extern void func_020d9e48(void *, void *);
extern void func_020d9dc8(void *, u16, s32, s32);
extern void func_020d9da8(s32);
extern void func_020d9ea8(s32, s32);
extern void func_020d5fd0(void *);
/* Spawn each target's hit effect at the action trigger frame and advance finished animations. */
void func_0205c780(u8 *attacker) {
    u8 *skill;
    s32 effectIdBase;
    s32 animationFlags;
    u8 *target;
    u8 *primaryTarget;
    u8 *effectActor;
    u8 *actionState;
    u8 *targetNode;
    u16 targetIndex;
    s32 hitValue;
    u16 hitCount;

    actionState = *(u8 **)(attacker + BATTLE_ACTOR_ACTION_CONTEXT);
    animationFlags = func_0205bcb0(attacker, (u16)*(s32 *)(actionState + 0x34));

    if ((animationFlags & 1) && *(s16 *)(actionState + BATTLE_ACTION_PHASE) == 0) {
        *(s16 *)(actionState + BATTLE_ACTION_PHASE) = 1;
        targetNode = (u8 *)func_0205bad4(actionState);
        skill = *(u8 **)(actionState + 0x8);
        hitValue = *(s32 *)(actionState + 0xc);
        primaryTarget = *(u8 **)(actionState + 0x0);
        data_02160244[0][0x6c] = 0;

        func_020d3fe8(attacker, targetNode, skill);
        func_020d3160(1, (u8)*(s16 *)(skill + 0x16), hitValue, (u8)*(u16 *)(attacker + 0x90));
        hitCount = func_020d3160(8, 0, 0, 0);
        if (*(u8 *)(*(u8 **)(attacker + 0x118)) == 0 && hitCount >= 2) {
            func_02030468(*(u8 **)(attacker + 0x118), 5);
        }

        effectIdBase = *(u16 *)(attacker + 0x90) * 10;
        targetIndex = 0;
        while (targetNode != NULL) {
            target = *(u8 **)(targetNode + 0x0);
            if (primaryTarget == NULL) {
                primaryTarget = target;
            }
            effectActor = (u8 *)func_020d56d8(attacker, target, NULL, 1);
            if (effectActor != NULL) {
                s32 specialHit;
                *(u16 *)(effectActor + 0x90) = targetIndex + 0x276 + effectIdBase;
                func_020d2b78(effectActor, target, 0, 1);
                if (*(u16 *)(*(u8 **)(effectActor + 0x19c) + 2) & 4) {
                    *(u16 *)(targetNode + 4) |= 0x10;
                    specialHit = 1;
                } else {
                    specialHit = 0;
                }
                func_0202f41c(effectActor, attacker, target, skill, targetNode, 0, specialHit);
                *(s32 *)(effectActor + 0x28) += 0x10000;
                if (*(s32 *)(effectActor + 0x4) != *(s32 *)(effectActor + 0x28)) {
                    func_0205baf8(effectActor);
                }
                if (*(s16 *)(actionState + BATTLE_ACTION_SOUND_ID) != 0) {
                    func_0210d27c(*(s16 *)(actionState + BATTLE_ACTION_SOUND_ID));
                    *(s16 *)(actionState + BATTLE_ACTION_SOUND_ID) = 0;
                }
                if (primaryTarget == target && *(u16 *)(attacker + 0x90) == func_020d9df4()) {
                    func_020d9e48(effectActor, primaryTarget + 0x1a8);
                    func_020d9dc8(effectActor, *(u16 *)(effectActor + 0x90), 10, 1);
                    func_020d9da8(0x20);
                    func_020d9ea8(8, 0);
                }
                func_020d56d8(attacker, target, effectActor, 2);
            }
            if (target != NULL) {
                (*(u8 **)(target + BATTLE_ACTOR_ACTION_CONTEXT))[0x7c] = 0;
            }
            targetIndex++;
            targetNode = *(u8 **)(targetNode + 0x18);
        }

        func_020d5fd0(attacker);
        if (targetIndex != 0 && *(u8 *)(*(u8 **)(attacker + 0x118)) == 0) {
            func_02030468(*(u8 **)(attacker + 0x118), 1);
        }
    }

    if (animationFlags & 2) {
        func_020d4eb8(attacker);
    }
}

/* Apply hit reactions to targets whose effect actors have finished, then resume the action. */
void func_0205ca14(u8 *actor) {
    u8 *action = *(u8 **)(actor + 0x128);
    u8 *target;
    u8 *skill = *(u8 **)(action + 8);
    s32 effectIdBase, targetIndex, pendingCount;
    target = func_0205bad4(action);
    effectIdBase = *(u16 *)(actor + 0x90) * 10; targetIndex = 0; pendingCount = 0;
    s32 zero = 0, one = 1;
    while (target) {
        if (func_020dde4c((u16)(targetIndex + 0x276 + effectIdBase)) == 0) {
            u8 *targetActor = *(u8 **)target;
            if (**(u8 **)(targetActor + 0x118) == 1) {
                if (!(*(u32 *)(skill + 8) & 1)) func_02060110(targetActor, skill, target, one, action);
                else func_02060110(targetActor, skill, target, zero, action);
            }
        } else { pendingCount++; }
        target = *(u8 **)(target + BATTLE_WAIT_TARGET_NEXT); targetIndex++;
    }
    if (pendingCount) return;
    *(u32 *)(action + 0x14) = 0;
    *(u16 *)(action + 0x1e) |= 0x100;
    func_020d4eb8(actor);
}

void func_0205cafc(s32 *actor) {
    /* Stop near home, restore the home position, and finish the return action. */
    u8 stoppedCount = 0;
    u8 *action = *(u8 **)((u8 *)actor + BATTLE_ACTOR_ACTION_CONTEXT);
    s32 heightDifference;
    func_0205bc60(actor, &stoppedCount, BATTLE_RETURN_HORIZONTAL_TOLERANCE);
    heightDifference = (actor[BATTLE_RETURN_TARGET_Y] - actor[BATTLE_RETURN_Y]) >> 12;
    if (heightDifference < 0) heightDifference = -heightDifference;
    if (heightDifference < BATTLE_RETURN_HEIGHT_TOLERANCE) {
        actor[BATTLE_RETURN_STEP_Y] = 0;
        stoppedCount++;
    }
    if (stoppedCount >= 2) {
        s32 zero = 0;
        actor[BATTLE_RETURN_X] = actor[BATTLE_RETURN_HOME_X];
        actor[BATTLE_RETURN_Y] = actor[BATTLE_RETURN_HOME_Y];
        actor[BATTLE_RETURN_Z] = actor[BATTLE_RETURN_HOME_Z];
        actor[BATTLE_RETURN_STEP_X] = zero;
        actor[BATTLE_RETURN_STEP_Y] = zero;
        actor[BATTLE_RETURN_STEP_Z] = zero;
        if (((u8 *)actor)[ACTOR_ANIMATION_STATE]) actor_set_anim_state(actor, zero, zero);
        actor_apply_dot_effects(actor, 2);
        *(s32 *)(action + BATTLE_ACTION_NEXT_STATE) = 0;
    } else func_020020f8(actor, actor + BATTLE_RETURN_STEP_X, actor);
}

extern s32 func_0205bcb0(void *, u16);
extern void *func_020c17bc(void *, u16, u16, s32, s32);
extern void func_020d2bf0(void *, void *, s32, s32);
extern void func_0205baf8(void *);
void func_0205cbc0(u8 *actor) {
    /* Spawn a projectile at the animation marker and advance the completed action. */
    u8 *target;
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    target = *(u8 **)action;
    u8 *targetUnit = *(u8 **)(target + 0x118);
    s32 animationFlags;
    if ((targetUnit[0x64] & 2) || (*(u32 *)(targetUnit + 0x8c) & 0x20)) {
        *(u32 *)(target + 0x1c0) = 1;
        *(u32 *)(target + 0xec) = *(u32 *)target;
        *(u32 *)(target + 0xf0) = *(u32 *)(target + 4);
        *(u32 *)(target + 0xf4) = *(u32 *)(target + 8);
    }
    animationFlags = func_0205bcb0(actor, (u16)*(u32 *)(action + PROJECTILE_ACTION_MARKER));
    if ((animationFlags & 1) && !*(s16 *)(action + PROJECTILE_ACTION_SPAWNED)) {
        s32 position[3];
        u8 *projectile;
        s32 zero = 0;
        *(s16 *)(action + PROJECTILE_ACTION_SPAWNED) = 1;
        position[0] = *(s32 *)actor + 0x1e000;
        position[1] = *(s32 *)(actor + 4) + 0x1e000;
        position[2] = *(s32 *)(actor + 8);
        projectile = func_020c17bc(position, (u16)*(u32 *)(action + PROJECTILE_ACTION_EFFECT_ID), (u16)(*(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET) + 600), 14, 0);
        *(u32 *)(projectile + 0x78) = 64;
        position[0] = *(s32 *)(target + 0x1a8);
        position[1] = *(s32 *)(target + 0x1ac) + 0x10000;
        position[2] = *(s32 *)(target + 0x1b0);
        func_020d2bf0(projectile, position, zero, zero);
        func_0205baf8(projectile);
        if (*(u16 *)(actor + 0x8e) != 32) *(u32 *)(projectile + 0x80) &= ~2;
        action[PROJECTILE_ACTION_SOUND_COUNTER] = 0;
    }
    if (animationFlags & 2) {
        if (*(u16 *)(actor + 0x8e) == 32) func_0210d27c(39);
        func_020d4eb8(actor);
    }
    if (*(u16 *)(actor + 0x8e) != 91) return;
    (*(volatile s8 *)(action + PROJECTILE_ACTION_SOUND_COUNTER))++;
    if (*(s8 *)(action + PROJECTILE_ACTION_SOUND_COUNTER) == 1) {
        func_0210d27c(98);
        return;
    }
    if (*(s8 *)(action + PROJECTILE_ACTION_SOUND_COUNTER) > 5) action[PROJECTILE_ACTION_SOUND_COUNTER] = 0;
}

extern s32 func_020dddfc(void *, void *, s32);
/* Move the outbound effect toward its destination while spawning and advancing seven trail effects. */
void func_0205cd64(u8 *actor) {
    u8 *target;
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    u8 *primaryEffect;
    u16 trailIndex;
    s32 zero = 0;

    target = *(u8 **)action;

    if (*(u16 *)(actor + 0x8e) == 91) {
        (*(volatile s8 *)(action + 0xa6))++;
        if (*(s8 *)(action + 0xa6) == 1) {
            func_0210d27c(97);
        }
    } else if (*(u16 *)(actor + 0x8e) == 81) {
        (*(volatile s8 *)(action + 0xa6))++;
        if (*(s8 *)(action + 0xa6) == 1) {
            func_0210d27c(99);
        }
    } else if (*(u16 *)(actor + 0x8e) == 32) {
        (*(volatile s8 *)(action + 0xa6))++;
        if (*(s8 *)(action + 0xa6) == 1) {
            func_0210d27c(120);
        }
    }

    primaryEffect = (u8 *)func_020dde4c(*(u16 *)(actor + 0x90) + BATTLE_RETURN_PRIMARY_ID_BASE);
    if (!primaryEffect) return;

    *(u32 *)(primaryEffect + 0x80) |= 2;
    if (func_020dddfc(primaryEffect, primaryEffect + 0x24, 0xa000)) {
        func_020d4eb8(actor);
        return;
    }

    (*(u16 *)*(u8 **)(primaryEffect + BATTLE_RETURN_EFFECT_DATA))++;
    func_020020f8(primaryEffect, primaryEffect + BATTLE_RETURN_VELOCITY_X, primaryEffect);

    (*(s32 *)(action + 0x14))++;
    if (*(s32 *)(action + 0x14) > 1) {
        *(s32 *)(action + 0x14) = zero;
    }
    if (*(s32 *)(action + 0x14) == 0) {
        s32 position[3];
        position[0] = *(s32 *)actor + 0x1e000;
        position[1] = *(s32 *)(actor + 4) + 0x1e000;
        position[2] = *(s32 *)(actor + 8);
        if (*(s16 *)(action + BATTLE_ACTION_PHASE) < BATTLE_RETURN_TRAIL_COUNT) {
            u8 *trailEffect;
            u16 *elapsedFrames;
            if ((*(s16 *)(action + BATTLE_ACTION_PHASE) % 2) == 0) {
                trailEffect = func_020c17bc(position, (u16)*(u32 *)(action + 0x34), (u16)(*(s16 *)(action + BATTLE_ACTION_PHASE) + BATTLE_RETURN_TRAIL_ID_BASE), 12, zero);
            } else {
                trailEffect = func_020c17bc(position, (u16)*(u32 *)(action + 0x34), (u16)(*(s16 *)(action + BATTLE_ACTION_PHASE) + BATTLE_RETURN_TRAIL_ID_BASE), 13, zero);
            }
            elapsedFrames = *(u16 **)(trailEffect + BATTLE_RETURN_EFFECT_DATA);
            position[0] = *(s32 *)(target + 0x1a8);
            position[1] = *(s32 *)(target + 0x1ac) + 0x10000;
            position[2] = *(s32 *)(target + 0x1b0);
            *(u32 *)(trailEffect + 0x78) = 64;
            *elapsedFrames = 0;
            func_020d2bf0(trailEffect, position, 0, 0);
            func_0205baf8(trailEffect);
            (*(s16 *)(action + BATTLE_ACTION_PHASE))++;
        }
    }

    for (trailIndex = 0; trailIndex < BATTLE_RETURN_TRAIL_COUNT; trailIndex++) {
        u8 *trailEffect = (u8 *)func_020dde4c(trailIndex + BATTLE_RETURN_TRAIL_ID_BASE);
        if (trailEffect) {
            (*(u16 *)*(u8 **)(trailEffect + BATTLE_RETURN_EFFECT_DATA))++;
            func_020020f8(trailEffect, trailEffect + BATTLE_RETURN_VELOCITY_X, trailEffect);
        }
    }
}

extern u8 **data_02160244;
extern void func_020d9d10(s32, s32, s32);
extern void func_020d907c(void *);
extern void func_020dd9b4(void *, s32 *);
void func_0205cfa8(u8 *actor) {
    /* Reverse the outbound effects, retrace their motion, and resume the actor command when finished. */
    u8 *target;
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    s32 zero = 0;

    target = *(u8 **)action;

    if (*(s16 *)(action + BATTLE_ACTION_PHASE) == 0) {
        u8 *primaryEffect;
        u16 trailIndex;
        s32 reverse = -1;

        *(s16 *)(action + BATTLE_ACTION_PHASE) = 1;
        func_020d9d10(zero, 2, zero);
        actor_set_anim_state(target, 9, zero);

        if (*(u16 *)(actor + 0x8e) == 32) {
            func_0210d27c(108);
        } else if (*(u16 *)(actor + 0x8e) == 81) {
            func_0210d27c(108);
        } else if (*(u16 *)(actor + 0x8e) == 91) {
            func_0210d27c(112);
        }

        primaryEffect = (u8 *)func_020dde4c(*(u16 *)(actor + 0x90) + BATTLE_RETURN_PRIMARY_ID_BASE);
        *(s32 *)(primaryEffect + BATTLE_RETURN_VELOCITY_X) *= reverse;
        *(s32 *)(primaryEffect + BATTLE_RETURN_VELOCITY_Z) *= reverse;
        *(s32 *)(primaryEffect + BATTLE_RETURN_VELOCITY_Y) *= reverse;

        for (trailIndex = 0; trailIndex < BATTLE_RETURN_TRAIL_COUNT; trailIndex++) {
            u8 *trailEffect = (u8 *)func_020dde4c(trailIndex + BATTLE_RETURN_TRAIL_ID_BASE);
            if (trailEffect) {
                *(s32 *)(trailEffect + BATTLE_RETURN_VELOCITY_X) *= reverse;
                *(s32 *)(trailEffect + BATTLE_RETURN_VELOCITY_Z) *= reverse;
                *(s32 *)(trailEffect + BATTLE_RETURN_VELOCITY_Y) *= reverse;
            }
        }
    } else if (*(s16 *)(action + BATTLE_ACTION_PHASE) == 1) {
        s32 animationData;
        u16 *remainingFrames;
        u16 trailIndex;
        u8 *primaryEffect;
        s32 one = 1;

        (*data_02160244)[0x6c] = 1;
        func_020d907c(target);
        func_020dd9b4(actor, &animationData);
        if (animationData && actor[0x104] == 0x16) {
            actor_set_anim_state(actor, 0x17, zero);
        }

        for (trailIndex = 0; trailIndex < BATTLE_RETURN_TRAIL_COUNT; trailIndex++) {
            u8 *trailEffect = (u8 *)func_020dde4c(trailIndex + BATTLE_RETURN_TRAIL_ID_BASE);
            if (trailEffect) {
                remainingFrames = *(u16 **)(trailEffect + BATTLE_RETURN_EFFECT_DATA);
                func_020020f8(trailEffect, trailEffect + BATTLE_RETURN_VELOCITY_X, trailEffect);
                (*(volatile u16 *)remainingFrames)--;
                if (*remainingFrames == 0) {
                    trailEffect[BATTLE_RETURN_DELETE_PENDING] = one;
                }
            }
        }

        primaryEffect = (u8 *)func_020dde4c(*(u16 *)(actor + 0x90) + BATTLE_RETURN_PRIMARY_ID_BASE);
        if (primaryEffect) {
            s32 returnVelocity[3];
            remainingFrames = *(u16 **)(primaryEffect + BATTLE_RETURN_EFFECT_DATA);
            func_020020f8(primaryEffect, primaryEffect + BATTLE_RETURN_VELOCITY_X, primaryEffect);
            returnVelocity[0] = *(s32 *)(primaryEffect + BATTLE_RETURN_VELOCITY_X);
            returnVelocity[1] = *(s32 *)(primaryEffect + BATTLE_RETURN_VELOCITY_Y);
            returnVelocity[2] = *(s32 *)(primaryEffect + BATTLE_RETURN_VELOCITY_Z);
            returnVelocity[1] = zero;
            if (*remainingFrames > 1) {
                func_020020f8(target, returnVelocity, target);
            }
            (*(volatile u16 *)remainingFrames)--;
            if (*remainingFrames == 0) {
                primaryEffect[BATTLE_RETURN_DELETE_PENDING] = 1;
            }
        } else {
            *(u16 *)(action + 0x1e) |= 0x100;
            func_020d4eb8(actor);
        }
    }
}

void func_0205d204(u8 *actor) {
    /* Drive an actor move action: pick a destination by mode, then ease until arrival. */
    u8 *target;
    u8 *action;
    u8 *param;
    action = *(u8 **)(actor + 0x128);
    s32 zero = 0;
    if (!(action[0x76] & 1)) {
        param = *(u8 **)(action + 8);
        target = *(u8 **)action;
    } else {
        u8 *sub = *(u8 **)(action + 0x78);
        param = *(u8 **)(sub + 4);
        target = *(u8 **)(sub + 8);
    }
    if (!(action[0x76] & 1)) {
        func_020d9da8(32);
        func_020d9ea8(8, 48);
    }
    if (*(s16 *)(action + 0x1c) == 0) {
        if (!(param[0x1e] & 1))
            data_02160244[0][0x6c] = zero;
        if (action[0x75] == 0) {
            s32 distance;
            *(s32 *)(actor + 0x30) = zero;
            *(s32 *)(actor + 0x34) = zero;
            *(s32 *)(actor + 0x38) = zero;
            *(s32 *)(action + 0x44) = *(s32 *)(target + 0x1a8);
            *(s32 *)(action + 0x48) = *(s32 *)(target + 0x1a8 + 4);
            *(s32 *)(action + 0x4c) = *(s32 *)(target + 0x1a8 + 8);
            distance = func_020dddf0(action + 0x44, actor);
            if (**(u8 **)(actor + 0x118))
                *(s32 *)(actor + 0x78) = *(s32 *)(action + 0x3c);
            else
                *(s32 *)(actor + 0x78) = distance / 140;
            func_020ddd5c(actor);
            func_020d2bf0(actor, action + 0x44, *(s32 *)(action + 0x30), *(s32 *)(action + 0x34));
            if (*(u16 *)(actor + 0x90) == 0) {
                *(s32 *)(actor + 0x2c) -= 0x20000;
                *(s16 *)(actor + 0x92) = func_020ddcb0(actor, actor + 0x24);
                func_020ddd8c(actor);
            }
        } else if (action[0x75] == 2) {
            s32 distance;
            if (target)
                *(Vec_0205d204 *)(action + 0x80) = *(Vec_0205d204 *)target;
            else {
                *(s32 *)(action + 0x80) = 0x214000;
                *(s32 *)(action + 0x88) = 0x200000;
            }

            *(s32 *)(actor + 0x30) = zero;
            *(s32 *)(actor + 0x34) = zero;
            *(s32 *)(actor + 0x38) = zero;
            *(s32 *)(action + 0x44) = *(s32 *)(action + 0x80);
            *(s32 *)(action + 0x48) = *(s32 *)(action + 0x80 + 4);
            *(s32 *)(action + 0x4c) = *(s32 *)(action + 0x80 + 8);
            distance = func_020dddf0(action + 0x44, actor);
            if (**(u8 **)(actor + 0x118))
                *(s32 *)(actor + 0x78) = *(s32 *)(action + 0x3c);
            else
                *(s32 *)(actor + 0x78) = distance / 140;
            func_020ddd5c(actor);
            func_020d2bf0(actor, action + 0x44, *(s32 *)(action + 0x30), *(s32 *)(action + 0x34));
            {
                u8 *o;
                u8 *node = func_0205bad4(action);
                s32 flag, height;
                height = 0x20000;
                flag = 0;
                while (node) {
                    o = *(u8 **)node;
                    if (o && *(s32 *)(o + 4) != *(s32 *)(actor + 4))
                        height = *(s32 *)(o + 4);
                    if (o && *(u16 *)(o + 0x8e) == 0x353)
                        flag = 1;
                    node = *(u8 **)(node + 0x18);
                }
                *(s32 *)(action + 0x48) = height;
                if (*(u16 *)(actor + 0x90) == 0 && flag) {
                    *(s32 *)(actor + 0x2c) -= 0x20000;
                    *(s16 *)(actor + 0x92) = func_020ddcb0(actor, actor + 0x24);
                    func_020ddd8c(actor);
                }
            }
        } else if (action[0x75] == 1) {
            s32 v[3];
            s32 distance;
            *(s32 *)(actor + 0x30) = zero;
            *(s32 *)(actor + 0x34) = zero;
            *(s32 *)(actor + 0x38) = zero;
            func_0202bcd4(v, *(u16 *)(param + 0x38) & 255);
            v[1] = *(s32 *)(actor + 4);
            *(s32 *)(action + 0x44) = *(s32 *)((u8 *)v);
            *(s32 *)(action + 0x48) = *(s32 *)((u8 *)v + 4);
            *(s32 *)(action + 0x4c) = *(s32 *)((u8 *)v + 8);
            distance = func_020dddf0(action + 0x44, actor);
            if (**(u8 **)(actor + 0x118))
                *(s32 *)(actor + 0x78) = *(s32 *)(action + 0x3c);
            else
                *(s32 *)(actor + 0x78) = distance / 140;
            func_020ddd5c(actor);
            func_020d2bf0(actor, action + 0x44, *(s32 *)(action + 0x30), *(s32 *)(action + 0x34));
        } else if (action[0x75] == 3) {
            s32 v[3];
            s32 distance;
            *(s32 *)(actor + 0x30) = zero;
            *(s32 *)(actor + 0x34) = zero;
            *(s32 *)(actor + 0x38) = zero;
            func_0202bcd4(v, param[0x3a]);
            v[1] = *(s32 *)(actor + 4);
            *(s32 *)(action + 0x44) = *(s32 *)((u8 *)v);
            *(s32 *)(action + 0x48) = *(s32 *)((u8 *)v + 4);
            *(s32 *)(action + 0x4c) = *(s32 *)((u8 *)v + 8);
            distance = func_020dddf0(action + 0x44, actor);
            if (**(u8 **)(actor + 0x118))
                *(s32 *)(actor + 0x78) = *(s32 *)(action + 0x3c);
            else
                *(s32 *)(actor + 0x78) = distance / 140;
            func_020ddd5c(actor);
            func_020d2bf0(actor, action + 0x44, *(s32 *)(action + 0x30), *(s32 *)(action + 0x34));
        }
        if (*(u16 *)(action + 0x40) & 1)
            *(s32 *)(action + 0x48) = 0x20000;
        if (*(s32 *)(action + 0x38))
            *(s32 *)(action + 0x48) += *(s32 *)(action + 0x38) << 12;
        *(s32 *)(actor + 0x28) = *(s32 *)(action + 0x48);
        if (*(s32 *)(actor + 4) != *(s32 *)(actor + 0x28))
            func_0205baf8(actor);
        func_020d9e48(actor, action + 0x44);
        *(s16 *)(action + 0x1c) = 1;
    }
    if (*(s16 *)(action + 0x1c) == 1) {
        u8 ready = zero;
        s32 d;
        func_0205bc60(actor, &ready, 20);
        d = (*(s32 *)(actor + 0x28) - *(s32 *)(actor + 4)) >> 12;
        if (d < 0)
            d = -d;
        if (d < 8) {
            *(s32 *)(actor + 4) = *(s32 *)(actor + 0x28);
            *(s32 *)(actor + 0x34) = zero;
            ready++;
        }
        if (ready >= 2)
            func_020d4eb8(actor);
        else
            func_020020f8(actor, actor + 0x30, actor);
    }
}

