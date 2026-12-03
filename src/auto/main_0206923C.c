/* 4 functions from 0x0206923C to 0x0206A158 (main), found by ds-decomp. */
#include "common.h"

#pragma push
#pragma optimization_level 4
void func_0206923c(u8 *arg0)
{
    extern void *fx_get_child_by_id(u8 *, u16);
    extern u32 gLcgState[3];
    extern u8 gSinCosTable[];

    typedef struct {
        s32 x;
        s32 y;
        s32 z;
    } Vec3;

    typedef struct {
        Vec3 pos;
        u8 pad0c[4];
        s16 scaleX;
        s16 scaleY;
        s32 fxScaleX;
        s32 fxScaleY;
        s32 velocityX;
        s32 velocityY;
        u8 pad24[8];
        u16 timer;
        u8 pad2e[2];
        s32 active;
    } Particle;

    typedef struct {
        u8 pad00[0x2c];
        u32 frame;
        u16 timer;
        u16 timer2;
        u16 state;
        u16 phase;
        u8 pad38[0x10];
        s32 finished;
    } Effect;

    Effect *e = (Effect *)arg0;
    Particle *p;
    s32 zero = 0;
    u16 i;
    u16 phase = e->phase;

#define RH_RANDOM(n) \
    ((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] \
    + gLcgState[2]) >> 16) * (n)) >> 16))

    switch (phase) {
    case 0:
        for (i = zero; i < 8; i++) {
            p = (Particle *)fx_get_child_by_id(arg0, i);

            p->fxScaleY = 0x6000;
            p->fxScaleX = 0x6000;

            p->scaleY = 6;
            p->scaleX = p->scaleY;

            if (i == 0 || i == 4) {
                u32 seed;
                u32 value;

                seed = gLcgState[1] * gLcgState[0]
                    + gLcgState[2];
                value = (seed >> 16) * 40;

                gLcgState[0] = seed;

                p->timer = value >> 16;
            }

            p->pos.x = zero;
            p->pos.y = zero;
            p->pos.z = zero;
        }

        e->timer = 0x1000;
        e->phase = 1;
        break;

    case 1: {
        u8 group;
        s32 start;
        u16 j;
        s32 scale;
        s32 z;

        for (group = zero; group < 2; group++) {
            j = (u8)((group + 1) * 4 - 1);
            start = group * 4;

            for (; j > start; j--) {
                Particle *prev;
                Particle *dst;

                prev = (Particle *)fx_get_child_by_id(
                    arg0, (u16)(j - 1));

                dst = (Particle *)fx_get_child_by_id(arg0, j);

                dst->pos = prev->pos;

                dst->scaleX = dst->scaleY = prev->scaleX;
                dst->active = prev->active;
            }

            p = (Particle *)fx_get_child_by_id(arg0, (u16)start);

            p->pos.y = 0x60000 -
                (s32)((u32)e->timer << 19) / 0x1000;

            if (group == 0) {
                s16 (*trig)[2] = (s16 (*)[2])gSinCosTable;

                p->pos.x =
                    trig[((s32)((e->frame - 1) * 0xb60)
                    % 0xffff) >> 4][0] * 32;

                z =
                    trig[((s32)((e->frame - 1) * 0xb60)
                    % 0xffff) >> 4][1] * 32;
            } else {
                s16 (*trig)[2] = (s16 (*)[2])gSinCosTable;

                p->pos.x =
                    trig[((s32)((e->frame - 1) * 0xb60
                    + 0x7ff8) % 0xffff) >> 4][0] * 24;

                z =
                    trig[((s32)((e->frame - 1) * 0xb60
                    + 0x7ff8) % 0xffff) >> 4][1] * 24;
            }

            p->pos.z = z;

            scale = (p->fxScaleX * 97) / 100;

            p->fxScaleY = scale;
            p->fxScaleX = scale;

            p->scaleY = scale >> 12;
            p->scaleX = ((volatile Particle *)p)->scaleY;

            if (e->frame > 1) {
                p->active = 1;
            }
        }

        e->timer = (e->timer * 192) / 100;
        break;
    }
    }

    {
        u16 state = e->state;

        if (state == 0) {
            s32 active;
            s32 inactive;
            s32 maxScale;
            s32 initialScale;
            s32 scale;

            active = 1;
            inactive = zero;
            maxScale = 48;
            initialScale = 6;

            for (i = 8; i < 20; i++) {
                p = (Particle *)fx_get_child_by_id(arg0, i);

                if (p->active != 0) {
                    switch (i) {
                    case 8:
                    case 9:
                    case 14:
                    case 15:
                    case 16:
                    case 17: {
                        s32 value;

                        scale = (p->fxScaleY * 96) / 100;

                        p->fxScaleY = scale;
                        p->fxScaleX = scale;

                        p->scaleY = scale >> 12;
                        value = ((volatile Particle *)p)->scaleY;

                        p->scaleX = value;

                        if (value < 2) {
                            p->active = inactive;
                        }

                        p->pos.y += p->velocityY;

                        p->velocityY =
                            (p->velocityY * 94) / 100;
                        break;
                    }

                    case 10:
                    case 11:
                    case 12:
                    case 13: {
                        s32 value;

                        scale = (p->fxScaleY * 92) / 100;

                        p->fxScaleY = scale;
                        p->scaleY = scale >> 12;
                        value = ((volatile Particle *)p)->scaleY;

                        if (value < 2) {
                            p->active = inactive;
                        }

                        p->pos.y += p->timer * 0x1000;
                        break;
                    }

                    case 18:
                    case 19:
                        scale = p->fxScaleY + 0x2000;

                        p->fxScaleY = scale;
                        p->pos.y += p->velocityY;

                        p->scaleX = p->fxScaleX >> 12;
                        p->scaleY = scale >> 12;

                        if (((volatile Particle *)p)->scaleY > 10) {
                            p->fxScaleX =
                                (p->fxScaleX * 94) / 100;
                        }

                        if (((volatile Particle *)p)->scaleX < 3) {
                            p->active = inactive;
                        }

                        if (((volatile Particle *)p)->scaleY > maxScale) {
                            p->scaleY = maxScale;
                        }
                        break;
                    }
                } else {
                    if (RH_RANDOM(8) != 0) {
                        continue;
                    }

                    if (e->frame >= 16) {
                        continue;
                    }

                    p->active = active;

                    p->pos.x = (RH_RANDOM(36) - 18) * 0x1000;
                    p->pos.y = (RH_RANDOM(16) - 24) * 0x1000;

                    switch (i) {
                    case 8:
                    case 9:
                        p->scaleX = p->scaleY = initialScale;
                        p->fxScaleY = 0x6000;
                        p->fxScaleX = 0x6000;
                        p->velocityY = (RH_RANDOM(4) + 4) * 0x1000;
                        break;

                    case 10:
                    case 11:
                    case 12:
                    case 13:
                        p->scaleY = RH_RANDOM(5) + 5;
                        p->fxScaleY = ((volatile Particle *)p)->scaleY * 0x1000;

                        p->timer = RH_RANDOM(3) + 1;
                        break;

                    case 14:
                    case 15:
                    case 16:
                    case 17:
                        p->scaleY = 7;
                        p->scaleX = p->scaleY;
                        p->fxScaleY = 0x7000;
                        p->fxScaleX = 0x7000;
                        p->velocityY = (RH_RANDOM(4) + 4) * 0x1000;
                        break;

                    case 18:
                        p->scaleX = 8;
                        p->fxScaleX = 0x8000;
                        p->fxScaleY = 0x1000;
                        p->scaleY = active;
                        p->velocityY = (RH_RANDOM(2) + 2) * 0x1000;
                        break;

                    case 19:
                        p->scaleX = 11;
                        p->fxScaleX = 0xb000;
                        p->fxScaleY = 0x1000;
                        p->scaleY = active;
                        p->velocityY = (RH_RANDOM(2) + 2) * 0x1000;
                        break;
                    }
                }
            }
        }
    }

