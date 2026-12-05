/* 15 functions from 0x02052328 to 0x0205317C (main), found by ds-decomp. */
#include "common.h"
#include "field_actor_ai.h"
#include "actor_animation_flags.h"
typedef struct { s32 x,y,z; } Vec3_02052350;
extern u16 data_02162908[];
extern u16 data_021628f8;
extern s32 data_02170248[];
extern s32 data_02170204[];
extern void func_02002028(s32);
extern long long func_02001fd0(void);

typedef FieldIndicatorScreenPosition Vec2_02052844;

extern u8 *data_02160a80;
static inline u8 *find_node_02052844(u16 id) {
    u8 *node = *(u8 **)(data_02160a80 + 0x3c);
    while (node != NULL) {
        if (*(u32 *)(node + 8) == id) {
            return node;
        }
        node = *(u8 **)(node + 0x38);
    }
    return NULL;
}

extern s32 func_020dd9b4(void *, s32 *);
extern s32 func_02117d80();
extern u32 *data_02155984;
extern u8 *data_02160a80;
extern u8 *gFieldMgr;
static void func_020526f0(Vec2_02052844, u16, s32, s32);
extern void func_020477dc(void *, s32, s32);
extern void *func_02047820(s32);
extern s32 func_020ddc8c(void *, s32);
void func_02052328(void) {
    /* Restore the active camera's default half-field-of-view sine and cosine. */
    data_02155984[CAMERA_PROJECTION_SIN_HALF_FOV / 4] = CAMERA_DEFAULT_SIN_HALF_FOV;
    data_02155984[CAMERA_PROJECTION_COS_HALF_FOV / 4] = CAMERA_DEFAULT_COS_HALF_FOV;
}

