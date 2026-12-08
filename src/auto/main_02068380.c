/* 3 functions from 0x02068380 to 0x0206923C (main), found by ds-decomp. */
#include "common.h"


#pragma push
#pragma optimization_level 4
void func_02068380(u8 *arg0)
{
    extern void *fx_get_child_by_id(u8 *, u16);
    extern s32 func_0201fb1c(s32, s32);
    extern u8 data_0213fd04[];
    extern u8 data_0213a394[];
    extern u32 data_0216263c[3];

    typedef struct {
        s8 x;
        s8 y;
    } Pair;

    typedef struct {
        Pair entries[4];
    } DirectionTable;

    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        u8 pad0c[4];
        s16 scaleX;
        s16 scaleY;
        s32 fxScaleX;
        s32 fxScaleY;
        u8 pad1c[0x10];
        u16 angle;
        u8 pad2e;
        u8 flag2f;
        s32 active;
    } Particle;

    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        u8 pad0c[0x24];
        u16 timer;
        u16 timer2;
        u16 state;
        u16 phase;
        s32 velocity;
        u8 pad3c[0xc];
        s32 finished;
    } Effect;

    Effect *e = (Effect *)arg0;
    Particle *p;

    e->y += 0x10000;

    if (e->state == 0) {
        u16 i;

        for (i = 0; i < 4; i++) {
            p = (Particle *)fx_get_child_by_id(arg0, i);

            p->active = 1;
            p->x = -p->fxScaleX / 2;
            p->y = p->fxScaleY / 2;
        }

        e->state = 1;
    }

    if (e->state == 1) {
        DirectionTable directions =
            *(const DirectionTable *)data_0213fd04;

        u16 i;

        for (i = 0; i < 4; i++) {
            s32 height;
            s32 absY;
            s32 dx, dy;
            s32 angle;
            s32 wave;
            s32 sy;
            const Pair *dir;

            p = (Particle *)fx_get_child_by_id(arg0, i);

            dir = &directions.entries[i];
            dx = dir->x;
            dy = dir->y;
            angle = ((e->timer * 0x800) % 0x10000) >> 4;
            wave = ((s16 (*)[2])data_0213a394)[angle][0];

            p->fxScaleX = dx * (0x8000 - wave);

            sy = dy *
                (0x8000 -
                ((s16 (*)[2])data_0213a394)[((e->timer * 0x800) % 0x10000) >> 4][0]);

            p->fxScaleY = sy;

            p->x = p->fxScaleX / 2;
            p->y = sy / 2;

            height =
                ((s16 (*)[2])data_0213a394)[((e->timer * 0x400) % 0x10000) >> 4][0];

            absY = p->fxScaleY;

            if (absY < 0) {
                absY = -absY;
            }

            p->y += height * 8 + absY / 2;

            if (i == 0 || i == 3) {
                p->x += 0x1000;
            }

            if (i == 2 || i == 3) {
                p->y += 0x1000;
            }

            p->scaleX = p->fxScaleX >> 12;
            p->scaleY = p->fxScaleY >> 12;
        }

        e->timer++;

        if (e->timer >= 0x40) {
            e->finished = 1;
        }

        if (e->timer == 0x10) {
            e->phase = 1;
        }
    }

    {
        s32 n;
        Particle *p;
        u16 i;
        u32 rng;
        u16 random;

        for (i = 7; i < 10; i++) {
            p = (Particle *)fx_get_child_by_id(arg0, i);

            if (p->active != 0) {
                s32 sx, sy;

                sx = p->fxScaleX + 0xc00;
                p->fxScaleX = sx;

                sy = p->fxScaleY + 0xc00;
                p->fxScaleY = sy;

                p->scaleX = sx >> 12;
                p->scaleY = sy >> 12;

                if (p->scaleX >= 7) {
                    p->active = 0;
                }
            } else {
                s32 magnitude;
                s32 offset;

                rng = data_0216263c[1] * data_0216263c[0]
                    + data_0216263c[2];

                data_0216263c[0] = rng;

                random = (u16)(((rng >> 16) * 24) >> 16);

                if (random == 0 && e->timer < 0x30) {
                    p->active = 1;

                    p->scaleX = 0;
                    p->scaleY = 4;

                    p->fxScaleX = p->scaleX * 0x1000;
                    p->fxScaleY = p->scaleY * 0x1000;

                    rng = data_0216263c[1] * data_0216263c[0]
                        + data_0216263c[2];

                    data_0216263c[0] = rng;

                    random = (u16)(((rng >> 16) * 28) >> 16);

                    n = random - 14;
                    magnitude = n >= 0 ? n : -n;

                    offset = func_0201fb1c(n, magnitude);

                    p->x = (n + offset * 8) * 0x1000;

                    rng = data_0216263c[1] * data_0216263c[0]
                        + data_0216263c[2];

                    data_0216263c[0] = rng;

                    random = (u16)(((rng >> 16) * 20) >> 16);

                    n = random - 10;
                    magnitude = n >= 0 ? n : -n;

                    offset = func_0201fb1c(n, magnitude);

                    p->y =
                        ((s16 *)data_0213a394)
                        [(((e->timer * 0x400) % 0x10000) >> 4) * 2]
                        * 8 + (n + offset * 6) * 0x1000;
                }
            }
        }
    }

    {
        s16 (*trig)[2] = (s16 (*)[2])data_0213a394;
        u16 i;
        u32 rng;
        u16 random;

        for (i = 4; i < 7; i++) {
            p = (Particle *)fx_get_child_by_id(arg0, i);

            if (p->active != 0) {
                s32 sx, sy;

                p->x += trig[(p->angle % 0x10000) >> 4][0];
                p->y += trig[(p->angle % 0x10000) >> 4][1];

                sx = (p->fxScaleX * 94) / 100;
                p->fxScaleX = sx;

                sy = (p->fxScaleY * 94) / 100;
                p->fxScaleY = sy;

                p->scaleX = sx >> 12;
                p->scaleY = sy >> 12;

                if (p->scaleX != 0) {
                    if (p->scaleY != 0) {
                        continue;
                    }
                }

                p->active = 0;
            } else {
                rng = data_0216263c[1] * data_0216263c[0]
                    + data_0216263c[2];

                random = (u16)(((rng >> 16) * 32) >> 16);
                data_0216263c[0] = rng;

                if (random == 0) {
                    p->active = 1;
                    p->x = 0;

                    p->y =
                        trig[((e->timer * 0x400) % 0x10000) >> 4][0]
                        * 8;

                    p->scaleX = 8;
                    p->scaleY = 8;

                    p->fxScaleX = p->scaleX * 0x1000;
                    p->fxScaleY = p->scaleY * 0x1000;

                    rng = data_0216263c[1] * data_0216263c[0]
                        + data_0216263c[2];

                    data_0216263c[0] = rng;

                    p->angle = rng >> 16;
                }
            }
        }
    }

    {
        u16 phase = e->phase;
        u16 i;

        if (phase == 1) {
            for (i = 10; i < 16; i++) {
                p = (Particle *)fx_get_child_by_id(arg0, i);

                p->active = 1;
                p->flag2f = 1;

                p->x = 0;
                p->y = 0;
                p->z = 0;

                p->scaleX = 8;
                p->scaleY = 8;

                p->fxScaleX = p->scaleX * 0x1000;
                p->fxScaleY = p->scaleY * 0x1000;
            }

            e->velocity = -0x400;
            e->phase++;
        } else if (phase == 2) {
            for (i = 10; i < 16; i++) {
                p = (Particle *)fx_get_child_by_id(arg0, i);

                p->y += e->velocity;
            }

            if (p->y < -0x10000) {
                u16 nextPhase = e->phase + 1;
                e->velocity = 0x2000;
                e->phase = nextPhase;
            }

            e->velocity -= 0x400;
        } else if (phase == 3) {
            for (i = 10; i < 16; i++) {
                const s16 *trig = (const s16 *)data_0213a394;
                s32 index;
                s32 sx, sy;

                p = (Particle *)fx_get_child_by_id(arg0, i);

                index = ((((i - 10) * 0x2aa8) % 0x10000) >> 4) * 2;

                s32 sinv = trig[index];
                s32 cosv = trig[index + 1];

                ((volatile Particle *)p)->y += e->velocity;
                p->x += ((p->fxScaleX / 3) >> 12) * sinv;
                p->z = cosv * ((p->fxScaleY / 3) >> 12) + p->z;

                sx = (p->fxScaleX * 91) / 100;
                p->fxScaleX = sx;

                sy = (p->fxScaleY * 91) / 100;
                p->fxScaleY = sy;

                p->scaleX = sx >> 12;
                p->scaleY = sy >> 12;
            }

            e->velocity -= 0x400;
        }
    }
}
#pragma pop
    extern void *fx_get_child_by_id(u8 *, u16);
    extern u8 gSinCosTable[];
    extern u32 gLcgState[3];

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
    u32 seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
    gLcgState[0] = seed;
    return (u16)(((seed >> 16) * limit) >> 16);
}
