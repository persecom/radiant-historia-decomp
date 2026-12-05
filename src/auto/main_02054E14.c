/* 12 functions from 0x02054E14 to 0x02055E14 (main), found by ds-decomp. */
#include "common.h"

#include "actor_motion.h"
#include "quad_renderer.h"
#include "field_actor_ai.h"
typedef ActorMotionVec3 Vec_0205530c;
extern const s16 gSinCosTable[];
static inline s16 Sin_0205530c(s32 a) { return gSinCosTable[((a % 65536) >> 4)*2]; }
static inline s16 Cos_0205530c(s32 a) { return gSinCosTable[((a % 65536) >> 4)*2+1]; }
static inline void SetVec_0205530c(Vec_0205530c *dst, s32 x, s32 y, s32 z) { dst->x=x; dst->y=y; dst->z=z; }
static inline void AddVec_0205530c(Vec_0205530c *dst, const Vec_0205530c *a, const Vec_0205530c *b) { dst->x = a->x+b->x; dst->y = a->y+b->y; dst->z = a->z+b->z; }
static inline void CopyVec_0205530c(Vec_0205530c *dst, const Vec_0205530c *src) { dst->x = src->x; dst->y = src->y; dst->z = src->z; }
static inline s16 Table_02055564(s32 index) { return gSinCosTable[index]; }

typedef struct {
    void *f0;
    u32 f4[4];
} UnkEntry_02055c90;

typedef struct {
    UnkEntry_02055c90 entries[2];
} UnkData_02055c90;

extern u8 *data_021600ac;
extern u8 *data_021600c0;
extern u32 data_02155c3c;
extern const UnkData_02055c90 data_0213f31c;
extern char data_02146550[];

extern void func_02002128(void *, void *, void *);
extern s32 func_02002388(void *, void *);
extern void func_02002274(void *, void *);
extern void func_020020f8(void *, void *, void *);
extern void *func_0210c594(u32, u32);
extern void func_0210d9e4(void *);
extern void func_021167ac(void *, s32);
extern void func_02055994(void);
extern void func_02055bac(void);
extern void func_02055c90(s32);
extern void func_02055ebc(void);
extern void func_02005e80(void *, const char *, ...);
extern void *func_02055d28(void *, u16);
extern void func_02124e68(void *);
extern void func_0212501c(void *);
extern void *func_0203be60(void *, void *, void *);
extern void func_021167f0(void *, void *);
extern void func_0210c5dc(void *);

