/* 7 functions from 0x0205FA44 to 0x020607F4 (main), found by ds-decomp. */
#include "common.h"
#include "actor_motion.h"
static inline s32 movement_speed(s32 state) {
 if(state==0x13ee) return 1200;
 return 2400;
}
extern u8 *data_02160244;
extern s32 *func_0202c5a0(u8 *);
extern s32 func_0202c5d8(u8 *);
extern s16 func_020265cc(void *);
extern void func_020d2bf0(u8 *, s32 *, s32, s32);

extern u8 *data_02160a6c;
extern u8 *data_02160a74;
extern void func_02025f84(u8 *, s32);
extern s32 _s32_div_f(s32, s32);
extern void func_020d907c(u32);
extern void func_020d9090(void);
extern u8 *data_02160260;

extern void func_02060408(u8 *);
extern void actor_set_anim_state(u8 *, s32, s32);
extern s32 func_0202cd5c(u8 *, u8 *, s32);
extern void func_02030b7c(u8 *, s32, s32);
extern void func_0202659c(u8 *, s32);
extern void func_02026608(u8 *);
extern void func_020d9da8(s32);
extern void func_020d9ea8(s32, s32);
extern s32 func_020230c8(u32, s32);
extern u8 *func_0205bad4(u8 *);
extern u32 func_0205bcb0(u8 *, u16);
extern u32 func_020db1f4(u8 *, u8 *, u8, s32);
extern void func_0210d27c(s32);
extern void func_020daefc(u8 *, u8 *, u8 *, s32, u8 *, s32, s32);
extern void func_020d3fe8(u8 *, u8 *, u8 *);
extern s32 func_020d3160(s32, s32, void *, s32);
extern void func_02030468(u8 *, s32);
extern void func_0206e7a0(s32, u8 *, void *, s32);
extern void func_020d56d8(u8 *, u8 *, s32, s32);
extern void func_020619c8(u32);
extern void func_020bfff4(u16);
void func_02060110(u8 *, u8 *, u8 *, s32, s32);
#pragma push
#pragma opt_loop_invariants off
void func_0205fa44(u8 *a0) {
    s32 zero = 0;
    u8 *r6 = *(u8 **)(a0 + 0x128);
    u8 *r7;
    u8 *r8 = zero;
    u8 *r9;
    u8 *arg0 = a0;
    s32 one = 1;
    u8 *sp10;
    u32 sp0c;
    s16 hitCount;
    u8 *target;
    u8 *event;
    s32 ok;
    s16 val;

    func_020d9da8(0x20);
    func_020d9ea8(8, 0x30);

    r9 = *(u8 **)(r6 + 8);
    sp10 = *(u8 **)(r6 + 0xc);

    if (*(s8 *)(r6 + 0xa7) < *(s32 *)(r6 + 0x3c)) {
        *(s8 *)(r6 + 0xa7) += 1;
    }
    r7 = 0;

    if (func_020230c8(*(u32 *)(r9 + 0x2c), 0x96) != 0) {
        r8 = func_0205bad4(r6);
        if (r8 != NULL) {
            void *first = *(void **)(r6 + 0);
            do {
                if (first == *(void **)(r8 + 0)) {
                    r7 = *(u8 **)(sp10 + 4);
                    break;
                }
                r8 = *(u8 **)(r8 + 0x18);
            } while (r8 != NULL);
        }
        if (r7 == NULL) {
            for (r8 = func_0205bad4(r6); r8 != NULL; r8 = *(u8 **)(r8 + 0x18)) {
                r7 = *(u8 **)(r8 + 0);
                if (r7 != NULL && *(void **)(r7 + 0x118) != NULL) {
                    break;
                }
            }
        }
    }

    if (*(s8 *)(r6 + 0xa7) == *(s32 *)(r6 + 0x3c)) {
        if (*(u8 *)(r9 + 7) != 8 && *(u8 *)(r9 + 7) != 0xa) {
            if (*(u16 *)(*(u8 **)data_02160244 + 0x7e) == 0) {
                for (r8 = func_0205bad4(r6); r8 != NULL; r8 = *(u8 **)(r8 + 0x18)) {
                    target = *(u8 **)(r8 + 0);
                    ok = zero;
                    if (target != NULL && *(void **)(target + 0x118) != NULL) {
                        if (r7 != NULL) {
                            if (target == r7) {
                                ok = one;
                            }
                        } else {
                            ok = one;
                        }
                    }
                    if (ok && target != NULL && *(void **)(*(u8 **)(target + 0x118) + 0x70) != NULL) {
                        u8 side = *(u8 *)(*(u8 **)(target + 0x118) + 0);
                        if (side == 0 && *(u8 *)(*(u8 **)(arg0 + 0x118) + 0) == 1) {
                            if (*(u16 *)(*(u8 **)data_02160244 + 0x7e) == 0) {
                                *(u8 *)(*(u8 **)data_02160244 + 0x6c) = 2;
                                goto set_7e;
                            }
                        } else if (side == 1 && *(u8 *)(*(u8 **)(arg0 + 0x118) + 0) == 0 &&
                                   *(u16 *)(*(u8 **)data_02160244 + 0x7e) == 0) {
                            func_020d907c((u32)(target + 0x1a8));
                            *(u8 *)(*(u8 **)data_02160244 + 0x6c) = one;
                        set_7e:
                            *(u16 *)(*(u8 **)data_02160244 + 0x7e) = one;
                        }
                    }
                }
                *(s16 *)(r6 + 0x1c) |= 2;
            }
        }
    }

    sp0c = func_0205bcb0(arg0, (u16)*(u32 *)(r6 + 0x34));
    if ((sp0c & 1) && !(*(s16 *)(r6 + 0x1c) & 1)) {
        *(s16 *)(r6 + 0x1c) |= 1;
        switch (*(u8 *)(r9 + 7)) {
        case 8:
            *(u32 *)(*(u8 **)data_02160244 + 0x84) = func_020db1f4(arg0, r9, *(u8 *)(sp10 + 0x43), 0x1ff);
            if (*(s16 *)(r6 + 0x90) != 0) {
                func_0210d27c(*(s16 *)(r6 + 0x90));
                *(s16 *)(r6 + 0x90) = zero;
            }
            *(u8 *)(*(u8 **)data_02160244 + 0x6c) = 4;
            *(u16 *)(*(u8 **)data_02160244 + 0x7e) = one;
            break;
        case 10:
            func_020daefc(arg0, arg0, r9, zero, r8, zero, zero);
            if (*(s16 *)(r6 + 0x90) != 0) {
                func_0210d27c(*(s16 *)(r6 + 0x90));
                *(s16 *)(r6 + 0x90) = zero;
            }
            break;
        default: {
            if (*(u8 *)(r9 + 0) != 5) {
                func_020d3fe8(arg0, func_0205bad4(r6), r9);
                func_020d3160(one, (u8)*(s16 *)(r9 + 0x16), sp10, (u8)*(u16 *)(arg0 + 0x90));
                val = (s16)func_020d3160(8, zero, NULL, zero);
                if (*(u8 *)(*(u8 **)(arg0 + 0x118) + 0) == 0 && val >= 2) {
                    func_02030468(*(u8 **)(arg0 + 0x118), 5);
                }
            }
            hitCount = zero;
            for (r8 = func_0205bad4(r6); r8 != NULL; r8 = *(u8 **)(r8 + 0x18)) {
                event = *(u8 **)(r8 + 0);
                ok = zero;
                if (event != NULL && *(void **)(event + 0x118) != NULL) {
                    if (r7 != NULL) {
                        if (event == r7) {
                            ok = one;
                        }
                    } else {
                        ok = one;
                    }
                }
                if (ok && event != NULL && *(void **)(*(u8 **)(event + 0x118) + 0x70) != NULL) {
                    if (*(u16 *)(r6 + 0x40) & 2) {
                        *(u16 *)(r8 + 4) |= 0x10;
                    }
                    func_020daefc(arg0, event, r9, zero, r8, zero, zero);
                    if (*(s16 *)(r6 + 0x90) != 0) {
                        func_0210d27c(*(s16 *)(r6 + 0x90));
                    }
                    if (*(u8 *)(r9 + 0) == 5) {
                        struct {
                            s32 f00;
                            s32 f04;
                            s32 f08;
                            u8 f0c;
                            u8 pad0d;
                            u16 f0e;
                            u8 f10;
                            u8 pad11;
                            u16 f12;
                            u8 f14;
                        } eff;
                        s16 id = *(s16 *)(r9 + 0x16);
                        u8 q;
                        eff.f14 = id % 10;
                        q = (u8)(u16)(id / 10);
                        eff.f0c = zero;
                        eff.f0e = zero;
                        eff.f10 = zero;
                        eff.f12 = zero;
                        eff.f00 = zero;
                        eff.f04 = zero;
                        eff.f08 = zero;
                        func_0206e7a0(q, event, &eff, zero);
                        if (*(u8 *)(r9 + 0x1e) & 1) {
                            func_0210d27c(*(u8 *)(r9 + 0x1e));
                        }
                    }
                    hitCount++;
                    func_020d56d8(arg0, event, zero, one);
                    func_020d56d8(arg0, event, zero, 2);
                    if (*(u8 *)(*(u8 **)(event + 0x118) + 0) == 1) {
                        func_02060110(event, r9, r8, one, (s32)r6);
                    }
                }
            }
            if (*(u8 *)(r9 + 0) != 5 && *(u8 *)(*(u8 **)(arg0 + 0x118) + 0) == 0 && hitCount != 0) {
                func_02030468(*(u8 **)(arg0 + 0x118), one);
            }
            if (*(s16 *)(r6 + 0x90) != 0) {
                *(s16 *)(r6 + 0x90) = zero;
            }
            break;
        }
        }
    }

    if (sp0c & 2) {
        actor_set_anim_state(arg0, zero, zero);
        *(s16 *)(r6 + 0x1c) |= 4;
    }

    if (*(s16 *)(r6 + 0x1c) & 2) {
        func_020d9090();
        *(u16 *)(*(u8 **)data_02160244 + 0x7e) += 2;
        if (*(u16 *)(*(u8 **)data_02160244 + 0x7e) > 10) {
            *(u16 *)(*(u8 **)data_02160244 + 0x7e) = 10;
        }
        if (*(u32 *)(*(u8 **)data_02160244 + 0x84) != 0) {
            func_020619c8(*(u32 *)(*(u8 **)data_02160244 + 0x84));
            *(u32 *)(*(u8 **)data_02160244 + 0x84) = zero;
        }
    }

    if (*(s16 *)(r6 + 0x1c) & 4) {
        s16 wait = *(s16 *)(r6 + 0xa4);
        *(s32 *)(r6 + 0x14) += 1;
        if (wait == 0) {
            *(u16 *)(*(u8 **)data_02160244 + 0x7e) = zero;
            *(s8 *)(r6 + 0xa7) = zero;
            func_020bfff4(*(u16 *)(arg0 + 0x90));
            if (*(u8 *)(*(u8 **)(arg0 + 0x118) + 0) == 0) {
                *(u16 *)(r6 + 0x1e) |= 0x100;
                *(s32 *)(r6 + 0x24) = 0x12b;
            } else if (*(u8 *)(*(u8 **)(arg0 + 0x118) + 0) == 1) {
                *(s32 *)(r6 + 0x24) = 0x270f;
            }
        } else if (*(s32 *)(r6 + 0x14) > wait) {
            *(u16 *)(*(u8 **)data_02160244 + 0x7e) = zero;
            *(s8 *)(r6 + 0xa7) = zero;
            func_020bfff4(*(u16 *)(arg0 + 0x90));
            if (*(u8 *)(*(u8 **)(arg0 + 0x118) + 0) == 0) {
                *(u16 *)(r6 + 0x1e) |= 0x100;
                *(s32 *)(r6 + 0x24) = 0x12b;
            } else if (*(u8 *)(*(u8 **)(arg0 + 0x118) + 0) == 1) {
                *(s32 *)(r6 + 0x24) = 0x270f;
            }
            *(s32 *)(r6 + 0x14) = zero;
        }
    }
}
#pragma pop
/* Apply skill knockback and launch reactions, then set the falling actor's damage bonus. */
void func_02060110(u8 *actor, u8 *skill, u8 *hitResult, s32 hitIndex, s32 collisionMode) {
    u8 *fall = *(u8 **)(actor + BATTLE_ACTOR_FALL);
    u8 *actionContext = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    s32 allowMovement;

    if (fall == NULL) {
        return;
    }

    allowMovement = 1;
    if (hitIndex == 0 && *(s32 *)(*(u8 **)(actor + 0x118) + 4) >= 1 && (*(u32 *)(*(u8 **)(actor + 0x118) + 0x8c) & 0x20)) {
        allowMovement = 0;
    }

    if (!(*(u8 *)(*(u8 **)(actor + 0x118) + 0x64) & 2) && func_0202cd5c(actor, skill, collisionMode) != 0 && allowMovement != 0) {
        *(s32 *)(actionContext + 0x24) = 0x13ec;
        if (!(*(u32 *)(*(u8 **)(actor + 0x118) + 0x78) & 0x20)) {
            actor_set_anim_state(actor, 9, 0);
        }
        if (*(u32 *)(skill + 8) & 0x40) {
            *(u16 *)(actionContext + 0x1e) |= 0x400;
        }
        *(u16 *)(actionContext + 0x1e) |= 0x10;
        *(u8 *)(actionContext + 0x7c) = 0;
    } else {
        func_02030b7c(actor, 1, 0x1ff);
    }

    if (!(*(u8 *)(*(u8 **)(actor + 0x118) + 0x64) & 1) && (*(u32 *)(skill + 8) & 1) && allowMovement != 0) {
        *(s32 *)(actionContext + 0x24) = 0x13ec;
        if (!(*(u32 *)(*(u8 **)(actor + 0x118) + 0x78) & 0x20)) {
            actor_set_anim_state(actor, 9, 0);
        }
        func_0202659c(fall, 1);
        *(u16 *)(actionContext + 0x1e) |= 0x10;
    }

    if ((*(u32 *)(skill + 8) & 1) || *(u16 *)(fall + 0) != 3) {
        return;
    }

    *(s32 *)(actionContext + 0x24) = 0x13ec;
    func_02026608(fall);
    *(u16 *)(actionContext + 0x1e) |= 0x10;

    if (*(u32 *)(*(u8 **)(actor + 0x118) + 0x90) & 2) {
        return;
    }
    if (*(u32 *)(*(u8 **)(actor + 0x118) + 0x78) & 0x800000) {
        *(s16 *)(fall + 0x10) = 0;
        return;
    }
    if (hitResult == NULL) {
        return;
    }

    if (*(s16 *)(fall + 2) == 1) {
        *(s16 *)(fall + 0x10) = *(s32 *)(hitResult + 8) / 2;
    } else if (*(s16 *)(fall + 2) >= 2) {
        *(s16 *)(fall + 0x10) = (*(s32 *)(hitResult + 8) * 75) / 100;
    }

    if (data_02160244[0x10c] == 1) {
        *(s16 *)(fall + 0x10) += (s16)(*(s16 *)(actor + 0x1c6) / 2);
    }
}