#pragma opt_propagation off
s32 func_02052350(s32 actorId)
{
  /* Project the actor to screen space and test the active touch selection area. */
  if ((data_02162908[FIELD_TOUCH_VALID] != 0) && (data_021628f8 != 0))
  {
    s32 *actorPosition = (s32 *) func_02047820(actorId);
    const s32 *viewMatrix = data_02170248;
    const s32 *projectionMatrix = data_02170204;
    s64 worldX = actorPosition[0];
    s64 worldY = actorPosition[1];
    s64 worldZ = actorPosition[2];
    s32 viewX = viewMatrix[9] + (s32) (((worldX * viewMatrix[0]) + (worldY * viewMatrix[3]) + (worldZ * viewMatrix[6])) >> 12);
    s32 viewY = viewMatrix[10] + (s32) (((worldX * viewMatrix[1]) + (worldY * viewMatrix[4]) + (worldZ * viewMatrix[7])) >> 12);
    s32 viewZ = viewMatrix[11] + (s32) (((worldX * viewMatrix[2]) + (worldY * viewMatrix[5]) + (worldZ * viewMatrix[8])) >> 12);
    s32 clipW;
    s32 projectedX;
    s32 projectedY;
    s64 inverseW;
    s32 normalizedX;
    s32 normalizedY;
    clipW = projectionMatrix[15] + ((s32) ((((((s64) viewX) * projectionMatrix[3]) + (((s64) viewY) * projectionMatrix[7])) + (((s64) viewZ) * projectionMatrix[11])) >> 12));
    func_02002028(clipW);
    projectedX = projectionMatrix[12] + ((s32) ((((((s64) viewX) * projectionMatrix[0]) + (((s64) viewY) * projectionMatrix[4])) + (((s64) viewZ) * projectionMatrix[8])) >> 12));
    projectedY = projectionMatrix[13] + ((s32) ((((((s64) viewX) * projectionMatrix[1]) + (((s64) viewY) * projectionMatrix[5])) + (((s64) viewZ) * projectionMatrix[9])) >> 12));
    inverseW = func_02001fd0();
    normalizedY = (s32) (((inverseW * projectedY) + 0x80000000LL) >> 32);
    projectedY = (normalizedY + 4096) >> 1;
    projectedY = (((projectedY << 7) + (projectedY << 6)) + 2048) >> 12;
    normalizedX = (s32) (((inverseW * projectedX) + 0x80000000LL) >> 32);
    projectedX = ((((normalizedX + 4096) >> 1) << 8) + 2048) >> 12;
    projectedY = 192 - projectedY;
    if (((((data_02162908[FIELD_TOUCH_X] - FIELD_TOUCH_HALF_WIDTH) < projectedX) && (projectedX < (data_02162908[FIELD_TOUCH_X] + FIELD_TOUCH_HALF_WIDTH))) && (data_02162908[FIELD_TOUCH_Y] < projectedY)) && (projectedY < (data_02162908[FIELD_TOUCH_Y] + FIELD_TOUCH_HEIGHT)))
    {
      return 1;
    }
  }
  return 0;
}
#pragma opt_propagation on
s32 func_02052520(s32 *worldPosition)
{
  /* Project a world position and test it against the active touch selection area. */
  if ((data_02162908[FIELD_TOUCH_VALID] != 0) && (data_021628f8 != 0))
  {
    const s32 *viewMatrix = data_02170248;
    const s32 *projectionMatrix = data_02170204;
    s64 worldX = worldPosition[0];
    s64 worldY = worldPosition[1];
    s64 worldZ = worldPosition[2];
    s32 viewY = viewMatrix[10] + (s32) (((worldX * viewMatrix[1]) + (worldY * viewMatrix[4]) + (worldZ * viewMatrix[7])) >> 12);
    s32 viewX = viewMatrix[9] + (s32) (((worldX * ((volatile s32 *) viewMatrix)[0]) + (worldY * viewMatrix[3]) + (worldZ * viewMatrix[6])) >> 12);
    s32 viewZ = viewMatrix[11] + (s32) (((worldX * viewMatrix[2]) + (worldY * viewMatrix[5]) + (worldZ * viewMatrix[8])) >> 12);
    s32 clipW;
    s32 projectedX;
    s32 projectedY;
    s64 inverseW;
    s32 normalizedX;
    s32 normalizedY;
    clipW = projectionMatrix[15] + ((s32) ((((((s64) viewX) * projectionMatrix[3]) + (((s64) viewY) * projectionMatrix[7])) + (((s64) viewZ) * projectionMatrix[11])) >> 12));
    func_02002028(clipW);
    projectedX = projectionMatrix[12] + ((s32) ((((((s64) viewX) * projectionMatrix[0]) + (((s64) viewY) * projectionMatrix[4])) + (((s64) viewZ) * projectionMatrix[8])) >> 12));
    projectedY = projectionMatrix[13] + ((s32) ((((((s64) viewX) * projectionMatrix[1]) + (((s64) viewY) * projectionMatrix[5])) + (((s64) viewZ) * projectionMatrix[9])) >> 12));
    inverseW = func_02001fd0();
    normalizedY = (s32) (((inverseW * projectedY) + 0x80000000LL) >> 32);
    projectedY = (normalizedY + 4096) >> 1;
    projectedY = (((projectedY << 7) + (projectedY << 6)) + 2048) >> 12;
    normalizedX = (s32) (((inverseW * projectedX) + 0x80000000LL) >> 32);
    projectedX = ((((normalizedX + 4096) >> 1) << 8) + 2048) >> 12;
    projectedY = 192 - projectedY;
    if (((((data_02162908[FIELD_TOUCH_X] - FIELD_TOUCH_HALF_WIDTH) < projectedX) && (projectedX < (data_02162908[FIELD_TOUCH_X] + FIELD_TOUCH_HALF_WIDTH))) && (data_02162908[FIELD_TOUCH_Y] < projectedY)) && (projectedY < (data_02162908[FIELD_TOUCH_Y] + FIELD_TOUCH_HEIGHT)))
    {
      return 1;
    }
  }
  return 0;
}
#pragma opt_propagation on
extern void func_020ea5d4(void *, s32);
/* Position a field indicator and start or finish its selected animation. */
static void func_020526f0(Vec2_02052844 screenPosition, u16 indicatorId, s32 animationMode, s32 enable) {
    u8 *node = find_node_02052844(indicatorId);
    if (!node) return;
    *(s32 *)(node + MAP_MARKER_SPRITE_X) = screenPosition.x << 12;
    *(s32 *)(node + MAP_MARKER_SPRITE_Y) = (screenPosition.y - FIELD_INDICATOR_Y_OFFSET) << 12;
    if (*(u32 *)(node + MAP_MARKER_SPRITE_FLAGS) & FIELD_INDICATOR_ACTIVE) {
        void *sprite = *(void **)node;
        if (animationMode == 0) {
            if (func_02117d80(sprite) == FIELD_INDICATOR_MODE_0_END)
                *(u32 *)(node + MAP_MARKER_SPRITE_FLAGS) &= ~FIELD_INDICATOR_ACTIVE;
        } else if (animationMode == 1) {
            if (func_02117d80(sprite) == FIELD_INDICATOR_MODE_1_END)
                *(u32 *)(node + MAP_MARKER_SPRITE_FLAGS) &= ~FIELD_INDICATOR_ACTIVE;
        } else if (animationMode == 2) {
            if (func_02117d80(sprite) == FIELD_INDICATOR_MODE_2_END)
                *(u32 *)(node + MAP_MARKER_SPRITE_FLAGS) &= ~FIELD_INDICATOR_ACTIVE;
        } else if (animationMode == 3) {
            if (func_02117d80(sprite) == FIELD_INDICATOR_MODE_3_END)
                *(u32 *)(node + MAP_MARKER_SPRITE_FLAGS) &= ~FIELD_INDICATOR_ACTIVE;
        }
    } else if (enable) {
        *(u32 *)(node + MAP_MARKER_SPRITE_FLAGS) |= FIELD_INDICATOR_ACTIVE;
        func_020ea5d4(node, animationMode);
    }
}