extern u32 gLcgState[3];
extern void func_02052844(void *, s32, s32);
extern void func_0210d27c(s32);
extern s32 func_020ddc8c(void *, void *);
extern void func_020477dc(void *, s32, s32);
extern void func_020495fc(void *, s32);
extern void func_02050b0c(void *, s32);
extern void func_0205103c(void *);
extern void func_020510e8(void *);
extern void actor_resolve_collisions(void *);
extern void actor_resolve_prop_collisions(void *);
/* Move toward the target in two collision-checked steps, then choose the next behavior when the burst ends. */
s32 func_02054e14(u8 *actor) {
    u8 *behavior = *(u8 **)(actor + 0xd0);
    s32 movementPass;
    s32 heading;
    Vec_0205530c velocity;

    if ((func_02002388(actor, actor + 0x1b4) >> 12) < 3) {
        u32 randomValue;
        *(s16 *)(actor + 0x98) = 0;
        randomValue = gLcgState[1] * gLcgState[0] + gLcgState[2];
        gLcgState[0] = randomValue;
        if ((u16)(((randomValue >> 16) * 100) >> 16) < 50) {
            func_02052844(actor, 0, -1);
            func_02052844(actor, 3, 0);
            behavior[1] = 8;
            *(u16 *)(behavior + 4) = 0;
            if (behavior[0x25] != 0x47 && behavior[0x25] != 0x51) {
                *(u16 *)(behavior + 6) = 0;
            }
            func_0210d27c(0x8a);
        } else {
            *(u16 *)(behavior + 4) = 0;
            if (behavior[0x25] == 0x47 || behavior[0x25] == 0x51) {
                *(u16 *)(behavior + 6) = 2;
                behavior[1] = 3;
            } else {
                *(u16 *)(behavior + 6) = 0;
                behavior[1] = 1;
            }
        }
        return 0;
    }

    heading = func_020ddc8c(actor, actor + 0x1b4);
    *(s32 *)(actor + 0x30) = Sin_0205530c(heading) * 8;
    *(s32 *)(actor + 0x38) = Cos_0205530c(heading) * 8;
    *(s32 *)(actor + 0x30) = (*(s32 *)(actor + 0x30) * (s32)((f32)(*(s16 *)(actor + 0x98) + 10) / 10.0f)) / 2;
    *(s32 *)(actor + 0x38) = (*(s32 *)(actor + 0x38) * (s32)((f32)(*(s16 *)(actor + 0x98) + 10) / 10.0f)) / 2;
    CopyVec_0205530c(&velocity, (Vec_0205530c *)(actor + 0x30));

    for (movementPass = 0; movementPass < 2; movementPass++) {
        CopyVec_0205530c((Vec_0205530c *)(actor + 0x30), &velocity);
        CopyVec_0205530c((Vec_0205530c *)(actor + 0xc), (Vec_0205530c *)actor);
        CopyVec_0205530c((Vec_0205530c *)(actor + 0xd4), (Vec_0205530c *)actor);
        SetVec_0205530c((Vec_0205530c *)(actor + 0xe0), *(s32 *)actor + velocity.x, *(s32 *)(actor + 4), *(s32 *)(actor + 8) + velocity.z);
        func_020477dc(actor, 2, 1);
        if (*(u32 *)(actor + 0xac) & 1) {
            u8 *otherActor;
            *(u16 *)(*(u8 **)(actor + 0xb0) + 4) = 0;
            func_020495fc(actor, 0);
            func_02050b0c(actor, 0);
            func_02050b0c(actor, 0x8000);
            func_0205103c(actor);
            CopyVec_0205530c((Vec_0205530c *)(actor + 0xd4), (Vec_0205530c *)(actor + 0xc));
            CopyVec_0205530c((Vec_0205530c *)(actor + 0xe0), (Vec_0205530c *)actor);
            *(s32 *)(actor + 0x30) = *(s32 *)actor - *(s32 *)(actor + 0xc);
            *(s32 *)(actor + 0x38) = *(s32 *)(actor + 8) - *(s32 *)(actor + 0x14);
            if (*(s32 *)(actor + 0x30) == 0 && *(s32 *)(actor + 0x38) == 0) {
                actor[0xa4] |= 8;
            }
            func_020510e8(actor);
            actor[0xa4] &= 0xfe;
            actor[0xa4] &= 0xfd;
            actor[0xa4] &= 0xfb;
            otherActor = *(u8 **)(data_021600ac + 0x68);
            if (otherActor && *(u16 *)(actor + 0x90) == *(u16 *)(*(u8 **)(otherActor + 0xb0) + 4)) {
                *(u16 *)(*(u8 **)(actor + 0xb0) + 4) = 0;
                *(u16 *)(*(u8 **)(otherActor + 0xb0) + 4) = 0;
            }
            actor_resolve_collisions(actor);
            actor_resolve_prop_collisions(actor);
            *(s32 *)(actor + 0x30) = 0;
            *(s32 *)(actor + 0x38) = 0;
            if (*(s32 *)(actor + 0xec) != *(s32 *)actor || *(s32 *)(actor + 0xf4) != *(s32 *)(actor + 8)) {
                CopyVec_0205530c((Vec_0205530c *)(actor + 0xec), (Vec_0205530c *)actor);
            }
        } else {
            *(s32 *)actor += velocity.x;
            *(s32 *)(actor + 8) += velocity.z;
        }
    }

    *(s16 *)(actor + 0x98) += 1;
    if (*(s16 *)(actor + 0x98) > 7) {
        u32 randomValue;
        *(s16 *)(actor + 0x98) = 0;
        randomValue = gLcgState[1] * gLcgState[0] + gLcgState[2];
        gLcgState[0] = randomValue;
        if ((u16)(((randomValue >> 16) * 100) >> 16) < 50) {
            func_02052844(actor, 0, -1);
            func_02052844(actor, 3, 0);
            behavior[1] = 8;
            *(u16 *)(behavior + 4) = 0;
            if (behavior[0x25] != 0x47 && behavior[0x25] != 0x51) {
                *(u16 *)(behavior + 6) = 0;
            }
            func_0210d27c(0x8a);
        } else {
            *(u16 *)(behavior + 4) = 0;
            if (behavior[0x25] == 0x47 || behavior[0x25] == 0x51) {
                *(u16 *)(behavior + 6) = 2;
                behavior[1] = 3;
            } else {
                *(u16 *)(behavior + 6) = 0;
                behavior[1] = 1;
            }
        }
    }
    return 0;
}