void func_02060328(u8 *actor)
{
    /* Clear statuses, select the defeated animation, and remove the unit from battle. */
    u8 *actionContext = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    u32 flags = *(u32 *)(actor + BATTLE_ACTOR_FLAGS);
    s32 zero = 0;

    if (flags & BATTLE_ACTOR_FLAG_SPECIAL_STATUS) {
        *(u32 *)(actor + BATTLE_ACTOR_FLAGS) = flags & ~BATTLE_ACTOR_FLAG_SPECIAL_STATUS;
        *(u16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0xbc) = zero;
    }
    if (*(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_SETUP_UNIT_STATUS) != 0) {
        func_02060408(actor);
        *(u16 *)(actor + 0x8a) = 0x7fff;
        actor_set_anim_state(actor, BATTLE_DEFEAT_ANIMATION, zero);
        *(u32 *)(actor + 0xf8) = zero;
    }
    if (*(data_02160260 + 0x8c) != 1 || *(u16 *)(actor + BATTLE_ACTOR_UNIT_ID) != 1) {
        if (*(u8 *)(actor + ACTOR_ANIMATION_STATE) != BATTLE_DEFEAT_ANIMATION) {
            *(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + ACTOR_ANIMATION_UNIT_ENABLED) = 1;
            actor_set_anim_state(actor, BATTLE_DEFEAT_ANIMATION, zero);
            *(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + ACTOR_ANIMATION_UNIT_ENABLED) = zero;
        }
    }
    *(u32 *)(actionContext + BATTLE_DEFEAT_ACTION_FLAGS) &= ~BATTLE_DEFEAT_ACTION_ACTIVE;
    *(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + ACTOR_ANIMATION_UNIT_ENABLED) = zero;
    *(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_HP) = zero;
}

