/* 17 functions from 0x0205B710 to 0x0205C65C (main), found by ds-decomp. */
#include "common.h"
extern void func_020ddd5c(void *);
#include "actor_motion.h"
#include "battle_bounds.h"
typedef ActorMotionVec3 Vec5C04C;
extern s16 gSinCosTable[];

typedef struct Unk0205B710_Sub {
    u8 *unk00;
    u8 pad04[0x2a];
    s16 unk2e;
    u8 pad30[0x22];
    s16 unk52;
} Unk0205B710_Sub;

typedef struct Unk0205B710 {
    u8 pad00[0x4];
    s32 unk04;
    u8 pad08[0x20];
    s32 unk28;
    u8 pad2c[0x4];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3c[0xec];
    Unk0205B710_Sub *unk128;
} Unk0205B710;

extern void func_020d4eb8();
extern void func_020d2b78(void *arg0, void *arg1, s32 arg2, s32 arg3);
extern void *func_02022494(void *arg0, s32 arg1);
extern s32 func_020dddfc(void *arg0, void *arg1, s32 arg2);
extern void func_020020f8(void *arg0, void *arg1, void *arg2);
extern void func_020bfd78(s32, s32, s32, s32, s32, void *, s32, s32);
extern u8 *data_02160a6c;
extern u32 gLcgState[3];
extern u8 *func_02022558();
extern void func_02025f84(void *, s32);
/* Apply HP/MP regeneration or consume one turn of a timed status, reporting whether it was active. */
s32 func_0205b710(u8 *actor, s32 statusId)
{
    u8 *status;

    if (actor == NULL) {
        return 0;
    }
    if (*(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x70) == 0) {
        return 0;
    }
    status = func_02022558(*(void **)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x60), statusId);
    if (status != NULL) {
        switch (*(u16 *)status) {
        case BATTLE_STATUS_REGENERATE_HP: {
            s32 recoveredAmount;
            recoveredAmount = ((*(s8 *)(status + 2) + (*(s16 *)(status + 4) + (*(s16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x2c) / 5))) * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 0x62)) / 100;
            if (recoveredAmount >= *(s16 *)(status + 6)) {
                recoveredAmount = (*(s16 *)(status + 6) * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 0x62)) / 100;
            } else {
                recoveredAmount = (recoveredAmount * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 0x62)) / 100;
            }
            *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 4) += recoveredAmount;
            if (*(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 4) > *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 8)) {
                *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 4) = *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 8);
            }
            func_020bfd78(0x80, 0x60, 1, 7, recoveredAmount, actor, *(u16 *)(actor + 0x90), 0);
            return 1;
        }

        case BATTLE_STATUS_REGENERATE_MP: {
            s32 recoveredAmount;
            recoveredAmount = (((*(s8 *)(status + 2) / 10) + (*(s16 *)(status + 4) + (*(s16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x2c) / 50))) * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 0x62)) / 100;
            if (recoveredAmount >= *(s16 *)(status + 6)) {
                recoveredAmount = (*(s16 *)(status + 6) * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 0x62)) / 100;
            } else {
                recoveredAmount = (recoveredAmount * (s32)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * 4) >> 16) + 0x62)) / 100;
            }
            *(s16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0xc) += (s16)recoveredAmount;
            if (*(s16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0xc) > *(s16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0xe)) {
                *(s16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0xc) = *(s16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0xe);
            }
            func_020bfd78(0x80, 0x60, 1, 8, recoveredAmount, actor, *(u16 *)(actor + 0x90), 0);
            return 1;
        }

        case 0x9c:
        case 0x9d:
        case 0x9e: {
            s32 wasActive = 1;
            if (*(s16 *)(status + 4) < 1) {
                wasActive = 0;
            }
            *(s16 *)(status + 4) -= 1;
            if (*(s16 *)(status + 4) <= 0) {
                func_02025f84(actor, statusId);
            }
            return wasActive;
        }

        case 0x87:
        case 0x88:
        case 0x89:
        case 0x8a:
            return 1;
        }
    }

    return 0;
}

s32 func_0205ba98(void *motion, s32 arrivalRange) {
    /* Advance by velocity until the destination lies within the arrival square. */
    if (func_020dddfc(motion, (u8 *)motion + ACTOR_DESTINATION, arrivalRange << 12) != 0) {
        return 1;
    }
    func_020020f8(motion, (u8 *)motion + ACTOR_VELOCITY_X, motion);
    return 0;
}