#undef RH_RANDOM

    if (e->frame > 32) {
        e->finished = 1;
    }
}
#pragma pop
    extern void *fx_get_child_by_id(u8 *, u16);
    extern u8 data_0213fcf4[];
    extern u32 gLcgState[3];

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
        u8 pad1c[0x10];
        u16 speed;
        u8 pad2e[2];
        s32 active;
    } Particle;

    typedef struct {
        s32 x;
        s32 y;
        u8 pad08[0x24];
        u32 frame;
        u16 timer;
        u16 timer2;
        u16 state;
        u8 pad36[0x12];
        s32 finished;
    } Effect;


typedef struct { Pair values[4]; } Directions_020698e0;

/* Expand four corner pieces while spawning sparks that contract toward the effect center. */
void func_020698e0(u8 *effectObject)
{
    Effect *effect = (Effect *)effectObject;
    Particle *particle;
    u16 state;
    effect->y += 0x18000;
    state=effect->state;

    if (state == CORNER_SPARK_SETUP) {
        u16 childId;
        s32 active = 1;

        for (childId = 0; childId < 4; childId++) {
            particle = (Particle *)fx_get_child_by_id(effectObject, childId);

            particle->active = active;

            particle->x = particle->fxScaleX / 2;
            particle->y = particle->fxScaleY / 2;
        }

        effect->timer = 0x1000;
        effect->state = active;
    } else if (state == CORNER_SPARK_EXPAND) {
        Directions_020698e0 cornerDirections = *(const Directions_020698e0 *)data_0213fcf4;
        u16 childId;

        for (childId = 0; childId < 4; childId++) {
            s32 scaleX;
            s32 scaleY;

            particle = (Particle *)fx_get_child_by_id(effectObject, childId);

            scaleX = (0x1000 - effect->timer) * ((s8 *)&cornerDirections)[childId*2];
            particle->fxScaleX = scaleX;

            scaleY = (0x1000 - effect->timer) * ((s8 *)&cornerDirections)[childId*2+1];
            particle->fxScaleY = scaleY;

            particle->scaleX = scaleX >> 12;
            particle->scaleY = scaleY >> 12;

            particle->x = scaleX / 2;
            particle->y = scaleY / 2;

            if (childId == 0) {
                particle->x -= 0x2000;
                particle->y -= 0x1000;
            }

            if (childId == 1) {
                particle->y -= 0x1000;
            }

            if (childId == 2) {
                particle->x -= 0x2000;
            }
        }

        effect->timer = (effect->timer * 90) / 100;

        if (effect->timer < 8) {
            effect->state = CORNER_SPARK_HOLD;
        }
    }

    {
        u16 childId;
        s32 active = 1;
        s32 inactive = 0;
        u32 positionRange = 48;
        u32 speedRange = 10;

        for (childId = 4; childId < 8; childId++) {
            particle = (Particle *)fx_get_child_by_id(effectObject, childId);

            if (particle->active != 0) {
                s32 x;
                s32 y;

                x = (particle->x * particle->speed) / 100;
                particle->x = x;

                particle->y = (particle->y * particle->speed) / 100;

                if (x < 0) {
                    x = -x;
                }

                if (x < 0x4000) {
                    y = particle->y;

                    if (y < 0) {
                        y = -y;
                    }

                    if (y < 0x4000) {
                        particle->active = inactive;
                    }
                }
            } else {
                u32 seed;
                u16 random;
                s32 offset;
                s32 spawnRoll;

                seed = gLcgState[1] * gLcgState[0] + gLcgState[2];

                random = (u16)(((seed >> 16) * 4) >> 16);
                gLcgState[0] = seed;

                spawnRoll = random - 2;

                if (spawnRoll == 0 && effect->frame < CORNER_SPARK_SPAWN_FRAMES) {
                    particle->active = active;

                    seed = gLcgState[1] * gLcgState[0] + gLcgState[2];

                    random = (u16)(((seed >> 16) * 48) >> 16);
                    offset = random - 24;

                    gLcgState[0] = seed;

                    particle->x = offset * 0x1000;

                    seed = gLcgState[1] * gLcgState[0] + gLcgState[2];

                    random = (u16)(
                        ((seed >> 16) * positionRange) >> 16);
                    offset = random - 24;

                    gLcgState[0] = seed;

                    particle->y = offset * 0x1000;

                    seed = gLcgState[1] * gLcgState[0] + gLcgState[2];

                    random = (u16)(
                        ((seed >> 16) * speedRange) >> 16);

                    gLcgState[0] = seed;

                    particle->speed = random + 86;
                }
            }
        }
    }

    if (effect->frame > CORNER_SPARK_LIFETIME) {
        effect->finished = 1;
    }
}

