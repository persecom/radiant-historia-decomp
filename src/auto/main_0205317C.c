/* 8 functions from 0x0205317C to 0x02054118 (main), found by ds-decomp. */
#include "common.h"
#include "actor_motion.h"
extern u8 *data_02155984,*data_02160204;
extern s16 gSinCosTable[];
int func_0205428c(void *);
int func_02054800(void *);
int func_02054a94(void *);
void func_0205530c(void *);
u16 func_020ddc8c(void *,void *);
int func_020ef4c8(void *);
void func_0205440c(void *,int);

extern s32 func_02054e14(void *);
extern s32 func_020552e4(void *);
typedef struct { s32 x, y, z; } Vec3_0205366c;
extern u8 *data_021600ac;
extern s32 func_0210c2f4(void *, void *);
extern void func_02052240(void *);
extern s32 func_02054330(void *);
extern s32 func_020541d8(void *);
extern void func_02054d5c(void *);
extern void func_020546c0(void *, s32);
extern void func_02055564(void *, s32);
extern void func_020477dc(void *, s32, s32);

/* Field NPC interact: if player is in range, run approach/talk behavior by action type. */
void func_0205317c(u8 *obj) {
    u8 *state = *(u8 **)(obj + 0xd0);
    int three = 3, zero = 0;
    if (*(u16 *)(state + 0x26) == 22 || *(u16 *)(state + 0x26) == 201)
        return;
    if (!func_02054330(obj)) {
        if (func_0205428c(obj)) {
            state[1] = 2;
            func_02054d5c(obj);
        } else {
            state[1] = 1;
            func_020477dc(obj, 2, 1);
        }
        return;
    }
    if (state[0xd])
        return;
    switch (*(u16 *)(state + 0x26)) {
    case 12:
        if (func_02054800(obj) == 1) {
            *(u16 *)(state + 4) = zero;
            *(u16 *)(state + 6) = zero;
            state[1] = 5;
        }
        break;
    case 13:
        func_0205530c(obj);
        break;
    case 14:
        if (func_02054a94(obj) == 1) {
            *(u16 *)(state + 4) = zero;
            *(u16 *)(state + 6) = zero;
            state[1] = 5;
        }
        break;
    case 32:
    case 33:
    case 34:
        if (*(u16 *)(state + 6) == 0) {
            u16 angle = func_020ddc8c(*(void **)(data_021600ac + 0x68), obj);
            if ((u16)(angle + (u16)*(s32 *)(data_02155984 + 0x94)) < 0x8000) {
                *(s32 *)obj = *(s32 *)(obj + 0x18) + gSinCosTable[((*(s32 *)(data_02155984 + 0x94) + 0x3ffc) % 65536 >> 4) * 2] * 112;
                *(s32 *)(obj + 8) = *(s32 *)(obj + 0x20) + gSinCosTable[((*(s32 *)(data_02155984 + 0x94) + 0x3ffc) % 65536 >> 4) * 2 + 1] * 112;
            } else {
                *(s32 *)obj = *(s32 *)(obj + 0x18) + gSinCosTable[((*(s32 *)(data_02155984 + 0x94) + 0xbff4) % 65536 >> 4) * 2] * 112;
                *(s32 *)(obj + 8) = *(s32 *)(obj + 0x20) + gSinCosTable[((*(s32 *)(data_02155984 + 0x94) + 0xbff4) % 65536 >> 4) * 2 + 1] * 112;
            }
            *(s32 *)(obj + 4) = func_020ef4c8(obj + 0x18);
            *(s32 *)(state + 0x10) = *(s32 *)(obj + 4);
            *(s32 *)(state + 0x14) = 0xc000;
            func_0205440c(obj, 1);
            *(u32 *)(obj + 0xac) &= ~1;
            *(Vec3_0205366c *)(obj + 0x24) = *(Vec3_0205366c *)(obj + 0x18);
            *(u16 *)(state + 6) = 1;
        } else if (*(u16 *)(state + 0x26) == 34) {
            if (func_02054a94(obj) == 1) {
                *(u16 *)(state + 4) = zero;
                state[1] = three;
            }
        } else if (func_02054800(obj) == 1) {
            *(u16 *)(state + 4) = zero;
            state[1] = three;
        }
        break;
    case 42:
    case 43:
    case 44:
        if (*(u16 *)(state + 6) == 0) {
            s32 y = *(s32 *)(obj + 4) + 0x60000;
            *(s32 *)obj = *(s32 *)(obj + 0x18);
            *(s32 *)(obj + 4) = y;
            *(s32 *)(obj + 8) = *(s32 *)(obj + 0x20);
            func_0205440c(obj, 1);
            *(u32 *)(obj + 0xac) &= ~1;
            *(s32 *)(state + 0x10) = func_020ef4c8(obj);
            *(u16 *)(state + 6) = 1;
        } else if (*(u16 *)(state + 0x26) == 42) {
            if (func_02054800(obj) == 1) {
                *(u16 *)(state + 4) = zero;
                state[1] = three;
            }
        } else if (*(u16 *)(state + 0x26) == 44) {
            if (func_02054a94(obj) == 1) {
                *(u16 *)(state + 4) = zero;
                state[1] = three;
            }
        } else
            func_0205530c(obj);
        break;
    case 101:
    case 102:
    case 103:
    case 104:
        if (*(u16 *)(state + 6) == 0) {
            u8 *other_obj = *(u8 **)(data_02160204 + 0xe8);
            while (other_obj) {
                if (*(u8 **)(other_obj + 0xd0) && other_obj != obj) {
                    if (func_0210c2f4(obj, other_obj) < (*(u16 *)(state + 0x22) << 12)) {
                        u8 *other_state = *(u8 **)(other_obj + 0xd0);
                        if (other_state[0x25] == 71 || other_state[0x25] == 81) {
                            other_state[1] = three;
                            *(Vec3_0205366c *)other_obj = *(Vec3_0205366c *)obj;
                        }
                    }
                }
                other_obj = *(u8 **)(other_obj + 0x134);
            }
            *(u16 *)(state + 6) = 1;
        } else if (*(u16 *)(state + 0x26) == 102) {
            if (func_02054800(obj) == 1) {
                *(u16 *)(state + 4) = zero;
                *(u16 *)(state + 6) = zero;
                state[1] = 5;
            }
        } else if (*(u16 *)(state + 0x26) == 104) {
            if (func_02054a94(obj) == 1) {
                *(u16 *)(state + 4) = zero;
                *(u16 *)(state + 6) = zero;
                state[1] = 5;
            }
        } else if (*(u16 *)(state + 0x26) == 103)
            func_0205530c(obj);
        break;
    case 22:
        break;
    case 50:
        break;
    case 51:
        break;
    case 52:
        break;
    case 53:
        break;
    case 61:
        break;
    case 71:
        break;
    case 81:
        break;
    case 91:
        break;
    case 124:
        break;
    case 122:
        break;
    case 133:
        break;
    case 62:
        break;
    case 73:
        break;
    case 82:
        break;
    case 83:
        break;
    case 93:
        break;
    case 112:
        break;
    case 123:
        break;
    case 132:
        break;
    }
}