void *func_0205bad4(void *actionContext) {
    /* Return the first queued action's hit-target list, or NULL if it is absent. */
    u8 *targetNode = func_02022494(actionContext, 0);
    if (targetNode != NULL) {
        targetNode = *(u8 **)(targetNode + BATTLE_ACTION_TARGET_NODE_OBJECT);
        if (targetNode != NULL) {
            return *(void **)(targetNode + BATTLE_ACTION_TARGET_LIST);
        }
    }
    return NULL;
}

void func_0205baf8(s32 *motion) {
    /* Adjust vertical velocity to reach the destination alongside horizontal movement. */
    s32 distance = func_0210c2f4(motion, motion + ACTOR_MOTION_DEST_X_WORD);
    s32 heightDelta = motion[ACTOR_MOTION_DEST_Y_WORD] - motion[ACTOR_MOTION_Y_WORD];
    s32 velocityX, velocityZ, ticks, absVelocityX, absVelocityZ;
    if (distance <= ACTOR_HEIGHT_NEAR_DISTANCE) {
        s32 angle = func_02002404(distance, heightDelta);
        s32 cosine = gSinCosTable[((angle >> 4) * 2) + 1];
        s32 speed = motion[ACTOR_MOTION_SPEED_WORD];
        motion[ACTOR_MOTION_VY_WORD] = ((long long)cosine * speed + 0x800) >> 12;
        return;
    }
    velocityX = motion[ACTOR_MOTION_VX_WORD]; velocityZ = motion[ACTOR_MOTION_VZ_WORD];
    absVelocityX = velocityX; if (velocityX < 0) absVelocityX = -velocityX;
    absVelocityZ = velocityZ; if (velocityZ < 0) absVelocityZ = -velocityZ;
    if (absVelocityZ < absVelocityX) ticks = _s32_div_f(motion[ACTOR_MOTION_DEST_X_WORD] - motion[ACTOR_MOTION_X_WORD], velocityX);
    else ticks = _s32_div_f(motion[ACTOR_MOTION_DEST_Z_WORD] - motion[ACTOR_MOTION_Z_WORD], velocityZ);
    if (ticks < 0) ticks = -ticks;
    motion[ACTOR_MOTION_VY_WORD] = _s32_div_f(heightDelta, ticks);
    if (ticks <= ACTOR_HEIGHT_MIN_TICKS) motion[ACTOR_MOTION_VY_WORD] = heightDelta / ACTOR_HEIGHT_MIN_TICKS;
}

/* Restart active falls while keeping stacked enemy hit targets stacked. */
void func_0205bbd8(void *actionState) {
    u8 *actorOrTarget = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    while (actorOrTarget != NULL) {
        u16 *fallState = *(u16 **)(actorOrTarget + BATTLE_ACTOR_FALL);
        if (*fallState != BATTLE_FALL_IDLE) {
            *fallState = BATTLE_FALL_START;
        }
        actorOrTarget = *(u8 **)(actorOrTarget + BATTLE_ACTOR_NEXT_FALL);
    }
    actorOrTarget = func_0205bad4(actionState);
    while (actorOrTarget != NULL) {
        u8 *targetActor = *(u8 **)actorOrTarget;
        u8 *unit = *(u8 **)(targetActor + BATTLE_ACTOR_UNIT);
        u16 *fallState = *(u16 **)(targetActor + BATTLE_ACTOR_FALL);
        if (*unit == 1) {
            if (*(s16 *)(fallState + 1) != 0 && *fallState != BATTLE_FALL_IDLE) {
                *fallState = BATTLE_FALL_STACKED;
            }
        }
        actorOrTarget = *(u8 **)(actorOrTarget + BATTLE_HIT_TARGET_NEXT);
    }
}

/* Stop horizontal movement near the destination and count it and any stopped vertical motion. */
void func_0205bc60(s32 *motion, u8 *completedAxes, s32 arrivalRange) {
    if (func_020dddfc(motion, motion + ACTOR_MOTION_DEST_X_WORD, arrivalRange << 12) == 0) {
        return;
    }
    motion[ACTOR_MOTION_VX_WORD] = 0;
    motion[ACTOR_MOTION_VZ_WORD] = 0;
    (*completedAxes)++;
    if (motion[ACTOR_MOTION_VY_WORD] == 0) {
        (*completedAxes)++;
    }
}

