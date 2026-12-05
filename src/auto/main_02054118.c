/* 14 functions from 0x02054118 to 0x02054E14 (main), found by ds-decomp. */
#include "common.h"
#include "field_actor_ai.h"
#include "actor_motion.h"
extern const s16 gSinCosTable[];
static inline s16 Sin_54a94(s32 a) { return gSinCosTable[((a%65536)>>4)*2]; }
static inline s16 Cos_54a94(s32 a) { return gSinCosTable[((a%65536)>>4)*2+1]; }
extern u32 gLcgState[3];
extern u8 *data_02160aec;
typedef struct { s32 x,y,z; } Vec_546c0;
static inline void CopyVec_546c0(Vec_546c0 *dst, const Vec_546c0 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}
static inline void SetVec_546c0(Vec_546c0 *dst, s32 x, s32 y, s32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}
typedef struct { u32 seed, multiplier, increment; } RandomState_546c0;
static inline u16 RandomRange_546c0(u16 max) {
 u32 seed=gLcgState[1]*gLcgState[0]+gLcgState[2];
 u32 value;
 gLcgState[0]=seed;
 value=seed>>16;
 if(max) value=(value*max)>>16;
 return value;
}

static inline s32 RandomSigned_546c0(s32 max) {
 if(max) return (s32)RandomRange_546c0(max*2)-max;
 return 0;
}
static inline s32 Abs_546c0(s32 x) { return x<0 ? -x:x; }
extern s32 func_0205428c();
extern s32 func_0207c578(void);
extern s32 func_02044dd0(void);
extern s32 func_0210c2f4(void *, void *);
extern u8 *data_021600ac;
extern u8 *data_02160200;
extern u8 *data_02160204;
extern void func_02002128(void *, void *, void *);
extern s32 func_02002388(void *, void *);
extern void func_02002274(void *, void *);
extern void func_020020f8(void *, void *, void *);
extern s16 func_020ddc8c(void *, void *);
void func_02054118(void *actor) {
    /* Reset the roaming phase outside the home radius or when no route is available. */
    u8 *behavior = *(u8 **)((u8 *)actor + FIELD_ACTOR_AI);
    u8 waypointIndex;
    s32 nearestDistance;
    u8 *waypoint;
    s32 distance;
    if (*(u16 *)(behavior + FIELD_AI_PHASE) != 1) {
        return;
    }
    if (*(u16 *)(behavior + ACTOR_ROAM_RADIUS) != 0) {
        distance = func_0210c2f4(actor, (u8 *)actor + ACTOR_HOME_POSITION);
        if (distance > (*(u16 *)(behavior + ACTOR_ROAM_RADIUS) << 12)) {
            *(u16 *)(behavior + FIELD_AI_PHASE) = 0;
            *(u8 *)(behavior + FIELD_AI_MODE) = 4;
        }
        return;
    }
    waypointIndex = 0;
    nearestDistance = 0;
    waypoint = *(u8 **)(behavior + ACTOR_ROUTE_LIST);
    if (waypoint == NULL) {
        *(u16 *)(behavior + FIELD_AI_PHASE) = 0;
        return;
    }
    while (waypoint != NULL) {
        if (*(u32 *)(waypoint + ACTOR_ROUTE_NODE_X) == *(u32 *)((u8 *)actor + ACTOR_POSITION_X)) {
            if (*(u32 *)(waypoint + ACTOR_ROUTE_NODE_Z) == *(u32 *)((u8 *)actor + ACTOR_POSITION_Z)) {
                return;
            }
        }
        distance = func_0210c2f4(actor, waypoint + ACTOR_ROUTE_NODE_X);
        if (waypointIndex != 0) {
            if (nearestDistance > distance) {
                nearestDistance = distance;
            }
        } else {
            nearestDistance = distance;
        }
        waypoint = *(u8 **)(waypoint + ACTOR_ROUTE_NODE_NEXT);
        waypointIndex++;
    }
}