/* Reset distant actors to home or roam between destinations while reacting to the player. */
void func_0205366c(u8 *actor) {
    u8 *behavior = *(u8 **)(actor + ACTOR_BEHAVIOR);

    switch (behavior[ACTOR_ROAM_MODE]) {
        case 0:
            if (func_0210c2f4(actor, *(void **)(data_021600ac + ACTOR_WORLD_PLAYER)) > ACTOR_ROAM_MAX_PLAYER_DISTANCE ||
                func_0210c2f4(actor + ACTOR_HOME_POSITION, *(void **)(data_021600ac + ACTOR_WORLD_PLAYER)) > ACTOR_ROAM_MAX_PLAYER_DISTANCE) {
                *(ActorMotionVec3 *)actor = *(ActorMotionVec3 *)(actor + ACTOR_HOME_POSITION);
                func_02052240(actor);
                behavior[ACTOR_ROAM_STATE] = 1;
                if (*(u16 *)(behavior + ACTOR_ROAM_ACTION) == 0x20 || *(u16 *)(behavior + ACTOR_ROAM_ACTION) == 0x21 ||
                    *(u16 *)(behavior + ACTOR_ROAM_ACTION) == 0x2a || *(u16 *)(behavior + ACTOR_ROAM_ACTION) == 0x2b) {
                    *(u16 *)(behavior + 6) = 0;
                }
            } else {
                behavior[ACTOR_ROAM_STATE] = 1;
            }
            break;

        case 1:
            if (func_02054330(actor) != 0) {
                behavior[ACTOR_ROAM_STATE] = 3;
                *(u16 *)(behavior + 4) = 0;
                behavior[ACTOR_ROAM_ALERTED] = 1;
                return;
            }
            if (func_020541d8(actor) != 0) {
                behavior[ACTOR_ROAM_STATE] = 2;
                *(u16 *)(behavior + 4) = 0;
                behavior[ACTOR_ROAM_ALERTED] = 1;
                func_02054d5c(actor);
                return;
            }
            if (behavior[ACTOR_BEHAVIOR_MOVING] == 0) {
                if (behavior[ACTOR_ROAM_DESTINATION_CYCLE] == 0) {
                    *(ActorMotionVec3 *)(actor + ACTOR_DESTINATION) = *(ActorMotionVec3 *)(actor + ACTOR_HOME_POSITION);
                } else {
                    func_020546c0(actor, *(u16 *)(behavior + ACTOR_ROAM_RADIUS) / 3);
                }
                behavior[ACTOR_ROAM_DESTINATION_CYCLE] = (u8)(behavior[ACTOR_ROAM_DESTINATION_CYCLE] + 1) % 3;
            }
            func_02055564(actor, behavior[ACTOR_ROAM_SPEED]);
            if (func_0210c2f4(actor, actor + ACTOR_HOME_POSITION) < (behavior[ACTOR_ROAM_SPEED] << 12)) {
                func_020477dc(actor, 2, 1);
                behavior[ACTOR_ROAM_STATE] = 1;
            }
            if (behavior[ACTOR_BEHAVIOR_MOVING] == 0) {
                behavior[ACTOR_ROAM_STATE] = 1;
            }
            break;
    }
}