void func_02052844(u8 *actor, s32 animationMode, s32 visibility) {
    /* Update the actor's screen indicator, then show, hide, or deactivate it. */
    u8 *indicator;

    func_020526f0(*(FieldIndicatorScreenPosition *)(actor + FIELD_ACTOR_SCREEN_POSITION), (u16)(*(u16 *)(actor + FIELD_ACTOR_ID) + FIELD_ACTOR_INDICATOR_ID_BASE), animationMode, 1);
    indicator = find_node_02052844(*(u16 *)(actor + FIELD_ACTOR_ID) + FIELD_ACTOR_INDICATOR_ID_BASE);
    if (indicator == NULL) {
        return;
    }
    if (visibility == 1) {
        *(u32 *)(indicator + MAP_MARKER_SPRITE_FLAGS) &= ~FIELD_ACTOR_INDICATOR_HIDDEN;
        return;
    }
    if (visibility == 0) {
        *(u32 *)(indicator + MAP_MARKER_SPRITE_FLAGS) |= FIELD_ACTOR_INDICATOR_HIDDEN;
        return;
    }
    if (visibility == -1) {
        *(u32 *)(indicator + MAP_MARKER_SPRITE_FLAGS) &= ~FIELD_INDICATOR_ACTIVE;
    }
}

void func_02052904(s32 actionIndex) {
    /* Apply a sprite action to AI actors that have model resources. */
    u8 *actor = *(u8 **)(gFieldMgr + FIELD_MANAGER_ACTION_ACTORS);
    while (actor != NULL) {
        if (*(u16 *)(actor + FIELD_ACTOR_MODEL_ID) != FIELD_MODEL_RESOURCELESS && *(s32 *)(actor + FIELD_ACTOR_AI) != 0) {
            func_020477dc(actor, actionIndex, 0);
        }
        actor = *(u8 **)(actor + FIELD_ACTOR_ACTION_NEXT);
    }
}