s32 func_020541d8(void *actor) {
    /* Check whether the player is close enough and available for this actor's proximity action. */
    u8 *behavior;
    u8 *player;
    s32 distance;
    if (data_021600ac == NULL) return 0;
    player = *(u8 **)(data_021600ac + ACTOR_WORLD_PLAYER);
    if (player == NULL) return 0;
    behavior = *(u8 **)((u8 *)actor + FIELD_ACTOR_AI);
    if (behavior == NULL) return 0;
    if (*(u32 *)(data_02160200 + 0x160) & 0x400) return 0;
    distance = func_0210c2f4(player, actor);
    if (distance >= (*(u16 *)(behavior + FIELD_AI_NEAR_RADIUS) << 12)) goto fail;
    if (*(u32 *)(player + ACTOR_MOTION_FLAGS) & 0x2000) goto fail;
    if (func_020543e4(actor) == 0) goto fail;
    if (func_02044dd0() != 1) goto fail;
    if ((*(u32 *)(player + ACTOR_MOTION_FLAGS) & 0x80000) == 0) {
        return 1;
    }
fail:
    return 0;
}

s32 func_0205428c(actor)
void *actor;
{
    /* Check the player's far proximity radius and action availability. */
    u8 *behavior;
    u8 *player;
    s32 distance;
    if (data_021600ac == NULL) return 0;
    player = *(u8 **)(data_021600ac + ACTOR_WORLD_PLAYER);
    if (player == NULL) return 0;
    behavior = *(u8 **)((u8 *)actor + FIELD_ACTOR_AI);
    if (behavior == NULL) return 0;
    distance = func_0210c2f4(player, actor);
    if (distance >= (*(u16 *)(behavior + FIELD_AI_FAR_RADIUS) << 12)) goto fail;
    if (*(u32 *)(player + ACTOR_MOTION_FLAGS) & 0x2000) goto fail;
    if (func_020543e4(actor) == 0) goto fail;
    if (func_02044dd0() != 1) goto fail;
    if ((*(u32 *)(player + ACTOR_MOTION_FLAGS) & 0x80000) == 0) {
        return 1;
    }
fail:
    return 0;
}

s32 func_02054324(void *arg0) {
    return func_0205428c(arg0);
}

s32 func_02054330(void *actor) {
    /* Check the player's reaction radius and the scene's action gates. */
    u8 *behavior;
    u8 *player;
    s32 distance;
    if (data_021600ac == NULL) return 0;
    player = *(u8 **)(data_021600ac + ACTOR_WORLD_PLAYER);
    if (player == NULL) return 0;
    behavior = *(u8 **)((u8 *)actor + FIELD_ACTOR_AI);
    if (behavior == NULL) return 0;
    if (*(u32 *)(data_02160200 + 0x160) & 0x400) return 0;
    distance = func_0210c2f4(player, actor);
    if (distance >= (*(u16 *)(behavior + 0x22) << 12)) goto fail;
    if (*(u32 *)(player + ACTOR_MOTION_FLAGS) & 0x2000) goto fail;
    if (func_020543e4(actor) == 0) goto fail;
    if (func_02044dd0() != 1) goto fail;
    if ((*(u32 *)(player + ACTOR_MOTION_FLAGS) & 0x80000) == 0) {
        return 1;
    }
fail:
    return 0;
}

/* Allow actor AI only when its motion flag and the active MP ability permit it. */
s32 func_020543e4(void *actor) {
    if (*(u32 *)((u8 *)actor + ACTOR_MOTION_FLAGS) & 0x4000) {
        return 0;
    }
    return func_0207c578() != 1;
}