extern u8 *data_02160200;
extern void func_02052844(void *, s32, s32);
extern void func_02053fdc(void *);
extern void func_02054118(void *);
extern void func_02054018(void *);
#pragma push
#pragma opt_dead_assignments off
void func_02053824(u8 *p) {
    u8 *ctx = *(u8 **)(p + 0xd0);
    if ((*(u32 *)(data_02160200 + 0x160) & 0x400) == 0 &&
        *(u16 *)(p + 0x8e) != 0x1f5 &&
        (ctx[0x25] != 0x51 || *(u16 *)(ctx + 6) == 2) &&
        (ctx[0x25] != 0x47 || *(u16 *)(ctx + 6) == 2) &&
        ctx[0x25] != 0x16 && ctx[0x25] != 0x15) {
        if (ctx[0xd] == 1) {
            *(u32 *)(ctx + 0x10) = *(u32 *)(p + 4);
            *(u32 *)(ctx + 0x14) = 0x8000;
            ctx[0xd] = 2;
            func_02052844(p, 0, -1);
            func_02052844(p, 0, 0);
            return;
        }
        if (ctx[0xd] == 2) {
            *(s32 *)(p + 4) += *(s32 *)(ctx + 0x14);
            *(s32 *)(ctx + 0x14) -= 0x1700;
            if (*(s32 *)(p + 4) <= *(s32 *)(ctx + 0x10)) {
                *(s32 *)(p + 4) = *(s32 *)(ctx + 0x10);
                ctx[0xd] = 0;
                *(s32 *)(ctx + 0x14) = 0;
            }
            return;
        }
    }
    ctx[0xd] = 0;
    switch (*(u16 *)(ctx + 0x26)) {
    case 0x16:
        switch (*(u16 *)(ctx + 6)) {
        case 0:
            if ((*(u32 *)(data_02160200 + 0x160) & 0x400) != 0) return;
            if (func_02054330(p) != 0) {
                *(u16 *)(ctx + 6) = 1;
                ctx[1] = 6;
                func_02052844(p, 2, 0);
            }
            break;
        case 1: {
            u8 *target = *(u8 **)(data_021600ac + 0x68);
            if ((*(u32 *)(data_02160200 + 0x160) & 0x400) != 0) return;
            if (func_0205428c(p) == 0) {
                if (*(u16 *)(ctx + 0x26) % 10 != 4)
                    *(u16 *)(ctx + 6) = 2;
                else {
                    *(u16 *)(ctx + 6) = 4;
                    *(u16 *)(p + 0x92) = func_020ddc8c(p, target);
                }
            } else if (func_020541d8(p) != 0) {
                *(u16 *)(ctx + 6) = 3;
                ctx[0xd] = 1;
            } else
                func_020477dc(p, 2, 1);
            break;
        }
        case 2: {
            u8 *target = *(u8 **)(data_021600ac + 0x68);
            if (target == 0) return;
            {
                u32 r = *(u16 *)(ctx + 0x20);
                if (func_0210c2f4(p, target) > (s32)((r + (r >> 2)) << 12)) {
                    *(u16 *)(ctx + 6) = 0;
                    ctx[1] = 1;
                    func_02052844(p, 1, 0);
                    func_020477dc(p, 2, 1);
                } else {
                    if (func_020541d8(p) != 0) {
                        *(u16 *)(ctx + 6) = 3;
                        return;
                    }
                    if (func_02054800(p) == 1) {
                        *(u16 *)(ctx + 4) = 0;
                        *(u16 *)(ctx + 6) = 0;
                        ctx[1] = 5;
                    }
                    if (func_02054330(p) != 0) *(u16 *)(ctx + 6) = 1;
                }
            }
            break;
        }
        case 3:
            func_0205530c(p);
            if (func_02054330(p) == 0) *(u16 *)(ctx + 6) = 1;
            break;
        case 4:
            if (func_02054a94(p) == 1) {
                *(u16 *)(ctx + 4) = 0;
                *(u16 *)(ctx + 6) = 0;
                ctx[1] = 5;
            }
            break;
        }
        break;
    case 0x20: case 0x21: case 0x22:
        if (*(u16 *)(ctx + 6) != 1)
            break;
        func_02055564(p, 6);
        *(s32 *)(p + 4) += *(s32 *)(ctx + 0x14);
        *(s32 *)(ctx + 0x14) -= 0x1700;
        if (*(s32 *)(p + 4) <= *(s32 *)(ctx + 0x10))
            *(s32 *)(p + 4) = *(s32 *)(ctx + 0x10);
        if (ctx[8] == 0) {
            *(u16 *)(ctx + 6) = 2;
            func_0205440c(p, 1);
            func_020477dc(p, 2, 1);
            return;
        }
    case 0x2a: case 0x2b: case 0x2c:
        if (*(u16 *)(ctx + 6) == 1) {
            *(s32 *)(p + 4) += *(s32 *)(ctx + 0x14);
            *(s32 *)(ctx + 0x14) -= 0x1700;
            if (*(s32 *)(p + 4) <= *(s32 *)(ctx + 0x10)) {
                *(s32 *)(p + 4) = *(s32 *)(ctx + 0x10);
                func_0205440c(p, 1);
                *(u16 *)(ctx + 6) = 2;
            }
        }
        break;
    case 50: break; case 51: break; case 52: break; case 53: break;
    case 61: break; case 62: break; case 71: break; case 73: break;
    case 81: break; case 82: break; case 83: break;
    case 93: break;
    case 101: break; case 102: break; case 103: break;
    case 112: break; case 122: break; case 123: break;
    case 131: break;
    case 132: break; case 133: break;
    case 0x5c: break;
    case 0xc9:
        if (*(u16 *)(ctx + 6) == 0) {
            u32 flags = *(u32 *)(*(u8 **)(data_021600ac + 0x68) + 0xac);
            if ((flags & 0x10) != 0 || (flags & 0x80) != 0) {
                *(u16 *)(ctx + 6) = 1;
                func_02052844(p, 0, 0);
                *(u16 *)(ctx + 4) = 1;
            }
            func_02053fdc(ctx);
            func_02054118(p);
            func_02054018(p);
        } else {
            if (func_02054800(p) == 1) {
                *(u16 *)(ctx + 4) = 0;
                *(u16 *)(ctx + 6) = 0;
                ctx[1] = 5;
            }
            if (func_0210c2f4(p, p + 0x18) > (*(u16 *)(ctx + 0x1c) << 12)) {
                *(u16 *)(ctx + 4) = 0;
                *(u16 *)(ctx + 6) = 0;
                ctx[1] = 4;
            }
        }
        break;
    }
}
#pragma pop
void func_02053d90(u8 *actor) {
    /* Update roaming, return-home movement, and delayed reactions to the player. */
    u8 *behavior = *(u8 **)(actor + ACTOR_BEHAVIOR);

    switch (behavior[ACTOR_ROAM_MODE]) {
        case 0:
            if (func_0210c2f4(actor, *(void **)(data_021600ac + ACTOR_WORLD_PLAYER)) > ACTOR_ROAM_MAX_PLAYER_DISTANCE ||
                func_0210c2f4(actor + ACTOR_HOME_POSITION, *(void **)(data_021600ac + ACTOR_WORLD_PLAYER)) > ACTOR_ROAM_MAX_PLAYER_DISTANCE) {
                *(ActorMotionVec3 *)actor = *(ActorMotionVec3 *)(actor + ACTOR_HOME_POSITION);
                func_02052240(actor);
                behavior[ACTOR_ROAM_STATE] = 1;
                if (*(u16 *)(behavior + ACTOR_ROAM_ACTION) == 0x20 || *(u16 *)(behavior + ACTOR_ROAM_ACTION) == 0x21 ||
                    *(u16 *)(behavior + ACTOR_ROAM_ACTION) == 0x2a || *(u16 *)(behavior + ACTOR_ROAM_ACTION) == 0x2b) {
                    *(u16 *)(behavior + ACTOR_ROAM_ACTION_PHASE) = 0;
                }
            } else {
                behavior[ACTOR_ROAM_STATE] = 1;
            }
            break;

        case 1:
            if (behavior[ACTOR_ROAM_TIMER] >= ACTOR_ROAM_REACTION_DELAY) {
            if (func_02054330(actor) != 0) {
                behavior[ACTOR_ROAM_STATE] = 3;
                *(u16 *)(behavior + ACTOR_ROAM_PHASE) = 0;
                behavior[ACTOR_ROAM_ALERTED] = 1;
                behavior[ACTOR_ROAM_TIMER] = 0;
                return;
            }
            if (func_020541d8(actor) != 0) {
                behavior[ACTOR_ROAM_STATE] = 2;
                *(u16 *)(behavior + ACTOR_ROAM_PHASE) = 0;
                behavior[ACTOR_ROAM_ALERTED] = 1;
                behavior[ACTOR_ROAM_TIMER] = 0;
                func_02054d5c(actor);
                return;
            }
            }
            if (behavior[ACTOR_BEHAVIOR_MOVING] == 0) {
                if (behavior[ACTOR_ROAM_DESTINATION_CYCLE] == 0) {
                    *(ActorMotionVec3 *)(actor + ACTOR_DESTINATION) = *(ActorMotionVec3 *)(actor + ACTOR_HOME_POSITION);
                } else {
                    func_020546c0(actor, *(u16 *)(behavior + ACTOR_ROAM_RADIUS) / 3);
                }
                behavior[ACTOR_ROAM_DESTINATION_CYCLE] = (u8)(behavior[ACTOR_ROAM_DESTINATION_CYCLE] + 1) % 3;
            }
            func_02055564(actor, behavior[ACTOR_ROAM_SPEED]);
            if (func_0210c2f4(actor, actor + ACTOR_HOME_POSITION) < (behavior[ACTOR_ROAM_SPEED] << 12)) {
                func_020477dc(actor, 2, 1);
                behavior[ACTOR_ROAM_STATE] = 1;
            }
            if (behavior[ACTOR_BEHAVIOR_MOVING] == 0) {
                behavior[ACTOR_ROAM_STATE] = 1;
            }
            break;
    }
    if (behavior[ACTOR_ROAM_TIMER] <= ACTOR_ROAM_TIMER_LIMIT) behavior[ACTOR_ROAM_TIMER]++;
}

