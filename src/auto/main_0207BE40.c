/* 8 functions from 0x0207B398 to 0x0207C328 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    s32 x;
    s32 unk4;
    s32 y;
} Vec3;

extern u8 *data_021600f0;
extern u8 *data_021600ac;
extern s32 func_0201f884(s32);
extern s32 func_020201f4(s32, s32);
extern s32 func_0201ff0c(s32);
extern void func_020477dc(void *, s32, s32);
extern void *func_02021f10(u32);
extern void func_0210d27c(s32);

extern s32 data_02170248[];
extern s32 data_02170204[];
extern u8 *data_02160200;
extern u8 *gFieldMgr;
extern u8 *data_02160204;
extern u8 data_0214846c[];
extern u32 gLcgState[];
extern u8 data_02148494[];
extern u8 data_021484ac[];
extern u8 data_021484c4[];
extern s32 func_0207b35c(void *);
extern s32 func_0207bee0(u8 *);
extern s32 func_02043964(u16);
extern void func_02055240(void *);
extern void func_02052844(void *, s32, s32);
extern void func_0206e8f0(s32, void *, s32);
extern void func_02047490(void *);
extern void func_02002028(s32);
extern u64 func_02001fd0(void);
extern s32 func_0207bff0(u8 *, f32);
extern void *func_020f0aa4(u16);
extern void func_020f09d4(void *);
extern void func_0204487c(void *);
extern void func_0210eb98(void *, s32, u16, u16);
extern u8 *func_020f57e8(void);
extern void func_020522d4(void *, s32, s32);
extern void func_020468b0(s32);
extern void func_02052904(s32);
extern void func_0205443c(s32);
#pragma push
#pragma optimization_level 4
#pragma scheduling off
#pragma opt_propagation off

#pragma pop

/* Return horizontal distance after scaling each axis through the soft-float helpers. */
s32 func_0207be40(s32 *position, s32 *origin, s32 xScaleBits, s32 zScaleBits) {
    s32 scaledX = func_0201ff0c(func_020201f4(func_0201f884(position[0] - origin[0]), xScaleBits));
    s32 scaledZ = func_0201ff0c(func_020201f4(func_0201f884(position[2] - origin[2]), zScaleBits));
    s64 squaredDistance = (s64)scaledX * scaledX;
    squaredDistance += (s64)scaledZ * scaledZ;
    *(volatile u16 *)HW_SQRT_CONTROL = HW_SQRT_MODE_64;
    *(volatile u64 *)HW_SQRT_OPERAND = (u64)squaredDistance << 2;
    while (*(volatile u16 *)HW_SQRT_CONTROL & HW_SQRT_BUSY) {
    }
    return (*(volatile s32 *)HW_SQRT_RESULT + 1) >> 1;
}
#pragma opt_propagation on
extern const s16 gSinCosTable[];
/* Test the forward interaction ellipse and a 32-unit height tolerance. */
s32 func_0207bee0(u8 *object) {
    u8 *referenceObject = *(u8 **)(data_021600ac + 0x68);
    s32 forwardOffset = 0x18;
    s32 depthScaleBits = 0x3f800000;
    Vec3 interactionOrigin;
    Vec3 objectPosition;

    if (*(u16 *)(referenceObject + 0x92) == 0x8000) {
        forwardOffset = 0x12;
        depthScaleBits = 0x3f8ccccd;
    }

    interactionOrigin.x = (*(s32 *)(referenceObject + 0xfc) << 12) - gSinCosTable[((*(u16 *)(referenceObject + 0x92) % 0x10000) >> 4) * 2] * 0x18;
    interactionOrigin.y = (*(s32 *)(referenceObject + 0x100) << 12) - forwardOffset * gSinCosTable[((*(u16 *)(referenceObject + 0x92) % 0x10000) >> 4) * 2 + 1];
    objectPosition.x = *(s32 *)(object + 0xfc) << 12;
    objectPosition.y = *(s32 *)(object + 0x100) << 12;

    if (func_0207be40(&interactionOrigin.x, &objectPosition.x, 0x3f19999a, depthScaleBits) < ((*(u8 *)(object + 0x9d) + 0x1c) << 12)) {
        s32 objectHeight = *(s32 *)(object + 4);
        s32 referenceHeight = *(s32 *)(referenceObject + 4);
        if (referenceHeight <= objectHeight + 0x20000 && referenceHeight >= objectHeight - 0x20000) {
            return 1;
        }
    }
    return 0;
}

/* Test scaled horizontal interaction range and a 32-unit height tolerance. */
s32 func_0207bff0(u8 *object, f32 rangeMultiplier) {
    u8 *referenceObject = *(u8 **)(data_021600ac + 0x68);
    s32 forwardOffset = 0x18;
    s32 depthScaleBits = 0x3f800000;
    Vec3 interactionOrigin;
    Vec3 objectPosition;

    if (*(u16 *)(referenceObject + 0x92) == 0x8000) {
        forwardOffset = 0x12;
        depthScaleBits = 0x3f8ccccd;
    }

    interactionOrigin.x = (*(s32 *)(referenceObject + 0xfc) << 12) - gSinCosTable[((*(u16 *)(referenceObject + 0x92) % 0x10000) >> 4) * 2] * 0x18;
    interactionOrigin.y = (*(s32 *)(referenceObject + 0x100) << 12) - forwardOffset * gSinCosTable[((*(u16 *)(referenceObject + 0x92) % 0x10000) >> 4) * 2 + 1];
    objectPosition.x = *(s32 *)(object + 0xfc) << 12;
    objectPosition.y = *(s32 *)(object + 0x100) << 12;

    if ((f32)func_0207be40(&interactionOrigin.x, &objectPosition.x, 0x3f19999a, depthScaleBits) < (f32)((*(u8 *)(object + 0x9d) + 0x1c) << 12) * rangeMultiplier) {
        s32 objectHeight = *(s32 *)(object + 4);
        s32 referenceHeight = *(s32 *)(referenceObject + 4);
        if (referenceHeight <= objectHeight + 0x20000 && referenceHeight >= objectHeight - 0x20000) {
            return 1;
        }
    }
    return 0;
}