/* Synchronize the actor's enabled flags with its inverse resource flag. */
void func_0205440c(u8 *actor, s32 enabled) {
    if (enabled != 0) {
        *(u32 *)(actor + FIELD_ACTOR_RESOURCE_FLAGS) |= 2;
        *(u32 *)(actor + FIELD_ACTOR_RESOURCE_FLAGS) &= ~0x400;
        *(u32 *)(actor + 0xac) |= 1;
    } else {
        *(u32 *)(actor + FIELD_ACTOR_RESOURCE_FLAGS) &= ~2;
        *(u32 *)(actor + FIELD_ACTOR_RESOURCE_FLAGS) |= 0x400;
        *(u32 *)(actor + 0xac) &= ~1;
    }
}

void func_0205443c(s32 pauseAi) {
    /* Save and clear actor AI modes when pausing, or restore them when resuming. */
    u8 *actor = *(u8 **)(data_02160204 + 0xe8);
    if (pauseAi != 0) {
        while (actor != NULL) {
            u8 *behavior = *(u8 **)(actor + FIELD_ACTOR_AI);
            if (behavior != NULL) {
                if (behavior[FIELD_AI_SAVED_MODE] != 0) {
                    return;
                }
                behavior[FIELD_AI_SAVED_MODE] = behavior[FIELD_AI_MODE];
                (*(u8 **)(actor + FIELD_ACTOR_AI))[FIELD_AI_MODE] = 0;
            }
            actor = *(u8 **)(actor + FIELD_ACTOR_NEXT);
        }
    } else {
        while (actor != NULL) {
            u8 *behavior = *(u8 **)(actor + FIELD_ACTOR_AI);
            if (behavior != NULL) {
                if (behavior[FIELD_AI_SAVED_MODE] == 0) {
                    return;
                }
                behavior[FIELD_AI_MODE] = behavior[FIELD_AI_SAVED_MODE];
                (*(u8 **)(actor + FIELD_ACTOR_AI))[FIELD_AI_SAVED_MODE] = 0;
            }
            actor = *(u8 **)(actor + FIELD_ACTOR_NEXT);
        }
    }
}

void func_020544d8(void *actor, s32 pauseAi) {
    /* Pause this actor's AI by saving its mode, or restore the saved mode when resuming. */
    if (actor == NULL) {
        return;
    }
    if (pauseAi != 0) {
        u8 *behavior = *(u8 **)((u8 *)actor + FIELD_ACTOR_AI);
        if (behavior == NULL) {
            return;
        }
        if (behavior[FIELD_AI_SAVED_MODE] != 0) {
            return;
        }
        behavior[FIELD_AI_SAVED_MODE] = behavior[FIELD_AI_MODE];
        (*(u8 **)((u8 *)actor + FIELD_ACTOR_AI))[FIELD_AI_MODE] = 0;
    } else {
        u8 *behavior = *(u8 **)((u8 *)actor + FIELD_ACTOR_AI);
        if (behavior != NULL && behavior[FIELD_AI_SAVED_MODE] != 0) {
            behavior[FIELD_AI_MODE] = behavior[FIELD_AI_SAVED_MODE];
            (*(u8 **)((u8 *)actor + FIELD_ACTOR_AI))[FIELD_AI_SAVED_MODE] = 0;
        }
    }
}

