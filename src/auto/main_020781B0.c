/* 2 functions from 0x02077688 to 0x020783E8 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s32 x,y,z; } Vec_02077688;
typedef struct { u8 *head; u8 *tail; u16 count,offset; } List_02077688;
extern u8 *data_021600ac;
extern u32 data_02155c3c,gLcgState[3];
extern void *func_0210c594(u32,u32);
extern u16 func_02043964(u16);
extern u8 *func_02047820(u16);
extern s32 func_020ddc8c(void*,void*),func_0210c2f4(void*,void*);
extern u16 func_020d7ab8(s32,s32,s32);
extern s32 func_020d7c8c(s32,s32,s32,u32,u16,s16*,s32*);

extern u8 *data_02160204;
extern u16 data_021626aa;
extern s16 gSinCosTable[];
extern u16 gCameraYaw;
extern u16 data_02151fca;
#pragma optimization_level 4

#pragma optimization_level 3
#pragma opt_propagation off

// Apply held directions relative to the camera, preserving yaw while a direction stays held.
void func_020781b0(u8 *actor, u16 *heldDirectionYaw, u32 *previousDirection) {
    u32 direction = 0;
    u16 keys;
    s32 angle;

    if (data_02160204[0x12a] & 8) {
        return;
    }

    keys = data_021626aa;
    if (keys & 0x40) direction |= 0x10;
    if (keys & 0x80) direction |= 0x4;
    if (keys & 0x20) direction |= 0x2;
    if (keys & 0x10) direction |= 0x8;

    if (keys & 2) {
        *(u32 *)(actor + FIELD_ACTOR_FLAGS) |= 0x10;
    } else {
        *(u32 *)(actor + FIELD_ACTOR_FLAGS) &= ~0x10;
    }

    if (direction != 0) {
        if ((direction & 0x10) && (direction & 4)) {
            direction &= ~0x14;
        }
        if ((direction & 2) && (direction & 8)) {
            direction &= ~0xa;
        }

        switch (direction) {
        case 0x12: angle = 0xa000; break;
        case 0x18: angle = 0xe000; break;
        case 0x6:  angle = 0x6000; break;
        case 0xc:  angle = 0x2000; break;
        case 0x10: angle = 0xc000; break;
        case 0x4:  angle = 0x4000; break;
        case 0x2:  angle = 0x8000; break;
        case 0x8:  angle = 0x0; break;
        case 0x0:
        default:   direction |= 1; break;
        }

        if (!(direction & 1)) {
            u16 baseAngle;
            s32 angleIndex;
            s16 sine, cosine;
            s16 *cosineEntry;
            s32 moveScale;

            *(s32 *)(actor + FIELD_ACTOR_MOVE_X) = 0;
            *(s32 *)(actor + FIELD_ACTOR_MOVE_Y) = 0;
            *(s32 *)(actor + FIELD_ACTOR_MOVE_Z) = 0;

            if (*previousDirection == direction) {
                baseAngle = *heldDirectionYaw;
            } else {
                baseAngle = gCameraYaw;
            }

            angle = (u16)((baseAngle + angle) % 0x10000);
            angleIndex = angle >> 4;
            cosineEntry = &gSinCosTable[angleIndex * 2 + 1];
            sine = gSinCosTable[angleIndex * 2];
            moveScale = *(s32 *)(actor + FIELD_ACTOR_MOVE_SCALE);
            cosine = *cosineEntry;
            *(s32 *)(actor + FIELD_ACTOR_MOVE_Z) = moveScale * sine;
            *(s32 *)(actor + FIELD_ACTOR_MOVE_X) = moveScale * cosine;

            if (data_02151fca / 182 == 21) {
                *(s32 *)(actor + FIELD_ACTOR_MOVE_Z) += (*(s32 *)(actor + FIELD_ACTOR_MOVE_Z) * 5) / 10;
            }

            *(u32 *)(actor + FIELD_ACTOR_FLAGS) &= ~0x40;
            *(u32 *)(actor + FIELD_ACTOR_FLAGS) &= ~0x80;
            *(u32 *)(actor + FIELD_ACTOR_FLAGS) |= 2;
        }
    } else {
        *(u32 *)(actor + FIELD_ACTOR_FLAGS) &= ~2;
    }

    if (*previousDirection != direction) {
        *previousDirection = direction;
        *heldDirectionYaw = gCameraYaw;
    }
}
#pragma opt_propagation on
#pragma optimization_level 4