void func_0205295c(void) {
    /* Start a 45-frame blink on the player actor. */
    u8 *player = func_02047820(FIELD_PLAYER_ACTOR_ID);
    if (player != NULL) {
        *(u32 *)(player + FIELD_ACTOR_FLAGS) |= FIELD_ACTOR_BLINK_ACTIVE;
        *(u8 *)(player + FIELD_ACTOR_BLINK_TIMER) = FIELD_ACTOR_DEFAULT_BLINK_FRAMES;
    }
}

void func_02052984(u8 blinkFrames) {
    /* Start the player actor's blink effect for the requested number of updates. */
    u8 *player = func_02047820(FIELD_PLAYER_ACTOR_ID);
    if (player != NULL) {
        *(u32 *)(player + FIELD_ACTOR_FLAGS) |= FIELD_ACTOR_BLINK_ACTIVE;
        *(u8 *)(player + FIELD_ACTOR_BLINK_TIMER) = blinkFrames;
    }
}

/* Test whether the facing angle points within a quarter turn of the target position. */
s32 func_020529ac(void *position, s32 facingAngle, s32 targetPosition) {
    s32 targetAngle = func_020ddc8c(position, targetPosition);
    s32 rearArcStart = targetAngle + 0x3ffc;
    if ((u32)targetAngle < 0x3ffc) {
        if (facingAngle < rearArcStart || facingAngle > targetAngle + 0xc004) return 1;
    } else {
        rearArcStart %= 0x10000;
        if (facingAngle < rearArcStart && facingAngle > targetAngle - 0x3ffc) return 1;
        if ((u32)targetAngle > 0xc004) {
            if (facingAngle < rearArcStart || facingAngle > targetAngle - 0x3ffc) return 1;
        }
    }
    return 0;
}

/* Return bit 1 for a pending animation resource and bit 0 for a matching frame. */
u32 func_02052a54(void *actor, s32 expectedFrame) {
    s32 pendingAnimation;
    u32 flags = 0;
    s32 animation = func_020dd9b4(actor, &pendingAnimation);
    if (pendingAnimation != 0) {
        flags |= 2;
    }
    if (expectedFrame == func_02117d80(animation)) {
        flags |= 1;
    }
    return flags;
}
extern void func_02053824(void *);
extern void func_02052d30(void *);
extern u32 gLcgState[3];
extern const s16 gSinCosTable[];
extern void func_02053fdc(void *);
extern void func_02054118(void *);
extern s32 func_02054330(void *);
extern s32 func_020541d8(void *);
extern void func_02054d5c(void *);
extern void func_02054018(void *);
extern void *func_0204785c(u32, u32);
extern void *func_02046f90(u16, u16);
extern void func_02052240(void *);
typedef struct Vec3_02052d30 { s32 x, y, z; } Vec3_02052d30;
static void func_02053038(void *);
extern void func_0205317c(void *);
extern void func_0205366c(void *);
extern void func_02053d90(void *);
extern void func_02053f6c(void *);
extern void func_02053f94(void *);
u32 func_02052a88(u8 *actor, s32 frameIndex) {
    /* Report a pending animation in bit 1 and a matching current frame in bit 0. */
    u8 *resource = *(u8 **)(actor + FIELD_ACTOR_MODEL_RESOURCE);
    s32 pendingAnimation = *(s32 *)(resource + ACTOR_ANIM_RESOURCE_PENDING);
    void *animation = *(void **)resource;
    u32 status = 0;
    if (pendingAnimation != 0) {
        status |= 2;
    }
    if (frameIndex == func_02117d80(animation)) {
        status |= 1;
    }
    return status;
}