extern s32 func_020dd9b4(void *, s32 *);
extern s32 func_02117d80(s32);
/* Report whether the actor is at the requested animation frame and has a pending resource. */
u32 func_0205bcb0(void *actor, s32 requestedFrame) {
    s32 pendingAnimation;
    u32 flags = 0;
    s32 animation = func_020dd9b4(actor, &pendingAnimation);
    if (pendingAnimation != 0) {
        flags |= ACTOR_ANIMATION_RESOURCE_PENDING;
    }
    if (requestedFrame == func_02117d80(animation)) {
        flags |= ACTOR_ANIMATION_FRAME_MATCH;
    }
    return flags;
}

extern u32 func_0202e84c(void *);
extern void func_020daefc(void *,void *,void *,s32,void *,s32,s32);
extern void func_0206e990(s32,u16);
/* Apply pending hits to affected grid occupants and advance the hit timeout. */
void func_0205bce4(u8 *attacker) {
u8 *actionState=*(u8 **)(attacker+0x128);
s32 zero=0;
u32 affectedCells=zero;
u8 *skill=*(u8 **)(actionState+8);
if(*(u16 *)(actionState+0x1e)&0x200) return;
if(*(u32 *)(skill+8)&0x40) {
u8 *target=*(u8 **)(data_02160a6c+0xb8);
if(target) {
do {
if(target && *(u8 **)(target+0x118)) {
if(*(u16 *)(*(u8 **)(target+0x128)+0x1e)&0x400) return;
}
target=*(u8 **)(target+0x174);
} while(target);
}
}
if(*(s16 *)(actionState+BATTLE_PENDING_HIT_FRAME)==0) {
*(s16 *)(actionState+BATTLE_PENDING_HIT_FRAME)=1;
if(skill[0]!=4) {
u8 *hitNode=func_0205bad4(actionState);
while(hitNode) {
u8 *target=*(u8 **)hitNode;
if(target) {
if((*(u32 *)(*(u8 **)(target+0x118)+0x8c)&4) && (*(u16 *)(hitNode+4)&0x20)) affectedCells|=func_0202e84c(target);
if(target && *(u32 *)(target+0x1c0)==1) {
if(!(*(u32 *)(*(u8 **)(target+0x118)+0x8c)&0x20)) {
*(u32 *)(target+0x1c0)=zero;
*(u32 *)target=*(u32 *)(target+0xec);
*(u32 *)(target+8)=*(u32 *)(target+0xf4);
}
}
}
hitNode=*(u8 **)(hitNode+0x18);
}
{
u8 *target; u8 *hitNode; u8 *hitSkill=*(u8 **)(actionState+8);
hitNode=func_0205bad4(actionState);
while(hitNode) {
target=*(u8 **)hitNode;
if(target && (affectedCells&func_0202e84c(target)) && (*(u16 *)(hitNode+4)&0x20)) {
func_020daefc(attacker,target,hitSkill,zero,hitNode,zero,zero);
if(*(u32 *)(*(u8 **)(target+0x118)+0x8c)&4) {
func_0206e990(18,*(u16 *)(target+0x90));
*(u32 *)(*(u8 **)(target+0x118)+4)=zero;
}
}
hitNode=*(u8 **)(hitNode+0x18);
}
}
}
if(affectedCells==0) {
*(u32 *)(actionState+BATTLE_PENDING_HIT_TIMEOUT)=BATTLE_PENDING_HIT_TIMEOUT_VALUE;
*(s16 *)(actionState+BATTLE_PENDING_HIT_FRAME)=0;
}
} else {
(*(s16 *)(actionState+BATTLE_PENDING_HIT_FRAME))++;
if(*(volatile s16 *)(actionState+BATTLE_PENDING_HIT_FRAME)>BATTLE_PENDING_HIT_FRAME_LIMIT) {
*(u32 *)(actionState+BATTLE_PENDING_HIT_TIMEOUT)=BATTLE_PENDING_HIT_TIMEOUT_VALUE;
*(s16 *)(actionState+BATTLE_PENDING_HIT_FRAME)=zero;
}
}
}