/* Extend the player-to-actor direction by 80 units to choose a retreat destination. */
void func_02055240(u8 *actor) {
    u8 *player = *(u8 **)(data_021600ac + ACTOR_WORLD_PLAYER);
    ActorMotionVec3 retreatDirection = { 0, 0, 0 };
    ActorMotionVec3 retreatOffset = { 0, 0, 0 };
    s32 retreatDistance;

    *(s32 *)(actor + FIELD_ACTOR_AI_TARGET_Y) = 0;
    func_02002128(actor, player, &retreatDirection);
    retreatDistance = (func_02002388(actor, player) >> 12) + FIELD_AI_RETREAT_EXTENSION;
    func_02002274(&retreatDirection, &retreatDirection);
    retreatOffset.x = retreatDirection.x * retreatDistance;
    retreatOffset.z = retreatDirection.z * retreatDistance;
    func_020020f8(player, &retreatOffset, actor + FIELD_ACTOR_AI_TARGET);
    *(s16 *)(actor + FIELD_ACTOR_MOVE_BLOCKED_TICKS) = 0;
}

/* Advance the actor's behavior timer, resetting it after 120 ticks. */
s32 func_020552e4(u8 *actor) {
    *(s16 *)(actor + 0x98) += 1;
    if (*(s16 *)(actor + 0x98) > 120) {
        *(s16 *)(actor + 0x98) = 0;
        return 1;
    }
    return 0;
}

/* Move away from the player at the behavior's retreat speed, resolving terrain and actor collisions. */
void func_0205530c(u8 *actor) {
    u8 *behavior = *(u8 **)(actor + ACTOR_BEHAVIOR);

    *(u16 *)(actor + ACTOR_HEADING) = func_020ddc8c(*(u8 **)(data_021600ac + 0x68), actor);
    *(s32 *)(actor + ACTOR_VELOCITY_X) = (s16)behavior[0x1a] * gSinCosTable[((*(u16 *)(actor + ACTOR_HEADING) % 65536) >> 4) * 2];
    *(s32 *)(actor + ACTOR_VELOCITY_Z) = (s16)behavior[0x1a] * gSinCosTable[((*(u16 *)(actor + ACTOR_HEADING) % 65536) >> 4) * 2 + 1];

    CopyVec_0205530c((Vec_0205530c *)(actor + ACTOR_PREVIOUS_POSITION), (Vec_0205530c *)actor);
    CopyVec_0205530c((Vec_0205530c *)(actor + ACTOR_MOVE_START), (Vec_0205530c *)actor);
    SetVec_0205530c((Vec_0205530c *)(actor+0xe0), *(s32 *)actor + *(s32 *)(actor+0x30), *(s32 *)(actor+4), *(s32 *)(actor+8) + *(s32 *)(actor+0x38));

    if (*(u16 *)(actor + ACTOR_KIND) < 700) {
        func_020477dc(actor, 1, 1);
    } else {
        func_020477dc(actor, 0, 1);
    }

    if (*(u32 *)(actor + ACTOR_MOTION_FLAGS) & 1) {
        u8 *player;
        *(u16 *)(*(u8 **)(actor + ACTOR_HIT_INFO) + 4) = 0;
        func_020495fc(actor, 0);
        func_02050b0c(actor, 0);
        func_02050b0c(actor, 0x8000);
        func_0205103c(actor);
        CopyVec_0205530c((Vec_0205530c *)(actor + ACTOR_MOVE_START), (Vec_0205530c *)(actor + ACTOR_PREVIOUS_POSITION));
        CopyVec_0205530c((Vec_0205530c *)(actor + ACTOR_MOVE_END), (Vec_0205530c *)actor);
        *(s32 *)(actor + ACTOR_VELOCITY_X) = *(s32 *)actor - *(s32 *)(actor + ACTOR_PREVIOUS_POSITION);
        *(s32 *)(actor + ACTOR_VELOCITY_Z) = *(s32 *)(actor + 8) - *(s32 *)(actor + ACTOR_PREVIOUS_POSITION + 8);
        if (*(s32 *)(actor + ACTOR_VELOCITY_X) == 0 && *(s32 *)(actor + ACTOR_VELOCITY_Z) == 0) {
            actor[0xa4] |= 8;
        }
        func_020510e8(actor);
        actor[0xa4] &= 0xfe;
        actor[0xa4] &= 0xfd;
        actor[0xa4] &= 0xfb;
        player = *(u8 **)(data_021600ac + 0x68);
        if (player && *(u16 *)(actor + ACTOR_INSTANCE_ID) == *(u16 *)(*(u8 **)(player + 0xb0) + 4)) {
            *(u16 *)(*(u8 **)(actor + ACTOR_HIT_INFO) + 4) = 0;
            *(u16 *)(*(u8 **)(player + 0xb0) + 4) = 0;
        }
        actor_resolve_collisions(actor);
        actor_resolve_prop_collisions(actor);
        *(s32 *)(actor + ACTOR_VELOCITY_X) = 0;
        *(s32 *)(actor + ACTOR_VELOCITY_Z) = 0;
        if (*(s32 *)(actor + ACTOR_LAST_POSITION) != *(s32 *)actor || *(s32 *)(actor + ACTOR_LAST_POSITION_Z) != *(s32 *)(actor + 8)) {
            CopyVec_0205530c((Vec_0205530c *)(actor + ACTOR_LAST_POSITION), (Vec_0205530c *)actor);
        }
    } else {
        *(s32 *)actor += *(s32 *)(actor + ACTOR_VELOCITY_X);
        *(s32 *)(actor + 8) += *(s32 *)(actor + ACTOR_VELOCITY_Z);
    }
}