/* Clear the actor's removable battle statuses in the original cleanup order. */
void func_02060408(u8 *actor) {
func_02025f84(actor,0x85);
func_02025f84(actor,0x86);
func_02025f84(actor,0x87);
func_02025f84(actor,0x88);
func_02025f84(actor,0x89);
func_02025f84(actor,0x8a);
func_02025f84(actor,0x8c);
func_02025f84(actor,0x8d);
func_02025f84(actor,0x8e);
func_02025f84(actor,0x8f);
func_02025f84(actor,0x90);
func_02025f84(actor,0x91);
func_02025f84(actor,0x92);
func_02025f84(actor,0x93);
func_02025f84(actor,0x94);
func_02025f84(actor,0x95);
func_02025f84(actor,0x96);
func_02025f84(actor,0x97);
func_02025f84(actor,0x98);
func_02025f84(actor,0x99);
func_02025f84(actor,0x9a);
func_02025f84(actor,0x9b);
func_02025f84(actor,0x9c);
func_02025f84(actor,0x9e);
func_02025f84(actor,0x9d);
func_02025f84(actor,0xa5);
func_02025f84(actor,0xad);
func_02025f84(actor,0xae);
}

void func_02060560(u8 *actor) {
    /* Clear this actor's selected ailments and stat penalties through status cleanup. */
    func_02025f84(actor, 0x85);
    func_02025f84(actor, 0x86);
    func_02025f84(actor, 0x87);
    func_02025f84(actor, 0x88);
    func_02025f84(actor, 0x89);
    func_02025f84(actor, 0x8d);
    func_02025f84(actor, 0x8f);
    func_02025f84(actor, 0x91);
    func_02025f84(actor, 0x93);
    func_02025f84(actor, 0x95);
    func_02025f84(actor, 0x97);
    func_02025f84(actor, 0x9b);
    func_02025f84(actor, 0xae);
}