extern u8 **data_02160244;
extern void func_02032208(void *, u32);
extern void func_020d626c(void *);
extern void func_020bfd78(s32, s32, s32, s32, s32, void *, s32, s32);
extern void func_020bfff4(u16);
void func_0205bed4(u8 *actor) {
    /* Choose the actor's post-action state, retry a queued action, or finish the turn. */
    u8 *actionContext = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    u8 *queueEntry = *(u8 **)(actionContext + BATTLE_SETUP_QUEUE_NODE);

    if ((actionContext[0x20] & 2) == 0) {
        actionContext[0x20] |= 2;
    }
    if (*(u16 *)(actionContext + 0x1e) & 0x10) {
        *(u16 *)(actionContext + 0x1e) &= 0xffef;
        *(u32 *)(actionContext + BATTLE_ACTION_NEXT_STATE) = 0x391;
        return;
    }
    if (*(u16 *)(actionContext + 0x1e) & 8) {
        *(u32 *)(actionContext + BATTLE_ACTION_NEXT_STATE) = 0x38d;
        return;
    }
    if (*(u16 *)(actionContext + 0x1e) & 0x20) {
        u8 *retryEntry;
        *(u16 *)(actionContext + 0x1e) &= 0xffdf;
        retryEntry = *(u8 **)(actionContext + BATTLE_SETUP_QUEUE_NODE);
        *(u16 *)(retryEntry + 0xe) &= 0xfffb;
        func_02032208(retryEntry, *(u32 *)(retryEntry + 0x28));
        func_020d626c(actor);
        func_020bfd78(0, 0, 0, 0xb, 0, actor, 0, 0);
        return;
    }
    actionContext[0x20] = 0;
    *(u32 *)(actionContext + BATTLE_ACTION_NEXT_STATE) = 0x38a;
    func_020bfff4(*(u16 *)(actor + BATTLE_ACTION_SOUND_ID));
    {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        if ((*(u32 *)(unit + 0x78) & 1) || (*(u32 *)(unit + 0x78) & 2) || (*(u32 *)(unit + 0x78) & 8) || (*(u32 *)(unit + 0x8c) & 0x400)) {
            if ((*(u16 *)(queueEntry + 0xe) & BATTLE_SETUP_QUEUE_SPECIAL) == 0) {
                *(u16 *)(actionContext + 0x1e) |= 0x80;
                return;
            }
            (*(u16 *)(*data_02160244 + 0x3e))++;
            return;
        }
    }
    (*(u16 *)(*data_02160244 + 0x3e))++;
}

extern void func_02031498(void *);
extern void func_020223f8(void *,s32);
extern void actor_set_anim_state(void *,s32,s32);
extern Vec5C04C *func_0202c5a0(void *);
extern u16 func_020ddcb0(void *,void *);
extern void func_020ddd8c(void *);
/* Advance the action queue, then prepare movement home or toward the next action position. */
void func_0205c04c(u8 *actor) {
u8 *actionContext=*(u8 **)(actor+BATTLE_ACTOR_ACTION_CONTEXT);
s32 zero=0;
func_02031498(actor);
(*(s8 *)(actionContext+BATTLE_ADVANCE_COUNTDOWN))--;
if(*(volatile s8 *)(actionContext+BATTLE_ADVANCE_COUNTDOWN)<=0) {
func_020223f8(actionContext,zero);
if(*(s32 *)actor==*(s32 *)(actor+0x18) && *(s32 *)(actor+8)==*(s32 *)(actor+0x20) && *(s32 *)(actor+4)==BATTLE_ADVANCE_HOME_Y) {
if(*(u16 *)(actionContext+BATTLE_ADVANCE_FLAGS)&BATTLE_ADVANCE_APPLY_DOT) actor_apply_dot_effects(actor,20);
*(s32 *)(actionContext+BATTLE_ACTION_NEXT_STATE)=zero;
return;
}
*(s32 *)(actor+BATTLE_ADVANCE_SPEED)=BATTLE_ADVANCE_RETURN_SPEED;
func_020ddd5c(actor);
actor_set_anim_state(actor,5,zero);
{
ActorMotionVec3 *homePosition=func_0202c5a0(actor);
*(s32 *)(actor+0x18)=homePosition->x;
*(s32 *)(actor+0x1c)=homePosition->y;
*(s32 *)(actor+0x20)=homePosition->z;
*(s32 *)(actor+ACTOR_DESTINATION)=*(s32 *)(actor+0x18);
*(s32 *)(actor+0x28)=*(s32 *)(actor+0x1c);
*(s32 *)(actor+0x2c)=*(s32 *)(actor+0x20);
}
*(u16 *)(actor+ACTOR_HEADING)=func_020ddcb0(actor,actor+ACTOR_DESTINATION);
*(s32 *)(actor+0x30)=zero;
*(s32 *)(actor+0x34)=zero;
*(s32 *)(actor+0x38)=zero;
func_020ddd8c(actor);
if(*(s32 *)(actor+4)!=*(s32 *)(actor+0x28)) func_0205baf8((s32 *)actor);
*(s32 *)(actionContext+BATTLE_ACTION_NEXT_STATE)=BATTLE_ADVANCE_RETURN_STATE;
} else {
func_020223f8(actionContext,zero);
func_020d626c(actor);
if(*(u16 *)(*(u8 **)(actionContext+12)+14)&1) {*(s32 *)(actionContext+BATTLE_ACTION_NEXT_STATE)=BATTLE_ADVANCE_SPECIAL_STATE;return;}
if(!(*(u32 *)(*(u8 **)(actor+BATTLE_SETUP_UNIT)+0x78)&0x30)) actor_set_anim_state(actor,5,zero);
{
ActorMotionVec3 *homePosition=func_0202c5a0(actor);
*(s32 *)(actor+0x18)=homePosition->x;
*(s32 *)(actor+0x1c)=homePosition->y;
*(s32 *)(actor+0x20)=homePosition->z;
*(s32 *)(actor+ACTOR_DESTINATION)=*(s32 *)(actor+0x18);
*(s32 *)(actor+0x28)=*(s32 *)(actor+0x1c);
*(s32 *)(actor+0x2c)=*(s32 *)(actor+0x20);
}
*(u16 *)(actor+ACTOR_HEADING)=func_020ddcb0(actor,actor+ACTOR_DESTINATION);
*(s32 *)(actor+0x30)=zero;
*(s32 *)(actor+0x34)=zero;
*(s32 *)(actor+0x38)=zero;
func_020ddd8c(actor);
if(*(s32 *)(actor+4)!=*(s32 *)(actor+0x28)) func_0205baf8((s32 *)actor);
*(s32 *)(actionContext+BATTLE_ACTION_NEXT_STATE)=BATTLE_ADVANCE_MOVE_STATE;
}}