/* Clear the active field ability and its timer, then restore the player's action. */
void func_0207c124(void) {
    u8 *abilityState = *(u8 **)(data_021600f0 + 4);
    u8 *player = *(u8 **)(data_021600ac + FIELD_MP_ABILITY_PLAYER);
    if (*(u8 *)(abilityState + 0) == 0) {
        return;
    }
    *(u16 *)(abilityState + 2) = 0;
    *(u8 *)(abilityState + 0) = 0;
    *(u32 *)(player + 0xac) &= ~0x800;
    func_020477dc(player, 2, 1);
}

void func_0207c17c(void) {
    /* Activate the timed object scan and clear flag 0x80000 on its actors. */
    u8 *scan = *(u8 **)(data_021600f0 + FIELD_OBJECT_SCAN_STATE);
    void *partyMember = func_02021f10(0);
    u8 *node;
    s32 memberValue;
    if (*(u8 *)(scan + FIELD_OBJECT_SCAN_ACTIVE) == 1) {
        return;
    }
    memberValue = *(u16 *)((u8 *)partyMember + 0x14);
    if (memberValue >= 0) {
        *(u16 *)(scan + FIELD_OBJECT_SCAN_TIMER) = FIELD_OBJECT_SCAN_PERIOD;
        *(u8 *)(scan + FIELD_OBJECT_SCAN_ACTIVE) = 1;
        node = *(u8 **)(scan + FIELD_OBJECT_SCAN_HEAD);
        while (node != NULL) {
            u8 *actor = *(u8 **)(node + FIELD_OBJECT_NODE_ACTOR);
            if (actor != NULL) {
                *(u32 *)(actor + 0xac) &= ~0x80000;
            }
            node = *(u8 **)(node + FIELD_OBJECT_NODE_NEXT);
        }
    } else {
        func_0210d27c(6);
    }
}

extern s32 func_0210c2f4(void *, void *);
extern s32 func_020bdba0(u16);
/* Scan nearby field actors and copy an eligible actor ID to the reference actor's state. */
void func_0207c200(void) {
    u8 *scan = *(u8 **)(data_021600f0 + FIELD_OBJECT_SCAN_STATE);
    u8 *actor;
    u8 *referenceActor;
    u8 *node;

    if (*(u8 *)(scan + FIELD_OBJECT_SCAN_ACTIVE) == 0) {
        return;
    }
    referenceActor = *(u8 **)(data_021600ac + FIELD_MP_ABILITY_PLAYER);
    *(u16 *)(scan + FIELD_OBJECT_SCAN_TIMER) = *(u16 *)(scan + FIELD_OBJECT_SCAN_TIMER) - 1;
    if (*(volatile u16 *)(scan + FIELD_OBJECT_SCAN_TIMER) == 0) {
        *(u16 *)(scan + FIELD_OBJECT_SCAN_TIMER) = FIELD_OBJECT_SCAN_PERIOD;
    }
    node = *(u8 **)(scan + FIELD_OBJECT_SCAN_HEAD);
    if (node == NULL) {
        return;
    }
    while (node != NULL) {
        actor = *(u8 **)(node + FIELD_OBJECT_NODE_ACTOR);
        if (actor != NULL) {
            if (*(u16 *)(*(u8 **)(referenceActor + 0xb0) + 4) == 0 &&
                *(u16 *)(actor + 0x8e) == 0x14c9) {
                if (func_0210c2f4(actor, referenceActor) < FIELD_OBJECT_SCAN_RANGE) {
                    if (func_020bdba0(*(u16 *)(*(u8 **)(actor + 0xb0) + 0x22)) == 0) {
                        *(u16 *)(*(u8 **)(referenceActor + 0xb0) + 4) = *(u16 *)(actor + 0x90);
                    }
                }
            }
            if (*(u16 *)(scan + FIELD_OBJECT_SCAN_TIMER) == 0) {
                *(u32 *)(actor + 0xac) |= 0x80000;
            }
        }
        node = *(u8 **)(node + FIELD_OBJECT_NODE_NEXT);
    }
}

/* Stop the field object scan, clear its timer, and restore flag 0x80000 on every actor. */
void func_0207c2dc(void) {
    u8 *scan = *(u8 **)(data_021600f0 + FIELD_OBJECT_SCAN_STATE);
    u8 *node;
    *(u8 *)(scan + FIELD_OBJECT_SCAN_ACTIVE) = 0;
    *(u16 *)(scan + FIELD_OBJECT_SCAN_TIMER) = 0;
    node = *(u8 **)(scan + FIELD_OBJECT_SCAN_HEAD);
    while (node != NULL) {
        u8 *actor = *(u8 **)(node + FIELD_OBJECT_NODE_ACTOR);
        if (actor != NULL) {
            *(u32 *)(actor + 0xac) |= 0x80000;
        }
        node = *(u8 **)(node + FIELD_OBJECT_NODE_NEXT);
    }
}