/* Move toward the destination with collision checks, stopping on arrival or contact. */
void func_02055564(u8 *actor, s32 speed) {
    u8 *behavior = *(u8 **)(actor + ACTOR_BEHAVIOR);
    u16 id;
    s32 stepDistance;
    s32 zero = 0;
    s32 angle;
    ActorMotionVec3 pos, next;
    s32 dx, dz;
    behavior[ACTOR_BEHAVIOR_MOVING] = 1;
    *(u16 *)(actor + ACTOR_HEADING) = func_020ddc8c(actor, actor+ACTOR_DESTINATION);
    *(s32 *)(actor+ACTOR_VELOCITY_X) = speed * Sin_0205530c(*(u16 *)(actor+ACTOR_HEADING));
    *(s32 *)(actor+ACTOR_VELOCITY_Z) = speed * Cos_0205530c(*(u16 *)(actor+ACTOR_HEADING));
    CopyVec_0205530c((ActorMotionVec3 *)(actor+ACTOR_PREVIOUS_POSITION), (ActorMotionVec3 *)actor);
    CopyVec_0205530c((ActorMotionVec3 *)(actor+ACTOR_MOVE_START), (ActorMotionVec3 *)actor);
    SetVec_0205530c((ActorMotionVec3 *)(actor+ACTOR_MOVE_END), *(s32 *)actor + *(s32 *)(actor+ACTOR_VELOCITY_X), *(s32 *)(actor+4), *(s32 *)(actor+8) + *(s32 *)(actor+ACTOR_VELOCITY_Z));
    if (*(u16 *)(actor + ACTOR_KIND) < 700) func_020477dc(actor, 1, 1);
    else func_020477dc(actor, zero, 1);
    if (*(u32 *)(actor + ACTOR_MOTION_FLAGS) & 1) {
        u8 *otherActor;
        *(u16 *)(*(u8 **)(actor + ACTOR_HIT_INFO) + 4) = zero;
        func_020495fc(actor, zero);
        func_02050b0c(actor, zero);
        func_02050b0c(actor, 0x8000);
        func_0205103c(actor);
        CopyVec_0205530c((ActorMotionVec3 *)(actor+ACTOR_MOVE_START), (ActorMotionVec3 *)(actor+ACTOR_PREVIOUS_POSITION));
        CopyVec_0205530c((ActorMotionVec3 *)(actor+ACTOR_MOVE_END), (ActorMotionVec3 *)actor);
        *(s32 *)(actor + ACTOR_VELOCITY_X) = *(s32 *)actor - *(s32 *)(actor + ACTOR_PREVIOUS_POSITION);
        *(s32 *)(actor + ACTOR_VELOCITY_Z) = *(s32 *)(actor + 8) - *(s32 *)(actor + 0x14);
        if (*(s32 *)(actor + ACTOR_VELOCITY_X) == 0 && *(s32 *)(actor + ACTOR_VELOCITY_Z) == 0) actor[ACTOR_CONTACT_FLAGS] |= 8;
        func_020510e8(actor);
        actor[ACTOR_CONTACT_FLAGS] &= ~1;
        actor[ACTOR_CONTACT_FLAGS] &= ~2;
        actor[ACTOR_CONTACT_FLAGS] &= ~4;
        otherActor = *(u8 **)(data_021600ac + 0x68);
        if (otherActor && *(u16 *)(actor + ACTOR_INSTANCE_ID) == *(u16 *)(*(u8 **)(otherActor + ACTOR_HIT_INFO) + 4)) {
            *(u16 *)(*(u8 **)(actor + ACTOR_HIT_INFO) + 4) = zero;
            *(u16 *)(*(u8 **)(otherActor + ACTOR_HIT_INFO) + 4) = zero;
        }
        actor_resolve_collisions(actor);
        actor_resolve_prop_collisions(actor);
        *(s32 *)(actor + ACTOR_VELOCITY_X) = zero;
        *(s32 *)(actor + ACTOR_VELOCITY_Z) = zero;
        if (*(s32 *)(actor + ACTOR_LAST_POSITION) != *(s32 *)actor || *(s32 *)(actor + ACTOR_LAST_POSITION_Z) != *(s32 *)(actor + 8))
            CopyVec_0205530c((ActorMotionVec3 *)(actor + ACTOR_LAST_POSITION), (ActorMotionVec3 *)actor);
    } else {
        *(s32 *)actor += *(s32 *)(actor + ACTOR_VELOCITY_X);
        *(s32 *)(actor + 8) += *(s32 *)(actor + ACTOR_VELOCITY_Z);
    }
    stepDistance = speed << 12;
    if (func_0210c2f4(actor, actor+ACTOR_DESTINATION) < stepDistance || actor[ACTOR_CONTACT_FLAGS]) {
        func_020477dc(actor, 2, 1);
        if (stepDistance > func_0210c2f4(actor, actor+ACTOR_DESTINATION)) {
            *(s32 *)actor = *(s32 *)(actor+ACTOR_DESTINATION);
            *(s32 *)(actor+8) = *(s32 *)(actor+ACTOR_DESTINATION_Z);
        }
        behavior[ACTOR_BEHAVIOR_MOVING] = zero;
    }
}