/* Move a battle actor home, then restore its idle animation and apply pending damage-over-time effects. */
void func_0205c21c(s32 *actor) {
    u8 *actionContext = *(u8 **)((u8 *)actor + 0x128);
    u8 finishedAxes = 0;
    s32 heightDifference;
    func_0205bc60(actor, &finishedAxes, 20);
    heightDifference = (actor[10] - actor[1]) >> 12;
    if (heightDifference < 0) heightDifference = -heightDifference;
    if (heightDifference < 10) { actor[13] = 0; finishedAxes++; }
    if (finishedAxes >= 2) {
        s32 zero = 0;
        actor[0] = actor[6]; actor[1] = actor[7]; actor[2] = actor[8];
        actor[12] = zero; actor[13] = zero; actor[14] = zero;
        func_020de0a8(actor);
        *(s32 *)(actionContext + 0x24) = 20;
        if (*(u16 *)(actionContext + 0x1e) & 0x40) {
            *(u16 *)(actionContext + 0x1e) &= 0xffbf;
            actor_apply_dot_effects(actor, zero);
        }
        if (*(u16 *)(actionContext + 0x1e) & 0x100) actor_apply_dot_effects(actor, 30);
    } else func_020020f8(actor, actor + 12, actor);
}

void func_0205c314(void) {
    func_020d4eb8();
}

void func_0205c320(BattleApproachActor *actor) {
    /* Fall toward the destination height while approaching horizontally, then advance commands. */
    u8 completedAxes = 0;
    func_0205bc60((s32 *)actor, &completedAxes, ACTOR_RISE_STOP_DISTANCE);
    actor->positionY += actor->velocityY;
    if (actor->positionY < actor->destinationY) {
        actor->velocityY = 0;
        actor->positionY = actor->destinationY;
        completedAxes++;
    } else {
        actor->velocityY -= ACTOR_FALL_GRAVITY;
    }
    if (completedAxes >= ACTOR_MOVEMENT_COMPLETE_AXES) {
        func_020d4eb8(actor);
    } else {
        func_020020f8(actor, &actor->velocityX, actor);
    }
}

/* Aim near the target's formation anchor, start descending, and advance battle commands. */
void func_0205c39c(BattleApproachActor *actor) {
    BattleApproachCommand *command = actor->command;
    func_020d2b78(actor, command->targetActor, (u16)((((command->angleVariant % 2) << 10) + 0x7000) % 0x10000), 10);
    actor->destinationY = ((BattleActorFormationAnchor *)command->targetActor)->y;
    actor->velocityY = -0x5000;
    func_020d4eb8(actor);
}

