/* 3 functions from 0x02079374 to 0x02079874 (main), found by ds-decomp. */
#include "common.h"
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
#pragma push
#pragma optimization_level 3
#pragma opt_pointer_aliasing on
void func_02079374(void) {
    /* Randomly spawn one projected effect and one nearby ground effect around the current position. */
    EffectPositionFx32 effectPosition = *(EffectPositionFx32 *)data_0216244c;
    register s32 clipX, clipY, clipW;
    register long viewZ, viewY, viewX;
    long long inverseW;
    s32 screenX, screenY;
    const s32 *viewMatrix = data_02170248;
    const long *const projectionMatrix = (const long *)data_02170204;
    u32 *rng;
    u32 seed;
    register unsigned short spawnRoll;
    viewX = viewMatrix[9] + (s32)(((s64)effectPosition.x * viewMatrix[0] + (s64)effectPosition.y * viewMatrix[3] + (s64)effectPosition.z * viewMatrix[6]) >> 12);
    viewY = viewMatrix[10] + (s32)(((s64)effectPosition.x * viewMatrix[1] + (s64)effectPosition.y * viewMatrix[4] + (s64)effectPosition.z * viewMatrix[7]) >> 12);
    viewZ = viewMatrix[11] + (s32)(((s64)effectPosition.x * viewMatrix[2] + (s64)effectPosition.y * viewMatrix[5] + (s64)effectPosition.z * viewMatrix[8]) >> 12);
    clipW = projectionMatrix[15] + (s32)(((s64)viewX * projectionMatrix[3] + (s64)viewY * projectionMatrix[7] + (s64)viewZ * projectionMatrix[11]) >> 12);
    func_02002028(clipW);
    clipX = projectionMatrix[12] + (s32)(((s64)viewX * projectionMatrix[0] + (s64)viewY * projectionMatrix[4] + (s64)viewZ * projectionMatrix[8]) >> 12);
    clipY = projectionMatrix[13] + (s32)(((s64)viewX * projectionMatrix[1] + (s64)viewY * projectionMatrix[5] + (s64)viewZ * projectionMatrix[9]) >> 12);
    inverseW = func_02001fd0();
    screenY = (s32)((inverseW * clipY + 0x80000000LL) >> 32);
    clipY = (screenY + 4096) >> 1;
    clipY = (clipY << 7) + (clipY << 6);
    screenY = (clipY + 2048) >> 12;
    screenX = (s32)((inverseW * clipX + 0x80000000LL) >> 32);
    screenX = ((((screenX + 4096) >> 1) * 256 + 2048) >> 12);
    screenY = 192 - screenY;
    rng = gLcgState;
    seed = rng[1] * rng[0] + rng[2];
    spawnRoll = ((seed >> 16) * 8) >> 16;
    rng[0] = seed;
    if (spawnRoll == 0) {
        effectPosition.x = (screenX / 2) << 13;
        effectPosition.y = (screenY / 2) << 13;
        effectPosition.z = 0;
        func_0206e8f0(128, &effectPosition, 3);
    }
    rng = gLcgState;
    seed = rng[1] * rng[0] + rng[2];
    spawnRoll = ((seed >> 16) * 8) >> 16;
    rng[0] = seed;
    if (spawnRoll != 0) return;
    {
        EffectPositionFx32 worldPosition = *(EffectPositionFx32 *)data_0216244c;
        long offsetX,offsetZ;
        data_02162658[0] = data_02162658[1] * data_02162658[0] + data_02162658[2];
        offsetX = (s32)(((u64)(u32)(data_02162658[0] >> 32) * 0x1c0000u) >> 32) - 0xa0000;
        data_02162658[0] = data_02162658[1] * data_02162658[0] + data_02162658[2];
        offsetZ = (s32)(((u64)(u32)(data_02162658[0] >> 32) * 0x200000u) >> 32) - 0x100000;
        worldPosition.y = 0;
        worldPosition.x += offsetX;
        worldPosition.z += offsetZ;
        worldPosition.z -= 0x40000;
        func_0206e8f0(129, &worldPosition, 2);
    }
}