#pragma opt_propagation off
/* Focus the battle camera on the average actor position with an eight-unit height offset. */
void func_02060604(void)
{
    s32 totalX;
    s32 totalY;
    s32 *positionX;
    s32 totalZ;
    u8 *actor;
    u8 *battleUi;
    s16 actorCount;
    if ((*((u16 *)(data_02160a6c + BATTLE_SCENE_COUNT_C0))) == 0)
    {
        return;
    }
    actor = *((u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8));
    totalX = 0;
    totalY = 0;
    totalZ = 0;
    actorCount = 0;
    while (actor != NULL)
    {
        actor = (s32 *)actor;
        positionX = actor;
        totalX += *positionX;
        totalY += *((s32 *)(actor + ACTOR_POSITION_Y));
        totalZ += *((s32 *)(actor + ACTOR_POSITION_Z));
        actor = *((u8 **)(actor + BATTLE_ACTOR_NEXT_B8));
        actorCount++;
    }

    battleUi = data_02160a74;
    *((s32 *)(battleUi + BATTLE_CENTROID_FOCUS_X)) = _s32_div_f(totalX, actorCount);
    *((s32 *)(battleUi + BATTLE_CENTROID_FOCUS_Y)) = _s32_div_f(totalY, actorCount) + BATTLE_CENTROID_HEIGHT_BIAS;
    *((s32 *)(battleUi + BATTLE_CENTROID_FOCUS_Z)) = _s32_div_f(totalZ, actorCount);
    func_020d907c((u32)(data_02160a74 + BATTLE_CENTROID_FOCUS_X));
    func_020d9090();
}
#pragma opt_propagation on
/* Move an actor back toward its formation slot and adjust its vertical motion. */
void func_020606bc(u8 *actor) {
    u8 *commandState = *(u8 **)(actor + ACTOR_RESOURCE_128);
    s32 formationPosition[3]; s32 *sourcePosition; s32 formationSlot; s32 headingOrHeight;
    if (data_02160244[0x10d] == 1) return;
    sourcePosition = func_0202c5a0(actor);
    formationPosition[0] = sourcePosition[0]; formationPosition[1] = sourcePosition[1]; formationPosition[2] = sourcePosition[2];
    if (*(s32 *)(commandState + ACTOR_COMMAND_STATE) == 0x13ee) {
        *(s32 *)(actor + ACTOR_MOVE_SPEED) = ACTOR_RETURN_SPEED_SLOW;
        func_020ddd5c(actor);
    } else {
        *(s32 *)(actor + ACTOR_MOVE_SPEED) = ACTOR_RETURN_SPEED_FAST;
        func_020ddd5c(actor);
    }
    formationSlot = func_0202c5d8(actor);
    if (formationSlot == 0) formationSlot = 1;
    headingOrHeight = (formationSlot * ACTOR_FORMATION_ANGLE_STEP) % ACTOR_FORMATION_FULL_TURN;
    if (formationSlot == 0) func_020d2bf0(actor, formationPosition, 0, 0);
    else func_020d2bf0(actor, formationPosition, headingOrHeight, 16);
    headingOrHeight = (func_020265cc(*(void **)(actor + ACTOR_RESOURCE_124)) * ACTOR_FORMATION_HEIGHT_STEP + ACTOR_FORMATION_BASE_HEIGHT) << 12;
    formationPosition[1] = headingOrHeight;
    if (*(s32 *)(actor + ACTOR_POSITION_Y) != headingOrHeight) {
        if (*(s32 *)(actor + ACTOR_POSITION_Y) < headingOrHeight) {
            func_0206ea84(ACTOR_FORMATION_RETURN_EFFECT, *(u16 *)(actor + ACTOR_INSTANCE_ID), 0);
            func_020265d4(*(void **)(actor + ACTOR_RESOURCE_124), (*(s32 *)(actor + ACTOR_POSITION_Y) >> 12) - ACTOR_FORMATION_BASE_HEIGHT);
        } else {
            func_0206ea84(ACTOR_FORMATION_RETURN_EFFECT, *(u16 *)(actor + ACTOR_INSTANCE_ID), 1);
            func_02026608(*(void **)(actor + ACTOR_RESOURCE_124));
        }
    }
    *(s32 *)(commandState + ACTOR_COMMAND_STATE) = 0x13ed;
}