#pragma opt_peephole off
s32 func_0205453c(u8 *actor) {
    /* Try up to five random roam destinations inside the home radius on open terrain. */
    u16 attempt = 0;
    u8 *behavior = *(u8 **)(actor + ACTOR_BEHAVIOR);
    if (data_02160aec == NULL) {
        return 0;
    }
    while (1) {
        u32 seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
        s32 angle = (u16)(((seed >> 16) * 0xfffe) >> 16) - 65535;
        s32 radialOffset;
        s32 sinCosIndex;
        s32 radius;
        u32 halfRoamRadius;
        u16 randomRadius;

        gLcgState[0] = seed;
        if (angle < 0) {
            angle = -angle;
        }

        halfRoamRadius = (u32)*(u16 *)(behavior + ACTOR_ROAM_RADIUS) >> 1;
        if (halfRoamRadius != 0) {
            u16 randomRange = halfRoamRadius * 2;
            seed = gLcgState[1] * seed + gLcgState[2];
            gLcgState[0] = seed;
            if (randomRange == 0) {
                randomRadius = seed >> 16;
            } else {
                randomRadius = ((seed >> 16) * randomRange) >> 16;
            }
            radialOffset = (s32)randomRadius - (s32)((u32)*(u16 *)(behavior + ACTOR_ROAM_RADIUS) >> 1);
        } else {
            radialOffset = 0;
        }
        if (radialOffset < 0) {
            radialOffset = -radialOffset;
        }
        sinCosIndex = (angle >> 4) * 2;
        radius = radialOffset + 0x20;
        *(s32 *)(actor + ACTOR_DESTINATION) = radius * gSinCosTable[sinCosIndex] + *(s32 *)(actor + 0);
        *(s32 *)(actor + ACTOR_DESTINATION_Z) = radius * gSinCosTable[sinCosIndex + 1] + *(s32 *)(actor + 8);
        if (func_0210c2f4(actor + ACTOR_HOME_POSITION, actor + ACTOR_DESTINATION) < (*(u16 *)(behavior + ACTOR_ROAM_RADIUS) << 12)) {
            s32 tileZ = *(s32 *)(actor + ACTOR_DESTINATION_Z) / 0x10000;
            s32 tileX = *(s32 *)(actor + ACTOR_DESTINATION) / 0x10000;
            u8 *map = data_02160aec;
            s16 rowStride = *(s16 *)(map + FIELD_TERRAIN_ROW_STRIDE);
            if (map[(tileZ * rowStride + tileX) * FIELD_TERRAIN_CELL_SIZE + FIELD_TERRAIN_CELLS] == FIELD_CELL_NONE) {
                break;
            }
        }
        if (attempt > 3) {
            *(ActorMotionVec3 *)(actor + ACTOR_DESTINATION) = *(ActorMotionVec3 *)actor;
            return 0;
        }
        attempt++;
    }
    return 1;
}
#pragma opt_peephole on
/* Try random roaming destinations on empty terrain, restoring the actor position if all attempts fail. */
s32 func_020546c0(u8 *actor, s32 radiusVariation) {
    u16 tries = 0;
    u32 range = (u16)(radiusVariation * 2);
    for (;;) {
        u32 seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
        s32 angle = (u16)(((seed >> 16) * 0xfffe) >> 16) - 65535;
        s32 radius;
        gLcgState[0] = seed;
        if (angle < 0) angle = -angle;
        if (radiusVariation != 0) {
            u16 randomRadius;
            seed = gLcgState[1] * seed + gLcgState[2];
            gLcgState[0] = seed;
            if (range == 0) {
                randomRadius = seed >> 16;
            } else {
                randomRadius = ((seed >> 16) * range) >> 16;
            }
            radius = (s32)randomRadius - radiusVariation;
        } else {
            radius = 0;
        }
        angle >>= 4;
        if (radius < 0) radius = -radius;
        radius += 32;
        *(s32 *)(actor + ACTOR_DESTINATION) = *(s32 *)actor + radius * gSinCosTable[angle * 2];
        *(s32 *)(actor + ACTOR_DESTINATION_Z) = *(s32 *)(actor + ACTOR_POSITION_Z) + radius * gSinCosTable[angle * 2 + 1];
        if (data_02160aec[FIELD_TERRAIN_CELLS + FIELD_TERRAIN_CELL_SIZE * ((*(s32 *)(actor + ACTOR_DESTINATION) / 65536) + (*(s32 *)(actor + ACTOR_DESTINATION_Z) / 65536) * *(s16 *)(data_02160aec + FIELD_TERRAIN_ROW_STRIDE))] == FIELD_CELL_NONE) break;
        if (tries > 3) {
            *(ActorMotionVec3 *)(actor + ACTOR_DESTINATION) = *(ActorMotionVec3 *)actor;
            return 0;
        }
        tries++;
    }
    return 1;
}
#pragma optimization_level 4
extern void func_020477dc(void *, s32, s32);
extern void func_020495fc(void *, s32);
extern void func_02050b0c(void *, s32);
extern void func_0205103c(void *);
extern void func_020510e8(void *);
extern void actor_resolve_collisions(void *);
extern void actor_resolve_prop_collisions(void *);
/* Chase the player with collision checks, reporting failure after sixty blocked ticks. */
s32 func_02054800(u8 *actor) {
    u8 *behavior = *(u8 **)(actor + ACTOR_BEHAVIOR);

    *(u16 *)(actor + ACTOR_HEADING) = func_020ddc8c(actor, *(u8 **)(data_021600ac + 0x68));
    *(s32 *)(actor + ACTOR_VELOCITY_X) = (s16)behavior[FIELD_AI_MOVE_SPEED] * gSinCosTable[((*(u16 *)(actor + ACTOR_HEADING) % 65536) >> 4) * 2];
    *(s32 *)(actor + ACTOR_VELOCITY_Z) = (s16)behavior[FIELD_AI_MOVE_SPEED] * gSinCosTable[((*(u16 *)(actor + ACTOR_HEADING) % 65536) >> 4) * 2 + 1];

    CopyVec_546c0((Vec_546c0 *)(actor + ACTOR_PREVIOUS_POSITION), (Vec_546c0 *)actor);
    CopyVec_546c0((Vec_546c0 *)(actor + ACTOR_MOVE_START), (Vec_546c0 *)actor);
    SetVec_546c0((Vec_546c0 *)(actor + ACTOR_MOVE_END), *(s32 *)actor + *(s32 *)(actor + ACTOR_VELOCITY_X), *(s32 *)(actor + 4), *(s32 *)(actor + 8) + *(s32 *)(actor + ACTOR_VELOCITY_Z));

    if (*(u16 *)(actor + ACTOR_KIND) < 700) {
        func_020477dc(actor, 1, 1);
    } else {
        func_020477dc(actor, 0, 1);
    }

    if (*(u32 *)(actor + ACTOR_MOTION_FLAGS) & 1) {
        u8 *playerActor;
        *(u16 *)(*(u8 **)(actor + ACTOR_HIT_INFO) + 4) = 0;
        func_020495fc(actor, 0);
        func_02050b0c(actor, 0);
        func_02050b0c(actor, 0x8000);
        func_0205103c(actor);

        CopyVec_546c0((Vec_546c0 *)(actor + ACTOR_MOVE_START), (Vec_546c0 *)(actor + ACTOR_PREVIOUS_POSITION));
        CopyVec_546c0((Vec_546c0 *)(actor + ACTOR_MOVE_END), (Vec_546c0 *)actor);
        *(s32 *)(actor + ACTOR_VELOCITY_X) = *(s32 *)actor - *(s32 *)(actor + ACTOR_PREVIOUS_POSITION);
        *(s32 *)(actor + ACTOR_VELOCITY_Z) = *(s32 *)(actor + 8) - *(s32 *)(actor + 0x14);
        if (*(s32 *)(actor + ACTOR_VELOCITY_X) == 0 && *(s32 *)(actor + ACTOR_VELOCITY_Z) == 0) {
            *(u8 *)(actor + ACTOR_CONTACT_FLAGS) |= 8;
        }
        func_020510e8(actor);
        *(u8 *)(actor + ACTOR_CONTACT_FLAGS) &= 0xfe;
        *(u8 *)(actor + ACTOR_CONTACT_FLAGS) &= 0xfd;
        *(u8 *)(actor + ACTOR_CONTACT_FLAGS) &= 0xfb;

        playerActor = *(u8 **)(data_021600ac + 0x68);
        if (playerActor != NULL) {
            if (*(u16 *)(actor + ACTOR_INSTANCE_ID) == *(u16 *)(*(u8 **)(playerActor + ACTOR_HIT_INFO) + 4)) {
                *(u16 *)(*(u8 **)(actor + ACTOR_HIT_INFO) + 4) = 0;
                *(u16 *)(*(u8 **)(playerActor + ACTOR_HIT_INFO) + 4) = 0;
            }
        }
        actor_resolve_collisions(actor);
        actor_resolve_prop_collisions(actor);
        *(s32 *)(actor + ACTOR_VELOCITY_X) = 0;
        *(s32 *)(actor + ACTOR_VELOCITY_Z) = 0;
        if (*(s32 *)(actor + ACTOR_LAST_POSITION) != *(s32 *)actor || *(s32 *)(actor + ACTOR_LAST_POSITION_Z) != *(s32 *)(actor + 8)) {
            CopyVec_546c0((Vec_546c0 *)(actor + ACTOR_LAST_POSITION), (Vec_546c0 *)actor);
        }
    } else {
        *(s32 *)actor += *(s32 *)(actor + ACTOR_VELOCITY_X);
        *(s32 *)(actor + 8) += *(s32 *)(actor + ACTOR_VELOCITY_Z);
    }

    if (*(u8 *)(actor + ACTOR_CONTACT_FLAGS) & 8) {
        *(s16 *)(actor + FIELD_ACTOR_MOVE_BLOCKED_TICKS) += 1;
    } else if (*(u8 *)(actor + ACTOR_CONTACT_FLAGS) & 4) {
        *(s16 *)(actor + FIELD_ACTOR_MOVE_BLOCKED_TICKS) += 1;
    } else {
        *(s16 *)(actor + FIELD_ACTOR_MOVE_BLOCKED_TICKS) = 0;
    }

    if (*(s16 *)(actor + FIELD_ACTOR_MOVE_BLOCKED_TICKS) > 60) {
        *(s16 *)(actor + FIELD_ACTOR_MOVE_BLOCKED_TICKS) = 0;
        return 1;
    }
    return 0;
}