/* Update shared field actor behavior, then dispatch the current AI mode. */
void func_02052abc(u8 *actor) {
    u8 *ai;
    if (actor == NULL || (ai = *(u8 **)(actor + FIELD_ACTOR_AI)) == NULL) {
        return;
    }
    if (*(u8 *)(ai + FIELD_AI_MODE) != 0) {
        func_02053824(actor);
    }
    switch (*(u8 *)(ai + FIELD_AI_MODE)) {
        case 1:
            func_02052d30(actor);
            break;
        case 2:
            func_02053038(actor);
            break;
        case 3:
            func_0205317c(actor);
            break;
        case 4:
            func_0205366c(actor);
            break;
        case 5:
            func_02053d90(actor);
            break;
        case 7:
            func_02053f6c(actor);
            break;
        case 8:
            func_02053f94(actor);
            break;
    }
}

extern u8 *data_021600ac;
extern u8 *data_02160204;
extern u8 *data_02160200;
extern s32 func_0210c2f4(void *, void *);
extern void func_0206e8f0(s32, void *, s32);
extern void func_0207ae48(s32, s32);
extern void func_0210d27c(s32);
extern void func_0205440c(void *, s32);
extern void func_02047490(void *);
void func_02052b68(void) {
    /* Trigger nearby hazards, damage the party, then remove each after its delay. */
    u8 *hazardActor;
    u8 *playerActor = *(u8 **)(data_021600ac + 0x68);

    if (playerActor == NULL) {
        return;
    }
    hazardActor = *(u8 **)(data_02160204 + 0xe8);
    while (hazardActor != NULL) {
        u16 actorId = *(u16 *)(hazardActor + FIELD_ACTOR_ID);
        if (actorId > 4000 && actorId < 5000) {
            switch (*(u16 *)(hazardActor + 0x96)) {
            case 0:
                break;
            case 1:
                if (*(u32 *)(playerActor + 0xac) & 0x2000) {
                    return;
                }
                if (func_0210c2f4(playerActor, hazardActor) < 0x10000) {
                    u8 *linkedActor = func_02047820((u16)(*(u16 *)(hazardActor + FIELD_ACTOR_ID) - 0xfa1));
                    struct {
                        s32 x;
                        s32 y;
                        s32 z;
                    } effectPosition;
                    if (linkedActor != NULL) {
                        *(u16 *)(*(u8 **)(linkedActor + FIELD_ACTOR_AI) + FIELD_AI_ACTION_LATCH) = 0;
                    }
                    effectPosition = *(typeof(effectPosition) *)hazardActor;
                    effectPosition.x -= 0x10000;
                    func_0206e8f0(8, &effectPosition, 2);
                    func_0206e8f0(1, &effectPosition, 2);
                    func_02052984(10);
                    func_0207ae48(0, 30);
                    func_0210d27c(0x2b);
                    func_0210d27c(0x27);
                    *(u32 *)(playerActor + 0xac) |= 0x800;
                    if (*(u32 *)(data_02160200 + 0x34) & 0x40) {
                        *(u16 *)(hazardActor + 0x96) = 2;
                    } else {
                        func_0205440c(hazardActor, 1);
                        *(u16 *)(hazardActor + 0x96) = 2;
                    }
                }
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                *(u32 *)(playerActor + 0xac) |= 0x800;
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                *(u16 *)(hazardActor + 0x96) += 1;
                break;
            case 12:
                func_02047490(hazardActor);
                *(u32 *)(playerActor + 0xac) &= ~0x800;
                break;
            }
        }
        hazardActor = *(u8 **)(hazardActor + 0x134);
    }
}