/* Move anchor sprites and emit slowing particles until the effect expires. */
void func_02069c00(u8 *effectObject)
{
    extern void *fx_get_child_by_id(u8 *, u16);
    extern u32 gLcgState[3];



    DriftingFxState *effect = (DriftingFxState *)effectObject;
    DriftingFxParticle *particle;

#define RH_RANDOM(n) \
    ((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * (n)) >> 16))

#define RH_ABS(x) ((x) >= 0 ? (x) : -(x))

    effect->y += 0x18000;

    switch (effect->state) {
    case 0: {
        u16 childId;
        for (childId = 0; childId < 4; childId++) {
            s32 fixedWidth;
            particle = (DriftingFxParticle *)fx_get_child_by_id(effectObject, childId);
            particle->active = 1;
            fixedWidth = particle->scaleX << 12;
            particle->fxScaleX = fixedWidth;
            particle->fxScaleY = (particle->scaleY * 0x8000) / 10;
            particle->x = fixedWidth / 2;
            if (childId == 0 || childId == 2) {
                particle->x -= 0x1000;
            }
            particle->y = particle->fxScaleY / 2;
        }
        effect->state = 1;
        break;
    }

    case 1: {
        u16 childId;
        for (childId = 0; childId < 4; childId++) {
            particle = (DriftingFxParticle *)fx_get_child_by_id(effectObject, childId);
            particle->x = ((effect->timer * 10) << 12) + particle->fxScaleX / 2;
            particle->y = particle->fxScaleY / 2;
            if (childId == 0 || childId == 2) {
                particle->x -= 0x1000;
            }
        }

        for (childId = 4; childId < 10; childId++) {
            particle = (DriftingFxParticle *)fx_get_child_by_id(effectObject, childId);
            if (particle->active != 0) {
                particle->x += particle->speed << 12;
                particle->speed--;
                if (childId >= 8) {
                    particle->fxScaleX = (particle->fxScaleX * 70) / 100;
                    particle->scaleX = particle->fxScaleX >> 12;
                }
                if (particle->speed == 0 || particle->fxScaleX < 0x1000) {
                    particle->active = 0;
                }
            } else {
                if (RH_RANDOM(4) - 2 == 0) {
                    u16 randomOffset;
                    DriftingFxParticle *anchor;
                    s32 offsetX;
                    particle->active = 1;
                    randomOffset = RH_RANDOM(64);
                    anchor = (DriftingFxParticle *)fx_get_child_by_id(effectObject, 0);
                    offsetX = randomOffset - 64;
                    particle->x = anchor->x + (offsetX << 12);
                    particle->y = (RH_RANDOM(32) - 16) << 12;
                    particle->speed = RH_ABS(RH_RANDOM(20) - 10);
                    if (childId >= 8) {
                        particle->fxScaleX = (RH_ABS(RH_RANDOM(32) - 16) + 8) << 12;
                    }
                }
            }
        }

        effect->timer++;
        if (((volatile DriftingFxState *)effect)->timer > 0x20) {
            effect->finished = 1;
        }
        break;
    }
    }

#undef RH_ABS
#undef RH_RANDOM

    if (effect->frame > 0x3c) {
        effect->finished = 1;
    }
}