void func_02054d5c(u8 *);
/* Move toward the AI target, resolving collisions and timing out when blocked. */
s32 func_02054a94(u8 *actor) {
    u8 *aiState = *(u8 **)(actor + FIELD_ACTOR_AI);
    s32 headingIndex;
    u16 unusedId;
    Vec_546c0 unusedPosition, unusedNextPosition;
    if ((func_02002388(actor,actor+FIELD_ACTOR_AI_TARGET)>>12)<3) {
        if (func_02054324(actor)==1) {aiState[1]=2;func_02054d5c(actor);return 0;}
        else {aiState[1]=1;func_020477dc(actor,2,1);return 0;}
        return 0;
    }
    headingIndex = *(u16 *)(actor + FIELD_ACTOR_HEADING);
    headingIndex = (headingIndex % 65536) >> 4;
    *(s32 *)(actor + 0x30) = (s16)aiState[FIELD_AI_MOVE_SPEED] * Sin_54a94(*(u16 *)(actor+FIELD_ACTOR_HEADING));
    *(s32 *)(actor + 0x38) = (s16)aiState[FIELD_AI_MOVE_SPEED] * Cos_54a94(*(u16 *)(actor+FIELD_ACTOR_HEADING));
    CopyVec_546c0((Vec_546c0 *)(actor+0xc), (Vec_546c0 *)actor);
    CopyVec_546c0((Vec_546c0 *)(actor+0xd4), (Vec_546c0 *)actor);
    SetVec_546c0((Vec_546c0 *)(actor+0xe0), *(s32 *)actor+*(s32 *)(actor+0x30), *(s32 *)(actor+4), *(s32 *)(actor+8)+*(s32 *)(actor+0x38));
    if (*(u16 *)(actor+0x8e) < 700) func_020477dc(actor, 1, 1);
    else func_020477dc(actor, 0, 1);
    if (*(u32 *)(actor + 0xac) & 1) {
        u8 *player;
        *(u16 *)(*(u8 **)(actor + 0xb0) + 4) = 0;
        func_020495fc(actor, 0);
        func_02050b0c(actor, 0);
        func_02050b0c(actor, 0x8000);
        func_0205103c(actor);
        CopyVec_546c0((Vec_546c0 *)(actor+0xd4), (Vec_546c0 *)(actor+0xc));
        CopyVec_546c0((Vec_546c0 *)(actor+0xe0), (Vec_546c0 *)actor);
        *(s32 *)(actor + 0x30) = *(s32 *)actor - *(s32 *)(actor + 0xc);
        *(s32 *)(actor + 0x38) = *(s32 *)(actor + 8) - *(s32 *)(actor + 0x14);
        if (*(s32 *)(actor + 0x30) == 0 && *(s32 *)(actor + 0x38) == 0) actor[FIELD_ACTOR_MOVE_CONTACT_FLAGS] |= 8;
        func_020510e8(actor);
        actor[FIELD_ACTOR_MOVE_CONTACT_FLAGS] &= 0xfe;
        actor[FIELD_ACTOR_MOVE_CONTACT_FLAGS] &= 0xfd;
        actor[FIELD_ACTOR_MOVE_CONTACT_FLAGS] &= 0xfb;
        player = *(u8 **)(data_021600ac + 0x68);
        if (player && *(u16 *)(actor + 0x90) == *(u16 *)(*(u8 **)(player + 0xb0) + 4)) {
            *(u16 *)(*(u8 **)(actor + 0xb0) + 4) = 0;
            *(u16 *)(*(u8 **)(player + 0xb0) + 4) = 0;
        }
        actor_resolve_collisions(actor);
        actor_resolve_prop_collisions(actor);
        *(s32 *)(actor + 0x30) = 0;
        *(s32 *)(actor + 0x38) = 0;
        if (*(s32 *)(actor + 0xec) != *(s32 *)actor || *(s32 *)(actor + 0xf4) != *(s32 *)(actor + 8))
            CopyVec_546c0((Vec_546c0 *)(actor + 0xec), (Vec_546c0 *)actor);
    } else {
        *(s32 *)actor += *(s32 *)(actor + 0x30);
        *(s32 *)(actor + 8) += *(s32 *)(actor + 0x38);
    }
    if(actor[FIELD_ACTOR_MOVE_CONTACT_FLAGS]&8) ++*(s16 *)(actor+FIELD_ACTOR_MOVE_BLOCKED_TICKS);
    else if(actor[FIELD_ACTOR_MOVE_CONTACT_FLAGS]&4) ++*(s16 *)(actor+FIELD_ACTOR_MOVE_BLOCKED_TICKS);
    else *(s16 *)(actor+FIELD_ACTOR_MOVE_BLOCKED_TICKS)=0;
    if(*(s16 *)(actor+FIELD_ACTOR_MOVE_BLOCKED_TICKS)>60) {*(s16 *)(actor+FIELD_ACTOR_MOVE_BLOCKED_TICKS)=0;return 1;}
    return 0;
}

#pragma scheduling reset
void func_02054d5c(u8 *actor) {
    /* Aim beyond the player along the approach direction and reset blocked movement. */
    u8 *player = *(u8 **)(data_021600ac + ACTOR_WORLD_PLAYER);
    ActorMotionVec3 direction = { 0, 0, 0 };
    ActorMotionVec3 offset = { 0, 0, 0 };
    s32 distance;

    *(s32 *)(actor + FIELD_ACTOR_AI_TARGET_Y) = 0;
    func_02002128(player, actor, &direction);
    distance = (func_02002388(actor, player) >> 12) + FIELD_AI_PURSUIT_OVERSHOOT;
    func_02002274(&direction, &direction);
    offset.x = direction.x * distance;
    offset.z = direction.z * distance;
    VEC_Add(actor, &offset, actor + FIELD_ACTOR_AI_TARGET);
    *(u16 *)(actor + FIELD_ACTOR_HEADING) = func_020ddc8c(actor, actor + FIELD_ACTOR_AI_TARGET);
    *(s16 *)(actor + FIELD_ACTOR_MOVE_BLOCKED_TICKS) = 0;
}