/* Update field actor reactions and behavior, including a chance-based forward spawn. */
void func_02052d30(void *actorPointer) {
    u8 *actor = (u8 *)actorPointer;
    u8 *ai = *(u8 **)(actor + FIELD_ACTOR_AI);

    if (ai[0x24] == 0 && *(u16 *)(ai + 0x26) != 0x16) {
        if (func_02054330(actor) != 0 && (u32)*(u16 *)(ai + 0x26) >= 0x14 && ai[FIELD_AI_PROXIMITY_LATCH] == 0) {
            ai[FIELD_AI_MODE] = 3;
            *(u16 *)(ai + FIELD_AI_PHASE) = 0;
            ai[FIELD_AI_TIMER] = ai[FIELD_AI_TIMER_RELOAD];
            ai[FIELD_AI_PROXIMITY_LATCH] = 1;
            return;
        }
        if (func_020541d8(actor) != 0 && ai[FIELD_AI_PROXIMITY_LATCH] == 0) {
            ai[FIELD_AI_MODE] = 2;
            *(u16 *)(ai + FIELD_AI_PHASE) = 0;
            ai[FIELD_AI_TIMER] = ai[FIELD_AI_TIMER_RELOAD];
            ai[FIELD_AI_PROXIMITY_LATCH] = 1;
            func_02054d5c(actor);
            return;
        }
    }

    func_02053fdc(ai);
    func_02054118(actor);

    switch (ai[FIELD_AI_BEHAVIOR]) {
    case 0x15:
    case 0x16:
        func_02052844(actor, 3, 0);
        return;
    case 0x1f:
        goto done;
    case 0x29:
    case 0x2a:
        *(u32 *)(actor + 0xac) |= 0x4000;
        *(u32 *)(actor + 0x80) &= ~0x2;
        if (ai[FIELD_AI_BEHAVIOR] == 0x29) return;
        goto done;
    case 0x34:
        if (*(u16 *)(ai + FIELD_AI_PHASE) == 0 && ai[FIELD_AI_TIMER] == ai[FIELD_AI_TIMER_RELOAD] - 1 && *(u16 *)(ai + FIELD_AI_ACTION_LATCH) == 0) {
            s32 randomMagnitude = (s8)((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0]
                         + gLcgState[2]) >> 16) * 0xc8) >> 16) - 0x64);
            s8 chance;
            if (randomMagnitude < 0) randomMagnitude = -randomMagnitude;
            chance = (s8)randomMagnitude;
            if (chance < 0x19) {
                if (func_0204785c(0x14a1, (u16)(*(u16 *)(actor + FIELD_ACTOR_ID) + 0xfa1)) == NULL) {
                    u8 *spawnedActor = func_02046f90(0x14a1, (u16)(*(u16 *)(actor + FIELD_ACTOR_ID) + 0xfa1));
                    if (spawnedActor != NULL) {
                        *(Vec3_02052d30 *)spawnedActor = *(Vec3_02052d30 *)actor;
                        *(s32 *)(spawnedActor + 0) = gSinCosTable[((*(u16 *)(actor + FIELD_ACTOR_HEADING) % 0x10000) >> 4) * 2] * 0x18
                                          + *(s32 *)(spawnedActor + 0);
                        *(s32 *)(spawnedActor + 8) = gSinCosTable[((*(u16 *)(actor + FIELD_ACTOR_HEADING) % 0x10000) >> 4) * 2 + 1] * 0x18
                                          + *(s32 *)(spawnedActor + 8);
                        func_02052240(spawnedActor);
                        func_020477dc(spawnedActor, 0, 0);
                        *(u32 *)(spawnedActor + 0xac) &= ~1;
                        *(u16 *)(spawnedActor + 0x96) = 1;
                        *(u32 *)(spawnedActor + 0x80) |= 2;
                    }
                    *(u16 *)(ai + FIELD_AI_ACTION_LATCH) = 1;
                }
            }
        }
        goto done;
    case 0x3e:
        goto done;
    case 0x47:
    case 0x51:
        if (*(u16 *)(ai + FIELD_AI_ACTION_LATCH) == 0) {
            func_0205440c(actor, 0);
        }
        goto done;
    default:
        goto done;
    }
done:
    func_02054018(actor);
}
