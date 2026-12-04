/* 3 functions from 0x02079374 to 0x02079874 (main), found by ds-decomp. */
#include "common.h"
#include "actor_motion.h"
#include "fx_matrix44.h"
typedef struct {s32 x,y,z;} Vec3_B793;

extern s32 data_02170248[], data_02170204[];
extern void func_02002028(s32);
extern s64 func_02001fd0(void);

extern u8 *data_021600ac;
extern u32 func_020ddc8c(void *, void *);

extern u32 gLcgState[3];
extern u32 data_0216244c[43];
extern u64 data_02162658[3];
extern void func_0206e8f0(u32, void *, u32);
#pragma optimization_level 2

/* Usually spawn effect 0x7f at a random ground position around the current effect origin. */
void func_0207963c(void) {
    u32 randomState = gLcgState[1] * gLcgState[0] + gLcgState[2];
    u16 spawnRoll;
    Vec3_B793 position;
    s32 offsetX, offsetZ;
    gLcgState[0] = randomState;
    spawnRoll = ((randomState >> 16) * 4) >> 16;
    if (spawnRoll == 0) {
        return;
    }
    position = *(Vec3_B793 *)data_0216244c;
    data_02162658[0] = data_02162658[1] * data_02162658[0] + data_02162658[2];
    offsetX = (s32)(((u64)(u32)(data_02162658[0] >> 32) * 0x180000) >> 32) - 0xc0000;
    data_02162658[0] = data_02162658[1] * data_02162658[0] + data_02162658[2];
    offsetZ = (s32)(((u64)(u32)(data_02162658[0] >> 32) * 0x200000) >> 32) - 0x100000;
    position.y = 0;
    position.x += offsetX;
    position.z += offsetZ;
    position.z -= 0x10000;
    func_0206e8f0(0x7f, &position, 2);
}

/* Choose the actor's cardinal facing sector, preferring a sector consistent with the target bearing. */
int func_02079720(void *targetPosition) {
    u8 *actor = *(u8 **)(data_021600ac + 0x68);
    u32 targetBearing = func_020ddc8c(actor, targetPosition);
    if ((targetBearing < 0x2aaa || targetBearing > 0xd556) && (*(u16 *)(actor + ACTOR_HEADING) < FX_ANGLE_45 || *(u16 *)(actor + ACTOR_HEADING) > FX_ANGLE_315)) return 0;
    if (targetBearing > 0x1556 && targetBearing < 0x6aaa && *(u16 *)(actor + ACTOR_HEADING) >= FX_ANGLE_45 && *(u16 *)(actor + ACTOR_HEADING) <= FX_ANGLE_135) return 1;
    if (targetBearing > 0x5556 && targetBearing < 0xaaaa && *(u16 *)(actor + ACTOR_HEADING) >= FX_ANGLE_135 && *(u16 *)(actor + ACTOR_HEADING) <= FX_ANGLE_225) return 2;
    if (targetBearing > 0x9556 && targetBearing < 0xeaaa && *(u16 *)(actor + ACTOR_HEADING) >= FX_ANGLE_225 && *(u16 *)(actor + ACTOR_HEADING) <= FX_ANGLE_315) return 3;
    if (*(u16 *)(actor + ACTOR_HEADING) < FX_ANGLE_45 || *(u16 *)(actor + ACTOR_HEADING) > FX_ANGLE_315) return 0;
    if (*(u16 *)(actor + ACTOR_HEADING) >= FX_ANGLE_45 && *(u16 *)(actor + ACTOR_HEADING) <= FX_ANGLE_135) return 1;
    if (*(u16 *)(actor + ACTOR_HEADING) >= FX_ANGLE_135 && *(u16 *)(actor + ACTOR_HEADING) <= FX_ANGLE_225) return 2;
    if (*(u16 *)(actor + ACTOR_HEADING) >= FX_ANGLE_225 && *(u16 *)(actor + ACTOR_HEADING) <= FX_ANGLE_315) return 3;
    return 4;
}