/* Create the HUD overlay, register its tasks, and load its textures and initial elements. */
void func_02055804(s32 textureVariant) {
    if (data_021600c0 != NULL) {
        return;
    }
    data_021600c0 = func_0210c594(HUD_OVERLAY_SIZE, data_02155c3c);
    *(void **)(data_021600c0 + HUD_OVERLAY_UPDATE_TASK) = (void *)func_02055994;
    *(u32 *)(data_021600c0 + HUD_OVERLAY_UPDATE_PRIORITY) = HUD_OVERLAY_TASK_PRIORITY;
    func_0210d9e4(data_021600c0 + HUD_OVERLAY_UPDATE_TASK);
    *(void **)(data_021600c0 + HUD_OVERLAY_DRAW_TASK) = (void *)func_02055bac;
    *(u32 *)(data_021600c0 + HUD_OVERLAY_DRAW_PRIORITY) = HUD_OVERLAY_TASK_PRIORITY;
    func_0210d9e4(data_021600c0 + HUD_OVERLAY_DRAW_TASK);
    func_021167ac(data_021600c0 + HUD_OVERLAY_ELEMENTS, HUD_OVERLAY_ELEMENT_LINK);
    func_021167ac(data_021600c0 + HUD_OVERLAY_TEXTURES, HUD_OVERLAY_TEXTURE_LINK);
    func_02055c90(textureVariant);
    func_02055ebc();
}

/* Release both owned lists, unregister the manager's two entries, and free the manager. */
void func_020558b4(void) {
    void *listNode;
    void **resourceEntry;
    if (data_021600c0 == NULL) return;
    while ((listNode = *(void **)(data_021600c0 + 0x34)) != NULL) {
        linked_list_remove(data_021600c0 + 0x34, listNode);
        if (listNode != NULL) func_0210c5dc(listNode);
    }
    while ((resourceEntry = *(void ***)(data_021600c0 + 0x40)) != NULL) {
        linked_list_remove(data_021600c0 + 0x40, resourceEntry);
        func_0210eb80(*resourceEntry);
        if (*resourceEntry != NULL) { func_0210c5dc(*resourceEntry); *resourceEntry = NULL; }
        if (resourceEntry != NULL) func_0210c5dc(resourceEntry);
    }
    func_0210da14(data_021600c0 + 0xc);
    func_0210da14(data_021600c0 + 0x20);
    if (data_021600c0 != NULL) { func_0210c5dc(data_021600c0); data_021600c0 = NULL; }
}

void *func_02055dd8(u16);
#pragma push
#pragma optimization_level 3
