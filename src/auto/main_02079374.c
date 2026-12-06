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
    Vec3_B793 pos = *(Vec3_B793 *)data_0216244c;
    register s32 sx, sy, w;
    register long z, y, x;
    long long inv;
    s32 screenX, screenY;
    const s32 *m = data_02170248;
    const long *p;
    u32 *rng;
    u32 seed;
    register unsigned short r;
    x = m[9] + (s32)(((s64)pos.x * m[0] + (s64)pos.y * m[3] + (s64)pos.z * m[6]) >> 12);
    y = m[10] + (s32)(((s64)pos.x * m[1] + (s64)pos.y * m[4] + (s64)pos.z * m[7]) >> 12);
    z = m[11] + (s32)(((s64)pos.x * m[2] + (s64)pos.y * m[5] + (s64)pos.z * m[8]) >> 12);
    p = (const long *)data_02170204;
    w = p[15] + (s32)(((s64)x * p[3] + (s64)y * p[7] + (s64)z * p[11]) >> 12);
    func_02002028(w);
    p = (const long *)data_02170204;
    sx = p[12] + (s32)(((s64)x * p[0] + (s64)y * p[4] + (s64)z * p[8]) >> 12);
    sy = p[13] + (s32)(((s64)x * p[1] + (s64)y * p[5] + (s64)z * p[9]) >> 12);
    inv = func_02001fd0();
    screenY = (s32)((inv * sy + 0x80000000LL) >> 32);
    sy = (screenY + 4096) >> 1;
    sy = (sy << 7) + (sy << 6);
    screenY = (sy + 2048) >> 12;
    screenX = (s32)((inv * sx + 0x80000000LL) >> 32);
    screenX = ((((screenX + 4096) >> 1) * 256 + 2048) >> 12);
    screenY = 192 - screenY;
    rng = gLcgState;
    seed = rng[1] * rng[0] + rng[2];
    r = ((seed >> 16) * 8) >> 16;
    rng[0] = seed;
    if (r == 0) {
        pos.x = (screenX / 2) << 13;
        pos.y = (screenY / 2) << 13;
        pos.z = 0;
        func_0206e8f0(128, &pos, 3);
    }
    rng = gLcgState;
    seed = rng[1] * rng[0] + rng[2];
    r = ((seed >> 16) * 8) >> 16;
    rng[0] = seed;
    if (r != 0) return;
    {
        Vec3_B793 v = *(Vec3_B793 *)data_0216244c;
        long dx,dz;
        data_02162658[0] = data_02162658[1] * data_02162658[0] + data_02162658[2];
        dx = (s32)(((u64)(u32)(data_02162658[0] >> 32) * 0x1c0000u) >> 32) - 0xa0000;
        data_02162658[0] = data_02162658[1] * data_02162658[0] + data_02162658[2];
        dz = (s32)(((u64)(u32)(data_02162658[0] >> 32) * 0x200000u) >> 32) - 0x100000;
        v.y = 0;
        v.x += dx;
        v.z += dz;
        v.z -= 0x40000;
        func_0206e8f0(129, &v, 2);
    }
}
