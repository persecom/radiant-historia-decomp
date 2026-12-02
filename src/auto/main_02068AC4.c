/* 3 functions from 0x02068380 to 0x0206923C (main), found by ds-decomp. */
#include "common.h"


#pragma push
#pragma optimization_level 3
#pragma peephole off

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

void func_02068ac4(u8 *arg0)
{
    Effect *e = (Effect *)arg0;
    register Particle *anchor;

    e->y += 0x10000;

    anchor = (Particle *)func_02067698(arg0, 0);

    {
        register s32 one = 1;
        register s32 depth = -0xa000;
        register u16 i;
        register s32 zero = 0;

        anchor->active = one;

        anchor->y =
            ((s16 *)data_0213a394)
            [(((e->timer * 0x400) % 0x10000) >> 4) * 2]
            * 8;


        for (i = 4; i < 7; i++) {
            Particle *p = (Particle *)func_02067698(arg0, i);

            if (p->active != 0) {
                p->active = zero;
            } else {
                u32 increment;
                u32 multiplier;
                u32 seed;
                u16 random;

                random = Random_02068ac4(3);

                if (random == 0) {
                    random = Random_02068ac4(32);

                    p->x = (random - 16) * 0x1000;

                    seed = data_0216263c[1] * data_0216263c[0] + data_0216263c[2];

                    random = (u16)(((seed >> 16) * 32) >> 16);
                    data_0216263c[0] = seed;

                    p->y = anchor->y + (random - 16) * 0x1000;
                    p->z = depth;

                    p->active = one;
                }
            }
        }
    }

    {
        register s32 depth = -0xa000;
        register s32 inactive = 0;
        register u16 i;
        register s32 initialScale = inactive;
        register u32 range = 36;

        for (i = 2; i < 4; i++) {
            Particle *p = (Particle *)func_02067698(arg0, i);

            if (p->active != 0) {
                u32 increment;
                u32 multiplier;
                u32 seed1;
                u32 seed2;
                u32 high1;
                u32 high2;
                u16 direction;
                s32 offset;
                s32 scale;

                offset = Random_02068ac4(3);
                direction = Random_02068ac4(2);

                if (direction == 0) offset = -offset;
                p->y -= 0x1000;
                p->x += offset * 0x1000;

                if (p->phase == 0) {
                    scale = p->fxScaleX + 0x800;

                    p->fxScaleY = scale;
                    p->fxScaleX = scale;

                    if (scale >= 0x7000) {
                        p->phase = 1;
                    }
                } else {
                    scale = p->fxScaleX - 0x800;

                    p->fxScaleY = scale;
                    p->fxScaleX = scale;

                    if (scale <= 0x1000) {
                        p->active = inactive;
                    }
                }

                p->scaleY = p->fxScaleX >> 12;
                p->scaleX = p->scaleY;
            } else {
                u32 seed;
                u16 random;

                seed = data_0216263c[1] * data_0216263c[0] + data_0216263c[2];

                random = (u16)(((seed >> 16) * 5) >> 16);
                data_0216263c[0] = seed;

                if (random == 0) {
                    p->active = 1;
                    p->phase = initialScale;

                    seed = data_0216263c[1] * data_0216263c[0] + data_0216263c[2];

                    random = (u16)(((seed >> 16) * range) >> 16);
                    data_0216263c[0] = seed;

                    p->x = (random - 18) * 0x1000;

                    seed = data_0216263c[1] * data_0216263c[0] + data_0216263c[2];

                    data_0216263c[0] = seed;
                    random = (u16)(((seed >> 16) * 16) >> 16);

                    p->y = anchor->y + random * 0x1000;
                    p->z = depth;

                    p->scaleX = initialScale;
                    p->fxScaleX = p->scaleX;

                    p->scaleY = initialScale;
                    p->fxScaleY = p->scaleY;
                }
            }
        }
    }

    {
        register s32 finished = 1;

        e->timer++;

        if (e->timer >= 0x40) {
            e->finished = finished;
        }
    }
}

#pragma push
#pragma optimization_level 4
