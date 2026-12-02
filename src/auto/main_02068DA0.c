/* 3 functions from 0x02068380 to 0x0206923C (main), found by ds-decomp. */
#include "common.h"


#pragma push
#pragma opt_common_subs off

#pragma pop
    extern void *func_02067698(u8 *, u16);
    extern u8 data_0213a394[];
    extern u32 data_0216263c[3];

    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        u8 pad0c[4];
        volatile s16 scaleX;
        volatile s16 scaleY;
        s32 fxScaleX;
        s32 fxScaleY;
        u8 pad1c[0x12];
        u8 phase;
        u8 flag2f;
        s32 active;
    } Particle;

    typedef struct {
        s32 x;
        s32 y;
        u8 pad08[0x28];
        u16 timer;
        u8 pad32[0x16];
        s32 finished;
    } Effect;


static inline u16 Random_02068ac4(u32 limit) {
    u32 seed = data_0216263c[1] * data_0216263c[0] + data_0216263c[2];
    data_0216263c[0] = seed;
    return (u16)(((seed >> 16) * limit) >> 16);
}

#pragma push
#pragma optimization_level 4

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void func_02068da0(u8 *arg0)
{
    extern void *func_02067698(u8 *, u16);
    extern u32 data_0216263c[3];
    extern u8 data_0213a394[];
    extern u8 data_0213fcfc[];

    typedef struct {
        s8 x;
        s8 y;
    } Pair;

    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        u8 pad0c[4];
        s16 scaleX;
        s16 scaleY;
        s32 fxScaleX;
        s32 fxScaleY;
        u8 pad1c[0xa];
        u8 alpha;
        u8 pad27[5];
        u16 timer;
        u8 pad2e[2];
        s32 active;
    } Particle;

    typedef struct {
        s32 x;
        s32 y;
        u8 pad08[0x28];
        u16 timer;
        u16 timer2;
        u16 state;
        u8 pad36[0x12];
        s32 finished;
    } Effect;

    Effect *e = (Effect *)arg0;
    Particle *p;
    s16 flipY;
    s16 flipX;
    s32 depth = -0x10000;
    s32 zero = 0;
    u16 i = 0;
    s32 one = 1;
    flipX = (s16)(depth >> 16);
    flipY = flipX;

    e->y += 0x10000;

    for (; i < 4; i++) {
        p = (Particle *)func_02067698(arg0, i);

        if (p == NULL) {
            continue;
        }

        if (p->active != 0) {
            if (p->timer >= 2) {
                p->active = zero;
            } else {
                p->alpha -= 10;
            }

            p->timer++;
        } else {
            u32 seed;
            u32 multiplier;
            u32 increment;
            u32 next;
            s32 first;
            s32 result;
            u16 random;

            seed = data_0216263c[0];
            multiplier = data_0216263c[1];
            increment = data_0216263c[2];

            seed = seed * multiplier + increment;
            next = seed * multiplier + increment;

            first = (u16)(((seed >> 16) * 8) >> 16) - 4;
            data_0216263c[0] = next;

            if (first >= 0) {
                result = (s32)(u16)(((next >> 16) * 8) >> 16) - 4;
            } else {
                result = -((s32)(u16)(((next >> 16) * 8) >> 16) - 4);
            }

            if (result != 0) {
                continue;
            }

            p->active = one;

            seed = data_0216263c[1] * data_0216263c[0] + data_0216263c[2];
            data_0216263c[0] = seed;

            random = (u16)(((seed >> 16) * 28) >> 16);

            p->x = (random - 14) * 0x1000;

            seed = data_0216263c[1] * data_0216263c[0] + data_0216263c[2];
            data_0216263c[0] = seed;

            random = (u16)(((seed >> 16) * 28) >> 16);

            p->y =
                ((s16 *)data_0213a394)
                [(((e->timer * 0x400) % 0x10000) >> 4) * 2]
                * 8 + (random - 14) * 0x1000;

            p->z = depth;

            p->timer = 0;
            p->alpha = 31;

            seed = data_0216263c[0];
            multiplier = data_0216263c[1];
            increment = data_0216263c[2];

            seed = seed * multiplier + increment;
            next = seed * multiplier + increment;

            first = (u16)(((seed >> 16) * 2) >> 16) - 1;
            data_0216263c[0] = next;

            if (first >= 0) {
                result = (s32)(u16)(((next >> 16) * 2) >> 16) - 1;
            } else {
                result = -((s32)(u16)(((next >> 16) * 2) >> 16) - 1);
            }

            if (result != 0) {
                p->scaleX *= flipX;
            }

            seed = data_0216263c[0];
            multiplier = data_0216263c[1];
            increment = data_0216263c[2];

            seed = seed * multiplier + increment;
            next = seed * multiplier + increment;

            first = (u16)(((seed >> 16) * 2) >> 16) - 1;
            data_0216263c[0] = next;

            if (first >= 0) {
                result = (s32)(u16)(((next >> 16) * 2) >> 16) - 1;
            } else {
                result = -((s32)(u16)(((next >> 16) * 2) >> 16) - 1);
            }

            if (result != 0) {
                p->scaleY *= flipY;
            }
        }
    }

    if (e->state == 0) {
        u16 j;
        s32 active = 1;

        for (j = 4; j < 8; j++) {
            p = (Particle *)func_02067698(arg0, j);

            p->active = active;

            p->x = -p->fxScaleX / 2;
            p->y = p->fxScaleY / 2;

            if ((u16)(j + 0xfb + 0xff00) <= 1) {
                p->x -= 0x1000;
            }
        }

        e->state = 1;
    }

    if (e->state != 1) {
        return;
    }

    {
        Pair directions[4];
        u32 count = 4;
        u8 *dst = (u8 *)directions;
        const u8 *src = data_0213fcfc;
        s16 (*trig)[2];
        u16 j;

        do {
            u8 y = src[1];
            u8 x = src[0];

            src += 2;
            dst[1] = y;
            dst[0] = x;
            dst += 2;
        } while (--count != 0);

        trig = (s16 (*)[2])data_0213a394;

        for (j = 4; j < 8; j++) {
            s32 index;
            s32 angle;
            s32 wave;
            s32 sy;
            s32 height;
            s32 absY;
            s8 dx, dy;

            p = (Particle *)func_02067698(arg0, j);

            index = j - 4;

            angle = ((e->timer * 0x800) % 0x10000) >> 4;

            wave = trig[angle][0];
            dx = directions[index].x;
            dy = directions[index].y;

            p->fxScaleX = dx * (0xf000 - wave * 2);

            sy = dy * (0xf000 - trig[((e->timer * 0x800) % 0x10000) >> 4][0] * 2);

            p->fxScaleY = sy;

            p->x = -p->fxScaleX / 2;
            p->y = sy / 2;

            height =
                trig[((e->timer * 0x400) % 0x10000) >> 4][0];

            absY = p->fxScaleY;

            if (absY < 0) {
                absY = -absY;
            }

            p->y += height * 8 + absY / 2;

            if ((u16)(j + 0xfb + 0xff00) <= 1) {
                p->x -= 0x1000;
            }

            p->scaleX = p->fxScaleX >> 12;
            p->scaleY = p->fxScaleY >> 12;
        }
    }

    e->timer++;

    if (e->timer >= 0x40) {
        e->finished = 1;
    }
}
#pragma pop