/* Approach the destination height with decreasing speed and advance the command when done. */
void func_0205c404(BattleApproachActor *actor) {
    u8 completedAxes = 0;
    func_0205bc60((s32 *)actor, &completedAxes, ACTOR_RISE_STOP_DISTANCE);
    actor->positionY += actor->velocityY;
    if (actor->positionY >= actor->destinationY) {
        actor->positionY = actor->destinationY;
        actor->velocityY = 0;
        completedAxes++;
    } else {
        actor->velocityY -= ACTOR_RISE_DECELERATION;
        if (actor->velocityY < ACTOR_RISE_MIN_SPEED) {
            actor->velocityY = ACTOR_RISE_MIN_SPEED;
        }
    }
    if (completedAxes >= ACTOR_MOVEMENT_COMPLETE_AXES) {
        func_020d4eb8(actor);
    } else {
        func_020020f8(actor, &actor->velocityX, actor);
    }
}

void func_0205c490(BattleApproachActor *actor) {
    /* Set an elevated approach target, spread the height change over 16 ticks, and halve horizontal speed. */
    BattleApproachCommand *command = actor->command;
    func_020d2b78(actor, command->targetActor, (((command->angleVariant % 2) << 10) + 0x7000) % 0x10000, 100);
    actor->destinationY += (command->heightOffset << 12);
    actor->velocityY = (actor->destinationY - actor->positionY) / 16;
    actor->velocityX /= 2;
    actor->velocityZ /= 2;
    func_020d4eb8(actor);
}

extern void func_0202bcd4(void *, u32);
extern s32 func_020dddf0(void *, void *);
extern void func_020ddd5c(void *);
extern void func_020d2bf0(void *, void *, s32, s32);
extern void func_02060604(void);
void func_0205c520(u8 *actor) {
    /* Approach a battle grid slot and advance the command when horizontal and vertical movement finish. */
    u8 *command = *(u8 **)(actor + ACTOR_RESOURCE_128);
    u8 finishedAxes = 0;
    s32 targetPosition[3];
    s32 heightDifference;

    if (*(s16 *)(command + ACTOR_APPROACH_PHASE) == 0) {
        s32 distance;
        *(s32 *)(actor + FIELD_ACTOR_MOVE_X) = 0;
        *(s32 *)(actor + FIELD_ACTOR_MOVE_Y) = 0;
        *(s32 *)(actor + FIELD_ACTOR_MOVE_Z) = 0;
        func_0202bcd4(targetPosition, *(u32 *)(command + ACTOR_APPROACH_GRID_SLOT) & 0xff);
        targetPosition[1] = *(s32 *)(actor + ACTOR_POSITION_Y);
        *(s32 *)(command + ACTOR_APPROACH_TARGET) = targetPosition[0];
        *(s32 *)(command + ACTOR_APPROACH_TARGET + 4) = targetPosition[1];
        *(s32 *)(command + ACTOR_APPROACH_TARGET + 8) = targetPosition[2];
        distance = func_020dddf0(command + ACTOR_APPROACH_TARGET, actor);
        if (**(u8 **)(actor + ACTOR_RESOURCE_118) != 0) {
            *(s32 *)(actor + FIELD_ACTOR_MOVE_SCALE) = *(s32 *)(command + ACTOR_APPROACH_SPEED);
        } else {
            *(s32 *)(actor + FIELD_ACTOR_MOVE_SCALE) = distance / ACTOR_APPROACH_DEFAULT_DURATION;
        }
        func_020ddd5c(actor);
        func_020d2bf0(actor, command + ACTOR_APPROACH_TARGET, 0x8000, ACTOR_APPROACH_STOP_DISTANCE);
        *(s16 *)(command + ACTOR_APPROACH_PHASE) = 1;
    }
    func_02060604();
    func_0205bc60((s32 *)actor, &finishedAxes, ACTOR_APPROACH_STOP_DISTANCE);
    heightDifference = (*(s32 *)(actor + 0x28) - *(s32 *)(actor + ACTOR_POSITION_Y)) >> 12;
    if (heightDifference < 0) {
        heightDifference = -heightDifference;
    }
    if (heightDifference < ACTOR_APPROACH_HEIGHT_TOLERANCE) {
        *(s32 *)(actor + ACTOR_POSITION_Y) = *(s32 *)(actor + 0x28);
        *(s32 *)(actor + FIELD_ACTOR_MOVE_Y) = 0;
        finishedAxes++;
    }
    if (finishedAxes >= 2) {
        func_020d4eb8(actor);
    } else {
        func_020020f8(actor, actor + FIELD_ACTOR_MOVE_X, actor);
    }
}

